#include "lcd_display.h"       // Own module header (public API declarations)
#include "config.h"            // LCD_I2C_ADDR, LCD_COLS, LCD_ROWS constants
#include <Arduino.h>           // Core Arduino API (delay, etc.)
#include <LiquidCrystal_I2C.h> // Third-party I2C LCD library

// Module-private LCD object; address and dimensions come from config.h
static LiquidCrystal_I2C _lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);

void lcd_init() {
  _lcd.init();      // Send initialisation sequence to the LCD controller
  _lcd.backlight(); // Enable the LCD backlight via the I2C backpack
  _lcd.setCursor(
      4, 0); // Position cursor at column 4, row 0 (centred on a 16-char row)
  _lcd.print("Welcome!"); // Print the greeting message
  delay(3000);            // Hold the welcome message on screen for 3 seconds
  _lcd.clear(); // Erase all characters before entering normal operation
}

void lcd_displayDateTime(uint8_t day, uint8_t month, int year, uint8_t hour,
                         uint8_t minute, uint8_t second) {
  char buf1[9]; // Buffer for "DD/MM/" (6 chars + null)
  char buf2[9]; // Buffer for "HH:MM:SS" (8 chars + null)
  sprintf(buf1, "%02d/%02d/", day,
          month);       // Format day and month with leading zeros
  _lcd.setCursor(3, 0); // Position cursor at column 3, row 0
  _lcd.print(buf1);     // Print "DD/MM/" on the first row
  _lcd.print(year);     // Append the 4-digit year

  sprintf(buf2, "%02d:%02d:%02d", hour, minute,
          second);      // Format time with leading zeros
  _lcd.setCursor(4, 1); // Position cursor at column 4, row 1 (centred)
  _lcd.print(buf2);     // Print "HH:MM:SS" on the second row
}

void lcd_displayConsumption(uint8_t userId, uint8_t consumed,
                            uint8_t remaining) {
  _lcd.clear(); // Erase previous display content before writing new data
  _lcd.setCursor(0, 0);     // Position cursor at the start of row 0
  _lcd.print("#");          // Print the '#' user-indicator prefix
  _lcd.print(userId);       // Print the user number (1 or 2)
  _lcd.print(" used: ");    // Print descriptive label
  _lcd.print(consumed);     // Print consumed litres as an integer
  _lcd.print(" L");         // Print the unit label
  _lcd.setCursor(0, 1);     // Move cursor to the start of row 1
  _lcd.print("Remaining:"); // Print the remaining quota label
  _lcd.print(remaining);    // Print remaining litres as an integer
  _lcd.print(" L");         // Print the unit label
}

void lcd_clear() { _lcd.clear(); } // Delegate to the library's clear() method
