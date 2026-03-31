#include <Arduino.h>
#include <controller_state.h>
#include <debug.h>
#include <pin_map.h>

namespace Led {
State previousState = State();

State getCurrentState() {
  ControllerState* controllerState = ControllerState::getInstance();
  return controllerState->getState();
}

void setModeLed(bool isRegulatedMode) {
  digitalWrite(PinMap::LED_MODE_INDICATOR, isRegulatedMode ? LOW : HIGH);
}

void setPumpLed(bool isPumpActive) {
  digitalWrite(PinMap::LED_PUMP_INDICATOR, isPumpActive ? HIGH : LOW);
}

void initialize() {
  pinMode(PinMap::LED_MODE_INDICATOR, OUTPUT);
  pinMode(PinMap::LED_PUMP_INDICATOR, OUTPUT);
  State currentState = getCurrentState();
  setModeLed(currentState.isRegulatedMode);
  setPumpLed(currentState.isPumpEnabled);
}

void update() {
  State currentState = getCurrentState();

  if (currentState.isRegulatedMode != previousState.isRegulatedMode) {
    setModeLed(currentState.isRegulatedMode);
  }

  if (currentState.isPumpEnabled != previousState.isPumpEnabled) {
    setPumpLed(currentState.isPumpEnabled);
  }

  previousState = currentState;
}

}  // namespace Led