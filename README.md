# Automatic Door Access System

An Arduino Uno-based RFID door access prototype. An MFRC522 reader scans a card, the sketch compares its UID with an authorized UID list, and the system grants or denies access using a servo, LEDs, buzzer, and 16×2 I²C LCD.

![Wiring diagram](docs/wiring-diagram.png)

## Features

- RFID card identification using the MFRC522 module.
- UID allow-list with a four-byte example UID (`01 02 03 04`).
- Servo-controlled lock: `0°` locked and `90°` unlocked.
- Automatic relocking after 5 seconds.
- LCD messages for ready, granted, denied, and locked states.
- Green LED and short high tone for granted access.
- Red LED and lower, longer tone for denied access.
- Serial Monitor output at 9600 baud, including the scanned UID.

## Repository structure

```text
Automatic-Door-Access-System/
├── README.md
├── libraries.txt
├── src/
│   └── main.cpp
├── docs/
│   ├── wiring-diagram.png
│   ├── system-architecture.png
│   ├── system-description.md
│   └── test-results.md
└── media/
    ├── circuit.png
    ├── dashboard.png
    └── demo.gif
```

## Hardware

- Arduino Uno
- MFRC522 RFID reader and compatible RFID card/tag
- 16×2 LCD with I²C backpack
- Servo motor
- Green LED and red LED, each with a suitable current-limiting resistor
- Buzzer
- Breadboard, jumper wires, and suitable power connections

## Pin mapping

| Function | Arduino Uno pin |
|---|---:|
| MFRC522 SDA / SS | D10 |
| MFRC522 RST | D9 |
| MFRC522 MOSI | D11 (SPI) |
| MFRC522 MISO | D12 (SPI) |
| MFRC522 SCK | D13 (SPI) |
| Servo signal | D6 |
| Green LED | D3 |
| Red LED | D4 |
| Buzzer | D5 |
| LCD SDA | A4 (I²C) |
| LCD SCL | A5 (I²C) |

The diagram is the supplied circuit image. Check its power and ground connections against your exact modules before powering the circuit. The MFRC522 module normally requires **3.3 V**, not 5 V. A servo may need a separate regulated supply; connect the supply grounds together. Do not power a high-current servo directly from an Arduino I/O pin.

## Libraries

The Wokwi library list is in [`libraries.txt`](libraries.txt):

- `MFRC522`
- `Servo`
- `LiquidCrystal I2C`

`SPI.h` and `Wire.h` are Arduino core libraries and are included with the board platform.

## Setup and run

1. Open the project in Arduino IDE or recreate the circuit in Wokwi.
2. Select **Arduino Uno** as the board.
3. Install the libraries listed above if they are not already available.
4. Open `src/main.cpp` (or copy it into an Arduino sketch file named `main.ino` if your IDE expects that layout).
5. Confirm the LCD I²C address (`0x27`) matches your module.
6. Upload/run the sketch and open Serial Monitor at **9600 baud**.
7. Scan a card and read its UID from the Serial Monitor.
8. Replace the example UID in `authorizedUID` with the UID of your own card.

### Change the authorized card

The current allow-list contains one example UID:

```cpp
byte authorizedUID[][4] = {
  {0x01, 0x02, 0x03, 0x04}
};
const byte numberOfCards = 1;
```

For a four-byte card UID, replace the four hexadecimal bytes with the UID printed by the Serial Monitor. If you add more cards, add one four-byte row per card and update `numberOfCards`. The current `checkAccess()` function intentionally accepts only four-byte UIDs.

## Expected behavior

| Scanned UID | Expected result |
|---|---|
| `01 02 03 04` | Access granted; servo moves to 90°; green LED and short high tone; relocks after 5 seconds |
| `DE AD BE EF` | Access denied; red LED and lower, longer tone; door remains locked |

The table reflects the example UID configured in the supplied sketch. The GIF and dashboard are illustrative portfolio graphics, not recordings from a live test.

## Project visuals

- [System architecture](docs/system-architecture.png)
- [Circuit image](media/circuit.png)
- [Illustrative dashboard](media/dashboard.png)
- [Illustrative demo animation](media/demo.gif)

## Limitations and safety

This is an educational prototype, not a certified access-control or life-safety product. The example UID is public and is not secure authentication. UID-only checks can be cloned or emulated; do not use this design to protect real premises. Add a proper mechanical lock, secure credential handling, emergency egress, enclosure, power protection, and a security-reviewed authentication method before any real deployment.

## Ahmed Abbas

**Mechatronics Engineering | Embedded Systems | Automotive Engineering**

- GitHub: https://github.com/abbasahmed494-coder
- LinkedIn: https://www.linkedin.com/in/ahmed-abbas-7a7b04221/
