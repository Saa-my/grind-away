# Firmware

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and a motor driven outside its original speed range can burn. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.
>
> **Do not change the speed limits.** This program is the only known protection of the motor against a speed outside its original range.

Two programs share this folder. Both use PlatformIO and the Arduino framework.

| Folder | Board | Load it with |
|---|---|---|
| [screen](screen/) | Waveshare ESP32-S3-AMOLED-1.91 | `pio run -t upload -d firmware/screen` |
| [doser](doser/) | Seeed XIAO ESP32C6 | `pio run -t upload -d firmware/doser` |

Run these commands from the `timemore-078s` folder. [First start](../docs/first-start.md) explains the steps around them.

## Where to find things

| File | What it does |
|---|---|
| `screen/src/main.cpp` | pins, screen, knob, radio, saving the settings |
| `screen/include/app.h` | the logic: menu, modes, dose, calibration |
| `screen/include/prediction.h` | the forecast that stops the motor early |
| `screen/include/scale.h` | from raw numbers to grams |
| `screen/include/grinder.h` | start, stop, speed and motor faults |
| `screen/include/ble_scales.h` | the names and the message formats of the [Bluetooth scales](../../docs/bluetooth-scales.md) |
| `screen/include/bluetooth.h` | the search and the link to a Bluetooth scale |
| `screen/include/views.h` | what each screen shows |
| `screen/include/display.h` | drawing |
| `doser/include/doser.h` | motor control, jams, battery |
| `doser/include/command.h` | chooses between the knob and the radio |
| `doser/include/link.h` | the radio messages, shared by both programs |

## Test without hardware

The logic does not depend on the boards, so it runs on a computer with a C++17 compiler:

```sh
sh firmware/screen/test/run.sh
c++ -std=c++17 -Ifirmware/doser/include firmware/doser/test/logic.cpp -o /tmp/doser && /tmp/doser
```

Both must answer `all good`.

## French names in the code

The comments are in English. The names in the code are in French. These are the ones you meet most:

| Name | Meaning | Name | Meaning |
|---|---|---|---|
| `balance` | scale | `moulin` | grinder |
| `poids` | weight | `doseur` | doser |
| `tare` | set to zero | `prevision` | forecast |
| `etalonne` | calibrates | `appairage` | pairing |
| `consigne` | target | `mesure` | measured value |
| `demarre`, `arrete` | starts, stops | `marche`, `arret` | running, stopped |
| `tours`, `tr_min` | turns, turns per minute | `debit` | flow |
| `retention` | coffee left in the spout | `delai` | delay |
| `vue`, `ligne` | screen view, line | `veille` | sleep |
| `molette`, `poussoir` | knob rotation, knob press | `appui`, `geste` | press, gesture |
| `bloque`, `recul` | jammed, reversing | `panne` | fault |
| `prend` | the screen sets the speed | `calibre` | speed calibrated |
| `dLent`, `dVite` | voltage for the slowest and the fastest speed | `inattendu` | rotation the screen did not ask for |

## Font

The letters come from Barlow Semi Condensed, under the [SIL Open Font License](screen/tools/OFL.txt). `screen/tools/make_font.py` turns it into `screen/include/font.h`.
