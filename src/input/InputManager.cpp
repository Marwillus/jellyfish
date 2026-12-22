#include "InputManager.h"
#include "../config.h"
#if defined(__AVR__)
#include <avr/interrupt.h>
#include <util/atomic.h>

namespace {
volatile uint8_t encoderLastState = 0;
volatile int16_t encoderTransitionCount = 0;

uint8_t readEncoderState() {
  const uint8_t pins = PINB;
  return ((pins & _BV(PB1)) ? 2 : 0) | ((pins & _BV(PB0)) ? 1 : 0);
}
}

ISR(PCINT0_vect) {
  const uint8_t state = readEncoderState();
  const uint8_t transition = (encoderLastState << 2) | state;
  switch (transition) {
    case 0b0010: case 0b1011: case 0b1101: case 0b0100:
      ++encoderTransitionCount;
      break;
    case 0b0001: case 0b0111: case 0b1110: case 0b1000:
      --encoderTransitionCount;
      break;
  }
  encoderLastState = state;
}
#endif

void InputManager::begin() {
  pinMode(Config::ENCODER_CLK_PIN, INPUT_PULLUP);
  pinMode(Config::ENCODER_DT_PIN, INPUT_PULLUP);
  pinMode(Config::ENCODER_BUTTON_PIN, INPUT_PULLUP);
#if defined(__AVR__)
  encoderLastState = readEncoderState();
  encoderTransitionCount = 0;
  PCIFR |= _BV(PCIF0);
  PCMSK0 |= _BV(PCINT0) | _BV(PCINT1); // Nano D8 and D9.
  PCICR |= _BV(PCIE0);
#else
  _lastClk = digitalRead(Config::ENCODER_CLK_PIN);
#endif
  _lastButtonReading = _stableButtonState = digitalRead(Config::ENCODER_BUTTON_PIN);
}

InputEvents InputManager::update(uint32_t now) {
  InputEvents events;
  if (now - _lastPollAt < Config::INPUT_POLL_MS) return events;
  _lastPollAt = now;

#if defined(__AVR__)
  int16_t newTransitions;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    newTransitions = encoderTransitionCount;
    encoderTransitionCount = 0;
  }
  _encoderTransitionRemainder += newTransitions;
  const int16_t detents = _encoderTransitionRemainder / 4;
  _encoderTransitionRemainder -= detents * 4;
  events.brightnessSteps = (int8_t)constrain(detents, -127, 127);
#else
  const uint8_t clk = digitalRead(Config::ENCODER_CLK_PIN);
  if (_lastClk == HIGH && clk == LOW) {
    events.brightnessSteps = (digitalRead(Config::ENCODER_DT_PIN) != clk) ? 1 : -1;
  }
  _lastClk = clk;
#endif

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
