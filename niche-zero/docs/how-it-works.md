# How it works

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

The grinder plugs into a smart plug. The screen weighs the coffee and tells the plug to cut the power at the dose you chose. Nothing inside the grinder changes.

<img src="img/overview.png" width="860" alt="Diagram: the wall socket, the smart plug and the grinder on the mains side, the screen, the scale board and the load cell on the 5 V side. Only Wi-Fi joins the two sides.">

| Piece | What it does | What it sends | What it receives |
|---|---|---|---|
| Screen and knob | Decides everything | on and off, by Wi-Fi | weight, watts, your gestures |
| Smart plug | Gives or cuts the power of the grinder | its state and the watts, several times a second | on and off |
| Scale board | Reads the load cell | weight, 80 times a second | 5 V |
| Grinder | Grinds, as before | nothing | mains power from the plug |

A [Bluetooth scale](../../docs/bluetooth-scales.md) can take the place of the load cell and the scale board. It sends its weight by radio, usually 5 to 10 times a second.

## Why there is no link board inside the grinder

The Timemore 078S has a motor board with low-voltage controls, so its mod uses a link board. The Niche Zero looks different. In [one photo of its circuit](https://www.home-barista.com/grinders/niche-zero-broken-switch-and-customer-service-t89740.html) we see a toggle, a small switch for the lid, diodes and capacitors. We see no relay and no low-voltage part.

So the toggle and the lid switch probably cut the mains directly. This is a guess from one photo of one side. A link board there would carry mains voltage, and nobody has published the schematic. For this reason the mod stays outside the grinder:

- You do not open the grinder and you cut no wire.
- The screen has no wire to the mains. It has its own USB charger.
- You can go back to the original grinder in a few minutes.

## Why there is no speed setting

The Niche Zero has one speed and no speed control. Adding one would mean a new mains circuit for the motor. This project does not do it.

## The toggle still works

Leave the toggle **on**. The plug then starts and stops the motor.

- **The toggle can always stop the motor.** When the screen is on and finds the plug, it reads the drop in watts and cuts the plug too. The motor then stays off when you move the toggle back. **Without the screen or its Wi-Fi, the plug can stay on for up to 60 seconds, and moving the toggle back starts the motor again.** Leave the toggle off and pull the plug out.
- **The toggle alone cannot start the motor**, because the plug is off. Press the button of the plug, or plug the grinder straight into the wall.
- **The button of the plug starts a dose too.** The screen joins in and stops at the dose. Without the screen, the plug cuts after 60 seconds.

## If something fails

| What fails | What happens |
|---|---|
| The screen or its charger stops during a dose | The plug cuts by itself after 60 seconds at most |
| The Wi-Fi is lost during a dose | The screen shows `Plug lost: use the toggle`. Move the toggle to off and leave it off until the plug is off. The plug cuts after 60 seconds at most |
| The scale stops during a dose | The screen shows `Weight lost: press to stop`, and stops after 55 seconds at most. With a [Bluetooth scale](../../docs/bluetooth-scales.md) it shows `Weight lost: stopped`, and stops the motor within 5 seconds |
| No coffee falls | The screen stops the motor after 8 seconds |
| The power comes back after a cut | The plug stays off |
| The contact inside the plug sticks | The screen shows `Still on: use the toggle`. **Only the toggle or the wall socket can stop the motor** |

> [!WARNING]
> **The maker of the plug gives 12 A and 2500 W for resistive loads, such as a heater.** We found no number for motors. A motor takes a high current when it starts, and this can wear the contact of the plug or make it stick. This has not been tried. Do the [checks](checks.md) and keep the toggle within reach.

## How it stops at the right weight

Coffee keeps falling after the motor stops. The screen measures the flow, estimates how much will still fall, and stops early. After each dose it compares its estimate with the final weight and corrects the next one.

## The lid switch

The original lid presses a small pin. The motor runs only when the pin is pressed. The new hopper takes the place of the lid, and a tab under its ring keeps the pin pressed.

> [!WARNING]
> This removes a safety of the grinder. The motor can run with the hopper off. **Always pull the plug out before you remove the hopper or put a hand near the burrs.**

The place of the pin comes from the patent. Nobody has checked it on a real grinder.
