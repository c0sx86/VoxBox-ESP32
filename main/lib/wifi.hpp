#ifndef __WIFI_HPP__
#define __WIFI_HPP__
#pragma once

extern "C" {
  #include "esp_wifi.h"
}
#include <string>
#include <vector>

class WifiScanner {
public:
  struct NetworkInfo {
    std::string ssid;
    int rssi;
    int channel;
  };

  WifiScanner();
  void init();
  std::vector<NetworkInfo> scan();

private:
  uint8_t initialized;
};

#endif
