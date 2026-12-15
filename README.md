# Automatic Dual-Axis Solar Tracker

An Arduino UNO solar-tracking prototype using four LDRs and two servo motors, with an optional LCD, voltage/current monitoring and a local live dashboard.

## Project capabilities
- Four-quadrant LDR sensing and dual-axis servo tracking.
- Averaged readings, adjustable deadband, travel limits and low-light standby.
- Optional 16x2 I2C LCD.
- Optional panel and battery-line voltage/current monitoring using two INA219 modules.
- Calculated panel power and accumulated energy (Wh).
- Optional Python/Flask dashboard receiving JSON telemetry over USB serial.

## Hardware
Core tracker:
- Arduino UNO, four LDRs and four 10 kOhm divider resistors.
- Two suitable hobby servos and a stable two-axis mount.
- Cross-shaped shade between the LDRs.

Enhanced monitoring:
- 16x2 I2C LCD (default address 0x27).
- Two INA219 modules at unique I2C addresses 0x40 and 0x41.
- Computer with USB for the optional dashboard.

Use a separate regulated servo supply sized for servo stall current; join its ground to Arduino GND. Never power loaded servos from the UNO 5V pin.

## Repository layout
- arduino/DualAxisSolarTracker.ino — original core tracker.
- arduino/EnhancedSolarTracker.ino — LCD and INA219 telemetry version.
- dashboard/ — local Flask and serial dashboard.
- docs/wiring.md — original tracker wiring.
- docs/testing-and-calibration.md — calibration and test guide.
- docs/enhanced-hardware-and-dashboard.md — added hardware and dashboard setup.

## Quick start: core tracker
Wire LDRs to A0-A3 and servo signals to D9/D10. Open the original sketch in Arduino IDE, select Arduino UNO, compile and upload. Open Serial Monitor at 9600 baud.

## Enhanced version
Install the Adafruit INA219 and a compatible LiquidCrystal_I2C library. Connect LCD and both INA219 devices to UNO I2C (A4 SDA, A5 SCL); configure the INA219 modules to unique addresses 0x40 and 0x41. Upload arduino/EnhancedSolarTracker.ino.

For the optional dashboard, open a terminal in dashboard/, install dependencies with python -m pip install -r requirements.txt, then run python app.py. Connect the UNO by USB and open http://127.0.0.1:5000. If serial auto-detection fails, set ARDUINO_PORT to the correct port. Close Serial Monitor before launching the dashboard.

## Electrical safety
INA219 breakout boards are not isolated and have limited voltage/current ratings. Verify the exact module ratings and wiring before use. Many common boards are rated for low-voltage systems up to around 26 V, but ratings vary. Use a proper solar charge controller, fuses, correctly rated conductors and a regulated power supply. Never connect a solar panel or battery directly to Arduino pins. Do not use INA219 as a charge controller or battery protection device. For higher-power systems use appropriately rated isolated transducers and qualified design review.

Battery voltage/current readings are not a certified state-of-charge estimate. Energy integration resets when the Arduino restarts. Validate readings against trusted instruments. This repository has not been physically hardware-tested in your environment; compile, calibrate and test each subsystem safely before connecting a panel or battery.

## License
MIT. See LICENSE.
