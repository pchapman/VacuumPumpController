#include "pressure.h"

// Define the static constants here, matching the declarations in the .h file.
// These must be defined in one .cpp file to avoid multiple definition errors.
// https://www.nxp.com/docs/en/data-sheet/MPXV6115V.pdf
const float Pressure::SENSOR_SUPPLY_VOLTAGE =
    5.0;  // Volts (Use your actual measured 5V)
const float Pressure::COEFFICIENT_A = 0.007652;
const float Pressure::OFFSET_B = 0.92;
const float Pressure::KPA_TO_INHG_CONVERSION_FACTOR = 0.2953;

// Implementation of the getPressureInHg function.
float Pressure::getPressureInHg(float sensorADCValue) {
  // 1. Convert the raw ADC value to voltage.
  // Assuming Arduino's default 5V AREF, 1024 steps (0-1023).
  // If analogReference(EXTERNAL) is used, ensure SENSOR_SUPPLY_VOLTAGE matches
  // that.
  float vOutVolts = sensorADCValue * (SENSOR_SUPPLY_VOLTAGE / 1023.0);

  // 2. Calculate the pressure in kPa using the rearranged transfer function.
  // Rearranged formula: P = (V_OUT / V_S - 0.92) / 0.007652
  float pressureKPa =
      (vOutVolts / SENSOR_SUPPLY_VOLTAGE - OFFSET_B) / COEFFICIENT_A;

  // 3. Convert pressure from kPa to inHg.
  float pressureInHg = pressureKPa * KPA_TO_INHG_CONVERSION_FACTOR;

  return abs(pressureInHg);
}

// Implementation of the isPumpActive function.
// All pressure and hysteresis values are now handled as integers.
bool Pressure::isPumpActive(int currentPressureInHg,
                            int pressureSettingInHg,
                            int hysteresisSettingInHg,
                            bool isRegulatedMode,
                            bool isPumpEnabled) {
  // Calibration mode and pump is enabled, should be active.
  if (!isRegulatedMode && isPumpEnabled) {
    return true;
  }

  // Static variable to store the pump's physical state (ON/OFF) across function
  // calls.
  static bool pumpIsCurrentlyActive = false;
  // Static variable to track if the regulated mode has been "initialized"
  // since isPumpEnabled was last true. This handles the initial turn-on
  // condition.
  static bool regulatedModeInitialized = false;

  // Define the hysteresis threshold for turning ON.
  // The pump turns ON when pressure drops below (setting - hysteresis).
  int turnOnThreshold = pressureSettingInHg - hysteresisSettingInHg;

  // Condition 1: If pump control is NOT regulated, reset state and turn off
  // pump.
  if (!isPumpEnabled) {
    pumpIsCurrentlyActive = false;
    regulatedModeInitialized = false;
    return false;
  }

  // --- Logic when isPumpEnabled is TRUE ---

  if (!regulatedModeInitialized) {
    // This is the first time `isPumpEnabled` is true in this cycle.
    // The pump should only turn ON if the pressure is below the main setting.
    // It does NOT use the hysteresis threshold for the very first activation.
    regulatedModeInitialized = true;  // Mark as initialized
    if (currentPressureInHg < pressureSettingInHg) {
      pumpIsCurrentlyActive = true;  // Turn pump ON
    } else {
      pumpIsCurrentlyActive =
          false;  // Pressure is already at or above setting, so pump stays off.
    }
  } else {
    // Normal hysteresis operation after initial activation.
    if (pumpIsCurrentlyActive) {
      // Pump is currently ON. It should remain ON until it reaches or exceeds
      // the pressureSetting. Condition 3: isPumpActive must remain on until it
      // reaches currentPressureSetting
      if (currentPressureInHg >= pressureSettingInHg) {
        pumpIsCurrentlyActive = false;  // Turn pump OFF
      }
    } else {
      // Pump is currently OFF. It should turn ON only if pressure falls below
      // the hysteresis threshold. Condition 2: currentPressure must be below
      // (currentPressureSetting - currentHysteresisSetting) Condition 4: once
      // on, isPumpActive must not turn back on until its fallen outside the
      // currentPressureSetting - currentHysteresisSetting.
      if (currentPressureInHg < turnOnThreshold) {
        pumpIsCurrentlyActive = true;  // Turn pump ON
      }
    }
  }

  return pumpIsCurrentlyActive;
}
