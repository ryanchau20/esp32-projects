// Touch + Temp Sensors — reads built-in capacitive touch and on-die temperature.

#include <Arduino.h>

const int   TOUCH_PIN   = T0;
int         baseline    = 0;
const float TOUCH_RATIO = 0.7;

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\n== Touch + Temp Sensors ==");

  long sum = 0;
  for (int i = 0; i < 32; i++) {
    sum += touchRead(TOUCH_PIN);
    delay(10);
  }
  baseline = sum / 32;
  Serial.printf("Touch baseline: %d (touched below %d)\n",
                baseline, (int)(baseline * TOUCH_RATIO));
}

void loop() {
  int t = touchRead(TOUCH_PIN);
  bool touched = t < baseline * TOUCH_RATIO;
  float tempC = temperatureRead();

  Serial.printf("touch=%4d  %s   chipTemp=%.1f C\n",
                t, touched ? "[TOUCHED]" : "         ", tempC);
  delay(300);
}
