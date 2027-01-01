#include "VaultStateMachine.h"
#include "BuzzerManager.h"
#include "CombinationManager.h"
#include "DialReader.h"
#include "InputDebouncer.h"
#include "LcdDisplay.h"
#include "PinConfig.h"
#include "ServoBoltController.h"
#include "StatusLedManager.h"

namespace VaultStateMachine {

static InputDebouncer s_lockButton(BTN_PIN, BTN_DEBOUNCE_MS);
static GameState      s_state              = STATE_READY;
static int            s_timeLeft           = GAME_DURATION_SEC;
static unsigned long  s_lastSecMs          = 0UL;
static unsigned long  s_strikeStartMs      = 0UL;
static bool           s_strikeBannerActive = false;
static unsigned long  s_stateEnterMs       = 0UL;

static void enterReady(unsigned long now) {
  ServoBoltController::lock();
  StatusLedManager::resetAll();
  BuzzerManager::stop();
  s_strikeBannerActive = false;
  s_state              = STATE_READY;
  s_stateEnterMs       = now;
  LcdDisplay::showReady();
}

static void startGame(unsigned long now) {
  int currentDial = DialReader::getValue();
  CombinationManager::generateNew(currentDial);
  DialReader::syncLastValue();

  s_timeLeft           = GAME_DURATION_SEC;
  s_lastSecMs          = now;
  s_strikeStartMs      = 0UL;
  s_strikeBannerActive = false;
  s_state              = STATE_PLAYING;
  s_stateEnterMs       = now;

  ServoBoltController::lock();
  StatusLedManager::resetAll();
  BuzzerManager::stop();
  BuzzerManager::playStartBeep();
}

static void enterLockout(unsigned long now) {
  s_state              = STATE_LOCKOUT;
  s_stateEnterMs       = now;
  s_strikeBannerActive = false;
  BuzzerManager::playAlarm();
  LcdDisplay::showLockout();
}

static void enterUnlocked(unsigned long now) {
  s_state              = STATE_UNLOCKED;
  s_stateEnterMs       = now;
  s_strikeBannerActive = false;
  ServoBoltController::unlock();
  StatusLedManager::setRedBrightness(0);
  BuzzerManager::playWin();
  LcdDisplay::showUnlocked(s_timeLeft);
}

static void handlePlaying(unsigned long now, bool buttonPressed) {
  int      dialVal = DialReader::getValue();
  DialZone zone    = CombinationManager::evaluateZone(dialVal);

  // 1. Acoustic feedback when the dial moves to a new number
  if (dialVal != DialReader::getLastValue()) {
    DialReader::syncLastValue();
    BuzzerManager::playDialTick(zone);
  }

  // 2. Non-blocking 1-second countdown
  if ((now - s_lastSecMs) >= 1000UL) {
    s_lastSecMs += 1000UL;
    if (s_timeLeft > 0) s_timeLeft--;
    if (s_timeLeft == 0) {
      enterLockout(now);
      return;
    }
  }

  // 3. Expire strike banner cleanly
  if (s_strikeBannerActive && (now - s_strikeStartMs) >= STRIKE_BANNER_MS) {
    s_strikeBannerActive = false;
  }

  // 4. Red LED warning pulse / strike flash
  StatusLedManager::updatePlayingRedLed(now, s_timeLeft, s_strikeBannerActive);

  // 5. Evaluate lock-in button press
  if (buttonPressed) {
    if (zone == ZONE_LOCK) {
      bool allCracked = CombinationManager::advancePin();
      StatusLedManager::setGreenCount(CombinationManager::getCurrentIndex());

      if (allCracked) {
        enterUnlocked(now);
        return;
      }
      BuzzerManager::playPinCracked();
    } else {
      s_timeLeft           = max(0, s_timeLeft - STRIKE_PENALTY_SEC);
      s_strikeStartMs      = now;
      s_strikeBannerActive = true;
      BuzzerManager::playStrike();

      if (s_timeLeft == 0) {
        enterLockout(now);
        return;
      }
    }
  }

  // 6. Diff-cached LCD update
  LcdDisplay::showPlaying(
      dialVal,
      zone,
      s_timeLeft,
      CombinationManager::getCurrentIndex(),
      s_strikeBannerActive);
}

void begin() {
  s_lockButton.begin();
  enterReady(millis());
}

void update(unsigned long now) {
  DialReader::update();
  BuzzerManager::update(now);
  ServoBoltController::update(now);
  bool pressed = s_lockButton.update(now);

  switch (s_state) {
    case STATE_READY:
      if (pressed) {
        startGame(now);
      }
      break;

    case STATE_PLAYING:
      handlePlaying(now, pressed);
      break;

    case STATE_UNLOCKED:
      if (pressed && (now - s_stateEnterMs) > END_LOCKOUT_MS) {
        enterReady(now);
      }
      break;

    case STATE_LOCKOUT:
      StatusLedManager::updateLockoutRedLed(now);
      if (pressed && (now - s_stateEnterMs) > END_LOCKOUT_MS) {
        enterReady(now);
      }
      break;
  }
}

GameState getState() {
  return s_state;
}

}  // namespace VaultStateMachine
