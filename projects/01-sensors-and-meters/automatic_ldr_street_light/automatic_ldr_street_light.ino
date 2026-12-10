/*
  ==============================================================================
  PROJECT: Automatic LDR Street Light (Persistence Filter + Failsafe Telemetry)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner -> Advanced Embedded Pattern (Time-Qualified Debouncing)
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - Time-Qualified Persistence Filter: Real street lights must NOT flicker ON/OFF
    when car headlights sweep past or a cloud briefly passes! We require the
    ambient light state to stay continuously dark/bright for 1.5 seconds
    (PERSISTENCE_MS) before switching the output.
  - Edge-Triggered Event Logging: Prints clean state transitions + uptime
    timestamps instead of flooding the Serial Monitor every loop.
  - Zero-delay() Non-Blocking Architecture using millis().

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  LDR Module VCC           -> 5V
  LDR Module GND           -> GND
  LDR Module DO (Digital)  -> Digital Pin 2
  Street Light LED (+)     -> Digital Pin 13 (via a 220 Ohm resistor)
  Street Light LED (-)     -> GND
  ------------------------------------------------------------------------------
  Note: Digital Pin 13 also drives the Uno's built-in "L" LED for instant testing.

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

const uint8_t LDR_PIN = 2;   // Digital Pin 2 reads comparator output from LDR module
const uint8_t LED_PIN = 13;  // Digital Pin 13 controls the street-light LED

// Time-qualification window: sensor must agree for 1500 ms before switching state
const unsigned long PERSISTENCE_MS = 1500UL;
const unsigned long SAMPLE_INTERVAL_MS = 50UL;   // Poll sensor at 20 Hz
const unsigned long TELEMETRY_INTERVAL_MS = 2000UL;

bool lightIsOn = false;            // Confirmed output state (false = OFF, true = ON)
bool pendingDarkState = false;     // Candidate state waiting to pass persistence check
unsigned long stateCandidateAt = 0;
unsigned long lastSampleAt = 0;
unsigned long lastTelemetryAt = 0;

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);
  pinMode(LDR_PIN, INPUT);
  digitalWrite(LED_PIN, LOW); // Safe startup state: light OFF

  Serial.println(F("[INIT] Automatic LDR Street Light (Persistence-Filtered) Ready"));
}

void loop() {
  unsigned long now = millis();

  // 1. Sample the LDR sensor at a deterministic 20 Hz rate (every 50 ms)
  if (now - lastSampleAt >= SAMPLE_INTERVAL_MS) {
    lastSampleAt = now;

    // Most 4-pin LDR modules output HIGH when dark (turn onboard trimpot to calibrate)
    bool readingIsDark = (digitalRead(LDR_PIN) == HIGH);

    // If raw reading flips compared to our pending candidate, restart the persistence timer
    if (readingIsDark != pendingDarkState) {
      pendingDarkState = readingIsDark;
      stateCandidateAt = now;
    }

    // Only commit the new state once it has held steady for >= PERSISTENCE_MS (1.5s)
    if (pendingDarkState != lightIsOn && (now - stateCandidateAt >= PERSISTENCE_MS)) {
      lightIsOn = pendingDarkState;
      digitalWrite(LED_PIN, lightIsOn ? HIGH : LOW);

      Serial.print(F("[EVENT t="));
      Serial.print(now / 1000.0, 1);
      Serial.println(lightIsOn ? F("s] Confirmed DARK -> Street Light ON")
                               : F("s] Confirmed BRIGHT -> Street Light OFF"));
    }
  }

  // 2. Periodic low-noise heartbeat telemetry every 2 seconds
  if (now - lastTelemetryAt >= TELEMETRY_INTERVAL_MS) {
    lastTelemetryAt = now;
    Serial.print(F("[TELEMETRY] RawLDR="));
    Serial.print(digitalRead(LDR_PIN));
    Serial.print(F(" | StreetLight="));
    Serial.println(lightIsOn ? F("ON") : F("OFF"));
  }
}
