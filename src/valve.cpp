#include "valve.h"   // Own module header (public API declarations)
#include "config.h"  // PIN_VALVE_1, PIN_VALVE_2, PIN_LED constants
#include <Arduino.h> // Core Arduino API (pinMode, digitalWrite)

static bool _open =
    false; // Module-private valve state flag (true = open, false = closed)

void valve_init() {
  pinMode(PIN_VALVE_1,
          OUTPUT); // Configure Valve 1 relay pin as a digital output
  pinMode(PIN_VALVE_2,
          OUTPUT);          // Configure Valve 2 relay pin as a digital output
  pinMode(PIN_LED, OUTPUT); // Configure LED indicator pin as a digital output

  digitalWrite(
      PIN_VALVE_1,
      HIGH); // HIGH → relay OFF (active-LOW relay; valve 1 starts closed)
  digitalWrite(PIN_VALVE_2,
               HIGH);         // HIGH → relay OFF (valve 2 also starts closed)
  digitalWrite(PIN_LED, LOW); // LED off at startup (no limit condition yet)
  _open = false; // Reflect the initial closed state in the module flag
}

void valve_open() {
  digitalWrite(PIN_VALVE_1,
               LOW); // LOW → relay ON (active-LOW; opens solenoid valve 1)
  digitalWrite(PIN_VALVE_2, LOW); // LOW → relay ON (opens solenoid valve 2)
  digitalWrite(PIN_LED, LOW);     // LED off — water is flowing normally
  _open = true;                   // Record that the valves are now open
}

void valve_close() {
  digitalWrite(PIN_VALVE_1,
               HIGH); // HIGH → relay OFF (de-energise; closes solenoid valve 1)
  digitalWrite(PIN_VALVE_2, HIGH); // HIGH → relay OFF (closes solenoid valve 2)
  digitalWrite(
      PIN_LED,
      HIGH);     // LED on — signals that the consumption quota has been reached
  _open = false; // Record that the valves are now closed
}

bool valve_isOpen() {
  return _open;
} // Return the current open/closed state of the valves
