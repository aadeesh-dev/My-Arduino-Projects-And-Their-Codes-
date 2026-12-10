/*
  ==============================================================================
  PROJECT: Smart Blind Stick v1 (Basic Ultrasonic + Proportional Tone Pitch)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner -> Intermediate Audio Proximity Mapping
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - 3-Sample Median Filtering: Prevents false beeps from noisy echoes.
  - Pitch-Mapped Proximity Warning: Buzzer frequency rises smoothly from
    600 Hz (far, 100 cm) up to 2200 Hz (very close, 15 cm) for intuitive
    distance awareness using only a single buzzer!

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  HC-SR04 VCC / GND        -> 5V / GND
  HC-SR04 TRIG / ECHO      -> Digital Pin 9 / Digital Pin 10
  Buzzer (+) / (-)         -> Digital Pin 8 / GND
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

const uint8_t TRIG_PIN = 9;
const uint8_t ECHO_PIN = 10;
const uint8_t BUZZER_PIN = 8;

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
  Serial.println(F("[INIT] Smart Blind Stick v1 (Pitch-Mapped) Ready."));
}

void loop() {
  int distance = pingMedian3Cm();

  Serial.print(F("Distance: "));
  Serial.print(distance);
  Serial.println(F(" cm"));

  if (distance > 0 && distance < 100) {
    int clamped = constrain(distance, 15, 100);
    // Closer obstacles produce higher-pitched warning tones (2200 Hz vs 600 Hz)
    int freqHz = map(clamped, 15, 100, 2200, 600);
    tone(BUZZER_PIN, freqHz, 120);
  } else {
    noTone(BUZZER_PIN);
  }

  delay(150);
}
