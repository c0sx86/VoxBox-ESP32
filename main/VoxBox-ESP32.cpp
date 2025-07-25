#define __LIQUID_PINOUT__

extern "C" {
  #include "esp_log.h" 
}

#include "lib/wifi.hpp"
#include "lib/wifi.cpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lib/lcd.hpp"
#include "lib/lcd.cpp"

#define MAX_BUFFER 100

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
      lcd.lcd_writeln(networks[i].ssid, i);
      ESP_LOGI(TAG, "Inserting %s into lcd", networks[i].ssid.c_str());
    }
  }
}
