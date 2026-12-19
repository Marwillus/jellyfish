#include "LampController.h"
#include "../config.h"

void LampController::begin(uint32_t now) {
  _input.begin();
  _leds.begin();
  _g4.begin();
  _effects.begin(now);
  _leds.render(_effects, _brightness);
}
void LampController::update(uint32_t now) {
  const InputEvents events = _input.update(now);
  if (events.shortPress) _effects.setEnabled(!_effects.enabled(), now);
  if (events.brightnessSteps != 0) {
    const int16_t next = (int16_t)_brightness + events.brightnessSteps * Config::BRIGHTNESS_STEP;
    _brightness = (uint8_t)constrain(next, 0, 255);
  }
  // Long press is detected; mode cycling awaits an agreed second mode.
  _effects.update(now);
  _leds.render(_effects, _brightness);
  const uint8_t g4 = _effects.enabled()
      ? (uint16_t)_effects.pulseLevel() * _brightness / 255
      : 0;
  _g4.setBrightness(g4);
}
