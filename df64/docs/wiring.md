# Where every wire goes

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

[Print the wiring with the dock guide (PDF)](pdf/guide-dock.pdf)

There are three cables with bare wires, and they carry 12 V or less. No wire of this mod touches the mains.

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

## Cable 3. 12 V supply to screen

| 12 V pigtail, bare wires | Colour | Green plug B of the M5Stack Dial | What it carries |
|---|---|---|---|
| + | red | + | 12 V DC |
| - | black | - | ground |
<!-- end -->

## Before you connect the 12 V supply

1. Class II means two squares, one inside the other, printed on the supply. Do not use one without this mark.
2. Put the supply in the wall with the pigtail on it and nothing at the other end. Measure between the two bare wires. **You should read 11.4 to 12.6 V, with + on the red wire.** If the sign is wrong, do not trust the colours. Mark the real + wire with tape.
3. Pull the supply out of the wall, and only then put the wires in green plug B.
4. The + and − marks are on the screen, next to its green socket. Look at yours. Nobody on this project has handled one.

**Never connect USB and 12 V at the same time.**

M5Stack accepts [6 to 36 V](https://docs.m5stack.com/en/core/M5Dial%20V1.1) on this green socket.

## The other cables

| Cable | From | To |
|---|---|---|
| 12 V | a 12 V DC supply, class II, 1 A, plug 5.5 × 2.1 mm with + in the middle | the socket of the 12 V pigtail. **It goes into the wall socket, never behind the smart plug** |
| USB-C | your computer | the screen, only to load the program |
| Mains | the plug of the grinder, unchanged | the smart plug |

The way of the cables is in the [screen guide, step 8](guide-screen.md#step-8-lead-the-cables-down).

## The scale board

The scale board reads the load cell and sends the weight to the screen. It gets 5 V from the screen and never touches the mains. The files of the scale board are not in this repository, so you cannot finish the dock from this repository alone.
