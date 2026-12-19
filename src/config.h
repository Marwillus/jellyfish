#pragma once
#include <Arduino.h>

namespace Config
{
    constexpr uint8_t SHAFT_LED_PIN = 2;
    constexpr uint8_t HEAD_LED_PIN = 3;
    constexpr uint8_t G4_PWM_PIN = 5;
    constexpr uint8_t ENCODER_BUTTON_PIN = 7;
    constexpr uint8_t ENCODER_DT_PIN = 8;
    constexpr uint8_t ENCODER_CLK_PIN = 9;
    constexpr uint16_t SHAFT_LED_COUNT = 40;
    constexpr uint16_t HEAD_LED_COUNT = 20;
    constexpr uint8_t LED_MAX_BRIGHTNESS = 20; // Approximately 50% of 255
    constexpr uint8_t G4_MAX_BRIGHTNESS = 255;
    constexpr uint16_t INPUT_POLL_MS = 2;
    constexpr uint16_t EFFECT_STEP_MS = 100;
    constexpr uint16_t BUTTON_DEBOUNCE_MS = 30;
    constexpr uint16_t LONG_PRESS_MS = 800;
    constexpr uint8_t BRIGHTNESS_STEP = 5;
}
