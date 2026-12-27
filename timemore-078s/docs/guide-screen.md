<!-- Written by tools/guides.py from tools/steps.py. Edit steps.py, not this page. -->
# Screen and knob, assembly guide

The screen sits in a nose glued to the front of the grinder. One knob does everything. Steps 1 to 3 happen on a table, before you glue anything.

<img src="img/screen-close.jpg" width="720" alt="3D render of the screen and knob on the grinder">

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and a motor driven outside its original speed range can burn. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Print this guide (PDF)](pdf/guide-screen.pdf) · [Files to print and order](../hardware/screen/README.md) · [Back to the start](../README.md)

## Before you start

- Print the gauge first (part 0) and try it against the front of your grinder. See [Parts and prices](parts.md).
- This guide builds the screen. It does not connect it to the grinder. That comes later, after [the seven checks](checks.md).
- Never connect the screen to a computer while the grinder is plugged in. Never power it from USB and the link board at the same time.

## What you need

<img src="img/steps/screen-parts.png" width="860" alt="Every part and screw of this guide. The list below names them.">

Parts: **1** nose, **2** cover, **3** mounting plate, **4** smoked glass, **5** aluminium knob, **A** Waveshare 1.91″ screen, **B** Grayhill encoder, **C** encoder nut, **D** 3M VHB tape, 1 mm, **E** 2 feet, Ø10 × 3 mm.

| Quantity | Screw or small part | Remark |
|---:|---|---|
| 4 | M2 screw | measure the length on your screen |
| 4 | 2.5×6 self-tapping screw | no longer than 6 mm |
| 4 | 2.5×8 self-tapping screw | countersunk |
| 3 | 10 kΩ resistor |  |

Tools: small screwdriver, soldering iron, glue, black film, USB-C cable.

## Step 1. Solder the knob to the screen

<img src="img/cable-knob.png" width="860" alt="Step 1. Solder the knob to the screen">

> [!WARNING]
> The resistors go to 3V3, never to 5 V. 5 V would damage the screen.

**You need** 2 of the 3 10 kΩ resistors.

1. Solder the 6 wires of encoder B to screen A as drawn.
2. Solder one 10 kΩ resistor between GPIO10 and 3V3.
3. Solder one 10 kΩ resistor between GPIO11 and 3V3.

**You should see:** 6 wires are soldered and none of them touches its neighbour.

## Step 2. Solder the cables that leave the nose

<img src="img/screen-pins.png" width="860" alt="Step 2. Solder the cables that leave the nose">

<img src="img/cable-scale.png" width="860" alt="Step 2. Solder the cables that leave the nose">

> [!WARNING]
> The scale runs on 3V3, never on 5 V. Solder nothing at the other end yet, because each cable must first pass through the hole in the cover.

**You need** the third 10 kΩ resistor.

1. Solder the 6 wires of the link board cable to screen A.
2. Solder the last 10 kΩ resistor between GPIO15 and 3V3.
3. If you build the dock, solder its 4 wires too.
4. Put a label on each free end.

**You should see:** every free wire has a label with its name.

## Step 3. Test everything on the table

<img src="img/steps/usb.png" width="560" alt="Step 3. Test everything on the table">

> [!WARNING]
> Do this now. The USB socket is hidden once the nose is closed.

1. Connect the screen to a computer by USB. Nothing else may power it.
2. Load the program. The command is in [First start](first-start.md).
3. Turn the knob, and then press it.
4. Unplug the USB cable.

**You should see:** the picture is the right way up, the number changes, and a press gets an answer.

## Step 4. Glue the glass

<img src="img/steps/screen-04.jpg" width="560" alt="Step 4. Glue the glass">

1. Try glass 4 dry in nose 1.
2. Stick the black film behind the glass, except in front of the picture.
3. Glue the glass with very little glue. Let it harden.

**You should see:** the glass is level with the nose and its round hole is on the right.

## Step 5. Fix the screen on the plate

<img src="img/steps/screen-05.jpg" width="560" alt="Step 5. Fix the screen on the plate">

**You need** 4 M2 screws.

1. Lay screen A flat on plate 3.
2. Put the 4 M2 screws in from behind, without force.

**You should see:** the screen lies flat and does not move.

## Step 6. Fix the encoder

<img src="img/steps/screen-06.jpg" width="560" alt="Step 6. Fix the encoder">

1. Pass the shaft of encoder B through plate 3 from behind.
2. Line up its small tab with the notch of the hole.
3. Tighten nut C from the front.

**You should see:** the body of the encoder stays still when you turn its shaft.

## Step 7. Put the plate in the nose

<img src="img/steps/screen-07.jpg" width="560" alt="Step 7. Put the plate in the nose">

> [!WARNING]
> Do not use longer screws. They would touch the glass.

**You need** 4 2.5×6 screws.

1. Bring the assembly in from the back of nose 1, with the screen towards the glass.
2. Put the 4 screws in by hand.

**You should see:** the picture is centred in the glass.

## Step 8. Glue the knob

<img src="img/steps/screen-08.jpg" width="560" alt="Step 8. Glue the knob">

1. Try knob 5 on the shaft without glue.
2. Glue it and leave at least 0.65 mm between the knob and the glass.

**You should see:** once the glue is hard, the knob turns, clicks when pressed and comes back up by itself.

## Step 9. Glue the feet

<img src="img/steps/screen-09.jpg" width="560" alt="Step 9. Glue the feet">

1. Turn cover 2 upside down.
2. Glue the 2 feet E near the front, one on each side.

**You should see:** the 4 screw holes stay free.

## Step 10. Glue the cover to the grinder

<img src="img/steps/screen-10.jpg" width="560" alt="Step 10. Glue the cover to the grinder">

> [!WARNING]
> Unplug the grinder.

1. Hold cover 2 in place and hook the nose on it to find the right position. Take both away.
2. Clean the front of the grinder base with alcohol.
3. Stick tape D on the cover, and then press the cover hard against the base.
4. Wait for the time printed on the tape pack.

**You should see:** the cover is straight and its feet touch the table.

## Step 11. Hook the nose on

<img src="img/steps/screen-11.jpg" width="560" alt="Step 11. Hook the nose on">

1. Pass the free ends of the cables down through the hole in the cover. Fit the plug of the link board cable only after this.
2. Slide the nose over the cover, 2 mm too high (arrow 1).
3. Let it drop onto its hooks (arrow 2).

**You should see:** there is no gap at the top between the nose and the grinder.

## Step 12. Screw the nose from below

<img src="img/steps/screen-12.jpg" width="560" alt="Step 12. Screw the nose from below">

> [!WARNING]
> Ask someone to hold the grinder while you work under it.

**You need** 4 2.5×8 countersunk screws.

1. Keep the feet of the grinder on the table. Let only the nose stick out over the edge.
2. Put the 4 screws in from below, by hand.

**You should see:** the nose no longer moves.

## After the last step

- The USB socket is now hidden. From here the screen gets its power through [the link board](how-it-works.md#the-link-board). Next, build the scale dock.
