#define __LIQUID_PINOUT__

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

  auto networks = scanner.scan();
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
    lcd.lcd_writeln("No networks", 0);
    lcd.lcd_writeln("found :(", 1);
  } else {
    for (size_t i = 0; i < 4; ++i) {
      lcd.lcd_writeln(networks[i].ssid, i);
    }
  }
}
