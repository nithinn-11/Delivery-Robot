# User App — *WaveOfFood*

The customer-facing Android app: browse, order, chat, and pick up from the robot.

- **Package:** `com.example.wavesoffoodorder`
- **Stack:** Kotlin · XML layouts + Fragments · Firebase (Auth/DB/Storage) · Gemini · Media3 (video)

## Features

| Screen | What it does |
|--------|--------------|
| Splash / Intro | Branding + resource load, transitions to login |
| Login / Sign-up | Email/password or Google sign-in (Firebase Auth) |
| Home | Offer banners, popular items, **View Menu**, **Chat** |
| Search | Live search across the menu, add-to-cart |
| Cart | Review/modify quantities → **Proceed** to checkout |
| History | Past orders + the unique **4-digit PIN** for robot pickup, plus **watch prep video** |
| AI Chatbot | Gemini-powered "waiter" answering food/health queries only |

## Project structure

```
app/src/main/java/com/example/wavesoffoodorder/
├── *Activity.kt           Main, Login, Sign, Details, PayOut, ChooseLocation, Splash…
├── Adapter/               Menu, Cart, Popular, RecentBuy, BuyAgain, Notification
├── Fragment/              Home, Search, Cart, History, Profile, ChatInterface…
└── Model/                 MenuItem, CartItems, OrderDetails, UserModel
```

## Configure before building

1. **Gemini key** — add to `local.properties` (git-ignored):
   ```properties
   GEMINI_API_KEY=your_gemini_api_key_here
   ```
   It is injected as `BuildConfig.GEMINI_API_KEY` (see `app/build.gradle.kts`). Used in `Fragment/ChatInterfaceFragment.kt`.
2. **Firebase** — place your `google-services.json` in `app/` (template: `app/google-services.json.example`).

> ⚠️ The original source hard-coded a live Gemini key here — it has been removed. If it was ever pushed, rotate it.

## Run

Open this folder in Android Studio → Gradle sync → **Run**.
