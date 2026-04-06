#include "rtc.h"    // Own module header (public API declarations)
#include <RTClib.h> // Adafruit RTClib: DS1307 driver and DateTime class
#include <Wire.h>   // I2C bus driver required by RTClib

static RTC_DS1307 _rtc; // Module-private DS1307 RTC driver object

// Module-private time state variables — populated by rtc_update()
static uint8_t _day = 0;    // Current day of month (1–31)
static uint8_t _month = 0;  // Current month (1–12)
static int _year = 0;       // Current 4-digit year
static uint8_t _hour = 0;   // Current hour (0–23)
static uint8_t _minute = 0; // Current minute (0–59)
static uint8_t _second = 0; // Current second (0–59)

void rtc_init() {
  _rtc.begin(); // Initialise DS1307 communication over the I2C bus
  // Uncomment one line below to set the RTC time:
  // _rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));  // compile time
  // _rtc.adjust(DateTime(2024, 6, 5, 13, 54, 0));    // manual
}

void rtc_update() {
  DateTime now =
      _rtc.now(); // Fetch the current date/time snapshot from the DS1307 chip
  _year = now.year();     // Copy the year field into module-local state
  _month = now.month();   // Copy the month field into module-local state
  _day = now.day();       // Copy the day field into module-local state
  _hour = now.hour();     // Copy the hour field into module-local state
  _minute = now.minute(); // Copy the minute field into module-local state
  _second = now.second(); // Copy the second field into module-local state
}

uint8_t rtc_getDay() { return _day; }       // Getter: day of month (1–31)
uint8_t rtc_getMonth() { return _month; }   // Getter: month (1–12)
int rtc_getYear() { return _year; }         // Getter: 4-digit year
uint8_t rtc_getHour() { return _hour; }     // Getter: hour (0–23)
uint8_t rtc_getMinute() { return _minute; } // Getter: minute (0–59)
uint8_t rtc_getSecond() { return _second; } // Getter: second (0–59)
