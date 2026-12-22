#include "../LampLifecycle.h"
#include "../../config.h"

namespace {
uint32_t startWithOffset(uint32_t previousEnd, int16_t offsetMs) {
  if (offsetMs >= 0) return previousEnd - (uint16_t)offsetMs;
  return previousEnd + (uint16_t)(-(int32_t)offsetMs);
}
bool timeReached(uint32_t now, uint32_t scheduledAt) {
  return (int32_t)(now - scheduledAt) >= 0;
}
}

void LampLifecycle::startPoweringOff(uint32_t now) {
  _state = LampState::PoweringOff;
  _fadeStartPercent = _hlPercent;
  _stateStartedAt = now;
  const uint16_t fadeDuration = _fadeStartPercent == 0 ? 0 : Config::HL_DIM_TIME_MS;
  _columnDownStartedAt = startWithOffset(now + fadeDuration,
                                         Config::COLUMN_DOWN_START_OFFSET_MS);
  _powerOnDropletActive = false;
  _dropletRunStarted = false;
}

void LampLifecycle::spawnDroplet(Droplet& droplet, uint32_t now) {
  droplet.position = 0.0f;
  const long velocityCenti = random(Mode1EffectDetail::DROPLET_VELOCITY_MIN_CENTI_PX_S,
                                   (long)Mode1EffectDetail::DROPLET_VELOCITY_MAX_CENTI_PX_S + 1);
  droplet.velocity = velocityCenti / 100.0f;
  droplet.active = true;
  droplet.lastUpdateAt = now;
}

void LampLifecycle::beginDropletRun(uint32_t now) {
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

bool LampLifecycle::updateDropletRun(uint32_t now) {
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

uint8_t LampLifecycle::dropletHeadPulsePercent(uint8_t dropletIndex, uint32_t now) const {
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

