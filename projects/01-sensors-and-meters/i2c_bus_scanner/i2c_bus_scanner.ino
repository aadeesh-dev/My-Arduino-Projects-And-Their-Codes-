/*
  ==============================================================================
  PROJECT: I2C Bus Address Scanner Utility
  BOARD:   Arduino Uno / Nano (also works on Mega & ESP8266)
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  Every I2C device (16x2 LCDs, OLED screens, BMP280 sensors, RTC modules) has
  a unique 7-bit hexadecimal address such as 0x27, 0x3C, 0x3F, or 0x76.
  This utility scans all valid I2C addresses (8 to 119) and prints every
  responding device's address in the Serial Monitor.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  I2C Device Pin           -> Connect To Arduino Uno/Nano Pin
  ------------------------------------------------------------------------------
  VCC                      -> 5V (or 3.3V if your module is 3.3V-only!)
  GND                      -> GND
  SDA (Data)               -> Analog Pin A4 (GPIO 4 / D2 on ESP8266)
  SCL (Clock)              -> Analog Pin A5 (GPIO 5 / D1 on ESP8266)
  ------------------------------------------------------------------------------
  Note: Open Tools -> Serial Monitor and set the baud rate to 9600 to view
  discovered addresses. Press the Arduino RESET button to scan again.

  REQUIRED LIBRARIES:
  - Wire (built into the Arduino IDE).
  ==============================================================================
*/

#include <Wire.h> // Built-in Arduino library for I2C (Two-Wire Interface) communication

void setup() {
  // Start Serial communication at 9600 baud so we can print results to the PC
  Serial.begin(9600);
  Serial.println();
  Serial.println(F("I2C Scanner: Scanning addresses 0x08 to 0x77..."));

  byte deviceCount = 0; // Keeps track of how many I2C devices respond

  // Initialize the I2C bus as the controller (master)
  Wire.begin();

  // Valid 7-bit I2C addresses for peripherals range from 8 (0x08) to 119 (0x77)
  for (byte address = 8; address < 120; address++) {
    // Attempt to start communication with the current address
    Wire.beginTransmission(address);

    // endTransmission() returns 0 if a device acknowledged (ACK) at this address
    if (Wire.endTransmission() == 0) {
      Serial.print(F("Found I2C device at decimal "));
      Serial.print(address, DEC);
      Serial.print(F(" (0x"));
      if (address < 16) {
        Serial.print(F("0")); // Pad single-digit hex values with a leading zero
      }
      Serial.print(address, HEX);
      Serial.println(F(")"));

      deviceCount++; // Increase count of detected devices
      delay(1);      // Short pause before testing the next address
    }
  }

  Serial.println(F("Scan complete."));
  Serial.print(F("Total I2C device(s) found: "));
  Serial.println(deviceCount, DEC);
}

void loop() {
  // Nothing needed in loop() because scanning once on startup is enough.
  // Press the RESET button on your Arduino to run another scan.
}
