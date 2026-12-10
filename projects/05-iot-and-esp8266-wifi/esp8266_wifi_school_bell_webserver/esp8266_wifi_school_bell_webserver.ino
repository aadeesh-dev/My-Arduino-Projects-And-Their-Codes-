/*
  ==============================================================================
  PROJECT: ESP8266 Automatic School Bell (Non-Blocking Pulse Timer + JSON API)
  AUTHOR:  Aadeesh Jain
  BOARD:   NodeMCU 1.0 (ESP-12E Module) / ESP8266
  LEVEL:   Intermediate-Advanced IoT Actuator Safety Controller
  ==============================================================================

  ENGINEERING HIGHLIGHTS:
  - Non-Blocking Auto-Cutoff Ring Pulse (`/bell-ring`): Rings the school bell
    for 3 seconds and automatically cuts power via `millis()`, preventing a
    stuck-ON bell if Wi-Fi drops or a browser tab closes!
  - Full `ESP8266WebServer` + JSON Status API (`/api/status`) + mDNS
    (`http://schoolbell.local`).
  - Live Glassmorphic Web UI with instant `fetch()` updates and ON/OFF/PULSE
    controls (no page flicker).

  WIRING GUIDE (WHERE TO JOIN EACH WIRE):
  ------------------------------------------------------------------------------
  Component Pin            -> Connect To NodeMCU ESP8266 Pin
  ------------------------------------------------------------------------------
  Relay Module IN / LED(+) -> D3 (GPIO 0) [Keep D3 floating/HIGH during boot]
  Relay Module VCC / GND   -> 3V3 (or Vin) / GND
  School Bell Load         -> Relay COM & NO contacts
  ------------------------------------------------------------------------------

  REQUIRED LIBRARIES:
  - ESP8266WiFi, ESP8266WebServer, ESP8266mDNS (included with ESP8266 board core).
  ==============================================================================
*/

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

#define BELL_PIN D3 // GPIO 0

const unsigned long DEFAULT_RING_MS = 3000UL;
const unsigned long MAX_MANUAL_ON_MS = 30000UL; // 30s safety cap if left ON manually

ESP8266WebServer server(80);

bool bellActive = false;
bool pulseMode = false;
unsigned long bellStartedAt = 0;
unsigned long bellDurationMs = DEFAULT_RING_MS;
unsigned long lastWifiCheckAt = 0;

void setBell(bool on, bool timedPulse, unsigned long durationMs) {
  bellActive = on;
  pulseMode = timedPulse;
  bellStartedAt = millis();
  bellDurationMs = durationMs;
  digitalWrite(BELL_PIN, on ? HIGH : LOW);
  Serial.println(on ? (timedPulse ? F("[BELL] Pulsing...") : F("[BELL] Manual ON"))
                    : F("[BELL] OFF"));
}

void sendStatusJson() {
  unsigned long remainingMs = 0;
  if (bellActive) {
    unsigned long elapsed = millis() - bellStartedAt;
    remainingMs = (elapsed < bellDurationMs) ? (bellDurationMs - elapsed) : 0;
  }
  String json = "{";
  json += "\"active\":" + String(bellActive ? "true" : "false") + ",";
  json += "\"pulse\":" + String(pulseMode ? "true" : "false") + ",";
  json += "\"remaining_ms\":" + String(remainingMs);
  json += "}";
  server.send(200, "application/json", json);
}

void handleRoot() {
  static const char HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width,initial-scale=1">
  <title>Automatic School Bell</title>
  <style>
    *{margin:0;padding:0;box-sizing:border-box;font-family:system-ui,sans-serif}
    body{height:100vh;background:linear-gradient(135deg,#1878ff,#4e4edb,#00ffd5);display:flex;align-items:center;justify-content:center}
    .app{width:min(380px,90vw);padding:28px;background:rgba(255,255,255,.15);backdrop-filter:blur(10px);border-radius:28px;border:1px solid rgba(255,255,255,.3);box-shadow:0 12px 36px rgba(31,38,135,.35);text-align:center;color:#fff}
    h2{margin-bottom:8px;color:#0f172a}
    .badge{display:inline-block;padding:6px 14px;border-radius:999px;font-weight:700;font-size:.85rem;margin-bottom:20px;background:rgba(15,23,42,.25)}
    .badge.ringing{background:#ef4444;color:#fff}
    .btns{display:flex;gap:12px;justify-content:center;flex-wrap:wrap}
    button{border:none;border-radius:999px;padding:14px 22px;font-size:1rem;font-weight:700;cursor:pointer;color:#0f172a;background:#00ffa2;box-shadow:0 4px 16px rgba(0,0,0,.15)}
    button.off{background:#f8fafc}
    button.pulse{background:#fde047}
  </style>
</head>
<body>
  <div class="app">
    <h2>Automatic School Bell</h2>
    <div class="badge" id="st">Status: IDLE</div>
    <div class="btns">
      <button onclick="hit('/bell-on')">ON</button>
      <button class="pulse" onclick="hit('/bell-ring')">Ring 3s</button>
      <button class="off" onclick="hit('/bell-off')">OFF</button>
    </div>
  </div>
  <script>
    function render(d){
      const el = document.getElementById('st');
      el.textContent = d.active ? (d.pulse ? `RINGING (${(d.remaining_ms/1000).toFixed(1)}s)` : 'Status: RINGING (Manual)') : 'Status: IDLE';
      el.className = 'badge' + (d.active ? ' ringing' : '');
    }
    async function hit(path){ const r = await fetch(path); render(await r.json()); }
    hit('/api/status'); setInterval(()=>hit('/api/status'), 1000);
  </script>
</body>
</html>
)rawliteral";
  server.send_P(200, "text/html", HTML);
}

void setup() {
  Serial.begin(115200);
  pinMode(BELL_PIN, OUTPUT);
  digitalWrite(BELL_PIN, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);

  Serial.print(F("Connecting to Wi-Fi"));
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.printf("\n[WIFI] Connected! IP: %s\n", WiFi.localIP().toString().c_str());

  if (MDNS.begin("schoolbell")) {
    Serial.println(F("[mDNS] http://schoolbell.local"));
  }

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/status", HTTP_GET, sendStatusJson);
  server.on("/bell-on", HTTP_GET, []() { setBell(true, false, MAX_MANUAL_ON_MS); sendStatusJson(); });
  server.on("/bell-off", HTTP_GET, []() { setBell(false, false, 0); sendStatusJson(); });
  server.on("/bell-ring", HTTP_GET, []() {
    unsigned long sec = server.hasArg("sec") ? constrain(server.arg("sec").toInt(), 1, 15) : 3;
    setBell(true, true, sec * 1000UL);
    sendStatusJson();
  });

  server.begin();
}

void loop() {
  unsigned long now = millis();

  // Safety & pulse auto-cutoff timer
  if (bellActive && (now - bellStartedAt >= bellDurationMs)) {
    setBell(false, false, 0);
    Serial.println(F("[SAFETY/PULSE] Auto-cutoff bell OFF."));
  }

  if (now - lastWifiCheckAt >= 10000UL) {
    lastWifiCheckAt = now;
    if (WiFi.status() != WL_CONNECTED) WiFi.reconnect();
  }

  MDNS.update();
  server.handleClient();
}
