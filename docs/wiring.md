# Wiring Guide

## Pin assignment

| Component | Arduino connection |
|---|---|
| Top-left LDR divider midpoint | A0 |
| Top-right LDR divider midpoint | A1 |
| Bottom-left LDR divider midpoint | A2 |
| Bottom-right LDR divider midpoint | A3 |
| Pan servo signal | D9 |
| Tilt servo signal | D10 |
| LDR divider supply | 5V and GND |
| Servo supply ground | Arduino GND (common ground) |

## LDR voltage divider (repeat four times)

The base sketch expects the LDR on the 5 V side and a fixed resistor on the GND side:

```
Arduino 5V ---- LDR ----+---- Arduino analog input (A0/A1/A2/A3)
                        |
                      10 kΩ
                        |
Arduino GND ------------+
```

With this arrangement, the analog reading generally rises as light increases. If your LDR/resistor arrangement is reversed, set `LDR_BRIGHTER_IS_HIGHER = false` in the sketch.

Use one divider per LDR. Keep the four LDRs physically similar and mount them at the four corners of a small cross-shaped shade so the shade casts a directional shadow.

## Servo power

- Servo signal wires connect to D9 and D10.
- Servo power wires connect to a separate regulated supply matching the servo manufacturer's voltage specification.
- Connect the external supply ground to Arduino GND.
- Do not draw servo motor current from the Arduino 5 V pin. Servos can draw substantial current, especially when starting or stalled.
- Use a supply sized for the combined peak current of both servos. Add suitable decoupling near the servo supply if needed.
- Check servo wire colors and pinout against the manufacturer's documentation; colors are not universal.

## Mechanical setup

1. Secure the panel and both servo brackets.
2. Ensure the pan and tilt axes move freely without cable snagging.
3. Set safe physical travel limits before connecting the panel.
4. Keep the LDR cross/shade aligned with the panel's intended pointing direction.
5. Test the unloaded mount before attaching the panel.

## Simplified system diagram

```mermaid
flowchart LR
  A[Four LDR voltage dividers] --> B[Arduino UNO]
  B --> C[Pan servo - D9]
  B --> D[Tilt servo - D10]
  E[External regulated servo supply] --> C
  E --> D
  E --- F[Common ground with Arduino]
  B --> G[Serial Monitor]
```

## Safety
Disconnect power before changing wiring. Avoid short circuits, protect the electronics from rain, and use a mechanically stable mount. Do not exceed the voltage/current ratings of the board, sensors, servos, or power supply.
