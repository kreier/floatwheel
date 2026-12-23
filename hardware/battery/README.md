# Battery

We are planning to use 24 NCR18650B Panasonic 3400 mAh battery cells in 12S2P configuration for 44.4 - 50.4 Volt. Inspiration is taken from the floatwheel and onewheel battery.

## Floatwheel

For reference we look at the values from the floatwheel (from [https://floatwheel.com](https://floatwheel.com/collections/battery-packs/products/12s1p-samsung-48g-battery-pack)):

- Comes with free 51V 1.5A charger(made by FM"s supplier)
- This battery pack contains 12 geniune cells of TESLA 2170 cells, in 12S1P configuration.
- In order to safely ship the battery and meet the UN38.3 regulations, and for you to easier carry it on the airplane, the capacity is marked as 95wh on the battery info sticker, there is a program built into the BMS  to limit the battery capacity to 95wh when it gets out of factory, the limitation will be lifted after the battery is charged for the first time. Afterwards, the battery pack will have a capacity of 222wh.

### Features

- Built-in smart BMS
- Automatic balancing cells after pack is fully charged. (60ma balancing currrent) 
- Easily turn on and off the battery pack output via the SM2 control connector.
- Thermal runaway protection.(4 zone temperature monitoring)
- Under voltage protection.
- Overcharge protection

![Battery 220 Wh Floatwheel](../../docs/battery2.jpg)

### Specs

- Dimension: 150 x 145 x 29mm
- Weight:850g
- Max. discharge current: 20A
- Typical standard discharge energy: 222Wh
- Max. pulse discharge current: 30A
- Discharge cut-off voltage: 36V
- Operating temperature: Charge: 0° ~50°C, discharge -20°C ~ 60°C
- Cycle life: Capacity drops to 91% after 100 cycles in lab condition(100 cycles is roughly 2000 km of use). Estimated drop to 75% after 500 cycles(500 cycles equals roughly 9000km).Average ODO per year is 900km.

### Construction

The cells are hold in place using 4 plastic holder, then enclosed using 6 pieces of FR4 plate, to prevent sharp things to pierce through, then firmly wrapped using glassfiber reinforced tape, finally covered in 2 layers of heat shrink plastics to have a stong weather proof capability.

![Battery 220 Wh Floatwheel](../../docs/battery1.jpg)

### Warranty

The battery pack is backed with 1 year of warrenty against any manufacture defect, any shipping cost of fix or replacement will be paid by us.

### Shipping

The battery pack will be shipped by sea then be delivered by local postal service provider which will take around 40 days to arrive, please order ahead of time so we can arrange the shipping.

---

## 2026 Update

Five years later, DIY and commercial self-balancing battery packs have moved significantly forward:

- **Answering the 2022 BMS wiring question:** Balance leads should stay **neatly routed and strain-relieved inside the battery enclosure** alongside the BMS (protected by FR4 plates, fishpaper, and silicone wire), with only the main fused discharge leads, charge port leads, and (if using a smart BMS) a sealed CAN-BUS / UART connector exiting the enclosure. Leaving exposed balance wires outside the box creates a serious short-circuit and moisture hazard.
- **Cell choice:** For the 350W prototype, the original 12S2P NCR18650B plan (44.4–50.4V) is fine at low current limits (≤ 15A battery max), since NCR18650B cells are energy-oriented rather than high-drain. For higher-power upgrades, modern builds use high-discharge 21700 cells (e.g., Samsung 50S / Molicel P42A / P45B).
- **Commercial Reference (2026):** The **[Floatwheel ADV2](https://floatwheel.co)** ships with an **84V 10Ah (740Wh) 20S2P Samsung 50S** pack and a **Smart CAN-BUS BMS** that reports live per-cell voltages and temperatures directly inside VESC Tool.

