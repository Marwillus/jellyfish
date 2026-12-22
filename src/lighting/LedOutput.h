#pragma once
#include <Adafruit_NeoPixel.h>
#include "LampLifecycle.h"
#include "modes/Mode1.h"
#include "modes/Mode2.h"
#include "../config.h"

class LedOutput
{
public:
  void begin();
  void render(const LampLifecycle &effects, uint8_t userBrightness, uint32_t now, Config::LampMode mode,
              uint8_t hlFadePercent = 100, uint16_t columnKeepFrom = 0, bool modeTransition = false, bool forceModeFrame = false);
  void renderBrightnessPreview(uint8_t percent);
  void renderColumnSweep(uint16_t pixel, bool enabled);

private:
  Mode1 _mode1;
  Mode2 _mode2;
  uint32_t _lastMode2FrameAt = 0;
  bool _mode2FrameRendered = false;
  Adafruit_NeoPixel _column{Config::COLUMN_LED_COUNT, Config::COLUMN_LED_PIN, NEO_GRBW + NEO_KHZ800};
  Adafruit_NeoPixel _head{Config::HEAD_LED_COUNT, Config::HEAD_LED_PIN, NEO_GRBW + NEO_KHZ800};
};
