#include "DialReader.h"
#include "PinConfig.h"

namespace DialReader {

static int s_dialVal     = 0;
static int s_lastDialVal = -1;

void begin() {
  pinMode(POT_PIN, INPUT);
  s_dialVal     = update();
  s_lastDialVal = s_dialVal;
}

int update() {
  int raw = analogRead(POT_PIN);
#if POT_INVERT
  s_dialVal = constrain(map(raw, 0, 1023, DIAL_MAX, DIAL_MIN), DIAL_MIN, DIAL_MAX);
#else
  s_dialVal = constrain(map(raw, 0, 1023, DIAL_MIN, DIAL_MAX), DIAL_MIN, DIAL_MAX);
#endif
  return s_dialVal;
}

int getValue() {
  return s_dialVal;
}

int getLastValue() {
  return s_lastDialVal;
}

void syncLastValue() {
  s_lastDialVal = s_dialVal;
}

}  // namespace DialReader
