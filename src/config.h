#pragma once
#include <Arduino.h>

namespace Config
{
    // P1 Nano pin assignments.
    constexpr uint8_t COLUMN_LED_PIN = 2;
    constexpr uint8_t HEAD_LED_PIN = 3;
    constexpr uint8_t G4_PWM_PIN = 5;
    constexpr uint8_t ENCODER_BUTTON_PIN = 7;
    constexpr uint8_t ENCODER_DT_PIN = 8;
    constexpr uint8_t ENCODER_CLK_PIN = 9;

    // Physical LED counts; the back-to-back column strips share one data pin.
    constexpr uint16_t COLUMN_LED_COUNT = 48;
    constexpr uint16_t HEAD_LED_COUNT = 20;

    // Mode 1 sequence times; the up-fade follows column-up and column-down follows the off-fade.
    constexpr uint16_t COLUMN_UP_TIME_MS = 600;
    constexpr uint16_t HL_DIM_TIME_MS = 600;
    constexpr uint16_t COLUMN_DOWN_TIME_MS = 800;
    // Positive offsets start early, zero aligns with the previous end, negative offsets start late.
    constexpr int16_t HL_FADE_UP_START_OFFSET_MS = 0;    // Relative to the end of column-up.
    constexpr int16_t COLUMN_DOWN_START_OFFSET_MS = 400; // Relative to the end of HL dim-down.

    // HL_ON_PERCENT is relative to each light's configured output limit.
    constexpr uint8_t HL_ON_PERCENT = 80;
    // Blue-white flash on all HLEDs when the power-on droplet hits the head.
    constexpr uint16_t HLED_IMPACT_DIM_TIME_MS = 500;

    // HLED ocean underlay: RGB tunes white temperature; the W channel supplies the white base.
    constexpr uint8_t HLED_BASE_R = 160;
    constexpr uint8_t HLED_BASE_G = 175;
    constexpr uint8_t HLED_BASE_B = 200;
    constexpr uint8_t HLED_BASE_W = 220;
    // Blue patch drifts between random targets and wraps around the circular HLED strip.
    constexpr uint16_t HLED_BLUE_TARGET_MIN_MS = 2500;
    constexpr uint16_t HLED_BLUE_TARGET_MAX_MS = 6000;
    constexpr float HLED_BLUE_MOVE_RATE_PER_S = 0.25f;
    constexpr float HLED_BLUE_PATCH_SIGMA_SQ = 18.0f;
    constexpr uint8_t HLED_BLUE_PATCH_MAX_INTENSITY = 50;
    constexpr uint8_t HLED_BLUE_PATCH_G = 50;
    constexpr uint8_t HLED_BLUE_PATCH_B = 180;

    // Column-down droplet shower; the configured duration is the spawn window.
    constexpr uint8_t DROPLET_COUNT = 3;
    constexpr uint16_t DROPLET_FRAME_INTERVAL_MS = 20;
    constexpr uint16_t DROPLET_SPAWN_MIN_MS = 200;
    constexpr uint16_t DROPLET_SPAWN_MAX_MS = 500;
    constexpr float DROPLET_GRAVITY_PX_S2 = 89.0f;
    constexpr uint16_t DROPLET_VELOCITY_MIN_CENTI_PX_S = 300;
    constexpr uint16_t DROPLET_VELOCITY_MAX_CENTI_PX_S = 1200;
    constexpr uint8_t DROPLET_TRAIL_LENGTH_PX = 6;
    // Time for the bottom CL impact pixel to fade completely after a droplet lands.
    constexpr uint16_t IMPACT_DIM_TIME_MS = 900;

    // Keep true while debugging the column strip. Set false to restore normal controls/effects.
    constexpr bool COLUMN_SWEEP_DEBUG_MODE = false;

    // Software brightness caps, scaled again by the user brightness setting.
    constexpr uint8_t LED_MAX_BRIGHTNESS = 120;
    constexpr uint8_t G4_MAX_BRIGHTNESS = 120;

    // Input polling and encoder timing.
    constexpr uint16_t INPUT_POLL_MS = 2;
    constexpr uint16_t EFFECT_STEP_MS = 100; // Debug sweep step; Mode 1 uses the sequence times above.
    constexpr uint16_t BUTTON_DEBOUNCE_MS = 30;
    constexpr uint16_t LONG_PRESS_MS = 800;
    constexpr uint8_t BRIGHTNESS_STEP = 5;
    // Holding while off selects global brightness; the CL preview itself stays dim white.
    constexpr uint16_t BRIGHTNESS_PREVIEW_FULL_SCALE_MS = 2400;
    constexpr uint8_t BRIGHTNESS_PREVIEW_WHITE_LEVEL = 20; // Raw RGBW channel level out of 255.
}
