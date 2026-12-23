# Migrating to VESC + ReFloat (2026 Guide)

While [`balance_controller/balance_controller.ino`](balance_controller/balance_controller.ino) is great for learning how an IMU, complementary filter, and PID loop stabilize a 350W brushless hub motor on the bench, the open-source self-balancing community standardized on **VESC** hardware running the **ReFloat** package for daily riding.

## Why ReFloat (Instead of Legacy Float Package)?

By 2025–2026, **ReFloat** superseded the older Float Package for most DIY Floatwheel, Fungineers, and VESC-converted Onewheel builds:

- Cleaner, actively maintained codebase inside the VESC Tool Package Store
- Improved carving and turning feel
- Built-in customizable **haptic feedback / buzz** for speed and duty-cycle warnings
- Flexible `Refloat Cfg` and `AppUI` configuration tabs

## Setup Workflow

1. **Install Base VESC Firmware** using VESC Tool (Desktop or Mobile).
2. **Run Motor Detection (FOC)** — measure resistance, inductance, flux linkage, and Hall sensor table for your hub motor.
   - For the existing **350W hub motor**, keep motor current limits conservative (e.g., 20–30 A motor max, 15 A battery max) to avoid overheating.
3. **Calibrate the IMU** — set board orientation (roll/pitch/yaw offsets) so pitching nose-down reports the expected sign in VESC Tool's Realtime Data tab.
4. **Install the ReFloat Package** from the VESC Tool Package Store.
5. **Configure Safety & Footpad Sensors** — test ADC1/ADC2 footpad voltage thresholds with the wheel off the ground before standing on the board.
6. **Tune Ride Feel with a Companion App:**
   - **Float Control** (Android / iOS + smartwatch HUD, live telemetry charting, custom shaping)
   - **Floaty** (ride stats and quick on-the-go tweaks)

## Baseline Starting Parameters

| Parameter | Conservative 350W DIY Start | Typical High-Power ADV / VESC Build |
| --- | --- | --- |
| Battery Pack | 12S2P (44.4V nom / 50.4V max) | 20S2P (74V nom / 84V max, e.g. Samsung 50S) |
| Duty Cycle Pushback | 70–75% | 80–85% |
| Haptic Buzz | Enabled (early warning) | Enabled (duty + speed alerts) |
| Angle P / Stiffness | Low–Moderate (avoid oscillation) | Tuned higher with stronger ESC/motor |
| Angle D | Light damping | Tuned for zero nose wobble at speed |
| High-Tilt Cutoff | 30°–35° | 30°–45° depending on trail mode |

## Reference Commercial Platform

The commercial evolution of this project — the **[Floatwheel ADV2](https://floatwheel.co)** — ships with:

- **ADV500** VESC-based controller with upgraded heatsink & VESC Express (SD card ride logging)
- **8hp CannonCore Motor V3** (N52 curved magnets, oil-cooling injection port)
- **Smart CAN-BUS BMS** integrated directly with VESC Tool for live cell voltage and temperature diagnostics
