# Setting up the Arduino Nano

This project uses PlatformIO in Visual Studio Code and targets the P1 Arduino Nano with an ATmega328P. PlatformIO identifies this board as `nanoatmega328` ([board reference](https://docs.platformio.org/en/latest/boards/atmelavr/nanoatmega328.html)).

## 1. Install the tools

1. Install Visual Studio Code.
2. In VS Code, install the **PlatformIO IDE** extension.
3. Open this project folder (`Quallenlampe`) in VS Code. The `platformio.ini` file at the project root tells PlatformIO which board and library to use.
4. Allow PlatformIO to install its AVR platform and the Adafruit NeoPixel library on the first build.

## 2. Connect the Nano

Connect the Nano to the computer with a USB data cable. Some Nano clones use a different USB-serial chip and may require its driver. In VS Code, open **PlatformIO: Home** or the PlatformIO toolbar and confirm that the board's serial port appears.

For a Nano clone, the bootloader may differ. If upload fails with a programmer/baud error, try setting `upload_protocol = arduino` and `board_upload.speed = 57600` in the environment in `platformio.ini`; remove that override if it does not match your board.

## 3. Wire the controller and lamp

Wire with power disconnected. Use the pin assignment in the README:

| Nano pin | Connect to |
| --- | --- |
| D2 | Shaft SK6812 data input (both back-to-back strips share this data signal) |
| D3 | Head SK6812 data input |
| D5 | MOSFET module input for G4 PWM |
| D7 | KY-040 SW |
| D8 | KY-040 DT |
| D9 | KY-040 CLK |
| 5V | LED/controller supply, sized for the actual strip current |
| GND | Common ground for Nano, LED supply and MOSFET/12 V supply |

Power the 12 V G4 through the MOSFET module. Do not connect the G4 directly to a Nano pin. Connect LED strip grounds and Nano ground together. Check the strip's voltage requirement and current draw before powering it; do not assume the Nano or USB port can supply the LEDs. The present firmware expects SK6812 RGBW color order `GRBW` and 800 kHz signaling. Confirm the actual strip's ordering before final installation.

## 4. Build, upload and monitor

Run these commands in a terminal opened at the project folder. On the Ubuntu/WSL setup described in this guide, use the isolated PlatformIO installation so the older `/usr/bin/pio` package is not called:

```bash
PIO="$HOME/.platformio/penv/bin/pio"
"$PIO" --version
"$PIO" run
```

The first `run` downloads the AVR platform and project libraries declared in `platformio.ini`, then builds the firmware.

Connect the Nano over USB and list serial devices:

```bash
"$PIO" device list
```

Upload, allowing PlatformIO to detect the board's port:

```bash
"$PIO" run --target upload
```

If automatic detection does not find the Nano, replace `/dev/ttyUSB0` below with the port shown by `device list`:

```bash
"$PIO" run --target upload --upload-port /dev/ttyUSB0
```

Open the serial monitor at the configured 115200 baud rate:

```bash
"$PIO" device monitor --baud 115200
```

Exit the monitor with **Ctrl+C**. This baseline does not print serial messages, so the monitor will remain quiet unless diagnostics are added.

**PlatformIO IDE UI alternative:** In VS Code, use **PlatformIO: Build**, **PlatformIO: Upload**, or **PlatformIO: Serial Monitor** from the PlatformIO toolbar/command palette. The UI runs the same project configuration.

## 5. Current baseline behavior

- A short encoder press toggles the lamp on and off.
- Turning the encoder adjusts the shared brightness setting.
- Shaft pixels advance one by one; after reaching the top, the head LEDs and G4 fade up and down together.
- LED output is capped at about 50%; G4 output is capped at 100%. The G4 PWM output is zero while off.
- A long press is recognized in the input module; switching to another lighting mode is pending definition of another mode.

The RGBW pixels are driven through Adafruit NeoPixel. The README lists FastLED as the preferred candidate, but its RGBW support must be validated; this baseline avoids pretending the additional white LED die is an RGB channel. The specific strip revision, signal ordering, electrical power budget and physical setup still need hardware verification.
