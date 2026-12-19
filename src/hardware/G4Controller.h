#pragma once
#include <Arduino.h>

class G4Controller {
 public:
  void begin();
  void setBrightness(uint8_t brightness);
};
