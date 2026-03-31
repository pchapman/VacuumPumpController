#ifndef PIN_MAP_H
#define PIN_MAP_H

namespace PinMap {

// Wiring map. <LCD PIN>_<WIRE COLOR> = <ARDUINO DIGITAL PIN>
const uint8_t LCD_RS_YELLOW = 2;
const uint8_t LCD_E_BLUE = 3;
const uint8_t LCD_D4_WHITE = 4;
const uint8_t LCD_D5_GREEN = 5;
const uint8_t LCD_D6_BLUE = 6;
const uint8_t LCD_D7_YELLOW = 7;

// Led Indicator
const uint8_t LED_MODE_INDICATOR = 10;
const uint8_t LED_PUMP_INDICATOR = 11;

// Relay
const uint8_t RELAY = 12;

// Button pins
const uint8_t MODE_BUTTON = 8;
const uint8_t PUMP_BUTTON = 9;

// Potentiometer pins
const int PRESSURE_POT = A0;
const int HYSTERESIS_POT = A1;

// Sensor pins
const int PRESSURE_SENSOR = A2;
const uint8_t SOLENOID_VALVE = 9;

// Other constants
// EEPROM address for calibration value
const uint8_t CALIBRATION_EEPROM_ADDRESS = 0;
}  // namespace PinMap

#endif  // PIN_MAP_H