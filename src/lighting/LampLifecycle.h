#pragma once
#include <Arduino.h>
#include "../config.h"
#include "AnimationColor.h"

namespace Mode1EffectDetail {
  constexpr uint8_t DROPLET_COUNT = 3;
  constexpr uint16_t DROPLET_FRAME_INTERVAL_MS = 20;
  constexpr uint16_t DROPLET_SPAWN_MIN_MS = 200;
  constexpr uint16_t DROPLET_SPAWN_MAX_MS = 500;
  constexpr float DROPLET_GRAVITY_PX_S2 = 89.0f;
  constexpr uint16_t DROPLET_VELOCITY_MIN_CENTI_PX_S = 300;
  constexpr uint16_t DROPLET_VELOCITY_MAX_CENTI_PX_S = 1200;
  constexpr uint8_t DROPLET_TRAIL_LENGTH_PX = 6;
  constexpr uint16_t IMPACT_DIM_TIME_MS = 900;
  constexpr uint16_t HLED_IMPACT_DIM_TIME_MS = 500;
  constexpr uint16_t DROPLET_HLED_PULSE_TIME_MS = 350;
  constexpr uint16_t DROPLET_HLED_PULSE_RISE_MS = 60;
  constexpr uint8_t DROPLET_HLED_PULSE_STRENGTH_PERCENT = 30;
}

enum class LampState : uint8_t {
  Off,
  PoweringOn,
  On,
  PoweringOff
};

struct Droplet {
  float position = 0.0f; // Distance fallen from the top of the CL, in pixels.
  float velocity = 0.0f; // Downward speed, in pixels per second.
  bool active = false;
  uint32_t nextSpawnAt = 0;
  uint32_t lastUpdateAt = 0;
};

class LampLifecycle {
 public:
  void begin(uint32_t now);
  void onOffTrigger(uint32_t now);
  void update(uint32_t now);
  LampState state() const { return _state; }
  uint8_t hlPercent() const { return _hlPercent; }
  uint8_t impactBrightness() const { return _impactBrightness; }
  uint8_t headImpactBrightness() const { return _headImpactBrightness; }
  uint8_t dropletHeadPulsePercent(uint8_t dropletIndex, uint32_t now) const;
  AnimationColor powerOnColor() const { return _powerOnColor; }
  AnimationColor powerOffColor() const { return _powerOffColor; }
  AnimationColor onColor() const { return _onColor; }
  void setPowerOnColor(AnimationColor color) { _powerOnColor = color; }
  void setPowerOffColor(AnimationColor color) { _powerOffColor = color; }
  void setOnColor(AnimationColor color) { _onColor = color; }
  bool powerOnDropletActive() const { return _state == LampState::PoweringOn && _powerOnDropletActive; }
  float powerOnDropletPosition() const { return _powerOnDropletPosition; }
  bool dropletAnimationActive() const { return _state == LampState::PoweringOff && _dropletRunStarted; }
  const Droplet* droplets() const { return _droplets; }
  bool active() const { return _state != LampState::Off; }

 private:
  void startPoweringOn(uint32_t now);
  void startPoweringOff(uint32_t now);
  void beginDropletRun(uint32_t now);
  bool updateDropletRun(uint32_t now);
  void spawnDroplet(Droplet& droplet, uint32_t now);
  LampState _state = LampState::Off;
  uint8_t _hlPercent = 0; // Shared HLED and GL level as a percentage of their configured caps.
  uint8_t _fadeStartPercent = 0; // HL level captured when animate-out begins.
  uint32_t _stateStartedAt = 0; // millis() timestamp for powering-on or powering-off.
  uint32_t _headFadeStartedAt = 0; // Scheduled start, including its configured offset.
  uint32_t _columnDownStartedAt = 0; // Scheduled start, including its configured offset.
  float _powerOnDropletPosition = 0.0f; // CL pixel coordinate; increases from bottom to HLED.
  uint8_t _headImpactBrightness = 0;
  uint32_t _headImpactLastUpdateAt = 0;
  bool _headFadeStarted = false;
  bool _headImpactTriggered = false;
  bool _powerOnDropletActive = false;
  bool _dropletRunStarted = false;
  bool _dropletPulseTriggered[2] = {false, false};
  uint32_t _dropletPulseStartedAt[2] = {0, 0};
  uint32_t _dropletRunStartedAt = 0;
  uint8_t _impactBrightness = 0; // Blue-white glow on CL pixel zero after a droplet lands.
  uint32_t _impactLastUpdateAt = 0;
  Droplet _droplets[Mode1EffectDetail::DROPLET_COUNT];
  AnimationColor _powerOnColor = Config::ANIMATION_COLOR;
  AnimationColor _powerOffColor = Config::ANIMATION_COLOR;
  AnimationColor _onColor = Config::ANIMATION_COLOR;
};
