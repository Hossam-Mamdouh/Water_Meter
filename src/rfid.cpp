#include "rfid.h"    // Own module header (public API declarations)
#include "config.h"  // PIN_RFID_CS, PIN_RFID_RST, UID_USER1/2 constants
#include <Arduino.h> // Core Arduino API (String, Serial, delay)
#include <MFRC522.h> // MFRC522 RFID reader library
#include <SPI.h>     // SPI bus driver (MFRC522 communicates over SPI)

// Module-private MFRC522 object; CS and RST pins come from config.h
static MFRC522 _mfrc522(PIN_RFID_CS, PIN_RFID_RST);

void rfid_init() {
  SPI.begin();         // Start the SPI bus
  _mfrc522.PCD_Init(); // Initialise the MFRC522 hardware registers
  delay(100);          // Allow the reader to stabilise after power-on
  _mfrc522.PCD_DumpVersionToSerial(); // Print reader firmware version to Serial
                                      // for debug
}

uint8_t rfid_scan() {
  if (!_mfrc522.PICC_IsNewCardPresent()) { // Check whether a new card has
                                           // entered the field
    return 0;                              // No card present — return "no user"
  }
  if (!_mfrc522.PICC_ReadCardSerial()) { // Attempt to read the card's serial
                                         // number (UID)
    return 0;                            // Read failed — return "no user"
  }

  Serial.print(
      "Your UID tag is : "); // Debug: announce that a UID has been read
  String content = ""; // Accumulator for the space-separated hex UID string
  for (byte i = 0; i < _mfrc522.uid.size; i++) { // Iterate over each UID byte
    Serial.print(_mfrc522.uid.uidByte[i] < 0x10
                     ? " 0"
                     : " "); // Pad single-digit hex values with a leading zero
    Serial.print(_mfrc522.uid.uidByte[i], HEX); // Print the byte in hexadecimal
    content.concat(
        String(_mfrc522.uid.uidByte[i] < 0x10
                   ? " 0"
                   : " ")); // Append zero-padding to the string builder
    content.concat(String(_mfrc522.uid.uidByte[i],
                          HEX)); // Append the hex byte to the string builder
  }
  content.toUpperCase(); // Normalise to uppercase for reliable UID comparison
  Serial.println(
      content.substring(1)); // Print UID to Serial (skip leading space)

  if (content.substring(1) ==
      UID_USER1) { // Compare scanned UID against User 1's registered UID
    Serial.println(
        "Current User is User 1"); // Debug: confirm User 1 has been identified
    return 1;                      // Return user ID 1
  }
  if (content.substring(1) ==
      UID_USER2) { // Compare scanned UID against User 2's registered UID
    Serial.println(
        "Current User is User 2"); // Debug: confirm User 2 has been identified
    return 2;                      // Return user ID 2
  }
  return 0; // UID did not match any registered card — return "no user"
}
