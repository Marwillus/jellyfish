#pragma once
#include <Arduino.h>

class Effects {
 public:
  void begin(uint32_t now);
  void setEnabled(bool enabled, uint32_t now);
  void update(uint32_t now);
  uint8_t shaftPixel() const { return _shaftPixel; }
  uint8_t pulseLevel() const { return _pulseLevel; }
  bool enabled() const { return _enabled; }

 private:
  bool _enabled = false;
  bool _rising = true;
  uint8_t _shaftPixel = 0;
  uint8_t _pulseLevel = 0;
  uint32_t _lastStepAt = 0;
};
