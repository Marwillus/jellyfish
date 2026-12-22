#include "LampLifecycle.h"
#include "../config.h"

namespace {
uint16_t easeInCubicQ8(uint16_t progress) {
  const uint32_t squared = (uint32_t)progress * progress / 256;
  return (uint32_t)squared * progress / 256;
}

uint16_t easeOutCubicQ8(uint16_t progress) {
  const uint16_t inverse = 256 - progress;
  return 256 - easeInCubicQ8(inverse);
}

bool timeReached(uint32_t now, uint32_t scheduledAt) {
  return (int32_t)(now - scheduledAt) >= 0;
}
}

void LampLifecycle::begin(uint32_t now) {
  randomSeed(micros());
  _state = LampState::Off;
  _hlPercent = 0;
  _fadeStartPercent = 0;
  _stateStartedAt = now;
  _headFadeStartedAt = now;
  _headImpactLastUpdateAt = now;
  _columnDownStartedAt = now;
  _headFadeStarted = false;
  _headImpactBrightness = 0;
  _headImpactTriggered = false;
  _powerOnDropletPosition = 0.0f;
  _powerOnDropletActive = false;
  _dropletRunStarted = false;
  _dropletPulseTriggered[0] = false;
  _dropletPulseTriggered[1] = false;
  _dropletPulseStartedAt[0] = now;
  _dropletPulseStartedAt[1] = now;
  _impactBrightness = 0;
  _impactLastUpdateAt = now;
}

void LampLifecycle::onOffTrigger(uint32_t now) {
  if (_state == LampState::Off || _state == LampState::PoweringOff) {
    startPoweringOn(now);
  } else {
    startPoweringOff(now);
  }
}

void LampLifecycle::update(uint32_t now) {
  if (_headImpactBrightness > 0 && now - _headImpactLastUpdateAt >= Mode1EffectDetail::DROPLET_FRAME_INTERVAL_MS) {
    const uint32_t deltaMs = now - _headImpactLastUpdateAt;
    const uint16_t fade = (uint32_t)255 * deltaMs / Mode1EffectDetail::HLED_IMPACT_DIM_TIME_MS;
    _headImpactBrightness = fade >= _headImpactBrightness ? 0 : _headImpactBrightness - fade;
    _headImpactLastUpdateAt = now;
  }

  switch (_state) {
    case LampState::Off:
    case LampState::On:
      return;

    case LampState::PoweringOn: {
      const uint32_t columnElapsed = now - _stateStartedAt;
      if (columnElapsed >= Config::COLUMN_UP_TIME_MS) {
        _powerOnDropletPosition = Config::COLUMN_LED_COUNT - 1;
        _powerOnDropletActive = false;
        if (!_headImpactTriggered) {
          _headImpactBrightness = 255;
          _headImpactLastUpdateAt = _stateStartedAt + Config::COLUMN_UP_TIME_MS;
          _headImpactTriggered = true;
        }
      } else {
        const uint16_t progress = (uint32_t)columnElapsed * 256 / Config::COLUMN_UP_TIME_MS;
        const uint16_t eased = easeOutCubicQ8(progress);
        _powerOnDropletPosition = (float)(Config::COLUMN_LED_COUNT - 1) * eased / 256.0f;
        _powerOnDropletActive = true;
      }

      if (!_headFadeStarted && timeReached(now, _headFadeStartedAt)) {
        _headFadeStarted = true;
      }
      bool fadeUpDone = false;
      if (_headFadeStarted) {
        const uint32_t fadeElapsed = now - _headFadeStartedAt;
        if (fadeElapsed >= Config::HL_DIM_TIME_MS) {
          _hlPercent = Config::HL_ON_PERCENT;
          fadeUpDone = true;
        } else {
          const uint16_t progress = (uint32_t)fadeElapsed * 256 / Config::HL_DIM_TIME_MS;
          const uint16_t eased = easeInCubicQ8(progress);
          _hlPercent = (uint32_t)Config::HL_ON_PERCENT * eased / 256;
        }
      }
      if (columnElapsed >= Config::COLUMN_UP_TIME_MS && fadeUpDone) {
        _state = LampState::On;
      }
      break;
    }

    case LampState::PoweringOff: {
      const uint32_t fadeElapsed = now - _stateStartedAt;
      const bool fadeDone = _fadeStartPercent == 0 || fadeElapsed >= Config::HL_DIM_TIME_MS;
      if (fadeDone) {
        _hlPercent = 0;
      } else {
        _hlPercent = _fadeStartPercent - (uint32_t)_fadeStartPercent * fadeElapsed / Config::HL_DIM_TIME_MS;
      }

      if (timeReached(now, _columnDownStartedAt)) {
        if (!_dropletRunStarted) beginDropletRun(now);
      }
      const bool columnDownDone = _dropletRunStarted && updateDropletRun(now);
      if (fadeDone && columnDownDone) _state = LampState::Off;
      break;
    }
  }
}
