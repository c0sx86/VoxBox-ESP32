#ifndef __BUTTON_CPP__
#define __BUTTON_CPP__

#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "portmacro.h"

static const char *tag = "BUTTON_ISR";

SemaphoreHandle_t buttonSemaphore = xSemaphoreCreateBinary();

// IRAM_ATTR forces code into IRAM instead of flash
static void IRAM_ATTR buttonISRHandler(void *arg) {
  xSemaphoreGiveFromISR(buttonSemaphore, NULL);
}

// Function to handle waiting for a button press
void buttonWait(void *arg) {
  while (true) {
    if (xSemaphoreTake(buttonSemaphore, portMAX_DELAY)) {
      ESP_LOGI(tag, "Button pressed");
    }
  }
}
#endif
