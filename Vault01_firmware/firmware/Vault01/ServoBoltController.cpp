#include "ServoBoltController.h"
#include <Servo.h>
#include "PinConfig.h"

namespace ServoBoltController {

static Servo         s_vaultServo;
static int           s_servoPos    = SERVO_LOCKED_ANGLE;
static int           s_servoTarget = SERVO_LOCKED_ANGLE;
static unsigned long s_lastStepMs  = 0UL;

void begin() {
  s_vaultServo.attach(SERVO_PIN);
  s_servoPos    = SERVO_LOCKED_ANGLE;
  s_servoTarget = SERVO_LOCKED_ANGLE;
  s_lastStepMs  = 0UL;
  s_vaultServo.write(s_servoPos);
}

void update(unsigned long now) {
  if (s_servoPos == s_servoTarget) return;
  if ((now - s_lastStepMs) < SERVO_STEP_MS) return;

  s_lastStepMs = now;
  if (s_servoPos < s_servoTarget) {
    s_servoPos = min(s_servoPos + SERVO_STEP_DEG, s_servoTarget);
  } else {
    s_servoPos = max(s_servoPos - SERVO_STEP_DEG, s_servoTarget);
  }
  s_vaultServo.write(s_servoPos);
}

void setTarget(int angle) {
  s_servoTarget = constrain(angle, 0, 180);
}

void lock() {
  setTarget(SERVO_LOCKED_ANGLE);
}

void unlock() {
  setTarget(SERVO_UNLOCKED_ANGLE);
}

int getPosition() {
  return s_servoPos;
}

}  // namespace ServoBoltController
