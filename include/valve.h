#pragma once // Prevent multiple inclusions of this header

// Configure relay and LED pins and initialise both valves to the closed state
void valve_init();
// Energise both relays (open valves) and turn the indicator LED off
void valve_open();
// De-energise both relays (close valves) and turn the indicator LED on
void valve_close();
// Return true if the valves are currently open, false if closed
bool valve_isOpen();
