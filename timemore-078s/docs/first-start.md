# First start

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and a motor driven outside its original speed range can burn. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

The *nose* is the shell that holds the screen and the knob. Do these steps in order. Each one must work before you go to the next.

> [!CAUTION]
> **Never connect the screen to a computer while the grinder is plugged in.** If the 5 V of the grinder is not isolated, your computer would be joined to the mains.
>
> **The screen is not an emergency stop.** Pull the plug out before you touch the burrs.

## 1. Load the program into the screen

Do this on a table, before you close the nose. The USB socket is hidden afterwards.

1. Install [PlatformIO](https://platformio.org/install/cli). It is free.
2. Download this project with the green Code button, or with Git:

   ```sh
   git clone https://github.com/Saa-my/grind-away.git
   cd grind-away/timemore-078s
   ```

   If you used the Code button, open a terminal in the `timemore-078s` folder of the download.

3. Connect the screen to the computer by USB. Nothing else may power it.
4. Load the program:

   ```sh
   pio run -t upload -d firmware/screen
   ```

   The first time, PlatformIO downloads its tools. This can take several minutes.

**You should see:** `No scale` at the bottom left, the right way up, and `---` rpm. Turn the knob, and the screen says `Calibrate speed first`. Hold it for 2 seconds, and the menu opens. Turn right to go down the list.

<img src="img/screen-no-scale.png" width="420" alt="The screen without a scale: dashes for the weight and the speed, and No scale">

| Problem | Remedy |
|---|---|
| The computer does not find the board | Hold the BOOT button while you plug the USB cable in |
| The picture is upside down | In `firmware/screen/src/main.cpp`, change `SENS` to `0x30`, and load again |
| The menu goes up when you turn right | In the same file, change `CRAN` to `-1`, and load again |

## 2. Power the screen through the link board

Close the nose first, with [steps 4 to 12 of the screen guide](guide-screen.md#step-4-glue-the-glass). The USB socket is now hidden, so the [link board](how-it-works.md#the-link-board) powers the screen from here on. The files of the link board are not in this repository.

1. Leave the grinder unplugged and the link board on the table, beside the grinder.
2. Connect cable 5 to the link board.
3. Power the link board from an isolated 5 V supply, such as a phone charger from a known brand. Never use a computer.

**You should see:** the screen lights up, as it did with USB.

## 3. Calibrate the scale

With a Bluetooth scale, do not calibrate. [Connect it](../../docs/bluetooth-scales.md#connect-the-scale) instead, and go on with step 4.

Build the [dock](guide-dock.md) first. The grinder stays unplugged and the link board stays on the table.

1. Disconnect the 5 V supply from the link board. Check the 4 wires of [cable 7](wiring.md#cable-7-scale-module-to-screen).
2. Connect the 5 V supply again.
3. Hold the knob for 2 seconds. The menu opens.
4. Turn to `Weighing on` and press until it shows `Tray`.
5. Turn to `Calibrate scale` and press.
6. Empty the tray, and then press.
7. Turn the knob until the screen shows the mass you have, 100 to 200 g. Place the mass and press.
8. Choose `Fork` and do steps 5 to 7 again with 200 to 500 g.

<img src="img/screen-calibration.png" width="420" alt="Calibration screen: Place 100 g, then press">

**You should see:** `Scale calibrated`, and then the weight of your mass, to 0.1 or 0.2 g.

If the screen says `No weight seen: check the wiring`, look at [cable 8](wiring.md#cable-8-weighing-bar-to-scale-module).

## 4. Connect the grinder

1. Do the [seven checks](checks.md).
2. Pull the plug out and wait 10 minutes. Check that the capacitor is below 10 V.
3. Pass cable 5 [into the grinder](wiring.md#cable-5-link-board-to-screen).
4. Move the plugs of the red button, the speed knob and the Hall sensor to the link board.
5. Test each wire of [cables 1 to 4](wiring.md#cables-1-to-4-inside-the-grinder), and then connect them to the motherboard.
6. Connect cable 5 to the link board.
7. Close the base.

> [!CAUTION]
> **Never connect the screen to the motherboard without the link board.**

## 5. Start the motor for the first time

> [!CAUTION]
> Keep one hand on the plug during this step and the next one. If you smell something hot, hear a new noise or see the speed rise without stopping, pull it out.

1. Empty the hopper and set the speed knob to the middle.
2. Check that no computer is connected to the screen.
3. Put the plug in.
4. Press the red button. The grinder must start and stop as it did before the mod.
5. Turn the speed knob while the motor runs. The speed must follow it, as before.
6. Press the knob of the screen. The motor starts.
7. Press again. The motor stops.

**You should see:** with the red button, `Red button: stop by hand`. This is normal before the speed calibration. With the knob of the screen, `Starting`, then `Grinding`, then `Stopping`. The speed still shows `---`, because the original speed knob drives.

| Problem | Remedy |
|---|---|
| The red button or the speed knob does not work as before | Pull the plug out. Put the three original plugs back into the motherboard. If the grinder works again, look for the fault in the link board or cables 2 to 4 |
| The motor turns and the screen says `No rotation: use the red button` | Stop with the red button and pull the plug out. Check the rotation wire of cable 5 |

## 6. Calibrate the speed

The screen records the slowest and the fastest speed at the two stops of the original speed knob. It never goes beyond them. The motor runs three times, with no beans.

<img src="img/screen-speed-slow.png" width="270" alt="Screen: speed knob to its slowest stop, then press"> <img src="img/screen-speed-fast.png" width="270" alt="Screen: speed knob to its fastest stop, then press"> <img src="img/screen-speed-middle.png" width="270" alt="Screen: speed knob to the middle, then press">

1. Leave the hopper empty and the motor stopped.
2. Hold the knob of the screen for 2 seconds. Turn to `Calibrate speed` and press.
3. Turn the speed knob to its slowest stop, and press the knob of the screen. The motor runs, and then stops.
4. Turn the speed knob to its fastest stop, and press again.
5. Turn the speed knob to the middle, and press again. The screen now drives. The speed goes up and down slowly for about a minute.

**You should see:** `Speed calibrated`. The speed now shows a number between 800 and 1400 rpm, and the knob of the screen changes it by 25 at each click.

Leave the speed knob in the middle. It sets the speed again whenever the screen is off.

| Message | What to do |
|---|---|
| `Speed knob: turn it to both stops` | The two speeds are too close or too far apart. Start again, and turn the knob until it stops |
| `Speed left its range: check wiring` | The speed went beyond a stop. Pull the plug out. Check cable 3 |
| `Speed does not follow: check wiring` | The motor ignores the screen. Pull the plug out. Check the wires `take over` and `speed` of cable 5 |
| `Calibration interrupted` | The motor stopped before the end. Start again from the menu |

## 7. Look at the shaking

1. In the menu, set `Mode` to `Manual`. In the other modes the screen stops an empty grinder after 5 seconds.
2. Put the cup on the tray and leave the hopper empty.
3. Start the motor and watch the weight for 20 seconds. Stop the motor.
4. Set `Mode` back to `By weight`.

**You should see:** a weight that moves by less than about 0.5 g. If it moves more, put the dock on soft feet that do not touch the grinder, or use the [NAU7802 circuit](../hardware/dock/zemic/README.md).

## 8. Grind a first dose with the red button

1. Put 25 g of beans in the hopper and the empty cup on the tray.
2. In the menu, set `Dose` to 18 g and go back to the weight.
3. Press the red button. Keep one hand on the plug.
4. Wait. If the weight passes 22 g and the motor still runs, press the red button again.

**You should see:** after about half a second the weight goes to zero and the screen says `Grinding`. The motor stops by itself before 18 g. The first doses can be wrong by a gram or more.

If the screen says `Red button: stop by hand`, stop the motor yourself. The menu was open, or the speed is not calibrated.

## 9. Pair the doser, if you have one

1. Disconnect the battery of the doser and connect its board by USB.
2. Load its program:

   ```sh
   pio run -t upload -d firmware/doser
   ```

3. Unplug the USB cable and connect the battery.
4. In the menu of the screen, choose `Pair the doser`.
5. Hold the knob of the doser for 3 seconds.

<img src="img/screen-pairing.png" width="420" alt="Pairing screen: Hold the doser button for 3 s">

**You should see:** `Doser paired`. The mode changes to `Doser`.

Next: [daily use](use.md).
