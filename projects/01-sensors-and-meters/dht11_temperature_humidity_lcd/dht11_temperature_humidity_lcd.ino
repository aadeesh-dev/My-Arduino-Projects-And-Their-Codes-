/*
  ==============================================================================
  PROJECT: DHT11 Climate Station (Heat Index, Dew Point & Min/Max LCD Monitor)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner -> Intermediate (Psychrometric Math + Non-Blocking Polling)
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - Magnus-Tetens Dew Point Calculation: Computes exact dew point temperature
    from relative humidity and temperature without heavy external libraries.
  - Heat Index ("Feels Like") via DHT library psychrometric polynomial.
  - Fault-Tolerant Sensor Cache: Retains last valid reading across transient
    checksum/timing glitches and tracks consecutive fault counts.
  - Alternating 2-Page Non-Blocking LCD View: Cycles between Live Temp/Humidity
    and Dew Point / Min-Max Summary every 4 seconds without blocking `loop()`.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  DHT11 VCC (+)            -> 5V
  DHT11 GND (-)            -> GND
  DHT11 DATA (OUT)         -> Digital Pin 2
  16x2 I2C LCD VCC         -> 5V
  16x2 I2C LCD GND         -> GND
  16x2 I2C LCD SDA         -> Analog Pin A4 (I2C Data)
  16x2 I2C LCD SCL         -> Analog Pin A5 (I2C Clock)
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES (Install from Arduino Library Manager):
  - LCD_I2C (by Blackhack)
  - DHT sensor library (by Adafruit) + Adafruit Unified Sensor
  ==============================================================================
*/

#include <LCD_I2C.h> // PCF8574 16x2 I2C LCD driver
#include <DHT.h>     // DHT11/DHT22 sensor driver
#include <math.h>    // log() for Magnus-Tetens dew point formula

#define DHTPIN 2
#define DHTTYPE DHT11

LCD_I2C lcd(0x27, 16, 2);
DHT dht(DHTPIN, DHTTYPE);

// Custom 5x8 LCD icons (thermometer and water droplet)
uint8_t iconTemp[8] = {0b00100, 0b01010, 0b01010, 0b01110, 0b01110, 0b11111, 0b11111, 0b01110};
uint8_t iconDrop[8] = {0b00100, 0b00100, 0b01010, 0b01010, 0b10001, 0b10001, 0b10001, 0b01110};

// Timing constants (non-blocking)
const unsigned long SAMPLE_PERIOD_MS = 2000UL; // DHT11 hardware minimum sampling period
const unsigned long PAGE_PERIOD_MS = 4000UL;   // Switch LCD summary page every 4 seconds

// Sensor state & statistics
float lastTempC = 0.0f;
float lastHumidity = 0.0f;
float lastHeatIndexC = 0.0f;
float lastDewPointC = 0.0f;
float minTempC = 999.0f;
float maxTempC = -999.0f;
bool hasValidReading = false;
uint8_t consecutiveErrors = 0;

unsigned long lastSampleAt = 0;
unsigned long lastPageSwitchAt = 0;
uint8_t displayPage = 0; // 0 = Live T/H, 1 = Dew Point & Min/Max

// Computes Dew Point (C) using the Magnus-Tetens approximation (b=17.62, c=243.12 C)
float computeDewPoint(float tempC, float rh) {
  if (rh <= 0.0f) return tempC;
  const float b = 17.62f;
  const float c = 243.12f;
  float gamma = log(rh / 100.0f) + (b * tempC) / (c + tempC);
  return (c * gamma) / (b - gamma);
}

void renderLCD() {
  if (!hasValidReading) {
    lcd.setCursor(0, 0);
    lcd.print(F("Waiting for     "));
    lcd.setCursor(0, 1);
    lcd.print(F("DHT11 sensor... "));
    return;
  }

  if (displayPage == 0) {
    // Page 0: Live Temperature + Humidity with custom icons
    lcd.setCursor(0, 0);
    lcd.write(0); // Thermometer icon
    lcd.print(F(" Temp: "));
    lcd.print(lastTempC, 1);
    lcd.print((char)223);
    lcd.print(F("C    "));

    lcd.setCursor(0, 1);
    lcd.write(1); // Droplet icon
    lcd.print(F(" Hum : "));
    lcd.print(lastHumidity, 1);
    lcd.print(F("%    "));
  } else {
    // Page 1: Dew Point + Session Min/Max Temperature
    lcd.setCursor(0, 0);
    lcd.print(F("Dew:"));
    lcd.print(lastDewPointC, 1);
    lcd.print((char)223);
    lcd.print(F("C HI:"));
    lcd.print(lastHeatIndexC, 0);
    lcd.print((char)223);
    lcd.print(F("C "));

    lcd.setCursor(0, 1);
    lcd.print(F("Min:"));
    lcd.print(minTempC, 0);
    lcd.print(F("C Max:"));
    lcd.print(maxTempC, 0);
    lcd.print(F("C   "));
  }
}

void setup() {
  Serial.begin(9600);
  lcd.begin();
  lcd.backlight();
  lcd.createChar(0, iconTemp);
  lcd.createChar(1, iconDrop);

  lcd.setCursor(0, 0);
  lcd.print(F("Climate Station "));
  lcd.setCursor(0, 1);
  lcd.print(F("Calibrating...  "));

  dht.begin();
  lastSampleAt = millis();
  lastPageSwitchAt = millis();
}

void loop() {
  unsigned long now = millis();

  // 1. Sample DHT11 every 2 seconds without freezing the microcontroller
  if (now - lastSampleAt >= SAMPLE_PERIOD_MS) {
    lastSampleAt = now;

    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (isnan(t) || isnan(h)) {
      consecutiveErrors++;
      Serial.print(F("[WARN] DHT11 read glitch #"));
      Serial.println(consecutiveErrors);

      if (consecutiveErrors >= 3) {
        lcd.setCursor(0, 0);
        lcd.print(F("Sensor Fault!   "));
        lcd.setCursor(0, 1);
        lcd.print(F("Check Pin D2    "));
      }
    } else {
      consecutiveErrors = 0;
      hasValidReading = true;
      lastTempC = t;
      lastHumidity = h;
      lastHeatIndexC = dht.computeHeatIndex(t, h, false); // false = Celsius
      lastDewPointC = computeDewPoint(t, h);

      if (t < minTempC) minTempC = t;
      if (t > maxTempC) maxTempC = t;

      // Print full psychrometric telemetry line
      Serial.print(F("T=")); Serial.print(lastTempC, 1);
      Serial.print(F("C | RH=")); Serial.print(lastHumidity, 1);
      Serial.print(F("% | FeelsLike=")); Serial.print(lastHeatIndexC, 1);
      Serial.print(F("C | DewPt=")); Serial.print(lastDewPointC, 1);
      Serial.println(F("C"));

      renderLCD();
    }
  }

  // 2. Cycle display pages smoothly every 4 seconds
  if (hasValidReading && consecutiveErrors < 3 && (now - lastPageSwitchAt >= PAGE_PERIOD_MS)) {
    lastPageSwitchAt = now;
    displayPage = (displayPage + 1) % 2;
    renderLCD();
  }
}
