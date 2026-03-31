# Vacuum Pump Controller
![Vacuum Pump Controller Logo](images/logo.png)

A custom Arduino-based controller (using ATmega328 / Arduino Nano) designed to intelligently monitor and regulate a vacuum pumping system.

## Project Overview

This project provides a robust hardware interface to automate a vacuum pump. By reading from an analog vacuum pressure sensor, the controller maintains a target vacuum pressure (measured in inches of mercury, `inHg`). It achieves this by toggling a high-voltage relay to automatically start and stop the pump, obeying a user-configurable pressure setpoint and hysteresis window to prevent rapid on/off cycling of the pump mechanism.

Whenever the system is perfectly tuned, it ensures pressure is properly maintained without burning out the pump.

## How the Interface Works

The front panel interface allows for immediate physical tuning and monitoring without the need for external software or computers. It uses buttons, potentiometers, LEDs, and a character LCD display.

### Physical Controls (Inputs)
*   **Mode Button:** Toggles the system between **Regulated Mode** and **Calibration Mode**.
    *   *Regulated Mode:* The system operates automatically, reading sensors and automatically toggling the pump relay based on the setpoint.
    *   *Calibration/Manual Mode:* Automation is paused, allowing the user to configure limits or perform maintenance without the pump kicking on unexpectedly.
*   **Pump Enable Button:** A direct hardware toggle that arms/disarms the pump relay circuit. When disarmed, the pump cannot turn on regardless of the pressure readings.
*   **Target Pressure Dial (Potentiometer):** Used to dial in the desired maximum vacuum pressure, mapped from 0 to 30 inHg.
*   **Hysteresis Dial (Potentiometer):** Used to set the slack or "variance" allowed before the pump kicks back on. (e.g. If the Target is 20 inHg, and Hysteresis is 2, the pump turns on when pressure dips below 18 inHg, and stops when 20 inHg is reached).

### Visual Feedback (Outputs)
*   **LCD Display (16x2 Character):** Provides real-time telemetry of the system state.
    *   **Top Row:** Displays the active Mode (`REGULATED` or `CALIBRATION`), and shows `>>` in the top right corner if the pump is currently armed/enabled.
    *   **Bottom Row:** Displays the numeric values formatted as `[Hysteresis]      [Current Pressure]/[Target Pressure]`.
*   **Mode LED:** Illuminates to provide a quick visual indication that the controller is actively regulating. 
*   **Pump LED:** Indicates if the pump relay is currently enabled.

## Code Structure

Developed using PlatformIO, the codebase is abstracted into logical single-responsibility modules:
*   **`ControllerState`**: The brain of the operation. Polls analog pins, reads button states, debounces inputs, and determines the target state of the pump.
*   **Hardware Abstactions**: The `Lcd`, `Led`, and `Relay` namespaces are driven purely by the system state, effectively decoupling display and control logic from the raw sensor inputs.
