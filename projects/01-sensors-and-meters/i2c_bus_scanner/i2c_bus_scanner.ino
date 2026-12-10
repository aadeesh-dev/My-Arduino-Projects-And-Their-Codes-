/*
  ==============================================================================
  PROJECT: I2C Bus Diagnostic Scanner (100kHz/400kHz + Chip Fingerprinting)
  BOARD:   Arduino Uno / Nano / Mega / ESP8266
  LEVEL:   Beginner -> Advanced Diagnostic Tool
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - Dual-Speed Bus Probing: Scans at both Standard Mode (100 kHz) and Fast
    Mode (400 kHz) to verify pull-up resistor signal integrity on your breadboard!
  - Automatic Device Fingerprinting: Identifies common modules by I2C address
    (e.g., 0x27/0x3F = PCF8574 LCD, 0x3C/0x3D = SSD1306 OLED, 0x76/0x77 = BMP280).
  - Interactive Rescan: Type 'r' in Serial Monitor (9600 baud) to re-scan any
    time without pressing the hardware RESET button.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  I2C Device Pin           -> Connect To Arduino Uno/Nano Pin
  ------------------------------------------------------------------------------
  VCC                      -> 5V (or 3.3V if module is 3.3V-only!)
  GND                      -> GND
  SDA (Data)               -> Analog Pin A4 (D2 / GPIO 4 on ESP8266)
  SCL (Clock)              -> Analog Pin A5 (D1 / GPIO 5 on ESP8266)
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  - Wire (built into the Arduino IDE).
  ==============================================================================
*/

#include <Wire.h>

// Maps common hobby I2C addresses to likely hardware modules
const __FlashStringHelper* identifyDevice(byte addr) {
  switch (addr) {
    case 0x20: case 0x21: case 0x22: case 0x23:
    case 0x24: case 0x25: case 0x26: case 0x27:
      return F("PCF8574 I/O Expander / 16x2 I2C LCD Backpack");
    case 0x38: case 0x39:
      return F("AHT10/AHT20 Humidity Sensor or PCF8574A");
    case 0x3C: case 0x3D:
      return F("SSD1306 / SH1106 128x64 OLED Display");
    case 0x3F:
      return F("PCF8574A 16x2 I2C LCD Backpack");
    case 0x40:
      return F("PCA9685 PWM Servo Driver / INA219 / HTU21D");
    case 0x48: case 0x49: case 0x4A: case 0x4B:
      return F("ADS1115 16-bit ADC / TMP102 Temp Sensor");
    case 0x50: case 0x57:
      return F("AT24C32 / AT24C256 I2C EEPROM");
    case 0x68:
      return F("MPU6050 IMU Gyro+Accel OR DS3231 / DS1307 RTC");
    case 0x69:
      return F("MPU6050 (AD0=HIGH) / MPU9250 IMU");
    case 0x76: case 0x77:
      return F("BMP280 / BME280 Barometric Pressure Sensor");
    default:
      return F("Unknown / Custom I2C Peripheral");
  }
}

void runBusScan(uint32_t clockHz) {
  Wire.setClock(clockHz);
  Serial.print(F("\n--- Scanning I2C Bus @ "));
  Serial.print(clockHz / 1000);
  Serial.println(F(" kHz (0x08..0x77) ---"));

  byte foundCount = 0;
  byte errorCount = 0;

  for (byte address = 8; address < 120; address++) {
    Wire.beginTransmission(address);
    byte status = Wire.endTransmission();

    if (status == 0) {
      foundCount++;
      Serial.print(F("  [ACK] 0x"));
      if (address < 16) Serial.print('0');
      Serial.print(address, HEX);
      Serial.print(F(" (dec "));
      Serial.print(address, DEC);
      Serial.print(F(") -> "));
      Serial.println(identifyDevice(address));
    } else if (status == 4) {
      // Status 4 = unknown I2C bus error (often missing pull-ups or shorted SDA/SCL)
      errorCount++;
      Serial.print(F("  [BUS ERR] Unknown error at 0x"));
      if (address < 16) Serial.print('0');
      Serial.println(address, HEX);
    }
  }

  Serial.print(F("Summary: "));
  Serial.print(foundCount);
  Serial.print(F(" device(s) found, "));
  Serial.print(errorCount);
  Serial.println(F(" bus error(s)."));
}

void performFullDiagnostics() {
  runBusScan(100000UL); // Standard Mode (100 kHz)
  runBusScan(400000UL); // Fast Mode (400 kHz) — verifies pull-up strength
  Wire.setClock(100000UL);
  Serial.println(F("\nTip: Send 'r' in Serial Monitor anytime to re-scan."));
}

void setup() {
  Serial.begin(9600);
  Wire.begin();
  // Wire.setWireTimeout(3000, true) prevents hangs if SDA/SCL is shorted on AVR
#if defined(WIRE_HAS_TIMEOUT)
  Wire.setWireTimeout(3000, true);
#endif

  Serial.println(F("================================================="));
  Serial.println(F("  I2C Bus Diagnostic Scanner (100kHz + 400kHz)"));
  Serial.println(F("================================================="));
  performFullDiagnostics();
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == 'r' || cmd == 'R') {
      performFullDiagnostics();
    }
  }
}
