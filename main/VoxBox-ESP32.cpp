#define __LIQUID_PINOUT__

extern "C" {
#include "esp_log.h"
}

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lib/lcd.cpp"
#include "lib/lcd.hpp"
#include "lib/microphone.cpp"
#include "lib/spiffs.cpp"
#include "lib/spiffs.hpp"
#include "lib/wifi.cpp"
#include "lib/wifi.hpp"

#define MAX_BUFFER 100
#define BUFFER_SIZE 256

extern "C" void app_main(void) {
  WifiScanner scanner;
  scanner.init();

  auto networks = scanner.new_scan();
  SPLC780C_I2C lcd;
  lcd.i2c_master_init();
  lcd.init();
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
  spiffs_init();
  i2s_init();

  while (1) {
    i2s_print_samples();
    vTaskDelay(pdMS_TO_TICKS(50));
  }
}
