#include "LedManager.h"
#include "../config.h"

void LedManager::begin() {
  _column.begin();
  _head.begin();
  _column.clear();
  _head.clear();
  _column.show();
  _head.show();
}

void LedManager::render(const Effects& effects, uint8_t userBrightness) {
  _column.clear();
  _head.clear();
  const uint8_t ledLimit = (uint16_t)userBrightness * Config::LED_MAX_BRIGHTNESS / 255;

  if (effects.columnCurveActive()) {
    const int32_t curveWidthQ8 = (int32_t)Config::WIDTH_CURVE * 256L;
    for (uint16_t pixel = 0; pixel < Config::COLUMN_LED_COUNT; ++pixel) {
      const int32_t curveOffsetQ8 = ((int32_t)pixel << 8) - effects.curveOriginQ8();
      if (curveOffsetQ8 < 0 || curveOffsetQ8 >= curveWidthQ8) continue;

      const uint8_t point = curveOffsetQ8 >> 8;
      const uint8_t fraction = curveOffsetQ8 & 0xFF;
      const uint8_t here = Config::COLUMN_CURVE_PROFILE_PERCENT[point];
      const uint8_t next = point + 1 < Config::WIDTH_CURVE
          ? Config::COLUMN_CURVE_PROFILE_PERCENT[point + 1]
          : 0;
      const uint8_t shapePercent = ((uint16_t)here * (256 - fraction) + (uint16_t)next * fraction) / 256;
      const uint8_t heightPercent = (uint16_t)shapePercent * effects.curveHeightPercent() / 100;
      const uint8_t level = (uint16_t)heightPercent * ledLimit / 100;
      _column.setPixelColor(pixel, _column.Color(0, 0, 0, level));
    }
  }

  const uint8_t headLevel = (uint16_t)effects.hlPercent() * ledLimit / 100;
  const uint32_t headColor = _head.Color(0, 0, 0, headLevel);
  for (uint16_t i = 0; i < Config::HEAD_LED_COUNT; ++i) _head.setPixelColor(i, headColor);

  _column.show();
  _head.show();
}

void LedManager::renderColumnSweep(uint16_t pixel, bool enabled) {
  _column.clear();
  _head.clear();
  if (enabled && pixel < Config::COLUMN_LED_COUNT) {
    const uint8_t level = Config::LED_MAX_BRIGHTNESS;
    _column.setPixelColor(pixel, _column.Color(level, 0, level, 0));
  }
  _column.show();
  _head.show();
}
