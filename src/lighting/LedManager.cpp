#include "LedManager.h"
#include "../config.h"

void LedManager::begin() {
  _shaft.begin();
  _head.begin();
  _shaft.clear();
  _head.clear();
  _shaft.show();
  _head.show();
}

void LedManager::render(const Effects& effects, uint8_t userBrightness) {
  _shaft.clear();
  _head.clear();
  if (effects.enabled()) {
    const uint16_t scaled = (uint16_t)userBrightness * Config::LED_MAX_BRIGHTNESS / 255;
    const uint8_t shaftLevel = scaled;
    const uint8_t headLevel = (uint16_t)effects.pulseLevel() * scaled / 255;
    _shaft.setPixelColor(effects.shaftPixel(), _shaft.Color(shaftLevel, 0, shaftLevel, 0));
    const uint32_t headColor = _head.Color(headLevel, 0, headLevel, 0);
    for (uint16_t i = 0; i < Config::HEAD_LED_COUNT; ++i) _head.setPixelColor(i, headColor);
  }
  _shaft.show();
  _head.show();
}
