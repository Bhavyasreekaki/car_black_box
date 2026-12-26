#include "main.h"

// PIC18F4580 Configuration Bits
#pragma config OSC = HS         // High-Speed Crystal
#pragma config WDT = OFF        // Watchdog Timer Disabled
#pragma config LVP = OFF        // Low-Voltage Programming Disabled

char time_str[9] = "00:00:00";
const char *gear_events[] = {"ON", "GN", "GR", "G1", "G2", "G3", "G4", "C "};
unsigned char event_idx = 0;
unsigned char log_count = 0;
unsigned char log_pos = 0;

void get_time(void) {
    unsigned char hr = read_ds1307(0x02);
    unsigned char min = read_ds1307(0x01);
    unsigned char sec = read_ds1307(0x00);

    time_str[0] = ((hr >> 4) & 0x03) + '0';
    time_str[1] = (hr & 0x0F) + '0';
    time_str[3] = ((min >> 4) & 0x07) + '0';
    time_str[4] = (min & 0x0F) + '0';
    time_str[6] = ((sec >> 4) & 0x07) + '0';
    time_str[7] = (sec & 0x0F) + '0';
}

void log_car_event(const char *event, unsigned char speed) {
    unsigned char base_addr = log_pos * 10;
    char log_entry[11];

    // Format: HHMMSS + Event(2 chars) + Speed(2 digits)
    log_entry[0] = time_str[0];
    log_entry[1] = time_str[1];
    log_entry[2] = time_str[3];
    log_entry[3] = time_str[4];
    log_entry[4] = time_str[6];
    log_entry[5] = time_str[7];
    log_entry[6] = event[0];
    log_entry[7] = event[1];
    log_entry[8] = (speed / 10) + '0';
    log_entry[9] = (speed % 10) + '0';
    log_entry[10] = '\0';

    for (unsigned char i = 0; i < 10; i++) {
        write_external_eeprom(base_addr + i, log_entry[i]);
    }

    log_pos = (log_pos + 1) % 10; // Circular buffer for 10 events
    if (log_count < 10) {
        log_count++;
    }
}

void display_dashboard(unsigned char speed) {
    clcd_print("  TIME     EV SP", 0x80);
    clcd_print(time_str, 0xC0);
    clcd_print(gear_events[event_idx], 0xCB);
    clcd_putch((speed / 10) + '0', 0xCE);
    clcd_putch((speed % 10) + '0', 0xCF);
}

void main(void) {
    unsigned char key;
    unsigned short adc_val;
    unsigned char speed = 0;

    init_clcd();
    init_adc();
    init_i2c(100000);
    init_uart(9600);
    init_matrix_keypad();

    get_time();
    log_car_event(gear_events[0], 0); // Log initial ON state

    while (1) {
        get_time();
        adc_val = read_adc(0);                  // Read Potentiometer on AN0
        speed = (unsigned char)(adc_val / 10.33); // Scale 0-1023 to 0-99 km/h
        if (speed > 99) speed = 99;

        key = read_matrix_keypad(1); // Edge-triggered key scan

        if (key == 1) { // Collision event
            event_idx = 7;
            log_car_event(gear_events[event_idx], speed);
        } else if (key == 2) { // Gear Up
            if (event_idx == 7) event_idx = 1;
            else if (event_idx < 6) event_idx++;
            log_car_event(gear_events[event_idx], speed);
        } else if (key == 3) { // Gear Down
            if (event_idx == 7) event_idx = 1;
            else if (event_idx > 1) event_idx--;
            log_car_event(gear_events[event_idx], speed);
        } else if (key == 4) { // Download Logs via UART
            puts_uart("\r\n--- CAR BLACK BOX LOGS ---\r\n");
            for (unsigned char i = 0; i < log_count; i++) {
                putchar_uart(i + '0');
                puts_uart(": ");
                for (unsigned char j = 0; j < 10; j++) {
                    putchar_uart(read_external_eeprom((i * 10) + j));
                }
                puts_uart("\r\n");
            }
        }

        display_dashboard(speed);
        __delay_ms(50);
    }
}
