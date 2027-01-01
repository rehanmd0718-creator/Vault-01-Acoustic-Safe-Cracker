/*
 * ============================================================================
 * Vault-01: Acoustic Safe-Cracking Simulator
 * Single-File Combined Edition for EWsim Single-Tab Code Editor
 * Generated from the 21-file modular Arduino Uno R3 firmware.
 * ============================================================================
 */
#include <Arduino.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <stdio.h>
#include <string.h>

// ==========================================================================
// FILE: PinConfig.h
// ==========================================================================
#ifndef PIN_CONFIG_H
#define PIN_CONFIG_H


// -----------------------------------------------------------------------------
// Hardware Pin Mapping (Arduino Uno R3)
// -----------------------------------------------------------------------------
const uint8_t POT_PIN         = A0;  // 10 kOhm linear potentiometer (dial)
const uint8_t RANDOM_SEED_PIN = A1;  // Floating analog pin for entropy
const uint8_t BTN_PIN         = 2;   // Momentary pushbutton (INPUT_PULLUP -> GND)
const uint8_t RED_LED_PIN     = 5;   // PWM red tension/alarm LED (220 Ohm -> GND)
const uint8_t BUZZER_PIN      = 8;   // Passive piezo buzzer
const uint8_t SERVO_PIN       = 9;   // SG90 micro servo deadbolt

const uint8_t GREEN_PIN_COUNT = 3;
const uint8_t GREEN_PINS[GREEN_PIN_COUNT] = {4, 6, 7};  // Pin 1, Pin 2, Pin 3 LEDs

// -----------------------------------------------------------------------------
// 16x2 I2C LCD Configuration (SDA -> A4, SCL -> A5)
// -----------------------------------------------------------------------------
const uint8_t LCD_I2C_ADDR = 0x27;
const uint8_t LCD_COLS     = 16;
const uint8_t LCD_ROWS     = 2;

// -----------------------------------------------------------------------------
// Dial & Input Settings
// -----------------------------------------------------------------------------
#define POT_INVERT 0  // Set to 1 if turning clockwise counts down

const int           DIAL_MIN        = 0;
const int           DIAL_MAX        = 99;
const unsigned long BTN_DEBOUNCE_MS = 40UL;

// -----------------------------------------------------------------------------
// Game & Tolerance Settings
// -----------------------------------------------------------------------------
const int GAME_DURATION_SEC   = 60;
const int STRIKE_PENALTY_SEC  = 10;
const int WARNING_TIME_SEC    = 15;

// LOCK_TOLERANCE applies +/- from the secret target:
//   0 = 1 exact number | 1 = 3 numbers | 2 = 5 numbers | 3 = 7 numbers
const int LOCK_TOLERANCE      = 3;
const int WARM_ZONE           = 10;

const int SECRET_PIN_COUNT    = 3;
const int SECRET_MIN          = 5;
const int SECRET_MAX_EXCL     = 95;   // random(5, 95) -> 5..94
const int SECRET_MIN_SPACING  = 15;

const unsigned long STRIKE_BANNER_MS = 900UL;
const unsigned long END_LOCKOUT_MS   = 1500UL;

// -----------------------------------------------------------------------------
// Servo Bolt Settings
// -----------------------------------------------------------------------------
const int           SERVO_LOCKED_ANGLE   = 0;
const int           SERVO_UNLOCKED_ANGLE = 90;
const int           SERVO_STEP_DEG       = 2;
const unsigned long SERVO_STEP_MS        = 15UL;

// -----------------------------------------------------------------------------
// Acoustic Feedback Frequencies (Hz) & Durations (ms)
// -----------------------------------------------------------------------------
const uint16_t FREQ_TICK_COLD   = 2000;
const uint16_t DUR_TICK_COLD    = 15;

const uint16_t FREQ_TICK_WARM   = 1200;
const uint16_t DUR_TICK_WARM    = 25;

const uint16_t FREQ_TICK_LOCK   = 700;
const uint16_t DUR_TICK_LOCK    = 45;

const uint16_t FREQ_START_BEEP  = 1200;
const uint16_t DUR_START_BEEP   = 60;

#endif  // PIN_CONFIG_H

// ==========================================================================
// FILE: SystemTypes.h
// ==========================================================================
#ifndef SYSTEM_TYPES_H
#define SYSTEM_TYPES_H


enum GameState {
  STATE_READY,
  STATE_PLAYING,
  STATE_UNLOCKED,
  STATE_LOCKOUT
};

enum DialZone {
  ZONE_COLD,  // Far from target
  ZONE_WARM,  // Within +/- WARM_ZONE
  ZONE_LOCK   // Within +/- LOCK_TOLERANCE
};

struct Note {
  uint16_t freq;
  uint16_t dur;
};

#endif  // SYSTEM_TYPES_H

// ==========================================================================
// FILE: InputDebouncer.h
// ==========================================================================
#ifndef INPUT_DEBOUNCER_H
#define INPUT_DEBOUNCER_H


class InputDebouncer {
 public:
  InputDebouncer(uint8_t pin, unsigned long debounceMs);

  void begin();
  bool update(unsigned long now);  // Returns true once per active-LOW press edge
  bool isPressed() const;

 private:
  uint8_t       _pin;
  unsigned long _debounceMs;
  bool          _lastReading;
  bool          _stableState;
  unsigned long _lastChangeMs;
};

#endif  // INPUT_DEBOUNCER_H

// ==========================================================================
// FILE: InputDebouncer.cpp
// ==========================================================================
InputDebouncer::InputDebouncer(uint8_t pin, unsigned long debounceMs)
    : _pin(pin),
      _debounceMs(debounceMs),
      _lastReading(HIGH),
      _stableState(HIGH),
      _lastChangeMs(0UL) {}

void InputDebouncer::begin() {
  pinMode(_pin, INPUT_PULLUP);
  bool initial = digitalRead(_pin);
  _lastReading  = initial;
  _stableState  = initial;
  _lastChangeMs = 0UL;
}

bool InputDebouncer::update(unsigned long now) {
  bool reading = digitalRead(_pin);
  if (reading != _lastReading) {
    _lastChangeMs = now;
    _lastReading  = reading;
  }

  if ((now - _lastChangeMs) > _debounceMs) {
    if (reading != _stableState) {
      _stableState = reading;
      if (_stableState == LOW) {
        return true;
      }
    }
  }
  return false;
}

bool InputDebouncer::isPressed() const {
  return _stableState == LOW;
}

// ==========================================================================
// FILE: DialReader.h
// ==========================================================================
#ifndef DIAL_READER_H
#define DIAL_READER_H


namespace DialReader {

void begin();
int  update();
int  getValue();
int  getLastValue();
void syncLastValue();

}  // namespace DialReader

#endif  // DIAL_READER_H

// ==========================================================================
// FILE: DialReader.cpp
// ==========================================================================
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

// ==========================================================================
// FILE: CombinationManager.h
// ==========================================================================
#ifndef COMBINATION_MANAGER_H
#define COMBINATION_MANAGER_H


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

// ==========================================================================
// FILE: CombinationManager.cpp
// ==========================================================================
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

// ==========================================================================
// FILE: BuzzerManager.h
// ==========================================================================
#ifndef BUZZER_MANAGER_H
#define BUZZER_MANAGER_H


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

// ==========================================================================
// FILE: BuzzerManager.cpp
// ==========================================================================
namespace BuzzerManager {

static const Note CHIME_PIN[]    = {{1047, 90}, {1568, 140}};
static const Note CHIME_STRIKE[] = {{220, 140}, {165, 220}};
static const Note CHIME_WIN[]    = {{1047, 100}, {1319, 100}, {1568, 100}, {2093, 280}};
static const Note CHIME_ALARM[]  = {{880, 180}, {440, 180}, {880, 180}, {440, 260}};

static const uint16_t NOTE_GAP_MS = 25;

static const Note*  s_activeMelody = nullptr;
static uint8_t      s_melodyLen    = 0;
static uint8_t      s_melodyIdx    = 0;
static unsigned long s_stepStartMs = 0UL;
static unsigned long s_stepWaitMs  = 0UL;

static void startMelody(const Note* seq, uint8_t len) {
  s_activeMelody = seq;
  s_melodyLen    = len;
  s_melodyIdx    = 0;
  s_stepStartMs  = 0UL;
  s_stepWaitMs   = 0UL;
}

void begin() {
  pinMode(BUZZER_PIN, OUTPUT);
  stop();
}

void update(unsigned long now) {
  if (!s_activeMelody) return;

  if (s_stepWaitMs == 0UL || (now - s_stepStartMs) >= s_stepWaitMs) {
    if (s_melodyIdx < s_melodyLen) {
      const Note& n = s_activeMelody[s_melodyIdx++];
      tone(BUZZER_PIN, n.freq, n.dur);
      s_stepStartMs = now;
      s_stepWaitMs  = (unsigned long)n.dur + NOTE_GAP_MS;
    } else {
      s_activeMelody = nullptr;
      s_stepWaitMs   = 0UL;
    }
  }
}

void playDialTick(DialZone zone) {
  if (s_activeMelody) return;

  switch (zone) {
    case ZONE_LOCK:
      tone(BUZZER_PIN, FREQ_TICK_LOCK, DUR_TICK_LOCK);
      break;
    case ZONE_WARM:
      tone(BUZZER_PIN, FREQ_TICK_WARM, DUR_TICK_WARM);
      break;
    case ZONE_COLD:
    default:
      tone(BUZZER_PIN, FREQ_TICK_COLD, DUR_TICK_COLD);
      break;
  }
}

void playStartBeep() {
  tone(BUZZER_PIN, FREQ_START_BEEP, DUR_START_BEEP);
}

void playPinCracked() {
  startMelody(CHIME_PIN, sizeof(CHIME_PIN) / sizeof(CHIME_PIN[0]));
}

void playStrike() {
  startMelody(CHIME_STRIKE, sizeof(CHIME_STRIKE) / sizeof(CHIME_STRIKE[0]));
}

void playWin() {
  startMelody(CHIME_WIN, sizeof(CHIME_WIN) / sizeof(CHIME_WIN[0]));
}

void playAlarm() {
  startMelody(CHIME_ALARM, sizeof(CHIME_ALARM) / sizeof(CHIME_ALARM[0]));
}

void stop() {
  s_activeMelody = nullptr;
  s_melodyLen    = 0;
  s_melodyIdx    = 0;
  s_stepWaitMs   = 0UL;
  noTone(BUZZER_PIN);
}

bool isMelodyActive() {
  return s_activeMelody != nullptr;
}

}  // namespace BuzzerManager

// ==========================================================================
// FILE: ServoBoltController.h
// ==========================================================================
#ifndef SERVO_BOLT_CONTROLLER_H
#define SERVO_BOLT_CONTROLLER_H


namespace ServoBoltController {

void begin();
void update(unsigned long now);
void setTarget(int angle);
void lock();
void unlock();
int  getPosition();

}  // namespace ServoBoltController

#endif  // SERVO_BOLT_CONTROLLER_H

// ==========================================================================
// FILE: ServoBoltController.cpp
// ==========================================================================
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

// ==========================================================================
// FILE: StatusLedManager.h
// ==========================================================================
#ifndef STATUS_LED_MANAGER_H
#define STATUS_LED_MANAGER_H


namespace StatusLedManager {

void begin();
void resetAll();
void setGreenCount(int count);
void setRedBrightness(uint8_t brightness);
void updatePlayingRedLed(unsigned long now, int timeLeft, bool strikeActive);
void updateLockoutRedLed(unsigned long now);

}  // namespace StatusLedManager

#endif  // STATUS_LED_MANAGER_H

// ==========================================================================
// FILE: StatusLedManager.cpp
// ==========================================================================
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

// ==========================================================================
// FILE: LcdDisplay.h
// ==========================================================================
#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H


namespace LcdDisplay {

void begin();
void updateRaw(const char* line0, const char* line1);
void showReady();
void showPlaying(int dialVal, DialZone zone, int timeLeft, int crackedCount, bool strikeActive);
void showUnlocked(int timeLeft);
void showLockout();

}  // namespace LcdDisplay

#endif  // LCD_DISPLAY_H

// ==========================================================================
// FILE: LcdDisplay.cpp
// ==========================================================================
namespace LcdDisplay {

static LiquidCrystal_I2C s_lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);
static char s_prevLine0[LCD_COLS + 1] = "";
static char s_prevLine1[LCD_COLS + 1] = "";

// Diff-based line writer: updates only changed characters to cut I2C lag
static void updateLine(uint8_t row, const char* text, char* prev) {
  bool ended  = false;
  int  curCol = -1;

  for (uint8_t i = 0; i < LCD_COLS; i++) {
    if (!text[i]) ended = true;
    char c = ended ? ' ' : text[i];
    if (c != prev[i]) {
      if (curCol != (int)i) {
        s_lcd.setCursor(i, row);
      }
      s_lcd.print(c);
      prev[i] = c;
      curCol  = (int)i + 1;
    }
  }
}

void begin() {
  s_lcd.init();       // Use s_lcd.begin(LCD_COLS, LCD_ROWS) if required by your library
  s_lcd.backlight();
  memset(s_prevLine0, 0, sizeof(s_prevLine0));
  memset(s_prevLine1, 0, sizeof(s_prevLine1));
}

void updateRaw(const char* line0, const char* line1) {
  updateLine(0, line0, s_prevLine0);
  updateLine(1, line1, s_prevLine1);
}

void showReady() {
  updateRaw("=== VAULT-01 ===", "PRESS BTN: START");
}

void showPlaying(int dialVal, DialZone zone, int timeLeft, int crackedCount, bool strikeActive) {
  char hint = ' ';
  if (zone == ZONE_LOCK)      hint = '!';
  else if (zone == ZONE_WARM) hint = '~';

  char l0[LCD_COLS + 1];
  char l1[LCD_COLS + 1];

  snprintf(l0, sizeof(l0), "DIAL:%02d%c  T:%02ds ", dialVal, hint, timeLeft);

  if (strikeActive) {
    snprintf(l1, sizeof(l1), "STRIKE! -%02d SEC ", STRIKE_PENALTY_SEC);
  } else {
    snprintf(l1, sizeof(l1), "PINS: [%c][%c][%c] ",
             crackedCount > 0 ? 'X' : ' ',
             crackedCount > 1 ? 'X' : ' ',
             crackedCount > 2 ? 'X' : ' ');
  }

  updateRaw(l0, l1);
}

void showUnlocked(int timeLeft) {
  char l1[LCD_COLS + 1];
  snprintf(l1, sizeof(l1), "LEFT:%02ds BTN:NEW", timeLeft);
  updateRaw("** VAULT OPEN **", l1);
}

void showLockout() {
  updateRaw("!! LOCKED OUT !!", "PRESS BTN: RETRY");
}

}  // namespace LcdDisplay

// ==========================================================================
// FILE: HardwareInit.h
// ==========================================================================
#ifndef HARDWARE_INIT_H
#define HARDWARE_INIT_H


namespace HardwareInit {

void beginAll();

}  // namespace HardwareInit

#endif  // HARDWARE_INIT_H

// ==========================================================================
// FILE: HardwareInit.cpp
// ==========================================================================
namespace HardwareInit {

void beginAll() {
  DialReader::begin();
  StatusLedManager::begin();
  BuzzerManager::begin();
  ServoBoltController::begin();
  LcdDisplay::begin();
}

}  // namespace HardwareInit

// ==========================================================================
// FILE: VaultStateMachine.h
// ==========================================================================
#ifndef VAULT_STATE_MACHINE_H
#define VAULT_STATE_MACHINE_H


namespace VaultStateMachine {

void      begin();
void      update(unsigned long now);
GameState getState();

}  // namespace VaultStateMachine

#endif  // VAULT_STATE_MACHINE_H

// ==========================================================================
// FILE: VaultStateMachine.cpp
// ==========================================================================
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

// ==========================================================================
// MAIN ENTRY POINTS: setup() & loop()
// ==========================================================================
void setup() {
  HardwareInit::beginAll();
  VaultStateMachine::begin();
}

void loop() {
  VaultStateMachine::update(millis());
}
