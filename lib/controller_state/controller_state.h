#ifndef CONTROLLER_STATE_H
#define CONTROLLER_STATE_H

struct State {
  bool isRegulatedMode;  // Which mode is running - REGULATED or CALIBRATION
  bool isPumpEnabled;    // Pump is enabled (i.e., pump can turn on).
  bool isPumpActive;     // Pump is on, creating a vacuuming.
  int currentPressureSetting;    // POT Setting
  int currentHysteresisSetting;  // POT Setting
  int currentPressure;           // Sensor Reading
  int maxPressureSetting;        // Max allowed pressure. Set at calibration.
};

class ControllerState {
 public:
  static ControllerState* getInstance();

  State getState();

 private:
  ControllerState();

  float getAverageReading(int analogPin, int numReadings = 2);
  int getNormalizedInHgValue(int analogPin);
  void setInHgFromPotValue(float potValue, char* pressureSetting);
  static ControllerState* _instance;
  State _state;
};

#endif

// Ditch the chars. Convert those as we print them on the LCD.