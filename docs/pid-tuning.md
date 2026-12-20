# PID Tuning Guide

## What is the error?
`error = position − 2000`. It's 0 when the line is dead centre, −2000 at the far left and +2000 at the far right.

```
correction  = Kp·error + Ki·Σerror·dt + Kd·Δerror/dt
left motor  = speed + correction
right motor = speed − correction
```

Because the error goes up to 2000, Kp is a small number: `Kp = 0.08` gives a correction of 80 at an error of 1000.

## Steps

1. Start with `v=120`, `vmax=120` (speed profile effectively off), `ki=0`, `kd=0`, `kp=0.04`.
2. Raise Kp in steps of 0.02. Once the robot takes the corners but wobbles on straights, Kp is enough.
3. Start Kd at `kd=0.3` and raise it in steps of 0.2. The wobble should die down. If the robot starts to
   jitter and the motors whine, step back.
4. Try raising Kp a little more; thanks to Kd it can now turn sharper without wobbling.
5. Raise `v` in steps of 10. At each speed, repeat steps 2–4 briefly.
6. If the straights are long, set `vmax` 50–80 above `v`.
7. When you like the result, type `save`.

## Tune by measuring

Collect data with the `tel` command, then:
```bash
python tools/plot_telemetry.py log.txt
```
The script prints the mean error and the **zero-crossing rate**:
- A crossing rate above 15% means the robot is zigzagging → raise Kd or lower Kp.
- A mean |error| above 600 means the robot is late in the corners → raise Kp or lower the speed.

## Tuning log

Fill this in on the track so you don't lose track of what you tried.

| # | v | vmax | Kp | Kd | Lap time | Notes |
|---|---|---|---|---|---|---|
| 1 | 120 | 120 | 0.04 | 0 | | |
| 2 | | | | | | |
| 3 | | | | | | |
