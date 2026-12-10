/*
  ==============================================================================
  PROJECT: Rain Detection Alarm (Oversampled EMA + Schmitt Hysteresis)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner -> Intermediate Signal Processing
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - 8x Oversampled ADC Averaging + Exponential Moving Average (EMA): Eliminates
    random ADC electrical noise so false rain alerts never occur.
  - Schmitt Trigger Hysteresis Deadband:
      - Activates alarm when filtered wetness drops BELOW `WET_THRESHOLD` (300).
      - Clears alarm only when sensor dries ABOVE `DRY_THRESHOLD` (420).
      This 120-count hysteresis band completely prevents rapid buzzer chatter!
  - Non-blocking rhythmic double-chirp alarm pattern using `millis()`.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  Rain Sensor Module VCC   -> 5V
  Rain Sensor Module GND   -> GND
  Rain Sensor Module AO    -> Analog Pin A0 (Analog Output)
  Rain Sensor Plate        -> Comparator PCB 2-pin header (either direction)
  Active Buzzer (+)        -> Digital Pin 9
  Active Buzzer (-)        -> GND
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

const uint8_t RAIN_SENSOR_PIN = A0;
const uint8_t BUZZER_PIN = 9;

// Schmitt Trigger Hysteresis thresholds (0 = submerged, 1023 = bone dry)
const int WET_THRESHOLD = 300; // Alarm turns ON below 300
const int DRY_THRESHOLD = 420; // Alarm turns OFF above 420 (120-unit deadband)

const float EMA_ALPHA = 0.20f;           // Smoothing factor (0.2 = smooth, responsive)
const unsigned long SAMPLE_MS = 100UL;   // 10 Hz sensor sampling
const unsigned long TELEMETRY_MS = 1000UL;

float filteredValue = 1023.0f;
bool isRaining = false;

unsigned long lastSampleAt = 0;
unsigned long lastTelemetryAt = 0;
unsigned long lastBeepToggleAt = 0;
bool buzzerOn = false;

// Read 8 consecutive ADC samples and average them to suppress electrical noise
int readOversampledADC(uint8_t pin) {
  long sum = 0;
  for (uint8_t i = 0; i < 8; i++) {
    sum += analogRead(pin);
  }
  return (int)(sum / 8);
}

void setup() {
  pinMode(RAIN_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.begin(9600);

  // Seed the EMA filter with the initial dry/wet reading at boot
  filteredValue = (float)readOversampledADC(RAIN_SENSOR_PIN);
  Serial.println(F("[INIT] Rain Detection Alarm (EMA + Hysteresis) Ready"));
}

void loop() {
  unsigned long now = millis();

  // 1. Periodic oversampled reading + Exponential Moving Average filter
  if (now - lastSampleAt >= SAMPLE_MS) {
    lastSampleAt = now;

    int rawAvg = readOversampledADC(RAIN_SENSOR_PIN);
    filteredValue = (EMA_ALPHA * rawAvg) + ((1.0f - EMA_ALPHA) * filteredValue);

    // Schmitt Trigger state machine
    if (!isRaining && filteredValue < WET_THRESHOLD) {
      isRaining = true;
      Serial.println(F("[ALERT] Rain detected! Alarm ON."));
    } else if (isRaining && filteredValue > DRY_THRESHOLD) {
      isRaining = false;
      buzzerOn = false;
      digitalWrite(BUZZER_PIN, LOW);
      Serial.println(F("[CLEAR] Sensor dry. Alarm OFF."));
    }
  }

  // 2. Non-blocking alarm cadence (150ms ON / 350ms OFF pulse when raining)
  if (isRaining) {
    unsigned long interval = buzzerOn ? 150UL : 350UL;
    if (now - lastBeepToggleAt >= interval) {
      lastBeepToggleAt = now;
      buzzerOn = !buzzerOn;
      digitalWrite(BUZZER_PIN, buzzerOn ? HIGH : LOW);
    }
  }

  // 3. Telemetry output every 1 second
  if (now - lastTelemetryAt >= TELEMETRY_MS) {
    lastTelemetryAt = now;
    int wetnessPct = constrain(map((int)filteredValue, 1023, 200, 0, 100), 0, 100);
    Serial.print(F("FilteredADC="));
    Serial.print(filteredValue, 1);
    Serial.print(F(" | Wetness="));
    Serial.print(wetnessPct);
    Serial.print(F("% | State="));
    Serial.println(isRaining ? F("RAINING") : F("DRY"));
  }
}
