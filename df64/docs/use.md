# Daily use

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

## Grind a dose by weight

1. Leave the original button of the grinder **pressed in**.
2. Put a few grams more beans than the dose in the hopper, and open the gate.
3. Put the cup on the plate, or the portafilter on the arms.
4. Press the knob. The weight goes to zero and the grinder starts.
5. Wait. The grinder stops by itself.

<img src="img/screen-grinding.png" width="240" alt="During a dose: 9.7 g of 18 g after 8 seconds, Grinding">

After new beans or a new grind setting, count two or three doses before the weight is right again.

## The knob

| Gesture | What it does |
|---|---|
| Turn | changes the dose, 5 to 40 g, by 0.5 g |
| Short press | sets the weight to zero and starts; during grinding, stops at once |
| Hold for 0.8 s | sets the weight to zero |
| Hold for 2 s | opens the menu, when the motor is stopped |

The screen dims after 45 seconds and turns off after 5 minutes. The first press only wakes it.

## The menu

<img src="img/screen-menu.png" width="240" alt="The menu">

| Line | Values |
|---|---|
| `Stop` | `at the dose` stops by itself. `by hand` waits for your press, 55 seconds at most |
| `Weigh` | `cup` or `portafilter`. Each one has its own calibration |
| `Scale` | starts the [calibration](first-start.md#4-calibrate-the-scale) |
| `Scale type` | `wired` is the scale of the dock. `Bluetooth` is a [scale from a shop](../../docs/bluetooth-scales.md) |
| `Back` | closes the menu |

## Change the grind setting

The hopper stays on. The adjustment ring is under it, with 13 mm of free space on the drawing.

1. Start the motor with a few beans in the burrs, or close the gate and let the grinder run empty first.
2. Turn the adjustment ring as before. The [manual of the grinder](https://support.clivecoffee.com/en/df64-single-dose-user-manual) says which way is finer and when the motor must run.
3. Throw the first grams away.

## Clean the burrs

1. Close the gate and let the grinder run until no coffee falls.
2. Press the original button out, and **pull the plug out of the wall.**
3. Loosen the screw at the back of the neck and lift the whole hopper off, with its lid on.
4. Clean the burrs as the manual says. Put the hopper back and tighten its screw. Only then plug the grinder in.

## What the screen says

| Message | What to do |
|---|---|
| `Ready` | Press to start |
| `No plug` | Check that the smart plug has power. Bring it closer |
| `No scale` | Check the Grove cable. With a Bluetooth scale, switch it on and bring it closer |
| `Scale: calibrate` | Do the [calibration](first-start.md#4-calibrate-the-scale) |
| `Too heavy` | Take the load off at once |
| `No power: button in?` | Press the original button in. If the motor is hot, it may protect itself. Pull the plug out and wait 30 minutes |
| `Still on: use the button` | **Press the original button, and pull the plug out.** The smart plug did not cut the power. Replace it |
| `Plug lost: use the button` | Press the original button and **leave it out** until the plug is off. If you press it in sooner, the motor starts again. The plug cuts by itself after 60 seconds at most |
| `Stopped at the grinder` | Somebody pressed the original button, or the motor stopped by itself. Press the button in before the next dose |
| `Stopped by the plug` | Somebody pressed the button of the plug, or its 60 seconds were over |
| `No coffee falls` | Open the gate, or add beans |
| `No more beans` | Add beans |
| `55 s: stopped` | The dose took too long. Use a smaller dose or a coarser setting |
| `No scale: press to stop`, `Weight lost: press to stop` | Press the knob. Then check the cables |
| `Weight lost: stopped` | The [Bluetooth scale](../../docs/bluetooth-scales.md) lost its link, its cup or its zero. Start a new dose |

<img src="img/screen-still-on.png" width="240" alt="The screen when the plug did not cut the power">

## Without the screen

Press the button of the smart plug. The motor runs until you press it again, 60 seconds at most. If you stop the motor with the original button, the plug stays on for the rest of the 60 seconds. The button can then start the motor again. Pull the plug out before you touch anything. You can also plug the grinder straight into the wall and use its button as before.

## Cleaning

Pull the plug out first. Wipe the printed parts with a dry or slightly damp cloth. Never put them in the dishwasher.
