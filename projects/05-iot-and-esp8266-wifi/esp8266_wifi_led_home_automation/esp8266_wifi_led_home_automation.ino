/*
  ==============================================================================
  PROJECT: ESP8266 Wi-Fi Home Automation (mDNS + Idempotent REST API + Siri Ready)
  BOARD:   NodeMCU 1.0 (ESP-12E Module) / ESP8266
  LEVEL:   Intermediate IoT REST Controller
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - mDNS Hostname (`http://homecontrol.local`): Call endpoints from Apple Siri
    Shortcuts without worrying about router DHCP IP changes!
  - Idempotent REST Endpoints + JSON State API:
      * `GET /api/state`      -> `{"red":false,"green":true,"yellow":false}`
      * `GET /red`, `/red/on`, `/red/off` (same for `green` and `yellow`)
      * `GET /all/on`, `/all/off`
  - Instant `fetch()` Web Dashboard: Updates LED states without page reloads.

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To NodeMCU ESP8266 Pin
  ------------------------------------------------------------------------------
  Red LED (+) / (-)        -> D1 (GPIO 5, via 220 Ohm) / GND
  Green LED (+) / (-)      -> D2 (GPIO 4, via 220 Ohm) / GND
  Yellow LED (+) / (-)     -> D3 (GPIO 0, via 220 Ohm) / GND
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  - ESP8266WiFi, ESP8266WebServer, ESP8266mDNS (included with ESP8266 board core).
  ==============================================================================
*/

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include "wifi_info.h"

const int redPin = D1;
const int greenPin = D2;
const int yellowPin = D3;

ESP8266WebServer server(80);
unsigned long lastWifiCheckAt = 0;

void sendStateJson() {
  String json = "{";
  json += "\"red\":" + String(digitalRead(redPin) == HIGH ? "true" : "false") + ",";
  json += "\"green\":" + String(digitalRead(greenPin) == HIGH ? "true" : "false") + ",";
  json += "\"yellow\":" + String(digitalRead(yellowPin) == HIGH ? "true" : "false");
  json += "}";
  server.send(200, "application/json", json);
}

void setLed(int pin, int mode) {
  // mode: -1 = toggle, 0 = OFF, 1 = ON
  int next = (mode == -1) ? !digitalRead(pin) : mode;
  digitalWrite(pin, next ? HIGH : LOW);
  sendStateJson();
}

void handleRoot() {
  static const char HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width,initial-scale=1">
  <title>NodeMCU Smart Home</title>
  <style>
    body{font-family:system-ui,sans-serif;background:#111827;color:#f9fafb;display:flex;justify-content:center;align-items:center;min-height:100vh;margin:0}
    .panel{background:#1f2937;padding:28px;border-radius:20px;width:min(360px,92vw);box-shadow:0 20px 40px rgba(0,0,0,.4);text-align:center}
    .row{display:flex;justify-content:space-between;align-items:center;background:#374151;padding:12px 16px;border-radius:12px;margin:10px 0}
    button{border:none;border-radius:8px;padding:8px 14px;font-weight:600;cursor:pointer}
    .on{background:#10b981;color:#fff}.off{background:#6b7280;color:#fff}
    .all{width:48%;padding:10px;margin-top:8px;background:#3b82f6;color:#fff}
  </style>
</head>
<body>
  <div class="panel">
    <h2>Smart Home Lights</h2>
    <div class="row"><span>Red Channel</span><button id="b-red" onclick="cmd('/red')">--</button></div>
    <div class="row"><span>Green Channel</span><button id="b-green" onclick="cmd('/green')">--</button></div>
    <div class="row"><span>Yellow Channel</span><button id="b-yellow" onclick="cmd('/yellow')">--</button></div>
    <div style="display:flex;justify-content:space-between">
      <button class="all" onclick="cmd('/all/on')">All ON</button>
      <button class="all" style="background:#ef4444" onclick="cmd('/all/off')">All OFF</button>
    </div>
  </div>
  <script>
    function render(s){
      ['red','green','yellow'].forEach(c=>{
        const b = document.getElementById('b-'+c);
        b.textContent = s[c] ? 'ON' : 'OFF';
        b.className = s[c] ? 'on' : 'off';
      });
    }
    async function cmd(url){ const r = await fetch(url); render(await r.json()); }
    cmd('/api/state'); setInterval(()=>cmd('/api/state'), 3000);
  </script>
</body>
</html>
)rawliteral";
  server.send_P(200, "text/html", HTML);
}

void setup() {
  Serial.begin(115200);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(yellowPin, LOW);

  wifi_connect();
  if (MDNS.begin("homecontrol")) {
    Serial.println(F("[mDNS] http://homecontrol.local"));
  }

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/state", HTTP_GET, sendStateJson);

  server.on("/red", HTTP_GET, []() { setLed(redPin, -1); });
  server.on("/red/on", HTTP_GET, []() { setLed(redPin, 1); });
  server.on("/red/off", HTTP_GET, []() { setLed(redPin, 0); });

  server.on("/green", HTTP_GET, []() { setLed(greenPin, -1); });
  server.on("/green/on", HTTP_GET, []() { setLed(greenPin, 1); });
  server.on("/green/off", HTTP_GET, []() { setLed(greenPin, 0); });

  server.on("/yellow", HTTP_GET, []() { setLed(yellowPin, -1); });
  server.on("/yellow/on", HTTP_GET, []() { setLed(yellowPin, 1); });
  server.on("/yellow/off", HTTP_GET, []() { setLed(yellowPin, 0); });

  server.on("/all/on", HTTP_GET, []() {
    digitalWrite(redPin, HIGH); digitalWrite(greenPin, HIGH); digitalWrite(yellowPin, HIGH);
    sendStateJson();
  });
  server.on("/all/off", HTTP_GET, []() {
    digitalWrite(redPin, LOW); digitalWrite(greenPin, LOW); digitalWrite(yellowPin, LOW);
    sendStateJson();
  });

  server.begin();
}

void loop() {
  unsigned long now = millis();
  if (now - lastWifiCheckAt >= 10000UL) {
    lastWifiCheckAt = now;
    if (WiFi.status() != WL_CONNECTED) WiFi.reconnect();
  }
  MDNS.update();
  server.handleClient();
}
