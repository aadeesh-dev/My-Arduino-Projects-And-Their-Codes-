/*
  ==============================================================================
  PROJECT: ESP8266 Wi-Fi Automatic School Bell Web Controller
  AUTHOR:  Aadeesh Jain
  BOARD:   NodeMCU 1.0 (ESP-12E Module) / ESP8266
  LEVEL:   Intermediate
  ==============================================================================

  HOW IT WORKS:
  Turns a NodeMCU ESP8266 into a glassmorphic web-controlled School Bell switch.
  Connect your phone or school PC to the same Wi-Fi network, open the ESP8266's
  IP address printed in Serial Monitor, and tap ON (`/bell-on`) or OFF
  (`/bell-off`) to ring or silence a relay-controlled school bell (or test LED).

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To NodeMCU ESP8266 Pin
  ------------------------------------------------------------------------------
  Relay Module IN / LED(+) -> D3 (GPIO 0) [Note: keep D3 floating/HIGH at boot!]
  Relay Module VCC / LED(-) -> 3V3 or 5V Vin (for 5V relay) / GND
  Relay COM & NO           -> Wired in series with the AC/DC School Bell power
  ------------------------------------------------------------------------------
  Before uploading: Replace YOUR_WIFI_SSID and YOUR_WIFI_PASSWORD below!
  Check `web_mockup/` in this folder for the standalone HTML/CSS/JS UI design!

  REQUIRED LIBRARIES:
  - ESP8266WiFi (included with ESP8266 board package).
  ==============================================================================
*/

#include <ESP8266WiFi.h> // Provides WiFiClient and WiFiServer for ESP8266

// Replace with your Wi-Fi network name and password before flashing
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

#define BELL D3 // GPIO 0 controls the Bell Relay (or indicator LED for bench testing)

// Create a raw TCP HTTP server listening on Port 80
WiFiServer server(80);

void setup() {
  // Start Serial Monitor at 115200 baud to inspect connection status and IP
  Serial.begin(115200);

  // Configure BELL pin as an output and keep the bell OFF initially
  pinMode(BELL, OUTPUT);
  digitalWrite(BELL, LOW);

  Serial.println();
  Serial.print(F("Connecting to "));
  Serial.println(ssid);

  // Start Wi-Fi connection in Station mode
  WiFi.begin(ssid, password);

  // Wait until the ESP8266 connects to your router
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println(F("Wi-Fi connected!"));

  // Start the HTTP server and print the URL to open in a browser
  server.begin();
  Serial.print(F("Server started! Open http://"));
  Serial.println(WiFi.localIP());
}

void loop() {
  // Check if a web browser has connected to our ESP8266 server
  WiFiClient client = server.available();
  if (!client) {
    return; // No client right now; exit loop() and try again immediately
  }

  Serial.println(F("New client connected"));

  // Wait briefly until the client sends its HTTP request line
  while (!client.available()) {
    delay(1);
  }

  // Read the first line of the HTTP request (e.g., "GET /bell-on HTTP/1.1")
  String req = client.readStringUntil('\r');
  Serial.println(req);
  client.flush();

  // Check which route the user clicked and control the Bell pin accordingly
  if (req.indexOf("/bell-on") != -1) {
    digitalWrite(BELL, HIGH);
    Serial.println(F("Bell ON"));
  } else if (req.indexOf("/bell-off") != -1) {
    digitalWrite(BELL, LOW);
    Serial.println(F("Bell OFF"));
  }

  // Send standard HTTP 200 response headers (blank line separates headers from HTML)
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("Connection: close");
  client.println();

  // Send the styled Glassmorphic School Bell web dashboard HTML
  client.println("<!DOCTYPE html>");
  client.println("<html lang='en'>");
  client.println("<head>");
  client.println("<meta charset='UTF-8'>");
  client.println("<meta name='viewport' content='width=device-width, initial-scale=1.0'>");
  client.println("<title>Automatic School Bell</title>");
  client.println("</head>");
  client.println("<body style='height:100vh;width:100vw;background:linear-gradient(135deg,rgb(24,120,255),rgb(78,78,219),rgb(0,255,213));display:flex;align-items:center;justify-content:center;margin:0;padding:0;box-sizing:border-box;font-family:sans-serif;'>");
  client.println("<div class='circle_1' style='position:absolute;right:26vw;top:12vh;height:30vh;width:30vh;border-radius:50%;background-color:#eb4b98;'></div>");
  client.println("<div class='circle_2' style='position:absolute;left:30vw;top:68vh;height:20vh;width:20vh;background-color:rgb(0,255,183);border-radius:50%;z-index:0;'></div>");
  client.println("<div class='app' style='position:relative;z-index:1;height:60vh;min-width:300px;width:32vw;background:rgba(255,255,255,0.12);box-shadow:0 8px 32px 0 rgba(31,38,135,0.37);backdrop-filter:blur(8px);border-radius:36px;border:1px solid rgba(255,255,255,0.25);'>");
  client.println("<div class='header' style='height:25%;width:100%;background:rgba(255,255,255,0.1);border-radius:36px;color:#1111aa;display:flex;align-items:center;justify-content:center;font-size:1.1rem;'>");
  client.println("<h2>Automatic School Bell</h2>");
  client.println("</div>");
  client.println("<div class='main' style='height:75%;width:100%;display:flex;align-items:center;justify-content:center;gap:20px;'>");
  client.println("<a href='/bell-on' style='text-decoration:none;'><button id='onButton' style='border-radius:999px;height:64px;width:130px;background:rgb(0,255,162);color:#1111aa;font-size:1rem;font-weight:bold;cursor:pointer;border:none;'>ON</button></a>");
  client.println("<a href='/bell-off' style='text-decoration:none;'><button id='offButton' style='border-radius:999px;height:64px;width:130px;background:rgb(0,255,162);color:#1111aa;font-size:1rem;font-weight:bold;cursor:pointer;border:none;'>OFF</button></a>");
  client.println("</div>");
  client.println("</div>");
  client.println("<script>");
  client.println("// Automatic Bell Project | Aadeesh Jain");
  client.println("let bellOnButton = document.querySelector('#onButton');");
  client.println("let bellOffButton = document.querySelector('#offButton');");
  client.println("bellOnButton.addEventListener('click', () => console.log('Bell is ON'));");
  client.println("bellOffButton.addEventListener('click', () => console.log('Bell is OFF'));");
  client.println("</script>");
  client.println("</body>");
  client.println("</html>");

  delay(1);
  Serial.println(F("Client disconnected\n"));
}
