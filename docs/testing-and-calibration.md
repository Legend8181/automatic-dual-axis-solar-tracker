# Testing and Calibration

## Before powering on
- [ ] Verify each LDR divider is wired to the intended analog input.
- [ ] Verify servo signal pins D9 and D10.
- [ ] Confirm the external servo supply voltage matches the servo rating.
- [ ] Confirm external supply ground and Arduino GND are connected.
- [ ] Check that the mechanism cannot hit a hard stop.
- [ ] Keep the solar panel disconnected or mechanically unloaded for first tests.

## Upload and serial test
1. Open `arduino/DualAxisSolarTracker.ino` in Arduino IDE.
2. Select the correct board and port (Arduino UNO for an UNO).
3. Compile and upload.
4. Open Serial Monitor at 9600 baud.
5. Shine a light on each LDR separately and verify the corresponding reading changes.

## Direction calibration
The sketch assumes a higher reading means brighter light (configurable with `LDR_BRIGHTER_IS_HIGHER`).

1. Illuminate the left LDR pair more strongly. Observe pan movement.
2. The mount should turn toward the brighter side. If it turns away, change `PAN_DIRECTION` from 1 to -1 (or vice versa).
3. Illuminate the top pair more strongly. Verify tilt direction.
4. If tilt moves away from the brighter side, invert `TILT_DIRECTION`.
5. Repeat with the right and bottom pairs.

Servo orientation and linkage geometry differ, so direction settings must be tested on the actual assembly.

## Tune tracking
- `TRACKING_DEADBAND`: increase if the mount hunts or jitters; decrease if it does not respond to small light differences.
- `SERVO_STEP_DEGREES`: reduce for gentler movement; increase only if the mount is stable.
- `SAMPLE_INTERVAL_MS`: controls how often the system samples and attempts to track.
- `LOW_LIGHT_THRESHOLD`: measure average ADC readings in darkness and ordinary indoor/outdoor light, then set a threshold between them. ADC values range from 0 to 1023.
- `SERVO_MIN_ANGLE` and `SERVO_MAX_ANGLE`: set conservative limits for the physical mechanism. Software limits do not replace mechanical stops.

## Acceptance tests

| Test | Action | Expected result |
|---|---|---|
| Startup | Power on | Servos move to configured start angles |
| Sensor response | Shine light on each LDR | Correct sensor reading changes |
| Pan direction | Brighten left, then right | Pan moves toward brighter side after direction calibration |
| Tilt direction | Brighten top, then bottom | Tilt moves toward brighter side after direction calibration |
| Deadband | Illuminate sensors evenly | Servos largely hold position |
| Low light | Cover all LDRs | State reports low-light standby; position is held |
| Travel limits | Apply strong directional light | Angles remain within configured limits |
| Serial output | Observe monitor | Sensor readings, average, angles and state are reported |

## Known limitations
- Sensor readings depend on LDR characteristics, resistor tolerance, ambient conditions and geometry.
- This basic controller does not measure panel output power or prove that tracking improves energy yield.
- The low-light threshold is a fixed ADC threshold and must be calibrated.
- There is no feedback from the servo shaft; reported angles are commanded positions, not measured positions.
- Outdoor deployment requires weather protection, cable management and a mount designed for wind loads.
