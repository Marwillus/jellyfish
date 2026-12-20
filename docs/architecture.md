# Software Architecture

## Stack

| Area | P1 choice |
| --- | --- |
| Language | Arduino C++ |
| IDE | Visual Studio Code |
| Build system | PlatformIO |
| LED library | Adafruit NeoPixel |
| LED type | SK6812 RGBW |
| Timing | Non-blocking `millis()` scheduling |

FastLED was initially considered. P1 uses Adafruit NeoPixel for RGBW output; validate any library replacement on both the Nano and ESP32-S3 rather than assuming RGBW behavior transfers between platforms.

## Source layout

```text
src/
├── main.cpp
├── config.h
├── controller/
│   ├── LampController.h
│   └── LampController.cpp
├── hardware/
│   ├── G4Controller.h
│   └── G4Controller.cpp
├── input/
│   ├── InputManager.h
│   └── InputManager.cpp
└── lighting/
    ├── Effects.h
    ├── Effects.cpp
    ├── LedManager.h
    └── LedManager.cpp
```

## Responsibilities

- `main.cpp` initializes the controller and calls its update loop.
- `config.h` centralizes pin assignments, LED counts, brightness limits, and timing/animation settings.
- `InputManager` reads and debounces the rotary encoder and reports input events.
- `LampController` owns lamp input and brightness, then coordinates lighting and GL output.
- `Effects` advances the four lifecycle states `PoweringOn`, `On`, `PoweringOff`, and `Off` without blocking. Mode 1 supplies the sequence behavior for those states.
- `LedManager` renders RGBW output to CL and HLED.
- `G4Controller` controls GL through the MOSFET PWM output.

## Current interaction

- A short encoder press starts or stops the Mode 1 sequence. On stop, HL fades to zero immediately; the CL droplet start is timed relative to the end of that fade.
- Encoder rotation adjusts the shared brightness setting.
- Encoder brightness changes in `BRIGHTNESS_STEP` increments.
- Brightness presets are brightness values used while `On`. The current off-state hold gesture selects a value before starting `PoweringOn`.
- Animated pixels use `Config::ANIMATION_COLOR` by default. `Effects` has separate power-on, on-state, and power-off colors that a mode sequence can override.
- Modes 1 and 2 are defined in [Lighting Modes](modes.md). `Config::ACTIVE_MODE` sets the startup mode. A long button hold in any active lifecycle state switches between them. Mode 3 is TBD.
- A button hold while Off previews and selects global brightness.

## Development rules

1. Keep the main loop non-blocking; use `millis()` for timing and animation.
2. Keep hardware access, input handling, controller logic, and lighting effects in their respective modules.
3. Keep hardware-specific details behind module interfaces so the application can move to P2.
4. Put hardware values and the small set of useful sequence tuning controls in `src/config.h`. Keep detailed animation constants beside the effect implementation.
5. Prefer straightforward code and data structures over unnecessary abstractions.
6. Implement and validate one functional change at a time.
7. Keep P1 implementation separate from P2 plans.

## Open items

- Define Mode 3 and its sequence behavior.
- Validate RGBW library support and output behavior on both controller targets.
- Confirm the actual strip revision, signal ordering, and power requirements.
- Define the P2 capacitive touch implementation.
