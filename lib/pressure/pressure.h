#ifndef PRESSURE_H
#define PRESSURE_H

#include <Arduino.h>  // Required for Arduino types like int, float

// A static helper class to encapsulate pressure sensor calculations.
// This header file contains the class declaration.
class Pressure {
 public:
  // Define constants for the sensor and conversions.
  // These are declared static const here and defined in the .cpp file.
  static const float SENSOR_SUPPLY_VOLTAGE;
  static const float COEFFICIENT_A;
  static const float OFFSET_B;
  static const float KPA_TO_INHG_CONVERSION_FACTOR;

  /**
   * @brief Calculates the pressure in inches of Mercury (inHg) from the raw
   * analog sensor reading.
   *
   * The MPXV6115V sensor measures gauge pressure, where 0 kPa is atmospheric
   * pressure and negative values indicate vacuum. Vacuum readings in inHg are
   * conventionally expressed as positive values (e.g., "20 inHg vacuum"). This
   * function will output negative values for vacuum, consistent with the kPa
   * gauge representation. To display as a positive vacuum value (e.g., "29.53
   * inHg VACUUM"), take the absolute value of the returned result before
   * printing.
   *
   * @param sensorADCValue The raw 0-1023 analog reading from the Arduino's ADC
   * pin.
   * @return The calculated pressure in inches of Mercury (inHg).
   */
  static float getPressureInHg(float sensorADCValue);

  /**

    /**
     * @brief Determines if the vacuum pump should be active based on pressure
    readings and settings.
     *
     * This function implements hysteresis to prevent rapid cycling of the pump.
     * All pressure and hysteresis values are expected to be on the inHg scale,
    as integers.
     *
     * @param currentPressureInHg The current pressure reading in inHg
    (integer).
     * @param pressureSettingInHg The target pressure setting in inHg (integer).
     * @param hysteresisSettingInHg The hysteresis band in inHg (integer).
     * @param isPumpEnabled A boolean indicating if the pump control logic is
    enabled.
     * @return True if the pump should be active, false otherwise.
     */
  static bool isPumpActive(int currentPressureInHg,
                           int pressureSettingInHg,
                           int hysteresisSettingInHg,
                           bool isRegulatedMode,
                           bool isPumpEnabled);
};

#endif  // PRESSURE_H
