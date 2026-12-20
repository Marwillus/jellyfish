#include "Effects.h"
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

uint32_t startWithOffset(uint32_t previousEnd, int16_t offsetMs) {
  if (offsetMs >= 0) return previousEnd - (uint16_t)offsetMs;
  return previousEnd + (uint16_t)(-(int32_t)offsetMs);
}

bool timeReached(uint32_t now, uint32_t scheduledAt) {
  return (int32_t)(now - scheduledAt) >= 0;
}
}

void Effects::begin(uint32_t now) {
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

void Effects::startPoweringOn(uint32_t now) {
  _state = LampState::PoweringOn;
  _hlPercent = 0;
  _powerOnDropletPosition = 0.0f;
  _powerOnDropletActive = true;
  _stateStartedAt = now;
  _headFadeStartedAt = startWithOffset(now + Config::COLUMN_UP_TIME_MS,
                                       Config::HL_FADE_UP_START_OFFSET_MS);
  _headFadeStarted = false;
  _headImpactBrightness = 0;
  _headImpactTriggered = false;
  _impactBrightness = 0;
}

void Effects::startPoweringOff(uint32_t now) {
  _state = LampState::PoweringOff;
  _fadeStartPercent = _hlPercent;
  _stateStartedAt = now;
  const uint16_t fadeDuration = _fadeStartPercent == 0 ? 0 : Config::HL_DIM_TIME_MS;
  _columnDownStartedAt = startWithOffset(now + fadeDuration,
                                         Config::COLUMN_DOWN_START_OFFSET_MS);
  _powerOnDropletActive = false;
  _dropletRunStarted = false;
}

void Effects::spawnDroplet(Droplet& droplet, uint32_t now) {
  droplet.position = 0.0f;
  const long velocityCenti = random(Mode1EffectDetail::DROPLET_VELOCITY_MIN_CENTI_PX_S,
                                   (long)Mode1EffectDetail::DROPLET_VELOCITY_MAX_CENTI_PX_S + 1);
  droplet.velocity = velocityCenti / 100.0f;
  droplet.active = true;
  droplet.lastUpdateAt = now;
}

void Effects::beginDropletRun(uint32_t now) {
  _dropletRunStarted = true;
  _dropletPulseTriggered[0] = false;
  _dropletPulseTriggered[1] = false;
  _dropletRunStartedAt = now;
  _impactBrightness = 0;
  _impactLastUpdateAt = now;
  for (uint8_t i = 0; i < Mode1EffectDetail::DROPLET_COUNT; ++i) {
    Droplet& droplet = _droplets[i];
    droplet.position = 0.0f;
    droplet.velocity = 0.0f;
    droplet.active = false;
    droplet.lastUpdateAt = now;
    const uint16_t wait = i == 0 ? 0 : random(Mode1EffectDetail::DROPLET_SPAWN_MIN_MS,
                                               (long)Mode1EffectDetail::DROPLET_SPAWN_MAX_MS + 1);
    droplet.nextSpawnAt = now + wait;
  }
}

bool Effects::updateDropletRun(uint32_t now) {
  const bool spawnWindowOpen = now - _dropletRunStartedAt < Config::COLUMN_DOWN_TIME_MS;
  bool allFinished = !spawnWindowOpen;

  if (_impactBrightness > 0 && now - _impactLastUpdateAt >= Mode1EffectDetail::DROPLET_FRAME_INTERVAL_MS) {
    const uint32_t deltaMs = now - _impactLastUpdateAt;
    const uint16_t fade = (uint32_t)255 * deltaMs / Mode1EffectDetail::IMPACT_DIM_TIME_MS;
    _impactBrightness = fade >= _impactBrightness ? 0 : _impactBrightness - fade;
    _impactLastUpdateAt = now;
  }

  for (uint8_t i = 0; i < Mode1EffectDetail::DROPLET_COUNT; ++i) {
    Droplet& droplet = _droplets[i];
    if (!droplet.active && spawnWindowOpen &&
        timeReached(now, droplet.nextSpawnAt)) {
      spawnDroplet(droplet, now);
      if (i < 2 && !_dropletPulseTriggered[i]) {
        _dropletPulseTriggered[i] = true;
        _dropletPulseStartedAt[i] = now;
      }
    }

    if (droplet.active && now - droplet.lastUpdateAt >= Mode1EffectDetail::DROPLET_FRAME_INTERVAL_MS) {
      const uint32_t deltaMs = now - droplet.lastUpdateAt;
      const float dt = deltaMs / 1000.0f;
      droplet.lastUpdateAt = now;
      droplet.velocity += Mode1EffectDetail::DROPLET_GRAVITY_PX_S2 * dt;
      droplet.position += droplet.velocity * dt;
      if (droplet.position >= Config::COLUMN_LED_COUNT - 1) {
        droplet.position = Config::COLUMN_LED_COUNT - 1;
        droplet.active = false;
        _impactBrightness = 255;
        _impactLastUpdateAt = now;
        droplet.nextSpawnAt = now + random(Mode1EffectDetail::DROPLET_SPAWN_MIN_MS,
                                            (long)Mode1EffectDetail::DROPLET_SPAWN_MAX_MS + 1);
      }
    }
    if (droplet.active) allFinished = false;
  }
  if (_impactBrightness > 0) allFinished = false;
  return allFinished;
}

uint8_t Effects::dropletHeadPulsePercent(uint8_t dropletIndex, uint32_t now) const {
  if (dropletIndex >= 2 || !_dropletPulseTriggered[dropletIndex]) return 0;
  const uint32_t elapsed = now - _dropletPulseStartedAt[dropletIndex];
  if (elapsed >= Mode1EffectDetail::DROPLET_HLED_PULSE_TIME_MS) return 0;

  const uint32_t riseTime = Mode1EffectDetail::DROPLET_HLED_PULSE_RISE_MS;
  if (elapsed < riseTime) return (uint32_t)elapsed * 100 / riseTime;

  const uint32_t fadeTime = Mode1EffectDetail::DROPLET_HLED_PULSE_TIME_MS - riseTime;
  const uint32_t fadeElapsed = elapsed - riseTime;
  const uint32_t remaining = fadeTime - fadeElapsed;
  return (uint32_t)remaining * remaining * 100 / (fadeTime * fadeTime);
}

void Effects::onOffTrigger(uint32_t now) {
  if (_state == LampState::Off || _state == LampState::PoweringOff) {
    startPoweringOn(now);
  } else {
    startPoweringOff(now);
  }
}

void Effects::update(uint32_t now) {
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
          _hlPercent = (uint32_t)Config::HL_ON_PERCENT * fadeElapsed / Config::HL_DIM_TIME_MS;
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
