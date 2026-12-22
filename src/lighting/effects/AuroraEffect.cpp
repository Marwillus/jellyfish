#include "AuroraEffect.h"
#include "../../config.h"
#include <math.h>
namespace {
constexpr uint8_t AURORA_CUTOFF_LOW_MIN_PERCENT=30, AURORA_CUTOFF_LOW_MAX_PERCENT=40;
constexpr uint8_t AURORA_CUTOFF_HIGH_MIN_PERCENT=50, AURORA_CUTOFF_HIGH_MAX_PERCENT=75;
constexpr uint8_t AURORA_CUTOFF_SOFT_WIDTH_PX=5, AURORA_CUTOFF_IRREGULARITY_PX=4;
constexpr uint16_t AURORA_CUTOFF_DRIFT_MIN_MS=8000, AURORA_CUTOFF_DRIFT_MAX_MS=14000;
  uint8_t smoothNoiseFraction(uint8_t value)
  {
    const uint16_t squared = (uint16_t)value * value / 255;
    const uint16_t slope = 765 - (uint16_t)2 * value;
    return (uint32_t)squared * slope / 255;
  }

  uint8_t noiseCell(uint32_t x, uint32_t y)
  {
    uint32_t value = x * 0x9E3779B1UL + y * 0x85EBCA77UL + 0xC2B2AE3DUL;
    value ^= value >> 16;
    value *= 0x7FEB352DUL;
    value ^= value >> 15;
    value *= 0x846CA68BUL;
    value ^= value >> 16;
    return value >> 24;
  }

  uint8_t lerp8(uint8_t from, uint8_t to, uint8_t amount)
  {
    return from + ((int32_t)to - from) * amount / 255;
  }

  uint8_t noise8(uint32_t x, uint32_t y)
  {
    constexpr uint8_t gridSize = 64;
    const uint32_t xCell = x / gridSize;
    const uint32_t yCell = y / gridSize;
    const uint8_t xBlend = smoothNoiseFraction(x % gridSize * 255 / gridSize);
    const uint8_t yBlend = smoothNoiseFraction(y % gridSize * 255 / gridSize);

    const uint8_t top = lerp8(noiseCell(xCell, yCell), noiseCell(xCell + 1, yCell), xBlend);
    const uint8_t bottom = lerp8(noiseCell(xCell, yCell + 1), noiseCell(xCell + 1, yCell + 1), xBlend);
    return lerp8(top, bottom, yBlend);
  }

  AnimationColor auroraPaletteColor(uint8_t index)
  {
    uint8_t startIndex;
    uint8_t endIndex;
    AnimationColor startColor;
    AnimationColor endColor;
    if (index < 64)
    {
      startIndex = 0; endIndex = 64;
      startColor = {2, 6, 14, 0}; endColor = {0, 90, 55, 0};
    }
    else if (index < 140)
    {
      startIndex = 64; endIndex = 140;
      startColor = {0, 90, 55, 0}; endColor = {10, 235, 130, 0};
    }
    else if (index < 205)
    {
      startIndex = 140; endIndex = 205;
      startColor = {10, 235, 130, 0}; endColor = {20, 175, 210, 0};
    }
    else
    {
      startIndex = 205; endIndex = 255;
      startColor = {20, 175, 210, 0}; endColor = {130, 35, 185, 0};
    }

    const uint8_t blend = (uint32_t)(index - startIndex) * 255 / (endIndex - startIndex);
    return {
      lerp8(startColor.r, endColor.r, blend),
      lerp8(startColor.g, endColor.g, blend),
      lerp8(startColor.b, endColor.b, blend),
      0
    };
  }

  uint8_t scaledAuroraChannel(uint8_t color, uint8_t envelope, uint8_t ledLimit)
  {
    const uint32_t scaled = (uint32_t)color * envelope * ledLimit;
    return (scaled + 32512) / 65025;
  }



}

void AuroraEffect::updateCutoff(uint32_t now)
{
  if (!_cutoffInitialized)
  {
    _cutoffFrom = random(AURORA_CUTOFF_LOW_MIN_PERCENT,
                               AURORA_CUTOFF_LOW_MAX_PERCENT + 1) * Config::COLUMN_LED_COUNT / 100.0f;
    _cutoffTarget = random(AURORA_CUTOFF_HIGH_MIN_PERCENT,
                                 AURORA_CUTOFF_HIGH_MAX_PERCENT + 1) * Config::COLUMN_LED_COUNT / 100.0f;
    _cutoffPosition = _cutoffFrom;
    _cutoffStartedAt = now;
    _cutoffDurationMs = random(AURORA_CUTOFF_DRIFT_MIN_MS,
                                     AURORA_CUTOFF_DRIFT_MAX_MS + 1);
    _cutoffNextHigh = false;
    _cutoffInitialized = true;
  }

  uint32_t elapsed = now - _cutoffStartedAt;
  if (elapsed >= _cutoffDurationMs)
  {
    _cutoffFrom = _cutoffTarget;
    if (_cutoffNextHigh)
    {
      _cutoffTarget = random(AURORA_CUTOFF_HIGH_MIN_PERCENT,
                                   AURORA_CUTOFF_HIGH_MAX_PERCENT + 1) * Config::COLUMN_LED_COUNT / 100.0f;
    }
    else
    {
      _cutoffTarget = random(AURORA_CUTOFF_LOW_MIN_PERCENT,
                                   AURORA_CUTOFF_LOW_MAX_PERCENT + 1) * Config::COLUMN_LED_COUNT / 100.0f;
    }
    _cutoffNextHigh = !_cutoffNextHigh;
    _cutoffStartedAt = now;
    _cutoffDurationMs = random(AURORA_CUTOFF_DRIFT_MIN_MS,
                                     AURORA_CUTOFF_DRIFT_MAX_MS + 1);
    elapsed = 0;
  }

  const float progress = (float)elapsed / _cutoffDurationMs;
  const float eased = progress * progress * (3.0f - 2.0f * progress);
  _cutoffPosition = _cutoffFrom +
      (_cutoffTarget - _cutoffFrom) * eased;
}

void AuroraEffect::render(Adafruit_NeoPixel& column, uint8_t ledLimit, uint32_t now) {
  updateCutoff(now);
    const uint32_t colorTime = now / 18;
    const uint32_t swayTime = now / 7;
    for (uint16_t pixel = 0; pixel < Config::COLUMN_LED_COUNT; ++pixel)
    {
      const uint8_t colorNoise = noise8(pixel * 22, colorTime);
      const uint8_t waveNoise = noise8(pixel * 45 + 10000, swayTime);
      const uint8_t paletteIndex = colorNoise > 20 ? colorNoise - 20 : 0;
      const AnimationColor color = auroraPaletteColor(paletteIndex);
      uint16_t envelope = (uint16_t)waveNoise * waveNoise / 255 + 24;
      if (envelope > 255) envelope = 255;
      const uint8_t edgeNoise = noise8(pixel * 18 + 19000, now / 250);
      const float edgeJitter = ((int16_t)edgeNoise - 128) *
          AURORA_CUTOFF_IRREGULARITY_PX / 128.0f;
      const float localZeroThreshold = constrain(
          _cutoffPosition + edgeJitter,
          Config::COLUMN_LED_COUNT * AURORA_CUTOFF_LOW_MIN_PERCENT / 100.0f,
          Config::COLUMN_LED_COUNT * AURORA_CUTOFF_HIGH_MAX_PERCENT / 100.0f);
      const float aboveThreshold = pixel - localZeroThreshold;
      float cutoffMask = 0.0f;
      if (aboveThreshold > 0.0f)
      {
        const float fade = aboveThreshold / AURORA_CUTOFF_SOFT_WIDTH_PX;
        cutoffMask = fade >= 1.0f ? 1.0f : fade * fade * (3.0f - 2.0f * fade);
      }
      envelope = (uint16_t)(envelope * cutoffMask + 0.5f);
      column.setPixelColor(pixel, column.Color(
          scaledAuroraChannel(color.r, envelope, ledLimit),
          scaledAuroraChannel(color.g, envelope, ledLimit),
          scaledAuroraChannel(color.b, envelope, ledLimit),
          0));
    }
}

