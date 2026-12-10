/*
  ==============================================================================
  PROJECT: Ultrasonic Distance Meter (Median + EMA DSP Filter + OLED Radar Bar)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner -> Intermediate DSP & Graphics
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - 5-Sample Median Filter: Eliminates single-ping acoustic echoes & spurious 0s.
  - Exponential Moving Average (EMA): Produces rock-steady digits on the OLED.
  - 400 kHz Fast-Mode I2C: 4x faster OLED frame buffer transfer than default.
  - Live Range Bar Graph + Out-of-Range Guard (2 cm - 400 cm HC-SR04 spec).

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Uno/Nano Pin
  ------------------------------------------------------------------------------
  HC-SR04 VCC              -> 5V
  HC-SR04 GND              -> GND
  HC-SR04 TRIG             -> Digital Pin 9
  HC-SR04 ECHO             -> Digital Pin 10
  SSD1306 OLED VCC         -> 5V (or 3.3V depending on module)
  SSD1306 OLED GND         -> GND
  SSD1306 OLED SDA         -> Analog Pin A4 (I2C Data)
  SSD1306 OLED SCL         -> Analog Pin A5 (I2C Clock)
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES (Install from Arduino Library Manager):
  - Adafruit GFX Library
  - Adafruit SSD1306
  ==============================================================================
*/

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define TRIG_PIN 9
#define ECHO_PIN 10

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// HC-SR04 reliable physical range (cm)
const float MIN_VALID_CM = 2.0f;
const float MAX_VALID_CM = 400.0f;
const float EMA_ALPHA = 0.30f;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

float smoothedCm = 0.0f;
bool hasLock = false;

// Perform one raw ultrasonic measurement in centimeters (-1.0 if timeout/invalid)
float pingSingleCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // 25,000 us timeout (~4.3m round-trip cap)
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (duration == 0) return -1.0f;

  // Speed of sound at ~20 C: 0.0343 cm/us (round-trip divided by 2)
  float cm = (duration * 0.0343f) / 2.0f;
  if (cm < MIN_VALID_CM || cm > MAX_VALID_CM) return -1.0f;
  return cm;
}

// Take 5 samples separated by brief echo decay and return the median (rejects outliers)
float pingMedianCm() {
  float samples[5];
  uint8_t validCount = 0;

  for (uint8_t i = 0; i < 5; i++) {
    float reading = pingSingleCm();
    if (reading > 0.0f) {
      samples[validCount++] = reading;
    }
    delay(12); // Wait for residual acoustic echo to dissipate
  }

  if (validCount == 0) return -1.0f;

  // Insertion sort on valid samples (max 5 elements)
  for (uint8_t i = 1; i < validCount; i++) {
    float key = samples[i];
    int8_t j = i - 1;
    while (j >= 0 && samples[j] > key) {
      samples[j + 1] = samples[j];
      j--;
    }
    samples[j + 1] = key;
  }

  return samples[validCount / 2]; // Median element
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Wire.begin();
  Wire.setClock(400000UL); // 400 kHz Fast I2C for crisp OLED refresh

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("[ERR] SSD1306 allocation failed! Check SDA/SCL and 0x3C."));
    while (true) {
      delay(100);
    }
  }

  display.clearDisplay();
  display.display();
}

void loop() {
  float medianCm = pingMedianCm();

  if (medianCm > 0.0f) {
    if (!hasLock) {
      smoothedCm = medianCm;
      hasLock = true;
    } else {
      smoothedCm = (EMA_ALPHA * medianCm) + ((1.0f - EMA_ALPHA) * smoothedCm);
    }
  } else {
    hasLock = false;
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Top Header Bar
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(F("SONAR RANGEFINDER"));
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  if (hasLock) {
    float inches = smoothedCm / 2.54f;

    display.setTextSize(2);
    display.setCursor(0, 16);
    display.print(smoothedCm, 1);
    display.setTextSize(1);
    display.print(F(" cm"));

    display.setTextSize(1);
    display.setCursor(0, 36);
    display.print(inches, 1);
    display.print(F(" in"));

    // Visual proximity bar graph (0 cm to 200 cm scale) at bottom of OLED
    int barWidth = constrain((int)((smoothedCm / 200.0f) * 124.0f), 2, 124);
    display.drawRect(0, 50, 128, 12, SSD1306_WHITE);
    display.fillRect(2, 52, barWidth, 8, SSD1306_WHITE);

    Serial.print(F("Median=")); Serial.print(medianCm, 1);
    Serial.print(F("cm | Filtered=")); Serial.print(smoothedCm, 1);
    Serial.print(F("cm (")); Serial.print(inches, 1); Serial.println(F(" in)"));
  } else {
    display.setTextSize(2);
    display.setCursor(10, 24);
    display.println(F("--- OUT ---"));
    display.setTextSize(1);
    display.setCursor(14, 48);
    display.println(F("Target out of 2-400cm"));
    Serial.println(F("Target out of range (2-400 cm)"));
  }

  display.display();
  delay(80);
}
