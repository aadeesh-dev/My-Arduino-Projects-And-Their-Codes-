/*
  ==============================================================================
  PROJECT: DHT11 Temperature & Humidity Monitor on 16x2 I2C LCD
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  A DHT11 sensor measures room temperature (in Celsius) and relative humidity
  (in %), and displays both values live on a 16x2 I2C LCD screen.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  DHT11 VCC (+)            -> 5V
  DHT11 GND (-)            -> GND
  DHT11 DATA (OUT)         -> Digital Pin 2
  16x2 I2C LCD VCC         -> 5V
  16x2 I2C LCD GND         -> GND
  16x2 I2C LCD SDA         -> Analog Pin A4 (I2C Data line on Uno/Nano)
  16x2 I2C LCD SCL         -> Analog Pin A5 (I2C Clock line on Uno/Nano)
  ------------------------------------------------------------------------------
  Tip: If you use a bare 4-pin DHT11 (not on a PCB module), add a 10 kOhm
  pull-up resistor between VCC and DATA. Also verify your LCD's I2C address
  (usually 0x27 or 0x3F) using the i2c_bus_scanner project.

  REQUIRED LIBRARIES (Install from Arduino Library Manager):
  - LCD_I2C (by Blackhack)
  - DHT sensor library (by Adafruit) + Adafruit Unified Sensor
  ==============================================================================
*/

#include <LCD_I2C.h> // Library to control the 16x2 LCD over the 2-wire I2C bus
#include <DHT.h>     // Library to read temperature and humidity from DHT sensors

#define DHTPIN 2      // Digital Pin 2 is connected to the DHT11 data pin
#define DHTTYPE DHT11 // Tell the library we are using a DHT11 (instead of DHT22)

// Create an LCD object at I2C address 0x27 with 16 columns and 2 rows
LCD_I2C lcd(0x27, 16, 2);

// Create a DHT sensor object using the pin and sensor type defined above
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  // Start Serial Monitor at 9600 baud so we can also log readings to a PC
  Serial.begin(9600);

  // Initialize the LCD screen and turn on its backlight
  lcd.begin();
  lcd.backlight();

  // Show a startup splash message on Row 0 and Row 1
  // F("...") stores text in Flash memory instead of RAM to save memory
  lcd.setCursor(0, 0);
  lcd.print(F("Initializing..."));
  lcd.setCursor(0, 1);
  lcd.print(F("DHT11 & I2C LCD"));

  // Start communication with the DHT11 sensor
  dht.begin();

  // Wait 2 seconds so the DHT11 sensor can stabilize after power-on
  delay(2000);

  // Erase the startup message before displaying live measurements
  lcd.clear();
}

void loop() {
  // Read temperature in degrees Celsius (takes ~250ms inside the DHT library)
  float temperature = dht.readTemperature();

  // Read relative humidity as a percentage (0% to 100%)
  float humidity = dht.readHumidity();

  // Check if either reading failed (isnan = "Is Not a Number")
  if (isnan(temperature) || isnan(humidity)) {
    lcd.setCursor(0, 0);
    lcd.print(F("Sensor Error!   "));
    lcd.setCursor(0, 1);
    lcd.print(F("Check DHT11 wire"));
    Serial.println(F("Failed to read from DHT11 sensor!"));
  } else {
    // Print Temperature on the first line (Row 0, Column 0)
    lcd.setCursor(0, 0);
    lcd.print(F("Temp: "));
    lcd.print(temperature, 1); // Print with 1 decimal place
    lcd.print((char)223);      // ASCII/LCD code 223 prints the degree symbol (°)
    lcd.print(F("C    "));     // Trailing spaces erase leftover characters

    // Print Humidity on the second line (Row 1, Column 0)
    lcd.setCursor(0, 1);
    lcd.print(F("Humidity: "));
    lcd.print(humidity, 1);
    lcd.print(F("%  "));

    // Also log the values to the Serial Monitor
    Serial.print(F("Temperature: "));
    Serial.print(temperature);
    Serial.print(F(" C | Humidity: "));
    Serial.print(humidity);
    Serial.println(F(" %"));
  }

  // DHT11 can only be sampled reliably once every 1-2 seconds
  delay(2000);
}
