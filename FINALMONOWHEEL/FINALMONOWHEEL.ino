#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <math.h>
#include "Config.h"
#include "WebPage.h"

WebServer server(80);

// LSM6DS3 SETUP

#define WHO_AM_I     0x0F
#define CTRL1_XL     0x10
#define CTRL2_G      0x11
#define CTRL3_C      0x12

#define OUTX_L_G     0x22
#define OUTX_L_XL    0x28

// MEDIAN FILTER

#define MEDIAN_WINDOW 1

float angleSamples[MEDIAN_WINDOW] = {0};

int angleSampleIndex = 0;
int angleSampleCount = 0;

bool angleFilterInitialized = false;

// COMPLEMENTARY FILTER

float fusedAngle = 0.0;
float complementaryAlpha = 0.98;

unsigned long lastFusionTime = 0;

bool fusionInitialized = false;

// Filter time constant
const float FILTER_TIME_CONSTANT = 0.03;

float gyroYBias = 0.0;

//==========================
//TEST
//==========================
#include <Preferences.h>

Preferences preferences;

// LIVE PID SETTINGS
float liveKp = PID_KP;
float liveKi = PID_KI;
float liveKd = PID_KD;

float liveDeadband = PID_DEADBAND;
float servoMultiplier = 1.5;

float targetTiltAngle = 0.0;

void loadPIDSettings();
void handlePID();
void handleSetPID();

void loadPIDSettings() {

    preferences.begin("monowheel", false);

    liveKp = preferences.getFloat("kp", PID_KP);
    liveKi = preferences.getFloat("ki", PID_KI);
    liveKd = preferences.getFloat("kd", PID_KD);

    liveDeadband = preferences.getFloat(
        "deadband", PID_DEADBAND
    );

    servoMultiplier = preferences.getFloat(
        "multiplier", 1.5
    );

}

void handlePID() {

    String json = "{";

    json += "\"kp\":" + String(liveKp, 3) + ",";
    json += "\"ki\":" + String(liveKi, 3) + ",";
    json += "\"kd\":" + String(liveKd, 3) + ",";
    json += "\"deadband\":" + String(liveDeadband, 3) + ",";
    json += "\"multiplier\":" + String(servoMultiplier, 3);

    json += "}";

    server.send(200, "application/json", json);
}

void handleSetPID() {

    if (!server.hasArg("kp") ||
        !server.hasArg("ki") ||
        !server.hasArg("kd") ||
        !server.hasArg("deadband") ||
        !server.hasArg("multiplier")) {

        server.send(400, "text/plain", "Missing values");
        return;
    }

    float kp = server.arg("kp").toFloat();
    float ki = server.arg("ki").toFloat();
    float kd = server.arg("kd").toFloat();
    float db = server.arg("deadband").toFloat();
    float mult = server.arg("multiplier").toFloat();

    if (!isfinite(kp) || !isfinite(ki) ||
        !isfinite(kd) || !isfinite(db) ||
        !isfinite(mult) ||
        kp < 0 || kp > 10 ||
        ki < 0 || ki > 5 ||
        kd < 0 || kd > 5 ||
        db < 0 || db > 5 ||
        mult < 0.5 || mult > 3) {

        server.send(400, "text/plain", "Invalid values");
        return;
    }

    liveKp = kp;
    liveKi = ki;
    liveKd = kd;
    liveDeadband = db;
    servoMultiplier = mult;

    preferences.putFloat("kp", liveKp);
    preferences.putFloat("ki", liveKi);
    preferences.putFloat("kd", liveKd);
    preferences.putFloat("deadband", liveDeadband);
    preferences.putFloat("multiplier", servoMultiplier);

    server.send(200, "text/plain", "SAVED");
}

void calibrateGyro() {

    const int samples = 400;

    float sum = 0;

    byte gyroData[6];

    for (int i = 0; i < samples; i++) {

        if (readRegisters(OUTX_L_G, 6, gyroData)) {

            int16_t rawGY = read16(gyroData, 2);

            sum += rawGY * 0.00875;
        }

        delay(5);
    }

    gyroYBias = sum / samples;
}

// SENSOR VARIABLES

float ax = 0, ay = 0, az = 0;
float gx = 0, gy = 0, gz = 0;

float tiltAngle = 0;

float tiltGyroRate = 0;

bool sensorOK = false;

unsigned long lastSensorUpdate = 0;
unsigned long lastSensorSuccess = 0;
unsigned long sensorSequence = 0;
unsigned long pidLastSensorSequence = 0;

// PID VARIABLES

float pidError = 0;
float pidIntegral = 0;
float pidOutput = 0;

float pidP = 0;
float pidI = 0;
float pidD = 0;

float filteredAngle = 0;

unsigned long lastPIDUpdate = 0;

// =============================================
// MOTOR VARIABLES
// =============================================

int currentSpeed = 180;

bool motorActive = false;
bool motorForwardDirection = true;

unsigned long lastMotorCommand = 0;

// SERVO VARIABLES

Servo steeringServo;

int servoAngle = SERVO_CENTER;

// FUNCTION DECLARATIONS

void initializeSensor();
void updateSensor();

void resetPID();
void automaticSteering();

void motorStop();
void motorForward();
void motorReverse();

void steeringLeft();
void steeringRight();
void steeringStop();

void setServoAngle(int angle);

void handleRoot();
void handleAngle();
void handleCommand();
void handleSpeed();


// SENSOR REGISTER WRITE

void writeRegister(byte reg, byte value) {

    Wire.beginTransmission(SENSOR_ADDRESS);

    Wire.write(reg);
    Wire.write(value);

    byte result = Wire.endTransmission();
}

// SENSOR REGISTER READ

bool readRegisters(
    byte reg,
    byte count,
    byte* data
) {

    Wire.beginTransmission(SENSOR_ADDRESS);

    Wire.write(reg);

    if (Wire.endTransmission(false) != 0) {
        return false;
    }

    int received = Wire.requestFrom(
        (uint8_t)SENSOR_ADDRESS,
        (uint8_t)count
    );

    if (received != count) {

        while (Wire.available()) {
            Wire.read();
        }

        return false;
    }

    for (byte i = 0; i < count; i++) {

        if (!Wire.available()) {
            return false;
        }

        data[i] = Wire.read();
    }

    return true;
}

// 8-bit to 16-bit to sensor
int16_t read16(byte* data, byte index) {

    return (int16_t)(
        (uint16_t)data[index] |
        ((uint16_t)data[index + 1] << 8)
    );
}


// PID RESET

void resetPID() {

    pidError = 0;
    pidIntegral = 0;
    pidOutput = 0;

    pidP = 0;
    pidI = 0;
    pidD = 0;

    lastPIDUpdate = millis();
}


// INITIALIZE SENSOR

void initializeSensor() {

    Wire.begin(SENSOR_SDA, SENSOR_SCL);

    Wire.setClock(400000);

    byte id = 0;

    if (!readRegisters(WHO_AM_I, 1, &id)) {
        sensorOK = false;
        return;
    }

    if (id != 0x69) {
        sensorOK = false;
        return;
    }

    writeRegister(CTRL3_C, 0x01);

    delay(100);
    
    //ACCELEROMETER
    writeRegister(CTRL1_XL, 0x50);

    //GYROSCOPEs
    writeRegister(CTRL2_G, 0x50);

    delay(100);

    sensorOK = true;

}

// MEDIAN FILTER FUNCTION

float medianFilter(float newValue) {

    // Fill the window with the first valid reading
    // instead of using initial zero values.

    if (angleSampleCount == 0) {

        for (int i = 0; i < MEDIAN_WINDOW; i++) {
            angleSamples[i] = newValue;
        }

        angleSampleCount = MEDIAN_WINDOW;
        angleSampleIndex = 0;

        return newValue;
    }

    // Insert new sample

    angleSamples[angleSampleIndex] = newValue;

    angleSampleIndex++;

    if (angleSampleIndex >= MEDIAN_WINDOW) {
        angleSampleIndex = 0;
    }

    // Sort only initialized samples

    float sorted[MEDIAN_WINDOW];

    for (int i = 0; i < angleSampleCount; i++) {
        sorted[i] = angleSamples[i];
    }

    for (int i = 0; i < angleSampleCount - 1; i++) {

        for (int j = 0; j < angleSampleCount - i - 1; j++) {

            if (sorted[j] > sorted[j + 1]) {

                float temp = sorted[j];

                sorted[j] = sorted[j + 1];

                sorted[j + 1] = temp;
            }
        }
    }

    return sorted[angleSampleCount / 2];
}

// UPDATE SENSOR

void updateSensor() {

    unsigned long now = millis();

    if (now - lastSensorUpdate < SENSOR_INTERVAL) {
        return;
    }

    lastSensorUpdate = now;

    if (!sensorOK) {
        return;
    }

    byte accelData[6];
    byte gyroData[6];

    if (!readRegisters(OUTX_L_XL, 6, accelData)) {
        sensorOK = false;
        return;
    }

    if (!readRegisters(OUTX_L_G, 6, gyroData)) {
        sensorOK = false;
        return;
    }

    int16_t rawAX = read16(accelData, 0);
    int16_t rawAY = read16(accelData, 2);
    int16_t rawAZ = read16(accelData, 4);

    int16_t rawGX = read16(gyroData, 0);
    int16_t rawGY = read16(gyroData, 2);
    int16_t rawGZ = read16(gyroData, 4);

    // Accelerometer conversion

    ax = rawAX * 0.000061 * 9.80665;
    ay = rawAY * 0.000061 * 9.80665;
    az = rawAZ * 0.000061 * 9.80665;

    // Gyroscope conversion

    gx = rawGX * 0.00875;
    gy = rawGY * 0.00875;
    gz = rawGZ * 0.00875;

    // =================================
    // ACCELEROMETER ANGLE
    // =================================

    float rawAngle = atan2(
        -ax,
        sqrt(ay * ay + az * az)
    ) * 180.0 / PI;


    // =================================
    // MEDIAN FILTER
    // =================================

    float medianAngle = medianFilter(rawAngle);


    // =================================
    // LOW PASS FILTER
    // =================================

    if (!angleFilterInitialized) {

        filteredAngle = medianAngle;

        angleFilterInitialized = true;
    }

    filteredAngle = 0.15 * filteredAngle + 0.85 * medianAngle;

    // =================================
    // GYROSCOPE ANGULAR VELOCITY
    // =================================

    tiltGyroRate = (gy - gyroYBias) * GYRO_DIRECTION;

    // =================================
    // COMPLEMENTARY FILTER
    // =================================

    if (!fusionInitialized) {

        fusedAngle = filteredAngle;

        lastFusionTime = now;

        fusionInitialized = true;
    }

    else {

        float dt = (now - lastFusionTime) / 1000.0f;

        lastFusionTime = now;

        if (dt > 0.0f && dt <= 0.1f) {

            complementaryAlpha =
                FILTER_TIME_CONSTANT /
                (FILTER_TIME_CONSTANT + dt);

            // Gyroscope integration
            float gyroAngle =
                fusedAngle + tiltGyroRate * dt;

            // Accelerometer correction
            float angleError = filteredAngle - gyroAngle;

            // Correct angle wrapping
            while (angleError > 180) {
                angleError -= 360;
            }

            while (angleError < -180) {
                angleError += 360;
            }

            // Complementary fusion
            fusedAngle =
                gyroAngle +
                (1.0f - complementaryAlpha) * angleError;
        }

        else {

            fusedAngle = filteredAngle;
        }
    }


    // =================================
    // FINAL TILT ANGLE
    // =================================

    tiltAngle = fusedAngle - TILT_OFFSET;

    while (tiltAngle > 180) {
        tiltAngle -= 360;
    }

    while (tiltAngle < -180) {
        tiltAngle += 360;
    }


    lastSensorSuccess = now;
    sensorSequence++;

    static unsigned long lastPrint = 0;

    if (now - lastPrint >= 200) {
        lastPrint = now;
    }
}

void motorStop() {

    analogWrite(MOTOR_PWM, 0);
    digitalWrite(MOTOR_PWM, LOW);

    motorActive = false;
}

void motorForward() {

    digitalWrite(MOTOR_DIR, LOW);

    analogWrite(MOTOR_PWM, currentSpeed);

    motorActive = true;
    motorForwardDirection = true;
}

void motorReverse() {

    digitalWrite(MOTOR_DIR, HIGH);

    analogWrite(MOTOR_PWM, currentSpeed);

    motorActive = true;
    motorForwardDirection = false;
}

// SAFETY TRIP
void safetyTrip(const char* reason) {

    motorStop();

    targetTiltAngle = 0.0;

    resetPID();

    pidLastSensorSequence = sensorSequence;

}

// SERVO POSITION

void setServoAngle(int angle) {

    angle = constrain(
        angle,
        SERVO_MIN,
        SERVO_MAX
    );

    servoAngle = angle;

    steeringServo.write(servoAngle);
}

void steeringLeft() {

    targetTiltAngle = STEERING_TILT_ANGLE;

    pidIntegral = 0;
    pidLastSensorSequence = sensorSequence;
}

void steeringRight() {

    targetTiltAngle = -STEERING_TILT_ANGLE;

    pidIntegral = 0;
    pidLastSensorSequence = sensorSequence;
}

void steeringStop() {

    targetTiltAngle = 0.0;

    pidIntegral = 0;
    pidLastSensorSequence = sensorSequence;
}

// AUTOMATIC PID STEERING


void automaticSteering() {

    unsigned long now = millis();

    // Only calculate PID using a new sensor sample
    if (sensorSequence == pidLastSensorSequence) {
        return;
    }

    pidLastSensorSequence = sensorSequence;

    // Calculate actual elapsed time
    float dt = (now - lastPIDUpdate) / 1000.0f;

    lastPIDUpdate = now;

    // Reject abnormal timing
    if (dt <= 0.0f || dt > 0.1f) {
        resetPID();
        pidLastSensorSequence = sensorSequence;
        return;
    }

    // Calculate error
    pidError = tiltAngle - targetTiltAngle;

    if (fabs(pidError) < liveDeadband) {
        pidError = 0.0f;
    }

    // Proportional term
    pidP = liveKp * pidError;

    // Candidate integral
    float candidateIntegral = pidIntegral + pidError * dt;

    candidateIntegral = constrain(
        candidateIntegral,
        -PID_INTEGRAL_LIMIT,
        PID_INTEGRAL_LIMIT
    );

    float candidateI = liveKi * candidateIntegral;

    // Derivative feedback
    pidD = liveKd * tiltGyroRate;

    // Check output saturation before accepting integration
    float candidateOutput =
        (pidP + candidateI + pidD) * PID_DIRECTION;

    float integralEffect =
        liveKi * pidError * PID_DIRECTION;

    bool saturatedHigh =
        candidateOutput > PID_OUTPUT_LIMIT;

    bool saturatedLow =
        candidateOutput < -PID_OUTPUT_LIMIT;

    // Prevent integral windup
    if (
        !((saturatedHigh && integralEffect > 0) ||
          (saturatedLow && integralEffect < 0))
    ) {
        pidIntegral = candidateIntegral;
    }

    // Final integral term
    pidI = liveKi * pidIntegral;

    // Calculate PID output
    pidOutput = (
        pidP + pidI + pidD
    ) * PID_DIRECTION;

    // Limit output
    pidOutput = constrain(
        pidOutput,
        -PID_OUTPUT_LIMIT,
        PID_OUTPUT_LIMIT
    );

    // Convert output to servo target
    float targetAngle =
        SERVO_CENTER + (pidOutput * servoMultiplier);

    targetAngle = constrain(
        targetAngle,
        SERVO_MIN,
        SERVO_MAX
    );

    setServoAngle((int)round(targetAngle));
    
    }

// UPDATE STEERING

void updateSteering() {

    if (sensorOK) {
        automaticSteering();
    }

}

// ROOT PAGE

void handleRoot() {
    server.send(
        200,
        "text/html",
        webpage
    );
}

// ANGLE ENDPOINT

void handleAngle() {

    if (!sensorOK) {

        server.send(
            503,
            "text/plain",
            "SENSOR ERROR"
        );

        return;
    }

    server.send(
        200,
        "text/plain",
        String(tiltAngle, 2)
    );
}

// COMMAND HANDLER
void handleCommand() {

    String command = server.arg("value");

    if (command == "stop") {

        motorStop();
        lastMotorCommand = millis();

    }

    else if (command == "forward") {

        lastMotorCommand = millis();
        motorForward();

    }

    else if (command == "reverse") {

        lastMotorCommand = millis();
        motorReverse();

    }

    else if (command == "left") {

        steeringLeft();

    }

    else if (command == "right") {

        steeringRight();

    }

    else if (command == "steerStop") {

        steeringStop();

    }

    else if (command == "estop") {

        motorStop();
        steeringStop();

    }

    else {

        server.send(400, "text/plain", "Unknown command");
        return;

    }

    server.send(200, "text/plain", "OK");

}

// MOTOR SPEED
void handleSpeed() {

    int percent = server.arg("value").toInt();

    percent = constrain(percent, 1, 100);

    currentSpeed = map(
        percent,
        1,
        100,
        MOTOR_MIN_SPEED,
        MOTOR_MAX_SPEED
    );

    if (motorActive) {
        analogWrite(MOTOR_PWM, currentSpeed);
    }

    server.send(200, "text/plain", "OK");
}

// SETUP

void setup() {

    loadPIDSettings();

    fusedAngle = 0;

    fusionInitialized = false;

    lastFusionTime = millis();

    // MOTOR INITIALIZATION

    pinMode(MOTOR_PWM, OUTPUT);
    pinMode(MOTOR_DIR, OUTPUT);

    digitalWrite(MOTOR_DIR, LOW);
    digitalWrite(MOTOR_PWM, LOW);

    motorActive = false;
    motorForwardDirection = true;

    // SERVO INITIALIZATION

    steeringServo.setPeriodHertz(50);

    steeringServo.attach(
        SERVO_PIN,
        SERVO_MIN_PULSE,
        SERVO_MAX_PULSE
    );

    servoAngle = SERVO_CENTER;

    steeringServo.write(SERVO_CENTER);

    sensorSequence = 0;
    pidLastSensorSequence = 0;

    delay(1000);

    // SENSOR INITIALIZATION

    initializeSensor();

    if (sensorOK) {
        calibrateGyro();
    }

    resetPID();

    // WIFI ACCESS POINT

    WiFi.mode(WIFI_AP);

    bool wifiOK = WiFi.softAP(
        WIFI_SSID,
        WIFI_PASSWORD,
        6,
        0,
        4
    );

    angleSampleIndex = 0;
    angleSampleCount = 0;

    angleFilterInitialized = false;

    for (int i = 0; i < MEDIAN_WINDOW; i++) {
        angleSamples[i] = 0;
    }

    filteredAngle = 0;

    delay(1000);

    // WEB SERVER

    server.on("/", HTTP_GET, handleRoot);

    server.on("/angle", HTTP_GET, handleAngle);

    server.on("/cmd", HTTP_GET, handleCommand);

    server.on("/speed", HTTP_GET, handleSpeed);

    server.on("/pid", HTTP_GET, handlePID);

    server.on("/setpid", HTTP_GET, handleSetPID);

    server.begin();

    // INITIAL TIMERS

    unsigned long now = millis();

    lastMotorCommand = now;

    lastSensorUpdate = now;

    lastSensorSuccess = now;

    lastPIDUpdate = now;

}

// MAIN LOOP
void loop() {

    server.handleClient();

    updateSensor();

    // Steering control
    updateSteering();

    // Motor command timeout
    if (
        motorActive &&
        millis() - lastMotorCommand > MOTOR_TIMEOUT
    ) {

        motorStop();
    }
}