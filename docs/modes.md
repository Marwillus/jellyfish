# Lighting Modes

## Light names

- **CL**: column LEDs
- **HLED**: head LED strip
- **GL**: G4 lamp
- **HL**: HLED and GL together

Mode 1 uses white output on the RGBW strips. The GL is white by hardware.

## Mode 1: column bounce, HL hold, and droplet shutdown

1. On an ON trigger, a white brightness curve travels upward along the CL.
2. The curve starts below pixel 0. Its origin begins at `-WIDTH_CURVE`, so the curve enters from below the strip. Its travel continues beyond the last CL pixel until the complete curve has passed the top.
3. As soon as the curve has cleared the top, the HL begins fading up to 80% over `HL_DIM_TIME_MS`.
4. The CL animation stops. The HL remains on steadily.
5. On an OFF trigger, the HL immediately begins fading down to 0% over `HL_DIM_TIME_MS` while a white curve travels down the CL from above the top.
6. Column-down and HL dimming run concurrently. When both have finished, the HL and CL are off.

The rising curve uses `COLUMN_UP_TIME_MS`; the falling droplet uses `COLUMN_DOWN_TIME_MS`. The rising curve uses `easeOutCubic` so it slows near the top; the falling droplet uses `easeInCubic` so it accelerates downward. HL uses `HL_DIM_TIME_MS` for its fade up and fade down. The curve point values are `{10, 100, 10, 0}` percent by default: a soft leading point, a bright peak, a short tail, and an unlit point. Fractional movement between LEDs is interpolated to smooth the curve as it travels.

### Mode 1 configuration

Values are in `src/config.h`:

- `COLUMN_UP_TIME_MS`: travel time for the upward curve.
- `COLUMN_DOWN_TIME_MS`: travel time for the falling droplet.
- `HL_DIM_TIME_MS`: time for HL to fade up after column-up or fade down after an OFF trigger.
- `WIDTH_CURVE` and `COLUMN_CURVE_PROFILE_PERCENT`: set both to the same number of curve points. Each profile value is the relative brightness of one point.
- `HEIGHT_CURVE_PERCENT`: overall curve height, from 0 to 100 percent.
- `HL_ON_PERCENT`: steady HL level after the curve reaches the top.

## Mode 2: TBD

Animation sequence and light behavior are not defined yet.

## Mode 3: TBD

Animation sequence and light behavior are not defined yet.
