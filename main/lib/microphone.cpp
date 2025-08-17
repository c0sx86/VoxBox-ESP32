#ifndef __MICROPHONE_CPP__
#define __MICROPHONE_CPP__

#include "driver/i2s.h"
#include "driver/i2s_std.h"
#include "driver/i2s_types.h"
#include "driver/i2s_types_legacy.h"

#define I2S_PORT_NUM 0
#define BCK_PIN 26
#define WS_PIN 25
#define MCK_PIN 24
#define DATA_OUT 22

void i2s_init() {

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
      .fixed_mclk = 0,
      .mclk_multiple = I2S_MCLK_MULTIPLE_256,
      .bits_per_chan = I2S_BITS_PER_CHAN_DEFAULT};

  static const i2s_pin_config_t pinConfig = {.mck_io_num = MCK_PIN,
                                             .bck_io_num = BCK_PIN,
                                             .ws_io_num = WS_PIN,
                                             .data_out_num = DATA_OUT,
                                             .data_in_num = I2S_PIN_NO_CHANGE};

  i2s_driver_install(I2S_NUM_0, &i2sConfig, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pinConfig);
  i2s_set_sample_rates(I2S_NUM_0, 22050);
}

#endif
