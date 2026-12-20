#include "LedManager.h"
#include "../config.h"
#include <math.h>

namespace
{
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
    const uint16_t wait = random(Config::HLED_BLUE_TARGET_MIN_MS,
                                 (long)Config::HLED_BLUE_TARGET_MAX_MS + 1);
    _nextBlueTargetAt = now + wait;
  }

  const uint32_t deltaMs = now - _lastOceanUpdateAt;
  _lastOceanUpdateAt = now;
  float blend = deltaMs / 1000.0f * Config::HLED_BLUE_MOVE_RATE_PER_S;
  if (blend > 1.0f)
    blend = 1.0f;
  _bluePosition += (_blueTargetPosition - _bluePosition) * blend;
}

void LedManager::render(const Effects &effects, uint8_t userBrightness, uint32_t now)
{
  _column.clear();
  _head.clear();
  updateOceanGlow(now);
  const uint8_t ledLimit = (uint16_t)userBrightness * Config::LED_MAX_BRIGHTNESS / 255;

  if (effects.powerOnDropletActive())
  {
    const float position = effects.powerOnDropletPosition();
    for (uint16_t pixel = 0; pixel < Config::COLUMN_LED_COUNT; ++pixel)
    {
      float red = 0.0f;
      float green = 0.0f;
      float blue = 0.0f;
      float white = 0.0f;
      const float trailDistance = position - pixel;
      if (trailDistance >= 0.0f && trailDistance <= Config::DROPLET_TRAIL_LENGTH_PX)
      {
        const float trail = 1.0f - (trailDistance / Config::DROPLET_TRAIL_LENGTH_PX) * (220.0f / 255.0f);
        addChannel(green, 35, trail);
        addChannel(blue, 100, trail);
      }
      const float headDistance = fabsf(position - pixel);
      if (headDistance < 1.0f)
      {
        const float head = 1.0f - headDistance;
        addChannel(red, 150, head);
        addChannel(green, 220, head);
        addChannel(blue, 255, head);
        addChannel(white, 40, head);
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
    const Droplet *droplets = effects.droplets();
    for (uint16_t pixel = 0; pixel < Config::COLUMN_LED_COUNT; ++pixel)
    {
      float red = 0.0f;
      float green = 0.0f;
      float blue = 0.0f;
      float white = 0.0f;
      const float distanceFromTop = (Config::COLUMN_LED_COUNT - 1) - pixel;

      for (uint8_t d = 0; d < Config::DROPLET_COUNT; ++d)
      {
        const Droplet &drop = droplets[d];
        if (drop.active)
        {
          const float trailDistance = drop.position - distanceFromTop;
          if (trailDistance >= 0.0f && trailDistance <= Config::DROPLET_TRAIL_LENGTH_PX)
          {
            const float trail = 1.0f - (trailDistance / Config::DROPLET_TRAIL_LENGTH_PX) * (220.0f / 255.0f);
            addChannel(green, 35, trail);
            addChannel(blue, 100, trail);
          }

          const float headDistance = fabsf(drop.position - distanceFromTop);
          if (headDistance < 1.0f)
          {
            const float head = 1.0f - headDistance;
            addChannel(red, 150, head);
            addChannel(green, 220, head);
            addChannel(blue, 255, head);
            addChannel(white, 40, head);
          }
        }
      }

      if (pixel == 0 && effects.impactBrightness() > 0)
      {
        const float impact = effects.impactBrightness() / 255.0f;
        addChannel(red, 150, impact);
        addChannel(green, 220, impact);
        addChannel(blue, 255, impact);
        addChannel(white, 40, impact);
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
  for (uint16_t i = 0; i < Config::HEAD_LED_COUNT; ++i)
  {
    float red = Config::HLED_BASE_R * baseScale;
    float green = Config::HLED_BASE_G * baseScale;
    float blue = Config::HLED_BASE_B * baseScale;
    float white = Config::HLED_BASE_W * baseScale;

    float distance = fabsf((float)i - _bluePosition);
    const float wrapDistance = Config::HEAD_LED_COUNT - distance;
    if (wrapDistance < distance)
      distance = wrapDistance;
    const float intensity = expf(-(distance * distance) / Config::HLED_BLUE_PATCH_SIGMA_SQ);
    const float blueAmount = intensity * Config::HLED_BLUE_PATCH_MAX_INTENSITY / 255.0f * baseScale;
    addChannel(green, Config::HLED_BLUE_PATCH_G, blueAmount);
    addChannel(blue, Config::HLED_BLUE_PATCH_B, blueAmount);

    const float impactScale = (ledLimit / 255.0f) * (effects.headImpactBrightness() / 255.0f);
    addChannel(red, 150, impactScale);
    addChannel(green, 220, impactScale);
    addChannel(blue, 255, impactScale);
    addChannel(white, 40, impactScale);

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
  const float edgePosition = (float)Config::COLUMN_LED_COUNT * percent / 100.0f;
  const float glowSigma = 0.9f;
  for (uint16_t pixel = 0; pixel < Config::COLUMN_LED_COUNT; ++pixel)
  {
    const float covered = edgePosition - pixel;
    float levelScale = covered >= 1.0f ? 1.0f : (covered > 0.0f ? covered : 0.0f);

    // A soft glow extends ahead of the fractional fill edge and blends into the lit trail.
    const float ahead = (float)pixel - edgePosition;
    if (ahead >= 0.0f)
    {
      const float glow = expf(-(ahead * ahead) / (2.0f * glowSigma * glowSigma));
      if (glow > levelScale)
        levelScale = glow;
    }

    const uint8_t white = (uint8_t)(Config::BRIGHTNESS_PREVIEW_WHITE_LEVEL * levelScale + 0.5f);
    _column.setPixelColor(pixel, _column.Color(0, white, 0, white));
  }
  _column.show();
  _head.show();
}
