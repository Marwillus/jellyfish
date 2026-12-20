#pragma once
#include <Adafruit_NeoPixel.h>
#include "Effects.h"
#include "../config.h"

class LedManager
{
public:
  void begin();
  void render(const Effects &effects, uint8_t userBrightness, uint32_t now, Config::LampMode mode);
  void renderBrightnessPreview(uint8_t percent);
  void renderColumnSweep(uint16_t pixel, bool enabled);

private:
  void updateOceanGlow(uint32_t now);
  void updateAuroraCutoff(uint32_t now);
  Adafruit_NeoPixel _column{Config::COLUMN_LED_COUNT, Config::COLUMN_LED_PIN, NEO_GRBW + NEO_KHZ800};
  Adafruit_NeoPixel _head{Config::HEAD_LED_COUNT, Config::HEAD_LED_PIN, NEO_GRBW + NEO_KHZ800};
  float _bluePosition = 0.0f;
  float _blueTargetPosition = 0.0f;
  uint32_t _lastOceanUpdateAt = 0;
  uint32_t _nextBlueTargetAt = 0;
  bool _oceanInitialized = false;
  float _auroraCutoffPosition = 0.0f;
  float _auroraCutoffFrom = 0.0f;
  float _auroraCutoffTarget = 0.0f;
  uint32_t _auroraCutoffStartedAt = 0;
  uint32_t _auroraCutoffDurationMs = 0;
  bool _auroraCutoffInitialized = false;
  bool _auroraCutoffNextHigh = true;
};
