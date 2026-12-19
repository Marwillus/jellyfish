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
- `LampController` owns the lamp sequence and coordinates input, lighting, and GL output.
- `Effects` advances animation and mode state without blocking.
- `LedManager` renders RGBW output to CL and HLED.
- `G4Controller` controls GL through the MOSFET PWM output.

## Current interaction

- A short encoder press starts or stops the Mode 1 sequence. On stop, HL fades to zero immediately; the CL droplet start is timed relative to the end of that fade.
- Encoder rotation adjusts the shared brightness setting.
- Mode 1 is defined in [Lighting Modes](modes.md). Mode 2 and Mode 3, and the gesture for selecting modes, are TBD.
- The long-press threshold is configured in `src/config.h`; mode selection has not yet been assigned to it.

## Development rules

1. Keep the main loop non-blocking; use `millis()` for timing and animation.
2. Keep hardware access, input handling, controller logic, and lighting effects in their respective modules.
3. Keep hardware-specific details behind module interfaces so the application can move to P2.
4. Put pin numbers, LED counts, timing, and brightness limits in `src/config.h` instead of scattering constants through the code.
5. Prefer straightforward code and data structures over unnecessary abstractions.
6. Implement and validate one functional change at a time.
7. Keep P1 implementation separate from P2 plans.

## Open items

- Define Mode 2 and Mode 3 sequences and their selection behavior.
- Validate RGBW library support and output behavior on both controller targets.
- Confirm the actual strip revision, signal ordering, and power requirements.
- Define the P2 capacitive touch implementation.
