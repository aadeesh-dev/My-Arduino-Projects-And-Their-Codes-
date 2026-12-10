/*
  ==============================================================================
  PROJECT: Touchless Automatic Handwash / Sanitizer Dispenser
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  An HC-SR04 ultrasonic sensor continuously checks if a hand is placed under
  the dispenser nozzle (closer than 15 cm by default; configurable below).
  When a hand is detected, the Arduino activates a relay module to power a
  mini DC water/sanitizer pump. When the hand moves away, the pump turns OFF.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  HC-SR04 VCC              -> 5V
  HC-SR04 GND              -> GND
  HC-SR04 TRIG             -> Digital Pin 9
  HC-SR04 ECHO             -> Digital Pin 8
  Relay Module VCC         -> 5V
  Relay Module GND         -> GND
  Relay Module IN (Signal) -> Digital Pin 10
  ------------------------------------------------------------------------------
  Pump Power (Through Relay):
  - Connect External 5V-12V Battery/Adapter (+) -> Relay COM terminal
  - Connect Relay NO (Normally Open) terminal   -> Pump (+) wire
  - Connect Pump (-) wire                       -> External Battery/Adapter (-)
  Note: Never power a DC motor/pump directly from the Arduino 5V pin; use the
  relay and an external power source!

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

#define trigPin 9   // Digital Pin 9 triggers the ultrasonic sound pulse
#define echoPin 8   // Digital Pin 8 receives the returning echo pulse
#define relayPin 10 // Digital Pin 10 switches the relay controlling the pump

// Trigger distance in centimeters (adjust to e.g. 15 cm for a real sink/nozzle)
const float triggerDistanceCm = 20.0;

void setup() {
  // Start Serial Monitor at 9600 baud to inspect distance readings
  Serial.begin(9600);

  // Set pin directions
  pinMode(trigPin, OUTPUT);  // TRIG sends an output pulse
  pinMode(echoPin, INPUT);   // ECHO reads the returning pulse
  pinMode(relayPin, OUTPUT); // RELAY receives ON/OFF signal from Arduino

  // Keep the pump OFF at startup
  digitalWrite(relayPin, LOW);

  Serial.println(F("Automatic Handwash Dispenser Ready!"));
}

void loop() {
  float duration;
  float distance_cm;
  float distance_in;

  // 1. Clear TRIG pin before firing a pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // 2. Send a 10-microsecond HIGH pulse to emit ultrasonic waves
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 3. Measure how many microseconds the ECHO pin stays HIGH (timeout at 30ms)
  duration = pulseIn(echoPin, HIGH, 30000);

  // 4. Calculate one-way distance in centimeters and inches
  distance_cm = (duration / 2.0) / 29.1;
  distance_in = (duration / 2.0) / 73.914;

  // 5. Turn ON the pump if a hand is detected within range (and reading > 0)
  if (distance_cm > 0 && distance_cm < triggerDistanceCm) {
    digitalWrite(relayPin, HIGH); // Activate relay (pump ON)
  } else {
    digitalWrite(relayPin, LOW);  // Deactivate relay (pump OFF)
  }

  // 6. Print live measurements to Serial Monitor for calibration
  Serial.print(F("Distance: "));
  Serial.print(distance_cm, 1);
  Serial.print(F(" cm | "));
  Serial.print(distance_in, 1);
  Serial.println(F(" in"));

  // Short delay between measurements
  delay(100);
}
