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

    // Mode 1 sequence times; column-down and HL fade-out start together on OFF.
    constexpr uint16_t COLUMN_UP_TIME_MS = 600;
    constexpr uint16_t HL_DIM_TIME_MS = 1200;
    constexpr uint16_t COLUMN_DOWN_TIME_MS = 1000;

    // Mode 1 curve profile: width is its number of points; values set each point's relative brightness.
    constexpr uint8_t WIDTH_CURVE = 4;
    constexpr uint8_t COLUMN_CURVE_PROFILE_PERCENT[WIDTH_CURVE] = {10, 100, 10, 0};
    // Overall curve peak, scaled against LED_MAX_BRIGHTNESS.
    constexpr uint8_t HEIGHT_CURVE_PERCENT = 100;
    // HL_ON_PERCENT is relative to each light's configured output limit.
    constexpr uint8_t HL_ON_PERCENT = 80;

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
}
