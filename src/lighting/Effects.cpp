#include "Effects.h"
#include "../config.h"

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

void Effects::startHeadFadeDown(uint32_t now) {
  if (_hlPercent <= Config::HL_DROPLET_TRIGGER_PERCENT) {
    startColumnDroplet(now);
    return;
  }
  _stage = Mode1Stage::HeadFadingDown;
  _fadeStartPercent = _hlPercent;
  _stageStartedAt = now;
}

void Effects::startColumnDroplet(uint32_t now) {
  _stage = Mode1Stage::ColumnDroplet;
  _hlPercent = Config::HL_DROPLET_TRIGGER_PERCENT;
  _curveOriginQ8 = (int32_t)Config::COLUMN_LED_COUNT * 256L;
  _stageStartedAt = now;
}

void Effects::onOffTrigger(uint32_t now) {
  if (_stage == Mode1Stage::Off || _stage == Mode1Stage::HeadFadingDown ||
      _stage == Mode1Stage::ColumnDroplet) {
    startColumnRising(now);
  } else {
    startHeadFadeDown(now);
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
      if (elapsed >= Config::BOUNCE_ANIMATION_MS) {
        _curveOriginQ8 = aboveColumn;
        startHeadFadeUp(now);
      } else {
        _curveOriginQ8 = belowColumn + (aboveColumn - belowColumn) * elapsed / Config::BOUNCE_ANIMATION_MS;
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

    case Mode1Stage::HeadFadingDown:
      if (elapsed >= Config::HL_DIM_TIME_MS) {
        _hlPercent = Config::HL_DROPLET_TRIGGER_PERCENT;
        startColumnDroplet(now);
      } else {
        const uint8_t range = _fadeStartPercent - Config::HL_DROPLET_TRIGGER_PERCENT;
        _hlPercent = _fadeStartPercent - (uint32_t)range * elapsed / Config::HL_DIM_TIME_MS;
      }
      break;

    case Mode1Stage::ColumnDroplet:
      if (elapsed >= Config::BOUNCE_ANIMATION_MS) {
        _curveOriginQ8 = belowColumn;
        _hlPercent = 0;
        _stage = Mode1Stage::Off;
      } else {
        _curveOriginQ8 = aboveColumn - (aboveColumn - belowColumn) * elapsed / Config::BOUNCE_ANIMATION_MS;
      }
      break;
  }
}

bool Effects::columnCurveActive() const {
  return _stage == Mode1Stage::ColumnRising || _stage == Mode1Stage::ColumnDroplet;
}
