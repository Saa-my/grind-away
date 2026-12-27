"""Every printed part of the mod: what it is, how to order it, what to check when it arrives.

    python3 tools/order_sheets.py          writes SETTINGS.txt next to each part, and the part tables in hardware/*/README.md

The form choices were read on the JLC3DP order form on 2026-12-26 for the Timemore 078S. Nobody asked for a price for the Niche Zero parts.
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
SCREEN_OK = "Order it when the badge gauge fits, and when you have the M5Stack Dial and your two plugs in your hands."
DOCK_OK = "Order it when the three dock gauges fit, and when you have measured the load cell you received."
HOPPER_OK = "Order it when the ring gauge fits."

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
    part("screen", "0-badge-gauge", "Gauge that checks the size of the logo.", FIRST, "white", BOX, "No special requirement.", [], ["Hold it on the logo. It must cover it with the same edge all around.", "If it does not, write down the real diameter. Do not order parts 1 and 2 before the drawing is corrected."]),
    part("screen", "1-front", "Front plate that holds the M5Stack Dial.", SCREEN_OK, "black", BRACKET, HOLES + " Visible part: please avoid marks on the front face.", ["Hole for the Dial: 45.3 mm."], ["Push the Dial in. It must go in without force.", "Glue 2 M3 brass inserts, 4.0 mm outer diameter and 5 mm long, in the two small blocks.", GLUE, BLACK_CARE]),
    part("screen", "2-nose", "Shell that sticks to the logo and hides the cables.", SCREEN_OK, "black", BOX, HOLES + " Visible part: please avoid marks on the outside.", ["The logo and the tape carry about 80 g with the screen."], ["Try the front plate in it before you use the tape.", BLACK_CARE])],
  dock=[
    part("dock", "0-base-gauge", "Gauge that checks the outline of the base.", FIRST, "white", BOX, "No special requirement.", [], ["Remove the wooden platform and lay the gauge on the base.", "It must touch the column at the back and follow the edge of the base."]),
    part("dock", "0-height-gauge", "Block that checks the space under the spout.", FIRST, "white", BOX, "No special requirement.", ["Height: 18 mm. It stands for the dock under your cup."], ["Put it on the bare base with your cup on top. The cup must pass under the spout with at least 1 mm to spare.", "In the 3D model 3.6 mm are left, and this number can be wrong by 3 mm."]),
    part("dock", "0-portafilter-gauge", "Flat fork that checks the ears of your portafilter.", FIRST, "white", BRACKET, "No special requirement.", ["Drawn for a 58 mm portafilter. Its size comes from shop pages."], ["Slide your portafilter in. Both ears must rest on the gauge."]),
    part("dock", "1-base-cover", "Cover on the base of the grinder. It holds the load cell and the scale board.", DOCK_OK, "white", BOX, HOLES, [], ["Try the load cell, the board and the screws dry.", CARE]),
    part("dock", "2-plate", "Weighing plate. It carries the cup and the two rods.", DOCK_OK, "white", BOX, HOLES, ["Gap to the cover: 1.2 mm."], ["Clean the two sleeves with an 8 mm drill bit, by hand.", CARE]),
    *[part("dock", f"3-arm-{s}", f"Arm that carries the {s} ear of the portafilter.", DOCK_OK, "nylon", BRACKET, "Please keep all holes open and remove all powder from inside.", ["Nylon, because the portafilter arrives hot and the resin bends at about 59 °C."], ["Glue one M4 brass insert, 6.3 mm outer diameter and 8.1 mm long.", "It must slide on the rod by hand. Sand the hole if it rubs."]) for s in ("left", "right")],
    *[part("dock", f"4-clip-{s}", f"Clip that holds the {s} ear down.", DOCK_OK, "nylon", BRACKET, "Please keep all holes open and remove all powder from inside.", [], ["It must fall down the rod by its own weight. Sand the hole if it rubs."]) for s in ("left", "right")]],
  hopper=[
    part("hopper", "0-ring-gauge", "Gauge that checks the top edge of the grinder and the place of the lid switch.", FIRST, "white", BOX, "No special requirement.", [], ["Pull the plug out. Remove the original lid and lay the gauge on the top edge.", "It must lie flat. The tab must cover the small pin of the lid switch.", "Mark the place of the hinge screws on it."]),
    part("hopper", "1-tank", "Clear tank for the beans.", HOPPER_OK, "clear", BOX, "Transparent part, both inside and outside are visible. Please sand and oil spray both sides. Keep the 4 blind holes free of varnish.", ["Small bubbles are possible. JLC3DP does not promise perfect clarity."], ["Clean the 4 holes by hand with a 4.2 mm drill bit.", "Glue 4 M3 brass inserts, 4.0 mm outer diameter and 5 mm long.", GLUE, "The resin bends at about 53 °C and dislikes sunlight. Keep it out of the dishwasher.", FOOD]),
    part("hopper", "2-lid", "Lid of the tank.", HOPPER_OK, "white", BOX, "Visible part: please avoid marks on the top face.", ["Hollow underneath, to save weight."], [CARE, FOOD]),
    part("hopper", "3-lid-rim", "Rim glued under the lid. It centres the lid.", HOPPER_OK, "white", BOX, "No special requirement.", [], ["Try it in the tank before you glue it."]),
    part("hopper", "4-neck", "Neck that carries the tank and the gate.", HOPPER_OK, "white", BOX, HOLES, ["This is the heaviest part."], ["Glue the M5 nut in its hexagon.", "Slide the gate in. Sand the gate if it rubs.", CARE, FOOD]),
    part("hopper", "5-gate", "Gate that holds the beans back.", HOPPER_OK, "white", BOX, "No special requirement.", [], ["It must slide by hand.", FOOD]),
    part("hopper", "6-ring", "Ring on the top edge of the grinder. It holds the neck and keeps the lid switch pressed.", HOPPER_OK, "white", BRACKET, HOLES, ["The place of the switch pin comes from the patent. Nobody has measured it."], ["Try it with the plug out. It must lie flat.", CARE]),
    part("hopper", "7-knob", "Knob for the M5×70 hex head screw.", HOPPER_OK, "white", BRACKET, HOLES, [], ["Push the hex head into its recess. Add a drop of glue if it turns."])])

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
        now = "**yes, first**" if p["when"] == FIRST else "after the gauge and the measurements" if p["when"] != HOPPER_OK else "after the gauge"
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
