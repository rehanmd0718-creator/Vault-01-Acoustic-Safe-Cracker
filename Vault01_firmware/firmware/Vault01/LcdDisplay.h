#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include <Arduino.h>
#include "SystemTypes.h"

namespace LcdDisplay {

void begin();
void updateRaw(const char* line0, const char* line1);
void showReady();
void showPlaying(int dialVal, DialZone zone, int timeLeft, int crackedCount, bool strikeActive);
void showUnlocked(int timeLeft);
void showLockout();

}  // namespace LcdDisplay

#endif  // LCD_DISPLAY_H
