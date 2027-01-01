#ifndef INPUT_DEBOUNCER_H
#define INPUT_DEBOUNCER_H

#include <Arduino.h>

class InputDebouncer {
 public:
  InputDebouncer(uint8_t pin, unsigned long debounceMs);

  void begin();
  bool update(unsigned long now);  // Returns true once per active-LOW press edge
  bool isPressed() const;

 private:
  uint8_t       _pin;
  unsigned long _debounceMs;
  bool          _lastReading;
  bool          _stableState;
  unsigned long _lastChangeMs;
};

#endif  // INPUT_DEBOUNCER_H
