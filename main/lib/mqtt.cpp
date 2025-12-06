#ifndef __MQTT_CPP__
#define __MQTT_CPP__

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

const esp_mqtt_client_config_t mqt_config = {
    .broker = mqtt_broker,
    .credentials = mqtt_credentials,
    .session = mqtt_session,
};
#endif
