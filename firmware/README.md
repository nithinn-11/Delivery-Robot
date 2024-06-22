# Firmware

Two Arduino UNO sketches that run the robot. They coordinate over a hardware serial link (D0/D1).

| Sketch | Board | Responsibility |
|--------|-------|----------------|
| [`robot_controller/`](robot_controller/robot_controller.ino) | UNO #1 | Bluetooth commands, motor control (L298N), HC-SR04 obstacle avoidance, TM1637 table display, ISD1820 buzzer |
| [`passcode_box/`](passcode_box/passcode_box.ino) | UNO #2 | 4×3 keypad, 16×2 I²C LCD, EEPROM passcode, relay-driven solenoid lock |

Each sketch lives in its own folder so the Arduino IDE (which requires the `.ino` filename to match its folder) can open it directly.

## Build

1. Install libraries and wire per [`../docs/hardware.md`](../docs/hardware.md).
2. Open each `.ino` in the Arduino IDE, select **Arduino UNO**, and upload.
3. Detach the D0/D1 inter-board link while uploading over USB, then reconnect.

## Behaviour summary

**`robot_controller`** — waits for a table digit `1`–`6` over Bluetooth, then runs a timed movement sequence to that table while continuously polling the HC-SR04. If anything comes within **20 cm** it stops and sounds the buzzer until the path clears. On arrival it sends `01` to UNO #2 and waits for `doorclosed` before returning.

**`passcode_box`** — boots asking for the admin passcode (default **`1234`**, changeable with `#`, stored in EEPROM). After loading and locking (`*`), it waits for `01` from UNO #1, then prompts the customer for the PIN. Correct PIN → unlock; 3 wrong tries → stay locked. Either way it replies `doorclosed`.

> Protocol details and message table: [`../docs/hardware.md`](../docs/hardware.md#inter-arduino-serial-link).
> Logic flowcharts: [`../docs/flowcharts.md`](../docs/flowcharts.md).

## Note

The sketches are preserved as-authored for the dissertation. See the **[known hardware caveats](../docs/hardware.md#known-hardware-caveats)** for the pin-11 double-use and stability items worth fixing.
