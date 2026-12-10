/*
  ==============================================================================
  PROJECT: ESP8266 Wi-Fi Multi-LED Home Automation Web Server (Siri / Shortcuts Ready)
  BOARD:   NodeMCU 1.0 (ESP-12E Module) / ESP8266
  LEVEL:   Beginner-Intermediate
  ==============================================================================

  HOW IT WORKS:
  Hosts a lightweight HTTP web server on your ESP8266 that exposes simple URL
  endpoints (`/red`, `/green`, `/yellow`) to toggle three LEDs or relays.
  You can click the buttons in any web browser OR call those exact URLs from
  Apple Siri Shortcuts ("Get Contents of URL") to trigger lights by voice!

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To NodeMCU ESP8266 Pin
  ------------------------------------------------------------------------------
  Red LED (+)              -> D1 (GPIO 5) via a 220 Ohm resistor
  Red LED (-)              -> GND
  Green LED (+)            -> D2 (GPIO 4) via a 220 Ohm resistor
  Green LED (-)            -> GND
  Yellow LED (+)           -> D3 (GPIO 0) via a 220 Ohm resistor
  Yellow LED (-)           -> GND
  ------------------------------------------------------------------------------
  Before uploading: Edit `wifi_info.h` (or update ssid/password below) with your
  Wi-Fi network name and password, then open Serial Monitor at 115200 baud to
  see the ESP8266's IP address!

  REQUIRED LIBRARIES:
  - ESP8266WiFi & ESP8266WebServer (included with ESP8266 board package).
  ==============================================================================
*/

#include <ESP8266WiFi.h>      // Connects ESP8266 to Wi-Fi
#include <ESP8266WebServer.h> // Runs an HTTP web server on port 80
#include "wifi_info.h"        // Stores Wi-Fi SSID, password, and wifi_connect() helper

// GPIO pin assignments on NodeMCU ESP8266
const int redPin = D1;    // GPIO 5 - Red LED / Channel 1
const int greenPin = D2;  // GPIO 4 - Green LED / Channel 2
const int yellowPin = D3; // GPIO 0 - Yellow LED / Channel 3

// Create HTTP server on port 80
ESP8266WebServer server(80);

void setup() {
  // Start Serial Monitor at 115200 baud so we can read the assigned IP address
  Serial.begin(115200);
  Serial.println();

  // Configure all 3 LED pins as outputs and start with them OFF
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(yellowPin, LOW);

  // Connect to Wi-Fi using the helper defined in wifi_info.h
  wifi_connect();

  // Register HTTP endpoints (also callable directly from Apple Siri Shortcuts)
  server.on("/", HTTP_GET, handleRoot);
  server.on("/red", HTTP_GET, []() { handleLED(redPin); });
  server.on("/green", HTTP_GET, []() { handleLED(greenPin); });
  server.on("/yellow", HTTP_GET, []() { handleLED(yellowPin); });

  // Start the web server
  server.begin();
  Serial.println(F("HTTP server started! Open the IP above in your browser."));
}

void loop() {
  // Listen for incoming browser or Siri Shortcut HTTP requests
  server.handleClient();
}

// Serve the main HTML control page
void handleRoot() {
  String html = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>NodeMCU LED Control</title></head><body style='font-family:sans-serif;text-align:center;margin-top:40px;'>";
  html += "<h1>NodeMCU LED Control</h1>";
  html += "<p>Red LED: <a href='/red'><button style='background-color:red;color:white;padding:10px 20px;border:none;border-radius:6px;'>Toggle</button></a></p>";
  html += "<p>Green LED: <a href='/green'><button style='background-color:green;color:white;padding:10px 20px;border:none;border-radius:6px;'>Toggle</button></a></p>";
  html += "<p>Yellow LED: <a href='/yellow'><button style='background-color:gold;color:black;padding:10px 20px;border:none;border-radius:6px;'>Toggle</button></a></p>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

// Toggle the given LED pin (ON <-> OFF) and redirect back to "/"
void handleLED(int ledPin) {
  digitalWrite(ledPin, !digitalRead(ledPin));
  server.sendHeader("Location", "/");
  server.send(303); // HTTP 303 See Other redirects browser cleanly back home
}
