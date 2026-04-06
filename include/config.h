#pragma once // Prevent multiple inclusions of this header

// ── Pin Assignments ────────────────────────────────────────────────
#define PIN_SENSOR_1 2 // Flow Sensor 1 signal → Arduino digital pin 2 (INT0)
#define PIN_SENSOR_2 3 // Flow Sensor 2 signal → Arduino digital pin 3 (INT1)
#define PIN_MAX485 4   // MAX485 DE/RE pin → held HIGH for master transmit mode
#define PIN_VALVE_1 5  // Relay channel 1 → Solenoid Valve 1 (active-LOW relay)
#define PIN_VALVE_2 6  // Relay channel 2 → Solenoid Valve 2 (active-LOW relay)
#define PIN_LED 7      // Red LED → consumption-limit indicator (active-HIGH)
#define PIN_BUTTON 8   // Momentary push button → INPUT_PULLUP, pressed = LOW
#define PIN_RFID_RST 9 // MFRC522 hardware reset pin
#define PIN_RFID_CS 10 // MFRC522 SPI chip-select pin

// ── Interrupt Numbers (Arduino Uno) ──────────────────────────────
#define SENSOR_1_INTERRUPT 0 // Interrupt 0 maps to digital pin 2
#define SENSOR_2_INTERRUPT 1 // Interrupt 1 maps to digital pin 3

// ── I2C LCD ───────────────────────────────────────────────────────
#define LCD_I2C_ADDR 0x27 // Default I2C address for PCF8574-based LCD backpack
#define LCD_COLS 16       // Number of character columns on the LCD
#define LCD_ROWS 2        // Number of rows on the LCD

// ── RFID Card UIDs ────────────────────────────────────────────────
#define UID_USER1 "C1 57 39 1D" // Registered RFID UID for User 1
#define UID_USER2 "B8 D9 80 33" // Registered RFID UID for User 2

// ── Flow Sensor ───────────────────────────────────────────────────
#define CALIBRATION_FACTOR 4.5f // Pulses per litre per minute (YF-S201 default)
#define FLOW_INTERVAL_MS 1000UL // Measurement window duration: 1 second in ms

// ── EEPROM Addresses ──────────────────────────────────────────────
#define EEPROM_ADDR_USER1                                                      \
  100 // EEPROM byte address storing User 1's consumed litres
#define EEPROM_ADDR_USER2                                                      \
  200 // EEPROM byte address storing User 2's consumed litres

// ── Consumption ───────────────────────────────────────────────────
#define CONSUMPTION_LIMIT                                                      \
  100 // Maximum allowed water consumption per user, in litres

// ── Serial ────────────────────────────────────────────────────────
#define SERIAL_BAUD_RATE 9600 // UART baud rate for Serial Monitor debug output
