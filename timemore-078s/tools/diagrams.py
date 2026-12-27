"""Wiring diagrams. The wires, their colours and their pins come from wiring.py.

    python3 tools/diagrams.py          draw them all in docs/img
"""
import json
from draw import *
from wiring import CABLES, PLACES, RESISTORS

MAINS, SAFE = "#fdeaea", "#e8f1fc"
H1 = "GP43 GP44 GND GPIO0 GPIO1 GPIO2 GPIO3 GND GPIO11 GPIO12 GPIO13 GPIO14 GND GPIO15 GPIO19 GPIO20 GPIO21 GND GPIO26 GPIO33".split()
H2 = "VBUS VSYS GND 3V3_EN 3V3 GPIO17 GPIO16 GND GPIO10 GPIO4 CHIP_PU GPIO40 GND GPIO39 GPIO38 GPIO37 GPIO36 GND GPIO35 GPIO34".split()
for pin, place in PLACES.items(): h, n = place.split(", pin "); assert {"H1": H1, "H2": H2}[h][int(n) - 1] == pin, pin

def cable(k, a, b, note=""):
    """One cable: side A on the left, its wires, side B on the right."""
    title, _, _, wires = CABLES[k]; w, top, step = 1400, 210, 78
    extra = [(p, to) for p, to in RESISTORS if b == "Screen" and p in [x[1] for x in wires]]
    rows = len(wires) + bool(extra); h = top + rows * step + (110 if note else 50); y = lambda i: top + 58 + i * step
    g = text(40, 66, title, 40, anchor="start")
    for x, wd, t in ((40, 380, a), (960, 400, b)): g += box(x, 120, wd, rows * step + 120, SAFE, BLUE) + text(x + wd / 2, 166, t, 32, BLUE)
    for i, (p, q, c, what) in enumerate(wires):
        g += path(f"M420 {y(i)}H960", c, 11) + dot(420, y(i), 11) + dot(960, y(i), 11) + text(396, y(i) + 11, p, 32, anchor="end") + text(620, y(i) - 17, what, 25, GREY, bold=False)
        g += text(986, y(i) + 11, q, 32, anchor="start") + (text(1338, y(i) + 10, PLACES[q], 24, GREY, "end", False) if b == "Screen" and q in PLACES else "")
    for j, (p, to) in enumerate(extra):
        i, x = [r[1] for r in wires].index(p), 860 - j * 90; bottom = y(len(wires))
        g += f'<path d="M{x} {y(i)}V{bottom}H960" stroke="{COLOURS["orange"]}" stroke-width="6"/>' + dot(x, y(i), 8, INK) + resistor(x, bottom - 40, True) + (text(x - 30, bottom - 32, "10 kΩ", 26, anchor="end", halo=True) if j == len(extra) - 1 else "")
    if extra: g += dot(960, y(len(wires)), 11) + text(986, y(len(wires)) + 11, "3V3", 32, anchor="start") + text(1338, y(len(wires)) + 10, PLACES["3V3"], 24, GREY, "end", False)
    if note: g += text(700, h - 36, note, 30, RED)
    save(f"cable-{k}", g, w, h)

def overview():
    g = text(900, 70, "Who talks to whom", 48)
    g += box(30, 120, 900, 700, "#fff7f7", RED, 24, 3, "14 9") + text(60, 168, "Inside the grinder base, contains mains voltage", 30, RED, "start")
    g += box(60, 330, 210, 450, MAINS, RED) + text(165, 375, "Grinder", 32) + text(165, 411, "motherboard", 32)
    g += box(460, 380, 440, 400, "#eef7f0", GREEN) + text(680, 432, "Link board", 34) + text(680, 470, "passes orders and signals,\nno shared wire", 26, GREY, bold=False)
    for i, t in enumerate(("Red\nbutton", "Speed\nknob", "Motor\nsensor")): x = 460 + i * 152; g += box(x, 205, 136, 96, "#fff", INK) + text(x + 68, 246, t, 28) + arrow(f"M{x + 68} 306V368", INK, 7, i == 1)
    g = g.replace(arrow("M680 306V368", INK, 7, True), arrow("M680 306V368", INK, 7)) + text(440, 246, "original\nparts", 25, GREY, "end", False)
    for y, back, t in ((470, 0, "5 V"), (550, 1, "start, stop"), (630, 1, "speed"), (710, 0, "rotation")): g += arrow(f"M{450 if back else 280} {y}H{288 if back else 442}", RED if y > 470 else INK) + text(365, y - 18, t, 25, halo=True)
    g += box(1160, 400, 290, 330, SAFE, BLUE) + text(1305, 450, "Screen and knob", 34) + text(1305, 490, "runs the program", 28, GREY, bold=False) + text(1305, 548, "shows weight, time,\nspeed and state.\nDecides when to stop.", 27, bold=False)
    g += arrow("M912 570H1148", INK, 8, True) + text(1040, 546, "one cable", 26, halo=True) + text(1040, 614, "6 thin wires", 26, halo=True)
    g += box(1540, 600, 230, 250, SAFE, BLUE) + text(1655, 650, "Dock scale", 34) + text(1655, 692, "weighs the coffee\nabout 10 times\na second", 26, bold=False) + arrow("M1532 680H1462", BLUE) + text(1497, 734, "4 wires", 25, halo=True)
    g += box(1540, 200, 230, 250, "#fff", GREY, 14, 3, "12 8") + text(1655, 250, "Doser hopper", 34) + text(1655, 288, "optional", 26, GREY, bold=False) + text(1655, 332, "feeds beans slowly,\non its own battery", 26, bold=False)
    g += "".join(f'<path d="M{1472 - r * .5:.0f} {400 - r * .87 - 12:.0f}A{r} {r} 0 0 1 {1472 + r * .5:.0f} {400 - r * .87 - 12:.0f}" stroke="{ORANGE}" stroke-width="7" stroke-linecap="round" transform="rotate(35 1472 390)"/>' for r in (26, 50, 74)) + text(1425, 340, "radio", 27, ORANGE)
    g += text(900, 880, "The red button still starts and stops the grinder when the screen is off.", 30, GREY, bold=False)
    save("overview", g, 1800, 920)

def motherboard():
    g = text(40, 66, "Which white connector? Two look the same, one is mains.", 40, anchor="start") + text(40, 108, "Left edge of the grinder's motherboard, drawn from a photo of a 110 V unit. Yours may differ.", 27, GREY, "start", False)
    g += box(60, 150, 560, 850, "#1f7a4c", INK, 10) + box(230, 330, 90, 130, "#e8d13a") + "".join(f'<circle cx="{x}" cy="400" r="62" fill="#e9ecef" stroke="{INK}" stroke-width="3"/>' for x in (400, 535)) + text(468, 490, "main capacitors", 24, "#fff", bold=False)
    white = lambda y, c="#fff", h=92: box(76, y, 84, h, c, INK, 6) + dot(118, y + 28, 8, "#c9ced4") + dot(118, y + h - 28, 8, "#c9ced4")
    g += white(190) + f'<path d="M66 180L170 292M170 180L66 292" stroke="{RED}" stroke-width="13"/>' + white(520) + box(66, 510, 104, 112, "none", "#7dff9f", 10, 8) + white(640, RED) + white(760)
    g += box(190, 905, 130, 56, "#fff", INK, 6) + "".join(dot(215 + i * 40, 933, 7, "#c9ced4") for i in range(3)) + box(350, 905, 200, 56, "#fff", INK, 6) + "".join(dot(374 + i * 38, 933, 7, "#c9ced4") for i in range(5))
    for y, x, ly, t, s, c in ((236, 170, 236, "P1: mains inlet. DANGER.", "White, 2 pins, at the top. Never connect anything here.", RED), (566, 170, 510, "5 V socket: cable 1 goes here", "White, 2 pins, empty, just above the red connector.\nMeasure it first: checks 1, 2 and 5.", GREEN), (686, 160, 660, "Red button connector: cable 2", "The plug of the button moves to the link board.", INK), (806, 160, 780, "LED connector", "White, 2 pins, below the red one. Not used.", GREY)): g += callout(x, y, 690, ly, t, s, c)
    g += callout(255, 905, 690, 868, "Speed knob connector, 3 pins: cable 3", "The plug of the speed knob moves to the link board.", INK) + callout(450, 933, 690, 958, "Hall sensor connector, 5 pins: cable 4", "The plug of the Hall sensor moves to the link board.", INK)
    save("motherboard", g, 1500, 1040)

def pins():
    g = text(600, 66, "Which screen pin takes which wire", 40)
    use = {}
    for k in ("screen", "knob", "scale"):
        for a, b, c, what in CABLES[k][3]:
            if b not in ("GND", "VSYS", "3V3"): use[b] = (c, {"screen": "", "knob": "knob ", "scale": "scale "}[k] + a)
    use |= {"VSYS": ("red", "5 V supply, knob 6"), "3V3": ("orange", "scale VCC, 3 × 10 kΩ")}
    g += box(390, 110, 420, 1050, "#20262d", INK, 20) + text(600, 600, "ESP32-S3\nAMOLED-1.91", 34, "#fff") + text(600, 690, "SKU 28872", 26, "#aeb8c2", bold=False)
    for names, x, s, t in ((H1, 430, -1, "H1"), (H2, 770, 1, "H2")):
        g += text(x, 156, t, 30, "#fff")
        for i, p in enumerate(names):
            y = 200 + i * 48; first = p == "GND" and ((t == "H2" and i == 2) or (t == "H1" and i == 12)); u = use.get(p) or (("black", "any GND pin works") if first else None)
            g += dot(x, y, 12, COLOURS[u[0]] if u else "#8a939c") + text(x - s * 28, y + 8, i + 1, 22, "#aeb8c2", "start" if s < 0 else "end", False)
            if u: g += path(f"M{x + s * 14} {y}H{x + s * 70}", u[0], 8) + text(x + s * 88, y + 10, p, 29, anchor="end" if s < 0 else "start") + text(x + s * 200, y + 9, u[1], 25, GREY, "end" if s < 0 else "start", False)
    save("screen-pins", g + text(600, 1215, "Pin order from Waveshare's schematic. Read the names on your own board before you solder.", 27, GREY, bold=False), 1200, 1250)

def doser():
    w = lambda k: {(a, b): c for a, b, c, _ in CABLES[k][3]}
    m, kn, o = w("motor"), w("knob2"), w("output"); g = text(40, 66, "The doser has its own small circuit", 40, anchor="start")
    row = lambda x1, x2, y, a, b, c: path(f"M{x1} {y}H{x2}", c, 10) + dot(x1, y) + dot(x2, y) + text(x1 - 20, y + 10, a, 28, anchor="end") + text(x2 + 20, y + 10, b, 28, anchor="start")
    g += box(40, 110, 240, 190, SAFE, BLUE) + text(160, 152, "Battery", 32) + box(500, 110, 400, 960, SAFE, BLUE) + text(700, 160, "XIAO ESP32C6", 34) + box(1120, 110, 340, 460, SAFE, BLUE) + text(1290, 152, "Motor driver DRV8833", 30) + box(1120, 690, 340, 380, SAFE, BLUE) + text(1290, 1040, "Motor", 32) + box(40, 690, 240, 380, SAFE, BLUE) + text(160, 1052, "Doser knob", 32)
    g += row(280, 500, 200, "+", "BAT +", o["battery +", "XIAO BAT +"]) + row(280, 500, 260, "−", "BAT −", o["battery −", "XIAO BAT −"])
    for i, (a, b) in enumerate((("BAT +", "VIN"), ("BAT −", "GND"), ("D6", "nSLEEP"), ("D8", "AIN1"), ("D9", "AIN2"))): g += row(900, 1120, 210 + i * 62, a, b, m[a, "driver " + b])
    for i, (a, b) in enumerate((("D5", "yellow"), ("D10", "black"), ("GND", "blue"))): g += row(900, 1120, 810 + i * 62, a, b, m[a, "motor " + b])
    for i, (a, b, t) in enumerate((("A", "D3", "A"), ("B", "D4", "B"), ("C", "GND", "C"), ("press", "D1", "press"), ("press, other leg", "GND", "press"))): g += row(280, 500, 740 + i * 62, t, b, kn[a, b])
    for x, a, b in ((1210, "AOUT1", "red"), (1370, "AOUT2", "white")): g += path(f"M{x} 570V690", o["driver " + a, "motor " + b], 10) + dot(x, 570) + dot(x, 690) + text(x, 548, a, 26) + text(x, 730, b, 26)
    g += text(1290, 1000, "green wire: insulate it, leave it free", 21, GREY, bold=False) + f'<path d="M210 400V620" stroke="{INK}" stroke-width="6"/>' + path("M210 510H500", o["middle of the 2 × 200 kΩ", "D0"], 9) + resistor(210, 455, True) + resistor(210, 565, True) + dot(210, 510, 8, INK) + dot(500, 510) + text(520, 520, "D0", 28, anchor="start") + text(180, 464, "200 kΩ", 26, anchor="end") + text(180, 574, "200 kΩ", 26, anchor="end") + text(210, 386, "BAT +", 26) + text(210, 652, "GND", 26)
    save("doser-wiring", g + text(750, 1130, "100 µF capacitor across the driver: + on VIN, − on GND. Check the battery + and − with a meter before you solder it.", 28, RED), 1500, 1170)

def route():
    """The cable between the nose and the grinder. Outlines cut from the 3D model."""
    r = json.load(open(ROOT / "tools/data/cable_route.json")); X = lambda x: 60 + (x + 45) * 11.4; Y = lambda z: 780 - z * 11.4
    part = lambda k, c: f'<path fill-rule="evenodd" fill="{c}" stroke="{INK}" stroke-width="2.5" d="' + "".join("M" + "L".join(f"{X(a):.1f} {Y(b):.1f}" for a, b in w) + "Z" for w in r[k]) + '"/>'
    line = lambda P, c, w: path("M" + "L".join(f"{X(a):.1f} {Y(b):.1f}" for a, b in P), c, w)
    clip = '<clipPath id="c"><rect x="60" y="80" width="1560" height="720"/></clipPath>'
    g = clip + text(60, 60, "Side view, cut through the middle", 38, anchor="start") + f'<path d="M40 {Y(0)}H1660" stroke="{GREY}" stroke-width="4"/>' + text(1655, Y(0) + 34, "table", 26, GREY, "end")
    g += '<g clip-path="url(#c)">' + part("socle", "#eef0f2") + part("nez", "#c9ced4") + part("vitre", "#222") + part("capot", ORANGE) + box(X(29), Y(5.7), 80, 33, "#eef0f2", RED, 2, 4) + "</g>"
    g += line([(-4, 22), (6, 13), (11.5, 8), (11.5, 1.5), (32.5, 1.5), (32.5, 14), (45, 20), (66, 20)], RED, 11) + box(X(66), Y(27), 290, 160, "#eef7f0", GREEN) + text(X(66) + 145, Y(20) + 10, "link board", 30)
    g += text(X(62), Y(38), "inside of the grinder: not drawn,\ncheck the free space", 28, GREY, bold=False) + text(X(-25), Y(48), "screen nose", 30)
    under = lambda x, y, lx, ly, t, sub, c: f'<path d="M{x} {y}L{lx + 60} {ly - 32}" stroke="#fff" stroke-width="7"/><path d="M{x} {y}L{lx + 60} {ly - 32}" stroke="{c}" stroke-width="3"/>' + dot(x, y, 7, c) + text(lx, ly, t, 30, c, "start") + text(lx, ly + 32, sub, 24, GREY, "start", False)
    g += under(X(11.5), Y(4), 200, 880, "Exit hole, already in the cover", "7 × 10 mm", GREEN) + under(X(32.5), Y(4.2), 900, 880, "Hole you make", "in the soft underside of the grinder, right opposite", RED) + under(X(24), Y(1.5), 640, 970, "3 mm of free height", "Use 6 thin wires laid flat, 2.5 mm thick at most. No round sheath.", INK)
    x, y = (lambda v: 60 + (v + 45) * 11.4), (lambda v: 1420 + v * 5.6)
    g += text(60, 1070, "Seen from below, grinder laid on its side", 38, anchor="start") + box(x(-28.5), y(-52), 553, 582, "#f6b26b", INK, 40) + box(x(21), y(-52), 855, 582, "#9aa1a8", INK, 6)
    g += "".join(path(f"M{x(11.5)} {y(i * 2.6)}H{x(32.5)}", c, 6) for i, c in zip((-2.5, -1.5, -.5, .5, 1.5, 2.5), (x[2] for x in CABLES["screen"][3]))) + box(x(7.5), y(-10), 90, 112, "none", GREEN, 4, 6) + box(x(28.5), y(-10), 90, 112, "none", RED, 4, 6)
    g += text(x(5), y(2), "cable leaves here", 30, anchor="end") + text(x(-8), y(44), "under the nose", 28, GREY, bold=False) + text(x(39), y(2), "and enters here", 30, "#fff", "start") + text(x(60), y(44), "under the grinder", 28, "#fff", bold=False)
    save("cable-route", g, 1700, 1750)

if __name__ == "__main__":
    cable("knob", "Knob, pin number", "Screen", "The two resistors go to 3V3, never to 5 V.")
    cable("scale", "Scale module HX711", "Screen", "VCC goes to 3V3. On 5 V it could damage the screen.")
    cable("bar", "Weighing bar, wire", "Scale module HX711")
    for f in (overview, motherboard, pins, doser, route): f()
    flush()
