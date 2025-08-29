#ifndef __MICROPHONE_CPP__
#define __MICROPHONE_CPP__

#include "driver/i2s_common.h"
#include "driver/i2s_std.h"
#include "esp_log.h"
#include "freertos/task.h"
#include "soc/gpio_num.h"

// TODO: double check the pin config
#define BCK_PIN 2
#define WS_PIN 15
#define MCK_PIN I2S_GPIO_UNUSED
#define DATA_IN 4 // microphone DATA pin

static const char *MIC_TAG = "MIC";

static i2s_chan_handle_t rx_handle;

void i2s_init() {
  // Configure I2S channel (RX only, master mode)
  i2s_chan_config_t chan_cfg =
      I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0, I2S_ROLE_MASTER);
  ESP_ERROR_CHECK(i2s_new_channel(&chan_cfg, NULL, &rx_handle));

  // Configure I2S standard mode
  i2s_std_config_t std_cfg = {
      .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(44100),
      .slot_cfg =
          I2S_STD_MSB_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT,
                                          I2S_SLOT_MODE_MONO), // mono mic
      .gpio_cfg = {.mclk = (gpio_num_t)MCK_PIN,
                   .bclk = (gpio_num_t)BCK_PIN,
                   .ws = (gpio_num_t)WS_PIN,
                   .dout = (gpio_num_t)I2S_GPIO_UNUSED,
                   .din = (gpio_num_t)DATA_IN,
                   .invert_flags = {.mclk_inv = 0, .bclk_inv = 0, .ws_inv = 0}},

  };

  ESP_ERROR_CHECK(i2s_channel_init_std_mode(rx_handle, &std_cfg));
  ESP_ERROR_CHECK(i2s_channel_enable(rx_handle));

  ESP_LOGI(MIC_TAG, "I2S initialized (44100Hz, 16-bit, mono)");
}

void i2s_print_samples() {
  const int BUFFER_SIZE = 256;
  int32_t buffer[BUFFER_SIZE];
  size_t bytes_read = 0;

  esp_err_t ret = i2s_channel_read(rx_handle, buffer, sizeof(buffer),
                                   &bytes_read, portMAX_DELAY);

  if (ret == ESP_OK && bytes_read > 0) {
    int samples = bytes_read / sizeof(int32_t);
    for (int i = 0; i < samples; i++) {
      int16_t sample = (int16_t)(buffer[i] >> 16);
      printf("%d\n", sample);
    }
  }
}

#endif
