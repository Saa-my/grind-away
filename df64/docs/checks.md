# Checks before you connect anything

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

Nobody has measured a real DF64 Gen 2 for this project. Do these checks in order and write your results in [the table](#your-results). **One bad answer means stop.** Do not guess and do not go on.

You need a ruler or a caliper, the printed gauges, a multimeter, a phone with a camera and a small lamp with a plug. You never open the grinder.

## Part A. The grinder, plug out

1. **Read the label under the grinder.** This project is for 220 to 240 V only.
   **Good:** 220 to 240 V. If the label says 110 or 120 V, stop. The smart plug of this project does not fit your mains.
2. **Press the original button twice.**
   **Good:** it stays in after the first press and comes out after the second. If it does not stay in, stop. This mod cannot work with your grinder.
3. **Take a photo from below, up into the chute.** Look for the points of the ionizer.
   **Good:** the points and their wires are not at the sides of the chute, where the shell clamps. If you see a wire or a metal part there, stop and open an issue with the photo.
4. **Try the chute gauge.** See [Screen, files to order](../hardware/screen/README.md).
   **Good:** it slides on without force and touches the back plate.
5. **Turn the adjustment ring from end to end** and look at its lower edge.
   **Good:** the edge does not come down by more than 2 mm. The drawing leaves 4.4 mm above the shell of the screen.
6. **Remove the original bellows.** Measure from the top edge of the collar straight down to the first part that turns. Use a ruler and not a finger.
   **Good:** the ruler goes down. The parts that turn are below the top edge. Write the number down. If a turning part is level with the edge or above it, stop.
7. **Try the collar gauge.**
   **Good:** it slides on by hand, and the adjustment ring still turns.
8. **Look at how the original fork is held.** Nobody has checked it.
   **Good:** it comes off without force and can go back. Then try the base gauge.
9. **Try the height gauge** with your own cup on top of it.
   **Good:** the cup passes under the spout.
10. **Try the portafilter gauge** with your portafilter.
    **Good:** both ears rest on it.

Put the original bellows back.

## Part B. The scale board, away from the grinder

Do this part after step 6 of the [scale dock](guide-dock.md), when the wires are connected.

1. With everything unplugged, look at the wires on the scale board.
   **Good:** each wire holds when you pull gently, and no bare wire touches another.
2. Connect the board to the screen, and then give the screen its power. Press lightly on the weighing plate.
   **Good:** the weight on the screen changes. If something gets hot or the screen stays black, pull the 12 V supply out of the wall at once.

## Part C. The smart plug, without the grinder

Set the plug up first, with [First start, steps 1 to 3](first-start.md). The screen gets its power by USB. Then plug a small lamp into the smart plug.

1. Press the button of the plug. The lamp goes on. Wait.
   **Good:** the lamp goes off by itself within 60 seconds.
2. Press the knob of the screen. The lamp goes on.
   **Good, with a lamp below 20 W:** after about 4 seconds the lamp goes off and the screen shows `No power: button in?`.
   **Good, with a stronger lamp:** the program treats it as a motor. The screen shows `No scale: press to stop`, because the scale is not calibrated yet. Press the knob, and the lamp goes off.
3. Start the lamp with the button of the plug and pull the USB cable of the screen out.
   **Good:** the lamp still goes off after 60 seconds. Only the timer of the plug can cut the lamp here, because the screen has no power.
   Then connect the USB cable again, and wait until `No plug` is gone.
4. Pull the smart plug out of the wall while the lamp is on, and put it back.
   **Good:** the lamp stays off.

## Part D. The grinder straight on the wall, empty

Do not use the smart plug here. Keep the original bellows on. Leave no beans in the grinder. Keep a hand near the original button.

1. Press the original button and count 60 seconds, then press it again.
   **Good:** the motor runs for the full 60 seconds. If it stops by itself before, write the time down. Your grinder has its own timer, and doses longer than this time will not work.
2. Press the button in. While the motor runs, pull the plug out of the wall. Put it back.
   **Expected:** the motor starts again by itself. **This is how the grinder is made. It shows why you must always press the button out and pull the plug out.** Press the button out now.

## Part E. The grinder on the smart plug, no beans

Keep the original bellows on. Keep a hand near the original button. **The screen must be on, without `No plug`.** Check 4 needs it.

1. Open `http://192.168.33.1` with a phone joined to the Wi-Fi of the plug. This page shows the watts. Leave the original button **out** and press the button of the plug. Write the watts down. This is the power at rest.
   **Good:** below 10 W.
2. Wait until the plug is off. Press the original button **in**. Press the button of the plug. Write the watts down when the motor runs steadily.
   **Good:** above 40 W. The program says "the motor runs" above 20 W. If your two numbers are not clearly on each side, change `SEUIL_W` in `firmware/screen/include/plug.h` to the middle.
3. Start and stop the motor 10 times with the button of the plug. Wait 10 seconds between two starts.
   **Good:** it stops every time, and the plug is not hot to the touch.
4. While the motor runs, press the original button out. Wait 5 seconds and press it in again.
   **Good:** the motor stays off.

## Part F. Starting with beans in the burrs

With the hopper, beans can already be in the burrs when the motor starts. The original use is to put the beans in one dose at a time. Nobody has tried the difference. Do this part with the original bellows on.

1. Put 5 g of beans in with the plug off. Start.
   **Good:** the motor starts at once. If it hums or does not turn, press the original button right away and pull the plug out.
2. Do the same with 20 g.
   **Good:** the same. If not, close the gate before each stop and let the burrs run empty.

## Your results

| Check | Good | Your result |
|---|---|---|
| A1 voltage | 220 to 240 V | |
| A2 original button | stays in, then comes out | |
| A3 photo of the chute | nothing live at the sides | |
| A4 chute gauge | slides on, touches the back | |
| A5 adjustment ring | comes down 2 mm at most | |
| A6 depth of the first turning part | write it down | |
| A7 collar gauge | slides on | |
| A8 original fork, base gauge | comes off, gauge fits | |
| A9 cup | passes under the spout | |
| A10 portafilter | both ears rest | |
| B1 5V to 0V | more than 1 kΩ | |
| B2 load cell | its own value | |
| B3 E+ to E- | 2.9 to 3.1 V | |
| C1 to C4 lamp | goes off by itself | |
| D1 60 seconds | runs the full time | |
| E1 watts at rest | below 10 W | |
| E2 watts running | above 40 W | |
| E3 ten starts | stops each time, not hot | |
| E4 original button | motor stays off | |
| F1, F2 start with beans | starts at once | |

Please share your results in an [issue](https://github.com/Saa-my/grind-away/issues). They help everybody.
