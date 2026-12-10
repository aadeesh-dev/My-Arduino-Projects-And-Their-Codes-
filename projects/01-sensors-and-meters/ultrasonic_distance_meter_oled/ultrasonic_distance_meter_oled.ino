/*
  ==============================================================================
  PROJECT: Ultrasonic Distance Meter with 0.96" OLED Display
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  An HC-SR04 ultrasonic sensor sends out an inaudible 40 kHz sound pulse and
  measures how long the echo takes to bounce back from an object. Using the
  speed of sound, the Arduino calculates the distance in centimeters and inches
  and displays both on a 128x64 I2C OLED screen and in the Serial Monitor.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  HC-SR04 VCC              -> 5V
  HC-SR04 GND              -> GND
  HC-SR04 TRIG             -> Digital Pin 9
  HC-SR04 ECHO             -> Digital Pin 10
  SSD1306 OLED VCC         -> 5V (or 3.3V; check your module's regulator label)
  SSD1306 OLED GND         -> GND
  SSD1306 OLED SDA         -> Analog Pin A4 (I2C Data)
  SSD1306 OLED SCL         -> Analog Pin A5 (I2C Clock)
  ------------------------------------------------------------------------------
  Note: Pins 9 and 10 are used instead of Pin 1 (TX) so Serial Monitor output
  never interferes with the ultrasonic trigger signal.

  REQUIRED LIBRARIES (Install from Arduino Library Manager):
  - Adafruit GFX Library
  - Adafruit SSD1306
  ==============================================================================
*/

#include <SPI.h>              // Required internally by Adafruit display libraries
#include <Wire.h>             // Enables I2C communication with the OLED screen
#include <Adafruit_GFX.h>     // Core graphics library (text, shapes, cursors)
#include <Adafruit_SSD1306.h> // Driver library for the 128x64 SSD1306 OLED

#define TRIG_PIN 9            // Sends the 10-microsecond ultrasonic trigger pulse
#define ECHO_PIN 10           // Listens for the returning ultrasonic echo pulse

#define SCREEN_WIDTH 128      // OLED display width in pixels
#define SCREEN_HEIGHT 64      // OLED display height in pixels
#define OLED_RESET -1         // -1 means the OLED shares the Arduino's reset pin
#define SCREEN_ADDRESS 0x3C   // Standard I2C address for 128x64 SSD1306 OLEDs

// Create the OLED display object using I2C (&Wire)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  // Start Serial Monitor at 9600 baud for debugging
  Serial.begin(9600);

  // Set TRIG as OUTPUT (we send pulses) and ECHO as INPUT (we measure echo time)
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Initialize the OLED display; halt with a message if wiring/address fails
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 OLED allocation failed! Check SDA/SCL and address 0x3C."));
    while (true) {
      delay(100);
    }
  }

  // Clear any leftover pixels from the display buffer
  display.clearDisplay();
  display.display();
}

void loop() {
  float duration;
  float distanceCm;
  float distanceIn;

  // 1. Ensure TRIG starts LOW for a clean pulse edge
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  // 2. Send a 10-microsecond HIGH pulse to trigger an 8-cycle ultrasonic burst
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // 3. Measure how long (in microseconds) the ECHO pin stays HIGH
  // Timeout after 30,000 us (~5 meters max) so the loop never freezes
  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  // 4. Convert round-trip time into one-way distance:
  // Sound travels ~29.1 us per cm (and ~73.914 us per inch). Divide duration by 2 for one-way!
  distanceCm = (duration / 2.0) / 29.1;
  distanceIn = (duration / 2.0) / 73.914;

  // 5. Draw title and measurements on the OLED screen
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(20, 0);
  display.println(F("Distance Meter"));

  display.setTextSize(2);
  display.setCursor(4, 18);
  display.print(distanceCm, 1);
  display.println(F(" cm"));

  display.setCursor(4, 42);
  display.print(distanceIn, 1);
  display.println(F(" in"));

  // Push the buffer to the physical OLED screen
  display.display();

  // 6. Also print readings to the Serial Monitor
  Serial.print(F("Distance: "));
  Serial.print(distanceCm, 1);
  Serial.print(F(" cm | "));
  Serial.print(distanceIn, 1);
  Serial.println(F(" in"));

  // Pause 500ms so the display stays readable without flickering
  delay(500);
}
