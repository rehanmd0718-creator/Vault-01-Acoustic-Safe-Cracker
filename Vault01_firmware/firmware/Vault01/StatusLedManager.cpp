#include "StatusLedManager.h"
#include "PinConfig.h"

namespace StatusLedManager {

void begin() {
  for (uint8_t i = 0; i < GREEN_PIN_COUNT; i++) {
    pinMode(GREEN_PINS[i], OUTPUT);
  }
  pinMode(RED_LED_PIN, OUTPUT);
  resetAll();
}

void resetAll() {
  setGreenCount(0);
  setRedBrightness(0);
}

void setGreenCount(int count) {
  for (uint8_t i = 0; i < GREEN_PIN_COUNT; i++) {
    digitalWrite(GREEN_PINS[i], (i < count) ? HIGH : LOW);
  }
}

void setRedBrightness(uint8_t brightness) {
  analogWrite(RED_LED_PIN, brightness);
}

void updatePlayingRedLed(unsigned long now, int timeLeft, bool strikeActive) {
  if (strikeActive) {
    setRedBrightness(255);
  } else if (timeLeft <= WARNING_TIME_SEC) {
    int period = map(timeLeft, 0, WARNING_TIME_SEC, 160, 700);
    int phase  = (int)(now % (unsigned long)period);
    int half   = period / 2;
    int brightness = (phase < half)
        ? map(phase, 0, half, 10, 255)
        : map(phase, half, period, 255, 10);
    setRedBrightness((uint8_t)constrain(brightness, 0, 255));
  } else {
    setRedBrightness(0);
  }
}

void updateLockoutRedLed(unsigned long now) {
  setRedBrightness(((now / 200UL) % 2UL) ? 255 : 0);
}

}  // namespace StatusLedManager
