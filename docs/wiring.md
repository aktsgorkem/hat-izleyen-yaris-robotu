# Wiring (Arduino Nano)

| Part | Pin | Nano |
|---|---|---|
| Sensor 1 (far left) … 5 (far right) | OUT | A0, A1, A2, A3, A6 |
| Sensor IR LED control (LEDON / CTRL on a QTR) | | D12 |
| Marker sensor (right) | OUT | A7 |
| TB6612 PWMA / AIN1 / AIN2 (left motor) | | D5 / D7 / D8 |
| TB6612 PWMB / BIN1 / BIN2 (right motor) | | D6 / D9 / D4 |
| TB6612 STBY | | D10 |
| TB6612 VM | | Battery + (7.4 V) |
| TB6612 VCC | | 5 V |
| Button | | D2 ↔ GND |
| Buzzer | | D3 |
| Status LED | | D13 (on-board) |

> On the Nano, A6 and A7 are **analog-only** inputs (`digitalRead` doesn't work on them); this project reads
> them with `analogRead`. An Uno has no A6/A7: wire sensor 5 to A4 and the marker sensor to A5, and change `Config.h`.

## Mechanical tips

- The sensor array should sit **3–5 mm** above the floor. Too high and the black/white difference gets small
  and calibration fails.
- The sensors should be **in front of** the wheel axle (5–8 cm). The further forward, the earlier the robot
  sees a corner, but the more it tends to oscillate.
- Keep the centre of mass low and close to the wheels. Battery at the very bottom.
- Use a ball caster rather than a swivel caster so friction stays low.
