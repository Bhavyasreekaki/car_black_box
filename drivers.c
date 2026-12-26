#include "main.h"

/* --- 16x2 CLCD DRIVER --- */
static void clcd_write(unsigned char byte, unsigned char mode) {
    CLCD_RS = mode;
    CLCD_DATA_PORT = byte;
    CLCD_EN = 1;
    __delay_us(100);
    CLCD_EN = 0;
    __delay_us(100);
}

void init_clcd(void) {
    CLCD_DATA_DDR = 0x00;
    CLCD_CTRL_DDR &= ~0x06; // RC1, RC2 as output
    __delay_ms(20);
    clcd_write(0x38, 0); // 8-bit, 2 lines
    clcd_write(0x0C, 0); // Display ON, Cursor OFF
    clcd_write(0x01, 0); // Clear Display
    __delay_ms(2);
}

void clcd_putch(const char data, unsigned char addr) {
    clcd_write(addr, 0);
    clcd_write(data, 1);
}

void clcd_print(const char *str, unsigned char addr) {
    clcd_write(addr, 0);
    while (*str != '\0') {
        clcd_write(*str++, 1);
    }
}

void clcd_clear(void) {
    clcd_write(0x01, 0);
    __delay_ms(2);
}

/* --- 10-BIT ADC DRIVER --- */
void init_adc(void) {
    ADCON1 = 0x0E; // AN0 as Analog, rest Digital
    ADCON2 = 0x8A; // Right justified, 2 TAD, Fosc/32
    ADCON0 = 0x01; // Turn ON ADC module
}

unsigned short read_adc(unsigned char channel) {
    ADCON0 = (ADCON0 & 0xC3) | (channel << 2);
    GO = 1;
    while (GO);
    return ((unsigned short)ADRESH << 8) | ADRESL;
}

/* --- I2C MASTER DRIVER --- */
void init_i2c(unsigned long baud) {
    TRISC3 = 1; // SCL
    TRISC4 = 1; // SDA
    SSPCON1 = 0x28; // Master mode
    SSPADD = (unsigned char)((_XTAL_FREQ / (4 * baud)) - 1);
    SSPSTAT = 0x80;
}

static void i2c_wait(void) {
    while ((SSPCON2 & 0x1F) || (SSPSTAT & 0x04));
}

void i2c_start(void) {
    i2c_wait();
    SEN = 1;
}

void i2c_stop(void) {
    i2c_wait();
    PEN = 1;
}

unsigned char i2c_write(unsigned char data) {
    i2c_wait();
    SSPBUF = data;
    i2c_wait();
    return ACKSTAT;
}

unsigned char i2c_read(unsigned char ack) {
    unsigned char data;
    i2c_wait();
    RCEN = 1;
    i2c_wait();
    data = SSPBUF;
    i2c_wait();
    ACKDT = (ack) ? 0 : 1;
    ACKEN = 1;
    return data;
}

/* --- DS1307 RTC DRIVER --- */
void write_ds1307(unsigned char addr, unsigned char data) {
    i2c_start();
    i2c_write(0xD0); // DS1307 Write Address
    i2c_write(addr);
    i2c_write(data);
    i2c_stop();
}

unsigned char read_ds1307(unsigned char addr) {
    unsigned char data;
    i2c_start();
    i2c_write(0xD0);
    i2c_write(addr);
    i2c_start();     // Repeated Start
    i2c_write(0xD1); // DS1307 Read Address
    data = i2c_read(0);
    i2c_stop();
    return data;
}

/* --- AT24C02 EXTERNAL EEPROM DRIVER --- */
void write_external_eeprom(unsigned char addr, unsigned char data) {
    i2c_start();
    i2c_write(0xA0); // EEPROM Write Address
    i2c_write(addr);
    i2c_write(data);
    i2c_stop();
    __delay_ms(5);   // Internal write cycle delay
}

unsigned char read_external_eeprom(unsigned char addr) {
    unsigned char data;
    i2c_start();
    i2c_write(0xA0);
    i2c_write(addr);
    i2c_start();
    i2c_write(0xA1); // EEPROM Read Address
    data = i2c_read(0);
    i2c_stop();
    return data;
}

/* --- UART SERIAL DRIVER --- */
void init_uart(unsigned long baud) {
    TRISC6 = 0; // TX
    TRISC7 = 1; // RX
    TXSTA = 0x24; // TX Enable, High Baud Rate
    RCSTA = 0x90; // Serial Port & Continuous RX Enable
    SPBRG = (unsigned char)((_XTAL_FREQ / (16 * baud)) - 1);
}

void putchar_uart(unsigned char data) {
    while (!TXIF);
    TXREG = data;
}

void puts_uart(const char *str) {
    while (*str != '\0') {
        putchar_uart(*str++);
    }
}

/* --- MATRIX KEYPAD DRIVER (PORTB) --- */
void init_matrix_keypad(void) {
    TRISB = 0x0F; // RB0-RB3 Rows (Input), RB4-RB7 Cols (Output)
    RBPU = 0;     // Enable PORTB internal pull-ups
}

unsigned char read_matrix_keypad(unsigned char mode) {
    static unsigned char once = 1;
    unsigned char key = 0xFF;

    PORTB = 0xEF; // Scan Col 1 (RB4 = 0)
    if (RB0 == 0) key = 1;
    else if (RB1 == 0) key = 4;
    else if (RB2 == 0) key = 7;

    PORTB = 0xDF; // Scan Col 2 (RB5 = 0)
    if (RB0 == 0) key = 2;
    else if (RB1 == 0) key = 5;
    else if (RB2 == 0) key = 8;

    PORTB = 0xBF; // Scan Col 3 (RB6 = 0)
    if (RB0 == 0) key = 3;
    else if (RB1 == 0) key = 6;
    else if (RB2 == 0) key = 9;

    if (mode == 1) { // State change (edge) detection
        if (key != 0xFF && once) {
            once = 0;
            return key;
        } else if (key == 0xFF) {
            once = 1;
        }
        return 0xFF;
    }
    return key;
}
