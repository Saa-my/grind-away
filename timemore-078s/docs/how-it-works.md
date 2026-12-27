# How it works

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and a motor driven outside its original speed range can burn. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

The mod lets the grinder stop by itself. The screen weighs the coffee and stops the motor at the dose you chose. This page explains each part and the signals it sends.

<img src="img/overview.png" width="860" alt="Diagram: grinder motherboard, link board, screen, scale and doser, with an arrow for each exchange">

| Piece | What it does | What it sends | What it receives |
|---|---|---|---|
| Screen and knob | Decides everything | start, stop and speed to the link board; orders to the doser | weight, motor rotation, your gestures on the knob |
| Link board | Passes signals without joining the wires. Lets the original button and speed knob work without the screen | motor rotation to the screen | start, stop and speed |
| Scale dock | Weighs the cup or the portafilter | weight, about 10 times a second | 3.3 V supply |
| Doser hopper, optional | Drops the beans slowly | turns made, speed, battery level, 5 times a second | start, stop, speed and dose |
| Grinder motherboard | Runs the motor, as before | 5 V, motor rotation | a button press and a speed setting |

The red button and the speed knob of the grinder stay connected. They work with the screen on, off or removed.

## The link board

The link board is a small circuit board inside the grinder. It sits between the motherboard and three original parts: the red button, the speed knob and the Hall sensor, which measures how the motor turns. Everything that goes between the screen and the grinder passes through it.

- **It keeps the mains away from the screen.** Some low-voltage wires in the grinder can be connected to the mains. A multimeter shows only a few volts on them, but touching them can kill you. The signals cross the link board without a shared wire. **The 5 V supply is the exception.** If it comes from the socket of the motherboard, it goes straight to the screen. [Check 1](checks.md) must therefore show that this socket is separate from the mains. If it does not, use an isolated 5 V supply.
- **It keeps the original controls working.** The red button and the speed knob work as before when the screen is off or removed. The screen sets the speed only when it is on and calibrated.
- **It can fail.** A failed board can block the red button or change the speed. If the motor does not stop, or you have any doubt, pull the plug of the grinder out. Wait 10 minutes and check the capacitor, then remove the link board and put the three original plugs back into the motherboard. No original wire was cut.

> [!CAUTION]
> **The files of the link board are not in this repository. Never connect the screen to the motherboard without it.**

### Why the speed has limits

The original speed knob has a stop at each end, about 800 and 1400 rpm. We found nothing public that says whether the motherboard also limits the speed. We therefore assume that it does not. A voltage outside the range of the knob can stall the motor, or drive it too fast and burn it.

The screen takes the limits from your own knob:

1. You turn the speed knob to its slowest stop. The motor runs, and the screen measures the speed.
2. You do the same at the fastest stop.
3. The screen takes over and looks for the two voltages that give these same two speeds.

After that, the screen stays between these two values. Until then, it leaves the speed to the original knob. If the motor ever turns 6% faster than its recorded maximum, the screen gives the speed back to the original knob, stops the motor and erases the calibration.

This protection is a program on a screen that nobody has tried on a real grinder. Do not change the limits in the code.

### How the red button starts a dose

You can press the red button instead of the knob of the screen. The motor starts through the original copper path. About half a second later the screen detects a rotation that it did not ask for. It sets the weight to zero, calculates its forecast and stops at the dose. Press the red button again to stop.

The link board does not read the button itself. That would take current from a circuit that nobody has measured, and the motherboard may then read a press that never happened. The rotation gives the same information without a change to that circuit.

The screen joins only when it is calibrated and shows the weight. In the `Manual` mode it lets the motor run.

## The scale, a metal bar that bends

The cup sits on a thin steel tray. The tray hangs from a carrier, and the carrier is held by one metal bar. Nothing else may touch these parts.

<img src="img/scale-1-load.png" width="860" alt="Section of the dock: the weight goes from the cup to the tray, the carrier and the bar">

The bar bends under the weight, by a fraction of a millimetre. It is held at one end and loaded at the other.

<img src="img/scale-2-bar.png" width="860" alt="Section of the dock: the bar is fixed at one end and carries the load at the other">

Four gauges glued to the bar stretch or shrink with it. They are wired so that a bend gives a very small voltage.

<img src="img/scale-3-gauges.png" width="860" alt="The empty bar, the loaded bar and the four gauges wired as a diamond">

The HX711 module turns this voltage into a number. During calibration you put a known mass on the scale, and the screen calculates how many units make one gram.

<img src="img/scale-4-grams.png" width="860" alt="Number read, minus the zero, divided by the units per gram, gives 18.2 g">

The bar costs little and drifts with temperature, by about 0.06 g per degree according to its data. For this reason the screen sets the weight to zero before each dose.

### A Bluetooth scale in place of the bar

The screen can also read a [Bluetooth scale](../../docs/bluetooth-scales.md) from a shop. It then needs no bar, no HX711 module and no calibration. The doser hopper does not work with it. If the weight is lost during a dose, the screen stops the motor.

## The dose, stop before the end

When the motor stops, some coffee is still on its way. The screen therefore stops the motor early.

<img src="img/dose.png" width="860" alt="Curve of an 18 g dose: the motor stops at 16.6 g and the rest arrives afterwards">

It stops when this sum reaches the dose:

- the weight in the cup now
- the coffee still falling, which is the flow multiplied by the delay
- the coffee stuck in the spout, which falls when you tap the knocker

At the start, the screen assumes a delay of 1 second and 0.2 g stuck in the spout. It compares each finished dose with its forecast and corrects these values. In the computer simulation the first dose was wrong by up to 1.5 g. From the fourth dose the average error was 0.04 to 0.24 g and the worst was 0.72 g. No real grinder has confirmed these numbers.

A shaking grinder disturbs the scale. The screen compares the weight with the number of turns of the burrs. When the scale shakes, it relies more on the turns.

## The hoppers

The simple hopper has a gate you pull by hand.

<img src="img/hopper-simple.jpg" width="860" alt="Exploded view of the simple hopper with its parts named">

<img src="img/hopper-gate.jpg" width="860" alt="The gate closed and open">

The doser hopper has an auger, a screw that pushes the beans forward at each turn. The beans fall a few at a time instead of all together.

<img src="img/hopper-doser.jpg" width="860" alt="Cutaway of the doser hopper: bowl, auger, motor, battery and electronics">

<img src="img/hopper-doser-controls.jpg" width="860" alt="The knob and the USB-C socket of the doser">

The doser and the screen exchange messages by direct radio, with ESP-NOW. They need no Wi-Fi network and no phone. The doser stops by itself if it receives nothing from the screen for 2 seconds. It also works alone, with its own knob.

One auger turn drops about 1.3 g. By calculation, 18 g takes 33 seconds at 25 turns per minute and 2 minutes 40 at 5 turns per minute.

## Follow each signal from end to end

| Signal | Path |
|---|---|
| Start and stop, from the screen | screen GPIO13 > cable 5 > link board > cable 2 > motherboard |
| Start and stop, from the red button | red button > link board > cable 2 > motherboard |
| Speed, from the screen | screen GPIO14 > cable 5 > link board > cable 3 > motherboard |
| Speed, from the speed knob | speed knob > link board > cable 3 > motherboard |
| Who sets the speed | screen GPIO4 > cable 5 > link board |
| Rotation, for the motherboard | Hall sensor > link board > cable 4 > motherboard |
| Rotation, for the screen | Hall sensor > link board > cable 5 > screen GPIO15 |
| 5 V supply | motherboard socket or isolated 5 V supply > cable 1 > link board > cable 5 > screen VSYS |
| Weight | cup > tray > bar > cable 8 > HX711 module > cable 7 > screen GPIO16 and GPIO21 |
| Your hand | knob > cable 6 > screen GPIO10 and GPIO11 for the rotation, GPIO12 for the press |
| Beans, with the doser | screen > radio > XIAO board > motor driver > auger |

[Where every wire goes](wiring.md) shows the cables, with the pins and colours of cables 5 to 8.

## What happens during one dose

1. You press the knob. The screen sets the weight to zero and starts the motor through the link board. If you press the red button instead, the motor starts first and the screen joins it.
2. The Hall sensor confirms that the motor turns. If no pulse comes, the screen shows a message and does not try again.
3. Coffee falls. The screen reads the weight and calculates the flow.
4. The forecast reaches the dose. The screen stops the motor through the link board. With the doser, it stops the auger first and lets the grinder run 6 seconds more to empty itself.
5. The screen asks you to tap the knocker, weighs again and corrects its forecast with the difference.

Next: [parts and prices](parts.md).
