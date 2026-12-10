/*
  ==============================================================================
  PROJECT: Touchless Smart Ultrasonic Dustbin (FSM + Servo Easing + Hold Extend)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner -> Intermediate Robotics Motion Control
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - Non-Blocking Motion FSM (`CLOSED` -> `OPENING` -> `OPEN_HOLD` -> `CLOSING`):
    - Smoothly ramps the lid servo 2 degrees per step (no jarring lid slams!).
    - Dynamic Hold Extension: While your hand remains within 30 cm, the 3-second
      timer keeps resetting so the lid NEVER closes on your fingers!
    - Instant Interrupt Re-Open: If you wave your hand while the lid is closing,
      it immediately reverses smoothly back to open!
  - 3-Sample Median Filter prevents random dustbin lid flutters.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  HC-SR04 VCC / GND        -> 5V / GND
  HC-SR04 TRIG / ECHO      -> Digital Pin 9 / Digital Pin 8
  Servo Signal (Orange)    -> Digital Pin 3 (PWM)
  Servo VCC (Red) / GND    -> 5V / GND
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  - Servo (built into the Arduino IDE).
  ==============================================================================
*/

#include <Servo.h>

const uint8_t TRIG_PIN = 9;
const uint8_t ECHO_PIN = 8;
const uint8_t SERVO_PIN = 3;

const int LID_CLOSED_ANGLE = 0;
const int LID_OPEN_ANGLE = 90;
const int TRIGGER_DISTANCE_CM = 30;
const unsigned long HOLD_OPEN_MS = 3000UL;
const unsigned long SERVO_STEP_MS = 12UL;

enum LidState {
  LID_CLOSED,
  LID_OPENING,
  LID_OPEN_HOLD,
  LID_CLOSING
};

Servo lidServo;
LidState lidState = LID_CLOSED;
int currentAngle = LID_CLOSED_ANGLE;
unsigned long lastServoStepAt = 0;
unsigned long lastHandSeenAt = 0;
unsigned long lastScanAt = 0;
bool handDetected = false;

int pingSingleCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 20000UL);
  if (duration == 0) return -1;
  int cm = (int)((duration * 0.0343f) / 2.0f);
  return (cm >= 2 && cm <= 250) ? cm : -1;
}

int pingMedian3Cm() {
  int a = pingSingleCm(); delay(6);
  int b = pingSingleCm(); delay(6);
  int c = pingSingleCm();
  if (a < 0) a = 999;
  if (b < 0) b = 999;
  if (c < 0) c = 999;
  int med = max(min(a, b), min(max(a, b), c));
  return (med >= 998) ? -1 : med;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  lidServo.attach(SERVO_PIN);
  lidServo.write(LID_CLOSED_ANGLE);
  Serial.println(F("[INIT] Smart Ultrasonic Dustbin FSM Ready."));
}

void loop() {
  unsigned long now = millis();

  // 1. Scan ultrasonic sensor every 60 ms
  if (now - lastScanAt >= 60UL) {
    lastScanAt = now;
    int distCm = pingMedian3Cm();
    handDetected = (distCm > 0 && distCm <= TRIGGER_DISTANCE_CM);
    if (handDetected) {
      lastHandSeenAt = now;
    }
  }

  // 2. Finite State Machine for smooth lid actuation
  switch (lidState) {
    case LID_CLOSED:
      if (handDetected) {
        lidState = LID_OPENING;
        Serial.println(F("[LID] Hand detected -> Opening smoothly..."));
      }
      break;

    case LID_OPENING:
      if (now - lastServoStepAt >= SERVO_STEP_MS) {
        lastServoStepAt = now;
        currentAngle = min(LID_OPEN_ANGLE, currentAngle + 2);
        lidServo.write(currentAngle);
        if (currentAngle >= LID_OPEN_ANGLE) {
          lidState = LID_OPEN_HOLD;
          lastHandSeenAt = now;
          Serial.println(F("[LID] Open (3s hold timer active)."));
        }
      }
      break;

    case LID_OPEN_HOLD:
      // Automatically extends while hand stays in front of sensor!
      if (!handDetected && (now - lastHandSeenAt >= HOLD_OPEN_MS)) {
        lidState = LID_CLOSING;
        Serial.println(F("[LID] Timeout reached -> Closing smoothly..."));
      }
      break;

    case LID_CLOSING:
      if (handDetected) {
        // Safety reverse: reopen immediately if user approaches while closing
        lidState = LID_OPENING;
        Serial.println(F("[LID] Hand returned mid-close -> Re-opening!"));
      } else if (now - lastServoStepAt >= SERVO_STEP_MS) {
        lastServoStepAt = now;
        currentAngle = max(LID_CLOSED_ANGLE, currentAngle - 2);
        lidServo.write(currentAngle);
        if (currentAngle <= LID_CLOSED_ANGLE) {
          lidState = LID_CLOSED;
          Serial.println(F("[LID] Closed."));
        }
      }
      break;
  }
}
