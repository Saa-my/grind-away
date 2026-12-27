> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

# Niche Zero, grind by weight

[All the grinders](../README.md)

<img src="docs/img/hero.jpg" width="1000" alt="3D render of a white Niche Zero with a round screen in place of the logo, a scale dock with a portafilter, and a clear hopper">

You choose a dose, press the knob, and the grinder stops by itself. A round screen takes the place of the logo. A scale takes the place of the wooden platform. A clear hopper follows the tilt of the grinder. **You do not open the grinder and you do not drill it.**

[How it works](docs/how-it-works.md) · [Where every wire goes](docs/wiring.md) · [Parts and prices](docs/parts.md) · [Sizes of the grinder](docs/sizes.md)

> [!IMPORTANT]
> **Nobody has built this yet.** We checked the parts in 3D and tested the program on a computer. Nothing was printed, soldered or tried on a real grinder. The files of the scale board are not in this repository, so you cannot finish the scale dock from this repository alone. A [Bluetooth scale](../docs/bluetooth-scales.md) does not need this board. **Nobody measured a real Niche Zero either.** The sizes come from a patent and from photos. All the pictures of the machine are 3D renders. If you build it, you are the first.

> [!CAUTION]
> **The new hopper keeps the lid switch pressed.** The motor can then run with the hopper off. Always pull the plug out before you remove the hopper or put a hand near the burrs.

This project is for 220 to 240 V grinders only.

## What you can build

<table>
  <tr>
    <td width="33%"><img src="docs/img/screen-close.jpg" width="300" alt="3D render of the round screen"></td>
    <td width="33%"><img src="docs/img/dock-close.jpg" width="300" alt="3D render of the scale dock with a portafilter"></td>
    <td width="33%"><img src="docs/img/hopper-close.jpg" width="300" alt="3D render of the clear hopper with beans"></td>
  </tr>
  <tr>
    <td><b><a href="docs/guide-screen.md">Screen and knob</a></b><br>Round screen with a ring that turns and a push button. Held by tape.</td>
    <td><b><a href="docs/guide-dock.md">Scale dock</a></b><br>Weighs the cup or the portafilter. The two arms move up and down, and spring clips hold the portafilter.</td>
    <td><b><a href="docs/guide-hopper.md">Clear hopper</a></b><br>About 170 to 230 g of beans, with a gate. No motor and no wire.</td>
  </tr>
</table>

## Use a Bluetooth scale instead of the dock

The screen can also read a scale from a shop, such as a Bookoo or an Acaia. You then build only the screen and set up the plug, and you grind into a cup. Nobody has tried it with a real scale. [Weigh with a Bluetooth scale](../docs/bluetooth-scales.md) lists the scales and says what to measure first.

## How the parts are connected

<img src="docs/img/overview.png" width="860" alt="The mains side and the 5 V side, joined only by Wi-Fi">

The grinder plugs into a smart plug. The screen sends its orders over the Wi-Fi network of the plug. It uses no home network and no cloud. No wire goes from the screen to the mains.

There is no link board inside this grinder and no speed setting. [How it works](docs/how-it-works.md#why-there-is-no-link-board-inside-the-grinder) says why.

## Build it in this order

1. Print the [five gauges](docs/parts.md#step-1-print-the-gauges) and do [part A of the checks](docs/checks.md).
2. Set up the plug and the screen on a table: [First start, steps 1 to 3](docs/first-start.md). Then do part C of the checks.
3. Build the [scale dock](docs/guide-dock.md), steps 1 to 6. Then do part B of the checks.
4. Mount the [screen](docs/guide-screen.md).
5. Mount the [dock](docs/guide-dock.md#step-7-remove-the-wooden-platform), steps 7 to 12.
6. Do parts D and E of the [checks](docs/checks.md) with the original lid, and then [calibrate the scale](docs/first-start.md#4-calibrate-the-scale).
7. Add the [hopper](docs/guide-hopper.md) last. Everything else works with the original lid too.

With a Bluetooth scale, leave out the dock, part B of the checks and the calibration. Do [this](../docs/bluetooth-scales.md#connect-the-scale) in their place.

## Never do this

- **Never remove the hopper while the grinder is plugged in.**
- Never use the screen as an emergency stop. Use the toggle or pull the plug out.
- Never open the smart plug or the grinder for this mod.
- Never give the smart plug a schedule, a voice assistant or a cloud account.
- Never use this smart plug on a 110 or 120 V grinder.
- Never tamp on the dock.

## More pictures

<img src="docs/img/hero-black.jpg" width="420" alt="3D render of the black version"> <img src="docs/img/side.jpg" width="368" alt="3D render from the side">

## Guides to print

[Screen](docs/pdf/guide-screen.pdf) · [Dock](docs/pdf/guide-dock.pdf) · [Hopper](docs/pdf/guide-hopper.pdf)

## What is in each folder

| Folder | Contents |
|---|---|
| [docs](docs/) | the guides and the pictures. Start with [First start](docs/first-start.md) and [Daily use](docs/use.md) |
| [hardware](hardware/) | 3D parts with their order sheets |
| [firmware](firmware/README.md) | the program of the screen, with its tests |
| [tools](tools/README.md) | the programs that draw the diagrams and the guides |

## Help is welcome

The most useful help is a measurement. If you own a Niche Zero, open an [issue](https://github.com/Saa-my/grind-away/issues) with the numbers of [this table](docs/checks.md#your-results).

## Support the project

You can give a tip on [Ko-fi](https://ko-fi.com/coffeemodlabs).

## Licence and names

The [licence](../LICENSE.md) lets you build, change and share this project for free, if you name the author. Commercial use and any use with an AI need written permission from the author first.

The shape of the portafilter holder was inspired by the [spring-loaded holder of SWorks Design](https://sworksdesign.com/Spring-Loaded-Portafilter-Holder-Set-Niche-Zero-Grinder-p457814251). No file was copied. This project is not affiliated with Niche Coffee, SWorks Design, M5Stack or Shelly. The names only say which machine and which parts are used.
