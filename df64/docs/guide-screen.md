<!-- Written by tools/guides.py from tools/steps.py. Edit steps.py, not this page. -->
# Screen and knob, assembly guide

A round screen sits on the coffee chute, in a smooth shell. Its outer ring turns and its front is a push button. One hidden screw clamps the shell on the chute. You do not drill or open the grinder.

<img src="img/screen-close.jpg" width="720" alt="3D render of the screen and knob on the grinder">

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.
>
> Never use a metal part or a longer screw on the chute. The ionizer of the grinder is behind this wall, and nobody has checked where its live parts are.

[Print this guide (PDF)](pdf/guide-screen.pdf) · [Files to print and order](../hardware/screen/README.md) · [Back to the start](../README.md)

## Before you start

- Print the chute gauge and the screen gauge first (parts 0). See [Parts and prices](parts.md).
- Do steps 1 to 6 here. Then do steps 1 to 6 of the [scale dock](guide-dock.md). Then come back to step 7.
- Left and right are the sides that you see when you stand in front of the grinder. The original button is on the right.

## What you need

<img src="img/steps/screen-parts.png" width="860" alt="Every part and screw of this guide. The list below names them.">

Parts: **1** shell, **2** clamp pad, **A** M5Stack Dial, **B** 12 V plug, green, **C** grove plug.

| Quantity | Screw or small part | Remark |
|---:|---|---|
| 2 | M3×4 grub screw | no head, for the screen |
| 1 | M3×8 grub screw | no head, for the clamp |
| 2 | M3 brass insert | Ø4.0 × 3 mm |
| 1 | M3 brass insert | Ø4.0 × 4 mm |
| 1 | Grove cable, 50 cm | one end cut off |
| 1 | 12 V pigtail | socket 5.5 × 2.1 mm, 2 bare wires |

Tools: hex key for M3 grub screws, 1.5 mm, epoxy glue, multimeter, small screwdriver, USB-C cable for data and a computer, small adhesive cable clips.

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

## Step 2. Glue the 3 inserts in the shell

<img src="img/steps/screen-02.jpg" width="560" alt="Step 2. Glue the 3 inserts in the shell">

**You need** 2 M3 inserts, 3 mm long and 1 M3 insert, 4 mm long.

1. Glue one 3 mm insert in each of the two small holes under the round housing of shell 1.
2. Glue the 4 mm insert in the boss on the left side of the clamp.

**You should see:** all 3 inserts are level. A grub screw turns by hand in each one.

## Step 3. Put the clamp screw and its pad in

<img src="img/steps/screen-03.jpg" width="560" alt="Step 3. Put the clamp screw and its pad in">

**You need** 1 M3×8 grub screw.

1. Turn the M3×8 grub screw into the boss from the left side.
2. Glue nylon pad 2 on the tip of the screw, from the inside of the clamp.
3. Turn the screw back until the pad touches the boss.

**You should see:** the pad moves in and out with the screw.

## Step 4. Load the program

<img src="img/steps/usb.png" width="560" alt="Step 4. Load the program">

> [!WARNING]
> Do this on a table. The 12 V supply must not be connected. Never connect USB and 12 V at the same time.

1. Follow [First start, steps 1 to 3](first-start.md).
2. Do [part C of the checks](checks.md#part-c-the-smart-plug-without-the-grinder) now. It needs the USB cable.
3. Pull the USB cable out when the screen shows the main page.

**You should see:** the screen shows `No plug` until it finds the smart plug.

## Step 5. Lead the two cables through the shell

<img src="img/steps/screen-05.jpg" width="560" alt="Step 5. Lead the two cables through the shell">

> [!WARNING]
> A wrong + or − can destroy the screen. Do step 1 before anything else. Then the 12 V supply stays out of the wall.

1. Find the + wire of the pigtail with the multimeter, as [the 12 V test](wiring.md#before-you-connect-the-12-v-supply) says. Then pull the supply out of the wall and off the pigtail.
2. Cut one plug off the Grove cable.
3. Put the cut end of the Grove cable into the round housing from the front, and pull it out through the small hole at the lower left. Its plug stays inside.
4. Put the two bare wires of the 12 V pigtail into the same small hole from outside, and pull them out at the front. Its socket stays outside.
5. Put the 12 V wires in green plug B as [the wiring page](wiring.md) shows, and tighten its two screws.
6. Push plug B and Grove plug C into the screen.

**You should see:** the Grove plug sits in the red port. The 12 V + wire is on the + mark of the screen.

<sub>The size of the Grove plug is assumed. Try yours in the shell first.</sub>

## Step 6. Push the screen into the shell

<img src="img/steps/screen-06.jpg" width="560" alt="Step 6. Push the screen into the shell">

**You need** 2 M3×4 grub screws.

1. The ring nut of the screen is not used. Keep it.
2. Pull the cables gently from outside while you push screen A in.
3. Tighten the two M3×4 grub screws from below, a little at a time. Stop when the screen does not move.

**You should see:** the outer ring still turns freely.

<sub>Go to the [scale dock](guide-dock.md) now and do its steps 1 to 6.</sub>

## Step 7. Clamp the shell on the chute

<img src="img/steps/screen-07.jpg" width="560" alt="Step 7. Clamp the shell on the chute">

> [!WARNING]
> Unplug the grinder. Turn the clamp screw gently. Nobody knows how much force the chute can take.

1. Turn the clamp screw back until pad 2 does not stick out.
2. Slide shell 1 on the chute from the front, until its back touches the grinder.
3. Turn the clamp screw until the shell does not move under your hand. Stop there.

**You should see:** the shell is level. The adjustment ring turns without touching it.

<sub>Turn the adjustment ring from end to end and look at the gap above the shell. It is 4 mm on the drawing.</sub>

## Step 8. Lead the cables down

<img src="img/steps/screen-08.jpg" width="560" alt="Step 8. Lead the cables down">

1. Lead both cables down the left side of the body.
2. Fix them with small adhesive clips. Keep them away from the spout.
3. Lead the Grove cable to the rear left corner of the dock.
4. Lead the 12 V cable along the base, then to the wall.

**You should see:** nothing hangs in front of the spout.

<sub>The red line shows one possible way.</sub>

## After the last step

- Go on with [the dock, step 7](guide-dock.md#step-7-remove-the-original-fork-and-cup).
- To load a new program later, pull the 12 V supply out first. The USB port is behind the window at the bottom of the shell.
- Keep the printed parts out of the dishwasher and out of full sun. The clear resin bends at about 53 °C and the white one at about 59 °C.
