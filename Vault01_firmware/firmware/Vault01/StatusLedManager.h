#ifndef STATUS_LED_MANAGER_H
#define STATUS_LED_MANAGER_H

#include <Arduino.h>

namespace StatusLedManager {

void begin();
void resetAll();
void setGreenCount(int count);
void setRedBrightness(uint8_t brightness);
void updatePlayingRedLed(unsigned long now, int timeLeft, bool strikeActive);
void updateLockoutRedLed(unsigned long now);

}  // namespace StatusLedManager

#endif  // STATUS_LED_MANAGER_H
