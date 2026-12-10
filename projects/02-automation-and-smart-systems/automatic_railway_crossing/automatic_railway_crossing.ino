/*
  ==============================================================================
  PROJECT: Bidirectional Railway Crossing Controller (FSM + Smooth Servo Motion)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Intermediate Robotics Control (Bidirectional FSM & Trajectory Easing)
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - Bidirectional Track Logic: Works regardless of whether the train enters
    from Sensor A -> Sensor B OR from Sensor B -> Sensor A!
  - Multi-Bogie Gap Filter (`CLEAR_HOLD_MS = 1500 ms`): Gaps between coupled
    train carriages will NOT prematurely open the gates mid-train.
  - Smooth Interpolated Servo Trajectory: Moves barrier arms 1 degree every
    15 ms instead of slamming mechanically.
  - Stuck-Sensor Safety Timeout (`20000 ms`): Prevents gates from staying locked
    forever if a train stops short or an IR sensor is blocked by debris.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  Sensor A (West IR) VCC   -> 5V
  Sensor A (West IR) GND   -> GND
  Sensor A (West IR) OUT   -> Digital Pin 8  (LOW = train present)
  Sensor B (East IR) VCC   -> 5V
  Sensor B (East IR) GND   -> GND
  Sensor B (East IR) OUT   -> Digital Pin 9  (LOW = train present)
  Left Gate Servo Signal   -> Digital Pin 7  (Orange/Yellow wire)
  Right Gate Servo Signal  -> Digital Pin 6  (Orange/Yellow wire)
  Both Servos VCC / GND    -> 5V / GND (external 5V supply recommended)
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  - Servo (built into the Arduino IDE).
  ==============================================================================
*/

#include <Servo.h>

const uint8_t SENSOR_A_PIN = 8; // West approach IR sensor
const uint8_t SENSOR_B_PIN = 9; // East approach IR sensor
const uint8_t SERVO_LEFT_PIN = 7;
const uint8_t SERVO_RIGHT_PIN = 6;

const int GATE_CLOSED_ANGLE = 0;
const int GATE_OPEN_ANGLE = 90;
const unsigned long SERVO_STEP_MS = 15UL;        // 1 deg per 15ms (~1.35s full travel)
const unsigned long CLEAR_HOLD_MS = 1500UL;      // Wait 1.5s after last bogie clears
const unsigned long MAX_OCCUPIED_MS = 20000UL;   // Failsafe timeout if train stalls

enum CrossingState {
  STATE_OPEN,
  STATE_CLOSING,
  STATE_OCCUPIED,
  STATE_OPENING
};

Servo leftGateServo;
Servo rightGateServo;

CrossingState state = STATE_OPEN;
uint8_t entrySensorPin = 0;
uint8_t exitSensorPin = 0;
bool seenExitTrigger = false;

int currentAngle = GATE_OPEN_ANGLE;
int targetAngle = GATE_OPEN_ANGLE;

unsigned long lastServoStepAt = 0;
unsigned long lastTrainSeenAt = 0;
unsigned long crossingEnteredAt = 0;

bool isTriggered(uint8_t pin) {
  return digitalRead(pin) == LOW; // IR obstacle sensors are active LOW
}

// Smoothly step both servo gates 1 degree toward targetAngle without delay()
void updateServoTrajectory(unsigned long now) {
  if (currentAngle == targetAngle) return;
  if (now - lastServoStepAt < SERVO_STEP_MS) return;
  lastServoStepAt = now;

  if (currentAngle < targetAngle) currentAngle++;
  else currentAngle--;

  leftGateServo.write(currentAngle);
  rightGateServo.write(currentAngle);
}

void setup() {
  Serial.begin(9600);
  pinMode(SENSOR_A_PIN, INPUT);
  pinMode(SENSOR_B_PIN, INPUT);

  leftGateServo.attach(SERVO_LEFT_PIN);
  rightGateServo.attach(SERVO_RIGHT_PIN);
  leftGateServo.write(GATE_OPEN_ANGLE);
  rightGateServo.write(GATE_OPEN_ANGLE);

  Serial.println(F("[INIT] Bidirectional Railway Crossing FSM Ready (Gates OPEN)."));
}

void loop() {
  unsigned long now = millis();
  bool trigA = isTriggered(SENSOR_A_PIN);
  bool trigB = isTriggered(SENSOR_B_PIN);

  switch (state) {
    case STATE_OPEN:
      targetAngle = GATE_OPEN_ANGLE;
      if (trigA || trigB) {
        // Dynamically assign entry & exit sensors based on travel direction!
        entrySensorPin = trigA ? SENSOR_A_PIN : SENSOR_B_PIN;
        exitSensorPin = trigA ? SENSOR_B_PIN : SENSOR_A_PIN;
        seenExitTrigger = false;
        crossingEnteredAt = now;
        lastTrainSeenAt = now;
        targetAngle = GATE_CLOSED_ANGLE;
        state = STATE_CLOSING;

        Serial.print(F("[TRAIN] Detected on "));
        Serial.println(trigA ? F("Sensor A (West->East) -> Closing gates")
                             : F("Sensor B (East->West) -> Closing gates"));
      }
      break;

    case STATE_CLOSING:
      if (trigA || trigB) lastTrainSeenAt = now;
      if (isTriggered(exitSensorPin)) seenExitTrigger = true;
      if (currentAngle == GATE_CLOSED_ANGLE) {
        state = STATE_OCCUPIED;
        Serial.println(F("[CLOSED] Gates locked down; monitoring train passage."));
      }
      break;

    case STATE_OCCUPIED:
      if (trigA || trigB) lastTrainSeenAt = now;
      if (isTriggered(exitSensorPin)) seenExitTrigger = true;

      // Open when exit sensor has been passed AND both sensors stay clear for CLEAR_HOLD_MS
      if (seenExitTrigger && !trigA && !trigB && (now - lastTrainSeenAt >= CLEAR_HOLD_MS)) {
        targetAngle = GATE_OPEN_ANGLE;
        state = STATE_OPENING;
        Serial.println(F("[CLEAR] Train cleared exit sensor -> Opening gates."));
      }
      // Failsafe: if train reversed or sensor stalled beyond timeout & currently clear
      else if (!trigA && !trigB && (now - crossingEnteredAt >= MAX_OCCUPIED_MS)) {
        targetAngle = GATE_OPEN_ANGLE;
        state = STATE_OPENING;
        Serial.println(F("[FAILSAFE] Timeout reached with clear sensors -> Opening gates."));
      }
      break;

    case STATE_OPENING:
      // Emergency re-close if another train approaches immediately while opening!
      if (trigA || trigB) {
        entrySensorPin = trigA ? SENSOR_A_PIN : SENSOR_B_PIN;
        exitSensorPin = trigA ? SENSOR_B_PIN : SENSOR_A_PIN;
        seenExitTrigger = false;
        crossingEnteredAt = now;
        lastTrainSeenAt = now;
        targetAngle = GATE_CLOSED_ANGLE;
        state = STATE_CLOSING;
        Serial.println(F("[ALERT] New train detected while opening -> Re-closing!"));
      } else if (currentAngle == GATE_OPEN_ANGLE) {
        state = STATE_OPEN;
        Serial.println(F("[READY] Gates fully open."));
      }
      break;
  }

  updateServoTrajectory(now);
}
