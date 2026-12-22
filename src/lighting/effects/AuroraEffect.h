#pragma once
#include <Adafruit_NeoPixel.h>
#include "../ModePalette.h"
class AuroraEffect {
public:
  void render(Adafruit_NeoPixel& column, uint8_t ledLimit, uint32_t now, const ModePalette& palette);
private:
  void updateCutoff(uint32_t now);
  float _cutoffPosition=0, _cutoffFrom=0, _cutoffTarget=0;
  uint32_t _cutoffStartedAt=0, _cutoffDurationMs=0;
  bool _cutoffInitialized=false, _cutoffNextHigh=true;
};
