#include "LedOutput.h"
#include "modes/Mode1.h"
#include "modes/Mode2.h"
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

}

void LedOutput::begin()
{
  _column.begin();
  _head.begin();
  _column.clear();
  _head.clear();
  _column.show();
  _head.show();
}

void LedOutput::render(const LampLifecycle &effects, uint8_t userBrightness, uint32_t now, Config::LampMode mode,
                       uint8_t hlFadePercent, uint16_t columnKeepFrom, bool modeTransition, bool forceModeFrame)
{
  const uint16_t mode2FrameInterval = modeTransition ? 10 : 20;
  if (!forceModeFrame && mode == Config::LampMode::Mode2 && _mode2FrameRendered &&
      (uint32_t)(now - _lastMode2FrameAt) < mode2FrameInterval) return;
  if (mode == Config::LampMode::Mode2) {
    _lastMode2FrameAt = now;
    _mode2FrameRendered = true;
  }
  _column.clear();
  _head.clear();
  LampMode& modeEffects = mode == Config::LampMode::Mode2 ? static_cast<LampMode&>(_mode2) : static_cast<LampMode&>(_mode1);
  modeEffects.update(now);
  const ModePalette palette = modeEffects.palette();
  const AnimationColor headBaseColor = modeEffects.headBaseColor(effects.state());
  const uint8_t columnLedLimit = (uint16_t)userBrightness * Config::LED_MAX_BRIGHTNESS / 255;
  const uint8_t headLedLimit = (uint16_t)columnLedLimit * hlFadePercent / 100;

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
                                       (uint8_t)(red * columnLedLimit / 255),
                                       (uint8_t)(green * columnLedLimit / 255),
                                       (uint8_t)(blue * columnLedLimit / 255),
                                       (uint8_t)(white * columnLedLimit / 255)));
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
                                       (uint8_t)(red * columnLedLimit / 255),
                                       (uint8_t)(green * columnLedLimit / 255),
                                       (uint8_t)(blue * columnLedLimit / 255),
                                       (uint8_t)(white * columnLedLimit / 255)));
    }
  }

  if (effects.state() == LampState::On) modeEffects.renderColumnOn(_column, columnLedLimit, now);

  const uint8_t headLevel = (uint16_t)effects.hlPercent() * headLedLimit / 100;
  const float baseScale = headLevel / 255.0f;
  const AnimationColor impactColor = effects.powerOnColor();
  for (uint16_t i = 0; i < Config::HEAD_LED_COUNT; ++i)
  {
    float red = headBaseColor.r * baseScale;
    float green = headBaseColor.g * baseScale;
    float blue = headBaseColor.b * baseScale;
    float white = headBaseColor.w * baseScale;

    const AnimationColor patch = modeEffects.headPatch(i, baseScale, palette);
    addChannel(red, patch.r, 1.0f);
    addChannel(green, patch.g, 1.0f);
    addChannel(blue, patch.b, 1.0f);
    addChannel(white, patch.w, 1.0f);

    const float impactScale = (headLedLimit / 255.0f) * (effects.headImpactBrightness() / 255.0f);
    addChannel(red, impactColor.r, impactScale);
    addChannel(green, impactColor.g, impactScale);
    addChannel(blue, impactColor.b, impactScale);
    addChannel(white, impactColor.w, impactScale);

    const uint16_t combinedPulsePercent = effects.dropletHeadPulsePercent(0, now) +
        effects.dropletHeadPulsePercent(1, now);
    const float dropPulseScale = (headLedLimit / 255.0f) *
        (combinedPulsePercent / 100.0f) *
        (Mode1EffectDetail::DROPLET_HLED_PULSE_STRENGTH_PERCENT / 100.0f);
    addChannel(red, Config::HLED_BASE_COLOR.r, dropPulseScale);
    addChannel(green, Config::HLED_BASE_COLOR.g, dropPulseScale);
    addChannel(blue, Config::HLED_BASE_COLOR.b, dropPulseScale);
    addChannel(white, Config::HLED_BASE_COLOR.w, dropPulseScale);

    _head.setPixelColor(i, _head.Color((uint8_t)red, (uint8_t)green, (uint8_t)blue, (uint8_t)white));
  }

  if (columnKeepFrom > Config::COLUMN_LED_COUNT) columnKeepFrom = Config::COLUMN_LED_COUNT;
  for (uint16_t pixel = 0; pixel < columnKeepFrom; ++pixel) _column.setPixelColor(pixel, 0);
  _column.show();
  _head.show();
}

void LedOutput::renderColumnSweep(uint16_t pixel, bool enabled)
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

void LedOutput::renderBrightnessPreview(uint8_t percent)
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
