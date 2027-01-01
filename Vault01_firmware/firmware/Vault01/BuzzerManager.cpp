#include "BuzzerManager.h"
#include "PinConfig.h"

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
