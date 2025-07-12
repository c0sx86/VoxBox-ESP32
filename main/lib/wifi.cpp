extern "C" {
  #include "esp_wifi.h"
  #include "esp_event.h"
  #include "esp_http_server.h"
  #include "nvs_flash.h"
  #include "esp_log.h"
  #include "esp_netif.h"
  #include "esp_netif_types.h"
  #include "esp_system.h"
  #include "esp_err.h"
  #include "lwip/ip_addr.h"
}

#include <iostream>
#include <cstring>
#include <vector>
#include "wifi.hpp"

#define    DEFAULT_SCAN_LIST_SIZE     10
#define    MAX_SCAN_LIST_SIZE         25

static const char* TAG = "WifiScanner";
WifiScanner::WifiScanner() : initialized(false) {}

// Method Desc: Handles Setting up wifi configs and nvs 
void WifiScanner::init() {
  // If initialized already; return 
  if (initialized) return;

  // Initialize Non-Volatile Storage and Wifi Drivers
  ESP_ERROR_CHECK(nvs_flash_init());
  ESP_ERROR_CHECK(esp_netif_init());
  ESP_ERROR_CHECK(esp_event_loop_create_default());

  esp_netif_create_default_wifi_sta();

  wifi_init_config_t config = WIFI_INIT_CONFIG_DEFAULT();
  ESP_ERROR_CHECK(esp_wifi_init(&config));
  ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
  ESP_ERROR_CHECK(esp_wifi_start());

  initialized = true;
}

// Method Desc: Handles scanning local networks 
std::vector<WifiScanner::NetworkInfo> WifiScanner::scan() {
  wifi_ap_record_t ap_info[DEFAULT_SCAN_LIST_SIZE];
  uint16_t ap_count = 0;

  wifi_scan_config_t scan_config = {};
  // SSID of access point  
  scan_config.ssid = NULL;
  // MAC address of access point
  scan_config.bssid = NULL;
  // Channel
  scan_config.channel = 0;
  scan_config.show_hidden = true;

  ESP_ERROR_CHECK(esp_wifi_scan_start(&scan_config, true));
  ESP_ERROR_CHECK(esp_wifi_scan_get_ap_records(&ap_count, ap_info));
  ESP_ERROR_CHECK(esp_wifi_scan_get_ap_num(&ap_count));

  ESP_LOGI(TAG, "Total APs found: %d", ap_count);
  std::vector<NetworkInfo> results;

  for (int i = 0; i < ap_count; ++i) {
    NetworkInfo net;
    net.ssid = reinterpret_cast<const char*>(ap_info[i].ssid);
    net.rssi = ap_info[i].rssi;
    net.channel = ap_info[i].primary;
    results.push_back(net);

    ESP_LOGI(TAG, "SSID: %s | RSSI: %d | Channel: %d", net.ssid.c_str(), net.rssi, net.channel);
  }

  return results;
}
