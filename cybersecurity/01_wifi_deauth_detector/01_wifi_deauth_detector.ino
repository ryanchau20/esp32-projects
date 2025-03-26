// WiFi Deauth Detector — passively flags 802.11 deauth/disassoc frame floods.

#include "esp_wifi.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include <WiFi.h>

static const uint8_t  CHANNEL_MIN   = 1;
static const uint8_t  CHANNEL_MAX   = 13;
static const uint32_t HOP_INTERVAL  = 500;
static const uint32_t REPORT_WINDOW = 1000;
static const uint16_t ALERT_THRESH  = 10;

static uint8_t  currentChannel = CHANNEL_MIN;
static uint32_t lastHop = 0;
static uint32_t lastReport = 0;
static volatile uint32_t deauthCount = 0;
static volatile uint32_t disassocCount = 0;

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

  if (subtype == 0x0C) {
    deauthCount++;
    Serial.printf("[DEAUTH] ch%2d  src %02X:%02X:%02X:%02X:%02X:%02X  rssi %d\n",
                  currentChannel,
                  hdr->addr2[0], hdr->addr2[1], hdr->addr2[2],
                  hdr->addr2[3], hdr->addr2[4], hdr->addr2[5],
                  pkt->rx_ctrl.rssi);
  } else if (subtype == 0x0A) {
    disassocCount++;
    Serial.printf("[DISASSOC] ch%2d  src %02X:%02X:%02X:%02X:%02X:%02X\n",
                  currentChannel,
                  hdr->addr2[0], hdr->addr2[1], hdr->addr2[2],
                  hdr->addr2[3], hdr->addr2[4], hdr->addr2[5]);
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\n== WiFi Deauth Detector ==");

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

  Serial.printf("Listening. Alert threshold: %u frames/%ums\n",
                ALERT_THRESH, REPORT_WINDOW);
}

void loop() {
  uint32_t now = millis();

  if (now - lastHop >= HOP_INTERVAL) {
    lastHop = now;
    currentChannel++;
    if (currentChannel > CHANNEL_MAX) currentChannel = CHANNEL_MIN;
    esp_wifi_set_channel(currentChannel, WIFI_SECOND_CHAN_NONE);
  }

  if (now - lastReport >= REPORT_WINDOW) {
    lastReport = now;
    uint32_t d = deauthCount, da = disassocCount;
    deauthCount = 0;
    disassocCount = 0;
    uint32_t total = d + da;
    if (total >= ALERT_THRESH) {
      Serial.printf("*** ALERT: %u deauth/disassoc frames in last %ums ***\n",
                    total, REPORT_WINDOW);
    }
  }
}
