#ifndef __SPIFFS_CPP__
#define __SPIFFS_CPP__

#include "esp_log.h"
#include "esp_spiffs.h"

const char *tag = "SPIFFS";
// Func Desc: Initializes SPIFFS for ESP32
// @Throws ESP Error if any
void spiffs_init() {

  esp_vfs_spiffs_conf_t config = {
      .base_path = "/spiffs",
      .partition_label = NULL,
      .max_files = 5,
      .format_if_mount_failed = true,
  };

  // Mounts SPIFFS to VFS
  esp_err_t err = esp_vfs_spiffs_register(&config);
  // Handl errors
  if (err != ESP_OK) {
    if (err == ESP_ERR_NO_MEM) {
      ESP_LOGI(tag, "Object could not be allocated; no memory");
      return;
    }
    if (err == ESP_ERR_INVALID_STATE) {
      ESP_LOGI(tag, "Already mounted parition table");
      return;
    }
    if (err == ESP_ERR_NOT_FOUND) {
      ESP_LOGI(tag, "Partition was not found");
      return;
    }
    if (err == ESP_FAIL) {
      ESP_LOGI(tag, "Failed to format partition");
      return;
    }
    return;
  }

  // Format Parition
  err = esp_spiffs_format(config.partition_label);
  if (err != ESP_OK) {
    ESP_LOGI(tag, "Failed to format SPIFFS partition");
    return;
  }

  // Check format integrity
  err = esp_spiffs_check(config.partition_label);
  if (err != ESP_OK) {
    if (err == ESP_ERR_INVALID_STATE) {
      ESP_LOGI(tag, "Partition provided is not mounted");
      return;
    }
    if (err == ESP_FAIL) {
      ESP_LOGI(tag, "Error in formatting SPIFFS partition");
      return;
    }
  }
#ifdef __DEBUG__
  size_t total = 0, used = 0;
  err = esp_spiffs_info(config.partition_label, &total, &used);
  if (err != ESP_OK) {
    ESP_LOGI(tag, "Partition not mounted");
    return;
  } else {
    ESP_LOGI(tag, "Total Space: %zu\n", total);
    ESP_LOGI(tag, "Used Space: %zu\n", used);
  }
#endif
  ESP_LOGI(tag, "Successfully setup spiffs partition");
}
#endif
