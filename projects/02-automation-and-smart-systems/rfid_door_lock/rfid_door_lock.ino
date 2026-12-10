/*
  ==============================================================================
  PROJECT: Smart RFID Door Lock with Servo & Status LEDs
  BOARD:   Arduino Uno / Nano
  LEVEL:   Intermediate
  ==============================================================================

  HOW IT WORKS:
  An MFRC522 RFID reader scans 13.56 MHz RFID cards/keyfobs over the SPI bus.
  - Authorized card: Flashes the Green LED, moves the servo to 100 degrees
    (unlocked), and automatically re-locks to 0 degrees after 5 seconds.
  - Unauthorized card: Flashes the Red LED and keeps the door locked.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Uno/Nano Pin
  ------------------------------------------------------------------------------
  RC522 3.3V               -> 3.3V  (IMPORTANT: Do NOT connect RC522 to 5V!)
  RC522 GND                -> GND
  RC522 RST                -> Digital Pin 9
  RC522 SDA (SS)           -> Digital Pin 10
  RC522 MOSI               -> Digital Pin 11 (Hardware SPI MOSI)
  RC522 MISO               -> Digital Pin 12 (Hardware SPI MISO)
  RC522 SCK                -> Digital Pin 13 (Hardware SPI SCK)
  RC522 IRQ                -> Leave disconnected
  Servo Signal (Orange)    -> Digital Pin 3
  Servo VCC (Red)          -> 5V
  Servo GND (Brown)        -> GND
  Red LED (+)              -> Digital Pin 5 (via a 220 Ohm resistor)
  Red LED (-)              -> GND
  Green LED (+)            -> Digital Pin 6 (via a 220 Ohm resistor)
  Green LED (-)            -> GND
  ------------------------------------------------------------------------------
  Tip: Scan a new card and check Serial Monitor (9600 baud) to see its ID,
  then add that ID string to the `accessGranted` array below!

  REQUIRED LIBRARIES:
  - SPI (built into Arduino IDE)
  - Servo (built into Arduino IDE)
  - RFID (included in this repository's `libraries/RFID/` folder)
  ==============================================================================
*/

#include <SPI.h>   // Built-in library for SPI bus communication (Pins 11, 12, 13)
#include <RFID.h>  // RC522 RFID library (uses Pins 10 for SDA/SS and 9 for RST)
#include <Servo.h> // Built-in library to rotate the door lock servo

// Initialize the RFID reader: SDA (Chip Select) on Pin 10, RST (Reset) on Pin 9
RFID rfid(10, 9);

unsigned char status;
unsigned char str[MAX_LEN]; // Buffer holding raw bytes read from the RFID tag (MAX_LEN = 16)

// List of authorized RFID card IDs (replace with your own card IDs from Serial Monitor)
String accessGranted[2] = {"15922114122", "439125403"};
int accessGrantedSize = 2; // Total number of authorized cards in the array

// Door lock servo and angle limits
Servo lockServo;
int lockPos = 0;     // 0 degrees = Door Locked
int unlockPos = 100; // 100 degrees = Door Unlocked
boolean locked = true;

// Status LED pins
int redLEDPin = 5;   // Blinks when access is denied
int greenLEDPin = 6; // Blinks when access is granted

// Non-blocking auto-relock timer variables
unsigned long unlockTime = 0;             // Stores millis() timestamp when unlocked
const unsigned long LOCK_DURATION = 5000; // Auto-lock delay: 5000 ms (5 seconds)

void setup() {
  // Start Serial Monitor at 9600 baud so we can read card IDs and status logs
  Serial.begin(9600);
  Serial.println(F("Initializing RFID Door Lock..."));

  // Start the SPI bus and initialize the RC522 RFID module
  SPI.begin();
  rfid.init();

  // Configure LED pins as outputs and run a quick startup blink test
  pinMode(redLEDPin, OUTPUT);
  pinMode(greenLEDPin, OUTPUT);
  digitalWrite(redLEDPin, HIGH);
  delay(200);
  digitalWrite(greenLEDPin, HIGH);
  delay(200);
  digitalWrite(redLEDPin, LOW);
  delay(200);
  digitalWrite(greenLEDPin, LOW);

  // Attach the servo on Pin 3 and move it to the locked position
  lockServo.attach(3);
  lockServo.write(lockPos);

  Serial.println(F("Ready! Place an RFID card or tag near the reader..."));
}

void loop() {
  // 1. Check if an RFID card/tag is present in the reader's RF field
  if (rfid.findCard(PICC_REQIDL, str) == MI_OK) {
    Serial.println(F("Card detected!"));
    String cardId = ""; // Will store the card's unique ID as text

    // 2. Run anti-collision to read the 4-byte serial number cleanly
    if (rfid.anticoll(str) == MI_OK) {
      Serial.print(F("Card ID: "));
      for (int i = 0; i < 4; i++) {
        // Convert each byte's upper and lower 4-bit nibbles into decimal digits
        cardId = cardId + (0x0F & (str[i] >> 4));
        cardId = cardId + (0x0F & str[i]);
      }
      Serial.println(cardId);

      // 3. Verify whether this card ID is in our authorized list
      checkAccess(cardId);
    }

    // Lock onto this card temporarily so a single tap isn't read multiple times
    rfid.selectTag(str);
  }

  // 4. Auto-relock: if unlocked and 5 seconds have passed, rotate servo back to 0°
  if (locked == false && millis() - unlockTime >= LOCK_DURATION) {
    lockServo.write(lockPos);
    locked = true;
    Serial.println(F("5 seconds elapsed -> Locking door automatically..."));
    digitalWrite(greenLEDPin, LOW);
  }

  // Put the current card into halt state until it is removed and tapped again
  rfid.halt();
}

// Helper function that checks if `cardId` matches any entry in `accessGranted[]`
void checkAccess(String cardId) {
  boolean granted = false;

  // Loop through every authorized card ID
  for (int i = 0; i <= (accessGrantedSize - 1); i++) {
    if (accessGranted[i] == cardId) {
      Serial.println(F("Access Granted!"));
      granted = true;

      // Unlock only if the door is currently locked
      if (locked == true) {
        lockServo.write(unlockPos);
        locked = false;
        unlockTime = millis(); // Record exact timestamp of unlock
        Serial.println(F("Unlocking door for 5 seconds..."));

        // Blink Green LED twice to confirm unlock
        digitalWrite(greenLEDPin, HIGH);
        delay(200);
        digitalWrite(greenLEDPin, LOW);
        delay(200);
        digitalWrite(greenLEDPin, HIGH);
        delay(200);
        digitalWrite(greenLEDPin, LOW);
        delay(200);
      }
    }
  }

  // If no match was found in the authorized list, deny access
  if (!granted) {
    Serial.println(F("Access Denied! Unknown card."));

    // Blink Red LED twice to signal rejection
    digitalWrite(redLEDPin, HIGH);
    delay(200);
    digitalWrite(redLEDPin, LOW);
    delay(200);
    digitalWrite(redLEDPin, HIGH);
    delay(200);
    digitalWrite(redLEDPin, LOW);
    delay(200);
  }
}
