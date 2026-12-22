#include "OceanPatchEffect.h"
#include "../../config.h"
#include <math.h>
namespace {
constexpr uint16_t BLUE_TARGET_MIN_MS=2500, BLUE_TARGET_MAX_MS=6000;
bool timeReached(uint32_t now,uint32_t scheduledAt) { return (int32_t)(now-scheduledAt)>=0; }
}

void OceanPatchEffect::update(uint32_t now)
{
  if (!_initialized)
  {
    _position = (Config::HEAD_LED_COUNT - 1) / 2.0f;
    _targetPosition = _position;
    _lastUpdateAt = now;
    _nextTargetAt = now;
    _initialized = true;
  }

  if (timeReached(now, _nextTargetAt))
  {
    _targetPosition = random(0, Config::HEAD_LED_COUNT * 100) / 100.0f;
    const uint16_t wait = random(BLUE_TARGET_MIN_MS,
                                 (long)BLUE_TARGET_MAX_MS + 1);
    _nextTargetAt = now + wait;
  }

  const uint32_t deltaMs = now - _lastUpdateAt;
  _lastUpdateAt = now;
  float blend = deltaMs / 1000.0f * Config::HLED_BLUE_MOVE_RATE_PER_S;
  if (blend > 1.0f)
    blend = 1.0f;
  _position += (_targetPosition - _position) * blend;
}

AnimationColor OceanPatchEffect::headPatch(uint16_t pixel, float baseScale, const LampLifecycle& effects) const {
  float distance = fabsf((float)pixel - _position);
  const float wrapDistance = Config::HEAD_LED_COUNT - distance;
  if (wrapDistance < distance) distance = wrapDistance;
  const float intensity = expf(-(distance * distance) / Config::HLED_BLUE_PATCH_SIGMA_SQ);
  const float patchAmount = intensity * Config::HLED_BLUE_PATCH_MAX_INTENSITY / 255.0f * baseScale;
  const AnimationColor onColor = effects.onColor();
  return {(uint8_t)(onColor.r * patchAmount), (uint8_t)(onColor.g * patchAmount),
          (uint8_t)(onColor.b * patchAmount), (uint8_t)(onColor.w * patchAmount)};
}
