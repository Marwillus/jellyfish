#pragma once
#include <Adafruit_NeoPixel.h>
class Mode1OnEffect {
public:
  void renderColumn(Adafruit_NeoPixel& column, uint8_t ledLimit, uint32_t now) const;
};
