/*
  ==============================================================================
  PROJECT: Bluetooth RC Car (L298N Driver + RGB Headlights + Horn + Failsafe)
  BOARD:   Arduino Uno / Nano
  LEVEL:   Intermediate
  ==============================================================================

  HOW IT WORKS:
  An HC-05 Bluetooth module connects over UART Serial (9600 baud) to receive
  commands from a smartphone controller app:
  - Drives left & right motor pairs via an L298N H-bridge (PWM speed control).
  - Controls an RGB status/headlight LED (Red = disconnected, Green = idle,
    Yellow = reversing, White = headlight ON).
  - Controls a horn buzzer and 10 speed levels ('0'-'9').
  - Built-in failsafe: stops all motors automatically if no Bluetooth signal
    arrives for more than 5 seconds.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To Arduino Pin
  ------------------------------------------------------------------------------
  L298N ENA (Remove jumper)-> Digital Pin 3 (PWM - Left motor speed)
  L298N IN1                -> Digital Pin 4 (Left direction A)
  L298N IN2                -> Digital Pin 5 (Left direction B)
  L298N IN3                -> Digital Pin 6 (Right direction A)
  L298N IN4                -> Digital Pin 7 (Right direction B)
  L298N ENB (Remove jumper)-> Digital Pin 9 (PWM - Right motor speed)
  L298N 12V & GND          -> External Battery Pack (7.4V-12V) + Common GND to Arduino
  L298N 5V                 -> Arduino VIN / 5V (only if battery <= 12V & jumper on)
  RGB LED Red leg          -> Digital Pin 10 (PWM, via 220 Ohm resistor)
  RGB LED Green leg        -> Digital Pin 11 (PWM, via 220 Ohm resistor)
  RGB LED Blue leg         -> Digital Pin 12 (via 220 Ohm resistor)
  RGB LED Common Cathode(-)-> GND
  Horn Buzzer (+)          -> Digital Pin 13
  Horn Buzzer (-)          -> GND
  HC-05 VCC                -> 5V
  HC-05 GND                -> GND
  HC-05 TX                 -> Digital Pin 0 (RX) [Unplug during code upload!]
  HC-05 RX                 -> Digital Pin 1 (TX) [Use 1k+2k voltage divider]
  ------------------------------------------------------------------------------
  Note: See `assets/wiring_diagram.png` for the general L298N + HC-05 layout,
  and follow the exact pin numbers above to match this code.

  REQUIRED LIBRARIES:
  None (uses built-in Arduino functions only).
  ==============================================================================
*/

// ---------------- MOTOR PINS (L298N) ----------------
#define ENA 3 // PWM pin controlling Left motors speed (0-255)
#define IN1 4 // Left motors direction control 1
#define IN2 5 // Left motors direction control 2

#define ENB 9 // PWM pin controlling Right motors speed (0-255)
#define IN3 6 // Right motors direction control 1
#define IN4 7 // Right motors direction control 2

// ---------------- OTHER PINS ----------------
#define buzPin 13 // Horn buzzer pin
#define rPin 10   // RGB LED Red channel
#define gPin 11   // RGB LED Green channel
#define bPin 12   // RGB LED Blue channel

// State variables
int valSpeed = 255;              // Default speed (maximum = 255)
bool btConnected = false;        // Tracks whether commands are actively arriving
unsigned long lastCmdTime = 0;   // Timestamp (ms) of the last received Bluetooth byte

// ---------------- SETUP ----------------
void setup() {
  // Start Serial at 9600 baud (standard HC-05 Bluetooth data rate)
  Serial.begin(9600);

  // Configure all L298N motor pins as outputs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Configure horn and RGB LED pins as outputs
  pinMode(buzPin, OUTPUT);
  pinMode(rPin, OUTPUT);
  pinMode(gPin, OUTPUT);
  pinMode(bPin, OUTPUT);

  // Start safely stopped
  StopMotors();

  // Bluetooth NOT connected yet -> Glow RED
  setRGB(255, 0, 0);
}

// ---------------- MAIN LOOP ----------------
void loop() {
  // If any Bluetooth command byte is waiting in the Serial buffer:
  if (Serial.available() > 0) {
    btConnected = true;
    lastCmdTime = millis(); // Reset failsafe timer
    setRGB(0, 255, 0);      // Green = Connected / Ready

    char cmd = Serial.read(); // Read the 1-character command
    handleCommand(cmd);       // Execute movement, speed, horn, or light action
  }

  // Failsafe: if no command arrives for > 5 seconds, stop motors & show Red
  if (btConnected && (millis() - lastCmdTime > 5000)) {
    btConnected = false;
    StopMotors();
    setRGB(255, 0, 0); // Red = Disconnected / Failsafe triggered
  }
}

// ---------------- COMMAND HANDLER ----------------
void handleCommand(char cmd) {
  // Turn OFF status RGB while actively driving (reverse/headlights override below)
  if (cmd == 'F' || cmd == 'B' || cmd == 'L' || cmd == 'R' ||
      cmd == 'G' || cmd == 'H' || cmd == 'I' || cmd == 'J') {
    setRGB(0, 0, 0);
  }

  switch (cmd) {
    case 'F': // Forward
      moveForward(valSpeed);
      break;

    case 'B': // Backward (show Yellow reverse warning light)
      setRGB(255, 255, 0);
      moveBackward(valSpeed);
      break;

    case 'L': // Spin Left
      turnLeft(valSpeed);
      break;

    case 'R': // Spin Right
      turnRight(valSpeed);
      break;

    case 'G': // Forward-Left arc (left wheels at 25% speed)
      moveCustom(valSpeed / 4, valSpeed);
      break;

    case 'H': // Forward-Right arc (right wheels at 25% speed)
      moveCustom(valSpeed, valSpeed / 4);
      break;

    case 'I': // Backward-Left arc (Yellow light + slow left reverse)
      setRGB(255, 255, 0);
      moveCustom(-valSpeed / 4, -valSpeed);
      break;

    case 'J': // Backward-Right arc (Yellow light + slow right reverse)
      setRGB(255, 255, 0);
      moveCustom(-valSpeed, -valSpeed / 4);
      break;

    case 'S': // Stop
      StopMotors();
      break;

    // HORN CONTROL
    case 'Y': digitalWrite(buzPin, HIGH); break; // Horn ON
    case 'y': digitalWrite(buzPin, LOW);  break; // Horn OFF

    // HEADLIGHT CONTROL
    case 'X': setRGB(255, 255, 255); break; // Headlight ON (White)
    case 'x': setRGB(0, 0, 0);       break; // Headlight OFF

    // SPEED PRESETS (0 = stopped, 9 = max speed 255)
    case '0': SetSpeed(0);   break;
    case '1': SetSpeed(25);  break;
    case '2': SetSpeed(50);  break;
    case '3': SetSpeed(75);  break;
    case '4': SetSpeed(100); break;
    case '5': SetSpeed(125); break;
    case '6': SetSpeed(150); break;
    case '7': SetSpeed(175); break;
    case '8': SetSpeed(200); break;
    case '9': SetSpeed(255); break;
  }
}

// ---------------- MOTOR FUNCTIONS ----------------
void SetSpeed(int s) {
  valSpeed = s;
}

// Spin both left and right motors forward
void moveForward(int s) {
  analogWrite(ENA, s);
  analogWrite(ENB, s);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Spin both left and right motors backward
void moveBackward(int s) {
  analogWrite(ENA, s);
  analogWrite(ENB, s);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Pivot left: left motors backward, right motors forward
void turnLeft(int s) {
  analogWrite(ENA, s);
  analogWrite(ENB, s);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

// Pivot right: left motors forward, right motors backward
void turnRight(int s) {
  analogWrite(ENA, s);
  analogWrite(ENB, s);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// Independent speed/direction control for curved steering (-255 to +255)
void moveCustom(int leftSpeed, int rightSpeed) {
  // LEFT MOTOR PAIR
  if (leftSpeed >= 0) {
    analogWrite(ENA, leftSpeed);
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else {
    analogWrite(ENA, -leftSpeed); // Convert negative speed to positive PWM magnitude
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  }

  // RIGHT MOTOR PAIR
  if (rightSpeed >= 0) {
    analogWrite(ENB, rightSpeed);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else {
    analogWrite(ENB, -rightSpeed);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  }
}

// Disable PWM enable pins to cut power to all motors
void StopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// ---------------- RGB FUNCTION ----------------
// Set Red, Green, and Blue brightness (0-255 each)
void setRGB(int r, int g, int b) {
  analogWrite(rPin, r);
  analogWrite(gPin, g);
  analogWrite(bPin, b);
}
