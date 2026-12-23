#!/usr/bin/env python3
"""
1D inverted-pendulum balance simulation for the DIY Floatwheel.

Mirrors the complementary filter, PID gains, and safety cutoffs used in
balance_controller/balance_controller.ino so you can sanity-check tuning
parameters on a laptop before powering the 350W hub motor.

Run:
    python3 software/balance_sim.py
"""

from dataclasses import dataclass
import math


@dataclass
class SimConfig:
    dt: float = 0.005              # 200 Hz control loop
    duration: float = 4.0          # seconds
    alpha: float = 0.98            # complementary filter weight on gyro
    kp: float = 12.0               # proportional gain (%/deg)
    ki: float = 0.8                # integral gain (%/deg*s)
    kd: float = 0.45               # derivative gain (%/deg/s)
    integral_limit: float = 40.0
    max_tilt_deg: float = 35.0
    gravity_gain: float = 18.0     # linearized m*g*L / I (deg/s^2 per deg)
    motor_gain: float = 2.6        # wheel torque authority (deg/s^2 per %)
    damping: float = 1.4           # rotational damping (1/s)


def run_simulation(cfg: SimConfig, initial_pitch_deg: float = 6.0) -> list[tuple[float, float, float, float, bool]]:
    pitch = initial_pitch_deg
    rate = 0.0
    est_pitch = 0.0
    integral = 0.0
    fault = False
    history: list[tuple[float, float, float, float, bool]] = []

    steps = int(cfg.duration / cfg.dt)
    for i in range(steps):
        t = i * cfg.dt

        # Simulated bump/disturbance at t = 1.5s
        disturbance = 38.0 if 1.50 <= t < 1.58 else 0.0

        # Complementary filter (ideal sensor readings with small offset)
        accel_pitch = pitch
        gyro_rate = rate
        est_pitch = cfg.alpha * (est_pitch + gyro_rate * cfg.dt) + (1.0 - cfg.alpha) * accel_pitch

        if abs(est_pitch) > cfg.max_tilt_deg:
            fault = True

        if fault:
            cmd_pct = 0.0
        else:
            integral = max(-cfg.integral_limit, min(cfg.integral_limit, integral + est_pitch * cfg.dt))
            raw = cfg.kp * est_pitch + cfg.ki * integral + cfg.kd * gyro_rate
            cmd_pct = max(-100.0, min(100.0, raw))

        # Simple inverted-pendulum plant dynamics
        accel = (cfg.gravity_gain * math.sin(math.radians(pitch)) * (180.0 / math.pi)
                 - cfg.motor_gain * cmd_pct
                 - cfg.damping * rate
                 + disturbance)
        rate += accel * cfg.dt
        pitch += rate * cfg.dt

        if i % 40 == 0 or i == steps - 1:  # Print every 0.2s
            history.append((t, pitch, est_pitch, cmd_pct, fault))

    return history


def main() -> None:
    cfg = SimConfig()
    print(f"Floatwheel Balance Sim (Kp={cfg.kp}, Ki={cfg.ki}, Kd={cfg.kd}, 200 Hz)")
    print(f"{'t(s)':>6}  {'pitch(deg)':>10}  {'est(deg)':>9}  {'motor(%)':>9}  {'status':>8}")
    print("-" * 52)
    for t, pitch, est, cmd, fault in run_simulation(cfg):
        status = "FAULT" if fault else "ACTIVE"
        print(f"{t:6.2f}  {pitch:10.2f}  {est:9.2f}  {cmd:9.1f}  {status:>8}")


if __name__ == "__main__":
    main()
