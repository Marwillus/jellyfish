#pragma once
#include <Arduino.h>
#include "../config.h"

enum class Mode1Stage : uint8_t {
  Off,
  PoweringOn,
  HeadSteady,
  AnimateOut
};

struct Droplet {
  float position = 0.0f; // Distance fallen from the top of the CL, in pixels.
  float velocity = 0.0f; // Downward speed, in pixels per second.
  bool active = false;
  uint32_t nextSpawnAt = 0;
  uint32_t lastUpdateAt = 0;
};

class Effects {
 public:
  void begin(uint32_t now);
  void onOffTrigger(uint32_t now);
  void update(uint32_t now);
  Mode1Stage stage() const { return _stage; }
  uint8_t hlPercent() const { return _hlPercent; }
  uint8_t impactBrightness() const { return _impactBrightness; }
  uint8_t headImpactBrightness() const { return _headImpactBrightness; }
  bool powerOnDropletActive() const { return _stage == Mode1Stage::PoweringOn && _powerOnDropletActive; }
  float powerOnDropletPosition() const { return _powerOnDropletPosition; }
  bool dropletAnimationActive() const { return _stage == Mode1Stage::AnimateOut && _dropletRunStarted; }
  const Droplet* droplets() const { return _droplets; }
  bool active() const { return _stage != Mode1Stage::Off; }

 private:
  void startPoweringOn(uint32_t now);
  void startAnimateOut(uint32_t now);
  void beginDropletRun(uint32_t now);
  bool updateDropletRun(uint32_t now);
  void spawnDroplet(Droplet& droplet, uint32_t now);
  Mode1Stage _stage = Mode1Stage::Off;
  uint8_t _hlPercent = 0; // Shared HLED and GL level as a percentage of their configured caps.
  uint8_t _fadeStartPercent = 0; // HL level captured when animate-out begins.
  uint32_t _stageStartedAt = 0; // millis() timestamp for power-on or animate-out.
  uint32_t _headFadeStartedAt = 0; // Scheduled start, including its configured offset.
  uint32_t _columnDownStartedAt = 0; // Scheduled start, including its configured offset.
  float _powerOnDropletPosition = 0.0f; // CL pixel coordinate; increases from bottom to HLED.
  uint8_t _headImpactBrightness = 0;
  uint32_t _headImpactLastUpdateAt = 0;
  bool _headFadeStarted = false;
  bool _headImpactTriggered = false;
  bool _powerOnDropletActive = false;
  bool _dropletRunStarted = false;
  uint32_t _dropletRunStartedAt = 0;
  uint8_t _impactBrightness = 0; // Blue-white glow on CL pixel zero after a droplet lands.
  uint32_t _impactLastUpdateAt = 0;
  Droplet _droplets[Config::DROPLET_COUNT];
};
