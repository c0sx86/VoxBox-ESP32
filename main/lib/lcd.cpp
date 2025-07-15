#ifndef __LCD_CPP__ 
#define __LCD_CPP__ 

#include "driver/i2c.h"
#include "lcd.hpp"
#include "freertos/task.h"


// Method Desc: Handles writing bytes of data to the PCF8574
// @param data (uint8_t) => Byte of data to be written  
void SPLC780C_I2C::i2c_write_byte(uint8_t data) {
  i2c_cmd_handle_t cmd = i2c_cmd_link_create();
  i2c_master_start(cmd);
  i2c_master_write_byte(cmd, (LIQ_I2C_ADDRESS << 1) | I2C_MASTER_WRITE, true);
  i2c_master_write_byte(cmd, data, true);
  i2c_master_stop(cmd);
  i2c_master_cmd_begin(I2C_NUM_0, cmd, pdMS_TO_TICKS(10));
  i2c_cmd_link_delete(cmd);
}

// Method Desc: Pulses the enable pin (PIN_EN)
void SPLC780C_I2C::pulse_enable(uint8_t data) {
  i2c_write_byte(data | PIN_EN | PIN_BL);       // EN = 1
  sys_delay_ms(1);
  i2c_write_byte((data & ~PIN_EN) | PIN_BL);    // EN = 0
  sys_delay_ms(50);
} 

// Method Desc: Send nibble to LCD (SPLC780C)
// @param nibble (uint8_t) => The nibble to be sent 
// @param rs (uint8_t) => register of RS @reference LCD_CONSTANTS  
void SPLC780C_I2C::send_nibble(uint8_t nibble, uint8_t rs) {
  uint8_t data = 0;
  
#ifdef __LIQUID_PINOUT__
  if (nibble & 0x10) data |= PIN_D4;
  if (nibble & 0x20) data |= PIN_D5;
  if (nibble & 0x40) data |= PIN_D6;
  if (nibble & 0x80) data |= PIN_D7;
#endif

#ifdef __ALTERNATE_PINOUT__
  if (nibble & 0x01) data |= PIN_D4;
  if (nibble & 0x02) data |= PIN_D5;
  if (nibble & 0x04) data |= PIN_D6;
  if (nibble & 0x08) data |= PIN_D7;
#endif 

  if (rs) data |= PIN_RS;
  data |= PIN_BL;

  pulse_enable(data);
}

// Method Desc: Send lcd commands (@reference SPC780C_COMMANDS_4BIT)
// @param command (uint8_t) => @reference SPC780C_COMMANDS_4BIT
void SPLC780C_I2C::lcd_command(uint8_t command) {
  send_nibble((command >> 4) & 0x0F, CMD_REG);  // High nibble, RS = 0 
  send_nibble(command & 0x0F, CMD_REG);         // Low nibble, RS = 0 
}

// Method Desc: Sets the interface mode for the SPLC780C
// @param mode (uint8_t) => @reference LCD_CONSTANTS 
void SPLC780C_I2C::set_mode(uint8_t mode) {
  lcd_command(mode);
  vTaskDelay(pdMS_TO_TICKS(2));
}

// Method Desc: Write character to LCD screen 
// @param byte (char) => Character to be written 
void SPLC780C_I2C::lcd_write_char(char byte) {
  send_nibble((byte >> 4) & 0x0F, CHAR_REG);    // High nibble 
  send_nibble(byte & 0x0F, CHAR_REG);             // Low nibble 
  vTaskDelay(pdMS_TO_TICKS(2));
}

#endif 
