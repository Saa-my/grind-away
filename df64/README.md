# DF64 Gen 2, grind by weight

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[All the grinders](../README.md)

<img src="docs/img/hero.jpg" width="1000" alt="3D render of a white DF64 Gen 2 with a round screen on the coffee chute, a scale dock with a portafilter, and a clear hopper">

You choose a dose, press the knob, and the grinder stops by itself. A round screen sits on the coffee chute. A scale takes the place of the original fork. A clear hopper follows the tilt of the grinder. **You do not open the grinder and you do not drill it.**

[How it works](docs/how-it-works.md) · [Where every wire goes](docs/wiring.md) · [Parts and prices](docs/parts.md) · [Sizes of the grinder](docs/sizes.md)

> [!IMPORTANT]
> **Nobody has built this yet.** We checked the parts in 3D and tested the program on a computer. Nothing was printed, soldered or tried on a real grinder. The files of the scale board are not in this repository, so you cannot finish the scale dock from this repository alone. A [Bluetooth scale](../docs/bluetooth-scales.md) does not need this board. **Nobody measured a real DF64 either.** The sizes come from photos and from the few sizes that the maker gives. All the pictures of the machine are 3D renders. They show a black lid, cap and gate. The order files ask for white ones, because black resin costs about twice as much. If you build it, you are the first.

> [!WARNING]
> **The burrs are open when the hopper or its lid is off, and the motor can start by Wi-Fi.** Always pull the plug out before you remove the hopper or put a hand near the burrs.

## Which DF64

| Your grinder | Does this project fit? |
|---|---|
| **DF64 Gen 2, 2.5 or 2.7, 220 to 240 V, thin base** | Yes, this is the one we drew |
| DF64 Gen 2 with the thick base, about 35 mm high at the back | The dock does not fit. The rest needs the gauges |
| Any DF64 for 110 or 120 V | No. The smart plug and the program are for 220 to 240 V |
| DF64 Gen 1, DF64V, DF64P, DF54, DF83 | No. Other body, other controls, or both |

The original button must stay in when you press it. [Check A2](docs/checks.md#part-a-the-grinder-plug-out) says how to test it.

## What you can build

<table>
  <tr>
    <td width="33%"><img src="docs/img/screen-close.jpg" width="300" alt="3D render of the round screen"></td>
    <td width="33%"><img src="docs/img/dock-close.jpg" width="300" alt="3D render of the scale dock with a portafilter"></td>
    <td width="33%"><img src="docs/img/hopper-close.jpg" width="300" alt="3D render of the clear hopper with beans"></td>
  </tr>
  <tr>
    <td><b><a href="docs/guide-screen.md">Screen and knob</a></b><br>Round screen with a ring that turns and a push button. Clamped on the chute by one hidden screw.</td>
    <td><b><a href="docs/guide-dock.md">Scale dock</a></b><br>Weighs the cup or the portafilter. The two arms move up and down, and spring clips hold the portafilter.</td>
    <td><b><a href="docs/guide-hopper.md">Clear hopper</a></b><br>About 160 to 215 g of beans, with a gate. You can still reach the adjustment ring. No motor and no wire.</td>
  </tr>
</table>

## Use a Bluetooth scale instead of the dock

The screen can also read a scale from a shop, such as a Bookoo or an Acaia. You then build only the screen and set up the plug, and you grind into a cup. Nobody has tried it with a real scale. [Weigh with a Bluetooth scale](../docs/bluetooth-scales.md) lists the scales and says what to measure first.

## How the parts are connected

<img src="docs/img/overview.png" width="860" alt="The mains side and the low-voltage side, joined only by Wi-Fi">

The grinder plugs into a smart plug. The screen sends its orders over the Wi-Fi network of the plug. It uses no home network and no cloud. No wire goes from the screen to the mains.

There is no link board inside this grinder and no speed setting. [How it works](docs/how-it-works.md#why-there-is-no-link-board-inside-the-grinder) says why. It also describes a [stronger build with a contactor](docs/how-it-works.md#the-stronger-build-a-contactor), made by an electrician.

## Build it in this order

1. Print the [six gauges](docs/parts.md#step-1-print-the-gauges) and do [part A of the checks](docs/checks.md).
2. Set up the plug and the screen on a table: [First start, steps 1 to 3](docs/first-start.md). Then do part C of the checks.
3. Build the [screen](docs/guide-screen.md), steps 1 to 6.
4. Build the [scale dock](docs/guide-dock.md), steps 1 to 6. Then do part B of the checks.
5. Mount the [screen](docs/guide-screen.md#step-7-clamp-the-shell-on-the-chute), steps 7 and 8, and then the [dock](docs/guide-dock.md#step-7-remove-the-original-fork-and-cup), steps 7 to 12.
6. Do parts D, E and F of the [checks](docs/checks.md) with the original bellows, and then [calibrate the scale](docs/first-start.md#4-calibrate-the-scale).
7. Add the [hopper](docs/guide-hopper.md) last. Everything else works with the original bellows too.

With a Bluetooth scale, leave out the dock, part B of the checks and the calibration. Do [this](../docs/bluetooth-scales.md#connect-the-scale) in their place.

## Never do this

- **Never remove the hopper or its lid while the grinder is plugged in.**
- Never use the screen as an emergency stop. Use the original button or pull the plug out.
- Never open the smart plug or the grinder for this mod.
- Never put a metal part on the coffee chute. The ionizer is behind it.
- Never give the smart plug a schedule, a voice assistant or a cloud account.
- Never use this smart plug on a 110 or 120 V grinder, and never use an adapter without earth.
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

The most useful help is a measurement. If you own a DF64 Gen 2, open an [issue](https://github.com/Saa-my/grind-away/issues) with the numbers of [this table](docs/checks.md#your-results).

## Support the project

You can give a tip on [Ko-fi](https://ko-fi.com/coffeemodlabs).

## Licence and names

The [licence](../LICENSE.md) lets you build, change and share this project for free, if you name the author. Commercial use and any use with an AI need written permission from the author first.

The shape of the portafilter holder was inspired by the [spring-loaded holder of SWorks Design](https://sworksdesign.com/Spring-Loaded-Portafilter-Holder-Set-Niche-Zero-Grinder-p457814251). No file was copied. This project is not affiliated with the makers and sellers of the DF64 (Turin, G-iota and others), SWorks Design, M5Stack or Shelly. The names only say which machine and which parts are used.
