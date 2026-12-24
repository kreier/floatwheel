# floatwheel

![GitHub License](https://img.shields.io/github/license/kreier/floatwheel)
![GitHub Release](https://img.shields.io/github/v/release/kreier/floatwheel)

DIY self-balancing one-wheel project — originally started in **January 2022** in collaboration with students at SSIS, and updated in **December 2026** (5 years later) with balancing software, a desktop simulator, modern VESC + ReFloat documentation, and a concept render.

![AI-generated 2026 concept image of the completed DIY Floatwheel](docs/concept-2026.jpg)

*AI-generated concept image based on the project's machined anodized aluminum rails, wood-edged grip-tape footpads, and yellow/blue 3D-printed bumpers.*

## Project Status (2022 → 2026)

- **On hand:** 350W brushless hub motor, motor controller, machined aluminum rails & axle holders, and battery pack planning docs.
- **Added in 2026:**
  - Prototype ESP32/Arduino balancing firmware (`software/balance_controller/balance_controller.ino`) with MPU6050 complementary filter, PID loop, footpad safety interlock, tilt-out cutoff, and soft pushback.
  - Zero-dependency Python balance simulator (`software/balance_sim.py`) for testing PID gains before powering hardware.
  - Modern VESC + **ReFloat** migration guide (`software/vesc_refloat_config.md`) reflecting the current open-source ecosystem (ReFloat, Float Control, Floaty, Smart CAN-BUS BMS).
  - Updated hardware BOM, wiring diagram, and battery BMS safety notes.

## Repository Structure

| Directory / File | Contents |
| --- | --- |
| [`hardware/`](hardware/README.md) | Frame photos, BOM, 2022→2026 upgrade table, and system wiring diagram |
| [`hardware/battery/`](hardware/battery/README.md) | 12S2P NCR18650B battery plan, BMS wiring notes, and 2026 cell/BMS update |
| [`software/`](software/README.md) | Balancing firmware, Python simulation, and VESC + ReFloat setup guide |
| [`docs/`](docs/index.md) | GitHub Pages site with the concept image and full 2022 build gallery |

## Quick Start: Run the Balance Simulator

```bash
python3 software/balance_sim.py
```

## Commercial Product

Floatwheel evolved from a DIY kit into a full commercial VESC-based self-balancing board lineup (**ADV**, **ADV2**, **ADV Pro**, and **Atom**).

- Official website: **[floatwheel.co](https://floatwheel.co)**

It's strange to see that we have only 350 Watt, while floatwheel has 2800 to 8100. Well, there are enough accidents, so keeping it slow might be a smart move.

## License

MIT License — see [LICENSE](LICENSE).
