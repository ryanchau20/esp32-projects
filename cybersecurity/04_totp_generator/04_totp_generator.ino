// TOTP Generator — RFC 6238 2FA codes from a Base32 secret via HMAC-SHA1.

#include <WiFi.h>
#include <time.h>
#include "mbedtls/md.h"

const char *WIFI_SSID = "YOUR_SSID";
const char *WIFI_PASS = "YOUR_PASSWORD";
const char *BASE32_SECRET = "JBSWY3DPEHPK3PXP";

const uint32_t TIME_STEP = 30;
const uint8_t  DIGITS     = 6;

static int base32Decode(const char *in, uint8_t *out, int outCap) {
  int buffer = 0, bitsLeft = 0, count = 0;
  for (const char *p = in; *p && count < outCap; p++) {
    char c = *p;
    int val;
    if (c >= 'A' && c <= 'Z') val = c - 'A';
    else if (c >= 'a' && c <= 'z') val = c - 'a';
    else if (c >= '2' && c <= '7') val = c - '2' + 26;
    else continue;
    buffer = (buffer << 5) | val;
    bitsLeft += 5;
    if (bitsLeft >= 8) {
      out[count++] = (buffer >> (bitsLeft - 8)) & 0xFF;
      bitsLeft -= 8;
    }
  }
  return count;
}

static uint32_t totp(const uint8_t *key, int keyLen, uint64_t counter) {
  uint8_t msg[8];
  for (int i = 7; i >= 0; i--) {
    msg[i] = counter & 0xFF;
    counter >>= 8;
  }

  uint8_t hash[20];
  const mbedtls_md_info_t *md = mbedtls_md_info_from_type(MBEDTLS_MD_SHA1);
  mbedtls_md_hmac(md, key, keyLen, msg, 8, hash);

  int offset = hash[19] & 0x0F;
  uint32_t bin = ((hash[offset]     & 0x7F) << 24) |
                 ((hash[offset + 1] & 0xFF) << 16) |
                 ((hash[offset + 2] & 0xFF) <<  8) |
                 ( hash[offset + 3] & 0xFF);
  uint32_t mod = 1;
  for (int i = 0; i < DIGITS; i++) mod *= 10;
  return bin % mod;
}

uint8_t  key[64];
int      keyLen = 0;
uint32_t lastShown = 0;

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\n== TOTP Generator ==");

  keyLen = base32Decode(BASE32_SECRET, key, sizeof(key));
  Serial.printf("Secret decoded to %d bytes\n", keyLen);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print('.');
    delay(400);
  }
  Serial.println(" connected");

  configTime(0, 0, "pool.ntp.org", "time.nist.gov");
  Serial.print("Syncing time");
  time_t now = 0;
  while (now < 1700000000) {
    now = time(nullptr);
    Serial.print('.');
    delay(400);
  }
  Serial.println(" done");
}

void loop() {
  time_t now = time(nullptr);
  uint64_t counter = now / TIME_STEP;
  if (counter != lastShown) {
    lastShown = counter;
    uint32_t code = totp(key, keyLen, counter);
    uint32_t remaining = TIME_STEP - (now % TIME_STEP);
    Serial.printf("TOTP: %06u   (valid %lus)\n", code, (unsigned long)remaining);
  }
  delay(200);
}
