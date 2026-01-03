#include <WiFi.h>
#include <WebServer.h>

/* ====== ACCESS POINT SETTINGS ====== */
const char* ap_ssid = "ESP32_IOT";
const char* ap_pass = "12345678";   // min 8 chars

/* ====== PINS ====== */
#define STM32_POWER_PIN  2   // LED or STM32 power control

WebServer server(80);
bool systemOn = false;

/* ====== WEB PAGE ====== */
String webpage() {
  return R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 Control</title>
  <style>
    body { font-family: Arial; text-align: center; }
    button { font-size: 22px; padding: 12px; margin: 10px; }
  </style>
</head>
<body>

<h1>ESP32 IoT Device</h1>

<p>System State: <b><span id="state">OFF</span></b></p>

<button onclick="start()">START</button>
<button onclick="stop()">STOP</button>

<script>
  function start() { fetch("/start"); }
  function stop()  { fetch("/stop"); }

  setInterval(() => {
    fetch("/state")
      .then(r => r.text())
      .then(t => document.getElementById("state").innerText = t);
  }, 1000);
</script>

</body>
</html>
)rawliteral";
}

/* ====== HANDLERS ====== */
void handleRoot() {
  server.send(200, "text/html", webpage());
}

void handleStart() {
  systemOn = true;
  digitalWrite(STM32_POWER_PIN, HIGH);
  server.send(200, "text/plain", "ON");
}

void handleStop() {
  systemOn = false;
  digitalWrite(STM32_POWER_PIN, LOW);
  server.send(200, "text/plain", "OFF");
}

void handleState() {
  server.send(200, "text/plain", systemOn ? "ON" : "OFF");
}

/* ====== SETUP ====== */
void setup() {
  pinMode(STM32_POWER_PIN, OUTPUT);
  digitalWrite(STM32_POWER_PIN, LOW);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ap_ssid, ap_pass);

  server.on("/", handleRoot);
  server.on("/start", handleStart);
  server.on("/stop", handleStop);
  server.on("/state", handleState);

  server.begin();
}

/* ====== LOOP ====== */
void loop() {
  server.handleClient();
}
