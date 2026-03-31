#include <Arduino.h>
#include <controller_state.h>
#include <pin_map.h>
#include <relay.h>

namespace Relay {
State previousState = State();

void initialize() {
  pinMode(PinMap::RELAY, OUTPUT);
  digitalWrite(PinMap::RELAY, LOW);  // Turn off initially.
}

void update() {
  ControllerState* controllerState = ControllerState::getInstance();
  const State currentState = controllerState->getState();
  if (previousState.isPumpActive != currentState.isPumpActive) {
    digitalWrite(PinMap::RELAY, currentState.isPumpActive ? HIGH : LOW);
  }
  previousState = currentState;
}
}  // namespace Relay
