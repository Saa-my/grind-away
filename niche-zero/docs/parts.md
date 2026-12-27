# Parts and prices

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

Prices are without shipping or taxes. **They are estimates.** Nobody has asked for a quote for this grinder.

| Module | What you buy | About |
|---|---|---:|
| Screen | M5Stack Dial, cable, printed parts | 55 € |
| Smart plug | Shelly Plug S Gen3 | 25 € |
| Scale dock | load cell, scale board, rods, screws, printed parts | 45 € without the board |
| Hopper | printed parts, inserts, screws | 40 € |

The files of the scale board are not in this repository, so you cannot finish the dock from this repository alone. The table leaves out its price. With a [Bluetooth scale](../../docs/bluetooth-scales.md) you need neither the dock nor the board.

## Step 1: print the gauges

Print these first. You can use any 3D printer.

| Gauge | What it checks |
|---|---|
| [badge gauge](../hardware/screen/README.md) | the size of the logo |
| [base gauge](../hardware/dock/README.md) | the outline of the base |
| [height gauge](../hardware/dock/README.md) | the space under the spout |
| [portafilter gauge](../hardware/dock/README.md) | the ears of your portafilter |
| [ring gauge](../hardware/hopper/README.md) | the top edge and the pin of the lid switch |

If one does not fit, stop and open an [issue](https://github.com/Saa-my/grind-away/issues) with your measurement. The parts must be corrected before you order them.

## Step 2: buy the electronics

| Quantity | Part | For |
|---:|---|---|
| 1 | M5Stack Dial, ESP32-S3, round 1.28 inch screen | screen and knob |
| 1 | [Shelly Plug S Gen3](https://www.shelly.com/products/shelly-plug-s-gen3), Schuko socket, 230 V | starts and stops the grinder |
| 1 | USB-C cable with a 90° plug, 2 m, and a 5 V charger, 1 A or more | power of the screen |
| 1 | Grove cable, 4 wires, 50 cm | scale board to screen |
| 1 | load cell, 5 kg, 80 × 12.7 × 12.7 mm, M5 and M4 holes | scale |
| 1 | scale board, not included here | scale |

The plug has a Schuko socket. If your grinder has a British plug, this smart plug does not fit it. Do not use a travel adapter. Look for a smart plug of the same family made for your country. The program was written for the Gen3 commands, and no other plug was checked.

## Step 3: order the 3D parts

Each folder has a `SETTINGS.txt` file with every choice of the order form.

| Module | Printed parts, about | Order page |
|---|---:|---|
| Screen | $4 | [screen](../hardware/screen/README.md) |
| Dock | $13 | [dock](../hardware/dock/README.md) |
| Hopper | $36 | [hopper](../hardware/hopper/README.md) |

These prices are for white parts, with a black screen. They are the volume of each part multiplied by a price per cm³. This price comes from quotes of the Timemore 078S parts, read on 2026-12-26. Black dock and hopper parts cost about twice as much.

## Step 4: buy the small parts

| Quantity | Part | For |
|---:|---|---|
| 2 + 4 | M3 brass insert, 4.0 mm outside, 5 mm long | screen, hopper |
| 2 | M4 brass insert, 6.3 mm outside, 8.1 mm long | dock |
| 2 | M3×8 screw | screen |
| 4 | M3×10 screw | hopper |
| 2 | M5×12 countersunk screw | dock |
| 2 | M4×12 countersunk screw | dock |
| 2 | M4×10 thumb screw | dock |
| 2 | 2.5×5 self-tapping screw | dock |
| 1 + 1 | M5×70 hex head screw and M5 nut | hopper |
| 2 | steel rod, 8 mm, 120 mm long | dock |
| 2 | shaft collar for 8 mm | dock |
| 2 | light spring, 10 mm outside, for an 8 mm rod | dock |
| 1 | VHB tape, 1.1 mm thick | screen |
| 1 | double-sided tape, 0.2 mm thick | dock |
| 1 | epoxy glue | all |
