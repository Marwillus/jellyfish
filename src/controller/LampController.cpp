#include "LampController.h"
#include "../config.h"

void LampController::begin(uint32_t now) {
  _input.begin();
  _leds.begin();
  _g4.begin();
  _effects.begin(now);
  _lastDebugStep = now;
  if (Config::COLUMN_SWEEP_DEBUG_MODE) {
    _leds.renderColumnSweep(_debugPixel, _debugSweepEnabled);
    _g4.setBrightness(0);
    return;
  }
  _leds.render(_effects, _brightness, now);
}
void LampController::update(uint32_t now) {
  if (Config::COLUMN_SWEEP_DEBUG_MODE) {
    const InputEvents events = _input.update(now);
    if (events.shortPress) {
      _debugSweepEnabled = !_debugSweepEnabled;
      _leds.renderColumnSweep(_debugPixel, _debugSweepEnabled);
    }
    if (_debugSweepEnabled && (uint32_t)(now - _lastDebugStep) >= Config::EFFECT_STEP_MS) {
      _lastDebugStep = now;
      if (_debugPixel == 0) _debugDirection = 1;
      else if (_debugPixel >= Config::COLUMN_LED_COUNT - 1) _debugDirection = -1;
      _debugPixel = (uint16_t)(_debugPixel + _debugDirection);
      _leds.renderColumnSweep(_debugPixel, true);
    }
    return;
  }
  const InputEvents events = _input.update(now);
  if (events.shortPress) _effects.onOffTrigger(now);
  if (events.brightnessSteps != 0) {
    const int16_t next = (int16_t)_brightness + events.brightnessSteps * Config::BRIGHTNESS_STEP;
    _brightness = (uint8_t)constrain(next, 0, 255);
  }
  _effects.update(now);
  _leds.render(_effects, _brightness, now);
  const uint8_t g4 = _effects.active()
      ? (uint32_t)_effects.hlPercent() * _brightness * Config::G4_MAX_BRIGHTNESS / (100UL * 255UL)
      : 0;
  _g4.setBrightness(g4);
}
