/*
  ==============================================================================
  PROJECT: I2C 16x2 LCD Scrolling Greeting & Custom Smiley Character
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  Displays a custom 5x8 pixel smiley icon alongside the scrolling welcome text
  `"ATL Welcomes You"` on a 16x2 I2C LCD module (`0x27`). Uses `PROGMEM` / `F()`
  to store strings in Flash memory instead of precious SRAM.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Uno/Nano Pin
  ------------------------------------------------------------------------------
  16x2 I2C LCD VCC         -> 5V
  16x2 I2C LCD GND         -> GND
  16x2 I2C LCD SDA         -> Analog Pin A4 (I2C Data)
  16x2 I2C LCD SCL         -> Analog Pin A5 (I2C Clock)
  ------------------------------------------------------------------------------
  Note: If nothing appears on screen, twist the blue contrast potentiometer on
  the back of the I2C backpack, or verify the address (0x27 vs 0x3F) using the
  `i2c_bus_scanner` project.

  REQUIRED LIBRARIES (Install from Arduino Library Manager):
  - LCD_I2C (by Blackhack)
  ==============================================================================
*/

#include <LCD_I2C.h> // Library for PCF8574-based 16x2 I2C LCD modules

// Initialize the LCD at I2C address 0x27, with 16 columns and 2 rows
LCD_I2C lcd(0x27, 16, 2);

// Define a custom 5x8 pixel character (smiley face) using binary bitmasks.
// Each row has 5 visible bits (1 = pixel ON, 0 = pixel OFF).
uint8_t happy[8] = {
  0b00000,
  0b10001, // Two eyes
  0b00000,
  0b00000,
  0b10001, // Smile corners
  0b01110, // Smile curve
  0b00000,
  0b00000,
};

void setup() {
  // Initialize the LCD hardware and turn on the LED backlight
  lcd.begin();
  lcd.backlight();

  // Register our custom smiley bitmap into custom character slot 0 (slots 0-7 available)
  lcd.createChar(0, happy);

  // Move cursor to top-left (column 0, row 0) and print the greeting once
  lcd.setCursor(0, 0);
  lcd.print(F(" ATL Welcomes You "));
  lcd.write(0); // Draw the custom smiley character from slot 0
}

void loop() {
  // Shift the entire display buffer 1 character to the left every 300ms
  lcd.scrollDisplayLeft();
  delay(300);
}
