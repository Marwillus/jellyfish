#include "InputManager.h"
#include "../config.h"

void InputManager::begin() {
  pinMode(Config::ENCODER_CLK_PIN, INPUT_PULLUP);
  pinMode(Config::ENCODER_DT_PIN, INPUT_PULLUP);
  pinMode(Config::ENCODER_BUTTON_PIN, INPUT_PULLUP);
  _lastClk = digitalRead(Config::ENCODER_CLK_PIN);
  _lastButtonReading = _stableButtonState = digitalRead(Config::ENCODER_BUTTON_PIN);
}

InputEvents InputManager::update(uint32_t now) {
  InputEvents events;
  if (now - _lastPollAt < Config::INPUT_POLL_MS) return events;
  _lastPollAt = now;

  const uint8_t clk = digitalRead(Config::ENCODER_CLK_PIN);
  if (_lastClk == HIGH && clk == LOW) {
    events.brightnessSteps = (digitalRead(Config::ENCODER_DT_PIN) != clk) ? 1 : -1;
  }
  _lastClk = clk;

  const uint8_t reading = digitalRead(Config::ENCODER_BUTTON_PIN);
  if (reading != _lastButtonReading) {
    _lastButtonReading = reading;
    _lastButtonChangeAt = now;
  }
  if ((now - _lastButtonChangeAt) >= Config::BUTTON_DEBOUNCE_MS && reading != _stableButtonState) {
    _stableButtonState = reading;
    if (_stableButtonState == LOW) {
      _pressedAt = now;
      _longPressSent = false;
      events.buttonDown = true;
    } else if (!_longPressSent) {
      events.buttonUp = true;
      events.shortPress = true;
    } else {
      events.buttonUp = true;
    }
  }
  if (_stableButtonState == LOW && !_longPressSent && now - _pressedAt >= Config::LONG_PRESS_MS) {
    _longPressSent = true;
    events.longPress = true;
  }
  return events;
}
