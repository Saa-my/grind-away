# Daily use

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

## Grind a dose by weight

1. Leave the toggle of the grinder **on**.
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

On this grinder you turn the funnel to set the grind, so the hopper must come off.

1. Close the gate and let the grinder run until no coffee falls.
2. **Pull the plug out of the wall.**
3. Loosen the lock knob, pull its screw out and lift the hopper off.
4. Turn the funnel. Clockwise is finer. The factory setting is 20.
5. Put the hopper back, lock it, and then plug the grinder in.

If you change the setting several times a day, do not build this hopper. Use the grinder with its original lid, one dose at a time. The screen and the scale work in the same way.

## What the screen says

| Message | What to do |
|---|---|
| `Ready` | Press to start |
| `No plug` | Check that the smart plug has power. Bring it closer |
| `No scale` | Check the Grove cable. With a Bluetooth scale, switch it on and bring it closer |
| `Scale: calibrate` | Do the [calibration](first-start.md#4-calibrate-the-scale) |
| `Too heavy` | Take the load off at once |
| `No power: toggle on?` | Set the toggle to on, and check that the hopper is locked |
| `Still on: use the toggle` | **Move the toggle to off, and pull the plug out.** The smart plug did not cut the power. Replace it |
| `Plug lost: use the toggle` | Move the toggle to off and **leave it off** until the plug is off. If you move it back sooner, the motor starts again. The plug cuts by itself after 60 seconds at most |
| `Stopped by the toggle` | Move the toggle back to on before the next dose |
| `Stopped by the plug` | Somebody pressed the button of the plug, or its 60 seconds were over |
| `No coffee falls` | Open the gate, or add beans |
| `No more beans` | Add beans |
| `55 s: stopped` | The dose took too long. Use a smaller dose or a coarser setting |
| `No scale: press to stop`, `Weight lost: press to stop` | Press the knob. Then check the cables |
| `Weight lost: stopped` | The [Bluetooth scale](../../docs/bluetooth-scales.md) lost its link, its cup or its zero. Start a new dose |

<img src="img/screen-still-on.png" width="240" alt="The screen when the plug did not cut the power">

## Without the screen

Press the button of the smart plug. The motor runs until you press it again, 60 seconds at most. If you stop the motor with the toggle, the plug stays on for the rest of the 60 seconds. The toggle can then start the motor again. Pull the plug out before you touch anything. You can also plug the grinder straight into the wall and use its toggle as before.

## Cleaning

Pull the plug out first. Wipe the printed parts with a dry or slightly damp cloth. Never put them in the dishwasher.
