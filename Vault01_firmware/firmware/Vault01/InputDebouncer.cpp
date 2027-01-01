#include "InputDebouncer.h"

InputDebouncer::InputDebouncer(uint8_t pin, unsigned long debounceMs)
    : _pin(pin),
      _debounceMs(debounceMs),
      _lastReading(HIGH),
      _stableState(HIGH),
      _lastChangeMs(0UL) {}

void InputDebouncer::begin() {
  pinMode(_pin, INPUT_PULLUP);
  bool initial = digitalRead(_pin);
  _lastReading  = initial;
  _stableState  = initial;
  _lastChangeMs = 0UL;
}

bool InputDebouncer::update(unsigned long now) {
  bool reading = digitalRead(_pin);
  if (reading != _lastReading) {
    _lastChangeMs = now;
    _lastReading  = reading;
  }

  if ((now - _lastChangeMs) > _debounceMs) {
    if (reading != _stableState) {
      _stableState = reading;
      if (_stableState == LOW) {
        return true;
      }
    }
  }
  return false;
}

bool InputDebouncer::isPressed() const {
  return _stableState == LOW;
}
