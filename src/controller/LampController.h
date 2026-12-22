#pragma once
#include "../input/InputManager.h"
#include "../lighting/LampLifecycle.h"
#include "../lighting/LedOutput.h"
#include "../hardware/G4Controller.h"

class LampController {
 public:
  void begin(uint32_t now);
  void update(uint32_t now);
 private:
  uint8_t updateModeChangeFade(uint32_t now);
  uint16_t modeChangeColumnKeepFrom(uint32_t now) const;
  InputManager _input;
  LampLifecycle _effects;
  LedOutput _leds;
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
  Config::LampMode _pendingMode = Config::ACTIVE_MODE;
  uint32_t _modeChangeStartedAt = 0;
  bool _modeChangeActive = false;
  bool _modeChangeJustFinished = false;
};
