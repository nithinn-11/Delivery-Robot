# Hardware & Wiring Reference

The robot uses **two Arduino UNO boards**. One handles navigation, the other handles the secure passcode box. They talk to each other over a hardware serial link (D0/D1).

- [Bill of materials](#bill-of-materials)
- [Arduino #1 — Robot controller pin map](#arduino-1--robot-controller-pin-map)
- [Arduino #2 — Passcode box pin map](#arduino-2--passcode-box-pin-map)
- [Inter-Arduino serial link](#inter-arduino-serial-link)
- [Power](#power)
- [Known hardware caveats](#known-hardware-caveats)

Circuit diagrams: [robot controller](diagrams/robot-controller-circuit.svg) · [passcode box](diagrams/passcode-box-circuit.svg)

---

## Bill of materials

| # | Component | Qty | Purpose |
|---|-----------|-----|---------|
| 1 | Arduino UNO (ATmega328P) | 2 | Navigation + passcode box controllers |
| 2 | L298N dual H-bridge motor driver | 1 | Drives the two DC motors |
| 3 | Geared DC motor + wheel | 2 (+2 caster/idler) | Differential drive |
| 4 | HC-SR04 ultrasonic sensor | 1 | Obstacle detection |
| 5 | HC-05 Bluetooth module | 1 | Receives table command from phone |
| 6 | TM1637 4-digit LED display | 1 | Shows destination table number |
| 7 | ISD1820 voice/playback module | 1 | Obstacle alert (buzzer) |
| 8 | 4×3 matrix membrane keypad | 1 | Passcode entry |
| 9 | 16×2 LCD with I²C backpack (PCF8574 @ 0x27) | 1 | Prompts & status |
| 10 | 1-channel 5 V relay module | 1 | Switches the solenoid lock |
| 11 | 12 V solenoid lock | 1 | Locks the delivery box |
| 12 | Li-ion cells / 9–12 V DC adapter | — | Power |
| 13 | Breadboard + jumper wires | — | Prototyping |
| 14 | Chassis (PVC-pipe base + box) | 1 | Robot body |

**Libraries:** `TM1637Display`, `SoftwareSerial` (UNO #1); `Keypad`, `LiquidCrystal_I2C`, `Wire`, `EEPROM` (UNO #2).

---

## Arduino #1 — Robot controller pin map

Source: [`firmware/robot_controller/robot_controller.ino`](../firmware/robot_controller/robot_controller.ino)

| Arduino pin | Connects to | Signal |
|-------------|-------------|--------|
| D2  | TM1637 **CLK** | Clock |
| D4  | TM1637 **DIO** | Data |
| D3  | ISD1820 **P-E** (PLAYBACK) | Buzzer trigger |
| D5  | L298N **ENA** | Motor A speed (PWM) |
| D6  | L298N **ENB** | Motor B speed (PWM) |
| D7  | L298N **IN1** | Motor A dir |
| D8  | L298N **IN2** | Motor A dir |
| D9  | L298N **IN3** | Motor B dir |
| D11 | L298N **IN4** | Motor B dir |
| D12 | HC-05 **TXD** | SoftwareSerial RX |
| D13 | HC-05 **RXD** | SoftwareSerial TX |
| A5  | HC-SR04 **TRIG** | Trigger |
| A4  | HC-SR04 **ECHO** | Echo |
| D0 (RX) / D1 (TX) | UNO #2 serial | Handshake (see below) |
| 5V / GND | Modules VCC / GND | Power rails |

> ⚠️ HC-05 logic is 3.3 V tolerant on TX but its **RXD needs a divider** (e.g. 1 kΩ/2 kΩ) from the Arduino's 5 V TX pin.

---

## Arduino #2 — Passcode box pin map

Source: [`firmware/passcode_box/passcode_box.ino`](../firmware/passcode_box/passcode_box.ino)

| Arduino pin | Connects to | Signal |
|-------------|-------------|--------|
| D10 | Keypad **Row 1** | Scan |
| D11 | Keypad **Row 2** | Scan |
| D12 | Keypad **Row 3** | Scan |
| D13 | Keypad **Row 4** | Scan |
| D7  | Keypad **Col 1** | Scan |
| D8  | Keypad **Col 2** | Scan |
| D9  | Keypad **Col 3** | Scan |
| D5  | Relay **IN** | Solenoid control |
| A4  | LCD **SDA** | I²C data |
| A5  | LCD **SCL** | I²C clock |
| D0 (RX) / D1 (TX) | UNO #1 serial | Handshake |
| 5V / GND | Keypad / LCD / relay VCC-GND | Power |
| 12 V rail | Relay COM → Solenoid + | Lock power (switched) |

Default passcode is **`1234`** (stored in EEPROM). Press **`#`** to change it, **`*`** to lock.

---

## Inter-Arduino serial link

The two boards coordinate over the UNO hardware UART (D0/D1). Cross-connect **TX↔RX, RX↔TX, and share GND**.

| Direction | Message | Meaning |
|-----------|---------|---------|
| UNO #1 → UNO #2 | `01` | Robot reached the table — show the PIN prompt |
| UNO #2 → UNO #1 | `doorclosed` | Food collected **or** locked out after 3 tries — robot may return |

> Because both sketches also use `Serial` for `Serial.begin(9600)` debug, share a common ground and disconnect D0/D1 while uploading sketches over USB.

---

## Power

- **Logic (5 V):** both Arduinos, sensors, keypad, LCD, relay coil.
- **Motor/solenoid (12 V):** L298N motor supply and the solenoid lock (switched by the relay).
- The dissertation found Li-ion packs hard to keep charged under load; a **regulated 9–12 V DC adapter** proved more reliable for bench testing.

---

## Known hardware caveats

These are carried over from the original build and are worth fixing:

1. **Pin 11 double-use on UNO #2.** In `passcode_box.ino`, `vcc = 11` is declared *and* D11 is used as keypad **Row 2**. Driving both is a conflict — remove the unused `vcc` pin or move the keypad row.
2. **Robot stability.** Added box weight makes left/right turns unreliable (~50 %). A lower centre of gravity, wider wheelbase, or higher-torque motors are recommended.
3. **HC-05 RX level.** Use a voltage divider on the module's RXD line (5 V → ~3.3 V).
4. **Arduino heat under long runs** — prefer a stable regulated supply; avoid back-feeding VIN and USB simultaneously.
