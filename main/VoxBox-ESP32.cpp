#include "lib/wifi.hpp"
#include "lib/wifi.cpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


#define MAX_BUFFER 100

extern "C" void app_main(void) {
  WifiScanner scanner;
  scanner.init();

  auto networks = scanner.scan();

}
