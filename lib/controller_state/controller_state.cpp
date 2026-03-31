#include <Arduino.h>
#include <controller_state.h>
#include <debug.h>
#include <pin_map.h>
#include <pressure.h>

const uint8_t modeDebounceMs = 50;  // milliseconds
unsigned long lastModeCheck = 0;

const uint8_t pumpRegulatedDebounceMs = modeDebounceMs;
unsigned long lastPumpRegulatedCheck = 0;

ControllerState::ControllerState() {
  // Initialize button pins as inputs with internal pull-up resistors
  pinMode(PinMap::MODE_BUTTON, INPUT_PULLUP);
  pinMode(PinMap::PUMP_BUTTON, INPUT_PULLUP);
}

ControllerState* ControllerState::_instance = nullptr;

ControllerState* ControllerState::getInstance() {
  if (_instance == nullptr) {
    _instance = new ControllerState();
    _instance->getState();
  }

  return _instance;
}

float ControllerState::getAverageReading(int analogPin, int numReadings) {
  float sum = 0.0;
  for (int i = 0; i < numReadings; i++) {
    sum += analogRead(analogPin);
  }
  return sum / numReadings;
}

int ControllerState::getNormalizedInHgValue(int analogPin) {
  float averageReading = getAverageReading(analogPin);
  return static_cast<int>(map(averageReading, 0, 1023, 0, 30));
}

void ControllerState::setInHgFromPotValue(float potValue,
                                          char* pressureSetting) {
  dtostrf(potValue, 2, 0, pressureSetting);
  Debug::print(pressureSetting);
}

State ControllerState::getState() {
  const unsigned long currentTime = millis();
  if (currentTime - lastModeCheck >= modeDebounceMs) {
    bool isRegulatedMode = digitalRead(PinMap::MODE_BUTTON) == HIGH;
    if (isRegulatedMode != _state.isRegulatedMode) {
      lastModeCheck = currentTime;
      _state.isRegulatedMode = isRegulatedMode;
      Debug::print(_state.isRegulatedMode ? "REGULATED MODE" : "MANUAL MODE");
    }
  }

  int currentPressureSetting = getNormalizedInHgValue(PinMap::PRESSURE_POT);
  if (currentPressureSetting != _state.currentPressureSetting) {
    _state.currentPressureSetting = currentPressureSetting;
  }

  int currentHysteresisSetting = getNormalizedInHgValue(PinMap::HYSTERESIS_POT);
  if (currentHysteresisSetting != _state.currentHysteresisSetting) {
    _state.currentHysteresisSetting = currentHysteresisSetting;
  }

  int currentPressure =
      Pressure::getPressureInHg(getAverageReading(PinMap::PRESSURE_SENSOR));
  if (currentPressure != _state.currentPressure) {
    _state.currentPressure = currentPressure;
  }

  if (currentTime - lastPumpRegulatedCheck >= pumpRegulatedDebounceMs) {
    bool isPumpEnabled = digitalRead(PinMap::PUMP_BUTTON) == LOW;
    if (isPumpEnabled != _state.isPumpEnabled) {
      lastPumpRegulatedCheck = currentTime;
      _state.isPumpEnabled = isPumpEnabled;
      Debug::print(_state.isPumpEnabled ? "PUMP REGULATED"
                                        : "PUMP NOT REGULATED");
    }
    _state.isPumpActive = Pressure::isPumpActive(
        _state.currentPressure, _state.currentPressureSetting,
        _state.currentHysteresisSetting, _state.isRegulatedMode,
        _state.isPumpEnabled);

    Debug::print(_state.isPumpActive ? "PUMP ACTIVE" : "PUMP OFF");
  }

  return State(_state);
}
