#include "flow_sensor.h" // Own module header (public API declarations)
#include "config.h" // Pin definitions, calibration factor, EEPROM addresses, limit
#include "lcd_display.h" // lcd_displayConsumption() for live usage feedback on the LCD
#include "valve.h" // valve_open/close/isOpen() for automatic quota enforcement
#include <Arduino.h> // Core Arduino API (pinMode, digitalRead, millis, attachInterrupt, etc.)
#include <EEPROM.h> // AVR EEPROM read/write for persistent consumption storage

// ── Private state ─────────────────────────────────────────────────
static volatile byte _pulseCount =
    0; // ISR-incremented pulse counter (volatile: modified in ISR context)
static unsigned long _oldTime1 =
    0; // Timestamp of the last User 1 measurement window start (ms)
static unsigned long _oldTime2 =
    0; // Timestamp of the last User 2 measurement window start (ms)
static unsigned long _totalMilliLitres1 =
    0; // Cumulative volume dispensed to User 1 in millilitres
static unsigned long _totalMilliLitres2 =
    0; // Cumulative volume dispensed to User 2 in millilitres

// ── ISR ──────────────────────────────────────────────────────────
static void pulseCounter() {
  _pulseCount++;
} // Increment the shared pulse counter on each falling edge from a flow sensor

// ── Public ───────────────────────────────────────────────────────

void flowSensor_init() {
  // Enable internal pull-up on Flow Sensor 1 signal line and configure as input
  pinMode(PIN_SENSOR_1, INPUT_PULLUP);
  // Enable internal pull-up on Flow Sensor 2 signal line and configure as input
  pinMode(PIN_SENSOR_2, INPUT_PULLUP);

  // Restore persisted whole-litre totals from EEPROM so usage survives resets.
  uint8_t storedUser1 = EEPROM.read(EEPROM_ADDR_USER1);
  uint8_t storedUser2 = EEPROM.read(EEPROM_ADDR_USER2);
  if (storedUser1 > CONSUMPTION_LIMIT) {
    storedUser1 = CONSUMPTION_LIMIT;
  }
  if (storedUser2 > CONSUMPTION_LIMIT) {
    storedUser2 = CONSUMPTION_LIMIT;
  }
  _totalMilliLitres1 = (unsigned long)storedUser1 * 1000UL;
  _totalMilliLitres2 = (unsigned long)storedUser2 * 1000UL;

  _oldTime1 = millis();
  _oldTime2 = millis();
  _pulseCount = 0;

  // Trigger ISR on each falling edge from Sensor 1 (active LOW pulse)
  attachInterrupt(SENSOR_1_INTERRUPT, pulseCounter, FALLING);
  // Trigger ISR on each falling edge from Sensor 2 (active LOW pulse)
  attachInterrupt(SENSOR_2_INTERRUPT, pulseCounter, FALLING);
}

void flowSensor_runSession(uint8_t userId) {
  // Select the correct EEPROM address and per-user time/volume accumulators
  // based on userId
  const int eepromAddr =
      (userId == 1)
          ? EEPROM_ADDR_USER1
          : EEPROM_ADDR_USER2; // EEPROM slot for this user's consumption
  unsigned long *oldTimePtr =
      (userId == 1)
          ? &_oldTime1
          : &_oldTime2; // Pointer to this user's last-window timestamp
  unsigned long *totalMLPtr =
      (userId == 1)
          ? &_totalMilliLitres1
          : &_totalMilliLitres2; // Pointer to this user's cumulative mL total

  uint8_t consumedL = (uint8_t)(*totalMLPtr / 1000UL);
  if (consumedL >= CONSUMPTION_LIMIT) {
    valve_close();
    lcd_displayConsumption(userId, consumedL, 0);
    return;
  }

  *oldTimePtr = millis();
  _pulseCount = 0;

  valve_open(); // Open both solenoid valves to allow water to flow

  while (digitalRead(PIN_BUTTON) ==
         LOW) { // Continue as long as the user holds the button down
    if ((millis() - *oldTimePtr) >
        FLOW_INTERVAL_MS) { // Process flow data once per 1-second window
      // Disable interrupt(s) while computing — matches original per-user
      // behaviour: User 1 disables both sensors; User 2 disables only sensor 1.
      detachInterrupt(SENSOR_1_INTERRUPT); // Pause Sensor 1 ISR so _pulseCount
                                           // can be read safely
      if (userId == 1) {
        detachInterrupt(
            SENSOR_2_INTERRUPT); // User 1: also pause Sensor 2 (both sensors
                                 // feed the same counter)
      }

      // Flow rate formula: ((1000 ms / elapsed ms) * pulses) / calibration
      // factor → gives L/min
      float flowRate =
          ((1000.0f / (float)(millis() - *oldTimePtr)) * _pulseCount) /
          CALIBRATION_FACTOR; // Apply calibration constant to convert pulse
                              // rate to L/min
      *oldTimePtr =
          millis(); // Record the start timestamp of the next measurement window

      unsigned int flowML = (unsigned int)((flowRate / 60.0f) *
                                           1000.0f); // Convert L/min → mL for
                                                     // this 1-second interval
      *totalMLPtr +=
          flowML; // Accumulate this interval's volume into the running total

      consumedL = (uint8_t)(*totalMLPtr /
                            1000UL); // Convert cumulative mL to whole litres
      // Calculate remaining quota; clamp to 0 if the user has exceeded the
      // limit
      uint8_t remaining = (consumedL < CONSUMPTION_LIMIT)
                              ? (uint8_t)(CONSUMPTION_LIMIT - consumedL)
                              : 0;

      // Print flow rate and cumulative volume to the Serial Monitor for
      // debugging
      Serial.print("\nFlow Rate: ");
      Serial.print(
          (int)flowRate); // Print the integer part of the current flow rate
      Serial.print(" fL/min\t"); // Print the unit label and a tab character
      Serial.print("\nOutput Liquid Quantity: ");
      Serial.print(*totalMLPtr); // Print cumulative volume in millilitres
      Serial.println(" mL");     // Print unit label and newline
      Serial.print("\nTotal : ");
      Serial.print(consumedL); // Print cumulative volume in whole litres
      Serial.print(" L");      // Print unit label

      lcd_displayConsumption(userId, consumedL,
                             remaining); // Update LCD with latest usage data
      EEPROM.update(eepromAddr,
                    consumedL); // Persist consumed litres to EEPROM only when
                                // changed to reduce write wear

      if (consumedL <
          CONSUMPTION_LIMIT) { // User has not yet reached their quota
        if (!valve_isOpen()) { // Valves are closed (from a previous limit
                               // event) — reopen them
          valve_open();        // Open both solenoid valves to resume water flow
        }
      } else {                // User has met or exceeded the consumption limit
        if (valve_isOpen()) { // Valves are still open — close them now
          valve_close();      // Close both valves and activate the LED limit
                              // indicator
        }
      }

      _pulseCount = 0; // Reset the pulse counter to begin a fresh 1-second
                       // measurement window

      // Re-enable flow sensor interrupts now that the critical computation
      // section is complete
      attachInterrupt(SENSOR_1_INTERRUPT, pulseCounter,
                      FALLING); // Resume pulse counting on Sensor 1
      attachInterrupt(SENSOR_2_INTERRUPT, pulseCounter,
                      FALLING); // Resume pulse counting on Sensor 2
    }
  }
}
