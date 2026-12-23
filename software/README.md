# Software

The software folder documents two paths for balancing the DIY Floatwheel:

1. **Standalone DIY Controller (`balance_controller/`)** — An educational ESP32/Arduino sketch for bench testing and early prototypes using the existing **350W brushless hub motor**, a generic motor controller (PWM/DIR or PPM), and an **MPU6050** 6-axis IMU.
2. **Modern 2026 VESC + ReFloat Stack (`vesc_refloat_config.md`)** — The community-standard open-source firmware path for actually riding a self-balancing board reliably at speed, using a VESC-compatible controller running **ReFloat** (which superseded the legacy Float Package).

> **Safety Warning:** Do not stand on a board running experimental custom PID code without a bench test first, a dead-man / footpad sensor cutoff, and full protective gear. For road riding, a properly configured VESC running ReFloat with haptic buzz and pushback is strongly recommended over a raw microcontroller prototype.

## Contents

| Path | Description |
| --- | --- |
| [`balance_controller/balance_controller.ino`](balance_controller/balance_controller.ino) | ESP32/Arduino balancing sketch (MPU6050, complementary filter, PID, footpad safety, tilt cutoff, pushback) |
| [`balance_sim.py`](balance_sim.py) | Zero-dependency Python simulation of the complementary filter and PID balance loop for tuning on a laptop |
| [`vesc_refloat_config.md`](vesc_refloat_config.md) | 2026 guide for migrating to VESC firmware + ReFloat package + companion apps (Float Control / Floaty) |

## Quick Start: Run the Python Simulator

```bash
python3 software/balance_sim.py
```

The simulator prints step-by-step pitch angle, angular velocity, motor command, and whether a tilt-out safety cutoff occurred under a disturbance impulse.

## 2022 → 2026 Ecosystem Changes

| Area | 2022 | 2026 |
| --- | --- | --- |
| Base motor firmware | Early VESC 5.x / custom Arduino | VESC Tool 7.x / 8.x ecosystem |
| Balance package | Legacy Float Package | **ReFloat** (open-source, improved carving & haptic feedback) |
| Phone HUD & tuning | Basic VESC Tool mobile | **Float Control** (iOS/Android + smartwatch) & **Floaty** |
| BMS telemetry | Manual / standalone Bluetooth | Smart **CAN-BUS BMS** integrated into VESC Tool |
| Commercial reference | Floatwheel DIY kit | [Floatwheel ADV / ADV2](https://floatwheel.co) |
