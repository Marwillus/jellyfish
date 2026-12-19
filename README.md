# Jellyfish Controller — Project Baseline

**Document:** Project Handover / Agent Entry Point  
**Version:** 0.1  
**Status:** Initial Hardware & Architecture Baseline  
**Target:** Arduino Nano (P1), ESP32-S3 (P2)

---

## 1. Project Overview

This project aims to build a custom LED lamp controlled by a microcontroller.

Development is divided into two phases:

- **P1 — Prototype:** Functional prototype using an Arduino Nano.
- **P2 — Finalization:** Final hardware using an ESP32-S3, additional LED control capabilities and an improved capacitive touch interface.

The software architecture should be modular, readable and maintainable. P1 implementation decisions should avoid unnecessary dependencies on the Arduino Nano platform to simplify the transition to P2.

**Primary development principle:**

Prefer simple, understandable and modular code over complex abstractions or premature optimization.

## 2. Hardware Baseline

### 2.1 Controller

| Phase | Hardware                                    |
| ----- | ------------------------------------------- |
| P1    | Arduino Nano (ATmega328P)                   |
| P2    | ESP32-S3-DevKitC-1-N16R8 (ESP32-S3-WROOM-1) |

### 2.2 LED Configuration

All addressable LED strips use SK6812 RGBW LEDs.

| LED Channel |     Quantity |        LEDs | P1 Configuration         |
| ----------- | -----------: | ----------: | ------------------------ |
| Shaft       |     2 strips |    40 total | Shared data channel      |
| Head        |      1 strip |    20 total | Independent data channel |
| **Total**   | **3 strips** | **60 LEDs** | **2 logical channels**   |

The two shaft strips are mounted back-to-back and must display identical effects.

P1 uses one shared data signal for both shaft strips.

P2 may introduce separate data channels for the two shaft strips.

RGB and the dedicated white channel must be independently controllable.

### 2.3 Main Light

- 12 V G4 LED lamp.
- Controlled through a MOSFET module.
- PWM dimming required.
- Independent brightness control.

The physical socket type is not relevant to the software architecture.

### 2.4 Input Devices

| Component             | P1     | P2                              |
| --------------------- | ------ | ------------------------------- |
| Rotary encoder        | KY-040 | TBD                             |
| Encoder push button   | Yes    | Yes                             |
| Separate touch switch | No     | Optional capacitive metal plate |

**Important:** P1 has only one physical input device: the rotary encoder.

The encoder's integrated push button provides all required user interaction.

There is no separate touch switch in P1.

### 2.5 Power Supply

- Main supply: 12 V DC.
- DC-DC buck converter: 12 V to 5 V, rated up to 5 A.
- 12 V powers the G4 lamp.
- 5 V powers the controller and LED strips.

Power consumption and wiring must be validated against the actual LED configuration.

All components must share a common ground.

## 3. P1 Pin Assignment

| Arduino Nano Pin | Component       | Function            |
| ---------------- | --------------- | ------------------- |
| D2               | Shaft LED strip | SK6812 data         |
| D3               | Head LED strip  | SK6812 data         |
| D5               | G4 MOSFET       | PWM output          |
| D7               | KY-040 SW       | Encoder push button |
| D8               | KY-040 DT       | Encoder data        |
| D9               | KY-040 CLK      | Encoder clock       |

**Hardware note:** D5 is selected for the G4 MOSFET because it supports hardware PWM on the classic ATmega328P Arduino Nano. D4, initially considered, does not support hardware PWM.

Encoder pins should use appropriate input configuration and debouncing.

## 4. Software Stack

| Area         | Technology                                         |
| ------------ | -------------------------------------------------- |
| Language     | Arduino C++                                        |
| IDE          | Visual Studio Code                                 |
| Build system | PlatformIO                                         |
| LED control  | Adafruit NeoPixel for P1 RGBW output; abstraction allows later evaluation |
| LED type     | SK6812 RGBW                                        |
| Timing       | Non-blocking `millis()`-based scheduling           |

### 4.1 LED Library

FastLED was initially preferred, but the P1 baseline uses Adafruit NeoPixel because native RGBW compatibility must be validated for both target platforms:

- Arduino Nano / ATmega328P.
- ESP32-S3.

Do not assume that RGBW functionality available on ESP32 is automatically supported on the classic Nano.

The LED manager provides an abstraction so the application logic remains independent of the output library. Re-evaluate FastLED during validation, especially for ESP32-S3.

## 5. Software Architecture

The architecture should separate hardware access, input handling, application logic and lighting effects.

Proposed structure:

```text
lamp-controller/
├── platformio.ini
├── README.md
└── src/
    ├── main.cpp
    ├── config.h
    │
    ├── input/
    │   ├── InputManager.h
    │   └── InputManager.cpp
    │
    ├── lighting/
    │   ├── LedManager.h
    │   ├── LedManager.cpp
    │   ├── Effects.h
    │   └── Effects.cpp
    │
    ├── hardware/
    │   ├── G4Controller.h
    │   └── G4Controller.cpp
    │
    └── controller/
        ├── LampController.h
        └── LampController.cpp
```

### Module Responsibilities

**main.cpp**

- Initialize all modules.
- Execute the main application loop.
- Coordinate non-blocking updates.

**config.h**

- Central hardware configuration.
- Pin assignments.
- LED counts.
- Brightness limits.
- Timing constants.

**InputManager**

- Read rotary encoder input.
- Detect short and long button presses.
- Handle input debouncing.
- Expose input events to the application.

**LampController**

- Own the overall lamp state.
- Process user input events.
- Coordinate lighting modes and brightness.
- Control the G4 lamp.

**LedManager**

- Manage logical LED channels.
- Handle RGBW color values.
- Apply brightness.
- Update the physical LED strips.

**Effects**

- Implement individual lighting effects.
- Operate on LED buffers.
- Remain independent of physical pin assignments.

**G4Controller**

- Control the 12 V G4 lamp through the MOSFET.
- Handle PWM brightness.
- Provide simple on/off and brightness methods.

## 6. P1 User Interaction Requirements

The KY-040 encoder is the only user input device in P1.

### 6.1 Short Press

**Action:** Toggle the lamp on/off.

Expected behavior:

- A short encoder press switches the lamp between ON and OFF.
- The application should retain its selected lighting mode when switching off and on, unless later requirements specify otherwise.

### 6.2 Long Press

**Action:** Switch between lighting modes.

Expected behavior:

- A long encoder press changes the active lighting mode.
- Mode switching must not block the main application loop.
- Short and long presses must be reliably distinguished.

The exact press duration threshold is TBD.

### 6.3 Initial Lighting Behavior

For the initial lighting mode, pixels jump along the shaft and reach the highest point. The head LED and G4 then brighten, with the LED brightness capped at 50%. The head LED and G4 follow the same behavior and timing, with their respective colors.

The encoder rotation adjusts brightness. The maximum LED brightness is 50%; the G4 may reach 100%. When the lamp is OFF, G4 brightness is 0%.

### 6.3 Encoder Rotation

**Action:** Adjust light brightness.

Rotating the encoder dims or brightens the light. The exact adjustment step and whether this controls all channels together or separately can be refined during implementation.

## 7. Software Development Principles

The following principles apply throughout P1 and P2.

1. **Non-blocking execution**
   - Avoid `delay()` and blocking loops.
   - Use `millis()` for timing and animation scheduling.

2. **Modular architecture**
   - Every module has one clearly defined responsibility.
   - Avoid unnecessary coupling between modules.

3. **Hardware abstraction**
   - Application logic should not depend directly on GPIO assignments.
   - Hardware-specific implementation details should remain encapsulated.

4. **Centralized configuration**
   - Avoid scattered pin numbers, LED counts and magic values.

5. **Readable C++**
   - Prefer straightforward functions and simple data structures.
   - Avoid unnecessary inheritance, templates and complex design patterns.

6. **Extensibility**
   - P2 must be able to introduce additional LED channels and a different controller without rewriting the application logic.

7. **Consistent interfaces**
   - Modules should communicate through clearly defined methods and events.

8. **Incremental development**
   - Implement and test one functional module at a time.
   - Avoid implementing the entire application in one step.

## 8. P2 Roadmap

P2 is intended to introduce the following improvements:

- Migrate from Arduino Nano to ESP32-S3.
- Introduce two independent shaft LED channels if required.
- Replace the P1 input solution with a capacitive metal plate.
- Re-evaluate the encoder hardware and pin configuration.
- Validate and optimize RGBW LED output for ESP32-S3.
- Review PWM and hardware-specific timing.
- Preserve the existing application logic wherever possible.

P2 requirements are not part of the initial P1 implementation.

## 9. Open Questions / TBD

The following decisions remain open:

| Topic                                  | Status         |
| -------------------------------------- | -------------- |
| Exact initial lighting effect details  | TBD            |
| Encoder long-press threshold           | TBD            |
| RGBW FastLED compatibility on Nano     | Must validate  |
| RGBW FastLED compatibility on ESP32-S3 | Must validate  |
| P2 capacitive touch implementation     | TBD            |
| Exact LED strip power requirements     | Must calculate |

## 10. Instructions for Coding Agents

Before implementing new functionality:

1. Read this README completely.
2. Respect the established hardware baseline and pin assignments.
3. Do not invent or silently introduce new requirements.
4. Keep P1 and P2 concerns separate.
5. Prefer small, independently testable implementation steps.
6. Explain non-trivial C++ concepts when introducing them.
7. Update this document when an agreed baseline decision changes.
8. Clearly identify hardware limitations before implementing workarounds.

**The README is the initial source of truth for the project's hardware configuration, architecture and agreed requirements.**

When requirements are marked TBD, ask for clarification instead of making assumptions.
