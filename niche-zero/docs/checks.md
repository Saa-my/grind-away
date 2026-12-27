# Checks before you connect anything

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

Nobody has measured a real Niche Zero for this project. Do these checks in order and write your results in [the table](#your-results). **One bad answer means stop.** Do not guess and do not go on.

You need a ruler or a caliper, the printed gauges, a multimeter and a small lamp with a plug. You never open the grinder.

## Part A. The grinder, plug out

1. **Read the label under the grinder.** This project is for 220 to 240 V only.
   **Good:** 220 to 240 V. If the label says 110 or 120 V, stop. The smart plug of this project does not fit your mains.
2. **Try the badge gauge.** See [Screen, files to order](../hardware/screen/README.md).
   **Good:** the same edge all around, and the logo is flat or nearly flat.
3. **Measure from the wooden platform to the lowest point of the spout.** The model says 98 mm.
   **Good:** 95 mm or more. Then try the height gauge with your own cup.
4. **Look at how the wooden platform is held.** Nobody has checked it.
   **Good:** it comes off without force and can go back.
5. **Look at how the lid and its hinge are held.** Then lay the ring gauge on the top edge.
   **Good:** the gauge lies flat and its tab covers the small pin.
6. **Try the portafilter gauge** with your portafilter.
   **Good:** both ears rest on it.

## Part B. The scale board, away from the grinder

Do this part after step 6 of the [scale dock](guide-dock.md), when the wires are connected.

1. With everything unplugged, look at the wires on the scale board.
   **Good:** each wire holds when you pull gently, and no bare wire touches another.
2. Connect the board to the screen, and then give the screen its power. Press lightly on the weighing plate.
   **Good:** the weight on the screen changes. If something gets hot or the screen stays black, unplug the charger of the screen at once.

## Part C. The smart plug, without the grinder

Set the plug up first, with [First start, steps 1 to 3](first-start.md). Then plug a small lamp into it.

1. Press the button of the plug. The lamp goes on. Wait.
   **Good:** the lamp goes off by itself within 60 seconds.
2. Press the knob of the screen. The lamp goes on.
   **Good, with a lamp below 20 W:** after about 4 seconds the lamp goes off and the screen shows `No power: toggle on?`.
   **Good, with a stronger lamp:** the program treats it as a motor. The screen shows `No scale: press to stop`, because the scale is not calibrated yet. Press the knob, and the lamp goes off.
3. Start the lamp with the button of the plug and pull the USB charger of the screen out.
   **Good:** the lamp still goes off after 60 seconds. Only the timer of the plug can cut the lamp here, because the screen has no power.
   Then connect the charger again, and wait until `No plug` is gone.
4. Pull the plug out of the wall while the lamp is on, and put it back.
   **Good:** the lamp stays off.

## Part D. The grinder on the smart plug, no beans

Keep the original lid on. Keep a hand near the toggle. **The screen must be on, without `No plug`.** Check 5 needs it.

1. Open `http://192.168.33.1` with a phone joined to the Wi-Fi of the plug. This page shows the watts.
2. Toggle **on**, lid **open**, press the button of the plug. Write the watts down. This is the power at rest.
   **Good:** below 10 W.
3. Lid **closed**, press the button of the plug. Write the watts down when the motor runs steadily.
   **Good:** above 40 W. The program says "the motor runs" above 20 W. If your two numbers are not clearly on each side, change `SEUIL_W` in `firmware/screen/include/plug.h` to the middle.
4. Start and stop the motor 10 times with the button of the plug.
   **Good:** it stops every time, and the plug is not hot to the touch.
5. While the motor runs, move the toggle to off. Wait 5 seconds and move it back to on.
   **Good:** the motor stays off.

## Part E. Starting with beans in the burrs

With the hopper, beans can already be in the burrs when the motor starts. The original use is to put the beans in one dose at a time. Nobody has tried the difference.

1. Put 5 g of beans in with the plug off. Close the lid. Start.
   **Good:** the motor starts at once. If it hums or does not turn, move the toggle to off right away and pull the plug out.
2. Do the same with 20 g.
   **Good:** the same. If not, close the gate before each stop and let the burrs run empty.

## Your results

| Check | Good | Your result |
|---|---|---|
| A1 voltage | 220 to 240 V | |
| A2 badge gauge | covers it evenly | |
| A3 platform to spout | 95 mm or more | |
| A4 platform | comes off | |
| A5 ring gauge and pin | flat, pin covered | |
| A6 portafilter | both ears rest | |
| B1 5V to 0V | more than 1 kΩ | |
| B2 load cell | its own value | |
| B3 E+ to E- | 2.9 to 3.1 V | |
| C1 to C4 lamp | goes off by itself | |
| D2 watts at rest | below 10 W | |
| D3 watts running | above 40 W | |
| D4 ten starts | stops each time, not hot | |
| D5 toggle | motor stays off | |
| E1, E2 start with beans | starts at once | |

Please share your results in an [issue](https://github.com/Saa-my/grind-away/issues). They help everybody.
