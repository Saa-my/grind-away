"""The "how it works" pictures: scale, dose and hoppers. Outlines and photos come from tools/data.

    python3 tools/explain.py          writes docs/img/scale-*.png, dose.png and hopper-*.jpg
"""
import json, math
from draw import *
from wiring import CABLES

DATA = ROOT / "tools/data"
FIXED, FIXED_LINE, SHELL, WEIGHED, WEIGHED_LINE, BAR, BAR_LINE, COFFEE = "#dfe3e6", "#7d8890", "#b4bcc2", "#f6c56b", "#a86c08", "#d8442f", "#8f2415", "#6b4128"
W, H = 1600, 1000

def sheet(name, title, intro, body): save(name, f'<rect width="{W}" height="{H}" fill="#fff"/>' + body + text(50, 66, title, 50, INK, "start") + text(50, 112, intro, 29, GREY, "start", False), W, H)
def line(pts, colour=INK, width=2, extra=""): return f'<polyline points="{" ".join("%.1f,%.1f" % p for p in pts)}" stroke="{colour}" stroke-width="{width}" {extra}/>'
def label(x, y, lx, ly, title, sub="", anchor="start", colour=INK, size=30):
    """A name tied to a point of the drawing. The second text may have several lines."""
    return callout(x, y, lx, ly, title, "", colour, anchor, size) + (text(lx, ly + 31, sub, 25, GREY, anchor, False) if sub else "")
def straight(x0, y0, x1, y1, colour=RED, width=9): return arrow(f"M{x0:.1f} {y0:.1f}L{x1:.1f} {y1:.1f}", colour, width)
def number(x, y, n, colour=INK): return f'<circle cx="{x:.1f}" cy="{y:.1f}" r="21" fill="{colour}"/>' + text(x, y + 10, n, 28, "#fff")
def window(name, x, y, w, h, body): return f'<clipPath id="{name}"><rect x="{x}" y="{y}" width="{w}" height="{h}"/></clipPath><g clip-path="url(#{name})">{body}</g>'

class View:
    """Turns millimetres of the 3D model into pixels."""
    def __init__(s, x, y, scale): s.x, s.y, s.k = x, y, scale
    def at(s, a, b): return s.x + a * s.k, s.y - b * s.k
    def cut(s, loops, fill, edge): return '<path d="' + "".join("M" + "L".join("%.1f %.1f" % s.at(*q) for q in c) + "Z" for c in loops) + f'" fill="{fill}" stroke="{edge}" stroke-width="1.8" fill-rule="evenodd" stroke-linejoin="round"/>'
    def rect(s, a0, a1, b0, b1, fill, edge="none", width=1.8, extra=""):
        x, y = s.at(a0, b1); return f'<rect x="{x:.1f}" y="{y:.1f}" width="{(a1 - a0) * s.k:.1f}" height="{(b1 - b0) * s.k:.1f}" fill="{fill}" stroke="{edge}" stroke-width="{width}" {extra}/>'

OUT = json.loads((DATA / "dock_outlines.json").read_text())

def what_is_weighed():
    side = OUT["side"]
    def scene(v): return "".join(v.cut(side[k], FIXED, FIXED_LINE) for k in ("base", "feet", "body", "ring", "nose", "cover")) + v.cut(side["housing"], SHELL, GREY) + "".join(v.cut(side[k], WEIGHED, WEIGHED_LINE) for k in ("carrier", "upright", "fork", "tray")) + v.cut(side["cup"], "#fbe3b3", WEIGHED_LINE) + v.rect(116.35, 129.05, 65.65, 78.35, BAR, BAR_LINE)
    v, z = View(150, 900, 4.1), View(1225 - 88 * 13, 790 + 44 * 13, 13); X = v.at
    g = window("a", 30, 150, 1160, 770, scene(v))
    for a, b in (((61.5, 118), (61.5, 62)), ((74, 53.4), (94, 53.4)), ((104.5, 58), (104.5, 84)), ((108, 95), (118, 95)), ((122.7, 91), (122.7, 82.5))): g += straight(*X(*a), *X(*b))
    g += label(*X(39.4, 105), 250, 440, "Cup", "sits on the tray", "end") + label(*X(33, 47.4), 235, 620, "Steel tray", "1 mm sheet", "end")
    g += label(*X(131, 135), 740, 270, "Upright and fork", "for the portafilter") + label(*X(133, 97), 740, 395, "Carrier", "holds the tray and the fork") + label(*X(127, 72), 740, 520, "Weighing bar", "the carrier is screwed\nonto it", colour=BAR) + label(*X(133.5, 58), 740, 660, "Fixed housing", "clamped on the column")
    g += text(*X(190, 21), "Base of the grinder", 27, GREY)
    for i, (fill, edge, a, b) in enumerate(((WEIGHED, WEIGHED_LINE, "Weighed", "cup and what holds it"), (BAR, BAR_LINE, "Measures", "the bar, it bends a little"), (FIXED, FIXED_LINE, "Fixed", "grinder and housing"))): g += box(1225, 170 + i * 80, 42, 42, fill, edge, 7, 2) + text(1284, 190 + i * 80, a, 30, INK, "start") + text(1284, 220 + i * 80, b, 25, GREY, "start", False)
    g += text(1225, 440, "Close-up under the tray", 29, INK, "start") + text(1225, 473, "0.9 mm of air. A crumb stuck\nhere makes the weight wrong.", 25, GREY, "start", False)
    g += window("b", 1225, 525, 325, 265, '<rect x="1225" y="525" width="325" height="265" fill="#fff"/>' + scene(z)) + box(1225, 525, 325, 265, "none", INK, 4) + v.rect(88, 113, 44, 64.4, "none", INK, 2.5, 'stroke-dasharray="7 5"')
    g += text(1225, 830, "Measure before you order:\nthe space under the spout. In the\n3D model the cup rim catches\nthe spout by 0.4 mm.", 26, RED, "start")
    sheet("scale-1-load", "The cup rests on one part only, the bar", "The grinder cut in half, seen from the side. Follow the red arrows from the cup to the bar.", g)

def bar_held():
    v = View(800, 1262, 10.6); X = v.at; along = OUT["along"]
    g = window("c", 185, 140, 1230, 670, v.cut([[(-58, 40), (58, 40), (58, 46), (-58, 46)]], FIXED, FIXED_LINE) + v.cut(along["housing"], SHELL, GREY) + v.cut(along["carrier"], WEIGHED, WEIGHED_LINE) + v.cut(along["upright"], WEIGHED, WEIGHED_LINE))
    g += v.rect(-35.7, 44.3, 65.65, 78.35, BAR, BAR_LINE, 2, 'rx="4"')
    for edge in (f'stroke="{BAR_LINE}" stroke-width="4"', ""):          # edges first, then white, because the two holes join
        for a in (-.2, 8.8): x, y = X(a, 72); g += f'<circle cx="{x}" cy="{y}" r="{4.8 * 10.6}" fill="#fff" {edge}/>'
    g += v.rect(-.2, 8.8, 71, 73, "#fff")
    for y in (-15.7, -30.7): g += v.rect(y - 2.5, y + 2.5, 47.5, 72.5, "#cfe0f5", INK) + v.rect(y - 4.2, y + 4.2, 47.5, 50.5, "#cfe0f5", INK)
    for y in (24.3, 39.3): g += v.rect(y - 2, y + 2, 69.5, 98.5, "#cfe0f5", INK) + v.rect(y - 3.5, y + 3.5, 94.5, 98.5, "#cfe0f5", INK)
    g += v.rect(-43, -39, 88.8, 98.8, "none", INK, 2, 'stroke-dasharray="6 4"') + line([X(-45.5, 88.5), X(-33, 88.5)], INK, 2, 'stroke-dasharray="6 4"') + straight(*X(31.8, 97), *X(31.8, 82))
    g += label(*X(-30.7, 58), 400, 880, "Fixed end", "2 M5 screws, from below") + label(*X(39.3, 84), 1400, 330, "Loaded end", "2 M4 screws,\nfrom above") + label(*X(8.8, 69), 790, 880, "Two holes that join", "the bar is thin here,\nso it bends here", colour=BAR)
    g += label(*X(-42, 89.2), 240, 300, "Stops", "4 screws set\nto 0.3 mm. They\nhold the carrier\nif you press\ntoo hard", "end") + label(*X(34, 60), 1180, 880, "Gap", "this end touches nothing,\nso it can go down")
    g += text(*X(-27, 94), "Carrier (weighed)", 29, "#6f4703") + text(*X(22, 48.6), "Housing (fixed)", 28)
    sheet("scale-2-bar", "The bar is held at one end and loaded at the other", "Cut along the bar, seen from behind the grinder. The dashed outline is one of the 4 stops.", g)

def gauges():
    def bar(ox, oy, d):
        L, h = 560, 92
        def P(x, y): u = min(max((x - 170) / 220, 0), 1); return ox + x, oy + y + d * u * u * (3 - 2 * u)
        edge = [P(x, 0) for x in range(0, L + 1, 10)] + [P(x, h) for x in range(L, -1, -10)]
        hole = [P(218 + 36 * math.cos(math.radians(k)), 46 + 36 * math.sin(math.radians(k))) for k in range(20, 341, 8)] + [P(x, 34) for x in range(256, 308, 10)] + [P(342 + 36 * math.cos(math.radians(k)), 46 + 36 * math.sin(math.radians(k))) for k in range(200, 521, 8)] + [P(x, 58) for x in range(300, 250, -10)]
        draw = lambda q: "M" + "L".join("%.1f %.1f" % p for p in q) + "Z"
        o = f'<path d="{draw(edge)}{draw(hole)}" fill="{BAR}" fill-rule="evenodd" stroke="{BAR_LINE}" stroke-width="2"/><path d="M{ox - 14} {oy - 30}V{oy + h + 30}" stroke="{INK}" stroke-width="8"/>'
        for n, x, y, up in ((1, 218, -9, 1), (2, 342, -9, 0), (3, 218, h + 9, 0), (4, 342, h + 9, 1)):
            px, py = P(x, y); c = GREY if not d else BLUE if up else WEIGHED_LINE
            o += box(px - 32, py - 8, 64, 16, c, "none", 3, 0) + text(px, py + (-18 if y < 0 else 42), n, 29, c)
        return o
    g = text(50, 190, "Empty", 32, INK, "start") + bar(110, 250, 0) + text(50, 480, "With a load (bend drawn far too large)", 32, INK, "start") + bar(110, 550, 62) + straight(625, 505, 625, 580)
    g += text(50, 800, "4 gauges are glued on the bar.", 29, INK, "start") + box(50, 826, 44, 18, BLUE, "none", 3, 0) + text(108, 845, "stretched: its resistance goes up", 28, INK, "start", False) + box(50, 866, 44, 18, WEIGHED_LINE, "none", 3, 0) + text(108, 885, "squeezed: its resistance goes down", 28, INK, "start", False) + text(50, 940, "The real bend is a fraction of a millimetre.", 27, GREY, "start", False)
    cx, cy, r = 1150, 455, 190; top, low, left, right = (cx, cy - r), (cx, cy + r), (cx - r, cy), (cx + r, cy)
    g += line([top, left, low, right, top], INK, 3)
    for a, b, n, c in ((top, left, 2, WEIGHED_LINE), (left, low, 1, BLUE), (top, right, 4, BLUE), (right, low, 3, WEIGHED_LINE)):
        x, y = (a[0] + b[0]) / 2, (a[1] + b[1]) / 2; g += f'<rect x="{x - 46}" y="{y - 20}" width="92" height="40" rx="5" fill="{c}" transform="rotate({45 if (b[0] - a[0]) * (b[1] - a[1]) > 0 else -45} {x} {y})"/>' + text(x, y + 10, n, 29, "#fff")
    for (x, y), n, s, dx, dy, a in ((top, "E+", "red wire", 18, -26, "start"), (low, "E−", "black wire", 18, 24, "start"), (left, "A+", "green wire", -20, -8, "end"), (right, "A−", "white wire", 20, -8, "start")): g += dot(x, y, 8, INK) + text(x + dx, y + dy, n, 32, INK, a) + text(x + dx, y + dy + 30, s, 26, GREY, a, False)
    g += line([(cx - r + 14, cy), (cx + r - 14, cy)], BAR, 3, 'stroke-dasharray="9 6"') + f'<circle cx="{cx}" cy="{cy}" r="56" fill="#fff" stroke="{BAR}" stroke-width="4"/>' + text(cx, cy + 9, "signal", 29, BAR)
    g += text(830, 190, "The 4 gauges, wired as a diamond", 32, INK, "start")
    g += text(830, 748, "Empty", 29, INK, "start") + text(1020, 748, "the 4 gauges are almost equal, signal near 0", 27, INK, "start", False) + text(830, 794, "With a load", 29, INK, "start") + text(1020, 794, "A+ rises and A− falls, the signal follows", 27, INK, "start", False)
    g += text(830, 860, "The signal is tiny: less than one thousandth of a volt\nfor 1 kg. That is the usual value for these bars.\nWe did not check the datasheet of this one.", 27, GREY, "start", False)
    sheet("scale-3-gauges", "The bar bends a little and four gauges feel it", "A heavier cup bends the bar more and gives a larger electrical signal.", g)

def signal_to_grams():
    step, zero, grams = 430, 412000, 18.2; reading = round(zero + step * grams)
    assert round((reading - zero) / step, 1) == grams
    g = ""
    for x, w, a, s in ((50, 280, "Bar", "tiny signal"), (500, 330, "HX711 module", "in the housing of the dock"), (1050, 500, "Screen", "in the nose, does the maths")): g += box(x, 160, w, 320, "#f7f8f9", GREY) + text(x + w / 2, 206, a, 34) + text(x + w / 2, 240, s, 26, GREY, bold=False)
    g += f'<path d="M90 330h200v74h-200z M145 367a22 22 0 1 0 44 0a22 22 0 1 0 -44 0z M195 367a22 22 0 1 0 44 0a22 22 0 1 0 -44 0z" fill="{BAR}" fill-rule="evenodd" stroke="{BAR_LINE}" stroke-width="2"/>' + text(665, 325, "makes the signal larger,\nturns it into a number,\n10 times per second", 29, INK, bold=False)
    g += f'<image x="1090" y="272" width="420" height="188" href="file://{IMG}/screen-weight.png"/>'
    for cable, x0, x1 in (("bar", 330, 500), ("scale", 830, 1050)):

        for i, (a, b, colour, _) in enumerate(CABLES[cable][3]):
            y = 305 + i * 50; g += path(f"M{x0} {y}H{x1}", colour, 6) + text((x0 + x1) / 2, y - 12, f"{b} {a}" if cable == "bar" else f"{a} to {b}", 25)
    g += text(940, 525, "4-wire cable", 27, GREY, bold=False) + text(50, 600, "The maths inside the screen, with example numbers", 34, INK, "start")
    for x, w, a, b, c, on in ((50, 340, f"{reading:,}", "number read", "mean of the readings", 0), (460, 330, f"{zero:,}", "the zero", "stored by the tare", 0), (860, 300, step, "steps per gram", "learned by calibration", 0), (1230, 320, f"{grams} g", "weight shown", "", 1)): g += box(x, 630, w, 160, "#fdecc8" if on else "#fff", WEIGHED_LINE if on else GREY) + text(x + w / 2, 686, a, 44) + text(x + w / 2, 728, b, 29) + text(x + w / 2, 762, c, 26, GREY, bold=False)
    for x, s in ((425, "−"), (825, "÷"), (1195, "=")): g += text(x, 725, s, 50)
    g += text(50, 850, "Tare: the weight of the cup goes into the zero, so only the coffee is left.\nCalibration: do it once with a known mass, for the tray and then for the fork.", 29, INK, "start", False) + text(50, 945, "Connect VCC to 3V3, never to 5 V. 5 V would damage the screen.", 30, RED, "start")
    sheet("scale-4-grams", "The signal becomes a number, then grams", "The module measures. The screen removes the zero and converts to grams.", g)

def dose():
    """Starting values of the firmware: 0.065 g per turn, 1100 rpm, 1 s of delay, 0.2 g kept in the spout."""
    goal, kept, delay, flow = 18, .2, 1, .065 * 1100 / 60; cut = goal - kept - flow * delay
    t0 = 1.5; tc = t0 + cut / flow; tk = tc + 5; pts = [(0, 0), (t0, 0), (tc, cut), (tc + delay, goal - kept), (tk, goal - kept), (tk + .15, goal), (tk + 4, goal)]
    def curve(x, y, kx, ky, a0, b0): P = lambda a, b: (x + (a - a0) * kx, y - (b - b0) * ky); return P, line([P(*p) for p in pts], COFFEE, 7, 'stroke-linejoin="round"')
    P, l = curve(130, 720, 34, 26, 0, 0); g = ""
    for k in (0, 5, 10, 15): g += line([P(0, k), P(25, k)], "#e3e7ea", 1.5) + text(116, P(0, k)[1] + 8, k, 26, GREY, "end", False)
    g += line([P(0, 18), P(25, 18)], BLUE, 2.5, 'stroke-dasharray="9 6"') + text(116, P(0, 18)[1] + 8, "18 g", 28, BLUE, "end") + line([P(0, 0), P(25, 0)]) + "".join(text(P(k, 0)[0], 754, f"{k} s", 26, GREY, bold=False) for k in range(0, 26, 5)) + l + text(50, 180, "Weight of coffee", 28, GREY, "start")
    g += number(*P(.8, 1.6), 1) + number(P(8, 7.5)[0] - 36, P(8, 7.5)[1] - 26, 2)
    x0, x1 = P(tc - .8, 0)[0], P(tk + 1.2, 0)[0]; g += box(round(x0), round(P(0, 18.7)[1]), round(x1 - x0), 78, "none", INK, 0, 2, "7 5")
    Q, l2 = curve(1075, 690, 62, 205, tc - .8, 16); g += text(1050, 180, "Close-up of the end of the dose", 31, INK, "start") + box(1050, 205, 500, 515, "#fafbfb", INK, 6, 2) + window("l", 1050, 205, 500, 515, line([Q(0, 18), Q(30, 18)], BLUE, 2.5, 'stroke-dasharray="9 6"') + l2)
    x, y = Q(tc, cut); g += dot(x, y, 9, RED) + number(x + 40, y + 8, 3) + text(x + 72, y + 14, f"motor off at {cut:.1f} g", 29, RED, "start")
    x, y = Q(tc + delay, goal - kept); g += number(x + 34, y + 44, 4) + text(x + 66, y + 54, f"{flow:.1f} g still falls", 29, INK, "start")
    x, y = Q(tk, goal); g += number(x - 4, y - 42, 5) + text(x - 36, y - 32, f"knocker, {kept} g", 29, INK, "end") + text(1064, Q(0, 18)[1] + 30, "18 g", 27, BLUE, "start")
    for i, (a, b) in enumerate((("You press the knob", "the weight goes to 0,\nthe grinder starts"), ("The coffee falls", f"about {flow:.1f} g per second"), ("The screen cuts early", "it knows more is coming"), ("The burrs slow down", "the last coffee lands"), ("You tap the knocker", "the spout empties"))):
        x = 50 + i * 305; g += number(x + 21, 822, i + 1) + text(x + 52, 832, a, 27, INK, "start") + text(x + 52, 863, b, 25, GREY, "start", False)
    g += text(50, 960, "This curve is calculated from the starting values of the firmware. The firmware corrects them after each dose.", 26, GREY, "start", False)
    sheet("dose", "The screen stops the grinder a little before the dose", f"Example for 18 g. The motor stops at {cut:.1f} g, because {flow:.1f} g and then {kept} g still arrive.", g)

SPOTS = json.loads((DATA / "hopper/points.json").read_text())
class Photo:
    def __init__(p, name, x=0, y=0, w=W, h=H): p.n, p.b = SPOTS[name], (x, y, w, h); p.svg = f'<image href="file://{DATA}/hopper/{name}.jpg" x="{x}" y="{y}" width="{w}" height="{h}"/>'
    def at(p, k): x, y, w, h = p.b; u, v = p.n[k]; return x + u * w, y + (1 - v) * h
    def label(p, k, lx, ly, title, sub="", dx=0, dy=0): x, y = p.at(k); return label(x + dx, y + dy, lx, ly, title, sub, "end" if lx < x else "start")
def flow(*pts): d = "M" + "L".join("%.0f %.0f" % q for q in pts); return f'<path d="{d}" stroke="#fff" stroke-width="17"/>' + arrow(d, RED, 11)
def steps(rows):
    g = '<rect y="845" width="1600" height="155" fill="#fff" opacity=".94"/>'
    for i, (a, b) in enumerate(rows): x = 50 + i * 1510 / len(rows); g += number(x + 21, 895, i + 1, RED) + text(x + 52, 905, a, 29, INK, "start") + text(x + 52, 938, b, 25, GREY, "start", False)
    return g

def hoppers():
    p = Photo("simple-cut"); mx, my = p.at("burrs"); y = p.at("beans")[1]
    sheet("hopper-simple.jpg", "Simple hopper: the beans fall by themselves", "Cut in half. It has no motor and no battery.", p.svg + flow((mx, y + 40), (mx, my - 34)) + p.label("bowl", 330, 250, "Clear bowl", "526 ml, about\n160 to 215 g of beans") + p.label("gate", 330, 480, "Gate, open (orange)", "it lets the beans pass", dx=-14) + p.label("tube", 1270, 560, "Tube", "it goes into the grinder") + p.label("burrs", 1270, 690, "To the burrs", "not drawn here", dx=22)
        + steps((("Open the gate", "The beans fill the tube."), ("Start the grinder", "It takes beans at its own pace."), ("Stop the grinder", "The rest waits in the bowl and tube."))))
    g = ""
    for k, (n, title, sub) in enumerate((("open", "Gate pushed in: open", "Its hole is under the bowl and the beans fall."), ("closed", "Gate pulled out by 22 mm: closed", "Its solid part blocks the way and the beans stay."))):
        x = 30 + k * 780; a, b = Photo("gate-" + n, x, 140, 760, 400), Photo("handle-" + n, x, 552, 760, 330); g += a.svg + b.svg + text(x + 8, 926, title, 34, INK, "start") + text(x + 8, 964, sub, 28, GREY, "start", False)
        if k: q, r = b.at("handle_shut"), b.at("handle"); u = q[0] - r[0], q[1] - r[1]; g += flow((q[0] + u[0] * .5, q[1] + u[1] * .5), (q[0] + u[0] * 2, q[1] + u[1] * 2))
    sheet("hopper-gate.jpg", "Simple hopper: the gate opens or closes the way", "Top row: cut in half. Bottom row: the handle, seen from the other side of the grinder.", g)
    p = Photo("doser-cut"); a, b, h, m = (p.at(k) for k in ("auger0", "auger1", "hole", "burrs"))
    sheet("hopper-doser.jpg", "Doser hopper: an auger brings the beans little by little", "Cut in half. The motor turns the auger, and the auger pushes the beans to the hole.", p.svg + flow((a[0], a[1] + 62), (b[0] - 8, b[1] + 62)) + flow((h[0], h[1] + 14), (h[0], m[1] - 54)) + p.label("beans", 330, 250, "Beans", "510 ml, about\n150 to 210 g") + p.label("auger", 330, 400, "Auger (orange)", "5 to 25 turns per minute") + p.label("plug", 330, 530, "Front plug", "comes off to clean\nthe auger")
        + p.label("battery", 1270, 330, "Battery", "charges by USB-C") + p.label("board", 1270, 450, "Doser board", "talks to the screen by radio", dx=26, dy=-4) + p.label("motor", 1270, 570, "Motor", "also counts its turns") + p.label("burrs", 1270, 690, "To the burrs", "not drawn here", dx=22)
        + steps((("Beans fall on the auger", "When it stops, it must hold them."), ("The auger turns", "About 1.3 g per turn, calculated."), ("Beans drop a few at a time", "18 g in 33 s to 2 min 40, calculated."))))
    p = Photo("doser-controls")
    sheet("hopper-doser-controls.jpg", "Doser hopper: the controls and the running order", "In Doser mode one press on the screen knob runs the four steps. Without the screen, do them by hand.", p.svg + p.label("knob", 1130, 540, "Doser knob", "turn: speed\npress: wake, start or stop\nhold for 3 s: pair with the screen") + p.label("usb", 380, 480, "USB-C socket", "charges the battery", dx=-4)
        + steps((("Grinder on", "Always first."), ("Auger starts", "Beans arrive slowly."), ("Auger stops", "The dose is poured."), ("Grinder off after 6 s", "Time to empty itself."))))

what_is_weighed(); bar_held(); gauges(); signal_to_grams(); dose(); hoppers()
flush()
