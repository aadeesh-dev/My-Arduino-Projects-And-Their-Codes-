/*
  ==============================================================================
  PROJECT: Automatic Railway Crossing Gate Controller
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  Two digital IR obstacle sensors sit on either side of a model railway track:
  - When a train triggers the Entry IR Sensor (LOW), both servo barrier gates
    rotate to 0 degrees (closed) to block road traffic.
  - When the train passes the Exit IR Sensor (LOW), both servo barrier gates
    rotate back to 90 degrees (open) to let vehicles pass.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  Entry IR Sensor VCC      -> 5V
  Entry IR Sensor GND      -> GND
  Entry IR Sensor OUT      -> Digital Pin 8
  Exit IR Sensor VCC       -> 5V
  Exit IR Sensor GND       -> GND
  Exit IR Sensor OUT       -> Digital Pin 9
  Left Gate Servo Signal   -> Digital Pin 7 (Orange/Yellow wire)
  Left Gate Servo VCC      -> 5V (Red wire)
  Left Gate Servo GND      -> GND (Brown/Black wire)
  Right Gate Servo Signal  -> Digital Pin 6 (Orange/Yellow wire)
  Right Gate Servo VCC     -> 5V (Red wire)
  Right Gate Servo GND     -> GND (Brown/Black wire)
  ------------------------------------------------------------------------------
  Note: Most IR obstacle sensor modules output LOW (0V) when an object/train is
  detected in front of them and HIGH (5V) when the track is clear.

  REQUIRED LIBRARIES:
  - Servo (built into the Arduino IDE).
  ==============================================================================
*/

#include <Servo.h> // Built-in Arduino library for controlling hobby servo motors

// Digital pins connected to the two IR train-detection sensors
const int entrySensorPin = 8; // Detects approaching train -> closes gates
const int exitSensorPin = 9;  // Detects departing train -> opens gates

// Servo objects representing the two railway barrier gates
Servo leftGateServo;
Servo rightGateServo;

// Gate angles (adjust if your servo horn is mounted at a different angle)
const int GATE_CLOSED_ANGLE = 0;  // Horizontal barrier across the road
const int GATE_OPEN_ANGLE = 90;   // Raised vertical barrier

void setup() {
  // Start Serial Monitor at 9600 baud to monitor gate events
  Serial.begin(9600);

  // Configure both IR sensor pins as inputs
  pinMode(entrySensorPin, INPUT);
  pinMode(exitSensorPin, INPUT);

  // Attach the two servo motors to their digital control pins
  leftGateServo.attach(7);
  rightGateServo.attach(6);

  // Start with both crossing gates raised (OPEN)
  leftGateServo.write(GATE_OPEN_ANGLE);
  rightGateServo.write(GATE_OPEN_ANGLE);

  Serial.println(F("Automatic Railway Crossing Ready (Gates Open)."));
}

void loop() {
  // Check if the Entry IR sensor detects an incoming train (active LOW)
  if (digitalRead(entrySensorPin) == LOW) {
    leftGateServo.write(GATE_CLOSED_ANGLE);
    rightGateServo.write(GATE_CLOSED_ANGLE);
    Serial.println(F("Train approaching -> Closing railway gates!"));
  }
  // Otherwise, check if the Exit IR sensor detects the train leaving (active LOW)
  else if (digitalRead(exitSensorPin) == LOW) {
    rightGateServo.write(GATE_OPEN_ANGLE);
    leftGateServo.write(GATE_OPEN_ANGLE);
    Serial.println(F("Train cleared crossing -> Opening railway gates!"));
  }

  // Short pause to keep readings steady
  delay(50);
}
