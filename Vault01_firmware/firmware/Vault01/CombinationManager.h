#ifndef COMBINATION_MANAGER_H
#define COMBINATION_MANAGER_H

#include <Arduino.h>
#include "SystemTypes.h"

namespace CombinationManager {

void     generateNew(int startingDial);
int      getCurrentIndex();
int      getTargetPin();
int      getDiff(int dialValue);
DialZone evaluateZone(int dialValue);
bool     isPinMatch(int dialValue);
bool     advancePin();  // Returns true once all 3 pins are cracked

}  // namespace CombinationManager

#endif  // COMBINATION_MANAGER_H
