# First start

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and the burrs can start when you do not expect it. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

Do these steps in order. Each one must work before you go to the next. Do steps 1 to 3 on a table, before the screen goes into its shell.

> [!CAUTION]
> **The screen is not an emergency stop.** The original button and the wall socket are. Pull the plug out before you touch the burrs.

## 1. Set up the smart plug

Nothing is plugged into the smart plug yet.

1. Put the Shelly Plug S Gen3 into a wall socket.
2. On a phone or a computer, join its Wi-Fi network. Its name starts with `ShellyPlugSG3-`. Write the full name down.
3. Open `http://192.168.33.1`.
4. In the settings of the access point, set a password of at least 8 characters. Without it, anyone near your home can start the grinder.
5. Leave the cloud, the home Wi-Fi, Bluetooth and Matter off. Make no schedule and link no voice assistant. **Nothing except the screen and the button may start the grinder.**
6. Join the network again with the new password.

**You should see:** the page of the plug, with its state and the watts. The names on the page can change with its version.

## 2. Write the name and the password in the program

1. Install [PlatformIO](https://platformio.org/install/cli). It is free.
2. Download this project with the green Code button, or with Git:

   ```sh
   git clone https://github.com/Saa-my/grind-away.git
   cd grind-away/df64
   ```

3. Open `firmware/screen/include/plug_settings.h`. Write the name and the password of the plug between the quotes.

Never share this file after you change it. It contains your password.

## 3. Load the program into the screen

1. Check that the 12 V supply is **not** connected. Connect the screen to the computer by USB.
2. Load the program:

   ```sh
   pio run -t upload -d firmware/screen
   ```

   The first time, PlatformIO downloads its tools. This can take several minutes.

**You should see:** `No plug`, and after a few seconds `No scale`, if the scale is not connected yet.

<img src="img/screen-no-plug.png" width="240" alt="The round screen when it does not find the plug">

| Problem | Remedy |
|---|---|
| The computer does not find the screen | Use a USB cable made for data. Then hold the small button behind the screen while you plug the cable in |
| `No plug` stays | Compare the name and the password, letter by letter. Bring the plug closer |
| The knob turns the wrong way | In `firmware/screen/src/main.cpp`, change the sign of `SENS`, and load again |

Go on in this order:

1. Do [part C of the checks](checks.md), with a lamp.
2. Build the [screen](guide-screen.md), steps 1 to 6.
3. Build the [dock](guide-dock.md), steps 1 to 6, and then do part B of the checks.
4. Mount the [screen](guide-screen.md), steps 7 and 8, and then the [dock](guide-dock.md), steps 7 to 12.
5. Do parts D, E and F of the checks with the original bellows.
6. Do step 4 below, and then a [first dose](#5-the-first-dose).
7. Mount the [hopper](guide-hopper.md) last.

## 4. Calibrate the scale

With a Bluetooth scale, do not calibrate. [Connect it](../../docs/bluetooth-scales.md#connect-the-scale) instead.

You need an object of known mass. 100 g is best. You can weigh a small object on a kitchen scale.

1. Hold the knob for 2 seconds. The menu opens.
2. Turn to `Weigh` and choose `cup`.
3. Turn to `Scale` and press.
4. Empty the plate, and then press.
5. Turn the knob until the screen shows the mass of your object. Put the object on the plate, and then press.
6. Do the same with `Weigh` on `portafilter`. The empty portafilter stays out during the first press.

**You should see:** `Calibrated`, and then the right mass on the screen.

<img src="img/screen-calibrate.png" width="240" alt="The screen during the calibration">

| Problem | Remedy |
|---|---|
| `No weight seen` | The two signal wires of the load cell are swapped, or something touches the plate |
| `Wait: not steady` | Move the cables away from the plate. Do not lean on the table |
| `Too heavy` | Take everything off. If it stays, the load cell is bent or badly wired |

## 5. The first dose

1. Put 12 g of beans in the grinder and put the original bellows and lid on. If the hopper is already there, put 30 g in it. Put the cup on the plate.
2. Press the original button **in**. The motor must stay off.
3. With the hopper, open the gate.
4. Turn the knob to 10 g, and then press it. Keep a hand near the original button.
5. Wait. The motor stops by itself.

**You should see:** a weight close to 10 g. The first doses can be wrong by a gram or more. The screen corrects its forecast after each one.

If the motor strains or does not turn, press the original button and pull the plug out. Then go back to [part F of the checks](checks.md#part-f-starting-with-beans-in-the-burrs).

Go on with [Daily use](use.md).
