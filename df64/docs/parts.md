# Parts and prices

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

Prices are without shipping or taxes. **They are estimates.** Nobody has asked for a quote for this grinder.

| Module | What you buy | About |
|---|---|---:|
| Screen | M5Stack Dial, 12 V supply, cables, printed parts | 65 € |
| Smart plug | Shelly Plug S Gen3 | 25 € |
| Scale dock | load cell, scale board, rods, screws, printed parts | 45 € without the board |
| Hopper | printed parts, inserts, screws | 40 € |

The files of the scale board are not in this repository, so you cannot finish the dock from this repository alone. The table leaves out its price. With a [Bluetooth scale](../../docs/bluetooth-scales.md) you need neither the dock nor the board. The [contactor box](how-it-works.md#the-stronger-build-a-contactor) is not in this table. We saw 26 to 41 € for a similar contactor. The work of the electrician and the other parts cost extra.

## Step 1: print the gauges

Print these first. You can use any 3D printer, but order the screen gauge in the same resin as the shell.

| Gauge | What it checks |
|---|---|
| [chute gauge](../hardware/screen/README.md) | the size of the coffee chute |
| [screen gauge](../hardware/screen/README.md) | the hole for the M5Stack Dial |
| [base gauge](../hardware/dock/README.md) | the outline of the base |
| [height gauge](../hardware/dock/README.md) | the space under the spout |
| [portafilter gauge](../hardware/dock/README.md) | the ears of your portafilter |
| [collar gauge](../hardware/hopper/README.md) | the collar at the top of the grinder |

If one does not fit, stop and open an [issue](https://github.com/Saa-my/grind-away/issues) with your measurement. The parts must be corrected before you order them.

## Step 2: buy the electronics

| Quantity | Part | For |
|---:|---|---|
| 1 | [M5Stack Dial](https://docs.m5stack.com/en/core/M5Dial%20V1.1), ESP32-S3, round 1.28 inch screen, with its green plug | screen and knob |
| 1 | [Shelly Plug S Gen3](https://www.shelly.com/products/shelly-plug-s-gen3), Schuko socket, 230 V | starts and stops the grinder |
| 1 | 12 V DC supply, 1 A, class II (two squares), plug 5.5 × 2.1 mm, + in the middle | power of the screen |
| 1 | pigtail, socket 5.5 × 2.1 mm to two bare wires, long enough for your table | power of the screen |
| 1 | USB-C cable for data | loads the program |
| 1 | Grove cable, 4 wires, 50 cm | scale board to screen |
| 1 | load cell, 5 kg, 80 × 12.7 × 12.7 mm, M5 and M4 holes | scale |
| 1 | scale board, not included here | scale |

The plug has a Schuko socket. If your grinder has a British plug, this smart plug does not fit it. Do not use a travel adapter. Look for a smart plug of the same family made for your country. The program was written for the Gen3 commands, and no other plug was checked.

## Step 3: order the 3D parts

Each folder has a `SETTINGS.txt` file with every choice of the order form.

| Module | Printed parts, about | Order page |
|---|---:|---|
| Screen | $8 | [screen](../hardware/screen/README.md) |
| Dock | $11 | [dock](../hardware/dock/README.md) |
| Hopper | $33 | [hopper](../hardware/hopper/README.md) |

These prices are for white parts, with a black screen. They are the volume of each part multiplied by a price per cm³. This price comes from quotes of the Timemore 078S parts, read on 2026-12-26. Black dock and hopper parts cost about twice as much.

## Step 4: buy the small parts

| Quantity | Part | For |
|---:|---|---|
| 2 | M3 brass insert, 4.0 mm outside, 3 mm long | screen |
| 1 | M3 brass insert, 4.0 mm outside, 4 mm long | screen clamp |
| 4 | M3 brass insert, 4.0 mm outside, 5 mm long | hopper |
| 2 | M4 brass insert, 6.3 mm outside, 8.1 mm long | dock |
| 2 | M3×4 grub screw | screen |
| 1 | M3×8 grub screw | screen clamp |
| 4 | M3×8 screw | hopper lid |
| 1 + 1 | M4×25 screw and M4 nut | hopper clamp |
| 2 | M5×12 countersunk screw | dock |
| 2 | M4×12 countersunk screw | dock |
| 2 | M4×10 thumb screw | dock |
| 2 | 2.5×5 self-tapping screw | dock |
| 2 | steel rod, 8 mm, 140 mm long | dock |
| 2 | shaft collar for 8 mm | dock |
| 2 | light spring, 10 mm outside, for an 8 mm rod | dock |
| 1 | double-sided tape, 0.2 mm thick | dock |
| 6 | small adhesive cable clip | cables |
| 1 | epoxy glue | all |
