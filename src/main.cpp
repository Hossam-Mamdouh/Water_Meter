#include "config.h"      // Pin definitions and project-wide constants
#include "flow_sensor.h" // Flow measurement and metered session management
#include "lcd_display.h" // 16×2 I2C LCD driver
#include "rfid.h"        // MFRC522 RFID card reader
#include "rtc.h"         // DS1307 real-time clock driver
#include "valve.h"       // Solenoid valve relay control
#include <Arduino.h> // Core Arduino API (pinMode, digitalWrite, delay, etc.)

void setup() {
  Serial.begin(SERIAL_BAUD_RATE); // Open Serial at 9600 baud for debug output

  // MAX485 is always in transmit mode (master sends to slave)
  pinMode(PIN_MAX485, OUTPUT); // Set MAX485 DE/RE pin as a digital output
  // Assert DE high → RS-485 transmit mode enabled, RE is tied to DE, so receive
  // mode disabled
  digitalWrite(PIN_MAX485, HIGH);
  // Button uses internal pull-up; pressed = LOW, released = HIGH
  pinMode(PIN_BUTTON, INPUT_PULLUP);

  valve_init();      // Configure relay pins; both solenoid valves start closed
  lcd_init();        // Initialise LCD and show "Welcome!" for 3 s, then clear
  rtc_init();        // Initialise DS1307 RTC communication over I2C
  rfid_init();       // Initialise MFRC522 RFID reader over SPI
  flowSensor_init(); // Attach pulse-counting ISRs to both flow sensor pins
}

void loop() {
  rtc_update(); // Refresh the module-local time snapshot from the RTC hardware

  // Display current date (row 0) and time (row 1) on the LCD
  lcd_displayDateTime(rtc_getDay(), rtc_getMonth(), rtc_getYear(),
                      rtc_getHour(), rtc_getMinute(), rtc_getSecond());

  uint8_t userId = rfid_scan(); // Poll RFID reader; returns 0 if no valid card
  if (userId != 0) {            // A registered card was detected
    // Wait for the user to press the button before metering starts
    while (digitalRead(PIN_BUTTON) == HIGH) {
      delay(100); // Short debounce / CPU yield delay
    }
    flowSensor_runSession(userId); // Open valves, measure flow, enforce quota
  }

  delay(300); // Brief pause between loop iterations to reduce polling load
}
