#pragma once // Prevent multiple inclusions of this header

#include <stdint.h> // Provides uint8_t fixed-width integer type

// Initialise the DS1307 RTC over I2C; optionally set time (see rtc.cpp)
void rtc_init();
// Read the current date and time from the RTC chip into module-local state
void rtc_update();

uint8_t rtc_getDay();    // Return the current day of month (1–31)
uint8_t rtc_getMonth();  // Return the current month (1–12)
int rtc_getYear();       // Return the current 4-digit year
uint8_t rtc_getHour();   // Return the current hour (0–23)
uint8_t rtc_getMinute(); // Return the current minute (0–59)
uint8_t rtc_getSecond(); // Return the current second (0–59)
