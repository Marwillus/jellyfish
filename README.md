# Quallenlampe

Firmware for a custom jellyfish lamp. The current prototype (P1) uses an Arduino Nano to control SK6812 RGBW column and head LEDs, a PWM dimmed G4 lamp, and a rotary encoder. A later P2 may move to an ESP32-S3.

## Documentation

| Guide | Contents |
| --- | --- |
| [Hardware](docs/hardware.md) | P1 hardware, wiring, pin map, power, and P2 target |
| [Architecture](docs/architecture.md) | Software layout, module responsibilities, development rules, and open items |
| [Lighting modes](docs/modes.md) | Lifecycle, Mode 1 and Mode 2 sequences, and TBD Mode 3 |
| [Arduino setup](docs/arduino-setup.md) | PlatformIO setup, build, upload, and monitor instructions |

## Instructions for coding agents

- Read the relevant guides in `docs/` before changing hardware, behavior, or build setup.
- Treat documented decisions as the project baseline. Ask before making assumptions where a requirement is marked TBD.
- Keep P1 and P2 requirements distinct. Keep pin assignments, LED counts, timing, and brightness limits centralized in `src/config.h`.
- Keep updates non-blocking and based on `millis()`. Preserve the separation between input, controller, lighting, and hardware modules.
- Preserve every existing lighting effect during refactors and mode work. Remove an effect only when the user explicitly asks for its removal.
- Update the relevant guide when an agreed project decision changes.
