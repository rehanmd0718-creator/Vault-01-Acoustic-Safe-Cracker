#include "HardwareInit.h"
#include "BuzzerManager.h"
#include "DialReader.h"
#include "LcdDisplay.h"
#include "ServoBoltController.h"
#include "StatusLedManager.h"

namespace HardwareInit {

void beginAll() {
  DialReader::begin();
  StatusLedManager::begin();
  BuzzerManager::begin();
  ServoBoltController::begin();
  LcdDisplay::begin();
}

}  // namespace HardwareInit
