# Car Black Box (Vehicle Event Data Recorder)

An embedded event-logging system built on the **PIC18F4580** microcontroller using **Embedded C**. The system continuously monitors simulated vehicle parameters (speed, gear shifts, and collision events) and logs timestamped records into non-volatile memory for post-event analysis and diagnostics.

---

## Key Features
* **Real-Time Dashboard:** Displays live vehicle speed, active gear state, and current time on a 16x2 Character LCD.
* **Event Logging (Circular Buffer):** Captures up to 10 recent vehicle events along with timestamps and stores them in external EEPROM (`AT24C02`) to prevent data loss on power-off.
* **Gear & Collision Simulation:** Uses a matrix keypad to trigger gear shifts (`ON`, `GN`, `GR`, `G1`–`G4`) and collision (`C`) events.
* **PC Log Download:** Transmits stored event logs to a host computer over **UART** serial communication.

---

## Hardware & Peripherals Used
* **Microcontroller:** Microchip PIC18F4580
* **Display:** 16x2 Character LCD (8-bit parallel interface)
* **External Memory:** AT24C02 EEPROM (I2C protocol)
* **Real-Time Clock:** DS1307 RTC (I2C protocol)
* **Inputs:**
  * Potentiometer (connected to 10-bit **ADC** channel `AN0` for vehicle speed simulation)
  * Matrix Keypad (Digital **GPIO** with edge detection for gear shifts, collision events, and log download)
* **Communication:** **I2C** (RTC & EEPROM), **UART** (Serial log transfer to PC)

---

## Tools & Technologies
* **Language:** Embedded C
* **IDE:** MPLAB X IDE
* **Compiler:** XC8 Compiler
* **Simulation / Testing:** PICSimLab / Hardware Development Board

---

## Repository Structure
* `main.h` — Pin configurations, constants, and driver function prototypes
* `main.c` — Core application loop, dashboard display, and circular-buffer logging
* `drivers.c` — Register-level drivers for CLCD, ADC, I2C, DS1307 RTC, EEPROM, UART, and Keypad
* `README.md` — Project documentation

---

## How to Build and Run
1. Clone this repository: `git clone https://github.com`
2. Open **MPLAB X IDE**, create a new Standalone Project for **PIC18F4580** using the **XC8 Compiler**, and add `main.h`, `main.c`, and `drivers.c`.
3. Click **Build Main Project** (`F11`) to generate the `.hex` firmware file.
4. Flash the `.hex` file onto a **PIC18F4580** board or load it into **PICSimLab** (configured with PIC18F4580, DS1307 RTC, and AT24C02 EEPROM).
