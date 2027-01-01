#ifndef PIN_CONFIG_H
#define PIN_CONFIG_H

#include <Arduino.h>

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
