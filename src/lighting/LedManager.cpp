#include "LedManager.h"
#include "../config.h"
#include <math.h>

namespace
{
  constexpr uint16_t BLUE_TARGET_MIN_MS = 2500;
  constexpr uint16_t BLUE_TARGET_MAX_MS = 6000;
  void addChannel(float &channel, uint8_t value, float amount)
  {
    channel += value * amount;
    if (channel > 255.0f)
      channel = 255.0f;
  }

  bool timeReached(uint32_t now, uint32_t scheduledAt)
  {
    return (int32_t)(now - scheduledAt) >= 0;
  }
}

void LedManager::begin()
{
  _column.begin();
  _head.begin();
  _column.clear();
  _head.clear();
  _column.show();
  _head.show();
}

void LedManager::updateOceanGlow(uint32_t now)
{
  if (!_oceanInitialized)
  {
    _bluePosition = (Config::HEAD_LED_COUNT - 1) / 2.0f;
    _blueTargetPosition = _bluePosition;
    _lastOceanUpdateAt = now;
    _nextBlueTargetAt = now;
    _oceanInitialized = true;
  }

  if (timeReached(now, _nextBlueTargetAt))
  {
    _blueTargetPosition = random(0, Config::HEAD_LED_COUNT * 100) / 100.0f;
    const uint16_t wait = random(BLUE_TARGET_MIN_MS,
                                 (long)BLUE_TARGET_MAX_MS + 1);
    _nextBlueTargetAt = now + wait;
  }

  const uint32_t deltaMs = now - _lastOceanUpdateAt;
  _lastOceanUpdateAt = now;
  float blend = deltaMs / 1000.0f * Config::HLED_BLUE_MOVE_RATE_PER_S;
  if (blend > 1.0f)
    blend = 1.0f;
  _bluePosition += (_blueTargetPosition - _bluePosition) * blend;
}

void LedManager::render(const Effects &effects, uint8_t userBrightness, uint32_t now, Config::LampMode mode)
{
  _column.clear();
  _head.clear();
  if (mode == Config::LampMode::Mode2) updateOceanGlow(now);
  const uint8_t ledLimit = (uint16_t)userBrightness * Config::LED_MAX_BRIGHTNESS / 255;

  if (effects.powerOnDropletActive())
  {
    const AnimationColor color = effects.powerOnColor();
    const float position = effects.powerOnDropletPosition();
    for (uint16_t pixel = 0; pixel < Config::COLUMN_LED_COUNT; ++pixel)
    {
      float red = 0.0f;
      float green = 0.0f;
      float blue = 0.0f;
      float white = 0.0f;
      const float trailDistance = position - pixel;
      if (trailDistance >= 0.0f && trailDistance <= Mode1EffectDetail::DROPLET_TRAIL_LENGTH_PX)
      {
        const float trail = 1.0f - (trailDistance / Mode1EffectDetail::DROPLET_TRAIL_LENGTH_PX) * (220.0f / 255.0f);
        addChannel(red, color.r, trail);
        addChannel(green, color.g, trail);
        addChannel(blue, color.b, trail);
        addChannel(white, color.w, trail);
      }
      const float headDistance = fabsf(position - pixel);
      if (headDistance < 1.0f)
      {
        const float head = 1.0f - headDistance;
        addChannel(red, color.r, head);
        addChannel(green, color.g, head);
        addChannel(blue, color.b, head);
        addChannel(white, color.w, head);
      }
      _column.setPixelColor(pixel, _column.Color(
                                       (uint8_t)(red * ledLimit / 255),
                                       (uint8_t)(green * ledLimit / 255),
                                       (uint8_t)(blue * ledLimit / 255),
                                       (uint8_t)(white * ledLimit / 255)));
    }
  }

  if (effects.dropletAnimationActive())
  {
    const AnimationColor color = effects.powerOffColor();
    const Droplet *droplets = effects.droplets();
    for (uint16_t pixel = 0; pixel < Config::COLUMN_LED_COUNT; ++pixel)
    {
      float red = 0.0f;
      float green = 0.0f;
      float blue = 0.0f;
      float white = 0.0f;
      const float distanceFromTop = (Config::COLUMN_LED_COUNT - 1) - pixel;

      for (uint8_t d = 0; d < Mode1EffectDetail::DROPLET_COUNT; ++d)
      {
        const Droplet &drop = droplets[d];
        if (drop.active)
        {
          const float trailDistance = drop.position - distanceFromTop;
          if (trailDistance >= 0.0f && trailDistance <= Mode1EffectDetail::DROPLET_TRAIL_LENGTH_PX)
          {
            const float trail = 1.0f - (trailDistance / Mode1EffectDetail::DROPLET_TRAIL_LENGTH_PX) * (220.0f / 255.0f);
            addChannel(red, color.r, trail);
            addChannel(green, color.g, trail);
            addChannel(blue, color.b, trail);
            addChannel(white, color.w, trail);
          }

          const float headDistance = fabsf(drop.position - distanceFromTop);
          if (headDistance < 1.0f)
          {
            const float head = 1.0f - headDistance;
            addChannel(red, color.r, head);
            addChannel(green, color.g, head);
            addChannel(blue, color.b, head);
            addChannel(white, color.w, head);
          }
        }
      }

      if (pixel == 0 && effects.impactBrightness() > 0)
      {
        const AnimationColor color = effects.powerOffColor();
        const float impact = effects.impactBrightness() / 255.0f;
        addChannel(red, color.r, impact);
        addChannel(green, color.g, impact);
        addChannel(blue, color.b, impact);
        addChannel(white, color.w, impact);
      }

      _column.setPixelColor(pixel, _column.Color(
                                       (uint8_t)(red * ledLimit / 255),
                                       (uint8_t)(green * ledLimit / 255),
                                       (uint8_t)(blue * ledLimit / 255),
                                       (uint8_t)(white * ledLimit / 255)));
    }
  }

  const uint8_t headLevel = (uint16_t)effects.hlPercent() * ledLimit / 100;
  const float baseScale = headLevel / 255.0f;
  const AnimationColor impactColor = effects.powerOnColor();
  for (uint16_t i = 0; i < Config::HEAD_LED_COUNT; ++i)
  {
    float red = Config::HLED_BASE_COLOR.r * baseScale;
    float green = Config::HLED_BASE_COLOR.g * baseScale;
    float blue = Config::HLED_BASE_COLOR.b * baseScale;
    float white = Config::HLED_BASE_COLOR.w * baseScale;

    float distance = fabsf((float)i - _bluePosition);
    const float wrapDistance = Config::HEAD_LED_COUNT - distance;
    if (wrapDistance < distance)
      distance = wrapDistance;
    if (mode == Config::LampMode::Mode2)
    {
      const float intensity = expf(-(distance * distance) / Config::HLED_BLUE_PATCH_SIGMA_SQ);
      const float patchAmount = intensity * Config::HLED_BLUE_PATCH_MAX_INTENSITY / 255.0f * baseScale;
      const AnimationColor onColor = effects.onColor();
      addChannel(red, onColor.r, patchAmount);
      addChannel(green, onColor.g, patchAmount);
      addChannel(blue, onColor.b, patchAmount);
      addChannel(white, onColor.w, patchAmount);
    }

    const float impactScale = (ledLimit / 255.0f) * (effects.headImpactBrightness() / 255.0f);
    addChannel(red, impactColor.r, impactScale);
    addChannel(green, impactColor.g, impactScale);
    addChannel(blue, impactColor.b, impactScale);
    addChannel(white, impactColor.w, impactScale);

    const uint16_t combinedPulsePercent = effects.dropletHeadPulsePercent(0, now) +
        effects.dropletHeadPulsePercent(1, now);
    const float dropPulseScale = (ledLimit / 255.0f) *
        (combinedPulsePercent / 100.0f) *
        (Mode1EffectDetail::DROPLET_HLED_PULSE_STRENGTH_PERCENT / 100.0f);
    addChannel(red, Config::HLED_BASE_COLOR.r, dropPulseScale);
    addChannel(green, Config::HLED_BASE_COLOR.g, dropPulseScale);
    addChannel(blue, Config::HLED_BASE_COLOR.b, dropPulseScale);
    addChannel(white, Config::HLED_BASE_COLOR.w, dropPulseScale);

    _head.setPixelColor(i, _head.Color((uint8_t)red, (uint8_t)green, (uint8_t)blue, (uint8_t)white));
  }

  _column.show();
  _head.show();
}

void LedManager::renderColumnSweep(uint16_t pixel, bool enabled)
{
  _column.clear();
  _head.clear();
  if (enabled && pixel < Config::COLUMN_LED_COUNT)
  {
    const uint8_t level = Config::LED_MAX_BRIGHTNESS;
    _column.setPixelColor(pixel, _column.Color(level, 0, level, 0));
  }
  _column.show();
  _head.show();
}

void LedManager::renderBrightnessPreview(uint8_t percent)
{
  _column.clear();
  _head.clear();
  if (percent > 100) percent = 100;
  const float maxPixel = Config::COLUMN_LED_COUNT > 1 ? Config::COLUMN_LED_COUNT - 1.0f : 1.0f;
  const AnimationColor color = Config::ANIMATION_COLOR;
  uint8_t maxChannel = color.r;
  if (color.g > maxChannel) maxChannel = color.g;
  if (color.b > maxChannel) maxChannel = color.b;
  if (color.w > maxChannel) maxChannel = color.w;
  const float colorScale = maxChannel == 0 ? 0.0f : (float)Config::BRIGHTNESS_PREVIEW_LEVEL / maxChannel;

  for (uint16_t pixel = 0; pixel < Config::COLUMN_LED_COUNT; ++pixel)
  {
    // The control point sits between the original steep curve and a straight line.
    const float normalizedPixel = pixel / maxPixel;
    const float t = (sqrtf(1.0f + 8.0f * normalizedPixel) - 1.0f) * 0.5f;
    const float curveBrightness = 100.0f - 135.0f * t + 45.0f * t * t;
    const float brightness = constrain(curveBrightness + percent - 100.0f, 0.0f, 100.0f);
    const float scale = colorScale * brightness / 100.0f;
    _column.setPixelColor(pixel, _column.Color(
        (uint8_t)(color.r * scale + 0.5f),
        (uint8_t)(color.g * scale + 0.5f),
        (uint8_t)(color.b * scale + 0.5f),
        (uint8_t)(color.w * scale + 0.5f)));
  }
  _column.show();
  _head.show();
}
