# Lighting Modes

## Light names

- **CL**: column LEDs
- **HLED**: head LED strip
- **GL**: G4 lamp
- **HL**: HLED and GL together

Mode 1 uses a blue-white droplet with a fading blue trail for power-on and animate-out. Whenever HL is on, all 20 HLEDs retain a configurable warm/cool white base; a soft blue patch moves between random targets and blends additively into that base. The GL remains white by hardware.

## Mode 1: column bounce, HL hold, and droplet shutdown

1. On an ON trigger, one blue-white droplet travels upward along the CL with a fading blue trail. It accelerates toward the head.
2. The droplet hits the last CL pixel and flashes HLED blue-white.
3. HL begins fading up to 80% at the configured offset from the end of `COLUMN_UP_TIME_MS`.
4. The CL animation stops. HL remains on steadily, with an ocean glow on HLED and steady white GL.
5. On an OFF trigger, HL immediately begins fading down to 0% over `HL_DIM_TIME_MS`.
6. Column-down starts at the configured offset from the end of HL dim-down. It spawns one or more blue-white droplets with gravity, randomized spawn intervals, and varied initial velocities.
7. Each droplet leaves a blue fading trail. When it reaches the bottom, CL pixel 0 glows blue-white and dims to off; no wave travels back up the CL.
8. HL fades to 0 independently. After the spawn window ends, all active drops finish, and pixel 0 has dimmed out, the lamp is fully off.

When the lamp is fully off, press and hold the encoder button to choose global brightness. A soft white glow moves from pixel 0 to the end using `easeInSine`, leaving the pixels behind it lit at raw channel level 20/255. Releasing before it reaches the end stores the reached level (0–100%) as global brightness and starts the normal power-on sequence. Reaching the final pixel sets brightness to 100% and starts power-up immediately, even while the button remains held.

The power-on droplet uses `COLUMN_UP_TIME_MS` and `easeOutCubic`: it starts quickly and slows as it reaches HLED. HL uses `HL_DIM_TIME_MS` for its fade up and fade down. Column-down uses a gravity-driven droplet shower and a dimming impact glow at pixel 0.

Sequence offsets use milliseconds relative to the previous animation's end: `10` starts 10 ms before the end, `0` aligns exactly with the end, and `-20` starts 20 ms after the end.

### Mode 1 configuration

Values are in `src/config.h`:

- `COLUMN_UP_TIME_MS`: travel time for the upward droplet to reach HLED.
- `COLUMN_DOWN_TIME_MS`: duration of the droplet spawn window; active drops and the impact glow finish afterward.
- `HL_DIM_TIME_MS`: time for HL to fade up after column-up or fade down after an OFF trigger.
- `HL_FADE_UP_START_OFFSET_MS`: start offset for HL fade-up relative to column-up ending.
- `COLUMN_DOWN_START_OFFSET_MS`: start offset for column-down relative to HL fade-down ending.
- `HL_ON_PERCENT`: steady HL level after the droplet reaches HLED.
- `BRIGHTNESS_PREVIEW_FULL_SCALE_MS`: hold duration for the preview to fill the whole CL; the preview uses `easeInSine` easing.
- `BRIGHTNESS_PREVIEW_WHITE_LEVEL`: raw 0–255 white channel level used by the dim preview.
- `HLED_IMPACT_DIM_TIME_MS`: fade time for the HLED flash when the droplet arrives.
- Droplet settings in `src/config.h` control count, update interval, spawn range, gravity, initial velocity range, trail length, and the pixel 0 impact dim time.
- `HLED_BASE_R/G/B/W`: white base mix across all HLEDs; adjust RGB relative to W to tune its warmth.
- `HLED_BLUE_TARGET_MIN/MAX_MS`, `HLED_BLUE_MOVE_RATE_PER_S`, `HLED_BLUE_PATCH_SIGMA_SQ`, and the `HLED_BLUE_PATCH_*` values tune the ocean patch's timing, movement, width, and tint.

## Mode 2: TBD

Animation sequence and light behavior are not defined yet.

## Mode 3: TBD

Animation sequence and light behavior are not defined yet.
