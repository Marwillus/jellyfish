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
}

void Effects::begin(uint32_t now) {
  _stage = Mode1Stage::Off;
  _curveOriginQ8 = 0;
  _hlPercent = 0;
  _stageStartedAt = now;
}

void Effects::startColumnRising(uint32_t now) {
  _stage = Mode1Stage::ColumnRising;
  _hlPercent = 0;
  _curveOriginQ8 = -(int32_t)Config::WIDTH_CURVE * 256L;
  _stageStartedAt = now;
}

void Effects::startHeadFadeUp(uint32_t now) {
  _stage = Mode1Stage::HeadFadingUp;
  _hlPercent = 0;
  _stageStartedAt = now;
}

void Effects::startAnimateOut(uint32_t now) {
  _stage = Mode1Stage::AnimateOut;
  _fadeStartPercent = _hlPercent;
  _curveOriginQ8 = (int32_t)Config::COLUMN_LED_COUNT * 256L;
  _stageStartedAt = now;
}

void Effects::onOffTrigger(uint32_t now) {
  if (_stage == Mode1Stage::Off || _stage == Mode1Stage::AnimateOut) {
    startColumnRising(now);
  } else {
    startAnimateOut(now);
  }
}

void Effects::update(uint32_t now) {
  const uint32_t elapsed = now - _stageStartedAt;
  const int32_t belowColumn = -(int32_t)Config::WIDTH_CURVE * 256L;
  const int32_t aboveColumn = (int32_t)Config::COLUMN_LED_COUNT * 256L;

  switch (_stage) {
    case Mode1Stage::Off:
    case Mode1Stage::HeadSteady:
      return;

    case Mode1Stage::ColumnRising:
      if (elapsed >= Config::COLUMN_UP_TIME_MS) {
        _curveOriginQ8 = aboveColumn;
        const uint32_t fadeStartedAt = _stageStartedAt + Config::COLUMN_UP_TIME_MS;
        startHeadFadeUp(fadeStartedAt);
        const uint32_t fadeElapsed = now - fadeStartedAt;
        if (fadeElapsed >= Config::HL_DIM_TIME_MS) {
          _hlPercent = Config::HL_ON_PERCENT;
          _stage = Mode1Stage::HeadSteady;
        } else {
          _hlPercent = (uint32_t)Config::HL_ON_PERCENT * fadeElapsed / Config::HL_DIM_TIME_MS;
        }
      } else {
        const uint16_t progress = (uint32_t)elapsed * 256 / Config::COLUMN_UP_TIME_MS;
        const uint16_t eased = easeOutCubicQ8(progress);
        _curveOriginQ8 = belowColumn + (aboveColumn - belowColumn) * eased / 256;
      }
      break;

    case Mode1Stage::HeadFadingUp:
      if (elapsed >= Config::HL_DIM_TIME_MS) {
        _hlPercent = Config::HL_ON_PERCENT;
        _stage = Mode1Stage::HeadSteady;
      } else {
        _hlPercent = (uint32_t)Config::HL_ON_PERCENT * elapsed / Config::HL_DIM_TIME_MS;
      }
      break;

    case Mode1Stage::AnimateOut: {
      if (elapsed >= Config::COLUMN_DOWN_TIME_MS) {
        _curveOriginQ8 = belowColumn;
      } else {
        const uint16_t progress = (uint32_t)elapsed * 256 / Config::COLUMN_DOWN_TIME_MS;
        const uint16_t eased = easeInCubicQ8(progress);
        _curveOriginQ8 = aboveColumn - (aboveColumn - belowColumn) * eased / 256;
      }
      if (elapsed >= Config::HL_DIM_TIME_MS) {
        _hlPercent = 0;
      } else {
        _hlPercent = _fadeStartPercent - (uint32_t)_fadeStartPercent * elapsed / Config::HL_DIM_TIME_MS;
      }
      if (elapsed >= Config::COLUMN_DOWN_TIME_MS && elapsed >= Config::HL_DIM_TIME_MS) {
        _stage = Mode1Stage::Off;
      }
      break;
    }
  }
}

bool Effects::columnCurveActive() const {
  return _stage == Mode1Stage::ColumnRising || _stage == Mode1Stage::AnimateOut;
}
