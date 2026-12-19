#pragma once
#include <Arduino.h>
#include "../config.h"

enum class Mode1Stage : uint8_t {
  Off,
  ColumnRising,
  HeadFadingUp,
  HeadSteady,
  HeadFadingDown,
  ColumnDroplet
};

class Effects {
 public:
  void begin(uint32_t now);
  void onOffTrigger(uint32_t now);
  void update(uint32_t now);
  Mode1Stage stage() const { return _stage; }
  int32_t curveOriginQ8() const { return _curveOriginQ8; }
  uint8_t curveHeightPercent() const { return Config::HEIGHT_CURVE_PERCENT; }
  uint8_t hlPercent() const { return _hlPercent; }
  bool columnCurveActive() const;
  bool active() const { return _stage != Mode1Stage::Off; }

 private:
  void startColumnRising(uint32_t now);
  void startHeadFadeUp(uint32_t now);
  void startHeadFadeDown(uint32_t now);
  void startColumnDroplet(uint32_t now);
  Mode1Stage _stage = Mode1Stage::Off;
  int32_t _curveOriginQ8 = 0;
  uint8_t _hlPercent = 0;
  uint8_t _fadeStartPercent = 0;
  uint32_t _stageStartedAt = 0;
};
