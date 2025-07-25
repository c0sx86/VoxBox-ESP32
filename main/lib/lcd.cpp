#ifndef __LCD_CPP__ 
#define __LCD_CPP__ 

#include "driver/i2c.h"
#include "lcd.hpp"
#include "freertos/task.h"
#include <string>

const uint8_t lineAddresses[4] = { 0x80, 0xC0, 0x88, 0xC8 };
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
  vTaskDelay(pdMS_TO_TICKS(1));
  i2c_write_byte((data & ~PIN_EN) | PIN_BL);    // EN = 0
  vTaskDelay(pdMS_TO_TICKS(50));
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
  send_nibble(command & 0xF0, CMD_REG);       // Upper nibble
  send_nibble((command << 4) & 0xF0, CMD_REG);  // Lower nibble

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
  send_nibble(byte & 0xF0, CHAR_REG);         // Upper nibble
  send_nibble((byte << 4) & 0xF0, CHAR_REG);
  vTaskDelay(pdMS_TO_TICKS(2));
}

void SPLC780C_I2C::lcd_write(std::string string) {
  size_t stringLength = string.length();
  if (stringLength > MAX_CHAR_LENGTH) {
    return;
  }
 
  for (int i = 0; i < stringLength; i++) {
    lcd_write_char(string[i]);
  }
}

void SPLC780C_I2C::lcd_writeln(const std::string& text, int line) {
  if (line < 0 || line > 1) return; // Adjust if you have more than 2 lines
  // Set cursor to start of desired line
  set_cursor(0, line);

  // Print each character
  for (int i = 0; i < text.length() && i < MAX_CHAR_LENGTH; i++) {
    lcd_write_char(text[i]);
  }
}

void SPLC780C_I2C::init() {
    i2c_master_init();  // Call the above function

    vTaskDelay(pdMS_TO_TICKS(50));  // Wait after power-on

    // Init in 4-bit mode (send only upper nibbles here!)
    send_nibble(0x03 << 4, CMD_REG);  // Function set
    vTaskDelay(pdMS_TO_TICKS(5));
    send_nibble(0x03 << 4, CMD_REG);  
    vTaskDelay(pdMS_TO_TICKS(1));
    send_nibble(0x03 << 4, CMD_REG);  
    vTaskDelay(pdMS_TO_TICKS(1));
    send_nibble(0x02 << 4, CMD_REG);  // Set to 4-bit
    vTaskDelay(pdMS_TO_TICKS(1));

    lcd_command(0x28);  // Function set: 2 lines, 5x8
    lcd_command(0x0C);  // Display ON, cursor OFF
    lcd_command(0x06);  // Entry mode: left, no shift
    lcd_command(0x01);  // Clear display
    vTaskDelay(pdMS_TO_TICKS(2));
}

void SPLC780C_I2C::i2c_master_init() {
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_SDA,
        .scl_io_num = I2C_SCL,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master = {
            .clk_speed = 100000  // 100 kHz
        },
        .clk_flags = 0
    };
    i2c_param_config(I2C_NUM_0, &conf);
    i2c_driver_install(I2C_NUM_0, conf.mode, 0, 0, 0);
}

void SPLC780C_I2C::set_cursor(uint8_t column, uint8_t row) {
  const uint8_t row_offset[] = {0x00, 0x40, 0x10, 0x50};

  lcd_command(LCD_BASE_ADDR | (row_offset[row] + column));
}
#endif 
