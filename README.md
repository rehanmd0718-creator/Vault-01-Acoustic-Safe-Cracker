# Vault-01-Acoustic-Safe-Cracker
An interactive Arduino safe-cracking game with a 60-second countdown, randomized 3-pin combo, and audio-visual feedback. Turn the potentiometer dial using buzzer pitch cues and LCD hints, lock each pin with a button, avoid 10s strike penalties and flashing alarm alerts, and unlock the servo-driven bolt before time runs out.

# DESIGN AND SIMULATION OF VAULT-01: AN ACOUSTIC SAFE-CRACKING SIMULATOR

**Subtitle:** Non-Blocking Embedded Firmware Architecture on Arduino Uno with Dynamic Piezo Pitch Feedback, 16×2 I2C LCD Status Interface, PWM Tension Indicator, and Motorized Servo Deadbolt in EWsim

| Submission Field | Details |
| :--- | :--- |
| **Project Title** | Vault-01 — Acoustic Safe-Cracking Simulator |
| **Target Platform** | Arduino Uno R3 (ATmega328P) — EWsim Circuit Simulation |
| **Submitted By** |  MD Rehan Ahmad |
| **Department & Institution** | BTech in Mathematics & Computing | IIT Jammu |
| **Submission Date** | 01 Jan 2027 |

---

# OPERATOR & SIMULATION USER MANUAL

## 1. Purpose and Scope

This user manual explains how to launch, operate, monitor, and troubleshoot **Vault-01**, an interactive safe-cracking simulation running on the **EWsim** circuit simulator. The system challenges the player to crack a randomized 3-number combination within a **60-second countdown** by tuning a potentiometer dial using acoustic pitch cues, LCD proximity hints, status LEDs, and a motorized servo deadbolt.

---

## 2. Launching the Simulation in EWsim

1. **Wire the Circuit:** Connect all components to the Arduino Uno R3 according to the exact pin mapping below:

| Component | Terminal / Pin | Arduino Uno Pin | Notes |
| :--- | :--- | :---: | :--- |
| **16×2 I2C LCD (`0x27`)** | `SDA` / `SCL` | `A4` / `A5` | `VCC → 5V`, `GND → GND` |
| **10 kΩ Potentiometer** | Wiper (middle arrow) | `A0` | Left `→ GND`, Right `→ 5V` |
| **Pushbutton** | Terminal 1 / Terminal 2 | `D2` / `GND` | Uses internal `INPUT_PULLUP` |
| **Green LED 1 (Pin 1)** | Anode (`+`) via `220 Ω` | `D4` | Cathode (`-`) `→ GND` |
| **Red LED (Alert / PWM)** | Anode (`+`) via `220 Ω` | `D5` | Cathode (`-`) `→ GND` |
| **Green LED 2 (Pin 2)** | Anode (`+`) via `220 Ω` | `D6` | Cathode (`-`) `→ GND` |
| **Green LED 3 (Pin 3)** | Anode (`+`) via `220 Ω` | `D7` | Cathode (`-`) `→ GND` |
| **Passive Buzzer** | `+` / `-` | `D8` / `GND` | Generates variable-frequency tones |
| **SG90 Servo Motor** | `Sig` / `V+` / `Gnd` | `D9` / `5V` / `GND` | `0°` locked, `90°` unlocked |

2. **Load the Firmware:**
   - Open the EWsim Arduino Uno code editor.
   - Paste the complete `Vault-01` `.ino` sketch (requiring `Wire.h`, `LiquidCrystal_I2C.h`, and `Servo.h`).
   - Click **Compile / Run** to start the simulation.
3. **Verify Normal Startup State:** Confirm all startup indicators match the table below:

| Subsystem | Expected Boot State |
| :--- | :--- |
| **16×2 I2C LCD (`0x27`)** | Displays `=== VAULT-01 ===` / `PRESS BTN: START` |
| **Green Progress LEDs (`D4`, `D6`, `D7`)** | All **OFF** |
| **Red Alert LED (`D5`)** | **OFF** |
| **Passive Buzzer (`D8`)** | Silent |
| **Servo Deadbolt (`D9`)** | Locked at **`0°`** |

---

## 3. Operating Controls

> **Input Timing Note:** The pushbutton uses a **40 ms non-blocking debounce filter**. In EWsim, hold each mouse click on the pushbutton briefly so the press edge registers cleanly.

### 3.1 Controls Reference

| Control | Function | System Feedback |
| :--- | :--- | :--- |
| **Pushbutton (`D2`) — Ready** | Starts a new game and generates 3 random secret numbers (`5`–`94`, spaced ≥15 apart) | `1200 Hz` start beep; LCD switches to `DIAL:xx  T:60s` / `PINS: [ ][ ][ ]` |
| **Potentiometer (`A0`)** | Sweeps the vault dial from `0` to `99` | Plays acoustic ticks and updates `DIAL:xx` and proximity symbol (` `, `~`, `!`) |
| **Pushbutton (`D2`) — Playing** | Attempts to lock in the current dial value for the active pin | **Hit:** Chime + green LED ON + `[X]` · **Miss:** Strike buzz + red LED flash + `-10 SEC` |
| **Pushbutton (`D2`) — End State** | Resets the vault back to `PRESS BTN: START` (enabled 1.5 s after Win/Lockout) | Servo returns to `0°`, all LEDs turn OFF |

### 3.2 Step-by-Step Gameplay Example

1. Press the **Pushbutton (`D2`)** once from `PRESS BTN: START` to begin the 60-second round.
2. Slowly rotate the **10 kΩ Potentiometer** (`A0`) while listening to the buzzer ticks and watching the LCD hint next to `DIAL:xx`.
3. Stop when **`!`** appears (deep `700 Hz` clunk) and press the **Pushbutton** to crack **Pin 1** (`[X][ ][ ]`, Green LED 1 ON).
4. Repeat for **Pin 2** (`[X][X][ ]`, Green LED 2 ON) and **Pin 3** (`[X][X][X]`, Green LED 3 ON).
5. Upon cracking Pin 3, the LCD shows `** VAULT OPEN **`, the victory chime plays, and the **Servo Motor rotates `0° → 90°`**.
6. Wait at least 1.5 seconds, then press the **Pushbutton** to reset for a new round.

---

## 4. Reading the Indicators & LCD Interface

### 4.1 Hardware Indicators

| Indicator | Pin | Meaning |
| :--- | :---: | :--- |
| **Green LEDs (1–3)** | `D4`, `D6`, `D7` | Vault progress — one lights up per cracked pin |
| **Red LED (PWM)** | `D5` | **Solid ON (0.9 s):** Strike penalty · **Accelerating pulse:** `≤15 s` left · **Rapid blink:** Lockout alarm |
| **Passive Buzzer** | `D8` | **`2000 Hz`:** Far · **`1200 Hz`:** Warm (`~`) · **`700 Hz`:** Target (`!`) · **Melodies:** Pin cracked, strike, win, lockout |
| **Servo Motor** | `D9` | **`0°`:** Vault locked · **`90°`:** Vault unlocked |

### 4.2 16×2 I2C LCD Screens

| Screen State | Line 0 | Line 1 |
| :--- | :--- | :--- |
| **Ready** | `=== VAULT-01 ===` | `PRESS BTN: START` |
| **Playing (Normal)** | `DIAL:42~  T:47s ` | `PINS: [X][ ][ ] ` |
| **Playing (Strike)** | `DIAL:18   T:37s ` | `STRIKE! -10 SEC ` |
| **Unlocked** | `** VAULT OPEN **` | `LEFT:24s BTN:NEW` |
| **Locked Out** | `!! LOCKED OUT !!` | `PRESS BTN: RETRY` |

---

## 5. Acoustic Tuning & Firmware Architecture

The firmware operates as a **4-state finite state machine** (`STATE_READY`, `STATE_PLAYING`, `STATE_UNLOCKED`, `STATE_LOCKOUT`) with zero blocking `delay()` calls:

- **Proximity Feedback Zones:** Using `LOCK_TOLERANCE` and `WARM_ZONE`, the distance `diff = abs(dialVal - secretPins[currentPin])` maps directly to audio pitch and LCD hints (`!` within target tolerance, `~` within warm zone, blank when far).
- **Non-Blocking Subsystems:** Countdown timing, PWM LED pulsing, stepped servo sweeping (`2°` every `15 ms`), melody playback, button debouncing, and differential LCD updates all run concurrently via `millis()`.
- **Anti-Flicker LCD Updates:** Only characters that changed since the previous frame are written over I2C, reducing redraw lag in browser simulation.

---

## 6. Operator Quick-Troubleshooting

| Issue Observed | Cause | Action |
| :--- | :--- | :--- |
| **LCD remains blank** | Wrong I2C address or library init method | Confirm address is `0x27` (or `0x3E` if using an older LCD model); try `lcd.begin(16, 2);` if `lcd.init();` fails to compile. |
| **Dial counts backward (`99 → 0`)** | Potentiometer `5V`/`GND` ends swapped | Swap the outer potentiometer wires, or change `map(raw, 0, 1023, 0, 99)` to `map(raw, 0, 1023, 99, 0)`. |
| **`!` symbol appears on more than 3 numbers** | `LOCK_TOLERANCE` sets a `±` window around the target | Set `LOCK_TOLERANCE = 1` for 3 consecutive numbers (`target ± 1`), or `0` for an exact single number. |
| **Numbers skip when turning the dial fast** | Browser simulator refresh lag during rapid sweeps | Rotate the potentiometer slowly near `~` so each dial step registers cleanly on the LCD and buzzer. |
| **Button press doesn't register** | Click shorter than debounce window | Hold the pushbutton click slightly longer (~50 ms simulation time). |
