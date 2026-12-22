#pragma once
#include "../AnimationColor.h"
#include "../LampLifecycle.h"
class OceanPatchEffect {
public:
  void update(uint32_t now);
  AnimationColor headPatch(uint16_t pixel, float baseScale, const LampLifecycle& lifecycle) const;
private:
  float _position=0, _targetPosition=0;
  uint32_t _lastUpdateAt=0, _nextTargetAt=0;
  bool _initialized=false;
};
