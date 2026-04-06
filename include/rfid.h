#pragma once // Prevent multiple inclusions of this header

#include <stdint.h> // Provides uint8_t fixed-width integer type

// Initialise the MFRC522 RFID reader over SPI and print firmware version
void rfid_init();

/**
 * Scan for an RFID card.
 * @return 0 = no card / unrecognised, 1 = User 1, 2 = User 2
 */
uint8_t
rfid_scan(); // Returns the user ID associated with the scanned card (0 if none)
