// MQTT Pub/Sub — publishes telemetry and takes LED commands over MQTT.

#include <WiFi.h>
#include <PubSubClient.h>

const char *WIFI_SSID  = "YOUR_SSID";
const char *WIFI_PASS  = "YOUR_PASSWORD";
const char *MQTT_HOST  = "broker.hivemq.com";
const int   MQTT_PORT  = 1883;
const char *TOPIC_TELE = "esp32/moka/telemetry";
const char *TOPIC_CMD  = "esp32/moka/cmd";

#ifndef LED_BUILTIN
#define LED_BUILTIN 2
#endif

WiFiClient   net;
PubSubClient mqtt(net);
uint32_t     lastPub = 0;

void onMessage(char *topic, byte *payload, unsigned int len) {
  String msg;
  for (unsigned int i = 0; i < len; i++) msg += (char)payload[i];
  Serial.printf("<- [%s] %s\n", topic, msg.c_str());
  if (msg == "on") {
    digitalWrite(LED_BUILTIN, HIGH);
  } else if (msg == "off") {
    digitalWrite(LED_BUILTIN, LOW);
  }
}

void reconnect() {
  while (!mqtt.connected()) {
    String id = "esp32-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    Serial.printf("MQTT connect as %s ... ", id.c_str());
    if (mqtt.connect(id.c_str())) {
      Serial.println("ok");
      mqtt.subscribe(TOPIC_CMD);
    } else {
      Serial.printf("fail rc=%d, retry in 2s\n", mqtt.state());
      delay(2000);
    }
  }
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
  Serial.println(" connected");

  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setCallback(onMessage);
}

void loop() {
  if (!mqtt.connected()) reconnect();
  mqtt.loop();

  uint32_t now = millis();
  if (now - lastPub >= 3000) {
    lastPub = now;
    char buf[64];
    snprintf(buf, sizeof(buf), "{\"uptime\":%lu,\"heap\":%u}",
             now / 1000, ESP.getFreeHeap());
    mqtt.publish(TOPIC_TELE, buf);
    Serial.printf("-> [%s] %s\n", TOPIC_TELE, buf);
  }
}
