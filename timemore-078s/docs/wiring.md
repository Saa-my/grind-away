# Where every wire goes

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and a motor driven outside its original speed range can burn. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Print cables 5 to 8 with the screen guide (PDF)](pdf/guide-screen.pdf) · [Back to the start](../README.md)

Eight cables join the modules. The *nose* is the shell that holds the screen and the knob.

> [!CAUTION]
> **Cables 1 to 4 are inside the grinder. Do the [seven checks](checks.md) before you connect them.** Never connect the screen to a computer while the grinder is plugged in. Never connect anything to `P1`, the white mains connector at the top of the motherboard.
>
> **The files of the link board are not in this repository. Never connect the screen to the motherboard without it.**

With a [Bluetooth scale](../../docs/bluetooth-scales.md) you need neither the dock nor its HX711 module, so you leave out cables 7 and 8.

The colours are a suggestion. If you change them, keep one colour for one signal and label both ends.

| Cable | From | To | Where it is | Guide |
|---|---|---|---|---|
| [1](#cables-1-to-4-inside-the-grinder) | motherboard, 5 V socket | link board | inside the grinder | this page |
| [2](#cables-1-to-4-inside-the-grinder) | link board | motherboard, red button connector | inside the grinder | this page |
| [3](#cables-1-to-4-inside-the-grinder) | link board | motherboard, speed knob connector | inside the grinder | this page |
| [4](#cables-1-to-4-inside-the-grinder) | link board | motherboard, Hall connector | inside the grinder | this page |
| [5](#cable-5-link-board-to-screen) | link board | screen | through the bottom of the grinder | [screen, step 2](guide-screen.md#step-2-solder-the-cables-that-leave-the-nose) |
| [6](#cable-6-knob-to-screen) | knob | screen | inside the nose | [screen, step 1](guide-screen.md#step-1-solder-the-knob-to-the-screen) |
| [7](#cable-7-scale-module-to-screen) | scale module | screen | from the dock to the nose | [dock, step 10](guide-dock.md#step-10-solder-the-scale-module) |
| [8](#cable-8-weighing-bar-to-scale-module) | weighing bar | scale module | inside the dock | [dock, step 10](guide-dock.md#step-10-solder-the-scale-module) |

The [doser](#the-doser) has its own circuit and no wire to the rest.

## Cables 1 to 4, inside the grinder

The [link board](how-it-works.md#the-link-board) sits between the motherboard and three original parts: the red button, the speed knob and the Hall sensor. The plugs of these parts move to the link board. Cables 2, 3 and 4 go from the link board to the places they left on the motherboard. Cable 1 brings the 5 V. No original wire is cut.

<img src="img/motherboard.png" width="860" alt="Left edge of the motherboard with the five connectors named">

- Pull the plug out, wait 10 minutes and check that the main capacitor is below 10 V.
- Keep your [table of the seven checks](checks.md#your-results) next to you.
- Treat the wires of cables 2, 3 and 4 as live, even at a few volts.
- If the 5 V socket failed check 1 or 5, leave it empty. The link board then needs an isolated 5 V supply, such as a phone charger from a known brand. Never use a computer or a USB hub.
- Test every wire with the multimeter before you plug a cable into the motherboard. **One crossed wire can destroy the motherboard.**
- Leave the speed knob in its hole, because the [speed calibration](first-start.md#6-calibrate-the-speed) uses it.

The red button works even if the link board has no power. A failed board can still [block the button](how-it-works.md#the-link-board). In that case, pull the mains plug out.

### Close the grinder

1. Put the link board in its insulating box and fix the box.
2. Tie the wires. None of them may reach the motor, the burrs or a hot part.
3. Keep cables 1 and 5 apart from cables 2, 3 and 4 and from the mains wires.
4. Close the base before you put the plug back in.

## Cable 5. Link board to screen

<!-- wires screen -->

| Signal, link board side | Screen | Wire colour | What it carries |
|---|---|---|---|
| start and stop | GPIO13 (H1, pin 11) | yellow | starts and stops the motor |
| speed | GPIO14 (H1, pin 12) | green | speed setting |
| take over | GPIO4 (H2, pin 10) | purple | takes over from the speed knob |
| ground | GND (H2, pin 3) | black | ground |
| 5 V supply | VSYS (H2, pin 2) | red | 5 V supply |
| rotation | GPIO15 (H1, pin 14) | blue | motor rotation |

<!-- end -->

Add a 10 kΩ resistor between GPIO15 and 3V3. Use VSYS for the 5 V and not VBUS.

This cable leaves the nose through its cover and goes into the grinder from below:

<img src="img/cable-route.png" width="860" alt="Route of cable 5: out of the cover, 3 mm above the table, and into a hole under the grinder">

- Look for free space inside before you make the hole. Make it with the plug out, and put a rubber grommet in it.
- Lay the six wires flat. Together they must stay under 2.5 mm thick.
- Fit the plug on the link board end only after the cable has left the cover and entered the grinder.

## Cable 6. Knob to screen

<img src="img/cable-knob.png" width="860" alt="Cable 6: six wires from the encoder to the screen, with two 10 kΩ resistors to 3V3">

<!-- wires knob -->

| Grayhill encoder | Screen | Wire colour | What it carries |
|---|---|---|---|
| 6 | VSYS (H2, pin 2) | red | 5 V supply |
| 1 | GND (H2, pin 3) | black | ground |
| 5 | GPIO10 (H2, pin 9) | yellow | rotation, channel A |
| 4 | GPIO11 (H1, pin 9) | green | rotation, channel B |
| 3 | GPIO12 (H1, pin 10) | blue | press |
| 2 | GND (H2, pin 3) | black | return of the press |

<!-- end -->

Add two 10 kΩ resistors, one between GPIO10 and 3V3 and one between GPIO11 and 3V3.

## Cable 7. Scale module to screen

<img src="img/cable-scale.png" width="860" alt="Cable 7: VCC to 3V3, GND to GND, DT to GPIO16, SCK to GPIO21">

<!-- wires scale -->

| HX711 module | Screen | Wire colour | What it carries |
|---|---|---|---|
| VCC | 3V3 (H2, pin 5) | orange | 3.3 V supply, never 5 V |
| GND | GND (H2, pin 3) | black | ground |
| DT | GPIO16 (H2, pin 7) | yellow | weight data |
| SCK | GPIO21 (H1, pin 17) | purple | clock |

<!-- end -->

## Cable 8. Weighing bar to scale module

<img src="img/cable-bar.png" width="860" alt="Cable 8: red to E+, black to E−, green to A+, white to A−">

<!-- wires bar -->

| Weighing bar | HX711 module | Wire colour | What it carries |
|---|---|---|---|
| red | E+ | red | supply of the gauges |
| black | E− | black | ground of the gauges |
| green | A+ | green | signal, plus |
| white | A− | white | signal, minus |

<!-- end -->

Some bars use other colours. Follow the leaflet of your bar. If the calibration says `No weight seen: check the wiring`, swap A+ and A−.

## The screen board, pin by pin

<img src="img/screen-pins.png" width="620" alt="The two rows of 20 pins of the Waveshare board, with the wire that goes on each one">

The three 10 kΩ resistors go from GPIO10, GPIO11 and GPIO15 to 3V3. Never connect them to 5 V.

## The doser

<img src="img/doser-wiring.png" width="860" alt="Circuit of the doser: battery, XIAO board, motor driver, motor and doser knob">

<!-- wires motor -->

| XIAO ESP32C6 | Driver DRV8833 or motor | Wire colour | What it carries |
|---|---|---|---|
| BAT + | driver VIN | red | battery voltage |
| BAT − | driver GND | black | ground |
| D6 | driver nSLEEP | yellow | wakes the driver |
| D8 | driver AIN1 | green | forward |
| D9 | driver AIN2 | blue | reverse |
| D5 | motor yellow | yellow | turn counter |
| D10 | motor black | black | supply of the turn counter |
| GND | motor blue | blue | ground of the turn counter |

<!-- end -->

Doser knob:

<!-- wires knob2 -->

| Bourns encoder | XIAO ESP32C6 | Wire colour | What it carries |
|---|---|---|---|
| A | D3 | green | rotation, channel A |
| B | D4 | blue | rotation, channel B |
| C | GND | black | ground |
| press | D1 | yellow | press |
| press, other leg | GND | black | return of the press |

<!-- end -->

Motor power and battery:

<!-- wires output -->

| From | To | Wire colour | What it carries |
|---|---|---|---|
| driver AOUT1 | motor red | red | motor power |
| driver AOUT2 | motor white | white | motor power |
| battery + | XIAO BAT + | red | 3.7 V battery |
| battery − | XIAO BAT − | black | ground |
| middle of the 2 × 200 kΩ | D0 | purple | battery level |

<!-- end -->

- Put the 100 µF capacitor across the driver, plus on VIN and minus on GND.
- The two 200 kΩ resistors go in series between BAT + and GND. Their middle goes to D0.
- Insulate the green wire of the motor. It is not used.

Next: [first start](first-start.md).
