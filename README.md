<div align="center">

<img src=".github/logo.svg" width="128" alt="Coffee Mod Labs logo, a coffee bean inside a green ring">

# Grind Away

### Choose a dose, press one knob, and the grinder stops by itself.

A screen, a scale and a clear hopper for electric coffee grinders,<br>with the 3D parts, the programs and picture guides.

<p>
<img alt="3 grinders" src="https://img.shields.io/badge/grinders-3-74D392">
<img alt="State: designed, not built yet" src="https://img.shields.io/badge/state-designed%2C%20not%20built%20yet-F59E0B">
<img alt="Parts in STEP and STL" src="https://img.shields.io/badge/parts-STEP%20%2B%20STL-4285F4">
<img alt="Guides as pages and PDF" src="https://img.shields.io/badge/guides-pages%20%2B%20PDF-7C3AED">
<img alt="Program for ESP32-S3" src="https://img.shields.io/badge/program-ESP32--S3-E7352C">
<img alt="Licence: no commercial use, no AI" src="https://img.shields.io/badge/licence-no%20commercial%20use%2C%20no%20AI-6B7280">
</p>

[The grinders](#the-grinders) · [Compare them](#compare-the-three-projects) · [How to start](#how-to-start) · [Support the project](#support-the-project) · [Licence](LICENSE.md)

</div>

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and a motor driven outside its original speed range can burn. Read the whole project of your grinder and every warning before you touch anything.

## The grinders

<table>
  <tr>
    <td width="33%" valign="top"><a href="timemore-078s/README.md"><img src=".github/timemore-078s.jpg" width="100%" alt="3D render of a white Timemore 078S with a wide screen at the front of the base, a scale dock and a clear hopper"></a><br><b><a href="timemore-078s/README.md">Timemore 078S</a></b><br>Wide screen at the front of the base.</td>
    <td width="33%" valign="top"><a href="niche-zero/README.md"><img src=".github/niche-zero.jpg" width="100%" alt="3D render of a white Niche Zero with a round screen, a scale dock with a portafilter and a clear hopper"></a><br><b><a href="niche-zero/README.md">Niche Zero</a></b><br>Round screen in front of the logo.</td>
    <td width="33%" valign="top"><a href="df64/README.md"><img src=".github/df64.jpg" width="100%" alt="3D render of a white DF64 Gen 2 with a round screen on the coffee chute, a scale dock with a portafilter and a clear hopper"></a><br><b><a href="df64/README.md">DF64 Gen 2</a></b><br>Round screen clamped on the coffee chute.</td>
  </tr>
</table>

> [!IMPORTANT]
> **Nobody has built these projects yet.** They are designed and checked on a computer, and the pictures are 3D renders. Nobody has measured a real Niche Zero or DF64 for them.
>
> **The circuit boards are not included.** The files of the link board (Timemore 078S) and of the scale board (Niche Zero and DF64) are not in this repository. The Timemore 078S cannot be finished without its link board. The Niche Zero and the DF64 can do without the scale board if you use a [Bluetooth scale](docs/bluetooth-scales.md).

Click a picture to open its project. Others will follow, each in its own folder.

## What a project adds

| Part | What it does |
|---|---|
| **Screen and knob** | Shows the weight and the dose, and the speed if the grinder can change it. One knob controls everything |
| **Scale** | Weighs the cup or the portafilter while you grind. You can also use a [Bluetooth scale](docs/bluetooth-scales.md) from a shop, such as a Bookoo or an Acaia |
| **Link board or smart plug** | Lets the screen drive the motor, keeps the original controls working, and keeps the mains away from the screen |
| **Hopper** | Holds about 150 to 230 g of beans in a clear tank, depending on the grinder |

## Compare the three projects

| | [Timemore 078S](timemore-078s/README.md) | [Niche Zero](niche-zero/README.md) | [DF64 Gen 2](df64/README.md) |
|---|---|---|---|
| **Fits** | Timemore 078S | Niche Zero, 220 to 240 V | Gen 2, 2.5 and 2.7 with the thin base, 220 to 240 V |
| **Screen** | wide, with a separate knob | round, with a ring that turns | round, with a ring that turns |
| **Motor control** | link board inside the grinder | smart plug | smart plug |
| **Do you open the grinder?** | yes, for the link board | no | no |
| **Speed setting on the screen** | yes | no | no |
| **Bluetooth scale instead of the dock** | yes, but not with the motor hopper | yes | yes |
| **Portafilter holder** | fork with a plate for 49, 54 or 58 mm | two arms with spring clips | two arms with spring clips |
| **Hopper** | clear, with a hand gate. A second version with a motor is not final yet | clear, with a hand gate | clear, with a hand gate |

The motor, the voltages and the original controls are different on each grinder. Never use the link board, the wiring or the speed limits of one grinder on another.

## How to start

1. **Open the project of your grinder** and read every warning.
2. **Print the gauges first.** The sizes come mostly from photos and can be wrong by a few millimetres. The gauges show it before you pay for the other parts.
3. **Do the checks** of the project before you connect a wire.
4. **Follow the guides.** Each step has a picture, and each guide is also a PDF to print.

## What is in the repository

```text
grind-away/
├── timemore-078s/       one folder per grinder
├── niche-zero/
├── df64/
│   ├── docs/            guides, wiring, checks, prices, pictures and PDF files
│   ├── hardware/        3D parts with their order sheets
│   ├── firmware/        program of the screen, with its tests
│   └── tools/           programs that draw the diagrams and the guides
├── docs/                the page about Bluetooth scales
├── tools/               link checker
└── LICENSE.md
```

## Help is welcome

Open an [issue](https://github.com/Saa-my/grind-away/issues) to send measurements, photos of a build, or the name of a grinder you would like to see here. Say which grinder you have.

## Support the project

The files are free. If they help you, you can give a tip on Ko-fi at [ko-fi.com/coffeemodlabs](https://ko-fi.com/coffeemodlabs).

## Licence and names

The files are open to read, but this is not an open source project. The [licence](LICENSE.md) lets you build, change and share it for free, if you name the author.

- **No commercial use** without written permission from the author. This includes selling parts, kits or modified grinders.
- **No AI** without written permission from the author. You may not train an AI on this repository, or give it to an AI to read, analyse or copy.

To ask for permission, open an [issue](https://github.com/Saa-my/grind-away/issues).

These projects are not affiliated with the makers of the grinders. The names only say which grinder the parts fit.
