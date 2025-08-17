#ifndef __MICROPHONE_CPP__
#define __MICROPHONE_CPP__

#include "driver/i2s.h"
#include "driver/i2s_std.h"
#include "driver/i2s_types_legacy.h"

#define I2S_PORT_NUM 0
#define BCK_PIN 26
#define WS_PIN 25
#define DATA_OUT 22

void i2s_init() {

  static const int i2s_num = I2S_PORT_NUM;

  static const i2s_config_t i2sConfig = {
      .mode = I2S_MODE_MASTER,
      .sample_rate = 44100,
      .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
      .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
      .communication_format = I2S_COMM_FORMAT_STAND_I2S,
      .intr_alloc_flags = 0,
      .dma_buf_count = 8,
      .dma_buf_len = 64,
      .use_apll = false,
      .tx_desc_auto_clear = true,
  };

  static const i2s_pin_config_t pinConfig = {.bck_io_num = BCK_PIN,
                                             .ws_io_num = WS_PIN,
                                             .data_out_num = DATA_OUT,
                                             .data_in_num = I2S_PIN_NO_CHANGE};

  i2s_driver_install(i2s_num, &i2sConfig, 0, NULL);
  i2s_set_pin(i2s_num, &pinConfig);
  i2s_set_sample_rates(i2s_num, 22050);
}

#endif
