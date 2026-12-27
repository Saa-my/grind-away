# Seven checks before you wire the grinder

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and a motor driven outside its original speed range can burn. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

Nobody has published the schematic of the 078S. The connections in this project come from photos of a [110 V unit](https://imgur.com/a/dU9yvWg) and a [video of a 220 V unit](https://youtu.be/W0xkfcTY85k). Your grinder can be different, so you must measure it.

> [!CAUTION]
> **The grinder contains rectified mains voltage. It can kill you, even with the plug out, because its capacitors stay charged.** The wires of the speed knob and of the Hall sensor carry a few volts, but they can be connected to the mains. Treat them as live.
>
> If you are not used to working on mains equipment, ask a qualified person to do this page.

**One different answer means stop.** Do not guess and do not go on. The only exception is the 5 V socket. If it fails check 1 or 5, leave it empty and power the link board from an isolated 5 V supply.

<img src="img/motherboard.png" width="860" alt="Left edge of the motherboard. P1, the white mains connector at the top, is crossed out. The white 5 V socket is just above the red one.">

You need a multimeter, insulated clip-on probes, a 10 Ω 5 W resistor, a 10 kΩ resistor and a small isolated supply with an adjustable voltage.

## Part A. Plug out, capacitors empty

1. Pull the plug out and wait 10 minutes.
2. Open the base.
3. Measure the DC voltage across the main capacitor. It must be below 10 V before you touch anything.
4. Take a photo of every connector, with its wires.

### First, name the wires

1. Unplug the plugs of the red button, the speed knob and the Hall sensor.
2. Give each wire a name you can recognise later: its colour, or a mark with a pen if two wires look the same. Use these names in your table.
3. Put the three plugs back.

### Check 1. The white 5 V socket is separate from the mains

Find the white connector with 2 pins **just above the red connector of the button**. It must be empty.

`P1` is another white connector with 2 pins, at the top of the board. **It is the mains inlet. Never connect anything to it.**

Measure the resistance between each pin of the 5 V socket and each of these points:

- both pins of the mains plug
- the minus of the main capacitor
- the 3 pins of the speed knob connector

**Good:** more than 1 MΩ everywhere.

### Check 2. Decide where the 5 V comes from

- If one value of check 1 is lower, or if the socket is already used, do not use this socket. Power the link board with an isolated 5 V supply instead, such as a phone charger from a known brand. Never use a computer.
- If all values are good, you can go on with this socket.

More than 1 MΩ shows that there is no direct link. It does not prove that the socket is safely isolated from the mains. If you have any doubt, use the isolated 5 V supply. Nothing else changes in the project.

### Check 3. The red button is a simple contact

Measure the resistance between the two pins of the red button.

**Good:** a contact when you press, nothing when you release.

### Check 4. The Hall sensor shares the ground of the speed knob

You do not know yet which pin of the speed knob is the ground. Check 6 tells you.

1. Measure the resistance between each of the 3 pins of the speed knob connector and each of the 5 pins of the Hall connector.
2. Write down every pair that gives almost 0 Ω.

**Good:** at least one pair gives almost 0 Ω. If there is none, stop. The link board needs this shared ground to read the rotation.

## Part B. Plug in, look only

> [!CAUTION]
> The grinder is now open and live. For each measurement, follow this order:
>
> 1. Plug out, 10 minutes of waiting, capacitor below 10 V.
> 2. Clip the insulated probes on.
> 3. Take your hands away, and then put the plug in.
> 4. Read the value. Touch nothing, do not press the button and do not turn the motor.
> 5. Pull the plug out and wait 10 minutes before you move a probe.

### Check 5. The socket gives 5 V, and enough current

Skip this check if you chose the isolated 5 V supply.

1. Measure the voltage of the socket. Write down which pin is plus.
2. With the plug out, clip the 10 Ω 5 W resistor across the two pins. Measure again.

**Good:** 4.75 to 5.25 V alone, and still more than 4.75 V with the resistor. If the voltage falls lower, use the isolated 5 V supply.

### Check 6. The voltages of the button, the speed knob and the Hall sensor

| Measure | Write down | Good |
|---|---|---|
| Red button, released | which wire is plus | below 30 V |
| Speed knob | plus, ground and wiper | 3 to 15 V between plus and ground |
| Hall connector | supply pin and its voltage | one pin gives a steady voltage |

To name the 3 wires of the speed knob, measure between them, two at a time. Turn the knob with the plug out, and then measure again.

- The **wiper** is the wire whose voltage changes when the knob moves.
- Between the two other wires the voltage stays the same. The meter shows which one is **plus**. The other is the **ground**.

**The wiper must be the contact in the middle of the plug.** If it is not, stop. The link board does not fit your grinder.

Then measure the wiper from the ground in three positions, with the plug out each time you turn the knob:

1. slowest stop
2. middle
3. fastest stop

**Good:** half of the plus voltage lies between the slowest and the fastest values. With 5 V, for example, 2.5 V must lie between them. The screen starts its search there. If it does not, stop.

Go back to your pairs of check 4. The Hall wire that forms a pair with this ground is the **Hall ground**. If there is none, stop. Measure the Hall supply from the Hall ground.

## Part C. Plug out again, capacitors empty

### Check 7. Find a Hall wire that gives pulses

> [!WARNING]
> Remove the Hall plug from the motherboard first. Never send this voltage into the motherboard.

1. Connect the isolated supply to the sensor side only, on the supply pin and the ground pin found in check 6. Set it to the voltage of check 6.
2. Put the 10 kΩ resistor between the wire you test and the plus.
3. Measure the voltage between that wire and the ground.
4. Turn the motor slowly by hand.
5. Try the three remaining wires one after the other. Write down one that works.

**Good:** the voltage goes back and forth between 0 V and the plus.

## Your results

Copy this table and fill it in. You need it for the wiring.

| Check | My value |
|---|---|
| Wire names of the three plugs, left to right | |
| 1. Lowest resistance of the 5 V socket | |
| 2. 5 V from the socket or from an isolated supply | |
| 3. Red button: pressed, released | |
| 4. Pairs at almost 0 Ω | |
| 5. Voltage alone, voltage with 10 Ω, plus pin | |
| 6. Red button: plus wire and voltage | |
| 6. Speed knob: plus wire, wiper, ground wire | |
| 6. Speed knob: voltage between plus and ground | |
| 6. Wiper voltage: slowest, middle, fastest | |
| 6. Hall ground wire, supply wire and voltage | |
| 7. Hall signal wire | |

All seven good, or only the 5 V socket failed? The mod can work in your grinder. The files of the link board are not in this repository. [Where every wire goes](wiring.md) shows where it sits. If anything else failed, stop and [open an issue](https://github.com/Saa-my/grind-away/issues) with your table and a photo of your motherboard.
