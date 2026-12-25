extern "C" {
#include "esp_err.h"
#include "esp_event.h"
#include "esp_http_server.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_netif_types.h"
#include "esp_system.h"
#include "esp_wifi.h"
#include "lwip/ip_addr.h"
#include "nvs_flash.h"
}

#include "wifi.hpp"
#include <cstring>
#include <iostream>
#include <vector>

#define DEFAULT_SCAN_LIST_SIZE 10
#define MAX_SCAN_LIST_SIZE 25

static const char *TAG = "WifiScanner";
WifiScanner::WifiScanner() : initialized(false) {}

// Method Desc: Handles Setting up wifi configs and nvs
void WifiScanner::init() {
  // If initialized already; return
  if (initialized)
    return;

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

// Method Desc: Connects directly to a known SSID/password without scanning
esp_err_t WifiScanner::connect(const char *ssid, const char *password) {
  init();

  wifi_config_t sta_cfg = {};
  strncpy(reinterpret_cast<char *>(sta_cfg.sta.ssid), ssid,
          sizeof(sta_cfg.sta.ssid) - 1);
  if (password != nullptr && password[0] != '\0') {
    strncpy(reinterpret_cast<char *>(sta_cfg.sta.password), password,
            sizeof(sta_cfg.sta.password) - 1);
    sta_cfg.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;
  } else {
    sta_cfg.sta.threshold.authmode = WIFI_AUTH_OPEN;
  }

  ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &sta_cfg));
  ESP_LOGI(TAG, "Connecting to SSID: %s", ssid);
  esp_err_t err = esp_wifi_connect();
  return err;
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
  if (ap_count == 0) {
    ESP_LOGW(TAG, "No networks found. Retrying...");
    vTaskDelay(pdMS_TO_TICKS(1000)); // wait 1s
    ESP_ERROR_CHECK(esp_wifi_scan_start(&scan_config, true));
    ESP_ERROR_CHECK(esp_wifi_scan_get_ap_num(&ap_count));
    ESP_ERROR_CHECK(esp_wifi_scan_get_ap_records(&ap_count, ap_info));
  }
  ESP_LOGI(TAG, "Total APs found: %d", ap_count);
  std::vector<NetworkInfo> results;

  for (int i = 0; i < ap_count; ++i) {
    NetworkInfo net;

    char safe_ssid[33] = {0};
    strncpy(safe_ssid, reinterpret_cast<const char *>(ap_info[i].ssid), 32);
    safe_ssid[32] = '\0';
    net.ssid = std::string(safe_ssid);
    net.ssid = std::string(reinterpret_cast<const char *>(ap_info[i].ssid));
    net.rssi = ap_info[i].rssi;
    net.channel = ap_info[i].primary;

    results.push_back(net);

    ESP_LOGI(TAG, "SSID: %s | RSSI: %d | Channel: %d", net.ssid.c_str(),
             net.rssi, net.channel);
  }

  return results;
}

std::vector<WifiScanner::NetworkInfo> WifiScanner::new_scan() {
  wifi_ap_record_t ap_info[DEFAULT_SCAN_LIST_SIZE];
  uint16_t ap_count = 0;

  wifi_scan_config_t scan_config = {};
  scan_config.ssid = NULL;
  scan_config.bssid = NULL;
  scan_config.channel = 0;
  scan_config.show_hidden = true;

  // Start scan
  ESP_ERROR_CHECK(esp_wifi_scan_start(&scan_config, true));

  // First, get the number of APs found
  ESP_ERROR_CHECK(esp_wifi_scan_get_ap_num(&ap_count));

  if (ap_count > 0 && ap_count > DEFAULT_SCAN_LIST_SIZE) {
    // Resize ap_info array if needed
    // but since ap_info is fixed size here, just limit to
    // DEFAULT_SCAN_LIST_SIZE
    ap_count = DEFAULT_SCAN_LIST_SIZE;
  }

  // Retrieve the AP records
  ESP_ERROR_CHECK(esp_wifi_scan_get_ap_records(&ap_count, ap_info));

  if (ap_count == 0) {
    ESP_LOGW(TAG, "No networks found. Retrying...");
    vTaskDelay(pdMS_TO_TICKS(1000));
    ESP_ERROR_CHECK(esp_wifi_scan_start(&scan_config, true));
    ESP_ERROR_CHECK(esp_wifi_scan_get_ap_num(&ap_count));
    if (ap_count > DEFAULT_SCAN_LIST_SIZE) {
      ap_count = DEFAULT_SCAN_LIST_SIZE;
    }
    ESP_ERROR_CHECK(esp_wifi_scan_get_ap_records(&ap_count, ap_info));
  }
  ESP_LOGI(TAG, "Total APs found: %d", ap_count);

  std::vector<NetworkInfo> results;
  for (int i = 0; i < ap_count; ++i) {
    NetworkInfo net;

    // Ensure null-termination of SSID
    char safe_ssid[33] = {0};
    strncpy(safe_ssid, reinterpret_cast<const char *>(ap_info[i].ssid), 32);
    safe_ssid[32] = '\0';

    net.ssid = std::string(safe_ssid);
    net.rssi = ap_info[i].rssi;
    net.channel = ap_info[i].primary;

    if (net.ssid.empty()) {
      continue;
    }

    results.push_back(net);

    ESP_LOGI(TAG, "SSID: %s | RSSI: %d | Channel: %d", net.ssid.c_str(),
             net.rssi, net.channel);
  }

  return results;
}
