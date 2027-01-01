#ifndef VAULT_STATE_MACHINE_H
#define VAULT_STATE_MACHINE_H

#include <Arduino.h>
#include "SystemTypes.h"

namespace VaultStateMachine {

void      begin();
void      update(unsigned long now);
GameState getState();

}  // namespace VaultStateMachine

#endif  // VAULT_STATE_MACHINE_H
