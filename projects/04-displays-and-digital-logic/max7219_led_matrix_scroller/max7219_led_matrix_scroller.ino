/*
  ==============================================================================
  PROJECT: MAX7219 8x8 LED Matrix Banner (Live Serial Text & Speed Control)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner -> Intermediate Interactive Display Controller
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - Live Serial Text & Control Interface (9600 baud):
    Send any message in Serial Monitor to change the scrolling marquee on the
    fly without re-uploading! Also supports commands:
      * `!fast` / `!slow` / `!med` -> Adjust scroll speed dynamically
      * `!inv`                     -> Toggle inverted display (lit background)
      * `!bri 0..15`               -> Adjust LED matrix brightness (0-15)
  - Smooth non-blocking `MD_Parola` frame animation.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  MAX7219 Matrix Pin       -> Connect To Arduino Uno/Nano Pin
  ------------------------------------------------------------------------------
  VCC / GND                -> 5V / GND
  DIN (Data In)            -> Digital Pin 12
  CS  (Load / Chip Select) -> Digital Pin 11
  CLK (Clock)              -> Digital Pin 10
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES (Install from Arduino Library Manager):
  - MD_Parola
  - MD_MAX72XX
  - SPI (built into Arduino IDE)
  ==============================================================================
*/

#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 6
#define DATA_PIN 12
#define CLK_PIN 10
#define CS_PIN 11

MD_Parola parola = MD_Parola(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

const uint8_t BUF_SIZE = 96;
char currentMessage[BUF_SIZE] = "Aadeesh Jain is Ironman";
char nextMessage[BUF_SIZE] = "";
bool newMessagePending = false;
bool inverted = false;
uint16_t scrollSpeedMs = 60;

void handleSerialInput() {
  if (!Serial.available()) return;
  String line = Serial.readStringUntil('\n');
  line.trim();
  if (line.length() == 0) return;

  if (line == "!fast") {
    scrollSpeedMs = 30;
    parola.setSpeed(scrollSpeedMs);
    Serial.println(F("[CMD] Speed: FAST (30ms)"));
  } else if (line == "!med") {
    scrollSpeedMs = 60;
    parola.setSpeed(scrollSpeedMs);
    Serial.println(F("[CMD] Speed: MEDIUM (60ms)"));
  } else if (line == "!slow") {
    scrollSpeedMs = 110;
    parola.setSpeed(scrollSpeedMs);
    Serial.println(F("[CMD] Speed: SLOW (110ms)"));
  } else if (line == "!inv") {
    inverted = !inverted;
    parola.setInvert(inverted);
    Serial.println(inverted ? F("[CMD] Display INVERTED") : F("[CMD] Display NORMAL"));
  } else if (line.startsWith("!bri ")) {
    int level = constrain(line.substring(5).toInt(), 0, 15);
    parola.setIntensity((uint8_t)level);
    Serial.print(F("[CMD] Brightness set to "));
    Serial.println(level);
  } else {
    line.toCharArray(nextMessage, BUF_SIZE);
    newMessagePending = true;
    Serial.print(F("[MSG] Queued new text: "));
    Serial.println(nextMessage);
  }
}

void setup() {
  Serial.begin(9600);
  parola.begin();
  parola.setIntensity(4); // Balanced brightness (0..15) to avoid USB overcurrent
  parola.setSpeed(scrollSpeedMs);
  parola.setPause(0);
  parola.displayClear();
  parola.displayText(currentMessage, PA_LEFT, scrollSpeedMs, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);

  Serial.println(F("[INIT] MAX7219 Marquee Ready."));
  Serial.println(F("Type text in Serial Monitor to scroll live, or !fast / !med / !slow / !inv / !bri 0..15"));
}

void loop() {
  handleSerialInput();

  if (parola.displayAnimate()) {
    if (newMessagePending) {
      strncpy(currentMessage, nextMessage, BUF_SIZE);
      currentMessage[BUF_SIZE - 1] = '\0';
      newMessagePending = false;
    }
    parola.displayReset();
  }
}
