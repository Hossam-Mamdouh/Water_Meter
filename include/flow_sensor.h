#pragma once // Prevent multiple inclusions of this header

#include <stdint.h> // Provides uint8_t fixed-width integer type

// Configure flow sensor input pins and attach pulse-counting ISRs to both
// sensors
void flowSensor_init();

/**
 * Run a metered water session for the given user.
 * Blocking — opens the valve, measures flow while the button is held,
 * updates the LCD, enforces the consumption limit, and saves to EEPROM.
 * Returns when the button is released.
 *
 * @param userId  1 or 2
 */
// Blocking metered session: measures flow, enforces quota, returns on button
// release
void flowSensor_runSession(uint8_t userId);
