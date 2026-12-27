# Dock with a Zemic L6J load cell

The normal dock uses a weighing bar that costs about €7.50 with its circuit. This variant uses a Zemic L6J-C3D-2kg-0.45B load cell, which cost £65 on 26 December 2026. Start with the normal bar. Change to this one only if the weight drifts too much for you.

Two printed parts change. They replace parts 1 and 3 of the [dock](../README.md). All the other parts stay the same.

<!-- parts -->
| Part | What it is | Material | Price | Order now? |
|---|---|---|---:|---|
| [1-housing-zemic](1-housing-zemic/) | Fixed housing for the Zemic L6J cell | 9600 resin, white | $6.50 | after the gauge and the measurements |
| [3-carrier-zemic](3-carrier-zemic/) | Carrier for the Zemic L6J cell | 9600 resin, white | $5.40 | after the gauge and the measurements |
<!-- end -->

The circuit changes too. Use a SparkFun 15242 board (NAU7802 chip) and its 17257 cable instead of the HX711 module. The screen program recognises either circuit without a setting.

| SparkFun wire | Screen pin |
|---|---|
| red | 3V3 |
| black | GND |
| blue, SDA | GPIO16 |
| yellow, SCL | GPIO21 |

[assembly-dock-zemic.step](assembly-dock-zemic.step) shows this variant assembled.
