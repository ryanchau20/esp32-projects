// WiFi Web Dashboard — serves a live status page and an LED toggle over HTTP.

#include <WiFi.h>
#include <WebServer.h>

const char *WIFI_SSID = "YOUR_SSID";
const char *WIFI_PASS = "YOUR_PASSWORD";

#ifndef LED_BUILTIN
#define LED_BUILTIN 2
#endif

WebServer server(80);
bool ledState = false;

static float chipTempC() {
  return temperatureRead();
}

String pageHtml() {
  uint32_t s = millis() / 1000;
  String html = F("<!doctype html><html><head><meta charset='utf-8'>"
                  "<meta name='viewport' content='width=device-width,initial-scale=1'>"
                  "<meta http-equiv='refresh' content='3'>"
                  "<title>ESP32 Dashboard</title>"
                  "<style>body{font-family:system-ui;margin:2rem;background:#111;color:#eee}"
                  "h1{font-size:1.3rem}.card{background:#1d1d22;padding:1rem;border-radius:10px;"
                  "max-width:320px}.row{display:flex;justify-content:space-between;padding:.3rem 0;"
                  "border-bottom:1px solid #333}a.btn{display:inline-block;margin-top:1rem;"
                  "padding:.5rem 1rem;background:#4f7cff;color:#fff;text-decoration:none;"
                  "border-radius:8px}</style></head><body>");
  html += F("<h1>ESP32 Dashboard</h1><div class='card'>");
  html += "<div class='row'><span>Uptime</span><span>" + String(s) + " s</span></div>";
  html += "<div class='row'><span>Free heap</span><span>" + String(ESP.getFreeHeap()) + " B</span></div>";
  html += "<div class='row'><span>Chip temp</span><span>" + String(chipTempC(), 1) + " &deg;C</span></div>";
  html += "<div class='row'><span>RSSI</span><span>" + String(WiFi.RSSI()) + " dBm</span></div>";
  html += "<div class='row'><span>LED</span><span>" + String(ledState ? "ON" : "OFF") + "</span></div>";
  html += F("<a class='btn' href='/toggle'>Toggle LED</a></div></body></html>");
  return html;
}

void handleRoot() {
  server.send(200, "text/html", pageHtml());
}

void handleToggle() {
  ledState = !ledState;
  digitalWrite(LED_BUILTIN, ledState ? HIGH : LOW);
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  delay(300);
  pinMode(LED_BUILTIN, OUTPUT);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(400);
  }
  Serial.printf("\nConnected. Open  http://%s/\n", WiFi.localIP().toString().c_str());

  server.on("/", handleRoot);
  server.on("/toggle", handleToggle);
  server.begin();
}

void loop() {
  server.handleClient();
}
