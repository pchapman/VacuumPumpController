#include <ArduinoFake.h>
#include <pressure.h>
#include <unity.h>

using namespace fakeit;

void setUp(void) {
  // Reset ArduinoFake before each test
  ArduinoFakeReset();
}

void tearDown(void) {
  // Clean up after each test
}

void test_get_pressure_in_hg(void) {
  // Formula: P_kpa = ( (ADC * (5.0/1023.0)) / 5.0 - 0.92 ) / 0.007652
  // P_inHg = P_kpa * 0.2953
  // ADC = 0 => V = 0 => P_kpa = (0 - 0.92) / 0.007652 = -120.23 -> P_inHg = 35.5 (abs)
  
  float result_0 = Pressure::getPressureInHg(0);
  TEST_ASSERT_FLOAT_WITHIN(1.0, 35.5, result_0); // Tolerance of 1.0 inHg

  // We test a mid range roughly around 500 ADC
  // ADC = 500 => V = 2.443 -> P_kpa = (2.443/5.0 - 0.92) / 0.007652 = -56.36 -> inHg = 16.6
  float result_500 = Pressure::getPressureInHg(500);
  TEST_ASSERT_FLOAT_WITHIN(1.0, 16.64, result_500);

  // High ADC, pressure should be 0 or close to 0 pressure vacuum
  // P = 0 kPa -> ADC roughly 941
  float result_900 = Pressure::getPressureInHg(941);
  TEST_ASSERT_FLOAT_WITHIN(1.0, 0.0, result_900);
}

void test_is_pump_active_calibration_mode(void) {
  // In calibration mode (!isRegulatedMode), if pump is enabled, it's ON.
  bool result = Pressure::isPumpActive(10, 20, 2, false, true);
  TEST_ASSERT_TRUE(result);
}

void test_is_pump_active_disabled(void) {
  // If pump is disabled, it MUST be off.
  bool result = Pressure::isPumpActive(10, 20, 2, true, false);
  TEST_ASSERT_FALSE(result);
}

void test_hysteresis_cycle(void) {
  int pressureSetting = 20;
  int hysteresis = 2;

  // Initial state: pump is disabled.
  TEST_ASSERT_FALSE(Pressure::isPumpActive(0, pressureSetting, hysteresis, true, false));

  // Condition 1: Pump is enabled, pressure (0) is less than setting (20).
  // Pump should turn ON to start pulling vacuum.
  TEST_ASSERT_TRUE(Pressure::isPumpActive(0, pressureSetting, hysteresis, true, true));

  // Condition 2: Pressure is increasing but still below target.
  // Pump should remain ON.
  TEST_ASSERT_TRUE(Pressure::isPumpActive(15, pressureSetting, hysteresis, true, true));

  // Condition 3: Pressure reaches target.
  // Pump should turn OFF.
  TEST_ASSERT_FALSE(Pressure::isPumpActive(20, pressureSetting, hysteresis, true, true));

  // Condition 4: Pressure drops slightly, but still within hysteresis (e.g. 19).
  // Target is 20, turn on threshold is 18. Pump should remain OFF.
  TEST_ASSERT_FALSE(Pressure::isPumpActive(19, pressureSetting, hysteresis, true, true));

  // Condition 5: Pressure drops below hysteresis threshold (17 < 18).
  // Pump should turn ON again.
  TEST_ASSERT_TRUE(Pressure::isPumpActive(17, pressureSetting, hysteresis, true, true));

  // Turn off pump manual disable
  TEST_ASSERT_FALSE(Pressure::isPumpActive(17, pressureSetting, hysteresis, true, false));
}

int main(int argc, char **argv) {
  UNITY_BEGIN();
  RUN_TEST(test_get_pressure_in_hg);
  RUN_TEST(test_is_pump_active_calibration_mode);
  RUN_TEST(test_is_pump_active_disabled);
  RUN_TEST(test_hysteresis_cycle);
  return UNITY_END();
}
