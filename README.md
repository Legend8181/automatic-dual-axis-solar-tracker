# Automatic Dual-Axis Solar Tracker

An Arduino UNO project that uses four light-dependent resistors (LDRs) and two servo motors to orient a small solar panel toward the brightest light source.

## Features
- Four-quadrant light sensing (top-left, top-right, bottom-left, bottom-right).
- Independent pan and tilt servo control.
- Averaged sensor sampling, configurable deadband and bounded servo travel.
- Low-light/night standby to avoid unnecessary movement.
- Serial diagnostics for sensor values, light level, tracking state and servo angles.
- Hardware, calibration and test guidance.

## Hardware
- Arduino UNO (or compatible 5 V board)
- 4 × LDRs
- 4 × 10 kΩ resistors (one voltage divider per LDR; adjust to suit your LDRs)
- 2 × hobby servo motors compatible with the panel's load
- Cross-shaped shade/baffle between the LDRs
- External regulated servo supply sized for the servos
- Common ground between Arduino and servo supply
- Jumper wires and a stable mechanical mount

> Do not power loaded servos from the Arduino 5 V pin. Use a separate regulated supply with sufficient current capacity. Connect its ground to Arduino GND. Keep fingers clear of moving linkages.

## Repository layout
```
automatic-dual-axis-solar-tracker/
├── arduino/
│   └── DualAxisSolarTracker.ino
├── docs/
│   ├── wiring.md
│   └── testing-and-calibration.md
├── .gitignore
└── README.md
```

## Quick start
1. Wire the four LDR voltage dividers to A0–A3 as described in [docs/wiring.md](docs/wiring.md).
2. Connect the pan servo signal to D9 and tilt servo signal to D10.
3. Install/select the Arduino IDE and select **Arduino UNO**.
4. Open `arduino/DualAxisSolarTracker.ino`, compile and upload.
5. Open Serial Monitor at **9600 baud**.
6. Calibrate the low-light threshold, deadband and direction settings for your sensors and mechanical mount.

The sketch uses only the Arduino core and the built-in `Servo` library.

## Important calibration
- The code assumes a higher analog reading means brighter light. If your divider is wired the other way, change `LDR_BRIGHTER_IS_HIGHER` to `false`.
- If pan or tilt moves away from the brightest quadrant, invert the corresponding `PAN_DIRECTION` or `TILT_DIRECTION` setting.
- Start with the panel disconnected or mechanically unloaded. Verify servo direction and travel before attaching the panel.
- The four sensors should be mounted symmetrically around a small cross-shaped shade. The shade creates directional differences; without it, tracking direction may be unreliable.

## Limitations and safety
This is an educational prototype, not a certified solar installation controller. Servo angle limits do not guarantee mechanical safety; set limits for the actual mount. Protect electronics from weather, provide strain relief, and never look directly at concentrated sunlight. For outdoor use, use weatherproof enclosures and appropriately rated power electronics.

Voltage/current measurement is not included in the base sketch. It can be added with a suitable isolated/appropriately rated sensor module and a separately tested measurement circuit.

## License
MIT License. See [LICENSE](LICENSE).
