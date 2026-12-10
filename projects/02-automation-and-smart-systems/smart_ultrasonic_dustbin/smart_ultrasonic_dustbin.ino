/*
  ==============================================================================
  PROJECT: Touchless Smart Ultrasonic Dustbin
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  An HC-SR04 ultrasonic sensor mounted on the front of a dustbin detects when
  someone approaches within 30 cm. The Arduino rotates a servo motor attached
  to the lid to 90 degrees (open), waits 3 seconds so trash can be dropped in,
  and then returns the lid to 0 degrees (closed).

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  HC-SR04 VCC              -> 5V
  HC-SR04 GND              -> GND
  HC-SR04 TRIG             -> Digital Pin 9
  HC-SR04 ECHO             -> Digital Pin 8
  Servo Signal (Orange)    -> Digital Pin 3 (PWM pin)
  Servo VCC (Red)          -> 5V
  Servo GND (Brown)        -> GND
  ------------------------------------------------------------------------------
  Note: Compare the pin numbers above with `assets/circuit_diagram.png` (an
  external reference image that used pins 5, 6, 7). Follow the table above
  for this code, or update `trigPin`, `echoPin`, and `servoPin` below to match.

  REQUIRED LIBRARIES:
  - Servo (built into the Arduino IDE).
  ==============================================================================
*/

#include <Servo.h> // Built-in library to control the dustbin lid servo motor

// Pin definitions
const int trigPin = 9;   // HC-SR04 Trigger pin
const int echoPin = 8;   // HC-SR04 Echo pin
const int servoPin = 3;  // Servo motor signal pin

// Lid angle configuration (0-180 degrees valid for standard servos)
const int LID_CLOSED_ANGLE = 0;  // Angle when the dustbin lid is closed
const int LID_OPEN_ANGLE = 90;   // Angle when the dustbin lid is open

// Create a Servo object
Servo lidServo;

// Variables for distance calculation
long duration;
int distance;

void setup() {
  // Start Serial Monitor at 9600 baud for testing and debugging
  Serial.begin(9600);

  // Set ultrasonic pin modes
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Attach the servo to Pin 3 and start with the lid closed
  lidServo.attach(servoPin);
  lidServo.write(LID_CLOSED_ANGLE);

  Serial.println(F("Smart Ultrasonic Dustbin Ready!"));
}

void loop() {
  // 1. Send a 10-microsecond ultrasonic trigger pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 2. Measure the round-trip echo time in microseconds
  duration = pulseIn(echoPin, HIGH);

  // 3. Convert time to distance in centimeters (speed of sound = 0.034 cm/us)
  distance = duration * 0.034 / 2;

  // 4. Print the measured distance to the Serial Monitor
  Serial.print(F("Distance: "));
  Serial.print(distance);
  Serial.println(F(" cm"));

  // 5. Open the lid if a hand or object is within 30 cm (ignore 0/invalid echoes)
  if (distance > 0 && distance <= 30) {
    lidServo.write(LID_OPEN_ANGLE); // Rotate servo to open the lid
    delay(3000);                    // Keep the lid open for 3 seconds
  } else {
    lidServo.write(LID_CLOSED_ANGLE); // Return servo to closed position
  }

  // Brief pause before taking the next measurement
  delay(100);
}
