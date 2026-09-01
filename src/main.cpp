#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"

#define BAUD_RATE 115200

QueueHandle_t sensorQueue;
SemaphoreHandle_t serialMutex;
TaskHandle_t alertaTaskHandle = NULL;

#define PRIORITY_SENSOR     1
#define PRIORITY_LOGGER     1
#define PRIORITY_LISTENER   1
#define PRIORITY_HEARTBEAT  1
#define PRIORITY_ALERTA     3

void TaskSensor(void *pvParameters) {
  for (;;) {
    int valorSimulado = random(0, 100);
    xQueueSend(sensorQueue, &valorSimulado, portMAX_DELAY);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void TaskLogger(void *pvParameters) {
  int valorRecibido;
  for (;;) {
    if (xQueueReceive(sensorQueue, &valorRecibido, portMAX_DELAY) == pdTRUE) {
      if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE) {
        Serial.print("[Logger] Valor del sensor: ");
        Serial.println(valorRecibido);
        xSemaphoreGive(serialMutex);
      }
    }
  }
}

void TaskAlerta(void *pvParameters) {
  for (;;) {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE) {
      Serial.println("ALERTA");
      xSemaphoreGive(serialMutex);
    }
  }
}

void TaskEscuchaSerial(void *pvParameters) {
  String buffer = "";

  for (;;) {
    while (Serial.available() > 0) {
      char c = Serial.read();
      if (c == '\n' || c == '\r') {
        buffer.trim();
        if (buffer == "alerta") {
          xTaskNotifyGive(alertaTaskHandle);
        }
        buffer = "";
      } else {
        buffer += c;
      }
    }
    vTaskDelay(pdMS_TO_TICKS(50));
  }
}

void TaskHeartbeat(void *pvParameters) {

  for (;;) {
    if (xSemaphoreTake(serialMutex, portMAX_DELAY) == pdTRUE) {
      Serial.print("Heartbeat = ");
      Serial.print(millis());
      Serial.println(" ms");
      xSemaphoreGive(serialMutex);
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void setup() {
  Serial.begin(BAUD_RATE);
  delay(1000);
  randomSeed(analogRead(0));

  sensorQueue = xQueueCreate(10, sizeof(int));
  serialMutex = xSemaphoreCreateMutex();

  xTaskCreate(TaskSensor,        "Sensor",        4096, NULL, PRIORITY_SENSOR,    NULL);
  xTaskCreate(TaskLogger,        "Logger",        4096, NULL, PRIORITY_LOGGER,    NULL);
  xTaskCreate(TaskAlerta,        "Alerta",        4096, NULL, PRIORITY_ALERTA,    &alertaTaskHandle);
  xTaskCreate(TaskEscuchaSerial, "EscuchaSerial", 4096, NULL, PRIORITY_LISTENER,  NULL);
  xTaskCreate(TaskHeartbeat,     "Heartbeat",     2048, NULL, PRIORITY_HEARTBEAT, NULL);

  Serial.println("Sistema RTOS iniciado");
}

void loop() {
  vTaskDelay(pdMS_TO_TICKS(1000));
}