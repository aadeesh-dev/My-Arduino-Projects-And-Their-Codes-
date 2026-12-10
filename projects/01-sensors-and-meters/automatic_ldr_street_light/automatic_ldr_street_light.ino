/*
  ==============================================================================
  PROJECT: Automatic LDR Street Light (Dusk-to-Dawn Light Controller)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  An LDR (Light Dependent Resistor) sensor module detects ambient brightness.
  When it gets dark, the module outputs a HIGH signal on its digital pin (DO).
  The Arduino reads that signal and automatically turns ON a street-light LED
  (and turns it OFF again when daylight returns).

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
  Note: Digital Pin 13 also controls the Arduino's built-in "L" LED, so you can
  test this code even before wiring an external LED!

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

// Store the pin numbers in constant integer variables so they never change accidentally.
const int ldrPin = 2;   // Digital Pin 2 receives HIGH (dark) or LOW (bright) from the LDR module
const int ledPin = 13;  // Digital Pin 13 powers the street-light LED (and built-in onboard LED)

void setup() {
  // Start Serial communication at 9600 bits/sec so we can view live messages in Serial Monitor
  Serial.begin(9600);

  // Configure the LED pin as an OUTPUT so the Arduino can send voltage (5V/0V) to it
  pinMode(ledPin, OUTPUT);

  // Configure the LDR pin as an INPUT so the Arduino can read signals from the sensor
  pinMode(ldrPin, INPUT);

  Serial.println("Automatic Street Light Initialized!");
}

void loop() {
  // Read the digital signal from the LDR sensor module (returns HIGH = 1 or LOW = 0)
  int ldrValue = digitalRead(ldrPin);

  // Print the current sensor reading to the Serial Monitor for easy debugging
  Serial.print("LDR Digital Reading: ");
  Serial.println(ldrValue);

  // Most 4-pin LDR modules output HIGH when it is dark (adjust the blue potentiometer if reversed)
  if (ldrValue == HIGH) {
    // Send 5V to the LED pin to turn the street light ON
    digitalWrite(ledPin, HIGH);
    Serial.println("Status: Dark detected -> Street light ON");
  } else {
    // Send 0V to the LED pin to turn the street light OFF
    digitalWrite(ledPin, LOW);
    Serial.println("Status: Daylight detected -> Street light OFF");
  }

  // Wait 200 milliseconds (0.2 seconds) so the Serial Monitor stays easy to read
  delay(200);
}
