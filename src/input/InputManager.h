#pragma once
#include <Arduino.h>

struct InputEvents {
  int8_t brightnessSteps = 0;
  bool buttonDown = false;
  bool buttonUp = false;
  bool shortPress = false;
  bool longPress = false;
};

class InputManager {
 public:
  void begin();
  InputEvents update(uint32_t now);

 private:
  uint8_t _lastClk = HIGH;
  uint8_t _lastButtonReading = HIGH;
  uint8_t _stableButtonState = HIGH;
  uint32_t _lastPollAt = 0;
  uint32_t _lastButtonChangeAt = 0;
  uint32_t _pressedAt = 0;
  int16_t _encoderTransitionRemainder = 0;
  bool _longPressSent = false;
};
