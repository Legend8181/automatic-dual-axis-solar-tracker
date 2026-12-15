# System Architecture

## Data and control flow

1. Four LDR dividers measure light intensity from the four quadrants.
2. Arduino averages each sensor reading and calculates horizontal and vertical differences.
3. If light is above the configured threshold and error exceeds the deadband, Arduino steps the pan and/or tilt servo within configured angle limits.
4. Optional INA219 modules measure panel and battery-line voltage/current.
5. Arduino estimates instantaneous power as voltage multiplied by current and integrates positive panel power over time to estimate Wh.
6. Arduino updates the LCD and emits one JSON telemetry line over USB serial.
7. Optional Python service reads serial JSON and serves a local browser dashboard.

## Software components
- Firmware: Arduino C++ using Servo, Wire, Adafruit INA219 and LiquidCrystal_I2C.
- Dashboard: Python 3, Flask and pySerial.
- API: GET /api/data returns the latest Arduino telemetry.
- Browser UI: polls the local API once per second.

## Operating boundaries
The dashboard requires a computer physically connected to the UNO. It is not a cloud service and will not receive data when the computer or USB serial link is unavailable. The Arduino remains responsible for tracking even if the dashboard is closed.

The firmware does not implement battery charging, overcharge protection, motor stall detection, weather sensing, remote control or certified battery state-of-charge estimation. Those require additional appropriately rated hardware and engineering validation.
