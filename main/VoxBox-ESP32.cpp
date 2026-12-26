#include "esp_rom_gpio.h"
#include "freertos/projdefs.h"
#include "hal/gpio_types.h"
#define __LIQUID_PINOUT__

extern "C" {
#include "esp_log.h"
}

#include "driver/gpio.h"
#include "driver/rtc_io.h"
#include "esp_sleep.h"
#include "esp_wake_stub.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lib/lcd.cpp"
#include "lib/lcd.hpp"
#include "lib/microphone.cpp"
#include "lib/mqtt.cpp"
#include "lib/spiffs.cpp"
#include "lib/spiffs.hpp"
#include "lib/wifi.cpp"
#include "lib/wifi.hpp"

#ifdef __WIRELESS__
#define WAKE_UP_BUTTON GPIO_NUM_0
#endif

#define SSID ""
#define PASSWORD ""

extern "C" void app_main(void) {
  spiffs_init();
  i2s_init();

#ifdef __MQTT__
  mqtt_init();
#else
  WifiScanner wifi;
  wifi.init();

  while (1) {
    i2s_print_samples();
    vTaskDelay(pdMS_TO_TICKS(50));
  }

#endif
}

#ifdef __WIRELESS__

extern "C" void app_main(void) {

  // Initialize RTC IO
  gpio_config_t wakeupConf = {.pin_bit_mask = 1ULL << WAKE_UP_BUTTON,
                              .mode = GPIO_MODE_INPUT,
                              .pull_up_en = GPIO_PULLUP_ENABLE,
                              .pull_down_en = GPIO_PULLDOWN_DISABLE,
                              .intr_type = GPIO_INTR_DISABLE};

  gpio_config(&wakeupConf);

  esp_sleep_enable_ext0_wakeup(WAKE_UP_BUTTON, 0);

  esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
  // Go back to deep sleep if power on was not caused by button
  if (cause != ESP_SLEEP_WAKEUP_EXT0) {
    ESP_LOGI(TAG, "Entering deep sleep...");
    vTaskDelay(pdMS_TO_TICKS(1000)); // Allow logs to flush
    esp_deep_sleep_start();
  }

  // Initialize SPIFFS and I2S
  spiffs_init();
  i2s_init();

  // Initialize wifi
  WifiScanner scanner;
  scanner.init();

  auto networks = scanner.new_scan();
  SPLC780C_I2C lcd;
  lcd.i2c_master_init();
  lcd.init();
  mqtt_init();
  /*
  lcd.lcd_write_char('H');
  lcd.lcd_write_char('e');
  lcd.lcd_write_char('l');
  lcd.lcd_write_char('l');
  lcd.lcd_write_char('o');
  */

  if (networks.empty()) {
    lcd.lcd_writeln("No Networks", 0);
    lcd.lcd_writeln("Found :(", 1);
  } else {
    for (int i = 0; i < 4; i++) {
      lcd.lcd_write(networks[i].ssid);
      lcd.set_cursor(0, i + 1);
      ESP_LOGI(TAG, "Inserting %s into lcd", networks[i].ssid.c_str());
    }
  }

  vTaskDelay(pdMS_TO_TICKS(500));
  while (1) {
    i2s_print_samples();
    vTaskDelay(pdMS_TO_TICKS(50));
  }

  esp_deep_sleep_start();
}

#endif
