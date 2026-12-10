/*
  ==============================================================================
  PROJECT: Automatic Sunrise Wake-Up Alarm (EMA Filter + Persistence FSM)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Intermediate Embedded State Machine & Signal Conditioning
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - 8x Oversampled ADC + EMA Light Smoothing: Eliminates analog jitter.
  - Time-Qualified Persistence Guards:
      * Morning light must stay below `LIGHT_THRESHOLD` (100) continuously for
        3 seconds before alarming (brief phone/flashlight beams won't wake you!).
      * Nighttime darkness must stay above `DARK_THRESHOLD` (700) continuously
        for 5 seconds before resetting the daily lockout.
  - Explicit 3-State FSM (`ARMED` -> `RINGING` -> `DISMISSED_TODAY`) with
    non-blocking double-beep cadence and clean edge-triggered button debouncing.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  LDR Leg 1                -> 5V
  LDR Leg 2                -> Analog Pin A0 AND 10 kOhm resistor to GND
  Active Buzzer (+) / (-)  -> Digital Pin 10 / GND
  Dismiss Pushbutton       -> Digital Pin 2 <-> GND (uses internal INPUT_PULLUP)
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

const uint8_t LDR_PIN = A0;
const uint8_t BUZZER_PIN = 10;
const uint8_t BUTTON_PIN = 2;

const int LIGHT_THRESHOLD = 100;               // Sunrise threshold
const int DARK_THRESHOLD = 700;                // Night reset threshold
const unsigned long SUNRISE_CONFIRM_MS = 3000; // Must stay bright 3s to alarm
const unsigned long NIGHT_CONFIRM_MS = 5000;   // Must stay dark 5s to reset
const unsigned long BUTTON_DEBOUNCE_MS = 50;

enum AlarmState {
  STATE_ARMED,
  STATE_RINGING,
  STATE_DISMISSED_TODAY
};

AlarmState alarmState = STATE_ARMED;
float filteredLight = 1023.0f;

unsigned long conditionStartAt = 0;
bool conditionPending = false;
unsigned long lastSampleAt = 0;
unsigned long lastBeepAt = 0;
bool buzzerOn = false;

bool lastBtnReading = HIGH;
unsigned long lastBtnChangeAt = 0;

int readOversampledADC(uint8_t pin) {
  long sum = 0;
  for (uint8_t i = 0; i < 8; i++) sum += analogRead(pin);
  return (int)(sum / 8);
}

bool checkButtonPressedEdge(unsigned long now) {
  bool raw = digitalRead(BUTTON_PIN);
  if (raw != lastBtnReading) {
    lastBtnChangeAt = now;
    lastBtnReading = raw;
  }
  static bool handledPress = false;
  if (now - lastBtnChangeAt >= BUTTON_DEBOUNCE_MS) {
    if (raw == LOW && !handledPress) {
      handledPress = true;
      return true;
    } else if (raw == HIGH) {
      handledPress = false;
    }
  }
  return false;
}

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  filteredLight = (float)readOversampledADC(LDR_PIN);
  Serial.println(F("[INIT] Sunrise Alarm FSM Armed."));
}

void loop() {
  unsigned long now = millis();

  // 1. Sample LDR at 10 Hz with EMA smoothing
  if (now - lastSampleAt >= 100UL) {
    lastSampleAt = now;
    int raw = readOversampledADC(LDR_PIN);
    filteredLight = (0.20f * raw) + (0.80f * filteredLight);
  }

  // 2. Check debounced dismiss button press
  bool dismissPressed = checkButtonPressedEdge(now);

  // 3. Finite State Machine
  switch (alarmState) {
    case STATE_ARMED:
      if (filteredLight < LIGHT_THRESHOLD) {
        if (!conditionPending) {
          conditionPending = true;
          conditionStartAt = now;
        } else if (now - conditionStartAt >= SUNRISE_CONFIRM_MS) {
          alarmState = STATE_RINGING;
          conditionPending = false;
          Serial.println(F("[SUNRISE] Confirmed! Alarm RINGING."));
        }
      } else {
        conditionPending = false;
      }
      break;

    case STATE_RINGING:
      // Non-blocking beep rhythm (300ms ON / 300ms OFF)
      if (now - lastBeepAt >= 300UL) {
        lastBeepAt = now;
        buzzerOn = !buzzerOn;
        digitalWrite(BUZZER_PIN, buzzerOn ? HIGH : LOW);
      }
      if (dismissPressed) {
        buzzerOn = false;
        digitalWrite(BUZZER_PIN, LOW);
        alarmState = STATE_DISMISSED_TODAY;
        conditionPending = false;
        Serial.println(F("[DISMISSED] Alarm silenced & locked out until night."));
      }
      break;

    case STATE_DISMISSED_TODAY:
      digitalWrite(BUZZER_PIN, LOW);
      if (filteredLight > DARK_THRESHOLD) {
        if (!conditionPending) {
          conditionPending = true;
          conditionStartAt = now;
        } else if (now - conditionStartAt >= NIGHT_CONFIRM_MS) {
          alarmState = STATE_ARMED;
          conditionPending = false;
          Serial.println(F("[RESET] Nighttime confirmed -> Alarm ARMED for tomorrow."));
        }
      } else {
        conditionPending = false;
      }
      break;
  }
}
