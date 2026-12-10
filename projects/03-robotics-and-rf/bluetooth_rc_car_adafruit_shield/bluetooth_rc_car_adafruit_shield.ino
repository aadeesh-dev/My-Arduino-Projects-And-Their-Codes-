/*
  ==============================================================================
  PROJECT: Bluetooth RC Car (Adafruit Motor Shield v1 Edition)
  BOARD:   Arduino Uno / Mega + L293D Adafruit Motor Shield v1
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  An HC-05 Bluetooth module receives single-character movement commands from
  a smartphone Bluetooth RC Controller app at 9600 baud. The Arduino drives 4 DC
  motors through the stacked L293D Motor Shield (M1-M4) to move forward,
  backward, spin left/right, or curve diagonally (I, J, K, M).

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino / Motor Shield
  ------------------------------------------------------------------------------
  Motor Shield             -> Stack directly on top of Arduino Uno
  Left Rear / Front Motors -> Shield M1 & M2 screw terminals
  Right Rear / Front Motors-> Shield M3 & M4 screw terminals
  External Motor Battery   -> Shield EXT_PWR (+ and -) screw terminals (7-12V)
  HC-05 VCC                -> Shield 5V header
  HC-05 GND                -> Shield GND header
  HC-05 TX                 -> Arduino Pin 0 (RX)  [Disconnect while uploading!]
  HC-05 RX                 -> Arduino Pin 1 (TX)  [Use 1k+2k voltage divider to 3.3V]
  ------------------------------------------------------------------------------
  BLUETOOTH COMMANDS:
  - 'F' = Forward      | 'B' = Backward
  - 'L' = Spin Left    | 'R' = Spin Right
  - 'J' = Forward-Left | 'I' = Forward-Right
  - 'M' = Back-Left    | 'K' = Back-Right
  - 'T' = Stop all motors

  REQUIRED LIBRARIES (Install from Arduino Library Manager):
  - Adafruit Motor Shield library (v1 - AFMotor)
  ==============================================================================
*/

#include <AFMotor.h> // Adafruit Motor Shield v1 library for L293D motor channels M1-M4

// Create 4 DC motor objects on channels 1, 2, 3, 4 running at 1 kHz PWM frequency
AF_DCMotor motor1(1, MOTOR12_1KHZ); // Left Motor 1
AF_DCMotor motor2(2, MOTOR12_1KHZ); // Left Motor 2
AF_DCMotor motor3(3, MOTOR34_1KHZ); // Right Motor 1
AF_DCMotor motor4(4, MOTOR34_1KHZ); // Right Motor 2

int commandChar;     // Stores the latest single character received from Bluetooth
int motorSpeed = 255; // Motor PWM speed (0 = stopped, 255 = full speed)

void setup() {
  // Start Serial communication at 9600 baud (default baud rate of HC-05 module)
  Serial.begin(9600);
}

void loop() {
  // Check if at least 1 byte has arrived from the HC-05 Bluetooth module
  if (Serial.available() > 0) {
    commandChar = Serial.read(); // Read the incoming command character

    Stop(); // Briefly release motors before switching direction

    if (commandChar == 'F') {
      forward();
    } else if (commandChar == 'B') {
      back();
    } else if (commandChar == 'L') {
      left();
    } else if (commandChar == 'R') {
      right();
    } else if (commandChar == 'I') {
      topright();
    } else if (commandChar == 'J') {
      topleft();
    } else if (commandChar == 'K') {
      bottomright();
    } else if (commandChar == 'M') {
      bottomleft();
    } else if (commandChar == 'T') {
      Stop();
    }
  }
}

// Drive all 4 motors forward at full configured speed
void forward() {
  motor1.setSpeed(motorSpeed);
  motor1.run(FORWARD);
  motor2.setSpeed(motorSpeed);
  motor2.run(FORWARD);
  motor3.setSpeed(motorSpeed);
  motor3.run(FORWARD);
  motor4.setSpeed(motorSpeed);
  motor4.run(FORWARD);
}

// Drive all 4 motors in reverse
void back() {
  motor1.setSpeed(motorSpeed);
  motor1.run(BACKWARD);
  motor2.setSpeed(motorSpeed);
  motor2.run(BACKWARD);
  motor3.setSpeed(motorSpeed);
  motor3.run(BACKWARD);
  motor4.setSpeed(motorSpeed);
  motor4.run(BACKWARD);
}

// Tank-turn left: left side spins backward while right side spins forward
void left() {
  motor1.setSpeed(motorSpeed);
  motor1.run(BACKWARD);
  motor2.setSpeed(motorSpeed);
  motor2.run(BACKWARD);
  motor3.setSpeed(motorSpeed);
  motor3.run(FORWARD);
  motor4.setSpeed(motorSpeed);
  motor4.run(FORWARD);
}

// Tank-turn right: left side spins forward while right side spins backward
void right() {
  motor1.setSpeed(motorSpeed);
  motor1.run(FORWARD);
  motor2.setSpeed(motorSpeed);
  motor2.run(FORWARD);
  motor3.setSpeed(motorSpeed);
  motor3.run(BACKWARD);
  motor4.setSpeed(motorSpeed);
  motor4.run(BACKWARD);
}

// Gentle curve forward-left: slow down the right-side motors relative to left
void topleft() {
  motor1.setSpeed(motorSpeed);
  motor1.run(FORWARD);
  motor2.setSpeed(motorSpeed);
  motor2.run(FORWARD);
  motor3.setSpeed(motorSpeed / 3.1);
  motor3.run(FORWARD);
  motor4.setSpeed(motorSpeed / 3.1);
  motor4.run(FORWARD);
}

// Gentle curve forward-right: slow down the left-side motors relative to right
void topright() {
  motor1.setSpeed(motorSpeed / 3.1);
  motor1.run(FORWARD);
  motor2.setSpeed(motorSpeed / 3.1);
  motor2.run(FORWARD);
  motor3.setSpeed(motorSpeed);
  motor3.run(FORWARD);
  motor4.setSpeed(motorSpeed);
  motor4.run(FORWARD);
}

// Gentle curve backward-left
void bottomleft() {
  motor1.setSpeed(motorSpeed);
  motor1.run(BACKWARD);
  motor2.setSpeed(motorSpeed);
  motor2.run(BACKWARD);
  motor3.setSpeed(motorSpeed / 3.1);
  motor3.run(BACKWARD);
  motor4.setSpeed(motorSpeed / 3.1);
  motor4.run(BACKWARD);
}

// Gentle curve backward-right
void bottomright() {
  motor1.setSpeed(motorSpeed / 3.1);
  motor1.run(BACKWARD);
  motor2.setSpeed(motorSpeed / 3.1);
  motor2.run(BACKWARD);
  motor3.setSpeed(motorSpeed);
  motor3.run(BACKWARD);
  motor4.setSpeed(motorSpeed);
  motor4.run(BACKWARD);
}

// Coast all 4 motors to a stop
void Stop() {
  motor1.setSpeed(0);
  motor1.run(RELEASE);
  motor2.setSpeed(0);
  motor2.run(RELEASE);
  motor3.setSpeed(0);
  motor3.run(RELEASE);
  motor4.setSpeed(0);
  motor4.run(RELEASE);
}
