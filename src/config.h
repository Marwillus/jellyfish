#pragma once
#include <Arduino.h>

namespace Config
{
    constexpr uint8_t COLUMN_LED_PIN = 2;
    constexpr uint8_t HEAD_LED_PIN = 3;
    constexpr uint8_t G4_PWM_PIN = 5;
    constexpr uint8_t ENCODER_BUTTON_PIN = 7;
    constexpr uint8_t ENCODER_DT_PIN = 8;
    constexpr uint8_t ENCODER_CLK_PIN = 9;
    constexpr uint16_t COLUMN_LED_COUNT = 40;
    constexpr uint16_t HEAD_LED_COUNT = 20;
    // Mode 1 column motion: edit the profile points to change the curve width/shape.
    constexpr uint8_t WIDTH_CURVE = 4;
    constexpr uint8_t COLUMN_CURVE_PROFILE_PERCENT[WIDTH_CURVE] = {10, 100, 10, 0};
    constexpr uint8_t HEIGHT_CURVE_PERCENT = 100;
    constexpr uint16_t BOUNCE_ANIMATION_MS = 1200;
    constexpr uint16_t HL_DIM_TIME_MS = 900;
    constexpr uint8_t HL_ON_PERCENT = 80;
    constexpr uint8_t HL_DROPLET_TRIGGER_PERCENT = 5;
    // Keep true while debugging the column strip. Set false to restore normal controls/effects.
    constexpr bool COLUMN_SWEEP_DEBUG_MODE = false;
    constexpr uint8_t LED_MAX_BRIGHTNESS = 20; // Approximately 8% of 255
    constexpr uint8_t G4_MAX_BRIGHTNESS = 20;
    constexpr uint16_t INPUT_POLL_MS = 2;
    constexpr uint16_t EFFECT_STEP_MS = 100;
    constexpr uint16_t BUTTON_DEBOUNCE_MS = 30;
    constexpr uint16_t LONG_PRESS_MS = 800;
    constexpr uint8_t BRIGHTNESS_STEP = 5;
}
