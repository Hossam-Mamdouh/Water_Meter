# Water Meter

RFID-authenticated dual-user water meter built on Arduino Uno. Each user scans their RFID card, holds a button to start metering, and watches real-time flow data on a 16×2 I2C LCD. When a user's consumption reaches the configured limit, both solenoid valves close automatically and a red LED lights up. Date/time is tracked by a DS1307 RTC; consumption is persisted to EEPROM across power cycles. An RS-485 (MAX485) output allows the meter to report to an upstream device.

![Schematic](schematic/Water_Meter.jpg)

---

## Features

- RFID card authentication (MFRC522) for 2 independent users
- Per-user consumption tracking with configurable 100 L limit
- Real-time flow rate display (YF-S201 or compatible sensor)
- Automatic solenoid valve cut-off via 2-channel relay
- Date and time display via DS1307 RTC
- Consumption persisted to EEPROM (survives power cycles)
- RS-485 output (MAX485) for upstream communication

---

## Hardware

| Component               | Qty | Notes                               |
|-------------------------|-----|-------------------------------------|
| Arduino Uno             | 1   | ATmega328P, 5 V                     |
| LCD 2×16 I2C            | 1   | I2C address 0x27                    |
| MFRC522 RFID Module     | 1   | SPI interface                       |
| DS1307 RTC Module       | 1   | I2C; requires CR2032 backup battery |
| MAX485 Module           | 1   | RS-485 transceiver                  |
| Water Flow Sensor       | 2   | YF-S201 or compatible, 5 V          |
| 2-Channel Relay Module  | 1   | 5 V coil, active-LOW trigger        |
| 12 V Solenoid Valve     | 2   | Normally-closed                     |
| Red LED                 | 1   | Limit-reached indicator             |
| 220 Ω resistor          | 1   | LED current limiter                 |
| Push button             | 1   | Momentary, normally open            |
| 12 V Power Supply       | 1   | Drives solenoid valves              |

---

## Wiring / Pinout

| Signal              | Arduino Pin | Notes                             |
|---------------------|-------------|-----------------------------------|
| Flow Sensor 1 OUT   | D2          | INT0, INPUT_PULLUP                |
| Flow Sensor 2 OUT   | D3          | INT1, INPUT_PULLUP                |
| MAX485 DE / RE      | D4          | Always HIGH (master transmit)     |
| Relay CH1 (Valve 1) | D5          | Active-LOW                        |
| Relay CH2 (Valve 2) | D6          | Active-LOW                        |
| Red LED (+ 220 Ω)   | D7          | Cathode to GND                    |
| Button              | D8          | INPUT_PULLUP; other terminal GND  |
| RFID RST            | D9          |                                   |
| RFID SDA / CS       | D10         | SPI chip-select                   |
| RFID MOSI           | D11         | SPI                               |
| RFID MISO           | D12         | SPI                               |
| RFID SCK            | D13         | SPI                               |
| LCD SDA / RTC SDA   | A4          | Shared I2C bus                    |
| LCD SCL / RTC SCL   | A5          | Shared I2C bus                    |
| Flow Sensor VCC     | 5 V         |                                   |
| Solenoid Valve VCC  | 12 V        | From external 12 V supply         |
| GND                 | GND         | Common ground                     |

---

## Software Dependencies

| Library           | Version  | Purpose              |
|-------------------|----------|----------------------|
| LiquidCrystal_I2C | ^1.1.4   | I2C LCD driver       |
| MFRC522           | ^1.4.11  | RFID card reader     |
| RTClib            | ^2.1.4   | DS1307 RTC driver    |

These are declared in `platformio.ini` and downloaded automatically on first build.

---

## Build & Upload

```bash
# Build firmware
pio run

# Upload to Arduino Uno
pio run --target upload

# Open serial monitor (9600 baud)
pio device monitor --baud 9600
```

---

## Usage

1. Wire the hardware according to the pinout table above.
2. Open the project in VS Code with the PlatformIO extension installed.
3. Build and upload the firmware (`pio run --target upload`).
4. On power-up the LCD shows **Welcome!** for 3 s, then switches to the live date/time.
5. **Scan a registered RFID card** (User 1: `C1 57 39 1D` · User 2: `B8 D9 80 33`).
6. **Press and hold the button** (D8) to open the valves and start metering.
7. The LCD shows consumed litres and remaining quota, updated every second.
8. When the quota (100 L default) is reached, both valves close and the red LED turns on.
9. **Release the button** to end the session; scan a card again to start a new one.

> **Register new cards:** update `UID_USER1` / `UID_USER2` in `include/config.h`.
> **Change the quota:** update `CONSUMPTION_LIMIT` in `include/config.h`.
> **Set the RTC time:** uncomment the `_rtc.adjust(...)` line in `src/rtc.cpp`, upload once, then comment it out again.

---

## File Structure

```
Water_Meter/
├── platformio.ini
├── README.md
├── photos/                  ← add device photos here
│   └── .gitkeep
├── schematic/               ← add schematic files here
│   └── .gitkeep
├── include/
│   ├── config.h             ← pin assignments, UIDs, constants
│   ├── lcd_display.h
│   ├── rfid.h
│   ├── rtc.h
│   ├── valve.h
│   └── flow_sensor.h
└── src/
    ├── main.cpp             ← setup() / loop() orchestration only
    ├── lcd_display.cpp      ← 16×2 I2C LCD
    ├── rfid.cpp             ← MFRC522 RFID reader
    ├── rtc.cpp              ← DS1307 real-time clock
    ├── valve.cpp            ← relay + solenoid valves + LED
    └── flow_sensor.cpp      ← pulse ISR, flow math, session management
```

---

## License

MIT © 2026
