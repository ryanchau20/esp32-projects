// BLE Scanner — lists nearby Bluetooth LE devices (address, name, RSSI, UUIDs).

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

static const uint32_t SCAN_SECONDS = 5;
static BLEScan *scanner;

class AdvCallbacks : public BLEAdvertisedDeviceCallbacks {
  void onResult(BLEAdvertisedDevice dev) override {
    Serial.printf("  %s  rssi %4d  %s",
                  dev.getAddress().toString().c_str(),
                  dev.getRSSI(),
                  dev.haveName() ? dev.getName().c_str() : "(no name)");
    if (dev.haveServiceUUID()) {
      Serial.printf("  svc:%s", dev.getServiceUUID().toString().c_str());
    }
    Serial.println();
  }
};

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\n== BLE Scanner ==");

  BLEDevice::init("");
  scanner = BLEDevice::getScan();
  scanner->setAdvertisedDeviceCallbacks(new AdvCallbacks());
  scanner->setActiveScan(true);
  scanner->setInterval(100);
  scanner->setWindow(99);
}

void loop() {
  Serial.printf("\nScanning %us...\n", SCAN_SECONDS);
  BLEScanResults found = scanner->start(SCAN_SECONDS, false);
  Serial.printf("-- %d device(s) seen --\n", found.getCount());
  scanner->clearResults();
  delay(1000);
}
