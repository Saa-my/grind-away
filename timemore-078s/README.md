> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and a motor driven outside its original speed range can burn. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

# Timemore 078S, grind by weight

[All the grinders](../README.md)

<img src="docs/img/hero.jpg" width="1000" alt="3D render of the grinder with the screen, the scale dock and the new hopper">

This project adds a screen, a scale and a new hopper to a Timemore 078S coffee grinder. You choose a dose, press one knob, and the grinder stops by itself.

[How it works](docs/how-it-works.md) · [Where every wire goes](docs/wiring.md) · [Parts and prices](docs/parts.md)

> [!IMPORTANT]
> **Nobody has built this yet.** We checked the parts in 3D and tested the programs on a computer. Nothing was printed, soldered or tried on a real grinder. All the pictures of the machine are 3D renders. If you build it, you are the first.
>
> **The files of the link board are not in this repository. Never connect the screen to the motherboard without it.** You cannot finish this project from this repository alone.

> [!CAUTION]
> **The inside of this grinder is connected to the mains and can kill you, even with the plug out.** Do the [seven checks](docs/checks.md) before you connect a wire inside it. If you are not used to mains equipment, ask a qualified person. The screen, the dock and the simple hopper can be built without touching the wiring of the grinder.

## What you can build

<table>
  <tr>
    <td width="300"><img src="docs/img/screen-close.jpg" width="280" alt="Render of the screen"></td>
    <td><b>Screen and knob</b><br>Shows the weight, the speed and the dose. One knob controls everything.<br><br>About €75, plus the glass and the metal knob.<br><a href="docs/guide-screen.md">Build the screen</a></td>
  </tr>
  <tr>
    <td width="300"><img src="docs/img/side.jpg" width="280" alt="Render of the scale dock"></td>
    <td><b>Scale dock</b><br>Weighs a cup, a shaker or a 49, 54 or 58 mm portafilter while you grind.<br><br>About €35, plus the steel tray.<br><a href="docs/guide-dock.md">Build the dock</a>, or use a <a href="../docs/bluetooth-scales.md">Bluetooth scale</a> from a shop</td>
  </tr>
  <tr>
    <td width="300"></td>
    <td><b>Link board</b><br>A small circuit board inside the grinder, between the original parts and the motherboard. The original button and speed knob plug into it and keep working. It also lets the screen drive the motor, and keeps the mains away from the screen.<br><br>Not in this repository.<br><a href="docs/how-it-works.md#the-link-board">What the link board does</a></td>
  </tr>
  <tr>
    <td width="300"><img src="docs/img/simple-hopper.jpg" width="280" alt="Render of the simple hopper"></td>
    <td><b>Simple hopper</b><br>A clear hopper with a gate you pull by hand.<br><br>About €40.<br><a href="docs/guide-hopper.md">Build the simple hopper</a></td>
  </tr>
  <tr>
    <td width="300"><img src="docs/img/hopper-close.jpg" width="280" alt="Render of the doser hopper"></td>
    <td><b>Doser hopper</b><br>Drops the beans slowly with a motor. The screen drives it by radio. <b>Do not order it yet</b>, because some parts can still change.<br><br>About €145.<br><a href="docs/guide-doser.md">Read the doser guide</a></td>
  </tr>
</table>

The prices leave out shipping, taxes, screws and cables. [Parts and prices](docs/parts.md) has the exact references.

## How the parts are connected

<img src="docs/img/overview.png" width="1000" alt="Diagram: grinder motherboard, link board, screen, scale and doser, with an arrow for each exchange">

1. You press the knob of the screen. The **screen** sets the weight to zero.
2. The screen asks the **link board** to start the motor. The link board closes the circuit of the red button, as a press does.
3. The **scale** sends the weight to the screen about 10 times a second.
4. The screen calculates how much coffee is still falling. It stops the motor a little before the dose, and the rest arrives.

You can also start a dose with the original red button. The screen detects that the motor turns, sets the weight to zero and stops at the dose. Press the red button again to stop earlier.

The red button and the original speed knob still work when the screen is off. [How it works](docs/how-it-works.md) explains each piece with pictures.

## The link board

Everything between the screen and the grinder goes through the link board. The plugs of the red button, the speed knob and the Hall sensor move to it, and new cables join it to the motherboard. No original wire is cut. The red button works even when the board has no power, but a failed board can block it or change the speed. If the motor does not obey, pull the mains plug out. Then put the three plugs back where they were.

The original speed knob also sets the limits. You turn it once to each of its two stops, and the screen records the slowest and the fastest speed. It is programmed to stay between them, because a speed outside this range can stall the motor or burn it. [How it works](docs/how-it-works.md#why-the-speed-has-limits) gives the details.

## Every wire on one page

[Where every wire goes](docs/wiring.md) shows where the eight cables go, with the pins and colours of the ones you solder to the screen, the scale and the doser.

## Build it in this order

1. **Understand it.** Read [how it works](docs/how-it-works.md).
2. **Measure.** Print the [three gauges](docs/parts.md#step-1-print-the-three-gauges), about $5, and try them on your grinder. Its sizes come from photos and can be wrong by 2 mm. You can also do the [seven checks](docs/checks.md) now, before you buy or glue anything. They show if the mod can work in your grinder.
3. **Make the screen work on a table.** Do steps 1 to 3 of the [screen guide](docs/guide-screen.md) and [load the program](docs/first-start.md#1-load-the-program-into-the-screen).
4. **Finish the screen**, with steps 4 to 12 of its guide.
5. **Power the screen through the [link board](docs/how-it-works.md#the-link-board)**, on the table. The files of the link board are not in this repository.
6. **Add the scale.** Build the [dock](docs/guide-dock.md) and [calibrate it](docs/first-start.md#3-calibrate-the-scale), with the grinder unplugged. You can use a [Bluetooth scale](../docs/bluetooth-scales.md) in place of the dock.
7. **Do the [seven checks](docs/checks.md).** Follow the stop rule on that page.
8. **[Wire the grinder](docs/wiring.md#cables-1-to-4-inside-the-grinder)**, with the plug out.
9. **[Start it](docs/first-start.md#5-start-the-motor-for-the-first-time)** with an empty hopper, and calibrate the speed.
10. **Change the hopper** when you want. The [simple one](docs/guide-hopper.md) needs no electronics.

Then keep [daily use](docs/use.md) at hand. It explains the messages of the screen.

## Never do this

- Never connect the screen to a computer while the grinder is plugged in.
- Never change the speed limits in the program. Outside 800 to 1400 rpm, the motor can stall or burn.
- Never plug a cable into the motherboard before you have tested each of its wires.
- Never connect anything to `P1`, the white mains connector at the top of the motherboard.
- Never use the screen or the red button as an emergency stop. Pull the plug out, also before you touch the burrs.
- Never put 5 V on the scale module or on the three 10 kΩ resistors. They take 3.3 V.

## More pictures

<p>
<img src="docs/img/white-front.jpg" width="49%" alt="Render, white grinder, front">
<img src="docs/img/black-front.jpg" width="49%" alt="Render, black grinder, front">
<img src="docs/img/screen-close-black.jpg" width="49%" alt="Render, the screen on the black grinder">
<img src="docs/img/hopper-clear.jpg" width="49%" alt="Render, the clear hopper">
</p>

## Guides to print

[Screen](docs/pdf/guide-screen.pdf) · [Dock](docs/pdf/guide-dock.pdf) · [Simple hopper](docs/pdf/guide-hopper.pdf) · [Doser hopper](docs/pdf/guide-doser.pdf)

## What is in each folder

| Folder | Contents |
|---|---|
| [docs](docs/) | the guides and the pictures |
| [hardware](hardware/) | 3D parts with their order sheets |
| [firmware](firmware/README.md) | the programs of the screen and the doser, with their tests |
| [tools](tools/README.md) | the programs that draw the diagrams and the guides |

## Help is welcome

The most useful things you can send in an [issue](https://github.com/Saa-my/grind-away/issues):

- how the gauges fit on your grinder
- your table of the [seven checks](docs/checks.md#your-results), with a photo of your motherboard
- a photo of your build

## Support the project

You can give a tip on [Ko-fi](https://ko-fi.com/coffeemodlabs).

## Licence and names

The [licence](../LICENSE.md) lets you build, change and share this project for free, if you name the author. Commercial use and any use with an AI need written permission from the author first. The Barlow font keeps its own [open licence](firmware/screen/tools/OFL.txt).

This project is not affiliated with Timemore. The name only says which grinder the parts fit. You build and use this mod at your own risk, and opening the grinder can end its warranty.
