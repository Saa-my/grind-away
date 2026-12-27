"""Every printed part of the mod: what it is, how to order it, what to check when it arrives.

    python3 tools/order_sheets.py          writes SETTINGS.txt next to each part, and the part tables in hardware/*/README.md

The form choices were read on the JLC3DP order form on 2026-12-26 for the Timemore 078S. Nobody asked for a price for the DF64 parts.
The prices are the volume of the STL multiplied by the rate below. The rate comes from the 078S parts.
"""
import re, struct, textwrap
from wiring import ROOT

CARE = "The resin bends at about 59 °C and dislikes sunlight. Keep it out of the dishwasher. It breaks more easily than nylon, so tighten the screws gently."
BLACK_CARE = "The resin bends between 54 and 65 °C and dislikes sunlight. It breaks more easily than nylon, so tighten the screws gently."
GLUE = "Try each insert dry. Then glue it with epoxy, level with the surface. Never use a hot iron, because the resin can crack. Keep the glue out of the thread. Let it harden before you put a screw in."
FOOD = "No food safety certificate was found for this material. Ask for a written one before coffee touches it."
HOLES = "Please keep all holes open."
BOX, BRACKET = "Enclosure、Block、Plate、Cylinder、Category then Plastic Base -HS Code 392690", "Connectors、Brackets、fasteners Category then Plastic Bracket -HS Code 392690"
RATE = dict(white=.078, black=.18, clear=.17, nylon=.249)        # dollars per cm³

# material: (technology, material, colour, finish, short name)
MATERIALS = dict(
    white=("SLA(Resin)", "9600 Resin", "White", "Yes, then Sanding and General Sanding", "9600 resin, white"),
    black=("SLA(Resin)", "JLC Black Resin", "Black", "Yes, then Sanding and General Sanding", "JLC Black Resin"),
    clear=("SLA(Resin)", "8001 Resin", "Transparent", "Yes, then Oil Spraying (it includes sanding)", "8001 resin, transparent"),
    nylon=("SLS(Nylon)", "3201PA-F Nylon", "Grayish Black", "No (grey black is the colour of the material)", "3201PA-F nylon, grey black"))

FIRST = "Order it first, together with the other gauges."
SCREEN_OK = "Order it when the two screen gauges fit, when a photo shows no live part of the ionizer at the sides of the chute (check A3), and when you have the M5Stack Dial and its two plugs in your hands."
DOCK_OK = "Order it when the three dock gauges fit, and when you have measured the load cell you received."
HOPPER_OK = "Order it when the collar gauge fits, and when you have measured how deep the first turning part is."

def stl(folder, module):
    """Volume in cm³ and size in cm, read from the STL."""
    d = (ROOT / "hardware" / module / folder / f"{folder[2:]}.stl").read_bytes(); n = struct.unpack("<I", d[80:84])[0]; v, lo, hi = 0, [1e9] * 3, [-1e9] * 3
    for i in range(n):
        f = struct.unpack("<9f", d[96 + 50 * i:132 + 50 * i]); a, b, c = f[:3], f[3:6], f[6:]
        v += a[0] * (b[1] * c[2] - b[2] * c[1]) - a[1] * (b[0] * c[2] - b[2] * c[0]) + a[2] * (b[0] * c[1] - b[1] * c[0])
        for p in (a, b, c): lo = [min(x, y) for x, y in zip(lo, p)]; hi = [max(x, y) for x, y in zip(hi, p)]
    return abs(v) / 6000, " x ".join(f"{(h - l) / 10:.1f}" for l, h in zip(lo, hi)) + " cm"

def part(module, folder, what, when, material, product, remark, checked, arrival):
    v, size = stl(folder, module); return dict(folder=folder, what=what, when=when, price=max(.3, round(v * RATE[material], 1)), material=material, size=size, product=product, remark=remark, checked=[f"Volume: {v:.1f} cm³. One closed solid."] + checked, arrival=arrival)

PARTS = dict(
  screen=[
    part("screen", "0-chute-gauge", "Slice of the clamp that checks the size of the chute.", FIRST, "white", BRACKET, "No special requirement.", ["Drawn gap to the chute: 0.3 mm on each side."], ["Pull the plug out. Slide the gauge on the chute from the front.", "It must go in without force and touch the back plate.", "If it does not, write down the real width of the chute at that height. The drawing can be wrong by 1 to 3.5 mm there. Do not order parts 1 and 2 before it is corrected."]),
    part("screen", "0-dial-gauge", "Ring that checks the hole for the M5Stack Dial.", FIRST, "black", BRACKET, "No special requirement.", [], ["Push the Dial in from the front. It must go in without force and must not rattle.", "If you print it at home, use the same resin as for the shell. Another machine gives another hole."]),
    part("screen", "1-shell", "Shell that holds the M5Stack Dial and clamps on the chute.", SCREEN_OK, "black", BOX, HOLES + " Visible part: please avoid marks on the outside.", ["Gap to the adjustment ring: 4.4 mm. Gap to the body: 0.6 mm."], ["Glue 2 M3 brass inserts, 4.0 mm outer diameter and 3 mm long, under the round housing.", "Glue 1 M3 brass insert, 4.0 mm outer diameter and 4 mm long, in the boss of the clamp.", GLUE, BLACK_CARE]),
    part("screen", "2-pad", "Small pad between the clamp screw and the chute.", SCREEN_OK, "nylon", BRACKET, "Very small part, please do not lose it.", ["Nylon, so that the screw does not mark the chute."], ["Glue it on the tip of the M3x8 grub screw."])],
  dock=[
    part("dock", "0-base-gauge", "Gauge that checks the outline of the base and the front of the body.", FIRST, "white", BOX, "No special requirement.", [], ["Remove the original fork and lay the gauge on the base.", "It must touch the body at the back and follow the edge of the base."]),
    part("dock", "0-height-gauge", "Block that checks the space under the spout.", FIRST, "white", BOX, "No special requirement.", ["Height: 20.2 mm. It stands for the dock under your cup."], ["Put it on the bare base with your cup on top. The cup must pass under the spout."]),
    part("dock", "0-portafilter-gauge", "Flat fork that checks the ears of your portafilter.", FIRST, "white", BRACKET, "No special requirement.", ["Drawn for a 58 mm portafilter. Its size comes from shop pages."], ["Slide your portafilter in. Both ears must rest on the gauge."]),
    part("dock", "1-base-cover", "Cover on the base of the grinder. It holds the load cell and the scale board.", DOCK_OK, "white", BOX, HOLES, [], ["Try the load cell, the board and the screws dry.", CARE]),
    part("dock", "2-plate", "Weighing plate. It carries the cup and the two rods.", DOCK_OK, "white", BOX, HOLES, ["Gap to the cover: 0.8 mm."], ["Clean the two sleeves with an 8 mm drill bit, by hand.", CARE]),
    *[part("dock", f"3-arm-{s}", f"Arm that carries the {s} ear of the portafilter.", DOCK_OK, "nylon", BRACKET, "Please keep all holes open and remove all powder from inside.", ["Nylon, because the portafilter arrives hot and the resin bends at about 59 °C."], ["Glue one M4 brass insert, 6.3 mm outer diameter and 8.1 mm long.", "It must slide on the rod by hand. Sand the hole if it rubs."]) for s in ("left", "right")],
    *[part("dock", f"4-clip-{s}", f"Clip that holds the {s} ear down.", DOCK_OK, "nylon", BRACKET, "Please keep all holes open and remove all powder from inside.", [], ["It must fall down the rod by its own weight. Sand the hole if it rubs."]) for s in ("left", "right")]],
  hopper=[
    part("hopper", "0-collar-gauge", "Slice of the neck that checks the collar of the grinder.", FIRST, "white", BOX, "No special requirement.", ["The collar is 76.3 mm on the drawing. Two owners measured 77.0 and 77.1 mm, probably on the first generation."], ["Pull the plug out. Remove the original bellows and lay the gauge on the collar.", "It must slide on by hand and must not touch the adjustment ring."]),
    part("hopper", "1-tank", "Clear tank for the beans.", HOPPER_OK, "clear", BOX, "Transparent part, both inside and outside are visible. Please sand and oil spray both sides. Keep the 4 blind holes free of varnish.", ["Small bubbles are possible. JLC3DP does not promise perfect clarity."], ["Clean the 4 holes by hand with a 4.2 mm drill bit.", "Glue 4 M3 brass inserts, 4.0 mm outer diameter and 5 mm long.", GLUE, "The resin bends at about 53 °C and dislikes sunlight. Keep it out of the dishwasher.", FOOD]),
    part("hopper", "2-lid", "Flat lid with a fixed grid. The grid keeps fingers away from the burrs.", HOPPER_OK, "white", BOX, HOLES + " Visible part: please avoid marks on the top face.", ["Grid: 20 square holes of 11.6 mm. From the grid to the top edge of the grinder: 85 mm in a straight line.", "Nobody tried how fast beans fall through this grid."], ["Pour some of your beans through the grid. They must fall when you shake the lid a little. If they do not, do not use this lid. Never cut the grid.", "Always fix the lid with its 4 screws.", CARE, FOOD]),
    part("hopper", "3-cap", "Flat cap. It lies on the grid, level with the lid.", HOPPER_OK, "white", BOX, "Visible part: please avoid marks on the top face.", [], ["It must drop into the lid by hand. Sand its edge if it rubs.", FOOD]),
    part("hopper", "4-neck", "Neck that clamps on the collar and carries the tank and the gate.", HOPPER_OK, "white", BOX, HOLES, ["Gap to the adjustment ring: 12.9 mm."], ["Glue the M4 nut in its hexagon.", "Slide the gate in. Sand the gate if it rubs.", CARE, FOOD]),
    part("hopper", "5-gate", "Gate that holds the beans back.", HOPPER_OK, "white", BOX, "No special requirement.", [], ["It must slide by hand.", FOOD])])

def sheet(p):
    name = p["folder"]; out = [name, "=" * len(name), "", p["what"]]
    head = lambda t: out.extend(["", "", t, "-" * len(t), ""])
    bullets = lambda rows: out.extend("- " + r for r in rows)
    tech, material, colour, finish, _ = MATERIALS[p["material"]]
    out += [p["when"], f"Estimated from the volume: ${p['price']:.2f} without shipping or taxes. Nobody asked for a price."]; head("ORDER ON JLC3DP")
    out += ["Site: https://jlc3dp.com/3d-printing-quote", f"Send {name[2:]}.stl and open \"Edit Specifications\".", ""]
    out += [f"{k:<18}: {v}" for k, v in (("Size to check", "about " + p["size"]), ("3D Technology", tech), ("Material", material), ("Color", colour), ("Surface Finish", finish), ("Thread", "No"), ("Package Box", "With JLC3DP Logo, or Blank Box"), ("Qty", "1"), ("Product Desc", p["product"]))]
    out += ["", "Remark to paste, on one line:", p["remark"]]; head("CHECKED ON THE 3D MODEL"); bullets(p["checked"]); head("WHEN IT ARRIVES"); bullets(p["arrival"])
    wrap = lambda l: l if l.startswith(("Site", "Product", p.get("remark", "\0"))) else textwrap.fill(l, 92, subsequent_indent="  " if l.startswith("- ") else "", break_long_words=False)
    return "\n".join(wrap(l) if l else "" for l in out) + "\n"

def table(module):
    rows = ["| Part | What it is | Material | Price | Order now? |", "|---|---|---|---:|---|"]
    for p in PARTS[module]:
        now = "**yes, first**" if p["when"] == FIRST else {SCREEN_OK: "after the gauges **and the photo of the ionizer** (check A3)", HOPPER_OK: "after the gauge **and the depth of the burrs** (check A6)"}.get(p["when"], "after the gauges and the measurements")
        rows.append(f"| [{p['folder']}]({p['folder']}/) | {p['what'].split('. ')[0].rstrip('.')} | {MATERIALS[p['material']][4]} | {'$%.2f' % p['price']} | {now} |")
    return "\n".join(rows)

if __name__ == "__main__":
    for module, parts in PARTS.items():
        home = ROOT / "hardware" / module
        for p in parts:
            (home / p["folder"] / "SETTINGS.txt").write_text(sheet(p), encoding="utf-8")
            assert (home / p["folder"] / (p["folder"][2:] + ".step")).exists(), p["folder"]
        page = home / "README.md"; page.write_text(re.sub(r"(<!-- parts -->\n).*?(<!-- end -->)", lambda m: m[1] + table(module) + "\n" + m[2], page.read_text(), flags=re.S)) if page.exists() else print("missing", page)
        print(module, len(parts), "parts, printed parts total $%.2f" % sum(p.get("price", 0) for p in parts))
