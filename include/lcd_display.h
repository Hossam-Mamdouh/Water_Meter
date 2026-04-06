#pragma once // Prevent multiple inclusions of this header

#include <stdint.h> // Provides uint8_t and other fixed-width integer types

// Initialise the I2C LCD and display the welcome message for 3 seconds
void lcd_init();

// Display date (DD/MM/YYYY) on LCD row 0 and time (HH:MM:SS) on row 1
void lcd_displayDateTime(uint8_t day, uint8_t month, int year, uint8_t hour,
                         uint8_t minute, uint8_t second);

// Display user's consumed litres and remaining quota on the LCD
void lcd_displayConsumption(uint8_t userId, uint8_t consumed,
                            uint8_t remaining);

// Clear all characters from the LCD display
void lcd_clear();
