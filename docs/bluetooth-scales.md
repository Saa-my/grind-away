# Weigh with a Bluetooth scale

[Back to the start](../README.md)

The screen can read the weight of a coffee scale that you buy in a shop, such as a Bookoo or an Acaia. The scale stands under the spout, and the screen stops the grinder at the dose. No wire goes to the scale. This works with the programs of the three grinders.

> [!IMPORTANT]
> **Nobody has tried this with a real scale.** We tested the program on a computer, with weight messages that follow the published formats. A scale in the list below may still refuse to connect, or stop working after an update from its maker.

<img src="img/search-round.png" width="240" alt="The list of scales on the round screen"> <img src="img/search-wide.png" width="420" alt="The list of scales on the wide screen of the Timemore 078S">

## What it replaces

| Grinder | With a Bluetooth scale you do not need | You still need |
|---|---|---|
| [DF64 Gen 2](../df64/README.md) and [Niche Zero](../niche-zero/README.md) | the scale dock, its load cell and the scale board | the screen and the smart plug |
| [Timemore 078S](../timemore-078s/README.md) | the scale dock, its load cell and the HX711 module | the screen and the link board |

**Measure the space under the spout first.** The scale and your cup must both fit under it. Nobody has checked this with any scale. The arms that hold a portafilter are part of the dock, so without the dock you grind into a cup.

On the Timemore 078S you choose between the Bluetooth scale and the doser hopper. They would share one antenna, so the screen refuses to use both.

## Connect the scale

1. Switch the scale on and set it to grams. Close its app on your phone, because the app can keep the scale for itself.
2. If the scale can switch itself off after a few minutes, turn this setting off.
3. Hold the knob of the screen for 2 seconds. The menu opens.
4. Turn to `Scale type` and press. The screen lists the scales that it knows. This can take a few seconds.
5. Turn to your scale and press. The screen shows `Restarting`, and starts again by itself.

**You should see:** the weight on the screen. It changes when you press lightly on the scale.

The screen remembers the scale. Next time, switch the scale on and wait for the weight. You do not calibrate it. To go back to the scale of the dock, choose `Wired scale` in the same list. Its calibration is still there.

| Problem | Remedy |
|---|---|
| The scale is not in the list | Switch it on again and close its app. Its Bluetooth name must start with, or contain, one of the names below |
| `No scale` stays | Bring the scale closer. Check that it shows grams. The screen refuses a weight in ounces |
| `Weight lost: stopped` | The link was cut, the cup moved, or somebody pressed the tare of the scale. Start a new dose |

## What to know before the first dose

- **Set the zero with the knob of the screen.** The screen keeps its own zero and does not send it to the scale. The two displays can therefore show different weights.
- **Do not press the tare of the scale during a dose.** The screen reads it as a cup that somebody removed, and it stops the motor.
- **If the weight is lost during a dose, the motor stops.** The screen never starts it again by itself. If the scale goes silent, this takes up to 1.5 seconds once coffee falls, and up to 5 seconds before.
- **The screen looks for the scale only when the motor is stopped.** On the DF64 and the Niche Zero, the scale and the smart plug still share one radio during a dose. Nobody has measured if this delays the order to stop.
- **The first doses can be wrong by a gram or more.** The screen corrects its forecast after each one. In our simulation, the error was about 0.3 g at worst after five doses. A real grinder and a real scale can do worse.

> [!WARNING]
> The scale does not make the grinder safer. The original button and the wall socket stay the only sure ways to stop the motor.

## The scales it knows

The screen recognises a scale by its Bluetooth name. Capitals do not matter, except for `Mb`. The last column says how many of the [sources](#where-the-formats-come-from) describe the weight message. **One source means a higher risk that it does not work.**

| Scale | Bluetooth names | Sources |
|---|---|---:|
| Bookoo | `BOOKOO`, `BKSCALE` | 3, one from the maker |
| Acaia Lunar, Pearl, Pyxis, Cinco, Umbra | `ACAIA`, `LUNAR`, `PEARL`, `PROCH`, `PYXIS`, `CINCO`, `UMBRA` | 4 |
| Decent Scale, EspressiScale | `DECENT`, `DECENZA`, `ESPRESSISCALE` | 2 |
| DiFluid Microbalance | `MICROBALANCE`, `Mb` | 3, one from the maker |
| Timemore Dot | `TIMEMORE_DOT`, `DOT`, `TES017` | 3 |
| Timemore Scale | `TIMEMORE SCALE` | 2 |
| Timemore Basic 3 | `TIMEMORE BASIC`, `BASIC3` | 1 |
| Varia AKU and AKU Mini | `VARIA AKU`, `AKU MINI`, `AKU SCALE` | 2 |
| Eureka Precisa, Solo Barista | `CFS-9002`, `LSJ-001`, `EUREKA`, `PRECISA`, `SOLO BARISTA` | 3 |
| Felicita | `FELICITA`, `ECOMPASS` | 2 |
| Atomheart Eclair | `ECLAIR-` | 2 |
| Black Coffee | `BLACKCOFFEE`, `MY_SCALE` | 2 |
| Skale | `SKALE` | 2 |
| WeighMyBru | `WEIGHMYBRU` | 2 |
| Hiroia Jimmy | `HIROIA` | 1 |
| Smartchef | `SMARTCHEF` | 1 |
| WeighMaster, MantaBrew | `WEIGHMASTER`, `MANTABREW` | 1 |
| Lefu, Futula | `LFSMART SCALE`, `LEFU` | 1 |
| Home-made scale, Python program | `MPY-COFFEE` | 1 |
| Home-made scale, Rust program | `COFFEE-SCALE` | 1 |

A scale without Bluetooth cannot work. Neither can a scale with a format that nobody has published.

## If your scale does not work

Open an [issue](https://github.com/Saa-my/grind-away/issues). Give the brand, the model and the Bluetooth name. A free app such as nRF Connect shows the name. If the scale works, tell us too, because nobody has confirmed any of them yet.

To add a format, change `ble_scales.h` in `firmware/screen/include`. The file is the same for the three grinders. Add a message with a known weight to `test/scales.cpp`.

## Where the formats come from

We read these documents and programs to learn the formats, and wrote our own code. No code was copied.

- [BooKooCode/OpenSource](https://github.com/BooKooCode/OpenSource), published by Bookoo
- [DiFluid/difluid-sdk-demo](https://github.com/DiFluid/difluid-sdk-demo), published by DiFluid
- [gaggimate/esp-arduino-ble-scales](https://github.com/gaggimate/esp-arduino-ble-scales) and [kstam/esp-arduino-ble-scales](https://github.com/kstam/esp-arduino-ble-scales)
- [graphefruit/Beanconqueror](https://github.com/graphefruit/Beanconqueror)
- [tatemazer/AcaiaArduinoBLE](https://github.com/tatemazer/AcaiaArduinoBLE) and [lucapinello/pyacaia](https://github.com/lucapinello/pyacaia)
- [Kulitorum/Decenza](https://github.com/Kulitorum/Decenza)
- [decentespresso/decaid](https://github.com/decentespresso/decaid), formerly reaprime

This project is not affiliated with the makers of the scales. The names only say which scale the program recognises.
