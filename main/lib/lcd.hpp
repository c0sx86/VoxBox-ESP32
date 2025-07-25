#ifndef __LCD_HPP__ 
#define __LCD_HPP__

#include "driver/i2c.h"
#include "lcd.hpp"
#include "freertos/task.h"
#include <string>


// --@reference I2C_PINOUTS 
// I2C pinouts for the LCD board 
#define       I2C_SDA             21 
#define       I2C_SCL             22 

// --@reference LCD_CONSTANTS
// Bit constants for the LCD module 
#define       LCD_4BIT_MODE       0x02
#define       LCD_I2C_ADDRESS     0x20
#define       LIQ_I2C_ADDRESS     0x27

// --@reference SPLC780C_REGISTERS 
// Parsing registers for the SPLC780C
#define       CMD_REG             0 
#define       CHAR_REG            1 

// --@reference ALTERNATE_PINOUTS_PC8574
// PINOUTS on the PCF8574 based on Liquid Crystal 
#ifdef        __ALTERNATE_PINOUT__
  #define     PIN_NBL             0x00          // Not sure 
  #define     PIN_D4              0x01 
  #define     PIN_D5              0x02 
  #define     PIN_D6              0x04
  #define     PIN_D7              0x08
  #define     PIN_EN              0x10 
  #define     PIN_RW              0x20 
  #define     PIN_RS              0x40
  #define     PIN_BL              0x80
#endif 

// --@reference LIQUID_PINOUT_PC8574
// PINOUTS on the PCF8574 based on Other resources 
#ifdef        __LIQUID_PINOUT__
  #define     PIN_NBL             0x00          // No backlight 
  #define     PIN_RS              0x01
  #define     PIN_RW              0x02 
  #define     PIN_EN              0x04
  #define     PIN_BL              0x08
  #define     PIN_D4              0x10 
  #define     PIN_D5              0x20 
  #define     PIN_D6              0x40 
  #define     PIN_D7              0x80 
#endif


// --@reference SPLC780C_COMMANDS_4BIT 
// COMMANDS for the SPLC780C display board on 4Bit mode 
// Based on SPLC780C datasheet 
#ifdef        __LCD_4_BIT_MODE__ 
  #define     LCD_CLEAR_DISPLAY     0x01 
  #define     LCD_RETURN_HOME       0x02 
  #define     LCD_ENTRY_MODE        0x06
  #define     LCD_DISPLAY_OFF       0x08 
  #define     LCD_DISPLAY_ON        0x0C 
  #define     LCD_DISPLAY_CURSOR    0x0E 
  #define     LCD_DISPLAY_BLINK     0x0F
  #define     LCD_CURSOR_SHIFT_L    0x10
  #define     LCD_CURSOR_SHIFT_R    0x14
#endif 

#define       MAX_CHAR_LENGTH       16
#define       LCD_BASE_ADDR         0x80 
class SPLC780C_I2C {
public:
  void lcd_command(uint8_t command);
  void set_mode(uint8_t mode);
  void i2c_write_byte(uint8_t data);
  void pulse_enable(uint8_t data);
  void send_nibble(uint8_t data, uint8_t rs);
  void lcd_write_char(char byte);
  void init();
  void i2c_master_init();
  void lcd_write(std::string string);
  void lcd_writeln(const std::string& text, int line);
  void set_cursor(uint8_t column, uint8_t row);
};

#endif 
