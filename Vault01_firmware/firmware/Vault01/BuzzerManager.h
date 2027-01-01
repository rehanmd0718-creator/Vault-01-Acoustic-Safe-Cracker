#ifndef BUZZER_MANAGER_H
#define BUZZER_MANAGER_H

#include <Arduino.h>
#include "SystemTypes.h"

namespace BuzzerManager {

void begin();
void update(unsigned long now);
void playDialTick(DialZone zone);
void playStartBeep();
void playPinCracked();
void playStrike();
void playWin();
void playAlarm();
void stop();
bool isMelodyActive();

}  // namespace BuzzerManager

#endif  // BUZZER_MANAGER_H
