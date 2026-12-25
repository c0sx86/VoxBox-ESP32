#ifndef __HTTPS_CPP__
#define __HTTPS_CPP__

#include "esp_crt_bundle.h"
#include "esp_http_client.h"

#define BUF_SIZE 512
static char response_buff[BUF_SIZE];
static size_t response_len = 0;

// Event handler for HTTP events
// @param evt => Ptr to client event handler
// @throws error if any
static esp_err_t https_event_handler(esp_http_client_event_t *evt) {
  if (evt->event_id == HTTP_EVENT_ON_DATA) {
    size_t len = evt->data_len;
    if (response_len + len >= BUF_SIZE)
      // Cut off extra bytes
      len = BUF_SIZE - response_len - 1;
    memcpy(response_buff, evt->data, len);
    response_len += len;
    response_buff[response_len] = '\0';
  }

  return ESP_OK;
}

// Function that extracts a JSON field (no library needed)
// Finds "key":"value" or "key":value and copies the value
// @param json => Ptr to json string
// @param key => Key for key-pair
// @param out => Value out
// @param out_size => Length of out data
static int get_json_value(const char *json, const char *key, char *out,
                          int out_size) {
  char search[64];
  snprintf(search, sizeof(search), "\"%s\":", key);
  const char *p = strstr(json, search);
  if (!p)
    return 0;
  p += strlen(search);
  while (*p == ' ')
    p++;
  int is_string = (*p == '"');
  if (is_string)
    p++;
  int i = 0;
  while (*p && i < out_size - 1) {
    if (is_string && *p == '"')
      break;
    if (!is_string && (*p == ',' || *p == '}'))
      break;
    out[i++] = *p++;
  }
  out[i] = '\0';
  return i;
}

// Perform HTTP GET request
// @param request => Pointer to string with request
// @param url => Url for request
// @throws error if any
esp_err_t get_request(char *payload, char *url) {
  // Reset buffer
  response_len = 0;
  memset(response_buff, 0, BUF_SIZE);

  // Http Config
  esp_http_client_config_t config = {.url = url,
                                     .event_handler = https_event_handler,
                                     .crt_bundle_attach = esp_crt_bundle_attach,
                                     .method = HTTP_METHOD_GET};

  esp_http_client_handle_t client = esp_http_client_init(&config);

  esp_http_client_set_header(client, "Content-Type", "application/json");
  esp_http_client_set_post_field(client, payload, strlen(payload));
  esp_err_t err = esp_http_client_perform(client);

  return err;
}

// Perform HTTP POST request
esp_err_t post_request(char *payload, char *url) {
  response_len = 0;
  memset(response_buff, 0, BUF_SIZE);
  esp_http_client_config_t config = {.url = url,
                                     .event_handler = https_event_handler,
                                     .crt_bundle_attach = esp_crt_bundle_attach,
                                     .method = HTTP_METHOD_POST};

  esp_http_client_handle_t client = esp_http_client_init(&config);

  esp_http_client_set_header(client, "Content-Type", "application/json");
  esp_http_client_set_post_field(client, payload, strlen(payload));
  esp_err_t err = esp_http_client_perform(client);

  return err;
}

#endif
