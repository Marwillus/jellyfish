# Lighting Modes

## Light names

- **CL**: column LEDs
- **HLED**: head LED strip
- **GL**: G4 lamp
- **HL**: HLED and GL together

The lamp moves through `PoweringOn`, `On`, `PoweringOff`, and `Off`. Each mode can provide its own sequence for these states. Brightness presets are values selected for the `On` state. Animated pixels share the RGBW `ANIMATION_COLOR` default, with separate overrides available for the power-on, on-state, and power-off sequences.

Mode 1 uses a shared-color droplet with a fading trail for power-on and power-off. Whenever HL is on, all 20 HLEDs retain a configurable warm/cool white base; a soft patch in the shared animation color moves between random targets and blends additively into that base. The GL remains white by hardware.

## Mode 1: column bounce, HL hold, and droplet shutdown

1. On an ON trigger, one blue-white droplet travels upward along the CL with a fading blue trail. It accelerates toward the head.
2. The droplet hits the last CL pixel and flashes HLED blue-white.
3. HL begins fading up to 80% at the configured offset from the end of `COLUMN_UP_TIME_MS`.
4. The CL animation stops. HL remains on steadily, with an ocean glow on HLED and steady white GL.
5. On an OFF trigger, HL immediately begins fading down to 0% over `HL_DIM_TIME_MS`.
6. Column-down starts at the configured offset from the end of HL dim-down. It spawns one or more animated droplets with gravity, randomized spawn intervals, and varied initial velocities. When either of the first two droplets actually spawns, HLED briefly lifts above its ongoing fade-down, then returns to that fade.
7. Each droplet leaves a blue fading trail. When it reaches the bottom, CL pixel 0 glows blue-white and dims to off; no wave travels back up the CL.
8. HL fades to 0 independently. After the spawn window ends, all active drops finish, and pixel 0 has dimmed out, the lamp is fully off.

When the lamp is fully off, press and hold the encoder button to choose global brightness. The preview uses the shared animation color and a quadratic Bézier brightness profile across the pixels. The profile moves right as hold progress increases. Pixel 0 moves from 0% to 100%; the last pixel reaches 10% when progress reaches 100%. The preview's peak color channel is limited to level 20/255. Releasing early stores the reached level as global brightness and starts the normal power-on sequence. Reaching full progress sets brightness to 100% and starts power-up immediately, even while the button remains held.

The power-on droplet uses `COLUMN_UP_TIME_MS` and `easeOutCubic`: it starts quickly and slows as it reaches HLED. HL uses `HL_DIM_TIME_MS` for its fade up and fade down. Column-down uses a gravity-driven droplet shower and a dimming impact glow at pixel 0.

Sequence offsets use milliseconds relative to the previous animation's end: `10` starts 10 ms before the end, `0` aligns exactly with the end, and `-20` starts 20 ms after the end.

### Mode 1 configuration

The shared animated pixel color is `ANIMATION_COLOR` in `src/config.h`, with fields `r`, `g`, `b`, and `w`. A mode can override the default per sequence through its power-on, on-state, and power-off color settings.

`src/config.h` exposes up to three tuning controls for each sequence.

Powering on uses `COLUMN_UP_TIME_MS`, `HL_FADE_UP_START_OFFSET_MS`, and `HL_ON_PERCENT`.

Powering off uses `HL_DIM_TIME_MS`, `COLUMN_DOWN_TIME_MS`, and `COLUMN_DOWN_START_OFFSET_MS`.

The on-state ocean uses `HLED_BLUE_MOVE_RATE_PER_S`, `HLED_BLUE_PATCH_SIGMA_SQ`, and `HLED_BLUE_PATCH_MAX_INTENSITY` for patch movement, width, and strength.

The brightness preview uses `BRIGHTNESS_PREVIEW_FULL_SCALE_MS` for the hold duration and `BRIGHTNESS_PREVIEW_LEVEL` for its peak color channel level.

The HLED white base is `HLED_BASE_COLOR`, an RGBW value. Droplet count, gravity, spawn spacing, velocity range, trail length, impact fade times, droplet HLED pulse timing and strength, and ocean target intervals stay in the lighting implementation beside the sequences that use them.

The sequence settings are defined in `src/config.h`:

- `COLUMN_UP_TIME_MS`: travel time for the upward droplet to reach HLED.
- `HL_FADE_UP_START_OFFSET_MS`: start offset for HL fade-up relative to column-up ending.
- `HL_ON_PERCENT`: steady HL level after the droplet reaches HLED.
- `HL_DIM_TIME_MS`: time for HL to fade up or fade down.
- `COLUMN_DOWN_TIME_MS`: duration of the droplet spawn window; active drops and the impact glow finish afterward.
- `COLUMN_DOWN_START_OFFSET_MS`: start offset for column-down relative to HL fade-down ending.
- `HLED_BLUE_MOVE_RATE_PER_S`, `HLED_BLUE_PATCH_SIGMA_SQ`, and `HLED_BLUE_PATCH_MAX_INTENSITY`: on-state ocean patch movement, width, and strength.
- `BRIGHTNESS_PREVIEW_FULL_SCALE_MS`: hold duration for the preview to fill the whole CL; the preview uses `easeInSine` easing.
- `BRIGHTNESS_PREVIEW_LEVEL`: peak 0–255 channel level for the dim preview color.

## Mode 2: TBD

Animation sequence and light behavior are not defined yet.

## Mode 3: TBD

Animation sequence and light behavior are not defined yet.
