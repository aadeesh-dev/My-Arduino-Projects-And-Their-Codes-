/*
  ==============================================================================
  PROJECT: Smart Blind Stick v2 (Ultrasonic + Buzzer + Vibration + LEDs)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  Designed as an assistive walking stick for visually impaired users.
  An HC-SR04 ultrasonic sensor scans ahead for obstacles:
  - Safe path (> 50 cm): Green LED turns ON; buzzer and vibration motor stay OFF.
  - Obstacle detected (1 to 50 cm): Red LED turns ON, buzzer sounds an audio
    alert, and the coin vibration motor provides silent haptic feedback.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  HC-SR04 VCC              -> 5V
  HC-SR04 GND              -> GND
  HC-SR04 TRIG             -> Digital Pin 9
  HC-SR04 ECHO             -> Digital Pin 10
  Active Buzzer (+)        -> Digital Pin 11
  Active Buzzer (-)        -> GND
  Green LED (+)            -> Digital Pin 12 (via a 220 Ohm resistor)
  Green LED (-)            -> GND
  Red LED (+)              -> Digital Pin 13 (via a 220 Ohm resistor)
  Red LED (-)              -> GND
  Vibration Motor (+)      -> Digital Pin 7 (or via NPN transistor + diode for larger motors)
  Vibration Motor (-)      -> GND
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

// Pin definitions
const int trigPin = 9;    // Ultrasonic Sensor Trigger pin
const int echoPin = 10;   // Ultrasonic Sensor Echo pin
const int buzzerPin = 11; // Active Buzzer (+) pin
const int greenLed = 12;  // Green LED (Safe path indicator)
const int redLed = 13;    // Red LED (Obstacle alert indicator)
const int motorPin = 7;   // Vibration Motor (+) pin

// Measurement variables
long duration;                  // Sound wave round-trip travel time (microseconds)
int distance;                   // Calculated obstacle distance (centimeters)
const int safetyDistance = 50;  // Alert threshold in cm (triggers at <= 50 cm)

void setup() {
  // Initialize Serial Monitor at 9600 baud for testing and calibration
  Serial.begin(9600);

  // Configure sensor and output pin modes
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(motorPin, OUTPUT);

  // Start with the Green "Safe" LED ON
  digitalWrite(greenLed, HIGH);
  Serial.println(F("Smart Blind Stick v2 Initialized!"));
}

void loop() {
  // 1. Clear TRIG pin before starting a new ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // 2. Send a 10-microsecond HIGH pulse to emit ultrasonic sound waves
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 3. Measure how long the ECHO pin stays HIGH (sound round-trip time in us)
  duration = pulseIn(echoPin, HIGH);

  // 4. Convert travel time to distance in cm (speed of sound = 0.034 cm/us; divide by 2)
  distance = duration * 0.034 / 2;

  // 5. Print distance to Serial Monitor (Tools -> Serial Monitor)
  Serial.print(F("Distance: "));
  Serial.print(distance);
  Serial.println(F(" cm"));

  // 6. Check if an obstacle is within the safety threshold (ignore 0/timeout errors)
  if (distance <= safetyDistance && distance > 0) {
    // --- OBSTACLE DETECTED ---
    digitalWrite(greenLed, LOW);   // Turn OFF safe LED
    digitalWrite(redLed, HIGH);    // Turn ON danger LED
    digitalWrite(buzzerPin, HIGH); // Sound audio buzzer
    digitalWrite(motorPin, HIGH);  // Trigger tactile vibration motor
  } else {
    // --- PATH IS CLEAR ---
    digitalWrite(greenLed, HIGH);  // Turn ON safe LED
    digitalWrite(redLed, LOW);     // Turn OFF danger LED
    digitalWrite(buzzerPin, LOW);  // Silence buzzer
    digitalWrite(motorPin, LOW);   // Stop vibration motor
  }

  // Wait 100ms before the next scan for stable readings
  delay(100);
}
