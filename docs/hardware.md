# Hardware

## Targets

| Phase | Controller |
| --- | --- |
| P1 | Arduino Nano, ATmega328P |
| P2 | ESP32-S3-DevKitC-1-N16R8, ESP32-S3-WROOM-1 |

P1 decisions should keep the application logic portable so the later P2 migration does not require rewriting it.

## Lights

The addressable strips are SK6812 RGBW. In project documentation, **CL** means column LEDs, **HLED** means the head LED strip, **GL** means the G4 lamp, and **HL** means HLED and GL together.

| Light | Hardware | P1 connection |
| --- | --- | --- |
| CL | Two strips mounted back-to-back, 40 LEDs total | Shared data channel |
| HLED | One strip, 20 LEDs | Independent data channel |
| GL | 12 V G4 LED lamp with MOSFET module | PWM dimming |

The firmware currently configures SK6812 output as `GRBW` at 800 kHz. Confirm the actual strip ordering before final installation. RGB and the dedicated white channel must remain independently controllable.

## P1 pin map

| Nano pin | Connection | Function |
| --- | --- | --- |
| D2 | CL data | SK6812 data for both back-to-back strips |
| D3 | HLED data | SK6812 data |
| D5 | MOSFET module input | GL PWM; selected because D5 supports hardware PWM on the classic ATmega328P Nano |
| D7 | KY-040 SW | Encoder push button |
| D8 | KY-040 DT | Encoder data |
| D9 | KY-040 CLK | Encoder clock |

P1 has one physical input device: the KY-040 rotary encoder and its integrated push button. There is no separate touch switch.

## Power and wiring

- Main supply: 12 V DC.
- A 12 V to 5 V buck converter rated up to 5 A supplies the Nano and LED strips.
- The 12 V supply powers the GL through the MOSFET module. Never connect the GL directly to a Nano pin.
- Connect Nano, strip, and MOSFET grounds together.
- Size and validate the supply against the actual LED count and current draw. Do not assume the Nano or USB port can power the strips.

## P2 direction

P2 may introduce separate data channels for the two CL strips, a capacitive metal plate in place of the P1 input solution, and a different controller. Re-evaluate the LED library and PWM/timing behavior on the ESP32-S3 while preserving the application-level behavior where possible.
