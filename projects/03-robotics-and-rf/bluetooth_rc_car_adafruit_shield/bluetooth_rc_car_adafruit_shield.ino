/*
  ==============================================================================
  PROJECT: Bluetooth RC Car (100Hz Ramped AFMotor Shield + Failsafe Watchdog)
  BOARD:   Arduino Uno / Mega + L293D Adafruit Motor Shield v1
  LEVEL:   Intermediate Robotics Control (4WD Differential Drive)
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - 100 Hz Smooth Velocity Ramping: Gradually ramps left/right motor PWM instead
    of slamming all 4 motors at full current simultaneously.
  - 2-Second Bluetooth Link-Loss Failsafe: Stops the rover safely if the phone
    app disconnects or drives out of range!
  - Variable Speed Presets ('0'-'9') + Curved Differential Steering ('I','J','K','M').

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino / Motor Shield
  ------------------------------------------------------------------------------
  Motor Shield             -> Stack directly on top of Arduino Uno
  Left Motors (x2)         -> Shield M1 & M2 screw terminals
  Right Motors (x2)        -> Shield M3 & M4 screw terminals
  External Battery (7-12V) -> Shield EXT_PWR (+ and -) screw terminals
  HC-05 VCC / GND          -> 5V / GND
  HC-05 TX / RX            -> Arduino D0 (RX) / D1 (TX) [Unplug during upload!]
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES (Install from Arduino Library Manager):
  - Adafruit Motor Shield library (v1 - AFMotor)
  ==============================================================================
*/

#include <AFMotor.h>

AF_DCMotor motor1(1, MOTOR12_1KHZ); // Left Front/Rear
AF_DCMotor motor2(2, MOTOR12_1KHZ);
AF_DCMotor motor3(3, MOTOR34_1KHZ); // Right Front/Rear
AF_DCMotor motor4(4, MOTOR34_1KHZ);

const unsigned long CONTROL_PERIOD_MS = 10UL;   // 100 Hz control tick
const unsigned long FAILSAFE_TIMEOUT_MS = 2000UL; // 2s Bluetooth watchdog
const int RAMP_STEP = 18;

int maxSpeed = 255;
int targetLeft = 0, targetRight = 0;
int currentLeft = 0, currentRight = 0;

bool btActive = false;
unsigned long lastCmdTime = 0;
unsigned long lastTickTime = 0;

int slewToward(int current, int target) {
  if (current < target) return min(target, current + RAMP_STEP);
  if (current > target) return max(target, current - RAMP_STEP);
  return current;
}

void driveSide(AF_DCMotor &mA, AF_DCMotor &mB, int signedSpeed) {
  if (signedSpeed > 0) {
    mA.setSpeed(signedSpeed); mA.run(FORWARD);
    mB.setSpeed(signedSpeed); mB.run(FORWARD);
  } else if (signedSpeed < 0) {
    mA.setSpeed(-signedSpeed); mA.run(BACKWARD);
    mB.setSpeed(-signedSpeed); mB.run(BACKWARD);
  } else {
    mA.setSpeed(0); mA.run(RELEASE);
    mB.setSpeed(0); mB.run(RELEASE);
  }
}

void processCommand(char cmd) {
  switch (cmd) {
    case 'F': targetLeft = maxSpeed;       targetRight = maxSpeed;       break;
    case 'B': targetLeft = -maxSpeed;      targetRight = -maxSpeed;      break;
    case 'L': targetLeft = -maxSpeed;      targetRight = maxSpeed;       break;
    case 'R': targetLeft = maxSpeed;       targetRight = -maxSpeed;      break;
    case 'J': targetLeft = maxSpeed;       targetRight = maxSpeed / 3;   break;
    case 'I': targetLeft = maxSpeed / 3;   targetRight = maxSpeed;       break;
    case 'M': targetLeft = -maxSpeed;      targetRight = -maxSpeed / 3;  break;
    case 'K': targetLeft = -maxSpeed / 3;  targetRight = -maxSpeed;      break;
    case 'S':
    case 'T': targetLeft = 0;              targetRight = 0;              break;

    case '0': maxSpeed = 0;   break;
    case '1': maxSpeed = 28;  break;
    case '2': maxSpeed = 56;  break;
    case '3': maxSpeed = 85;  break;
    case '4': maxSpeed = 113; break;
    case '5': maxSpeed = 141; break;
    case '6': maxSpeed = 170; break;
    case '7': maxSpeed = 198; break;
    case '8': maxSpeed = 226; break;
    case '9': maxSpeed = 255; break;
  }
}

void setup() {
  Serial.begin(9600);
  driveSide(motor1, motor2, 0);
  driveSide(motor3, motor4, 0);
}

void loop() {
  unsigned long now = millis();

  while (Serial.available() > 0) {
    btActive = true;
    lastCmdTime = now;
    processCommand((char)Serial.read());
  }

  // Failsafe auto-stop if Bluetooth link drops
  if (btActive && (now - lastCmdTime > FAILSAFE_TIMEOUT_MS)) {
    btActive = false;
    targetLeft = 0;
    targetRight = 0;
  }

  if (now - lastTickTime >= CONTROL_PERIOD_MS) {
    lastTickTime = now;
    currentLeft = slewToward(currentLeft, targetLeft);
    currentRight = slewToward(currentRight, targetRight);
    driveSide(motor1, motor2, currentLeft);
    driveSide(motor3, motor4, currentRight);
  }
}
