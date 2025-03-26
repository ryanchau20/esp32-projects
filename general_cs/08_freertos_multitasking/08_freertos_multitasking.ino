// FreeRTOS Multitasking — producer/consumer tasks over a queue with a mutex.

#include <Arduino.h>

QueueHandle_t      queue;
SemaphoreHandle_t  serialMutex;

void safePrint(const char *who, const String &msg) {
  if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE) {
    Serial.printf("[%s] %s\n", who, msg.c_str());
    xSemaphoreGive(serialMutex);
  }
}

void producerTask(void *arg) {
  int n = 0;
  for (;;) {
    n++;
    if (xQueueSend(queue, &n, pdMS_TO_TICKS(100)) == pdTRUE) {
      safePrint("producer", "sent " + String(n));
    } else {
      safePrint("producer", "queue full, dropped " + String(n));
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void consumerTask(void *arg) {
  int v;
  for (;;) {
    if (xQueueReceive(queue, &v, portMAX_DELAY) == pdTRUE) {
      safePrint("consumer", "got  " + String(v) + "  (sq=" + String(v * v) + ")");
    }
    vTaskDelay(pdMS_TO_TICKS(700));
  }
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\n== FreeRTOS Multitasking ==");

  queue       = xQueueCreate(5, sizeof(int));
  serialMutex = xSemaphoreCreateMutex();

  xTaskCreate(producerTask, "producer", 2048, nullptr, 1, nullptr);
  xTaskCreate(consumerTask, "consumer", 2048, nullptr, 1, nullptr);
}

void loop() {
  vTaskDelay(pdMS_TO_TICKS(1000));
}
