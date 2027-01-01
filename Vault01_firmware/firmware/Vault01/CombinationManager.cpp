#include "CombinationManager.h"
#include "PinConfig.h"

namespace CombinationManager {

static int s_secretPins[SECRET_PIN_COUNT] = {25, 70, 40};
static int s_currentIndex                 = 0;

void generateNew(int startingDial) {
  randomSeed(micros() ^ analogRead(POT_PIN) ^ analogRead(RANDOM_SEED_PIN));

  int prev = startingDial;
  for (int i = 0; i < SECRET_PIN_COUNT; i++) {
    int candidate = SECRET_MIN;
    do {
      candidate = random(SECRET_MIN, SECRET_MAX_EXCL);
    } while (abs(candidate - prev) < SECRET_MIN_SPACING);
    s_secretPins[i] = candidate;
    prev = candidate;
  }
  s_currentIndex = 0;
}

int getCurrentIndex() {
  return s_currentIndex;
}

int getTargetPin() {
  if (s_currentIndex >= SECRET_PIN_COUNT) {
    return s_secretPins[SECRET_PIN_COUNT - 1];
  }
  return s_secretPins[s_currentIndex];
}

int getDiff(int dialValue) {
  return abs(dialValue - getTargetPin());
}

DialZone evaluateZone(int dialValue) {
  int diff = getDiff(dialValue);
  if (diff <= LOCK_TOLERANCE) return ZONE_LOCK;
  if (diff <= WARM_ZONE)      return ZONE_WARM;
  return ZONE_COLD;
}

bool isPinMatch(int dialValue) {
  return getDiff(dialValue) <= LOCK_TOLERANCE;
}

bool advancePin() {
  if (s_currentIndex < SECRET_PIN_COUNT) {
    s_currentIndex++;
  }
  return s_currentIndex >= SECRET_PIN_COUNT;
}

}  // namespace CombinationManager
