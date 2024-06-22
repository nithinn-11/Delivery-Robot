# Android Applications

Two native Android apps (Kotlin) share a single Firebase backend.

| App | Package | Users | UI |
|-----|---------|-------|----|
| [`user-app/`](user-app) — *WaveOfFood* | `com.example.wavesoffoodorder` | Customers | XML views + Fragments |
| [`admin-app/`](admin-app) — *WaveOfFoodAdmin* | `com.example.waveoffoodadminOrder` | Kitchen staff | Views + Jetpack Compose / CameraX |

```mermaid
flowchart LR
    U[User App] -- order + PIN --> FB[(Firebase)]
    FB -- pending orders --> AD[Admin App]
    AD -- menu + video --> FB
    FB -- watch video --> U
```

## Prerequisites

- Android Studio (latest), JDK 17, Gradle 8.x
- A Firebase project with **Auth + Realtime Database + Storage** ([setup](../docs/setup.md#2-firebase-project))
- Each app needs its own `google-services.json` in `app/` (templates: `google-services.json.example`)
- User app additionally needs a **Gemini API key** in `local.properties`

## Configuration & secrets

Neither real `google-services.json` nor the Gemini key are committed. Before building:

```properties
# apps/user-app/local.properties
GEMINI_API_KEY=your_gemini_api_key_here
```

Then drop your `google-services.json` into each app's `app/` folder. Full steps in [`../docs/setup.md`](../docs/setup.md#3-android-apps).

See each app's own README for its screens and structure.
