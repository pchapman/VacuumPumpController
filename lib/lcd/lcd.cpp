
#include <Arduino.h>
#include <LiquidCrystal.h>
#include <controller_state.h>
#include <lcd.h>
#include <pin_map.h>

namespace Lcd {

const char* CALIBRATION_MODE = "CALIBRATION";
const char* REGULATED_MODE = "REGULATED  ";
const char* PUMP_ENABLED = ">>";
const char* PUMP_DISABLED = "  ";
const char* STARTING = "Starting...";

// LCD dimensions
const uint8_t LCD_COLUMNS = 16;
const uint8_t LCD_ROWS = 2;

LiquidCrystal lcd(PinMap::LCD_RS_YELLOW,
                  PinMap::LCD_E_BLUE,
                  PinMap::LCD_D4_WHITE,
                  PinMap::LCD_D5_GREEN,
                  PinMap::LCD_D6_BLUE,
                  PinMap::LCD_D7_YELLOW);

State previousState = State();

// Private functions.
void printControllerMode(bool isRegulatedMode) {
  lcd.setCursor(0, 0);
  lcd.print(isRegulatedMode ? REGULATED_MODE : CALIBRATION_MODE);
}

void print(char* text, int line, int column) {
  lcd.setCursor(column, line);
  lcd.print(text);
}

// Private functions.
void printMode(const char* mode) {
  lcd.setCursor(0, 0);
  lcd.print(mode);
}

void printPumpEnabled(bool isActive) {
  print(isActive ? PUMP_ENABLED : PUMP_DISABLED, 0, 14);
}

void printFormattedInt(int value, uint8_t row, uint8_t col) {
  char buffer[3];
  snprintf(buffer, sizeof(buffer), "%02d", value);
  print(buffer, row, col);
}

void printPressureReading(int setting) {
  printFormattedInt(setting, 1, 11);
  print("/", 1, 13);
}

void printPressureSetting(int setting) {
  printFormattedInt(setting, 1, 14);
}

void printHysterersisSetting(int setting) {
  printFormattedInt(setting, 1, 0);
}

State getCurrentState() {
  ControllerState* controllerState = ControllerState::getInstance();
  return controllerState->getState();
}

// Public funcitons
void initialize() {
  lcd.begin(Lcd::LCD_COLUMNS, Lcd::LCD_ROWS);
  lcd.clear();

  State currentState = getCurrentState();
  printControllerMode(currentState.isRegulatedMode);
}

void update() {
  State currentState = getCurrentState();
  if (currentState.isRegulatedMode != previousState.isRegulatedMode) {
    printControllerMode(currentState.isRegulatedMode);
  }

  if (currentState.isPumpEnabled != previousState.isPumpEnabled) {
    printPumpEnabled(currentState.isPumpEnabled);
  }

  if (currentState.currentHysteresisSetting !=
      previousState.currentHysteresisSetting) {
    printHysterersisSetting(currentState.currentHysteresisSetting);
  }

  printPressureReading(currentState.currentPressure);

  if (currentState.currentPressureSetting !=
      previousState.currentPressureSetting) {
    printPressureSetting(currentState.currentPressureSetting);
  }

  previousState = currentState;
}
}  // namespace Lcd
