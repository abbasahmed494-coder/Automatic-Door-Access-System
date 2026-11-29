# Test Results

## Test plan

The cases below are derived from the supplied sketch and its example UID. They describe expected behavior; they are **not claimed as measured hardware results**. Mark the result column after running the circuit in Wokwi or on the physical prototype.

| ID | Test input / condition | Expected result | Observed result |
|---|---|---|---|
| T01 | Power on / reset | Servo commanded to 0°; LCD shows startup then `Scan Your Card`; Serial Monitor prints system-ready message | Not yet recorded |
| T02 | Scan UID `01 02 03 04` | `Access Granted`; servo to 90°; green LED on; 1500 Hz, 200 ms tone | Not yet recorded |
| T03 | Wait 5 seconds after T02 | Servo returns to 0°; LEDs off; LCD shows `DOOR LOCKED` / `Scan Your Card` | Not yet recorded |
| T04 | Scan UID `DE AD BE EF` | `Access Denied`; red LED on temporarily; 500 Hz, 700 ms tone; servo remains locked | Not yet recorded |
| T05 | Scan a UID whose length is not four bytes | `checkAccess()` returns false and access is denied | Not yet recorded |
| T06 | Read the Serial Monitor during a scan | UID bytes are printed in hexadecimal at 9600 baud | Not yet recorded |

## Acceptance criteria

- Only a UID present in `authorizedUID` and having exactly four bytes is accepted.
- An accepted card triggers the green indicator and unlock servo position.
- The door is commanded to relock after the configured 5000 ms interval.
- A rejected card triggers the red indicator and denial tone without unlocking the servo.
- LCD and Serial Monitor provide the messages specified in the sketch.

## Notes

1. Replace `Not yet recorded` with the actual observed result after each test.
2. The example authorized UID is `01 02 03 04`; the sketch comments identify `DE AD BE EF` as an example denied UID.
3. A physical servo, LCD backpack, or RFID module may require wiring, power, or I²C-address adjustments. Record any changes here.
