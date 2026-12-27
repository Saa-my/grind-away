<!-- Written by tools/guides.py from tools/steps.py. Edit steps.py, not this page. -->
# Scale dock, assembly guide

The dock holds a cup or a portafilter under the spout and weighs it while the grinder runs. It clamps on the column, so the grinder needs no drilling for it.

<img src="img/side.jpg" width="720" alt="3D render of the scale dock on the grinder">

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and a motor driven outside its original speed range can burn. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Print this guide (PDF)](pdf/guide-dock.pdf) · [Files to print and order](../hardware/dock/README.md) · [Back to the start](../README.md)

## Before you start

- Print the gauge first (part 0) and try it against the column. See [Parts and prices](parts.md).
- You need at least 2.5 mm between the rim of your cup and the spout. With less, do not build the dock.
- Measure bar A. Its holes are 5 and 20 mm from each end, M5 on the cable side and M4 on the other side. Its section is 12.7 mm. With another bar, do not build the dock.

## What you need

<img src="img/steps/dock-parts.png" width="860" alt="Every part and screw of this guide. The list below names them.">

Parts: **1** housing (fixed), **2** circuit cover, **3** carrier (weighed), **4** upright, **5** fork, **6** plate, 49, 54 or 58 mm, **7** steel tray, **10** pad (you need 2), **A** 5 kg weighing bar.

| Quantity | Screw or small part | Remark |
|---:|---|---|
| 2 | M5×25 screw |  |
| 2 | M4×25 screw |  |
| 2 | M5×20 screw | countersunk |
| 2 | M5×16 screw |  |
| 2 | M5×6 grub screw |  |
| 4 | M4×10 grub screw | nylon tip |
| 1 | M4×10 thumb screw | pointed tip |
| 4 | M3×8 screw |  |
| 2 | M3×6 screw |  |
| 6 | M3 brass insert | 3 mm long |
| 5 | M4 brass insert | 4 mm long |
| 8 | M5 brass insert | 5.8 mm long |
| 1 | HX711 scale module |  |

Tools: hex keys, with a 4 mm ball-end key, epoxy glue, soldering iron, foam tape, 0.3 mm feeler gauge, a known mass between 20 and 500 g.

## Step 1. Learn how to glue an insert

<img src="img/steps/insert.png" width="560" alt="Step 1. Learn how to glue an insert">

> [!WARNING]
> Never use a hot iron. The resin can crack. Never let glue enter the thread.

1. Try the insert dry. It must slide in without force.
2. Put a little epoxy around the insert.
3. Push it in until it is level with the surface.
4. Let the glue harden for the time printed on the pack before you put a screw in.

**You should see:** the insert is level and straight.

<sub>You do this in several of the next steps. The drawing shows a cut through the part.</sub>

## Step 2. Housing, inserts for the cover

<img src="img/steps/dock-02.jpg" width="560" alt="Step 2. Housing, inserts for the cover">

**You need** 4 M3 inserts.

1. Glue 4 M3 inserts around the circuit pocket of housing 1.

**You should see:** 4 inserts are level.

## Step 3. Housing, inserts for the clamp

<img src="img/steps/dock-03.jpg" width="560" alt="Step 3. Housing, inserts for the clamp">

**You need** 2 M5 inserts.

1. Turn housing 1 to its other side.
2. Glue 2 M5 inserts in the small arm.

**You should see:** nothing sticks out inside the arm.

## Step 4. Carrier, 6 inserts

<img src="img/steps/dock-04.jpg" width="560" alt="Step 4. Carrier, 6 inserts">

> [!WARNING]
> No insert may stick out behind the front face. It would touch the housing and make the weight wrong.

**You need** 4 M4 inserts and 2 M3 inserts.

1. Turn carrier 3 upside down.
2. Glue 4 M4 inserts underneath, one per corner.
3. Glue 2 M3 inserts in the front face.

**You should see:** 6 inserts are level.

## Step 5. Upright, 6 inserts

<img src="img/steps/dock-05.jpg" width="560" alt="Step 5. Upright, 6 inserts">

**You need** 6 M5 inserts.

1. Glue 2 M5 inserts in the underside of upright 4.
2. Glue 4 M5 inserts in its front face.

**You should see:** 6 inserts are level.

## Step 6. Fork, 1 insert and a load test

<img src="img/steps/dock-06.jpg" width="560" alt="Step 6. Fork, 1 insert and a load test">

> [!WARNING]
> If you see a crack, do not use the fork.

**You need** 1 M4 insert.

1. Glue 1 M4 insert in the side of fork 5. Let it harden.
2. Hold the fork by its back, above a table.
3. Put about 2 kg on it for one minute.

**You should see:** there is no crack.

## Step 7. Lay the bar in the housing

<img src="img/steps/dock-07.jpg" width="560" alt="Step 7. Lay the bar in the housing">

1. Lay bar A in housing 1.
2. Put the cable end on the side of the small arm.

**You should see:** the bar rests on one end only. The other end stays in the air.

## Step 8. Screw the bar

<img src="img/steps/dock-08.jpg" width="560" alt="Step 8. Screw the bar">

**You need** 2 M5×25 screws.

1. Hold the bar and turn the assembly upside down.
2. Put the 2 M5×25 screws in from below.

**You should see:** the other end of the bar is still in the air.

## Step 9. Route the cable of the bar

<img src="img/steps/dock-09.jpg" width="560" alt="Step 9. Route the cable of the bar">

1. Bring the cable down behind the bar.
2. Lay it in the groove under the bar, up to the circuit pocket.

**You should see:** the cable does not touch the underside of the bar.

<sub>The red line is the path of the cable. Bar A is hidden.</sub>

## Step 10. Solder the scale module

<img src="img/cable-bar.png" width="860" alt="Step 10. Solder the scale module">

<img src="img/cable-scale.png" width="860" alt="Step 10. Solder the scale module">

> [!WARNING]
> VCC goes to the 3V3 pin of the screen, never to 5 V. 5 V would damage the screen.

1. Solder the 4 wires of the bar to the module.
2. Solder the 4 wires that come from the screen. They already pass through the hole in the cover of the nose.
3. Follow the letters printed on your module. Their order can differ from the drawing.

**You should see:** 8 wires are soldered to the right letters.

## Step 11. Stick the module in its pocket

<img src="img/steps/dock-11.jpg" width="560" alt="Step 11. Stick the module in its pocket">

**You need** 1 HX711 module.

1. Put foam tape on the 4 posts of the pocket.
2. Press the module onto the tape.

**You should see:** the module holds and no wire is trapped under it.

<sub>The module in the picture is an illustration.</sub>

## Step 12. Close the circuit pocket

<img src="img/steps/dock-12.jpg" width="560" alt="Step 12. Close the circuit pocket">

**You need** 4 M3×8 screws.

1. Take the cable out through the notch at the bottom.
2. Put cover 2 on.
3. Put the 4 M3×8 screws in.

**You should see:** the cable is not pinched.

## Step 13. Fix the upright on the carrier

<img src="img/steps/dock-13.jpg" width="560" alt="Step 13. Fix the upright on the carrier">

> [!WARNING]
> Do this now. The screws are out of reach once the carrier is on the grinder.

**You need** 2 M5×20 countersunk screws.

1. Put the upside-down carrier 3 on the upside-down upright 4.
2. Put the 2 M5×20 screws in from below.

**You should see:** the screw heads do not stick out.

## Step 14. Glue the 2 pads

<img src="img/steps/dock-14.jpg" width="560" alt="Step 14. Glue the 2 pads">

1. Glue one pad 10 on the inside of each arm.
2. One of them sits on the side of the clamp screws.

**You should see:** the 2 pads face each other.

## Step 15. Slide the housing onto the grinder

<img src="img/steps/dock-15.jpg" width="560" alt="Step 15. Slide the housing onto the grinder">

> [!WARNING]
> Unplug the grinder. Do not fit the carrier yet, because the upright would hit the spout.

1. Put housing 1 on the base, in front of the column.
2. Push it back to the column.

**You should see:** the two arms surround the column.

## Step 16. Clamp the column

<img src="img/steps/dock-16.jpg" width="560" alt="Step 16. Clamp the column">

> [!WARNING]
> Too much force breaks the resin arm.

**You need** 2 M5×6 grub screws.

1. Tighten the 2 screws in turn, a little at a time.
2. Stop as soon as you can no longer move the housing by hand.

**You should see:** the housing does not slide and does not tilt.

## Step 17. Bring the carrier in from the side

<img src="img/steps/dock-17.jpg" width="560" alt="Step 17. Bring the carrier in from the side">

> [!WARNING]
> Never come from the front. The spout blocks the way.

1. Hold carrier 3 and its upright 4 beside the grinder, 12 mm too high.
2. Slide them in behind the spout (arrow 1).
3. Push them 15 mm towards the column (arrow 2).
4. Lower them 12 mm onto the free end of the bar.

**You should see:** the carrier rests on the bar and does not touch the housing.

## Step 18. Screw the carrier to the bar

<img src="img/steps/dock-18.jpg" width="560" alt="Step 18. Screw the carrier to the bar">

**You need** 2 M4×25 screws.

1. Put the 2 M4×25 screws in from above.
2. Tighten them with the short side of the hex key. A long screwdriver could bend the bar.

**You should see:** the carrier does not touch the housing.

<sub>The grinder is hidden to show the parts.</sub>

## Step 19. Fix the tray

<img src="img/steps/dock-19.jpg" width="560" alt="Step 19. Fix the tray">

**You need** 2 M3×6 screws.

1. Hold tray 7 against the front of carrier 3.
2. Put the 2 M3×6 screws in.

**You should see:** the tray is level.

<sub>The grinder is hidden to show the parts.</sub>

## Step 20. Set the 4 stops

<img src="img/steps/dock-20.jpg" width="560" alt="Step 20. Set the 4 stops">

**You need** 4 M4×10 grub screws with a nylon tip.

1. Leave the scale empty.
2. Screw each stop in from above.
3. Leave a gap of 0.3 mm under the screw. Check it with the feeler gauge.

**You should see:** no stop touches the housing when the scale is empty.

<sub>The stops protect the bar if someone presses too hard. The grinder is hidden to show the parts.</sub>

## Step 21. Bring the fork in from the side

<img src="img/steps/dock-21.jpg" width="560" alt="Step 21. Bring the fork in from the side">

> [!WARNING]
> Never come from the front. The back of the fork would hit the spout.

1. Hold fork 5 beside the grinder with its opening towards the front.
2. Slide it under the spout up to upright 4.
3. Hold it against the upright.

**You should see:** the slots of the fork line up with the holes of the upright.

## Step 22. Screw the fork

<img src="img/steps/fork.png" width="560" alt="Step 22. Screw the fork">

> [!WARNING]
> Use the two lower holes. The upper ones put the fork higher, but the key barely fits there.

**You need** 2 M5×16 screws.

1. Pass the 2 M5×16 screws under the spout at an angle. Start them by hand.
2. Set the height and level the fork.
3. Tighten with the ball-end key at an angle.

**You should see:** the fork is level and no longer moves.

## Step 23. Slide the plate in

<img src="img/steps/dock-23.jpg" width="560" alt="Step 23. Slide the plate in">

**You need** 1 M4×10 thumb screw.

1. Choose plate 6 for your portafilter, 49, 54 or 58 mm.
2. Slide it into the fork.
3. Tighten the thumb screw by hand.

**You should see:** the portafilter goes in from the front without touching the spout.

<sub>The grinder is hidden to show the parts.</sub>

## Step 24. Check and calibrate the scale

<img src="img/steps/dock-24.jpg" width="560" alt="Step 24. Check and calibrate the scale">

> [!WARNING]
> First push the dock forward by hand. If the grinder tips, do not put a portafilter on it.

1. Slide a sheet of paper under the tray, empty and then loaded.
2. Leave the grinder unplugged. Power the screen through the link board on the table, as in [First start](first-start.md). Hold the knob for 2 seconds to open the menu.
3. Choose `Calibrate scale` and follow the screen with a known mass.
4. Do it for the tray and then for the fork.

**You should see:** the paper slides freely, and the screen shows the weight of your mass.

## After the last step

- Put 500 g at most on the tray.
- Do not tamp coffee on the fork. Do not lift the grinder by the dock.
- Check the clamp on the column again after a few days.
