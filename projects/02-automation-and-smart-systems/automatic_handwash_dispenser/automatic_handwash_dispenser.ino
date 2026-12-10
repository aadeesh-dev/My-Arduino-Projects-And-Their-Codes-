/*
  ==============================================================================
  PROJECT: Touchless Handwash Dispenser (FSM + Anti-Drain Cutoff + Median DSP)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner -> Advanced Embedded Safety FSM
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - Finite State Machine (IDLE -> DEBOUNCE_HAND -> DISPENSING -> COOLDOWN):
    Prevents false triggers from passing shadows and enforces a single clean
    dose per hand presentation.
  - Anti-Drain Safety Cutoff (MAX_DISPENSE_MS = 2000 ms): If someone leaves a
    cup or hand permanently under the nozzle, the pump automatically shuts OFF
    after 2 seconds and waits until the hand is removed before re-arming!
  - 3-Sample Median Ultrasonic Filter: Rejects noisy HC-SR04 acoustic spikes.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  HC-SR04 VCC              -> 5V
  HC-SR04 GND              -> GND
  HC-SR04 TRIG             -> Digital Pin 9
  HC-SR04 ECHO             -> Digital Pin 8
  Relay Module VCC / GND   -> 5V / GND
  Relay Module IN (Signal) -> Digital Pin 10
  External Battery (+)     -> Relay COM -> Relay NO -> Pump (+) -> Battery (-)
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

#define TRIG_PIN 9
#define ECHO_PIN 8
#define RELAY_PIN 10

// Distance hysteresis & timing constants
const float TRIGGER_CM = 15.0f;            // Hand detected closer than 15 cm
const float RELEASE_CM = 22.0f;            // Hand considered removed past 22 cm
const unsigned long HAND_CONFIRM_MS = 120; // Hand must stay present 120ms to start
const unsigned long MAX_DISPENSE_MS = 2000;// Max pump runtime per dose (safety cutoff)
const unsigned long COOLDOWN_MS = 1200;    // Minimum pause before next dose

enum DispenserState {
  STATE_IDLE,
  STATE_CONFIRMING_HAND,
  STATE_DISPENSING,
  STATE_WAIT_HAND_REMOVAL,
  STATE_COOLDOWN
};

DispenserState state = STATE_IDLE;
unsigned long stateEnteredAt = 0;
unsigned long lastSampleAt = 0;

float pingSingleCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 20000UL);
  if (duration == 0) return -1.0f;
  float cm = (duration * 0.0343f) / 2.0f;
  return (cm >= 2.0f && cm <= 200.0f) ? cm : -1.0f;
}

// Fast 3-sample median filter rejects single-ping acoustic outliers
float pingMedian3Cm() {
  float a = pingSingleCm(); delay(8);
  float b = pingSingleCm(); delay(8);
  float c = pingSingleCm();
  if (a < 0) a = 999.0f;
  if (b < 0) b = 999.0f;
  if (c < 0) c = 999.0f;
  // Return median of (a, b, c)
  float med = max(min(a, b), min(max(a, b), c));
  return (med >= 998.0f) ? -1.0f : med;
}

void setPump(bool on) {
  digitalWrite(RELAY_PIN, on ? HIGH : LOW);
}

void transitionTo(DispenserState nextState, unsigned long now) {
  state = nextState;
  stateEnteredAt = now;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  setPump(false); // Safety: pump OFF on boot

  Serial.println(F("[INIT] Touchless Dispenser FSM Ready."));
}

void loop() {
  unsigned long now = millis();
  if (now - lastSampleAt < 40UL) return; // Deterministic ~25 Hz control loop
  lastSampleAt = now;

  float distCm = pingMedian3Cm();
  bool handPresent = (distCm > 0.0f && distCm < TRIGGER_CM);
  bool handCleared = (distCm < 0.0f || distCm > RELEASE_CM);

  switch (state) {
    case STATE_IDLE:
      setPump(false);
      if (handPresent) {
        transitionTo(STATE_CONFIRMING_HAND, now);
      }
      break;

    case STATE_CONFIRMING_HAND:
      if (!handPresent) {
        transitionTo(STATE_IDLE, now); // False transient; abort
      } else if (now - stateEnteredAt >= HAND_CONFIRM_MS) {
        setPump(true);
        Serial.print(F("[DISPENSE] Hand confirmed at "));
        Serial.print(distCm, 1);
        Serial.println(F(" cm -> Pump ON"));
        transitionTo(STATE_DISPENSING, now);
      }
      break;

    case STATE_DISPENSING:
      // Stop immediately if hand pulls away OR safety max dose time expires
      if (handCleared) {
        setPump(false);
        Serial.println(F("[STOP] Hand removed -> Cooldown"));
        transitionTo(STATE_COOLDOWN, now);
      } else if (now - stateEnteredAt >= MAX_DISPENSE_MS) {
        setPump(false);
        Serial.println(F("[SAFETY] Max dose reached -> Remove hand to re-arm"));
        transitionTo(STATE_WAIT_HAND_REMOVAL, now);
      }
      break;

    case STATE_WAIT_HAND_REMOVAL:
      setPump(false);
      if (handCleared) {
        transitionTo(STATE_COOLDOWN, now);
      }
      break;

    case STATE_COOLDOWN:
      setPump(false);
      if (now - stateEnteredAt >= COOLDOWN_MS) {
        Serial.println(F("[READY] Dispenser re-armed."));
        transitionTo(STATE_IDLE, now);
      }
      break;
  }
}
