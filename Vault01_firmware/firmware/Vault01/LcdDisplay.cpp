#include "LcdDisplay.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <stdio.h>
#include <string.h>
#include "PinConfig.h"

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
