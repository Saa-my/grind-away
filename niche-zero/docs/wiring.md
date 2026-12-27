# Where every wire goes

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Print the wiring with the dock guide (PDF)](pdf/guide-dock.pdf) · [Back to the start](../README.md)

There are only two cables with bare wires, and both carry 5 V or less. No wire of this mod touches the mains.

> [!CAUTION]
> Never open the smart plug or the grinder for this mod. Solder only with everything unplugged.

With a [Bluetooth scale](../../docs/bluetooth-scales.md) you do not need cables 1 and 2.

<!-- cables -->
## Cable 1. Scale board to screen

| Scale board | Colour | Red port A of the M5Stack Dial | What it carries |
|---|---|---|---|
| ground | black | GND | ground of the scale board |
| supply | red | 5V | 5 V for the scale board |
| data | yellow | G13 | I2C data |
| clock | white | G15 | I2C clock |

## Cable 2. Load cell to scale board

The four wires of the load cell go to the scale board. Red and black are usually the supply, white and green the signal. **Your colours can be different, so read the label of your load cell.** If the weight goes down when you press on the plate, swap the two signal wires.
<!-- end -->

## The other cables

| Cable | From | To |
|---|---|---|
| USB | a 5 V charger, 1 A or more | the USB-C socket of the screen, with a 90° plug |
| Mains | the plug of the grinder, unchanged | the smart plug |

The way of the cables is in the [screen guide, step 7](guide-screen.md#step-7-lead-the-cables-down).

## The scale board

The scale board reads the load cell and sends the weight to the screen. It gets 5 V from the screen and never touches the mains. The files of the scale board are not in this repository, so you cannot finish the dock from this repository alone.
