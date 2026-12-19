#pragma once
#include <Adafruit_NeoPixel.h>
#include "Effects.h"
#include "../config.h"

class LedManager {
 public:
  void begin();
  void render(const Effects& effects, uint8_t userBrightness);
 private:
  Adafruit_NeoPixel _shaft{Config::SHAFT_LED_COUNT, Config::SHAFT_LED_PIN, NEO_GRBW + NEO_KHZ800};
  Adafruit_NeoPixel _head{Config::HEAD_LED_COUNT, Config::HEAD_LED_PIN, NEO_GRBW + NEO_KHZ800};
};
