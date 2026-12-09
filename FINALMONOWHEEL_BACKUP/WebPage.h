#ifndef WebPage_H
#define WebPage_H

const char webpage[] PROGMEM = R"rawliteral(

<!DOCTYPE html>
<html>

<head>

<meta name="viewport"
content="width=device-width, initial-scale=1,
maximum-scale=1, user-scalable=no">

<title>Monowheel Controller</title>

<style>

/* =========================================
   GENERAL PAGE
   ========================================= */

html, body {
    margin: 0;
    padding: 0;
    width: 100%;
    height: 100%;
    overflow: hidden;
    background: #202124;
    font-family: Arial, sans-serif;
    user-select: none;
    -webkit-user-select: none;
    touch-action: none;
}

.controller {
    width: 100vw;
    height: 100vh;
    display: flex;
    align-items: center;
    justify-content: center;
}

.control-panel {
    position: relative;
    width: 650px;
    height: 300px;
}

/* =========================================
   FORWARD / BACKWARD
   ========================================= */

.vertical-controls {
    position: absolute;
    left: 0;
    top: 0;
    width: 190px;
    height: 300px;
    display: flex;
    flex-direction: column;
    align-items: center;
    justify-content: center;
    gap: 6px;
    z-index: 5;
}

.vertical-button {
    position: relative;
    width: 175px;
    height: 145px;
    border: none;
    outline: none;
    padding: 0;
    margin: 0;

    background: linear-gradient(
        145deg,
        #999da0,
        #666a6d
    );

    box-shadow:
        inset 3px 3px 5px rgba(255,255,255,0.45),
        inset -3px -3px 5px rgba(0,0,0,0.25),
        0 2px 4px rgba(0,0,0,0.20);

    touch-action: none;
    cursor: pointer;
}

.forward {
    clip-path: polygon(
        25% 0%, 75% 0%,
        100% 100%, 0% 100%
    );
}

.backward {
    clip-path: polygon(
        0% 0%, 100% 0%,
        75% 100%, 25% 100%
    );
}

/* =========================================
   LEFT / RIGHT
   ========================================= */

.horizontal-controls {
    position: absolute;
    left: 185px;
    top: 0;
    width: 295px;
    height: 300px;
    display: flex;
    align-items: center;
    justify-content: center;
    gap: 6px;
    z-index: 3;
}

.horizontal-button {
    position: relative;
    width: 145px;
    height: 125px;
    border: none;
    outline: none;
    padding: 0;
    margin: 0;

    background: linear-gradient(
        145deg,
        #aeb2b4,
        #777c80
    );

    box-shadow:
        inset 3px 3px 5px rgba(255,255,255,0.45),
        inset -3px -3px 5px rgba(0,0,0,0.25),
        0 2px 4px rgba(0,0,0,0.20);

    touch-action: none;
    cursor: pointer;
}

.left {
    clip-path: polygon(
        0% 0%, 100% 0%,
        100% 100%, 0% 100%,
        15% 50%
    );
}

.right {
    clip-path: polygon(
        0% 0%, 100% 0%,
        85% 50%, 100% 100%,
        0% 100%
    );
}

/* =========================================
   ARROWS
   ========================================= */

.control-button::after {
    content: "";
    position: absolute;
    left: 50%;
    top: 50%;
    transform: translate(-50%, -50%);
}

.forward::after {
    width: 0;
    height: 0;
    border-left: 18px solid transparent;
    border-right: 18px solid transparent;
    border-bottom: 28px solid #707579;
}

.backward::after {
    width: 0;
    height: 0;
    border-left: 18px solid transparent;
    border-right: 18px solid transparent;
    border-top: 28px solid #707579;
}

.left::after {
    width: 0;
    height: 0;
    border-top: 17px solid transparent;
    border-bottom: 17px solid transparent;
    border-right: 25px solid #707579;
}

.right::after {
    width: 0;
    height: 0;
    border-top: 17px solid transparent;
    border-bottom: 17px solid transparent;
    border-left: 25px solid #707579;
}

/* =========================================
   PRESSED BUTTONS
   ========================================= */

.control-button.pressed {
    background: linear-gradient(
        145deg,
        #8e9396,
        #656a6e
    );

    transform: scale(0.96);
}

.forward.pressed::after {
    border-bottom-color: #dce1e4;
}

.backward.pressed::after {
    border-top-color: #dce1e4;
}

.left.pressed::after {
    border-right-color: #dce1e4;
}

.right.pressed::after {
    border-left-color: #dce1e4;
}

/* =========================================
   SPEED CONTROL
   ========================================= */

.speed-controls {
    position: absolute;
    left: 500px;
    top: 20px;
    width: 70px;
    height: 260px;

    display: flex;
    flex-direction: column;
    align-items: center;
    justify-content: center;

    z-index: 10;
}

#speedSlider {
    appearance: none;
    -webkit-appearance: none;

    width: 220px;
    height: 25px;

    transform: rotate(-90deg);

    background: #ddd;
    border-radius: 20px;
    outline: none;
    touch-action: auto;
}

#speedSlider::-webkit-slider-runnable-track {
    height: 25px;
    background: #ddd;
    border-radius: 20px;
}

#speedSlider::-webkit-slider-thumb {
    -webkit-appearance: none;
    appearance: none;

    width: 40px;
    height: 40px;

    border-radius: 50%;
    background: #707579;
    cursor: pointer;
    margin-top: -7px;
}

#speedSlider::-moz-range-track {
    height: 25px;
    background: #ddd;
    border-radius: 20px;
}

#speedSlider::-moz-range-thumb {
    width: 40px;
    height: 40px;
    border-radius: 50%;
    background: #707579;
    border: none;
}

.speed-value {
    font-size: 18px;
    font-weight: bold;
    margin-top: 120px;
    color: #dce1e4;
}

/* =========================================
   ANGLE DISPLAY
   ========================================= */

.angle-display {
    position: absolute;
    left: 185px;
    top: 5px;
    width: 295px;

    text-align: center;
    color: #dce1e4;
    font-size: 24px;
    font-weight: bold;

    z-index: 10;
}

/* =========================================
   PID SETTINGS BUTTON
   ========================================= */

.pid-open {
    position: fixed;
    top: 12px;
    right: 12px;
    z-index: 100;

    padding: 12px 16px;
    border: none;
    border-radius: 10px;

    background: #45494d;
    color: white;

    font-weight: bold;
    font-size: 14px;

    cursor: pointer;
}

/* =========================================
   PID SETTINGS PANEL
   ========================================= */

.pid-panel {
    display: none;

    position: fixed;
    z-index: 200;

    top: 50%;
    left: 50%;

    transform: translate(-50%, -50%);

    width: min(340px, 88vw);
    max-height: 85vh;

    overflow-y: auto;

    padding: 22px;
    box-sizing: border-box;

    background: #303438;
    color: white;

    border-radius: 16px;

    box-shadow:
        0 5px 30px rgba(0,0,0,0.6);

    touch-action: pan-y;
}

.pid-panel.show {
    display: block;
}

.pid-panel h2 {
    text-align: center;
    margin-top: 0;
    margin-bottom: 25px;
}

.pid-row {
    margin: 18px 0;
}

.pid-row label {
    display: flex;
    justify-content: space-between;
    margin-bottom: 8px;
    font-size: 14px;
}

.pid-row input {
    width: 100%;
    accent-color: #42a5f5;
    touch-action: pan-x;
}

.pid-actions {
    display: flex;
    gap: 10px;
    margin-top: 20px;
}

.pid-actions button {
    flex: 1;
    padding: 12px;
    border: none;
    border-radius: 8px;
    font-weight: bold;
    cursor: pointer;
}

.pid-save {
    background: #299d76;
    color: white;
}

.pid-reset {
    background: #555b60;
    color: white;
}

.pid-close {
    background: #a94444;
    color: white;
}

#pidStatus {
    text-align: center;
    margin-top: 12px;
    font-size: 13px;
    color: #b8d9ff;
}

/* =========================================
   MOBILE SCALING
   ========================================= */

@media (max-width: 700px) {

    .control-panel {
        width: 650px;
        height: 300px;

        transform-origin: center center;

        transform: scale(
            min(
                calc(100vw / 650),
                calc(100vh / 300)
            )
        );
    }

}

</style>

</head>

<body>

<!-- =========================================
     MAIN CONTROLLER
     ========================================= -->

<div class="controller">

    <div class="control-panel">

        <div class="vertical-controls">

            <button
                id="forwardButton"
                class="control-button vertical-button forward"
                aria-label="Forward">
            </button>

            <button
                id="reverseButton"
                class="control-button vertical-button backward"
                aria-label="Backward">
            </button>

        </div>

        <div
            id="angleDisplay"
            class="angle-display">
            0.0°
        </div>

        <div class="horizontal-controls">

            <button
                id="leftButton"
                class="control-button horizontal-button left"
                aria-label="Left">
            </button>

            <button
                id="rightButton"
                class="control-button horizontal-button right"
                aria-label="Right">
            </button>

        </div>

        <div class="speed-controls">

            <input
                id="speedSlider"
                type="range"
                min="1"
                max="100"
                value="70"
                aria-label="Motor speed">

            <div
                id="speedValue"
                class="speed-value">
                70%
            </div>

        </div>

    </div>

</div>

<!-- =========================================
     PID SETTINGS BUTTON
     ========================================= -->

<button
    class="pid-open"
    onclick="togglePID()">

    PID SETTINGS

</button>

<!-- =========================================
     PID SETTINGS PANEL
     ========================================= -->

<div id="pidPanel" class="pid-panel">

    <h2>PID TUNING</h2>

    <div class="pid-row">

        <label>
            Kp
            <span id="kpValue">2.50</span>
        </label>

        <input
            id="kp"
            type="range"
            min="0"
            max="10"
            step="0.05"
            value="2.5">

    </div>

    <div class="pid-row">

        <label>
            Ki
            <span id="kiValue">0.50</span>
        </label>

        <input
            id="ki"
            type="range"
            min="0"
            max="5"
            step="0.05"
            value="0.5">

    </div>

    <div class="pid-row">

        <label>
            Kd
            <span id="kdValue">0.00</span>
        </label>

        <input
            id="kd"
            type="range"
            min="0"
            max="5"
            step="0.05"
            value="0">

    </div>

    <div class="pid-row">

        <label>
            Deadband
            <span id="deadbandValue">1.00</span>
        </label>

        <input
            id="deadband"
            type="range"
            min="0"
            max="5"
            step="0.1"
            value="1">

    </div>

    <div class="pid-row">

        <label>
            Servo multiplier
            <span id="multiplierValue">1.50</span>
        </label>

        <input
            id="multiplier"
            type="range"
            min="0.5"
            max="3"
            step="0.1"
            value="1.5">

    </div>

    <div class="pid-actions">

        <button
            class="pid-save"
            onclick="savePID()">

            SAVE

        </button>

        <button
            class="pid-reset"
            onclick="resetPIDDefaults()">

            RESET

        </button>

    </div>

    <div class="pid-actions">

        <button
            class="pid-close"
            onclick="togglePID()">

            CLOSE

        </button>

    </div>

    <div id="pidStatus">
        Loading settings...
    </div>

</div>

<script>


// =============================================
// PID SETTINGS
// =============================================

const pidDefaults = {
    kp: 0.0,
    ki: 0.0,
    kd: 0.0,
    deadband: 1.0,
    multiplier: 1.0
};

const pidNames = [
    "kp",
    "ki",
    "kd",
    "deadband",
    "multiplier"
];

// =============================================
// OPEN / CLOSE PID PANEL
// =============================================

function togglePID() {

    document
        .getElementById("pidPanel")
        .classList.toggle("show");

}

// =============================================
// UPDATE PID SLIDER LABELS
// =============================================

function updatePIDLabels() {

    pidNames.forEach(function(name) {

        const value = document
            .getElementById(name).value;

        document.getElementById(
            name + "Value"
        ).innerText = Number(value).toFixed(2);

    });

}

pidNames.forEach(function(name) {

    document
        .getElementById(name)
        .addEventListener("input", updatePIDLabels);

});

// =============================================
// LOAD PID SETTINGS FROM ESP32
// =============================================

function loadPID() {

    fetch("/pid", {
        cache: "no-store"
    })

    .then(function(response) {

        if (!response.ok) {
            throw new Error("Load failed");
        }

        return response.json();

    })

    .then(function(data) {

        pidNames.forEach(function(name) {

            if (data[name] !== undefined) {

                document.getElementById(name).value =
                    data[name];

            }

        });

        updatePIDLabels();

        document.getElementById("pidStatus")
            .innerText = "Settings loaded";

    })

    .catch(function(error) {

        document.getElementById("pidStatus")
            .innerText = "Connection error";

    });

}

// =============================================
// SAVE PID SETTINGS TO ESP32
// =============================================

function savePID() {

    const params = new URLSearchParams();

    pidNames.forEach(function(name) {

        params.append(
            name,
            document.getElementById(name).value
        );

    });

    document.getElementById("pidStatus")
        .innerText = "Saving...";

    fetch("/setpid?" + params.toString(), {

        method: "GET",
        cache: "no-store"

    })

    .then(function(response) {

        if (!response.ok) {
            throw new Error("Save failed");
        }

        return response.text();

    })

    .then(function(result) {

        document.getElementById("pidStatus")
            .innerText = "Settings saved successfully!";

    })

    .catch(function(error) {

        document.getElementById("pidStatus")
            .innerText = "Save failed - check connection";

    });

}

// =============================================
// RESET PID DEFAULTS
// =============================================

function resetPIDDefaults() {

    pidNames.forEach(function(name) {

        document.getElementById(name).value =
            pidDefaults[name];

    });

    updatePIDLabels();

    savePID();

}

// LOAD SETTINGS WHEN PAGE OPENS

loadPID();


// =============================================
// MOTOR STATE
// =============================================

let activeMotorCommand = null;
let motorCommandTimer = null;


// =============================================
// STEERING STATE
// =============================================

let activeSteeringCommand = null;
let steeringCommandTimer = null;


// =============================================
// SEND COMMAND TO ESP32
// =============================================

function sendCommand(command) {

    fetch(
        "/cmd?value=" +
        encodeURIComponent(command),

        {
            method: "GET",
            cache: "no-store"
        }

    ).catch(function(error) {

        console.log("Command error:", error);

    });

}


// =============================================
// MOTOR START
// =============================================

function startMotor(command, button) {

    if (
        command !== "forward" &&
        command !== "reverse"
    ) {
        return;
    }

    if (motorCommandTimer !== null) {

        clearInterval(motorCommandTimer);

    }

    document
        .querySelectorAll(".vertical-button")
        .forEach(function(btn) {

            btn.classList.remove("pressed");

        });

    activeMotorCommand = command;

    button.classList.add("pressed");

    sendCommand(command);

    motorCommandTimer = setInterval(function() {

        if (activeMotorCommand !== null) {

            sendCommand(activeMotorCommand);

        }

    }, 150);

}


// =============================================
// MOTOR STOP
// =============================================

function stopMotor() {

    if (activeMotorCommand === null) {
        return;
    }

    activeMotorCommand = null;

    if (motorCommandTimer !== null) {

        clearInterval(motorCommandTimer);

        motorCommandTimer = null;

    }

    document
        .querySelectorAll(".vertical-button")
        .forEach(function(button) {

            button.classList.remove("pressed");

        });

    sendCommand("stop");

}


// =============================================
// MOTOR BUTTON SETUP
// =============================================

function setupMotorButton(button, command) {

    button.addEventListener(
        "pointerdown",
        function(event) {

            event.preventDefault();

            startMotor(command, button);

        }
    );

    button.addEventListener(
        "pointerup",
        function(event) {

            event.preventDefault();

            stopMotor();

        }
    );

    button.addEventListener(
        "pointercancel",
        function(event) {

            event.preventDefault();

            stopMotor();

        }
    );

}


// =============================================
// FORWARD / REVERSE
// =============================================

setupMotorButton(
    document.getElementById("forwardButton"),
    "forward"
);

setupMotorButton(
    document.getElementById("reverseButton"),
    "reverse"
);


// =============================================
// STEERING START
// =============================================

function startSteering(command, button) {

    if (
        command !== "left" &&
        command !== "right"
    ) {
        return;
    }

    if (steeringCommandTimer !== null) {

        clearInterval(steeringCommandTimer);

    }

    document
        .querySelectorAll(".horizontal-button")
        .forEach(function(btn) {

            btn.classList.remove("pressed");

        });

    activeSteeringCommand = command;

    button.classList.add("pressed");

    sendCommand(command);

    steeringCommandTimer = setInterval(function() {

        if (activeSteeringCommand !== null) {

            sendCommand(activeSteeringCommand);

        }

    }, 100);

}


// =============================================
// STEERING STOP
// =============================================

function stopSteering() {

    if (activeSteeringCommand === null) {
        return;
    }

    activeSteeringCommand = null;

    if (steeringCommandTimer !== null) {

        clearInterval(steeringCommandTimer);

        steeringCommandTimer = null;

    }

    document
        .querySelectorAll(".horizontal-button")
        .forEach(function(button) {

            button.classList.remove("pressed");

        });

    sendCommand("steerStop");

}


// =============================================
// STEERING BUTTON SETUP
// =============================================

function setupSteeringButton(button, command) {

    button.addEventListener(
        "pointerdown",
        function(event) {

            event.preventDefault();

            startSteering(command, button);

        }
    );

    button.addEventListener(
        "pointerup",
        function(event) {

            event.preventDefault();

            stopSteering();

        }
    );

    button.addEventListener(
        "pointercancel",
        function(event) {

            event.preventDefault();

            stopSteering();

        }
    );

}


// =============================================
// LEFT / RIGHT
// =============================================

setupSteeringButton(
    document.getElementById("leftButton"),
    "left"
);

setupSteeringButton(
    document.getElementById("rightButton"),
    "right"
);


// =============================================
// SPEED CONTROL
// =============================================

const speedSlider = document.getElementById(
    "speedSlider"
);

const speedValue = document.getElementById(
    "speedValue"
);

speedSlider.addEventListener("input", function(event) {

    event.stopPropagation();

    const value = this.value;

    speedValue.innerText = value + "%";

    fetch(
        "/speed?value=" +
        encodeURIComponent(value),

        {
            method: "GET",
            cache: "no-store"
        }

    ).catch(function(error) {

        console.log("Speed error:", error);

    });

});


// =============================================
// ANGLE DISPLAY
// =============================================

const angleDisplay = document.getElementById(
    "angleDisplay"
);

function updateAngle() {

    fetch("/angle", {
        cache: "no-store"
    })

    .then(function(response) {

        if (!response.ok) {
            throw new Error("Sensor error");
        }

        return response.text();

    })

    .then(function(angle) {

        const value = parseFloat(angle);

        if (!isNaN(value)) {

            angleDisplay.innerText =
                value.toFixed(1) + "\u00B0";

        }

    })

    .catch(function(error) {

        angleDisplay.innerText = "SENSOR ERROR";

    });

}


// UPDATE ANGLE EVERY 100 MS

setInterval(updateAngle, 50);

updateAngle();


// =============================================
// GLOBAL SAFETY
// =============================================

window.addEventListener("blur", function() {

    stopMotor();

    stopSteering();

});

document.addEventListener(
    "visibilitychange",
    function() {

        if (document.hidden) {

            stopMotor();

            stopSteering();

        }

    }
);

</script>

</body>
</html>

)rawliteral";

#endif