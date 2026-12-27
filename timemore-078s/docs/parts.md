# Parts and prices

> [!CAUTION]
> **At your own risk.** If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and a motor driven outside its original speed range can burn. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything.

[Back to the start](../README.md)

Build one module at a time. The screen and the dock need no work inside the grinder. Once the screen is closed, it gets its power through the link board. The files of the link board are not in this repository. You cannot finish this project from this repository alone.

| Module | Electronics | Printed and cut parts | Order it now? |
|---|---:|---:|---|
| Screen and knob | about €65 | about $9, plus the glass and the aluminium knob | after gauge 0 fits |
| Scale dock | about €8 | about $25 with one plate, plus the steel tray | after gauge 0 fits and you have measured the spout |
| Link board | not in this repository | none | no |
| Simple hopper | none | about $39 | after gauge 0 fits |
| Doser hopper | about €30 to €35 | about $109 | **no**, its parts can still change |

With a [Bluetooth scale](../../docs/bluetooth-scales.md) you need neither the dock nor its HX711 module.

The prices were read or calculated on 26 December 2026. They leave out shipping, taxes, screws, glue and cables.

## Step 1: print the three gauges

The sizes of the grinder come from photos and can be wrong by 2 mm. The gauges show an error before you pay for the rest. The three together cost about $5, or almost nothing on your own 3D printer.

| Gauge | Try it on | It fits when |
|---|---|---|
| [Base gauge](../hardware/screen/0-base-gauge/) | the slope at the front of the grinder | there is no gap along the slope |
| [Column gauge](../hardware/dock/0-column-gauge/) | the column behind the spout | it slides on without force |
| [Top gauge](../hardware/hopper/0-top-gauge/) | the top, with the original hopper removed | the oval, the bean hole and both screw holes line up |

If a gauge does not fit, stop here and change the 3D model of that module first. The STEP files open in any CAD program.

## Step 2: buy the electronics

### Screen and knob

| Quantity | Part | Exact reference | Price |
|---:|---|---|---:|
| 1 | Waveshare ESP32-S3-AMOLED-1.91, no touch, no soldered pins | SKU 28872 | $25.99 |
| 1 | Grayhill optical encoder with push button | 62AG22-L5-060C | €37.67 |
| 1 | Socket for the encoder | TE 215079-6 | €0.53 |
| 3 | 10 kΩ resistor, 0.25 W | any | a few cents |

> [!WARNING]
> Do not buy Waveshare SKU 28596. It is the touch version and has another shape.

### Scale dock

| Quantity | Part | Exact reference | Price |
|---:|---|---|---:|
| 1 | 5 kg weighing bar with an HX711 module | Joy-It SEN-HX711-05, or the same kit from another brand | about €7.50 |

> [!WARNING]
> Do not take the 1 kg bar. The carrier, a portafilter and the coffee already weigh about 1.1 kg.

A more precise and more expensive option exists: the [Zemic variant](../hardware/dock/zemic/README.md).

### Link board

The files of the link board are not in this repository. [How it works](how-it-works.md#the-link-board) says what it does.

It needs an isolated 5 V supply that gives at least 1 A on the table, such as a phone charger from a known brand. The supply stays in use if the 5 V socket of your grinder fails [check 1 or 5](checks.md).

### Doser hopper

| Quantity | Part | Exact reference | Price |
|---:|---|---|---:|
| 1 | Seeed XIAO ESP32C6 | 113991254 | €4.81 |
| 1 | DRV8833 motor driver | Pololu 2130 | not read |
| 1 | Gear motor with encoder | Adafruit 4641 | $12.50 |
| 1 | Lithium battery | Adafruit 1578 | $7.95 |
| 1 | Encoder with push button | Bourns PEC11R-4215F-S0024 | $2.20 |
| 1 | Capacitor, 100 µF, 10 V or more | any | a few cents |
| 2 | Resistor, 200 kΩ | any | a few cents |

## Step 3: order the 3D parts

Each part has its own folder with its files and an order sheet, `SETTINGS.txt`. The sheet gives each choice of the JLC3DP form, the size to check and what to do on arrival.

- [Screen nose](../hardware/screen/README.md)
- [Scale dock](../hardware/dock/README.md)
- [Hoppers](../hardware/hopper/README.md)

You can use another service or your own printer. The clear bowls, the snug holes and the thin walls were drawn for resin and nylon printing.

## Step 4: screws and tools

Each guide starts with its own list of screws, inserts and tools: [screen](guide-screen.md#what-you-need), [dock](guide-dock.md#what-you-need), [simple hopper](guide-hopper.md#what-you-need), [doser hopper](guide-doser.md#what-you-need).

For the wiring you also need:

- a multimeter with clip-on probes
- a soldering iron
- thin flexible wire, 6 colours or more, 0.8 mm outside diameter or less for the cable under the nose
- heat-shrink sleeve
- a 10 Ω 5 W resistor, for check 5
- a small isolated bench supply that you can set from 3 to 15 V, for check 7
- an insulating box for the link board and a rubber grommet
