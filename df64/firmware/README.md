# Firmware

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

One program runs in the M5Stack Dial. It uses PlatformIO and the Arduino framework. Load it from the `df64` folder with `pio run -t upload -d firmware/screen`. [First start](../docs/first-start.md) explains the steps around it.

| File | What it does |
|---|---|
| `screen/include/plug_settings.h` | the name and the password of your smart plug. `CONTACTOR_BOX` chooses the [contactor box](../docs/how-it-works.md#the-stronger-build-a-contactor) |
| `screen/src/main.cpp` | pins, screen, knob, Wi-Fi, saving the settings |
| `screen/include/app.h` | the logic: menu, dose, calibration |
| `screen/include/plug.h` | start, stop and faults of the grinder, seen through the plug |
| `screen/include/prediction.h` | the forecast that stops the motor early |
| `screen/include/scale.h` | from raw numbers to grams |
| `screen/include/ble_scales.h` | the names and the message formats of the [Bluetooth scales](../../docs/bluetooth-scales.md) |
| `screen/include/bluetooth.h` | the search and the link to a Bluetooth scale |
| `screen/include/views.h`, `display.h` | what the screen shows |

## Test without hardware

```sh
sh firmware/screen/test/run.sh
```

It must answer `all good`. The program also compiles for the real chip. **It has never run on a real screen.**

The names in the code are in French, as in the [078S program](../../timemore-078s/firmware/README.md#french-names-in-the-code).

## Font

The letters come from Barlow Semi Condensed, under the [SIL Open Font License](screen/tools/OFL.txt).
