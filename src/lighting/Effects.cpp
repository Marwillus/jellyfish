#include "Effects.h"
#include "../config.h"

void Effects::begin(uint32_t now) { _lastStepAt = now; }
void Effects::setEnabled(bool enabled, uint32_t now) {
  _enabled = enabled;
  _shaftPixel = 0;
  _pulseLevel = 0;
  _rising = true;
  _lastStepAt = now;
}
void Effects::update(uint32_t now) {
  if (!_enabled || now - _lastStepAt < Config::EFFECT_STEP_MS) return;
  _lastStepAt = now;
  if (_shaftPixel < Config::SHAFT_LED_COUNT - 1) {
    ++_shaftPixel;
  } else if (_rising) {
    if (_pulseLevel < 255) ++_pulseLevel;
    else _rising = false;
  } else {
    if (_pulseLevel > 0) --_pulseLevel;
    else { _shaftPixel = 0; _rising = true; }
  }
}
