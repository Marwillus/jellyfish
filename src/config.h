#pragma once
#include <Arduino.h>
#include "lighting/AnimationColor.h"

namespace Config
{
    enum class LampMode : uint8_t
    {
        Mode1,
        Mode2
    };

    // P1 Nano pin assignments.
    constexpr uint8_t COLUMN_LED_PIN = 2;
    constexpr uint8_t HEAD_LED_PIN = 3;
    constexpr uint8_t G4_PWM_PIN = 5;
    constexpr uint8_t ENCODER_BUTTON_PIN = 7;
    constexpr uint8_t ENCODER_DT_PIN = 8;
    constexpr uint8_t ENCODER_CLK_PIN = 9;

    // Physical LED counts; the back-to-back column strips share one data pin.
    constexpr uint16_t COLUMN_LED_COUNT = 46;
    constexpr uint16_t HEAD_LED_COUNT = 20;

    // Startup mode. A long button hold while On switches between Mode 1 and Mode 2.
    constexpr LampMode ACTIVE_MODE = LampMode::Mode1;

    // Warm yellow RGB with very little neutral white to compensate for the RGBW white die.
    constexpr AnimationColor ANIMATION_COLOR = {255, 150, 45, 16};

    // Powering-on controls: travel time, steady HL target and fade-up scheduling.
    constexpr uint16_t COLUMN_UP_TIME_MS = 600;
    // Positive offsets start early, zero aligns with the previous end, negative offsets start late.
    constexpr int16_t HL_FADE_UP_START_OFFSET_MS = 100;
    constexpr uint8_t HL_ON_PERCENT = 80;

    // Powering-off controls: HL fade time, droplet spawn window and stage offset.
    constexpr uint16_t HL_DIM_TIME_MS = 1000;
    constexpr uint16_t COLUMN_DOWN_TIME_MS = 800;
    constexpr int16_t COLUMN_DOWN_START_OFFSET_MS = 400;

    // Total down-and-up fade time for active mode changes. Mode switch occurs at midpoint.
    constexpr uint16_t MODE_CHANGE_FADE_TIME_MS = 400;

    // Mode 2 on-state ocean controls: drift speed, patch width and patch strength.
    constexpr float HLED_BLUE_MOVE_RATE_PER_S = 0.25f;
    constexpr float HLED_BLUE_PATCH_SIGMA_SQ = 18.0f;
    constexpr uint8_t HLED_BLUE_PATCH_MAX_INTENSITY = 200;
    constexpr AnimationColor HLED_BASE_COLOR = ANIMATION_COLOR;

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
    constexpr uint8_t BRIGHTNESS_STEP = 30;
    // Holding while off selects global brightness; the CL preview stays dim in the shared animation color.
    constexpr uint16_t BRIGHTNESS_PREVIEW_FULL_SCALE_MS = 2400;
    constexpr uint8_t BRIGHTNESS_PREVIEW_LEVEL = 80; // Peak animation color channel level out of 255.
}
