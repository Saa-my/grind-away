# How it works

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

The grinder plugs into a smart plug. The screen weighs the coffee and tells the plug to cut the power at the dose you chose. Nothing inside the grinder changes.

<img src="img/overview.png" width="860" alt="Diagram: the wall socket, the smart plug and the grinder on the mains side, the screen, the scale board and the load cell on the low-voltage side. Only Wi-Fi joins the two sides.">

| Piece | What it does | What it sends | What it receives |
|---|---|---|---|
| Screen and knob | Decides everything | on and off, by Wi-Fi | weight, watts, your gestures |
| Smart plug | Gives or cuts the power of the grinder | its state and the watts, several times a second | on and off |
| Scale board | Reads the load cell | weight, 80 times a second | 5 V |
| Grinder | Grinds, as before | nothing | mains power from the plug |

A [Bluetooth scale](../../docs/bluetooth-scales.md) can take the place of the load cell and the scale board. It sends its weight by radio, usually 5 to 10 times a second.

## Why there is no link board inside the grinder

The Timemore 078S has a motor board with low-voltage controls, so its mod uses a link board. The DF64 Gen 2 has none. Videos of the inside show a mains button, a motor with its capacitor and an earth wire. They also show a small black box, probably the supply of the ionizer. See [video one](https://www.youtube.com/watch?v=748Fw_wHJ7M), [video two](https://www.youtube.com/watch?v=v_oNEz2sXsU). [A third video](https://www.youtube.com/watch?v=ZrcPIcrpn2k) shows that the button has two wires and stays pressed in. It carries the current of the motor.

So everything inside is at mains voltage. For this reason the mod stays outside the grinder:

- You do not open the grinder and you cut no wire.
- The screen has no wire to the mains. It has its own isolated 12 V supply, in the wall and never behind the smart plug.
- You can go back to the original grinder in a few minutes.

The motor has one speed. This project does not add a speed control.

## The original button still works

Leave the original button **pressed in**. The plug then starts and stops the motor.

- **The original button can always stop the motor.** Press it, and it comes out. When the screen is on and finds the plug, it reads the drop in watts and cuts the plug too. The motor then stays off when you press the button in again. **Without the screen or its Wi-Fi, the plug can stay on for up to 60 seconds, and pressing the button in starts the motor again.** Leave the button out and pull the plug out of the wall.
- **The original button alone cannot start the motor**, because the plug is off. Press the button of the plug, or plug the grinder straight into the wall.
- **The button of the plug starts a dose too.** The screen joins in and stops at the dose. Without the screen, the plug cuts after 60 seconds.

## If something fails

| What fails | What happens |
|---|---|
| The screen or its supply stops during a dose | The plug cuts by itself after 60 seconds at most |
| The Wi-Fi is lost during a dose | The screen shows `Plug lost: use the button`. Press the original button and leave it out until the plug is off. The plug cuts after 60 seconds at most |
| The scale stops during a dose | The screen shows `Weight lost: press to stop`, and stops after 55 seconds at most. With a [Bluetooth scale](../../docs/bluetooth-scales.md) it shows `Weight lost: stopped`, and stops the motor within 5 seconds |
| No coffee falls | The screen stops the motor after 8 seconds |
| The power comes back after a cut | The plug stays off |
| The contact inside the plug sticks | The screen shows `Still on: use the button`. **Only the original button or the wall socket can stop the motor** |

> [!WARNING]
> **The maker of the plug gives 12 A and 2500 W for resistive loads, such as a heater.** We found no number for motors. A motor takes a high current when it starts, and this can wear the contact of the plug or make it stick. This has not been tried. Do the [checks](checks.md) and keep the original button within reach.

## The stronger build, a contactor

A contactor is a switch made for motors. **Only an electrician may build this box.** The box is closed, stands between the wall and the grinder, and does the work of the smart plug.

| Part | Job | What its maker says |
|---|---|---|
| [Finder 22.32.0.230.1320](https://cdn.findernet.com/app/uploads/S22EN.pdf) | cuts both mains wires of the grinder | single-phase motor at 230 V: 1 kW. AC-7b: 10 A |
| [Shelly EM Gen3](https://www.shelly.com/blogs/documentation/shelly-em-gen3) with its 50 A clamp | drives the coil and measures the watts of the grinder | 2 A output, made for a contactor |
| 2 A circuit breaker, curve B or C | protects the Shelly | asked for by Shelly |

The motor is sold as 250 W. From this we calculate 1.1 to 1.6 A when it runs. We assume six times this at the start, up to about 9 A.

- The earth wire goes straight from the wall to the grinder. Nothing may ever cut it.
- The clamp goes around the live wire that leaves the contactor for the grinder.
- The electrician chooses the box, the wires and the other protections.
- Set `CONTACTOR_BOX` to `true` in `firmware/screen/include/plug_settings.h`, and write the Wi-Fi name of the Shelly EM.
- This box has no button. Without the screen, plug the grinder straight into the wall.

This table says which part does what. It is not a wiring plan.

## The original safeties

| Safety | What this mod changes | What you must do |
|---|---|---|
| Original button | It stays pressed in. It still cuts the motor | Know where it is, and keep it free |
| Power cut | The plug stays off when the power comes back. **Straight on the wall with the button in, the grinder starts again by itself**, as before | Press the button out and unplug before you touch anything |
| Heat protection of the motor | Nothing. It may reset by itself | If a hot motor stops, pull the plug out and wait 30 minutes |
| Stop after 45 seconds | Some manuals mention it. We found no part that can do it in the Gen 2, so we do not count on it. The screen stops after 55 seconds and the plug after 60 | Do [part D of the checks](checks.md#part-d-the-grinder-straight-on-the-wall-empty) |
| Earth | Nothing | Never use an adapter without earth |
| Access to the burrs | The hopper takes the place of the bellows. Four screws hold its lid. A fixed grid with square holes of 11.6 mm sits 85 mm above the top edge of the grinder | Never use the grinder without the lid. Never cut the grid. Always unplug before you remove the hopper |

ISO 13857 asks for at least 80 mm behind a square opening of 10 to 12 mm, for people of 14 years and older. We read this number in copies of the standard and not in the standard itself. **This distance is not made for small children. Keep them away.**

## How it stops at the right weight

Coffee keeps falling after the motor stops. The screen measures the flow, estimates how much will still fall, and stops early. After each dose it compares its estimate with the final weight and corrects the next one.
