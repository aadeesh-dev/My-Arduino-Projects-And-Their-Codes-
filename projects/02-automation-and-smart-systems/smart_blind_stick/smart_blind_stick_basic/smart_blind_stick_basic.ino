/*
  ==============================================================================
  PROJECT: Smart Blind Stick v1 (Basic Ultrasonic + Buzzer Version)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  A minimal version of the Smart Blind Stick using only an HC-SR04 ultrasonic
  sensor and a buzzer. Whenever an obstacle comes closer than 100 cm, the
  Arduino emits a 1000 Hz warning tone using `tone()`.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  HC-SR04 VCC              -> 5V
  HC-SR04 GND              -> GND
  HC-SR04 TRIG             -> Digital Pin 9
  HC-SR04 ECHO             -> Digital Pin 10
  Passive/Active Buzzer(+) -> Digital Pin 8
  Passive/Active Buzzer(-) -> GND
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

const int trigPin = 9;   // Ultrasonic sensor Trigger pin
const int echoPin = 10;  // Ultrasonic sensor Echo pin
const int buzzerPin = 8; // Buzzer output pin

void setup() {
  // Start Serial Monitor at 9600 baud
  Serial.begin(9600);

  // Set pin directions
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.println(F("Smart Blind Stick v1 (Basic) Ready!"));
}

void loop() {
  long duration, distance;

  // 1. Trigger a 10-microsecond ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 2. Measure the round-trip echo travel time in microseconds
  duration = pulseIn(echoPin, HIGH);

  // 3. Calculate distance in centimeters
  distance = duration * 0.034 / 2;

  // 4. Print distance to the Serial Monitor
  Serial.print(F("Distance: "));
  Serial.print(distance);
  Serial.println(F(" cm"));

  // 5. Sound a 1000 Hz beep for 500ms if an obstacle is closer than 100 cm
  if (distance > 0 && distance < 100) {
    tone(buzzerPin, 1000, 500); // tone(pin, frequency_Hz, duration_ms)
  } else {
    noTone(buzzerPin);          // Ensure buzzer stays silent when path is clear
  }

  // Wait 500ms between checks to prevent rapid continuous beeping
  delay(500);
}
