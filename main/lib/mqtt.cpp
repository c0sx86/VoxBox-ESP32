#ifndef __MQTT_CPP__
#define __MQTT_CPP__

#include "esp_log.h"
#include "mqtt_client.h"
#include <filesystem>
#include <pthread.h>
static const char *MQTT_TAG = "MQTT";

// address
const esp_mqtt_client_config_t::broker_t::address_t mqtt_address = {
    .uri = "mqtt://192.168.254.17",
    .hostname = NULL,
    .transport = MQTT_TRANSPORT_UNKNOWN, // MQTT_TRANSPORT_TCP
    .path = NULL,
    .port = 1883,
};

// Security Verification for MQTT
// TODO: Actually implement this lol
const esp_mqtt_client_config_t::broker_t::verification_t mqtt_verification = {
    .use_global_ca_store = false,
    .crt_bundle_attach = NULL,
    .certificate = NULL,
    .certificate_len = 0,
    .psk_hint_key = NULL,
    .skip_cert_common_name_check = true,
    .alpn_protos = NULL,
    .common_name = NULL,
};

// MQTT broker
const esp_mqtt_client_config_t::broker_t mqtt_broker = {
    .address = mqtt_address,
    .verification = mqtt_verification,
};

const esp_mqtt_client_config_t::credentials_t::authentication_t mqtt_auth = {
    .password = "securepass",
    .certificate = NULL,
    .certificate_len = 0,
    .key = NULL,
    .key_len = 0,
    .key_password = NULL,
    .key_password_len = 0,
    .use_secure_element = false,
    .ds_data = NULL,
    .use_ecdsa_peripheral = false,
    .ecdsa_key_efuse_blk = 0,
};

const esp_mqtt_client_config_t::credentials_t mqtt_credentials = {
    .username = "admin",
    .client_id = "admin",
    .set_null_client_id = false,
    .authentication = mqtt_auth,
};

const esp_mqtt_client_config_t::network_t mqtt_network = {
    .reconnect_timeout_ms = 15000,
    .timeout_ms = 20000,
    .refresh_connection_after_ms = 15000,
    .disable_auto_reconnect = false,
    .tcp_keep_alive_cfg = NULL,
    .transport = NULL,
};

const esp_mqtt_client_config_t::session_t mqtt_session = {
    .keepalive = 60,
};

const esp_mqtt_client_config_t mqtt_config = {
    .broker = mqtt_broker,
    .credentials = mqtt_credentials,
    .session = mqtt_session,
    .network = mqtt_network,
};

// Event handler func required
static void mqtt_event_handler(void *handler_args, esp_event_base_t base,
                               int32_t event_id, void *event_data) {

  esp_mqtt_event_handle_t event = (esp_mqtt_event_handle_t)event_data;

  switch (event->event_id) {
  case MQTT_EVENT_CONNECTED:
    ESP_LOGI(MQTT_TAG, "MQTT CONNECTED");
    break;
  case MQTT_EVENT_DISCONNECTED:
    ESP_LOGI(MQTT_TAG, "MQTT DISCONNECTED");
    break;
  case MQTT_EVENT_ERROR:
    ESP_LOGI(MQTT_TAG, "MQTT ERROR");
    break;
  default:
    ESP_LOGI(MQTT_TAG, "MQTT DEFAULT");
    break;
  }
}

inline void mqtt_init() {
  // should return a client handle if successfull
  esp_mqtt_client_handle_t client_handle = esp_mqtt_client_init(&mqtt_config);
  if (client_handle == NULL) {
    ESP_LOGI(MQTT_TAG, "ERROR IN MQTT INITIALIZATION");
  }
  esp_mqtt_client_register_event(client_handle, MQTT_EVENT_ANY,
                                 mqtt_event_handler, NULL);
  esp_mqtt_client_start(client_handle);
}

#endif
