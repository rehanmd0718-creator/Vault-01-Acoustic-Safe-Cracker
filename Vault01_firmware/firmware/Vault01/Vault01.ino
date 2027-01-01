// =============================================================================
// Vault-01: Acoustic Safe-Cracking Simulator (Modular Arduino Uno Edition)
// Target Board : Arduino Uno R3 (ATmega328P)
// Libraries    : Wire, LiquidCrystal_I2C, Servo
// =============================================================================

#include "HardwareInit.h"
#include "VaultStateMachine.h"

void setup() {
  HardwareInit::beginAll();
  VaultStateMachine::begin();
}

void loop() {
  VaultStateMachine::update(millis());
}
