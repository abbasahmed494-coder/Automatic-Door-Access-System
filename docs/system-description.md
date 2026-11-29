# System Description

## 1. Purpose

The Automatic Door Access System is an educational embedded-system prototype built around an Arduino Uno. It demonstrates RFID-based access decisions and electromechanical door actuation.

## 2. Operating sequence

1. During startup, the sketch initializes Serial communication, SPI, the MFRC522 reader, servo, LED outputs, and LCD.
2. The servo is commanded to `LOCKED_ANGLE` (`0°`). The LCD displays the startup message and then prompts the user to scan a card.
3. When a new RFID card is detected, the reader obtains its UID. The sketch prints the UID in hexadecimal to the Serial Monitor.
4. `checkAccess()` checks that the UID is exactly four bytes and compares it with each entry in `authorizedUID`.
5. If a match is found, `unlockDoor()` commands the servo to `90°`, turns on the green LED, turns off the red LED, displays the granted message, and sounds a 1500 Hz tone for 200 ms.
6. If no match is found, `denyAccess()` turns on the red LED, turns off the green LED, displays the denied message, and sounds a 500 Hz tone for 700 ms. After a one-second delay, the red LED is turned off and the scan prompt returns.
7. While the door is unlocked, `loop()` checks elapsed time. Once 5000 ms have passed since unlocking, `lockDoor()` returns the servo to `0°`, turns off both LEDs, and displays the locked/scan prompt.

## 3. Main components

| Component | Role |
|---|---|
| Arduino Uno | Main controller and access-decision logic |
| MFRC522 | Reads RFID card UID over SPI |
| 16×2 I²C LCD | Displays system and access messages |
| Servo motor | Represents the door lock actuator |
| Green LED | Indicates granted access |
| Red LED | Indicates denied access |
| Buzzer | Provides audible access feedback |

## 4. Software configuration

| Parameter | Value |
|---|---|
| RFID SS | D10 |
| RFID RST | D9 |
| Servo signal | D6 |
| Green LED | D3 |
| Red LED | D4 |
| Buzzer | D5 |
| LCD address | `0x27` |
| LCD dimensions | 16 columns × 2 rows |
| Serial baud rate | 9600 |
| Locked angle | 0° |
| Unlocked angle | 90° |
| Unlock duration | 5000 ms |
| Authorized example UID | `01 02 03 04` |

## 5. Access decision

The supplied program has one authorized four-byte UID. A UID of `01 02 03 04` is accepted by the example configuration. A UID of `DE AD BE EF` is rejected unless the allow-list is changed.

## 6. Design notes

- The code uses `millis()` to time the five-second unlock interval, rather than waiting five seconds with a blocking delay.
- The denied-access routine includes a one-second `delay()`.
- The current UID comparison rejects UID lengths other than four bytes.
- The LCD address may need to be changed if the I²C backpack uses a different address.
- The MFRC522 is a 3.3 V device. Verify the module's power and logic-level requirements. Use a suitable external servo supply when needed and share ground with the Arduino.

## 7. Scope

This design is intended for simulation, learning, and portfolio demonstration. A UID-only RFID check is not sufficient for a real security installation.
