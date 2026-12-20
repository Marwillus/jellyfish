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
  uint16_t _debugPixel = 0;
  int8_t _debugDirection = 1;
  bool _debugSweepEnabled = true;
  uint32_t _lastDebugStep = 0;
  bool _brightnessPreviewActive = false;
  bool _brightnessHoldPending = false;
  bool _consumeButtonRelease = false;
  uint32_t _brightnessPreviewStartedAt = 0;
  uint8_t _brightnessPreviewPercent = 0;
  Config::LampMode _activeMode = Config::ACTIVE_MODE;
};
