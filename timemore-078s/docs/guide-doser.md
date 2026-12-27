<!-- Written by tools/guides.py from tools/steps.py. Edit steps.py, not this page. -->
# Doser hopper, assembly guide

The doser hopper drops the beans slowly with a motor and an auger. It has its own battery and exchanges messages with the screen by radio, so no wire joins it to the grinder.

<img src="img/hopper-close.jpg" width="720" alt="3D render of the doser hopper on the grinder">

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and a motor driven outside its original speed range can burn. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.
>
> Do not order parts 8 to 13 yet. Their material is not final. Buy the motor, the battery and the encoder first and measure them.

[Print this guide (PDF)](pdf/guide-doser.pdf) · [Files to print and order](../hardware/hopper/README.md) · [Back to the start](../README.md)

## Before you start

- Print the gauge first (part 0) and try it on your grinder. See [Parts and prices](parts.md).
- Check the polarity of the battery with a multimeter before you solder it. The board has no protection.
- Never pierce, bend or squeeze the battery. Stay nearby while it charges.

## What you need

<img src="img/steps/doser-parts.png" width="860" alt="Every part and screw of this guide. The list below names them.">

Parts: **1** base (seen from below), **2** lid, **3** lock knob, **7** clear bowl, **8** doser module, **9** auger, **10** front plug, **11** cradle, **12** hatch, **13** doser knob, **A** motor, Adafruit 4641, **B** battery, Adafruit 1578, **C** XIAO ESP32C6 board, **D** DRV8833 motor driver, **E** Bourns PEC11R encoder.

| Quantity | Screw or small part | Remark |
|---:|---|---|
| 2 | M2.5 screw | the original screws of the grinder |
| 4 | M3×8 screw |  |
| 3 | M3×8 screw | countersunk |
| 2 | M3×10 screw |  |
| 1 | M4×25 screw | hex head |
| 4 | M3 brass insert | Ø4.0 × 5 mm |
| 1 | M4 brass insert | Ø6.3 × 8.1 mm |
| 1 | 100 µF capacitor | 10 V or more |
| 2 | 200 kΩ resistor |  |

Tools: screwdriver and hex keys, epoxy glue, soldering iron, multimeter, 4.2 mm drill bit, turned by hand, hot glue, thin double-sided tape.

## Step 1. Wire and test the electronics on the table

<img src="img/doser-wiring.png" width="860" alt="Step 1. Wire and test the electronics on the table">

> [!WARNING]
> Keep the battery off while you load the program. A battery soldered backwards destroys the board, so check + and − with the multimeter.

**You need** 1 capacitor of 100 µF and 2 resistors of 200 kΩ.

1. Solder everything on the table as drawn, except the battery.
2. Load the program by USB. The command is in [First start](first-start.md). Unplug the USB cable.
3. Solder the battery last. Press the knob to start the motor. Do not turn the knob.
4. Count the turns of the motor shaft during 60 seconds. The program aims for 12.
5. After the test, unsolder the battery and then the 5 motor wires.

**You should see:** the shaft makes 12 turns in one minute, and a second press stops it. With another number, read the last section of this guide.

## Step 2. Learn how to glue an insert

<img src="img/steps/insert.png" width="560" alt="Step 2. Learn how to glue an insert">

> [!WARNING]
> Never use a hot iron. The resin can crack. Never let glue enter the thread.

1. Try the insert dry. It must slide in without force.
2. Put a little epoxy around the insert.
3. Push it in until it is level with the surface.
4. Let the glue harden for the time printed on the pack before you put a screw in.

**You should see:** the insert is level and straight.

<sub>You do this in several of the next steps. The drawing shows a cut through the part.</sub>

## Step 3. Put the inserts in the bowl

<img src="img/steps/doser-03.jpg" width="560" alt="Step 3. Put the inserts in the bowl">

**You need** 4 M3 inserts.

1. Turn bowl 7 upside down.
2. Clean the 4 holes by hand with the 4.2 mm drill bit.
3. Glue one M3 insert in each hole.

**You should see:** 4 inserts are level with the flange.

## Step 4. Put the insert in the module

<img src="img/steps/doser-04.jpg" width="560" alt="Step 4. Put the insert in the module">

**You need** 1 M4 insert.

1. If module 8 is nylon, press the M4 insert in with a hot iron.
2. If module 8 is resin, glue it with epoxy. Never heat resin.

**You should see:** an M4 screw goes in by hand.

## Step 5. Put the motor in

<img src="img/steps/doser-05.jpg" width="560" alt="Step 5. Put the motor in">

1. Pass the wires into the channel first, from the front.
2. Push motor A fully in, into the hole of the inner wall.

**You should see:** only the shaft sticks out into the channel.

## Step 6. Put the electronics in

<img src="img/steps/doser-06.jpg" width="560" alt="Step 6. Put the electronics in">

> [!WARNING]
> Check + and − of the battery again before you solder it.

1. Keep the boards outside the module. Solder the 5 motor wires again, and then the battery.
2. Let battery B hang outside without pinching it.
3. Fix encoder E in the wall with its shaft pointing out.
4. Lay board C on its 2 supports with the USB socket facing the rear window. Add a dot of hot glue.
5. Stick driver D down with double-sided tape.

**You should see:** a USB-C cable goes in through the rear window.

## Step 7. Put the cradle in

<img src="img/steps/doser-07.jpg" width="560" alt="Step 7. Put the cradle in">

**You need** 3 M3×8 countersunk screws.

1. Put cradle 11 in with its back first, tilted by about 20°.
2. Lay it flat.
3. Put the 3 countersunk screws in.

**You should see:** the tongue of the cradle holds the motor in place.

## Step 8. Put the auger and the plug in

<img src="img/steps/doser-08.jpg" width="560" alt="Step 8. Put the auger and the plug in">

**You need** 2 M3×10 screws.

1. Put auger 9 in from the front.
2. Turn it until it catches the motor shaft.
3. Put plug 10 on and add the 2 M3×10 screws.

**You should see:** the auger turns without rubbing.

## Step 9. Lay the battery in

<img src="img/steps/doser-09.jpg" width="560" alt="Step 9. Lay the battery in">

> [!WARNING]
> Never force it. A pinched battery can catch fire.

1. Put thin tape under battery B.
2. Tilt it and lay it in cradle 11.

**You should see:** it lies flat and nothing presses on it.

## Step 10. Put the hatch on

<img src="img/steps/doser-10.jpg" width="560" alt="Step 10. Put the hatch on">

1. Tidy the wires without pinching them.
2. Put hatch 12 on. It has no screw, because the bowl holds it.

**You should see:** the hatch is level with the module.

## Step 11. Fix the bowl

<img src="img/steps/doser-11.jpg" width="560" alt="Step 11. Fix the bowl">

**You need** 4 M3×8 screws.

1. Put bowl 7 on module 8.
2. Hold them together. Put the 4 M3×8 screws in from below.
3. Tighten gently, one corner and then the opposite one.

**You should see:** the hatch no longer moves.

## Step 12. Put the doser knob on

<img src="img/steps/doser-12.jpg" width="560" alt="Step 12. Put the doser knob on">

1. Line up the flat of knob 13 with the flat of the shaft.
2. Push it on.

**You should see:** it turns and clicks when pressed.

## Step 13. Fix the base on the grinder

<img src="img/steps/doser-13.jpg" width="560" alt="Step 13. Fix the base on the grinder">

> [!WARNING]
> Unplug the grinder.

**You need** the 2 original M2.5 screws of the grinder.

1. Remove the original hopper. Keep its 2 screws.
2. Put base 1 on the grinder. Its oval plug goes into the recess of the grinder and its tube goes into the bean hole.
3. Put the 2 original screws back. Tighten them gently.

**You should see:** the base lies flat and does not move.

## Step 14. Prepare the lock knob

<img src="img/steps/doser-14.jpg" width="560" alt="Step 14. Prepare the lock knob">

**You need** 1 M4×25 hex head screw.

1. Slide the M4×25 screw through knob 3.
2. Seat its hex head in the recess.
3. If the screw turns inside the knob, add a drop of glue.

**You should see:** the screw turns when you turn the knob.

## Step 15. Set the hopper on the base

<img src="img/steps/doser-15.jpg" width="560" alt="Step 15. Set the hopper on the base">

1. Hold the hopper 5 mm too far back.
2. Lower it onto the base (arrow 1).
3. Push it forward until it stops (arrow 2).

**You should see:** the hopper lies flat and touches its front stop.

## Step 16. Lock the hopper

<img src="img/steps/doser-16.jpg" width="560" alt="Step 16. Lock the hopper">

1. Screw knob 3 into the right side by hand.

**You should see:** the hopper stays in place when you pull it up gently.

## Step 17. Use the doser

<img src="img/steps/doser-17.jpg" width="560" alt="Step 17. Use the doser">

> [!WARNING]
> If the beans move towards the front, swap wires AOUT1 and AOUT2.

1. Put lid 2 on.
2. Start the grinder first and the doser second.
3. Turn knob 13 to change the speed. Press it to start or stop.

**You should see:** the beans drop steadily into the grinder.

## After the last step

- To pair the doser with the screen, follow [First start](first-start.md).
- If step 1 did not give 12 turns, correct the program. In `firmware/doser/src/main.cpp`, find the line `IMPULSIONS_TOUR = 14 * 298`. Multiply its result, 4172, by 12, and divide by the turns you counted. Write that number instead of `14 * 298` and load the program again.
- You do not have to measure how many beans fall per turn. The screen starts from 1.3 g per turn and corrects this value after each dose.
- To clean it, remove plug 10. The auger comes out from the front. If the motor comes with it, push the motor back in.
- Keep water away from module 8. Keep the bowl out of the dishwasher.
