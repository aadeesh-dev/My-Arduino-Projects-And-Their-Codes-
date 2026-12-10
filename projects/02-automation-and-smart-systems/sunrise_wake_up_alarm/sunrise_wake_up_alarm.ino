/*
  ==============================================================================
  PROJECT: Automatic Sunrise Wake-Up Alarm (with Snooze/Lockout & Auto-Reset)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Intermediate
  ==============================================================================

  HOW IT WORKS:
  An LDR (Light Dependent Resistor) measures room brightness on Analog Pin A0:
  1. Sunrise Detected: When morning sunlight makes the LDR reading drop below
     `lightThreshold` (100), the buzzer starts beeping every 500 ms using
     non-blocking `millis()` timing so button presses register immediately.
  2. Dismiss & Lockout: Pressing the pushbutton stops the buzzer and locks out
     the alarm for the rest of the day (`alreadyWokeUpToday = true`).
  3. Nighttime Auto-Reset: When darkness returns (`lightLevel > 700`), the
     lockout clears automatically so the alarm is armed for the next sunrise!

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  LDR Leg 1                -> 5V
  LDR Leg 2                -> Analog Pin A0 AND one leg of a 10 kOhm resistor
  10 kOhm Resistor (other) -> GND (forms a voltage divider for the LDR)
  Active Buzzer (+)        -> Digital Pin 10
  Active Buzzer (-)        -> GND
  Pushbutton Pin 1         -> Digital Pin 2 (uses internal INPUT_PULLUP)
  Pushbutton Pin 2         -> GND
  ------------------------------------------------------------------------------
  Note: If using a pre-built 3-pin/4-pin LDR module instead of a bare LDR +
  10 kOhm resistor, connect VCC -> 5V, GND -> GND, and AO -> A0. Adjust
  `lightThreshold` and `darkThreshold` via Serial Monitor if your LDR polarity
  increases with light instead of decreasing.

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

// Pin assignments
const int ldrPin = A0;    // Analog pin reading the LDR light voltage divider
const int buzzerPin = 10; // Digital pin driving the alarm buzzer
const int buttonPin = 2;  // Digital pin connected to the dismiss pushbutton

// Calibration thresholds (0 = brightest, 1023 = darkest with pull-down divider)
const int lightThreshold = 100; // Trigger alarm when light reading drops below 100
const int darkThreshold = 700;  // Reset daily lockout when room gets dark (> 700)

// State flags
bool alarmRinging = false;       // True while the buzzer is actively beeping
bool alreadyWokeUpToday = false; // Prevents re-triggering on the same morning

// Non-blocking timer variables for the 500 ms beep rhythm
unsigned long previousMillis = 0; // Stores last time the buzzer toggled
const long beepInterval = 500;    // Beep ON/OFF toggle interval in milliseconds
int buzzerState = LOW;            // Current state of the buzzer (HIGH or LOW)

void setup() {
  // Start Serial Monitor at 9600 baud to calibrate LDR thresholds
  Serial.begin(9600);

  // Set buzzer pin as an output
  pinMode(buzzerPin, OUTPUT);

  // Enable Arduino's built-in ~20kOhm pull-up resistor on Pin 2.
  // Pin reads HIGH normally, and LOW when the button connects Pin 2 to GND.
  pinMode(buttonPin, INPUT_PULLUP);

  Serial.println(F("Sunrise Wake-Up Alarm Initialized!"));
}

void loop() {
  // Read the current ambient light level (0 to 1023)
  int lightLevel = analogRead(ldrPin);

  // Check if the dismiss button is currently pressed (active LOW due to INPUT_PULLUP)
  bool buttonPressed = (digitalRead(buttonPin) == LOW);

  // 1. SUNRISE DETECTED: Bright morning light + not ringing + not yet dismissed today
  if (lightLevel < lightThreshold && !alarmRinging && !alreadyWokeUpToday) {
    alarmRinging = true;
    Serial.println(F("Sunrise Detected! Alarm Ringing."));
  }

  // 2. BUTTON PRESSED: Stop the alarm and lock it out until nighttime
  if (buttonPressed && alarmRinging) {
    alarmRinging = false;
    digitalWrite(buzzerPin, LOW); // Immediately silence buzzer
    alreadyWokeUpToday = true;    // Lock out alarm for the rest of the day
    Serial.println(F("Alarm Stopped. Locked for the day."));
    delay(500); // Simple debounce pause to ignore button bounce
  }

  // 3. NIGHTTIME AUTO-RESET: Darkness returns -> re-arm alarm for tomorrow morning
  if (lightLevel > darkThreshold && alreadyWokeUpToday) {
    alreadyWokeUpToday = false;
    Serial.println(F("Nighttime Detected. System Reset for tomorrow."));
  }

  // 4. NON-BLOCKING BEEPING LOGIC: Toggle buzzer every 500ms using millis()
  // Using millis() instead of delay() ensures the button responds instantly!
  if (alarmRinging) {
    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= beepInterval) {
      previousMillis = currentMillis; // Save the timestamp of this toggle

      // Flip buzzer state: LOW -> HIGH or HIGH -> LOW
      if (buzzerState == LOW) {
        buzzerState = HIGH;
      } else {
        buzzerState = LOW;
      }
      digitalWrite(buzzerPin, buzzerState);
    }
  } else {
    // Guarantee the buzzer stays OFF whenever the alarm is not active
    digitalWrite(buzzerPin, LOW);
  }
}
