<!-- Written by tools/guides.py from tools/steps.py. Edit steps.py, not this page. -->
# Scale dock, assembly guide

The dock sits on the base, in front of the body. It takes the place of the original fork. It weighs the cup, or the portafilter on two arms that you set to your height. A spring clip holds the portafilter.

<img src="img/dock-close.jpg" width="720" alt="3D render of the scale dock on the grinder">

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Print this guide (PDF)](pdf/guide-dock.pdf) · [Files to print and order](../hardware/dock/README.md) · [Back to the start](../README.md)

## Before you start

- Print the three gauges first (parts 0) and try them. See [Parts and prices](parts.md).
- Do steps 1 to 6 of the [screen](guide-screen.md) first. The Grove cable comes out of its shell.
- Check your load cell: 80 × 12.7 × 12.7 mm, holes 5 and 20 mm from each end, M5 on the fixed side, M4 on the other side.
- Never pull on the load cell or press on its middle. It bends for good above its limit.
- Left and right are the sides that you see when you stand in front of the grinder. The original button is on the right.

## What you need

<img src="img/steps/dock-parts.png" width="860" alt="Every part and screw of this guide. The list below names them.">

Parts: **1** base cover, **2** weighing plate, **3** 2 arms, left and right, **4** 2 clips, left and right, **A** load cell, 5 kg, **B** scale board, **C** 2 steel rods, 8 × 140, **D** 2 springs, 10 mm wide, **E** 2 shaft collars, 8 mm.

| Quantity | Screw or small part | Remark |
|---:|---|---|
| 2 | M5×12 screw | countersunk, base side |
| 2 | M4×12 screw | countersunk, plate side |
| 2 | M4×10 thumb screw | knurled head |
| 2 | M4 brass insert | Ø6.3 × 8.1 mm |
| 2 | 2.5×5 screw | self-tapping |
| 1 | Tape, 0.2 mm | double-sided |

Tools: hex keys, screwdriver, epoxy glue, soldering iron and solder, wire stripper, isopropyl alcohol and a cloth.

## Step 1. Learn how to glue an insert

<img src="img/steps/insert.png" width="560" alt="Step 1. Learn how to glue an insert">

> [!WARNING]
> Never use a hot iron. The resin can crack. Never let glue enter the thread.

1. Try the insert dry. It must slide in without force.
2. Put a little epoxy around the insert.
3. Push it in until it is level with the surface.
4. Let the glue harden for the time printed on the pack before you put a screw in.

**You should see:** the insert is level and straight.

<sub>The drawing shows a cut through the part.</sub>

## Step 2. Put the inserts in the arms

<img src="img/steps/dock-02.jpg" width="560" alt="Step 2. Put the inserts in the arms">

**You need** 2 M4 inserts.

1. Glue one insert in the front hole of each arm 3.

**You should see:** the thumb screw goes in by hand.

## Step 3. Fix the load cell on the base cover

<img src="img/steps/dock-03.jpg" width="560" alt="Step 3. Fix the load cell on the base cover">

**You need** 2 M5×12 screws.

1. Lay load cell A across base cover 1, with its M5 end on the left.
2. The arrow printed on the end of the cell points down when the dock stands on the table.
3. Put the 2 screws in from below.

**You should see:** only the left end touches the cover. The right end is free. The screw heads do not stick out.

## Step 4. Connect the wires to the scale board

> [!WARNING]
> Do this away from the grinder. Nothing may be powered.

1. Lead the cut end of the Grove cable over the rear left edge of base cover 1.
2. Connect the 4 wires of the Grove cable and the 4 wires of the load cell to the scale board, as on [the wiring page](wiring.md).

**You should see:** every wire holds, and no bare wire touches another.

<sub>The files of the scale board are not in this repository.</sub>

## Step 5. Fix the scale board

**You need** 2 self-tapping 2.5×5 screws.

1. Lay board B on its two posts.
2. Put the 2 screws in gently.
3. Lay the wires flat. They must not touch the free end of the cell.

**You should see:** the board is flat and no wire can rub on the cell.

## Step 6. Glue the rods in the plate

<img src="img/steps/dock-06.jpg" width="560" alt="Step 6. Glue the rods in the plate">

1. Sand the last 15 mm of each rod C.
2. Put epoxy in the two sleeves of weighing plate 2.
3. Push the rods in until they stop.
4. Slide both arms 3 on while the glue is wet, to keep the rods parallel. Take them off before it hardens.

**You should see:** both rods are straight and parallel.

<sub>Go back to the [screen, step 7](guide-screen.md#step-7-clamp-the-shell-on-the-chute) now. Let the dock stand next to the grinder. It must not hang on its cable.</sub>

## Step 7. Remove the original fork and cup

<img src="img/steps/dock-07.jpg" width="560" alt="Step 7. Remove the original fork and cup">

> [!WARNING]
> Unplug the grinder.

1. Take the cup away.
2. Remove the fork and its wedge. Keep them, so that you can put them back.
3. Clean the base with isopropyl alcohol.

**You should see:** the base in front of the body is clean and dry.

<sub>Nobody has checked how the fork is held. If it does not come off without force, stop and open an issue.</sub>

## Step 8. Stick the base cover on

<img src="img/steps/dock-08.jpg" width="560" alt="Step 8. Stick the base cover on">

1. Put the 0.2 mm tape under base cover 1.
2. Slide the cover in from the front until it touches the body.
3. Press it down for 30 seconds. Do not press on the load cell.

**You should see:** the cover is level and does not move.

## Step 9. Fix the weighing plate

<img src="img/steps/dock-09.jpg" width="560" alt="Step 9. Fix the weighing plate">

**You need** 2 M4×12 screws.

1. Lower plate 2 onto the free end of the load cell.
2. Put the 2 screws in from the top.

**You should see:** there is a thin gap all around the plate. It touches nothing but the load cell.

## Step 10. Put the arms on

<img src="img/steps/dock-10.jpg" width="560" alt="Step 10. Put the arms on">

**You need** 2 M4×10 thumb screws.

1. Slide one arm 3 on each rod.
2. Hold your portafilter under the spout and set both arms to the same height.
3. Tighten the thumb screws by hand.

**You should see:** both arms are level.

## Step 11. Add the clips

<img src="img/steps/dock-11.jpg" width="560" alt="Step 11. Add the clips">

1. Slide one clip 4 on each rod, then spring D, then collar E.
2. Push the collar down until the spring is a little pressed.
3. Tighten the collar.

**You should see:** the clip moves up under your finger and comes back down.

## Step 12. Try the portafilter

<img src="img/steps/dock-12.jpg" width="560" alt="Step 12. Try the portafilter">

1. Lift the clips a little and slide the portafilter in.
2. Let the clips press on its two ears.
3. For the original cup, take the collars, springs, clips and arms off. The cup does not fit between the arms.

**You should see:** the portafilter holds alone. There are a few millimetres of air under the spout.

<sub>Drawn with a 58 mm portafilter. Its size comes from shop pages.</sub>

## After the last step

- Go on with [First start, step 4](first-start.md#4-calibrate-the-scale).
- Never tamp on the dock. The load cell would bend.
- Keep the printed parts out of the dishwasher and out of full sun. The clear resin bends at about 53 °C and the white one at about 59 °C.
