# 🤖 Mobile Ordering & Robotic Delivery System for Restaurants

> A contactless "smart restaurant" platform: customers order from a mobile app, the kitchen prepares and dispatches the food, and an **autonomous delivery robot** carries it to the table inside a **passcode-protected box** — no waiter required.

<p align="center">
  <img src="docs/diagrams/system-architecture.svg" alt="System architecture" width="900">
</p>

This repository is the engineering framework for the M.Tech dissertation *"Mobile Ordering and Robotic Delivery System in a Restaurant"* (Dept. of ECE, MNIT Jaipur). It brings together the **firmware**, the two **Android applications**, the **hardware/circuit design**, and the **documentation** into one clean, reproducible project.

---

## ✨ What it does

| Subsystem | Role |
|-----------|------|
| 📱 **User App** (Kotlin/Android) | Browse menu, search, cart, place orders, AI food chatbot, order history with a secure 4-digit PIN, watch the food-prep video. |
| 🧑‍🍳 **Admin App** (Kotlin/Android) | Kitchen dashboard: view pending orders + PINs, add/edit menu, record & upload prep video, dispatch orders. |
| ☁️ **Firebase** | Realtime Database + Auth + Storage — the shared backbone syncing orders, menu, users and media between the two apps. |
| 🚗 **Robot — Arduino #1** | Navigation: Bluetooth commands, DC motors via L298N, HC-SR04 obstacle avoidance, TM1637 table display, buzzer. |
| 🔐 **Robot — Arduino #2** | Passcode box: 4×3 keypad + 16×2 LCD, relay-driven solenoid lock, serial handshake with Arduino #1. |

---

## 🗂 Repository layout

```
Delivery-Robot/
├── README.md                     ← you are here
├── docs/                         ← architecture, hardware, flowcharts, wiring
│   ├── hardware.md               ← bill of materials + full pin maps
│   ├── flowcharts.md             ← all process flowcharts (Mermaid)
│   ├── setup.md                  ← build, wire & flash instructions
│   └── diagrams/                 ← SVG circuit & architecture diagrams
├── firmware/                     ← Arduino sketches
│   ├── robot_controller/         ← UNO #1 — navigation & obstacle avoidance
│   └── passcode_box/             ← UNO #2 — keypad, LCD, solenoid lock
├── apps/
│   ├── user-app/                 ← customer Android app (WaveOfFood)
│   └── admin-app/                ← kitchen Android app (WaveOfFoodAdmin)
└── hardware/                     ← BOM & wiring reference
```

---

## 🔩 Hardware at a glance

Arduino UNO ×2 · L298N motor driver · HC-SR04 ultrasonic · HC-05 Bluetooth · TM1637 display · ISD1820 playback · 4×3 keypad · 16×2 I²C LCD · 1-channel relay · 12 V solenoid lock · geared DC motors + wheels · Li-ion / DC power.

**Full component list, ratings and pin-by-pin wiring → [`docs/hardware.md`](docs/hardware.md).**

### Circuit diagrams

| Robot controller (UNO #1) | Passcode box (UNO #2) |
|---|---|
| [![robot](docs/diagrams/robot-controller-circuit.svg)](docs/diagrams/robot-controller-circuit.svg) | [![box](docs/diagrams/passcode-box-circuit.svg)](docs/diagrams/passcode-box-circuit.svg) |

---

## 🔄 How an order flows

```mermaid
flowchart LR
    A["📱 Customer<br/>places order"] --> B["☁️ Firebase<br/>generates 4-digit PIN"]
    B --> C["🧑‍🍳 Admin app<br/>shows order + PIN"]
    C --> D["Chef cooks,<br/>records video,<br/>loads box, sets PIN"]
    D --> E["📲 Bluetooth app<br/>selects table 1–6"]
    E --> F["🚗 Robot drives<br/>to table<br/>(avoids obstacles)"]
    F --> G{"Customer enters<br/>PIN at table"}
    G -- correct --> H["🔓 Box unlocks,<br/>food collected"]
    G -- "3 wrong tries" --> I["🔒 Box stays locked"]
    H --> J["↩️ Robot returns<br/>to kitchen"]
    I --> J
```

More detailed per-module flowcharts (navigation, obstacle handling, passcode logic, full implementation) are in **[`docs/flowcharts.md`](docs/flowcharts.md)**.

---

## 🚀 Getting started

1. **Firmware** — open each sketch in the Arduino IDE, install the required libraries, wire per [`docs/hardware.md`](docs/hardware.md), and flash. See [`firmware/README.md`](firmware/README.md).
2. **Apps** — open `apps/user-app` and `apps/admin-app` in Android Studio, add your own `google-services.json` and API key. See [`apps/README.md`](apps/README.md).
3. **Full walkthrough** — [`docs/setup.md`](docs/setup.md).

---

## ⚠️ Security note

The original project committed a live **Gemini API key** and Firebase **`google-services.json`** files. Those have been **removed** from this framework:

- The Gemini key is now injected at build time from `local.properties` as `BuildConfig.GEMINI_API_KEY` (never hard-coded).
- `google-services.json` is git-ignored; sanitized `google-services.json.example` templates are provided.

**If those keys were ever pushed publicly, rotate them** (regenerate the Gemini key in Google AI Studio and the Firebase Android API key in the Google Cloud console).

---

## 📊 Known limitations (from the dissertation)

- Robot **stability**: added box weight reduces reliability of left/right turns (tables 4–6 harder to reach).
- **Chatbot accuracy** ≈ 60 % on edge questions; a restaurant-specific model is proposed as future work.
- Arduino **heat / power** issues under long runs — a regulated DC adapter is recommended over batteries.

---

## 📜 License

Released under the [MIT License](LICENSE). Academic work by **Bezawada Nithin** (2022PEB5145), supervised by **Mr. Rakesh Bairathi**, MNIT Jaipur, 2024.
