/*
  ==============================================================================
  PROJECT: MAX7219 8x8 LED Matrix Scrolling Text Banner
  BOARD:   Arduino Uno / Nano
  LEVEL:   Beginner
  ==============================================================================

  HOW IT WORKS:
  Uses 6 daisy-chained 8x8 MAX7219 LED matrix modules (FC16 hardware layout)
  to smoothly scroll custom text across a 48x8 LED marquee using the `MD_Parola`
  and `MD_MAX72XX` libraries.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  MAX7219 Matrix Pin       -> Connect To Arduino Uno/Nano Pin
  ------------------------------------------------------------------------------
  VCC                      -> 5V (Use external 5V supply if chaining many modules)
  GND                      -> GND
  DIN (DATA IN)            -> Digital Pin 12
  CS  (LOAD / Chip Select) -> Digital Pin 11
  CLK (Clock)              -> Digital Pin 10
  ------------------------------------------------------------------------------
  Note: Always connect wires to the INPUT side (DIN) of the first matrix module;
  the remaining modules connect DOUT -> DIN in a chain. Change `MAX_DEVICES`
  below if you have 4 or 8 matrix blocks instead of 6.

  REQUIRED LIBRARIES (Install from Arduino Library Manager):
  - MD_Parola
  - MD_MAX72XX
  - SPI (built into Arduino IDE)
  ==============================================================================
*/

#include <MD_Parola.h>  // High-level text animation & scrolling effects library
#include <MD_MAX72xx.h> // Low-level MAX7219 LED matrix driver
#include <SPI.h>        // SPI communication support

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW // Standard green/blue FC-16 module wiring
#define MAX_DEVICES 6                     // Total number of 8x8 LED matrix blocks chained
#define DATA_PIN 12                       // DIN pin connected to Arduino Pin 12
#define CLK_PIN 10                        // CLK pin connected to Arduino Pin 10
#define CS_PIN 11                         // CS/LOAD pin connected to Arduino Pin 11

// Create the MD_Parola controller using software SPI on our chosen pins
MD_Parola parola = MD_Parola(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

void setup() {
  // Initialize all chained MAX7219 matrix displays
  parola.begin();

  // Set scroll speed in ms per frame (higher number = slower scroll)
  parola.setSpeed(100);

  // Pause time (0 ms) between entry and exit animations
  parola.setPause(0);

  // Clear all LEDs before starting
  parola.displayClear();

  // Configure the scrolling message, alignment, speed, and scroll direction
  parola.displayText(
    "Aadeesh Jain is Ironman",
    PA_LEFT,
    parola.getSpeed(),
    parola.getPause(),
    PA_SCROLL_LEFT,
    PA_SCROLL_LEFT
  );
}

void loop() {
  // Advance the scroll animation by one step; returns true when finished
  if (parola.displayAnimate()) {
    // Restart the scrolling animation seamlessly in an endless loop
    parola.displayReset();
  }
}
