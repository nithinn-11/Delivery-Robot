# Process Flowcharts

All flowcharts render natively on GitHub (Mermaid). They mirror the logic in the firmware and the flow described in the dissertation.

---

## 1. Wireless control (Bluetooth)

How the kitchen team drives the robot from the MIT App Inventor app.

```mermaid
flowchart TD
    S([Start]) --> BT{Bluetooth<br/>enabled?}
    BT -- No --> EN[Turn on Bluetooth<br/>on phone] --> BT
    BT -- Yes --> SD[Tap 'Show Devices']
    SD --> LIST[App lists paired devices]
    LIST --> CON[Connect to robot HC-05]
    CON --> OK{Connected?}
    OK -- No --> LIST
    OK -- Yes --> TBL[Select table 1–6]
    TBL --> SEND["Send table digit '1'–'6'<br/>over serial to UNO #1"]
    SEND --> E([Robot starts route])
```

---

## 2. Obstacle-detection unit (UNO #1)

The HC-SR04 loop that keeps the robot from colliding while it travels.

```mermaid
flowchart TD
    S([Moving toward table]) --> R[Read HC-SR04 distance]
    R --> C{Distance &lt; 20 cm?}
    C -- No --> M[Keep moving forward<br/>count elapsed time]
    M --> T{Travel time<br/>reached?}
    T -- No --> R
    T -- Yes --> ST([Stop at table])
    C -- Yes --> H[Stop motors]
    H --> BZ[Sound ISD1820 buzzer]
    BZ --> R2[Re-read distance]
    R2 --> C2{Path clear?}
    C2 -- No --> BZ
    C2 -- Yes --> RS[Resume &amp; restore<br/>remaining travel time]
    RS --> R
```

---

## 3. Passcode-protected box (UNO #2)

Admin unlock, PIN change, delivery unlock and the 3-attempt lockout.

```mermaid
flowchart TD
    S([Power on]) --> AP[LCD: 'Admin Password']
    AP --> IN[Chef enters 4-digit passcode]
    IN --> HASH{'#' pressed?}
    HASH -- Yes --> CH[Change-password routine<br/>current → new → save to EEPROM] --> AP
    HASH -- No --> V{Passcode correct?}
    V -- No --> WR[LCD: 'Wrong Password'] --> AP
    V -- Yes --> UL[Relay ON → unlock,<br/>load food]
    UL --> LK[Press '*' to lock<br/>LCD: 'Ready to Go']
    LK --> WAIT[Wait for '01' from UNO #1<br/>robot reached table]
    WAIT --> CP[LCD: 'Enter Password']
    CP --> CIN[Customer enters PIN]
    CIN --> CV{PIN correct?}
    CV -- Yes --> COPEN[Unlock, customer takes food]
    COPEN --> CLOSE[Press '*' to close] --> DONE
    CV -- No --> ATT{3rd wrong<br/>attempt?}
    ATT -- No --> CP
    ATT -- Yes --> ABORT[Keep box locked]
    ABORT --> DONE["Send 'doorclosed' → UNO #1"]
    DONE --> RET([Robot returns to kitchen])
```

---

## 4. Complete implementation (end-to-end)

The full Smart Restaurant Service, from tap to return.

```mermaid
flowchart TD
    A([Customer opens User App]) --> B[Select items → cart → place order]
    B --> C[Firebase generates unique 4-digit PIN]
    C --> D[PIN pushed to User App &amp; Admin App]
    D --> E[Chef views order in Admin App]
    E --> F[Record prep video → upload to Firebase]
    F --> G[Dispatch: load food, set PIN on box, lock '*']
    G --> H[Open Bluetooth app → pick table]
    H --> I[Robot navigates toward table]
    I --> J{Obstacle within 20 cm?}
    J -- Yes --> K[Stop + buzzer] --> J
    J -- No --> L[Arrive at table → prompt PIN]
    L --> M{PIN correct?}
    M -- Yes --> N[Box unlocks → food collected → press '*']
    M -- "No, 3 tries" --> O[Box stays locked]
    N --> P([Robot returns to kitchen])
    O --> P
```

---

### Serial handshake between the two Arduinos

```mermaid
sequenceDiagram
    participant R as UNO #1 (Robot)
    participant B as UNO #2 (Box)
    R->>B: "01"  (reached table, show PIN prompt)
    Note over B: Customer enters PIN<br/>(≤ 3 attempts)
    B->>R: "doorclosed"  (collected OR locked out)
    Note over R: Robot drives back to kitchen
```
