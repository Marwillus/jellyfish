#include "LampController.h"
#include "../config.h"
#include <math.h>

namespace
{
  uint16_t easeInSineQ8(uint16_t progress)
  {
    const float normalized = progress / 256.0f;
    const float eased = 1.0f - cosf(normalized * 1.57079632679f);
    return (uint16_t)(eased * 256.0f + 0.5f);
  }

  uint8_t brightnessPreviewPercent(uint32_t elapsedMs)
  {
    const uint16_t duration = Config::BRIGHTNESS_PREVIEW_FULL_SCALE_MS;
    const uint16_t linear = duration == 0 || elapsedMs >= duration
                                ? 256
                                : (uint32_t)elapsedMs * 256 / duration;
    return (uint32_t)easeInSineQ8(linear) * 100 / 256;
  }
}

void LampController::begin(uint32_t now)
{
  _input.begin();
  _leds.begin();
  _g4.begin();
  _effects.begin(now);
  _lastDebugStep = now;
  if (Config::COLUMN_SWEEP_DEBUG_MODE)
  {
    _leds.renderColumnSweep(_debugPixel, _debugSweepEnabled);
    _g4.setBrightness(0);
    return;
  }
  _leds.render(_effects, _brightness, now, _activeMode);
}
void LampController::update(uint32_t now)
{
  if (Config::COLUMN_SWEEP_DEBUG_MODE)
  {
    const InputEvents events = _input.update(now);
    if (events.shortPress)
    {
      _debugSweepEnabled = !_debugSweepEnabled;
      _leds.renderColumnSweep(_debugPixel, _debugSweepEnabled);
    }
    if (_debugSweepEnabled && (uint32_t)(now - _lastDebugStep) >= Config::EFFECT_STEP_MS)
    {
      _lastDebugStep = now;
      if (_debugPixel == 0)
        _debugDirection = 1;
      else if (_debugPixel >= Config::COLUMN_LED_COUNT - 1)
        _debugDirection = -1;
      _debugPixel = (uint16_t)(_debugPixel + _debugDirection);
      _leds.renderColumnSweep(_debugPixel, true);
    }
    return;
  }
  const InputEvents events = _input.update(now);
  if (!_effects.active() && events.buttonDown)
  {
    _brightnessHoldPending = true;
    _brightnessPreviewStartedAt = now;
    _brightnessPreviewPercent = 0;
  }
  if (events.longPress)
  {
    if (!_effects.active() && _brightnessHoldPending)
    {
      _brightnessPreviewActive = true;
      _brightnessHoldPending = false;
    }
    else if (_effects.active())
    {
      _activeMode = _activeMode == Config::LampMode::Mode1
                        ? Config::LampMode::Mode2
                        : Config::LampMode::Mode1;
    }
  }

  if (_brightnessPreviewActive)
  {
    _brightnessPreviewPercent = brightnessPreviewPercent(now - _brightnessPreviewStartedAt);
    if (_brightnessPreviewPercent >= 100)
    {
      _brightness = 255;
      _brightnessPreviewActive = false;
      _consumeButtonRelease = !events.buttonUp;
      _effects.onOffTrigger(now);
    }
    else if (events.buttonUp)
    {
      _brightness = (uint16_t)_brightnessPreviewPercent * 255 / 100;
      _brightnessPreviewActive = false;
      _effects.onOffTrigger(now);
    }
    else
    {
      _leds.renderBrightnessPreview(_brightnessPreviewPercent);
      _g4.setBrightness(0);
      return;
    }
  }
  else if (events.buttonUp && _consumeButtonRelease)
  {
    _consumeButtonRelease = false;
  }
  else if (events.shortPress && !_consumeButtonRelease)
  {
    _brightnessHoldPending = false;
    _effects.onOffTrigger(now);
  }

  if (events.brightnessSteps != 0)
  {
    const int16_t next = (int16_t)_brightness + events.brightnessSteps * Config::BRIGHTNESS_STEP;
    _brightness = (uint8_t)constrain(next, 0, 255);
  }
  _effects.update(now);
  _leds.render(_effects, _brightness, now, _activeMode);
  const uint8_t g4ScaleDivisor = _activeMode == Config::LampMode::Mode2 ? 10 : 1;
  const uint8_t g4 = _effects.active()
                         ? (uint32_t)_effects.hlPercent() * _brightness * Config::G4_MAX_BRIGHTNESS /
                               (100UL * 255UL * g4ScaleDivisor)
                         : 0;
  _g4.setBrightness(g4);
}
