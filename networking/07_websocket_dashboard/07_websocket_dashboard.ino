// WebSocket Dashboard — pushes live status to the browser over a WebSocket.

#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>

const char *WIFI_SSID = "YOUR_SSID";
const char *WIFI_PASS = "YOUR_PASSWORD";

WebServer       http(80);
WebSocketsServer ws(81);
uint32_t lastPush = 0;

const char INDEX_HTML[] PROGMEM = R"HTML(
<!doctype html><html><head><meta charset='utf-8'>
<meta name='viewport' content='width=device-width,initial-scale=1'>
<title>ESP32 WS</title>
<style>body{font-family:system-ui;background:#111;color:#eee;margin:2rem}
.v{font-size:2rem;color:#4f7cff}.row{margin:.6rem 0}</style></head><body>
<h1>ESP32 Live (WebSocket)</h1>
<div class='row'>Uptime: <span class='v' id='up'>-</span> s</div>
<div class='row'>Free heap: <span class='v' id='heap'>-</span> B</div>
<div class='row'>Chip temp: <span class='v' id='temp'>-</span> &deg;C</div>
<script>
 var ws = new WebSocket('ws://'+location.hostname+':81/');
 ws.onmessage = function(e){
   var d = JSON.parse(e.data);
   up.textContent=d.uptime; heap.textContent=d.heap; temp.textContent=d.temp.toFixed(1);
 };
</script></body></html>
)HTML";

void onWsEvent(uint8_t num, WStype_t type, uint8_t *payload, size_t len) {
  if (type == WStype_CONNECTED) {
    Serial.printf("WS client #%u connected\n", num);
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(400);
  }
  Serial.printf("\nOpen  http://%s/\n", WiFi.localIP().toString().c_str());

  http.on("/", []() {
    http.send_P(200, "text/html", INDEX_HTML);
  });
  http.begin();

  ws.begin();
  ws.onEvent(onWsEvent);
}

void loop() {
  http.handleClient();
  ws.loop();

  uint32_t now = millis();
  if (now - lastPush >= 1000) {
    lastPush = now;
    char buf[80];
    snprintf(buf, sizeof(buf), "{\"uptime\":%lu,\"heap\":%u,\"temp\":%.1f}",
             now / 1000, ESP.getFreeHeap(), temperatureRead());
    ws.broadcastTXT(buf);
  }
}
