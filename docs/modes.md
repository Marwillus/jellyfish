# Lighting Modes

## Light names

- **CL**: column LEDs
- **HLED**: head LED strip
- **GL**: G4 lamp
- **HL**: HLED and GL together

The lamp moves through `PoweringOn`, `On`, `PoweringOff`, and `Off`. Each mode can provide its own sequence for these states. Brightness presets are values selected for the `On` state. Animated pixels share the RGBW `ANIMATION_COLOR` default, with separate overrides available for the power-on, on-state, and power-off sequences.

## Lifecycle and mode sequences

The lifecycle decides which phase the lamp is in. The selected mode supplies the animation for each active phase. Mode 1 is defined below. Mode 2 reuses its power sequences, adds an aurora during `On`, and runs GL at one-eighth output. Mode 3 remains TBD. `ACTIVE_MODE` in `src/config.h` sets the startup mode. A long button hold toggles between Mode 1 and Mode 2 whenever the lamp is active. HL and GL fade down during the first half of `MODE_CHANGE_FADE_TIME_MS`; the CL clears pixel-by-pixel from bottom to head without dimming. The mode switches when all lights are off, then HL and GL fade up while the new CL effect reveals from head to bottom during the second half.

```mermaid
flowchart LR
  Off -->|short click| PoweringOn
  Off -->|hold button| Preview[Brightness preview]
  Preview -->|release early and store level| PoweringOn
  Preview -->|reaches 100 percent| PoweringOn
  PoweringOn -->|selected mode sequence finishes| On
  PoweringOn -->|OFF trigger| PoweringOff
  On -->|brightness preset applies here| On
  PoweringOn -->|long hold toggles mode| PoweringOn
  On -->|long hold toggles mode| On
  PoweringOff -->|long hold toggles mode| PoweringOff
  On -->|OFF trigger| PoweringOff
  PoweringOff -->|selected mode sequence finishes| Off
  PoweringOff -->|ON trigger| PoweringOn

  Mode1[Mode 1 sequences defined]
  Mode2[Mode 2 aurora, GL at one-eighth output]
  Mode3[Mode 3 sequences TBD]
  Mode1 -. supplies animation .-> PoweringOn
  Mode1 -. supplies animation .-> On
  Mode1 -. supplies animation .-> PoweringOff
  Mode2 -. reuses Mode 1 sequence .-> PoweringOn
  Mode2 -. adds aurora sequence .-> On
  Mode2 -. reuses Mode 1 sequence .-> PoweringOff
  Mode3 -. future sequence .-> PoweringOn
  Mode3 -. future sequence .-> On
  Mode3 -. future sequence .-> PoweringOff
```

| Lifecycle state | Mode 1 | Mode 2 | Mode 3 |
| --- | --- | --- | --- |
| `PoweringOn` | Droplet travels up the CL and HL fades up | Same CL/HLED animation, GL follows HL at one-eighth output | TBD |
| `On` | Warm-white HLED base and brightness setting | Moving aurora on CL, stronger HLED patch, GL at one-eighth output | TBD |
| `PoweringOff` | HL fades down and CL droplets fall | Same CL/HLED animation, GL follows HL at one-eighth output | TBD |
| `Off` | LEDs and GL are off | LEDs and GL are off | TBD |

Brightness presets set the `On` brightness. Holding the button while fully off previews and selects a brightness, then starts the `PoweringOn` sequence. Holding the button while the lamp is in any active lifecycle state switches between Mode 1 and Mode 2.

Modes 1 and 2 use the same warm-white animation color and power sequences. Whenever HL is on, all 20 HLEDs retain the configured warm RGB base. Mode 2 disables the HLED white die in its on state. Mode 1 has no ocean patch. In its `On` state, Mode 2 renders a moving aurora palette across the CL and adds a stronger moving patch to HLED. The GL remains white by hardware in both modes. Mode 2 drives it at one-eighth of the Mode 1 output, scaled by the global brightness and HL lifecycle fade.

## Mode 1: column bounce, HL hold, and droplet shutdown

1. On an ON trigger, one warm-white droplet travels upward along the CL with a fading trail. It accelerates toward the head.
2. The droplet hits the last CL pixel and flashes HLED in the same warm-white color.
3. HL begins fading up to 80% at the configured offset from the end of `COLUMN_UP_TIME_MS`.
4. The CL animation stops. HL remains on steadily, with a warm-white HLED base and steady white GL.
5. On an OFF trigger, HL immediately begins fading down to 0% over `HL_DIM_TIME_MS`.
6. Column-down starts at the configured offset from the end of HL dim-down. It spawns one or more animated droplets with gravity, randomized spawn intervals, and varied initial velocities. When either of the first two droplets actually spawns, HLED briefly lifts above its ongoing fade-down, then returns to that fade.
7. Each droplet leaves a fading warm-white trail. When it reaches the bottom, CL pixel 0 glows in the same color and dims to off; no wave travels back up the CL.
8. HL fades to 0 independently. After the spawn window ends, all active drops finish, and pixel 0 has dimmed out, the lamp is fully off.

When the lamp is fully off, press and hold the encoder button to choose global brightness. The preview uses the shared animation color and a quadratic Bézier brightness profile across the pixels. The profile moves right as hold progress increases. Pixel 0 moves from 0% to 100%; the last pixel reaches 10% when progress reaches 100%. The preview's peak color channel is limited to level 20/255. Releasing early stores the reached level as global brightness and starts the normal power-on sequence. Reaching full progress sets brightness to 100% and starts power-up immediately, even while the button remains held.

The power-on droplet uses `COLUMN_UP_TIME_MS` and `easeOutCubic`: it starts quickly and slows as it reaches HLED. HL uses `HL_DIM_TIME_MS` for its fade up and fade down. The fade up uses `easeInCubic`, starting slowly and accelerating toward `HL_ON_PERCENT`; the fade down remains linear. Column-down uses a gravity-driven droplet shower and a dimming impact glow at pixel 0.

Sequence offsets use milliseconds relative to the previous animation's end: `10` starts 10 ms before the end, `0` aligns exactly with the end, and `-20` starts 20 ms after the end.

### Mode 1 configuration

The shared animated pixel color is `ANIMATION_COLOR` in `src/config.h`, with fields `r`, `g`, `b`, and `w`. Its warm yellow RGB mix uses very little neutral white. A mode can override the default per sequence through its power-on, on-state, and power-off color settings. Match it against the installed G4 by eye because the RGBW white die spectrum and LED output affect the result.

`src/config.h` exposes up to three tuning controls for each sequence.

Powering on uses `COLUMN_UP_TIME_MS`, `HL_FADE_UP_START_OFFSET_MS`, and `HL_ON_PERCENT`.

Powering off uses `HL_DIM_TIME_MS`, `COLUMN_DOWN_TIME_MS`, and `COLUMN_DOWN_START_OFFSET_MS`.

The Mode 2 on-state ocean uses `HLED_BLUE_MOVE_RATE_PER_S`, `HLED_BLUE_PATCH_SIGMA_SQ`, and `HLED_BLUE_PATCH_MAX_INTENSITY` for patch movement, width, and strength. Mode 1 does not render this patch.

The brightness preview uses `BRIGHTNESS_PREVIEW_FULL_SCALE_MS` for the hold duration and `BRIGHTNESS_PREVIEW_LEVEL` for its peak color channel level.

The HLED white base is `HLED_BASE_COLOR`, an RGBW value. Droplet count, gravity, spawn spacing, velocity range, trail length, impact fade times, droplet HLED pulse timing and strength, and ocean target intervals stay in the lighting implementation beside the sequences that use them.

The sequence settings are defined in `src/config.h`:

- `COLUMN_UP_TIME_MS`: travel time for the upward droplet to reach HLED.
- `HL_FADE_UP_START_OFFSET_MS`: start offset for HL fade-up relative to column-up ending.
- `HL_ON_PERCENT`: steady HL level after the droplet reaches HLED.
- `HL_DIM_TIME_MS`: time for HL to fade up or fade down.
- `COLUMN_DOWN_TIME_MS`: duration of the droplet spawn window; active drops and the impact glow finish afterward.
- `COLUMN_DOWN_START_OFFSET_MS`: start offset for column-down relative to HL fade-down ending.
- `HLED_BLUE_MOVE_RATE_PER_S`, `HLED_BLUE_PATCH_SIGMA_SQ`, and `HLED_BLUE_PATCH_MAX_INTENSITY`: Mode 2 on-state patch movement, width, and strength.
- `BRIGHTNESS_PREVIEW_FULL_SCALE_MS`: hold duration for the preview to fill the whole CL; the preview uses `easeInSine` easing.
- `BRIGHTNESS_PREVIEW_LEVEL`: peak 0–255 channel level for the dim preview color.

## Mode 2: CL, HLED, and GL

Mode 2 reuses Mode 1's power-on and power-off sequences and keeps its warm RGB HLED base. Its G4 follows the HL lifecycle fade at one-eighth of the Mode 1 output, also scaled by global brightness. Select it with a long button hold while the lamp is active. `Config::ACTIVE_MODE` chooses which mode starts after reset. `MODE_CHANGE_FADE_TIME_MS` controls the total dim-down and dim-up time when switching modes; the default is 200 ms.

While Mode 2 is `On`, the CL shows a slowly drifting aurora palette with green, teal, cyan, and occasional violet tones. A second moving color field modulates brightness to create curtain-like waves. An irregular soft cutoff keeps the lower 30–40% dark at one end of its drift and moves the zero-brightness threshold up to 50–75% of the column at the other end. A five-pixel fade softens the moving edge. Mode 2 selects the separate `AuroraEffect` for the CL and `OceanPatchEffect` for the HLED. Shared power-sequence rendering and LED output are handled by `LedOutput`.
Each mode provides three shared color layers: `base`, `primary`, and `accent`. Mode 1 assigns its warm-white animation color to all three. Mode 2 uses green as `base`, saturated blue as `primary`, and the RGBW white die as `accent`. The aurora blends through all three layers. The HLED ocean patch uses the blue primary layer. Effects can combine up to these three palette colors without defining their own mode-specific color constants.


## Mode 3: TBD

Animation sequence and light behavior are not defined yet.

### Mode 2 color wiring

`AnimationColor` channels map directly to the SK6812 RGBW outputs: `r`, `g`, `b`, and `w`. The Mode 2 palette uses green RGB for the aurora base, blue RGB (`0, 35, 255`) for the HLED ocean patch, and W-only (`0, 0, 0, 255`) for the aurora's white accent. The aurora scales all four channels by its wave envelope, so the white accent uses the strip's white die.

While Mode 2 is On, the HLED starts from `HLED_BASE_COLOR` with its W channel set to zero. During shared power transitions, Mode 2 retains the configured base RGBW color. The moving ocean patch adds the blue primary color over that RGB base; its amount follows the patch intensity and HL level. Mode 1 keeps the original configured RGBW HLED base.
