# Enhanced Hardware and Dashboard

## Additional components
- 16x2 I2C LCD, commonly address 0x27 (confirm using an I2C scanner).
- Two INA219 voltage/current monitor modules, configured at I2C addresses 0x40 and 0x41.
- Computer with USB connection for optional live dashboard.

## UNO I2C wiring
Connect LCD SDA and both INA219 SDA pins to A4. Connect all SCL pins to A5. Connect module grounds to Arduino GND. Power each module only at a voltage supported by its breakout board. Ensure the two INA219 modules have unique addresses; set the second module address using its address pads/jumpers.

## Measurement placement
Install the panel INA219 in series with the panel positive measurement path and the battery INA219 in series with the battery positive measurement path, observing VIN+ and VIN- labels. Use a proper solar charge controller between panel and battery. Add correctly rated fuses and wiring.

**Safety:** INA219 breakout boards are not isolated and commonly have limited voltage/current ratings (many are rated up to 26 V). Verify the exact module specification. Do not connect a panel or battery directly to Arduino pins. Do not use an INA219 as a charge controller or battery protection device. Higher-voltage/high-current systems require appropriately rated isolated sensors and qualified review. Battery voltage/current alone does not provide a reliable state-of-charge estimate.

## Firmware libraries
Install Adafruit INA219 and a compatible LiquidCrystal_I2C library using Arduino Library Manager. Upload arduino/EnhancedSolarTracker.ino. Existing LDR and servo wiring remains unchanged.

## Run the local dashboard
1. Connect Arduino UNO to a computer by USB.
2. Open a terminal in dashboard/.
3. Run: python -m pip install -r requirements.txt
4. If auto-detection fails, set ARDUINO_PORT to the serial port (COM3 on Windows or /dev/ttyACM0 on Linux).
5. Run: python app.py
6. Open http://127.0.0.1:5000 in that computer's browser.
7. Close Arduino Serial Monitor first; it normally locks the serial port.

The dashboard is local-only. Do not expose Flask's development server directly to the public internet.

## Validation
Compare voltage/current against a trusted multimeter/DC meter before relying on readings. Energy is integrated from positive panel power and resets on Arduino restart. Check LCD address, I2C wiring, unique INA219 addresses, servo external supply and common ground if troubleshooting.
