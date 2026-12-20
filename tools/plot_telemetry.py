"""Plots a telemetry log from the line follower racer.

1. Connect the robot over USB, open the Serial Monitor at 115200 baud and type `tel`.
2. Move the robot along the track by hand (or drive it if the USB cable is long enough).
3. Copy the lines from the Serial Monitor and save them as `log.txt`.
4. python tools/plot_telemetry.py log.txt

Line format: position,error,speed,correction  (other lines are skipped)
"""
import sys


def read(path):
    position, error, speed, corr = [], [], [], []
    with open(path, encoding="utf-8", errors="ignore") as f:
        for line in f:
            parts = line.strip().split(",")
            if len(parts) != 4:
                continue
            try:
                p, e, s, c = (int(x) for x in parts)
            except ValueError:
                continue
            position.append(p); error.append(e); speed.append(s); corr.append(c)
    return position, error, speed, corr


def summary(error):
    if not error:
        return "No data"
    absolute = [abs(e) for e in error]
    mean = sum(absolute) / len(absolute)
    rms = (sum(e * e for e in error) / len(error)) ** 0.5
    # Number of sign changes: if it's very high the robot is zigzagging (Kp too high / Kd too low)
    crossings = sum(1 for a, b in zip(error, error[1:]) if (a > 0) != (b > 0))
    return (f"Samples: {len(error)}  Mean |error|: {mean:.0f}  RMS: {rms:.0f}  Max: {max(absolute)}\n"
            f"Zero crossings: {crossings} ({crossings / len(error) * 100:.1f}%)  "
            f"-> above 15% means zigzagging: raise Kd or lower Kp")


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 1
    position, error, speed, corr = read(sys.argv[1])
    print(summary(error))
    if not error:
        return 1
    import matplotlib.pyplot as plt
    t = [i * 0.05 for i in range(len(error))]       # 20 Hz
    fig, ax = plt.subplots(3, 1, sharex=True, figsize=(10, 7))
    ax[0].plot(t, error); ax[0].axhline(0, color="k", lw=0.5); ax[0].set_ylabel("Error")
    ax[1].plot(t, corr, color="tab:orange"); ax[1].set_ylabel("PID correction")
    ax[2].plot(t, speed, color="tab:green"); ax[2].set_ylabel("Base speed"); ax[2].set_xlabel("Time (s)")
    for a in ax:
        a.grid(True)
    fig.suptitle("Line follower telemetry")
    plt.tight_layout()
    plt.show()
    return 0


if __name__ == "__main__":
    sys.exit(main())
