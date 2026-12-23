# Hardware

DIY self-balancing one-wheel project inspired by the original Onewheel and the DIY Floatwheel kit (started January 2022 in collaboration with students at SSIS, updated December 2026).

![AI-generated 2026 concept of the completed DIY Floatwheel](../docs/concept-2026.jpg)

## Current Parts & 2026 Upgrade Path

| Component | On Hand / 2022 Plan | 2026 Recommended Upgrade | Commercial Reference ([Floatwheel ADV2](https://floatwheel.co)) |
| --- | --- | --- | --- |
| **Motor** | 350W brushless hub motor | 750W–2kW+ high-torque hub motor (e.g. CannonCore / Hypercore / Superflux) | 8hp CannonCore Motor V3 (N52 curved magnets, oil-cooling port) |
| **Motor Controller** | Generic brushless motor controller | VESC-compatible ESC (Ubox, Tronic, Thor, LFocer) running **ReFloat** | ADV500 Controller + VESC Express (SD card ride logging) |
| **IMU / Balance MCU** | ESP32 + MPU6050 (prototype) | Built-in IMU on VESC controller | Integrated IMU on ADV500 |
| **Battery** | 12S2P NCR18650B (44.4–50.4V) | High-drain 21700 pack (e.g. 16S–20S) + Smart CAN-BUS BMS | 84V 10Ah (740Wh) 20S2P Samsung 50S + Smart CAN-BUS BMS |
| **Footpad Sensors** | Planned dual-zone sensor | Dual-zone pressure / Hall-effect footpad connected to ADC1/ADC2 | Dual-zone integrated footpad sensor |
| **Frame & Rails** | Anodized machined aluminum rails + axle blocks | Same rails + 3D-printed TPU/PETG bumpers | Lightweight machined rails & lid |

> **Note on the 350W Motor:** A 350W hub motor is great for bench testing, PID tuning, and low-speed indoor rolling demos with a lightweight rider, but it has limited headroom for hills or hard acceleration. Always keep pushback and tilt-out cutoffs enabled.

## System Architecture

```mermaid
flowchart LR
    BAT["12S2P Battery Pack (44.4-50.4V)"] --> BMS["BMS (Balance + Fuse)"]
    BMS --> ESC["Motor Controller / VESC"]
    ESC --> MOT["350W Brushless Hub Motor"]
    IMU["MPU6050 IMU (I2C)"] --> MCU["ESP32 Balance Controller"]
    PAD["Dual-Zone Footpad Sensor"] --> MCU
    MCU -->|"PWM / DIR / Enable (or UART/PPM)"| ESC
```

## Original 2022 Build Photos

### Aluminum frame

![Frame](../docs/frame1.jpg)

![Frame](../docs/frame2.jpg)

![Aluminium rail](../docs/aluminium-rail1.jpg)

![Aluminium rail](../docs/aluminium-rail2.jpg)

![Aluminium rail](../docs/aluminium-rail3.jpg)

![Aluminium rail](../docs/aluminium-rail4.jpg)

![Aluminium rail](../docs/aluminium-rail5.jpg)

![Aluminium rail](../docs/aluminium-rail6.jpg)

![Aluminium rail](../docs/aluminium-rail7.jpg)

![Aluminium rail](../docs/aluminium-rail8.jpg)

![Aluminium rail](../docs/aluminium-rail9.jpg)

### Battery

See [`battery/README.md`](battery/README.md) for cell configuration, BMS notes, and the 2026 update.

![Battery 13cell](../docs/battery1.jpg)

![Battery 13cell](../docs/battery2.jpg)
