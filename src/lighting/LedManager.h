#pragma once
#include <Adafruit_NeoPixel.h>
#include "Effects.h"
#include "../config.h"

class LedManager
{
public:
  void begin();
  void render(const Effects &effects, uint8_t userBrightness);
  void renderColumnSweep(uint16_t pixel, bool enabled);

private:
  Adafruit_NeoPixel _column{Config::COLUMN_LED_COUNT, Config::COLUMN_LED_PIN, NEO_GRBW + NEO_KHZ800};
  Adafruit_NeoPixel _head{Config::HEAD_LED_COUNT, Config::HEAD_LED_PIN, NEO_GRBW + NEO_KHZ800};
};
