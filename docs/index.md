# floatwheel

DIY project similar to Floatwheel and Onewheel, originally started in January 2022 in collaboration with students at SSIS, and updated in **December 2026** with balancing software, a desktop simulator, and modern VESC + ReFloat notes.

![AI-generated 2026 concept image of the completed DIY Floatwheel](concept-2026.jpg)

*AI-generated concept image imagining the completed board built from the original aluminum rails, wood-edged grip-tape footpads, and yellow/blue 3D-printed bumpers.*

## 2026 Update: Software & Ecosystem

Five years after the first prototype photos, the project now includes:

- **Prototype Balancing Firmware:** An ESP32/Arduino sketch (`software/balance_controller/balance_controller.ino`) using an MPU6050 IMU, complementary filter, PID loop, dual-zone footpad interlock, tilt-out cutoff, and soft pushback — designed to bench-test with the existing **350W brushless motor** and controller.
- **Python Simulator:** Run `python3 software/balance_sim.py` to test PID tuning and tilt-out behavior without powering the motor.
- **VESC + ReFloat Path:** For real-world riding, the community standardized on VESC controllers running **ReFloat** alongside companion apps like **Float Control** and **Floaty** (`software/vesc_refloat_config.md`).
- **Commercial Product:** Floatwheel has grown into a full commercial lineup (ADV / ADV2 / ADV Pro). Visit the official site at **[floatwheel.co](https://floatwheel.co)**.

---

## Original 2022 Build Gallery

### Aluminum frame

![Frame](frame1.jpg)

![Frame](frame2.jpg)

![Aluminium rail](aluminium-rail1.jpg)

![Aluminium rail](aluminium-rail2.jpg)

![Aluminium rail](aluminium-rail3.jpg)

![Aluminium rail](aluminium-rail4.jpg)

![Aluminium rail](aluminium-rail5.jpg)

![Aluminium rail](aluminium-rail6.jpg)

![Aluminium rail](aluminium-rail7.jpg)

### Axle holder

![Aluminium rail](aluminium-rail8.jpg)

![Aluminium rail](aluminium-rail9.jpg)

### Battery

*2026 note:* Keep balance wires neatly routed and strain-relieved **inside** the battery enclosure next to the BMS; bring only the main fused discharge leads, charge port, and sealed telemetry connector (if used) outside.

![Battery 13cell](battery1.jpg)

![Battery 13cell](battery2.jpg)
