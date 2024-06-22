# Admin App — *WaveOfFoodAdmin*

The kitchen-facing Android app: manage the menu, watch incoming orders, record prep videos, and dispatch.

- **Package:** `com.example.waveoffoodadminOrder`
- **Stack:** Kotlin · Views + Jetpack Compose · CameraX (video) · Firebase (Auth/DB/Storage)

## Features

| Screen | What it does |
|--------|--------------|
| Login / Sign-up | Staff authentication (Firebase Auth) |
| Pending Orders | Incoming orders with their **4-digit PIN** for the delivery box |
| Order Details | Line items, quantities, special instructions |
| Add Item | Add menu items: name, price, image upload, description, ingredients |
| All Items | Review / edit / update the menu |
| Camera Preview | Record the food-prep video, upload to Firebase for the customer |
| Out For Delivery | Track dispatched orders |

## Project structure

```
app/src/main/java/com/example/waveoffoodadminOrder/
├── *Activity.kt           Main, Login, SignUp, AddItem, AllItem, PendingOrder,
│                          OrderDetails, OutForDelivery, AdminProfile, Splash…
├── CameraPreview.kt       CameraX capture (Compose)
├── MainViewModel.kt       Shared state
├── adapter/               PendingOrder, OrderDetails, Menu, Delivery
├── model/                 AllMenu, OrderDetails, UserModel
└── ui/theme/              Compose theme (Color, Theme, Type)
```

## Configure before building

**Firebase** — place your `google-services.json` in `app/` (template: `app/google-services.json.example`). Use the **same Firebase project** as the user app so orders sync.

## Run

Open this folder in Android Studio → Gradle sync → **Run** on a device with a camera (for the prep-video feature).
