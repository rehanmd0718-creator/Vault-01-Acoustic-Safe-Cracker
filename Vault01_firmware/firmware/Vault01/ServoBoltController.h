#ifndef SERVO_BOLT_CONTROLLER_H
#define SERVO_BOLT_CONTROLLER_H

#include <Arduino.h>

namespace ServoBoltController {

void begin();
void update(unsigned long now);
void setTarget(int angle);
void lock();
void unlock();
int  getPosition();

}  // namespace ServoBoltController

#endif  // SERVO_BOLT_CONTROLLER_H
