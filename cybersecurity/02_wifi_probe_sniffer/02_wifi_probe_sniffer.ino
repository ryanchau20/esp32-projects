// WiFi Probe Sniffer — logs nearby devices' probe requests (MAC, SSID, RSSI).

#include "esp_wifi.h"
#include "nvs_flash.h"
#include <WiFi.h>

static const uint8_t  CHANNEL_MIN  = 1;
static const uint8_t  CHANNEL_MAX  = 13;
static const uint32_t HOP_INTERVAL = 400;

static uint8_t  currentChannel = CHANNEL_MIN;
static uint32_t lastHop = 0;

typedef struct {
  uint16_t frame_ctrl;
  uint16_t duration;
  uint8_t  addr1[6];
  uint8_t  addr2[6];
  uint8_t  addr3[6];
  uint16_t seq_ctrl;
} __attribute__((packed)) wifi_mgmt_hdr_t;

static void snifferCb(void *buf, wifi_promiscuous_pkt_type_t type) {
  if (type != WIFI_PKT_MGMT) return;
  const wifi_promiscuous_pkt_t *pkt = (wifi_promiscuous_pkt_t *)buf;
  const wifi_mgmt_hdr_t *hdr = (wifi_mgmt_hdr_t *)pkt->payload;

  uint8_t subtype = (hdr->frame_ctrl & 0x00F0) >> 4;
  if (subtype != 0x04) return;

  const uint8_t *p = pkt->payload + 24;
  char ssid[33] = {0};
  if (p[0] == 0x00) {
    uint8_t len = p[1];
    if (len > 32) len = 32;
    memcpy(ssid, p + 2, len);
    ssid[len] = '\0';
  }

  Serial.printf("probe  %02X:%02X:%02X:%02X:%02X:%02X  ch%2d  rssi %4d  ssid:\"%s\"\n",
                hdr->addr2[0], hdr->addr2[1], hdr->addr2[2],
                hdr->addr2[3], hdr->addr2[4], hdr->addr2[5],
                currentChannel, pkt->rx_ctrl.rssi,
                ssid[0] ? ssid : "<broadcast>");
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\n== WiFi Probe Sniffer ==");

  nvs_flash_init();
  WiFi.mode(WIFI_MODE_NULL);
  wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
  esp_wifi_init(&cfg);
  esp_wifi_set_storage(WIFI_STORAGE_RAM);
  esp_wifi_set_mode(WIFI_MODE_NULL);
  esp_wifi_start();
  esp_wifi_set_promiscuous(true);
  esp_wifi_set_promiscuous_rx_cb(&snifferCb);
  esp_wifi_set_channel(currentChannel, WIFI_SECOND_CHAN_NONE);
}

void loop() {
  uint32_t now = millis();
  if (now - lastHop >= HOP_INTERVAL) {
    lastHop = now;
    currentChannel++;
    if (currentChannel > CHANNEL_MAX) currentChannel = CHANNEL_MIN;
    esp_wifi_set_channel(currentChannel, WIFI_SECOND_CHAN_NONE);
  }
}
