#pragma once
#include <Arduino.h>

// RGBW color shared by animated LED sequences.
struct AnimationColor {
  uint8_t r;
  uint8_t g;
  uint8_t b;
  uint8_t w;
};
