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

uint8_t LampController::updateModeChangeFade(uint32_t now)
{
  if (!_modeChangeActive) return 100;
  const uint32_t elapsed = now - _modeChangeStartedAt;
  const uint32_t total = Config::MODE_CHANGE_FADE_TIME_MS;
  const uint32_t half = total / 2;
  if (elapsed >= total)
  {
    _activeMode = _pendingMode;
    _modeChangeActive = false;
    _modeChangeJustFinished = true;
    return 100;
  }
  if (elapsed >= half)
  {
    _activeMode = _pendingMode;
    return (uint32_t)(elapsed - half) * 100 / half;
  }
  return 100 - (uint32_t)elapsed * 100 / half;
}

uint16_t LampController::modeChangeColumnKeepFrom(uint32_t now) const
{
  if (!_modeChangeActive) return 0;
  const uint32_t elapsed = now - _modeChangeStartedAt;
  const uint32_t half = Config::MODE_CHANGE_FADE_TIME_MS / 2;
  const uint16_t count = Config::COLUMN_LED_COUNT;
  if (elapsed < half) return (uint32_t)elapsed * count / half;
  if (elapsed < Config::MODE_CHANGE_FADE_TIME_MS)
  {
    const uint16_t revealed = (uint32_t)(elapsed - half) * count / half;
    return count - revealed;
  }
  return 0;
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
      if (!_modeChangeActive)
      {
        _pendingMode = _activeMode == Config::LampMode::Mode1
                           ? Config::LampMode::Mode2
                           : Config::LampMode::Mode1;
        _modeChangeStartedAt = now;
        _modeChangeActive = true;
      }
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
  const uint8_t modeFadePercent = updateModeChangeFade(now);
  const uint8_t outputBrightness = (uint16_t)_brightness * modeFadePercent / 100;
  const bool modeTransitionFrame = _modeChangeActive || _modeChangeJustFinished;
  const uint16_t columnKeepFrom = modeChangeColumnKeepFrom(now);
  const bool forceModeFrame = modeFadePercent == 0 || _modeChangeJustFinished;
  _leds.render(_effects, _brightness, now, _activeMode, modeFadePercent,
               columnKeepFrom, modeTransitionFrame, forceModeFrame);
  _modeChangeJustFinished = false;
  const uint8_t g4ScaleDivisor = _activeMode == Config::LampMode::Mode2 ? 8 : 1;
  const uint8_t g4 = _effects.active()
                         ? (uint32_t)_effects.hlPercent() * outputBrightness * Config::G4_MAX_BRIGHTNESS /
                               (100UL * 255UL * g4ScaleDivisor)
                         : 0;
  _g4.setBrightness(g4);
}
