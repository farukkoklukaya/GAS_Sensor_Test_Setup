#include <WiFi.h>
#include <WebServer.h>

/* ====== ACCESS POINT ====== */
const char* ap_ssid = "ESP32_IOT";
const char* ap_pass = "12345678";

/* ====== UART PINS (CHANGE IF NEEDED) ====== */
#define STM32_RX 18   // ESP32 RX  (connect to STM32 TX)
#define STM32_TX 17   // ESP32 TX  (connect to STM32 RX)

/* ====== GLOBALS ====== */
WebServer server(80);
String lastFromSTM32 = "none";

/* ====== WEB PAGE ====== */
String webpage() {
  return R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 ↔ STM32</title>
  <style>
    body { font-family: Arial; text-align: center; }
    input { font-size: 18px; width: 80%; }
    button { font-size: 18px; padding: 8px; }
  </style>
</head>
<body>

<h2>Send text to STM32</h2>

<input id="msg" placeholder="Type message..." />
<br><br>
<button onclick="send()">SEND</button>

<h3>Last message from STM32:</h3>
<p id="rx">---</p>

<script>
  function send() {
    let m = document.getElementById("msg").value;
    fetch("/send?msg=" + encodeURIComponent(m));
  }

  setInterval(() => {
    fetch("/rx")
      .then(r => r.text())
      .then(t => document.getElementById("rx").innerText = t);
  }, 1000);
</script>

</body>
</html>
)rawliteral";
}

/* ====== HTTP HANDLERS ====== */
void handleRoot() {
  server.send(200, "text/html", webpage());
}

void handleSend() {
  if (server.hasArg("msg")) {
    String msg = server.arg("msg");
    Serial2.println(msg);          // send to STM32
  }
  server.send(200, "text/plain", "OK");
}

void handleRX() {
  server.send(200, "text/plain", lastFromSTM32);
}

/* ====== SETUP ====== */
void setup() {
  //Delay(1);
  Serial.begin(115200);

  // UART to STM32
  Serial2.begin(115200, SERIAL_8N1, STM32_RX, STM32_TX);

  // Wi-Fi Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ap_ssid, ap_pass);

  // Web server
  server.on("/", handleRoot);
  server.on("/send", handleSend);
  server.on("/rx", handleRX);
  server.begin();
}

/* ====== LOOP ====== */
void loop() {
  server.handleClient();

  // Read from STM32
  if (Serial2.available()) {
    lastFromSTM32 = Serial2.readStringUntil('\n');
  }
  //handleSend();
  //delay(100);
}
