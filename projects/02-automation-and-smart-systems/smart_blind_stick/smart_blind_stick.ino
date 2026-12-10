/*
  ==============================================================================
  PROJECT: Smart Blind Stick v2 (Median DSP + Proportional Proximity Cadence)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner -> Advanced Multi-Modal Assistive Feedback
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - 3-Zone Proportional Haptic & Audio Cadence:
      * Zone SAFE (> 80 cm): Green LED ON, buzzer & vibration OFF.
      * Zone CAUTION (35 - 80 cm): Pulse interval scales dynamically with
        distance (closer = faster pulses!), Red + Green LEDs.
      * Zone CRITICAL (<= 35 cm): Continuous urgent alert + Red LED!
  - 3-Sample Median Filter: Eliminates noisy echoes from uneven pavement/grass.
  - Non-blocking `millis()` timing keeps scan rate responsive at all times.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  HC-SR04 VCC / GND        -> 5V / GND
  HC-SR04 TRIG / ECHO      -> Digital Pin 9 / Digital Pin 10
  Active Buzzer (+) / (-)  -> Digital Pin 11 / GND
  Green LED (+) / (-)      -> Digital Pin 12 (via 220 Ohm) / GND
  Red LED (+) / (-)        -> Digital Pin 13 (via 220 Ohm) / GND
  Vibration Motor (+)/(-)  -> Digital Pin 7 / GND
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

const uint8_t TRIG_PIN = 9;
const uint8_t ECHO_PIN = 10;
const uint8_t BUZZER_PIN = 11;
const uint8_t GREEN_LED = 12;
const uint8_t RED_LED = 13;
const uint8_t MOTOR_PIN = 7;

const int CAUTION_CM = 80;
const int CRITICAL_CM = 35;

unsigned long lastScanAt = 0;
unsigned long lastPulseToggleAt = 0;
bool pulseActive = false;
int smoothedDistanceCm = 200;

int pingSingleCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 20000UL);
  if (duration == 0) return -1;
  int cm = (int)((duration * 0.0343f) / 2.0f);
  return (cm >= 2 && cm <= 300) ? cm : -1;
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
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(MOTOR_PIN, OUTPUT);

  digitalWrite(GREEN_LED, HIGH);
  Serial.println(F("[INIT] Smart Blind Stick v2 (Proportional Alert) Ready."));
}

void loop() {
  unsigned long now = millis();

  // 1. Scan ahead every 60 ms
  if (now - lastScanAt >= 60UL) {
    lastScanAt = now;
    int med = pingMedian3Cm();
    smoothedDistanceCm = (med > 0) ? med : 200;

    Serial.print(F("Distance: "));
    Serial.print(smoothedDistanceCm);
    Serial.println(F(" cm"));
  }

  // 2. Multi-zone proportional haptic & audio feedback
  if (smoothedDistanceCm <= CRITICAL_CM) {
    // CRITICAL: Immediate continuous vibration + buzzer + Red LED
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(MOTOR_PIN, HIGH);
  } else if (smoothedDistanceCm <= CAUTION_CM) {
    // CAUTION: Pulse cadence accelerates smoothly from 450ms down to 100ms
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    unsigned long cadenceMs = (unsigned long)map(smoothedDistanceCm, CRITICAL_CM, CAUTION_CM, 100, 450);

    if (now - lastPulseToggleAt >= cadenceMs) {
      lastPulseToggleAt = now;
      pulseActive = !pulseActive;
      digitalWrite(BUZZER_PIN, pulseActive ? HIGH : LOW);
      digitalWrite(MOTOR_PIN, pulseActive ? HIGH : LOW);
    }
  } else {
    // SAFE PATH
    pulseActive = false;
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(MOTOR_PIN, LOW);
  }
}
