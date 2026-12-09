#ifndef CONFIG_H
#define CONFIG_H

// WIFI

#define WIFI_SSID "MONOWHEEL"
#define WIFI_PASSWORD "monowheel123"

// PINS

#define SERVO_PIN 4
#define MOTOR_PWM 13
#define MOTOR_DIR 14
#define SENSOR_SDA 16
#define SENSOR_SCL 17

// LSM6DS3 SENSOR

#define SENSOR_ADDRESS 0x6B

#define SENSOR_INTERVAL 5

#define TILT_ANGLE_SOURCE 1

#define TILT_OFFSET 0.0

// MG946R SERVO

#define SERVO_CENTER 90

#define SERVO_LEFT_LIMIT  180
#define SERVO_RIGHT_LIMIT 0

#define SERVO_MIN 20
#define SERVO_MAX 160

#define SERVO_MIN_PULSE 400
#define SERVO_MAX_PULSE 2500

#define MANUAL_STEER_OFFSET 40

#define STEERING_INTERVAL 5
#define STEERING_TIMEOUT 1000

// MOTOR DRIVER

#define MOTOR_MIN_SPEED 77
#define MOTOR_MAX_SPEED 255

#define MOTOR_TIMEOUT 300
// PID BALANCE

#define STEERING_TILT_ANGLE 15.0

#define PID_KP 0.0
#define PID_KI 0.0
#define PID_KD 0.0

#define PID_INTERVAL 10

#define PID_INTEGRAL_LIMIT 5.0
#define PID_OUTPUT_LIMIT 40.0

#define PID_DEADBAND 1.0

#define PID_DIRECTION 1.0
#define GYRO_DIRECTION 1.0

#endif
