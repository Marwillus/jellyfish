#pragma once
#include "../input/InputManager.h"
#include "../lighting/Effects.h"
#include "../lighting/LedManager.h"
#include "../hardware/G4Controller.h"

class LampController {
 public:
  void begin(uint32_t now);
  void update(uint32_t now);
 private:
  InputManager _input;
  Effects _effects;
  LedManager _leds;
  G4Controller _g4;
  uint8_t _brightness = 128;
};
