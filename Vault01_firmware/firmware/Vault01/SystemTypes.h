#ifndef SYSTEM_TYPES_H
#define SYSTEM_TYPES_H

#include <Arduino.h>

enum GameState {
  STATE_READY,
  STATE_PLAYING,
  STATE_UNLOCKED,
  STATE_LOCKOUT
};

enum DialZone {
  ZONE_COLD,  // Far from target
  ZONE_WARM,  // Within +/- WARM_ZONE
  ZONE_LOCK   // Within +/- LOCK_TOLERANCE
};

struct Note {
  uint16_t freq;
  uint16_t dur;
};

#endif  // SYSTEM_TYPES_H
