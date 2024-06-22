# Setup Guide

End-to-end instructions to build, wire, flash and run the whole system.

1. [Firmware (Arduino)](#1-firmware-arduino)
2. [Firebase project](#2-firebase-project)
3. [Android apps](#3-android-apps)
4. [Bluetooth control app](#4-bluetooth-control-app)
5. [First delivery test](#5-first-delivery-test)

---

## 1. Firmware (Arduino)

**Tools:** [Arduino IDE](https://www.arduino.cc/en/software).

Install these libraries via **Tools → Manage Libraries**:

- UNO #1: `TM1637Display` (by Avishay Orpaz). `SoftwareSerial` ships with the IDE.
- UNO #2: `Keypad` (by Mark Stanley/Alexander Brevig), `LiquidCrystal I2C` (by Frank de Brabander). `Wire` and `EEPROM` ship with the IDE.

Steps:

1. Wire both boards per [`hardware.md`](hardware.md).
2. Open `firmware/robot_controller/robot_controller.ino`, select **Arduino UNO** + port, **Upload**.
3. Open `firmware/passcode_box/passcode_box.ino`, upload to the second board.
4. **Disconnect the D0/D1 serial link while uploading** (it shares the USB UART), then reconnect.

Default box passcode: **`1234`**.

---

## 2. Firebase project

Both apps share one Firebase project.

1. Create a project at <https://console.firebase.google.com>.
2. Add **two Android apps** with these package names:
   - User: `com.example.wavesoffoodorder`
   - Admin: `com.example.waveoffoodadminOrder`
3. Enable **Authentication** (Email/Password + Google), **Realtime Database**, and **Storage**.
4. Download each app's `google-services.json` and place it at:
   - `apps/user-app/app/google-services.json`
   - `apps/admin-app/app/google-services.json`
   - (Templates are provided as `google-services.json.example`.)

Suggested Realtime Database structure:

```
/menu/<itemId>           name, price, description, imageUrl, ingredients
/OrderDetails/<orderId>  userId, items, quantities, instructions, status, PIN
/CompletedOrders/<id>    orderId, userId, total, timestamp, deliveryStatus
/user/<uid>              name, email, address, orderHistory
```

---

## 3. Android apps

**Tools:** [Android Studio](https://developer.android.com/studio) (JDK 17, Gradle 8.x).

**User app — Gemini key:** add your key to `apps/user-app/local.properties` (this file is git-ignored):

```properties
GEMINI_API_KEY=your_gemini_api_key_here
```

Get a key from <https://aistudio.google.com/app/apikey>. It is injected as `BuildConfig.GEMINI_API_KEY` at build time.

Then for each app: **File → Open** the folder → let Gradle sync → **Run** on a device/emulator.

---

## 4. Bluetooth control app

The robot is driven from a phone app built in [MIT App Inventor](https://appinventor.mit.edu/). It:

1. Enables Bluetooth and lists paired devices.
2. Connects to the robot's **HC-05**.
3. Sends a single character **`1`–`6`** for the target table.

Pair the HC-05 (default PIN `1234`/`0000`) with the phone first. See the flow in [`flowcharts.md`](flowcharts.md#1-wireless-control-bluetooth).

---

## 5. First delivery test

1. Place an order in the **User app** → a 4-digit PIN appears in **History**.
2. Open the **Admin app** → the order + PIN show under **Pending Orders**.
3. Load food into the box, set the PIN on UNO #2 (`#` to change, `*` to lock).
4. In the Bluetooth app, pick the table → robot drives there, stopping for obstacles.
5. Enter the PIN at the table → box unlocks → press `*` → robot returns to the kitchen.
