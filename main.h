#ifndef MAIN_H
#define MAIN_H

#include <xc.h>

#define _XTAL_FREQ 20000000

// System States
#define DASHBOARD_FLAG      0x01
#define LOGIN_FLAG          0x02
#define MAIN_MENU_FLAG      0x03
#define VIEW_LOG_FLAG       0x04
#define CLEAR_LOG_FLAG      0x05
#define DOWNLOAD_LOG_FLAG   0x06
#define SET_TIME_FLAG       0x07
#define CHANGE_PWD_FLAG     0x08

// LCD Pin Definitions (PORTD for Data, PORTC for Control)
#define CLCD_DATA_PORT      PORTD
#define CLCD_DATA_DDR       TRISD
#define CLCD_RS             RC2
#define CLCD_EN             RC1
#define CLCD_CTRL_DDR       TRISC

// Function Prototypes
void init_clcd(void);
void clcd_print(const char *str, unsigned char addr);
void clcd_putch(const char data, unsigned char addr);
void clcd_clear(void);

void init_adc(void);
unsigned short read_adc(unsigned char channel);

void init_i2c(unsigned long baud);
void i2c_start(void);
void i2c_stop(void);
unsigned char i2c_write(unsigned char data);
unsigned char i2c_read(unsigned char ack);

void write_ds1307(unsigned char addr, unsigned char data);
unsigned char read_ds1307(unsigned char addr);

void write_external_eeprom(unsigned char addr, unsigned char data);
unsigned char read_external_eeprom(unsigned char addr);

void init_uart(unsigned long baud);
void putchar_uart(unsigned char data);
void puts_uart(const char *str);

void init_matrix_keypad(void);
unsigned char read_matrix_keypad(unsigned char mode);

#endif

