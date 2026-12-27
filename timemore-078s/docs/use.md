# Daily use

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and a motor driven outside its original speed range can burn. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

## Grind a dose by weight

1. Put a few grams more beans than the dose in the hopper.
2. Put the cup on the tray, or the portafilter on the fork.
3. Press the knob. The weight goes to zero and the grinder starts.
4. Wait. The grinder stops by itself.
5. Tap the knocker when the screen asks for it.

<img src="img/screen-dose.png" width="420" alt="During a dose: 9.7 g of 18 g, 1100 rpm, Grinding">

The first doses can be wrong by a gram or more. The screen corrects its forecast after each one. After a new coffee or a new grind setting, count two or three doses before it is right again. The screen does not correct its forecast after a dose that you stop by hand.

If you weigh your beans before grinding, choose the `Manual` mode. In the other modes some coffee can stay in the burrs.

## The knob

| Gesture | What it does |
|---|---|
| Short press | sets the weight to zero and starts; during grinding, stops at once |
| Turn | changes the speed, 800 to 1400 rpm, once the speed is calibrated |
| Long press, 0.6 s | sets the weight to zero |
| Hold for 2 s | opens the menu, when the motor is stopped |

The screen dims after 45 seconds and turns off after 5 minutes. The first press only wakes it.

## The red button and the speed knob

You can start a dose with the red button too. About half a second after the motor starts, the screen joins it, sets the weight to zero and stops at the dose. Press the red button again to stop earlier.

The screen joins only when its speed is calibrated and it shows the weight. Otherwise it says `Red button: stop by hand`, and you stop the motor yourself. In the `Manual` mode the motor runs until you stop it.

The original speed knob does nothing while the screen drives. Leave it in the middle. It sets the speed again when the screen is off.

## The menu

<img src="img/screen-menu.png" width="420" alt="The menu, first lines"> <img src="img/screen-setting.png" width="420" alt="The menu, changing the doser speed">

| Line | Values |
|---|---|
| Mode | `By weight` stops at the dose. `Manual` never stops by itself. `Doser` also drives the doser hopper and appears once it is paired |
| Dose | 5 to 60 g, by 0.5 g |
| Weighing on | `Tray` or `Fork`. Each has its own calibration |
| Calibrate scale | see [first start](first-start.md#3-calibrate-the-scale) |
| Scale type | `wired` is the scale of the dock. `Bluetooth` is a [scale from a shop](../../docs/bluetooth-scales.md) |
| Calibrate speed | see [first start](first-start.md#6-calibrate-the-speed) |
| Pair the doser | see [first start](first-start.md#9-pair-the-doser-if-you-have-one) |
| Doser speed | 5 to 25 rpm |

## What the messages mean

| Message | What to do |
|---|---|
| `No rotation: use the red button` | The screen asked for a start and saw no rotation. If the motor turns, stop it with the red button. Press the knob to clear the message |
| `Still running: use the red button` | The motor did not obey the stop. Press the red button |
| `Red button: stop by hand` | You pressed the red button while the menu was open or the speed was not calibrated. The screen does not stop this dose. Stop it yourself |
| `No doser: stop by hand` | You pressed the red button while the doser was asleep. Stop the motor yourself, and then wake the doser |
| `Calibrate speed first` | The original speed knob still drives. Do the [speed calibration](first-start.md#6-calibrate-the-speed) |
| `Too fast: calibrate speed again` | The motor went 6% beyond its maximum, so the screen stopped it. Pull the plug out and look for a loose wire in cable 3 before you calibrate again. The speed knob must be in its hole |
| `Speed knob: turn it to both stops` | See [the speed calibration](first-start.md#6-calibrate-the-speed) |
| `Speed left its range: check wiring` | See [the speed calibration](first-start.md#6-calibrate-the-speed) |
| `Speed does not follow: check wiring` | See [the speed calibration](first-start.md#6-calibrate-the-speed) |
| `No scale` | Check cable 7. With a Bluetooth scale, switch it on and bring it closer |
| `Weight lost: stopped` | The [Bluetooth scale](../../docs/bluetooth-scales.md) lost its link, its cup or its zero. Start a new dose |
| `Doser: wired scale only` | The doser does not work with a Bluetooth scale. Choose `Wired scale` first |
| `Scale not calibrated` | Calibrate it from the menu |
| `Too heavy` | Remove the load. The tray takes 500 g at most |
| `Weight disturbed: stop by hand` | The cup moved. Watch the dose and stop it yourself |
| `Weight disturbed: dosing by turns` | The cup moved. The doser finishes by counting its turns |
| `No scale: stop by hand` | The dose started without a weight. Stop it yourself |
| `No more beans` | Nothing fell for 5 seconds, so the grinder stopped |
| `Grinder slowed: dose stopped` | The burrs are blocked, or someone pressed the red button. Pull the plug out before you look |
| `No doser: press its button` | The doser is asleep. Press its knob to wake it |
| `Doser jammed` | It tried three times to free itself. Clean the auger |
| `Doser battery empty` | Charge it by USB-C, 5 to 6 hours |
| `Doser does not start` | Press its knob to test it alone. If it does not turn, check its motor wires |
| `Doser lost` | The radio stopped. The doser stops by itself after 2 seconds |
| `Dose interrupted` | The doser stopped before the end of the dose. Look at its hopper, and then start again |
| `No doser found` | The search lasted 30 seconds. Choose `Pair the doser` again and hold the knob of the doser for 3 seconds |
| `Wait for a steady weight` | The scale still moves during a calibration. Wait, and then press again |
| `Calibration interrupted` | The motor stopped during the speed calibration. Start it again from the menu |

## Keep the weight right

- Keep the space under the tray clean. One bean there makes the weight wrong.
- Never press or tamp on the tray or the fork.
- A magnetic cup can be pulled by the steel of the grinder. Try it before you trust the weight.
- Calibrate again if a known mass no longer reads right.

## Go back to the original grinder

1. Pull the plug out, wait 10 minutes and check that the capacitor is below 10 V.
2. Unplug the red button, the speed knob and the Hall sensor from the link board.
3. Remove cables 1 to 4 and the link board.
4. Plug the three original plugs back into the motherboard. Use your photos.
5. Close the base.

The hole of cable 5 and the glue marks of the nose stay.
