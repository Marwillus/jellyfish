#pragma once
#include <Adafruit_NeoPixel.h>
#include "LampLifecycle.h"
#include "ModePalette.h"
class LampMode {
public:
  virtual void update(uint32_t now)=0;
  virtual ModePalette palette() const=0;
  virtual AnimationColor headBaseColor(LampState state) const=0;
  virtual void renderColumnOn(Adafruit_NeoPixel& column,uint8_t ledLimit,uint32_t now)=0;
  virtual AnimationColor headPatch(uint16_t pixel,float baseScale,const ModePalette& palette) const=0;
};
