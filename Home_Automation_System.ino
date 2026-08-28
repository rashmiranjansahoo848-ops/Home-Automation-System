#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi Credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// Relay control pins
#define LIGHT_RELAY 26
#define FAN_RELAY   27
#define SOCKET_RELAY 14

WebServer server(80);

bool lightState = false;
bool fanState = false;
bool socketState = false;

// Many relay modules are active LOW.
// Change RELAY_ON / RELAY_OFF if your relay board is active HIGH.
#define RELAY_ON LOW
#define RELAY_OFF HIGH

void setDevice(int pin, bool state) {
  digitalWrite(pin, state ? RELAY_ON : RELAY_OFF);
}

String stateText(bool state) {
  return state ? "ON" : "OFF";
}

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Smart Home Automation</title>
<style>
body { font-family: Arial; background:#f4f6f8; text-align:center; padding:20px; }
.card { max-width:700px; margin:auto; background:white; padding:25px; border-radius:14px; box-shadow:0 4px 15px rgba(0,0,0,.12); }
.device { padding:18px; margin:12px; border:1px solid #ddd; border-radius:10px; }
button { padding:10px 18px; margin:5px; border:none; border-radius:7px; cursor:pointer; background:#2f7d3c; color:white; font-size:15px; }
.status { font-weight:bold; }
</style>
</head>
<body>
<div class="card">
<h1>🏠 Smart Home Automation</h1>
<p>ESP32 Wi-Fi Control Dashboard</p>

<div class="device">
<h2>💡 Light</h2>
<div class="status" id="light">Loading...</div>
<button onclick="control('light','on')">ON</button>
<button onclick="control('light','off')">OFF</button>
</div>

<div class="device">
<h2>🌀 Fan</h2>
<div class="status" id="fan">Loading...</div>
<button onclick="control('fan','on')">ON</button>
<button onclick="control('fan','off')">OFF</button>
</div>

<div class="device">
<h2>🔌 Socket</h2>
<div class="status" id="socket">Loading...</div>
<button onclick="control('socket','on')">ON</button>
<button onclick="control('socket','off')">OFF</button>
</div>
</div>

<script>
async function control(device, action) {
  await fetch('/control?device=' + device + '&action=' + action);
  updateStatus();
}

async function updateStatus() {
  const response = await fetch('/status');
  const data = await response.json();
  document.getElementById('light').innerText = data.light;
  document.getElementById('fan').innerText = data.fan;
  document.getElementById('socket').innerText = data.socket;
}

updateStatus();
setInterval(updateStatus, 3000);
</script>
</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

void handleStatus() {
  String json = "{\"light\":\"" + stateText(lightState) +
                "\",\"fan\":\"" + stateText(fanState) +
                "\",\"socket\":\"" + stateText(socketState) + "\"}";
  server.send(200, "application/json", json);
}

void handleControl() {
  if (!server.hasArg("device") || !server.hasArg("action")) {
    server.send(400, "application/json", "{\"message\":\"Missing device or action\"}");
    return;
  }

  String device = server.arg("device");
  String action = server.arg("action");
  bool newState = action == "on";

  if (device == "light") {
    lightState = newState;
    setDevice(LIGHT_RELAY, lightState);
  } else if (device == "fan") {
    fanState = newState;
    setDevice(FAN_RELAY, fanState);
  } else if (device == "socket") {
    socketState = newState;
    setDevice(SOCKET_RELAY, socketState);
  } else {
    server.send(400, "application/json", "{\"message\":\"Unknown device\"}");
    return;
  }

  server.send(200, "application/json", "{\"message\":\"Device updated\"}");
}

void setup() {
  Serial.begin(115200);

  pinMode(LIGHT_RELAY, OUTPUT);
  pinMode(FAN_RELAY, OUTPUT);
  pinMode(SOCKET_RELAY, OUTPUT);

  setDevice(LIGHT_RELAY, false);
  setDevice(FAN_RELAY, false);
  setDevice(SOCKET_RELAY, false);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi connected");
  Serial.print("Open this IP address in a browser: http://");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  server.on("/control", handleControl);

  server.begin();
  Serial.println("Web server started");
}

void loop() {
  server.handleClient();
}
