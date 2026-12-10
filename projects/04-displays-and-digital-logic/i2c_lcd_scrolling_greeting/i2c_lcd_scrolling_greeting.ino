/*
  ==============================================================================
  PROJECT: I2C 16x2 LCD Scrolling Greeting (Non-Blocking + Animated Custom Char)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner -> Intermediate Custom LCD Graphics
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - Non-Blocking `millis()` Scroll Scheduler: Smoothly scrolls the greeting at
    300 ms per column without using blocking `delay()`.
  - Animated Custom 5x8 Glyph: Updates CGRAM slot 0 every 900 ms so the smiley
    character periodically winks in real time!

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Uno/Nano Pin
  ------------------------------------------------------------------------------
  16x2 I2C LCD VCC / GND   -> 5V / GND
  16x2 I2C LCD SDA / SCL   -> Analog Pin A4 / Analog Pin A5
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES (Install from Arduino Library Manager):
  - LCD_I2C (by Blackhack)
  ==============================================================================
*/

#include <LCD_I2C.h>

LCD_I2C lcd(0x27, 16, 2);

// Two 5x8 custom character frames stored for CGRAM slot 0
uint8_t happyOpen[8] = {
  0b00000, 0b10001, 0b00000, 0b00000,
  0b10001, 0b01110, 0b00000, 0b00000
};

uint8_t happyWink[8] = {
  0b00000, 0b10000, 0b00011, 0b00000,
  0b10001, 0b01110, 0b00000, 0b00000
};

const unsigned long SCROLL_INTERVAL_MS = 300UL;
const unsigned long WINK_INTERVAL_MS = 900UL;

unsigned long lastScrollAt = 0;
unsigned long lastWinkAt = 0;
bool isWinking = false;

void setup() {
  lcd.begin();
  lcd.backlight();
  lcd.createChar(0, happyOpen);

  lcd.setCursor(0, 0);
  lcd.print(F(" ATL Welcomes You "));
  lcd.write(0); // Display animated custom character slot 0
}

void loop() {
  unsigned long now = millis();

  // 1. Shift text smoothly every 300 ms
  if (now - lastScrollAt >= SCROLL_INTERVAL_MS) {
    lastScrollAt = now;
    lcd.scrollDisplayLeft();
  }

  // 2. Toggle custom smiley frame in CGRAM (updates live without clearing LCD!)
  if (now - lastWinkAt >= WINK_INTERVAL_MS) {
    lastWinkAt = now;
    isWinking = !isWinking;
    lcd.createChar(0, isWinking ? happyWink : happyOpen);
  }
}
