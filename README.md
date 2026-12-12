# Water Meter

[![PlatformIO CI](https://github.com/Hossam-Mamdouh/Water_Meter/actions/workflows/ci.yml/badge.svg)](https://github.com/Hossam-Mamdouh/Water_Meter/actions/workflows/ci.yml)

Arduino Uno firmware for an RFID-controlled water meter prototype. An MFRC522 reader identifies one of two configured users. While the button is held, the firmware measures flow, displays the user's whole-litre usage and remaining quota, and closes both solenoid valves when the quota is reached. Usage totals are stored in EEPROM; the idle screen shows the date and time from a DS1307 RTC.

> **Prototype status:** Both flow sensors share one pulse counter, and both valves are opened and closed together. The current firmware does not isolate a user's sensor/valve or independently attribute simultaneous flow. MAX485 direction control is configured, but no RS-485 messages are implemented. See [Known limitations](#known-limitations) before using or extending the project.

![Water meter schematic](schematic/Water_Meter.jpg)

> **Safety:** This is a prototype, not a certified water-meter or safety-control system. Use a properly rated relay/driver and power supply, keep water away from exposed electronics, and verify valve operation without pressurized water before connecting the water supply.

## Features

- Recognizes two RFID card UIDs configured in `include/config.h`.
- Starts a metering session while the user holds the button.
- Displays the active user's whole-litre usage and remaining quota.
- Closes both valves and lights the red LED when the quota is reached.
- Restores each user's saved whole-litre total from EEPROM after restart.
- Shows the date and time from the DS1307 RTC when idle.
- Prints debug output to the USB serial connection at 9600 baud.

## Hardware

| Component | Qty | Notes |
|---|---:|---|
| Arduino Uno | 1 | ATmega328P, 5 V |
| 16×2 LCD with I2C backpack | 1 | Configured address `0x27` |
| MFRC522 RFID reader | 1 | SPI interface; power from 3.3 V, not 5 V |
| DS1307 RTC module | 1 | I2C; install a backup battery |
| Water flow sensor | 2 | YF-S201 calibration default |
| 2-channel relay module | 1 | Active-LOW inputs |
| Normally-closed solenoid valve | 2 | 12 V; relay contacts must be rated for the load |
| MAX485 transceiver | 1 | Not yet used for application data |
| Red LED and 220 Ω resistor | 1 each | Limit indicator |
| Momentary normally-open push button | 1 | Connect to ground when pressed |
| Regulated 12 V supply | 1 | Sized for the valves and relay/load requirements |

### Wiring / pinout

| Signal | Arduino pin | Notes |
|---|---|---|
| Flow sensor 1 signal | D2 | `INPUT_PULLUP`, interrupt 0 |
| Flow sensor 2 signal | D3 | `INPUT_PULLUP`, interrupt 1 |
| MAX485 DE and `/RE` | D4 | Tie DE and `/RE` together; held HIGH (transmit mode) |
| Relay channel 1 | D5 | Active-LOW; valve 1 |
| Relay channel 2 | D6 | Active-LOW; valve 2 |
| Red LED anode through 220 Ω | D7 | Cathode to GND |
| Push button | D8 | `INPUT_PULLUP`; other terminal to GND |
| MFRC522 RST | D9 | |
| MFRC522 SDA / SS | D10 | SPI chip select (not I2C SDA) |
| MFRC522 MOSI | D11 | SPI |
| MFRC522 MISO | D12 | SPI |
| MFRC522 SCK | D13 | SPI |
| LCD and RTC SDA | A4 | Shared I2C bus |
| LCD and RTC SCL | A5 | Shared I2C bus |
| Flow sensor VCC | 5 V | Check the sensor's voltage requirements |
| Valve supply | External 12 V | Do not power solenoids from the Uno's 5 V pin |
| Ground | Common GND | Share ground between the Arduino and low-voltage supply as required by the driver |

The MFRC522 is a 3.3 V device; do not connect its VCC pin to the Uno's 5 V rail. Use an appropriately rated driver/relay and protected supply for inductive loads. Keep water connections isolated from electronics, use a suitable enclosure, and test the system without pressurized water before operation.

## Build and upload

Install [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html) or the PlatformIO IDE extension for VS Code, then open this repository.

```sh
# Resolve libraries and compile for the Arduino Uno
pio run

# Upload over USB (select/configure the upload port if needed)
pio run --target upload

# Read firmware debug output
pio device monitor --baud 9600
```

The project dependencies are declared in `platformio.ini` and PlatformIO installs them automatically.

### CI and releases

Every push and pull request runs the firmware build through GitHub Actions. A build artifact containing `firmware.hex` and `firmware.elf` is retained for completed CI runs.

To publish a firmware release, create and push a version tag:

```sh
git tag v1.0.0
git push origin v1.0.0
```

The release workflow builds the Uno firmware and attaches the HEX, ELF, and SHA-256 checksum files to the GitHub release.

## First-time setup and operation

1. Assemble and check the wiring against the pinout. Keep the 12 V valve supply disconnected for the first firmware test.
2. Set the two authorized card UIDs in `UID_USER1` and `UID_USER2` in `include/config.h`. Keep the uppercase, space-separated hexadecimal format, for example `"01 A2 B3 C4"`.
3. If needed, set the quota by changing `CONSUMPTION_LIMIT` in `include/config.h` (litres).
4. Set the RTC once if its time is not correct: uncomment one `_rtc.adjust(...)` line in `src/rtc.cpp`, build and upload, then comment the line again and upload once more. Leaving it enabled resets the clock to the compile/manual time on every startup.
5. Build and upload the firmware. At startup the LCD shows `Welcome!` for three seconds, then displays date and time.
6. Scan a configured card, then press and hold the button to open both valves and begin metering.
7. The LCD shows whole litres used and remaining. Reaching the quota closes both valves and turns on the red LED.
8. Release the button to end the session. Scan a card again to begin another session.

Consumption is stored in whole litres at EEPROM addresses configured in `include/config.h`; writes occur during a metering session, approximately once per measurement interval. Saved totals persist across power cycles.

## Troubleshooting

| Symptom | Checks |
|---|---|
| LCD is blank or unreadable | Confirm the I2C wiring and `LCD_I2C_ADDR` (`0x27` by default); adjust the LCD backpack contrast potentiometer. |
| RFID cards are not recognized | Confirm the reader is powered at 3.3 V, check SPI wiring and the `UID_USER1` / `UID_USER2` values, and inspect the serial monitor at 9600 baud. |
| RTC date or time is incorrect | Check the RTC battery and I2C wiring. Set the clock once using the instructions above, then disable the adjustment call. |
| Flow totals do not change | Check sensor power, signal wiring to D2/D3, and the sensor calibration factor. The default factor is intended for a YF-S201 and may need calibration for the actual sensor and installation. |
| Valves do not operate as expected | Check the active-LOW relay wiring, external valve supply, and common ground. Both valves are controlled together by this firmware. |

## Known limitations

- The two flow sensor interrupt handlers increment the same pulse counter. Flow from either sensor is therefore combined into whichever user's session is active.
- Both relays are controlled together; this firmware cannot open one user's valve independently of the other.
- D4 only places the MAX485 in transmit mode. The firmware does not currently send a defined RS-485 protocol or payload.
- RFID UID matching is a simple allow-list, not secure authentication. Do not rely on it as the sole access control for valuable or safety-critical installations.
- RTC initialization does not report a missing or invalid RTC to the user; verify the displayed time during setup.

## Project layout

```text
Water_Meter/
├── platformio.ini
├── include/
│   ├── config.h          # Pins, card UIDs, quota and constants
│   ├── flow_sensor.h
│   ├── lcd_display.h
│   ├── rfid.h
│   ├── rtc.h
│   └── valve.h
├── src/
│   ├── main.cpp          # Setup and main loop
│   ├── flow_sensor.cpp   # Pulse counting, usage and EEPROM
│   ├── lcd_display.cpp
│   ├── rfid.cpp
│   ├── rtc.cpp
│   └── valve.cpp
└── schematic/
    └── Water_Meter.jpg
```

## License

This project is distributed under the MIT License; see [LICENSE](LICENSE).
