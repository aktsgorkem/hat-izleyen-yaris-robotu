# Line Follower Racer

*[Türkçe](README.tr.md)*

Firmware for a fast line-following robot, aimed at school and Teknofest-style line races. Most line followers
I saw were "if the left sensor sees black, turn left". I wanted to see what the faster robots do differently,
so this one measures exactly where the line is, runs a PID loop on it and speeds up on straights.

## What it does

- **Knows how far off the line it is.** Five analog sensors and a weighted average give a position from
  0 to 4000, not just "left" or "right".
- **Ignores room lighting.** Each sensor is read once with its IR LED on and once with it off, and only the
  difference is used, so sunlight or a bright hall doesn't confuse it.
- **Calibrates itself.** Hold the button for a second and the robot turns left and right on the spot,
  learns the black and white value of every sensor and saves them to EEPROM.
- **Goes faster where it can.** After 150 ms on a straight it ramps up to top speed, and it drops back to
  corner speed the moment the error grows.
- **Finds the line again.** If the line disappears it turns hard toward the side where it last saw it.
- **Times its laps.** A marker sensor on the right sees the start/finish marker, prints each lap time and
  the best lap, and stops after a set number of laps.
- **Can be tuned without re-uploading.** Commands like `kp=0.1` or `v=160` over serial, `save` to keep them.

## Parts

Arduino Nano, a QTR-5A (or five TCRT5000s), a TB6612FNG motor driver (much more efficient than an L298N),
two N20 micro gear motors, a 2S LiPo, one more TCRT5000 for the lap marker, a button, a buzzer and an LED.
Wiring and a few mechanical tips are in [docs/wiring.md](docs/wiring.md).

## Running it

1. Open `line_follower/line_follower.ino` in the Arduino IDE, select **Arduino Nano** and upload.
2. Put the robot on the line and **hold the button for 1 second**. It turns on the spot for 3 seconds to
   calibrate. One short beep means it worked; a long beep means a sensor never saw both colours, usually
   because the array is mounted too high.
3. **Short press** the button: a 3-second countdown and the race starts. Another short press stops it.

Serial commands (115200 baud):

| Command | Meaning |
|---|---|
| `kp=0.08` `ki=0` `kd=0.9` | PID gains |
| `v=150` / `vmax=230` | Corner speed / top speed on straights |
| `laps=2` | Stop after this many laps (0 = never) |
| `show` `save` `defaults` | Print, save to EEPROM, reset parameters |
| `cal` `start` `stop` | Calibrate, start, stop |
| `sensors` | Print the sensor values and position |
| `tel` | Telemetry on/off (position, error, speed, correction) |

## The tricky parts

- **Telling corners from straights.** Speeding up as soon as the error is small would make the speed jump around in
  S-bends. Requiring 150 ms of small error before accelerating, and ramping up a little each loop, keeps it calm.
- **Saving settings safely.** Parameters go to EEPROM with a signature and a checksum. A struct has padding
  bytes, so I zero the whole struct before filling it; otherwise the checksum could change from one boot to the next.
- **PID tuning.** It always comes down to the track. My method is in [docs/pid-tuning.md](docs/pid-tuning.md):
  Kp until it takes the corners, Kd until the wobble stops, then speed. `tools/plot_telemetry.py` turns a
  telemetry log into graphs and tells you whether the robot is zigzagging.

There's also a [race day checklist](docs/race-day.md).

## Tests

The position, speed profile, lap timer and parameter parsing have 24 tests that run on a PC, and the
whole sketch is compiled and run against a fake Arduino API:

```bash
cd test && ./run_tests.sh
```

So far it has been tested this way, not on a built robot.

## What's next

Reading the track's curve markers to brake before a corner instead of in it, and saving a "map" of the
first lap to go faster on the second.

---
*This is a study project. I wrote it together with Claude, an AI assistant, and I'm using it to learn how
each part works.*
