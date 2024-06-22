# Hardware

- **[`bom.csv`](bom.csv)** — bill of materials (machine-readable).
- **Full wiring, pin maps and caveats:** [`../docs/hardware.md`](../docs/hardware.md).
- **Circuit diagrams:** [`../docs/diagrams/robot-controller-circuit.svg`](../docs/diagrams/robot-controller-circuit.svg) · [`../docs/diagrams/passcode-box-circuit.svg`](../docs/diagrams/passcode-box-circuit.svg)

## Two-controller design

The robot deliberately uses **two Arduino UNOs** rather than one, to split the workload and stay within the UNO's I/O budget:

- **UNO #1 — Navigation:** Bluetooth, motors, ultrasonic, display, buzzer.
- **UNO #2 — Passcode box:** keypad, LCD, relay, solenoid lock.

They exchange two short serial messages (`01`, `doorclosed`) to hand off between "arrived at table" and "return to kitchen". See [the serial link section](../docs/hardware.md#inter-arduino-serial-link).
