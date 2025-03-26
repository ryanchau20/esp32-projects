// Dual-Core — pins one busy task to each ESP32 core and reports which runs where.

#include <Arduino.h>

SemaphoreHandle_t serialMutex;

void logLine(const char *name) {
  if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE) {
    Serial.printf("%-8s running on core %d  (t=%lums)\n",
                  name, xPortGetCoreID(), millis());
    xSemaphoreGive(serialMutex);
  }
}

void worker(void *arg) {
  const char *name = (const char *)arg;
  volatile double acc = 0;
  for (;;) {
    for (int i = 1; i < 200000; i++) acc += 1.0 / i;
    logLine(name);
    vTaskDelay(pdMS_TO_TICKS(400));
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.printf("\n== Dual-Core Demo ==  setup() on core %d\n", xPortGetCoreID());

  serialMutex = xSemaphoreCreateMutex();

  xTaskCreatePinnedToCore(worker, "coreA", 4096, (void *)"coreA", 1, nullptr, 0);
  xTaskCreatePinnedToCore(worker, "coreB", 4096, (void *)"coreB", 1, nullptr, 1);
}

void loop() {
  logLine("loop");
  vTaskDelay(pdMS_TO_TICKS(1000));
}
