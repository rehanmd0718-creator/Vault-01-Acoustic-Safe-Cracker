# User Manual — Vault-01: Acoustic Safe-Cracking Simulator

**Firmware Edition:** Single-File Non-Blocking Edition (`Vault-01.ino`)

**Target Board:** Arduino Uno R3 (ATmega328P)

**Target Environment:** EWsim Circuit Simulator

## 1. System Overview

**Vault-01** is an interactive Arduino safe-cracking simulator driven by a non-blocking `millis()` finite state machine (`STATE_READY`, `STATE_PLAYING`, `STATE_UNLOCKED`, `STATE_LOCKOUT`). Players have **60 seconds** to crack **3 randomized secret numbers** (`5`–`94`, spaced at least `15` apart) by tuning a 10 kΩ potentiometer dial (`0`–`99`) using dynamic piezo buzzer pitch cues, differential 16×2 I2C LCD updates, progress/alarm LEDs, and a motorized servo deadbolt (`0°` locked, `90°` unlocked).

## 2. Setup & Launch in EWsim

1. **Libraries Required:** Ensure `Wire.h`, `LiquidCrystal_I2C.h`, and `Servo.h` are available in the build environment.

2. **Load Firmware:** Paste the `Vault-01` `.ino` sketch into EWsim's Arduino Uno code editor and click **Compile / Run**.

3. **Important Hardware Notes:**

   * Confirm the 16×2 I2C LCD address matches `0x27` in `LiquidCrystal_I2C lcd(0x27, 16, 2);` (change to `0x3E` if using an alternate module).

   * Use a **passive** piezo buzzer on `D8` so `tone()` can generate distinct acoustic click frequencies (`2000 Hz`, `1200 Hz`, `700 Hz`).

   * Wire a `220 Ω` current-limiting resistor in series with each LED anode (`D4`–`D7`), and wire the pushbutton (`D2`) directly to `GND` (`INPUT_PULLUP` is enabled in software).

4. **Verify Boot State:** On startup, the LCD displays `=== VAULT-01 ===` / `PRESS BTN: START`, all 3 Green LEDs (`D4`, `D6`, `D7`) and the Red LED (`D5`) are **OFF**, the buzzer (`D8`) is silent, and the servo deadbolt (`D9`) is locked at **`0°`**.

## 3. Pin Reference Summary

| Subsystem | Arduino Uno R3 Pins | Notes |
| ----- | ----- | ----- |
| **16×2 I2C LCD (`0x27`)** | `SDA=A4`, `SCL=A5` | `VCC=5V`, `GND=GND`; differential line caching enabled |
| **10 kΩ Potentiometer** | Wiper `= A0` | Outer pins to `GND` and `5V`; maps `0–1023` → `0–99` |
| **Pushbutton** | `D2` | Active-LOW (`INPUT_PULLUP`), other terminal to `GND` |
| **Green Progress LEDs** | `Pin1=D4`, `Pin2=D6`, `Pin3=D7` | Anode (`+`) via `220 Ω` resistor; cathode (`-`) to `GND` |
| **Red Tension/Alarm LED** | `D5` (PWM) | Anode (`+`) via `220 Ω` resistor; cathode (`-`) to `GND` |
| **Passive Piezo Buzzer** | `D8` | `+` to `D8`, `-` to `GND`; uses `tone()` |
| **SG90 Servo Motor** | `Sig=D9` | `V+=5V`, `Gnd=GND`; `0°` locked, `90°` unlocked |

## 4. Operating Instructions

> **Important — Steady Press & Smooth Dial Control in EWsim:** Because EWsim runs slower than real time while updating I2C and audio, and the pushbutton uses a **40 ms simulated-time debounce filter** (`lastDebounceMs > 40`), **press and hold** the pushbutton briefly (~0.5 s real time) until the LCD updates or the buzzer sounds. When turning the potentiometer, drag it slowly near the warm zone (`~`) so each dial step registers cleanly.

### 4.1 Controls & Gameplay

| Control | Action | Result |
| ----- | ----- | ----- |
| **Pushbutton (`D2`) — Ready** | Press and hold on `PRESS BTN: START` | Plays `1200 Hz` start beep, generates 3 random secret pins (`5`–`94`), starts 60 s countdown |
| **Potentiometer (`A0`)** | Slowly rotate clockwise/counter-clockwise | Sweeps `DIAL:00`–`DIAL:99`; plays pitch-shifted tick cues and updates LCD hint (` `, `~`, `!`) |
| **Pushbutton (`D2`) — Hit (`!`)** | Press and hold while `!` is shown | Plays double-chime, lights next Green LED (`[X]`), advances to next pin |
| **Pushbutton (`D2`) — Miss** | Press and hold without `!` shown | Plays strike buzz, flashes Red LED (`0.9 s`), displays `STRIKE! -10 SEC`, deducts `10 s` |
| **Pushbutton (`D2`) — End State** | Press after `1.5 s` lockout cooldown | Resets vault to `PRESS BTN: START`, turns LEDs OFF, returns servo to `0°` |

**Example — Cracking the Vault:**

1. Press and hold the **Pushbutton (`D2`)** to start the round (`DIAL:xx  T:60s` / `PINS: [ ][ ][ ]`).

2. Slowly rotate the **Potentiometer (`A0`)** until **`~`** appears (`1200 Hz` warm tone), then fine-tune until **`!`** appears (`700 Hz` deep clunk).

3. Press and hold the **Pushbutton** to lock **Pin 1** (`PINS: [X][ ][ ]`, Green LED 1 ON).

4. Repeat for **Pin 2** (`[X][X][ ]`, Green LED 2 ON) and **Pin 3** (`[X][X][X]`, Green LED 3 ON).

5. On cracking Pin 3, the victory melody plays, the LCD displays `** VAULT OPEN **` / `LEFT:xxs BTN:NEW`, and the **servo smoothly swings `0° → 90°`**.

## 5. Reading the Displays & Indicators

### 5.1 16×2 I2C LCD States

| State | Line 0 | Line 1 |
| ----- | ----- | ----- |
| **Ready** | `=== VAULT-01 ===` | `PRESS BTN: START` |
| **Playing (Normal)** | `DIAL:42~  T:47s ` | `PINS: [X][ ][ ] ` |
| **Playing (Strike)** | `DIAL:18   T:37s ` | `STRIKE! -10 SEC ` |
| **Unlocked (Win)** | `** VAULT OPEN **` | `LEFT:24s BTN:NEW` |
| **Locked Out (Lose)** | `!! LOCKED OUT !!` | `PRESS BTN: RETRY` |

### 5.2 Audio & LED Signals

| Signal | Pattern / Frequency | Meaning |
| ----- | ----- | ----- |
| **Green LEDs (`D4`, `D6`, `D7`)** | Solid ON (1→2→3) | Number of cracked pins |
| **Red LED (`D5` PWM)** | Solid ON (`900 ms`) | Strike penalty (`-10 SEC`) |
| **Red LED (`D5` PWM)** | Pulsing fade (`700 ms` → `160 ms`) | Low-time warning (`timeLeft <= 15 s`) |
| **Red LED (`D5` PWM)** | Blinking (`200 ms` ON / `200 ms` OFF) | Active lockout alarm (`TIME = 0`) |
| **Buzzer (`D8`)** | `2000 Hz` (`15 ms`) | Dial tick — far from target (` `) |
| **Buzzer (`D8`)** | `1200 Hz` (`25 ms`) | Dial tick — inside warm zone (`~`) |
| **Buzzer (`D8`)** | `700 Hz` (`45 ms`) | Dial tick — inside lock tolerance (`!`) |
| **Buzzer (`D8`)** | 2-note rising chime (`1047→1568 Hz`) | Pin cracked |
| **Buzzer (`D8`)** | 2-note low buzz (`220→165 Hz`) | Wrong guess (strike) |
| **Buzzer (`D8`)** | 4-note ascending jingle (`1047→2093 Hz`) | Vault unlocked (win) |
| **Buzzer (`D8`)** | 4-note alternating alarm (`880↔440 Hz`) | Locked out (time expired) |

## 6. Timing & Tuning Parameters

| Parameter | Configured Value |
| ----- | ----- |
| Round countdown (`GAME_DURATION_SEC`) | `60 s` |
| Wrong-guess penalty (`STRIKE_PENALTY`) | `10 s` |
| Target lock tolerance (`LOCK_TOLERANCE`) | `±3` (`7` consecutive numbers; set to `1` for `±1`) |
| Acoustic warm zone (`WARM_ZONE`) | `±10` (shows `~`, plays `1200 Hz` tick) |
| Button debounce window | `40 ms` (requires steady press in EWsim) |
| Strike banner duration | `900 ms` |
| Servo step speed | `2°` every `15 ms` (`0° ↔ 90°`) |
| End-state reset cooldown | `1500 ms` |

## 7. Quick Configuration & Troubleshooting

| Issue | Fix |
| ----- | ----- |
| **LCD remains blank** | Verify I2C address (`0x27` vs `0x3E`); if `lcd.init();` fails to compile, replace with `lcd.begin(16, 2);`. |
| **Dial counts backward (`99 → 0`)** | Swap the outer potentiometer wires, or change `map(raw, 0, 1023, 0, 99)` to `map(raw, 0, 1023, 99, 0)`. |
| **`!` shows on too many numbers** | `LOCK_TOLERANCE` defines a `±` window around the target; change `3` to `1` for a 3-number window (`target ± 1`). |
| **Numbers skip when turning fast** | Drag the potentiometer more slowly in EWsim so the LCD and buzzer can keep up with each dial step. |
| **Quick button tap ignored** | Press and hold the button slightly longer (~0.5 s real time) to clear the `40 ms` debounce filter. |
