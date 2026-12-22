#include "../LampLifecycle.h"
#include "../../config.h"

namespace {
uint32_t startWithOffset(uint32_t previousEnd, int16_t offsetMs) {
  if (offsetMs >= 0) return previousEnd - (uint16_t)offsetMs;
  return previousEnd + (uint16_t)(-(int32_t)offsetMs);
}
}

void LampLifecycle::startPoweringOn(uint32_t now) {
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

