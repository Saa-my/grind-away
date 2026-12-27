"""Every wire of the mod, in one place. The tables in docs/wiring.md and the pictures of diagrams.py are made from this file.

    python3 tools/wiring.py          check the wires against the program, then rewrite the tables
"""
import pathlib, re, sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
COLOURS = dict(red="#d3252b", black="#222222", green="#2a9d4a", white="#ffffff", yellow="#f0c419", blue="#2f6fd0")

# cable: (title, connector A, connector B, wires) or (title, text). Wire: (pin A, pin B, colour, what it carries)
CABLES = dict(
    data=("Cable 1. Scale board to screen", "Scale board", "Red port A of the M5Stack Dial", [
        ("ground", "GND", "black", "ground of the scale board"),
        ("supply", "5V", "red", "5 V for the scale board"),
        ("data", "G13", "yellow", "I2C data"),
        ("clock", "G15", "white", "I2C clock")]),
    cell=("Cable 2. Load cell to scale board", "The four wires of the load cell go to the scale board. Red and black are usually the supply, white and green the signal. **Your colours can be different, so read the label of your load cell.** If the weight goes down when you press on the plate, swap the two signal wires."),
    power=("Cable 3. 12 V supply to screen", "12 V pigtail, bare wires", "Green plug B of the M5Stack Dial", [
        ("+", "+", "red", "12 V DC"),
        ("-", "-", "black", "ground")]))

def check():
    """The program must use the pins written above."""
    main = (ROOT / "firmware/screen/src/main.cpp").read_text(); bad = []
    for name, pin in (("SDA_", "G13"), ("SCL_", "G15")):
        if not re.search(rf"\b{name} = {pin[1:]}\b", main): bad.append(f"{name} is not {pin} in main.cpp")
    return bad

def table(key):
    if len(CABLES[key]) == 2: return "## {}\n\n{}".format(*CABLES[key])
    title, a, b, wires = CABLES[key]
    return "\n".join([f"## {title}", "", f"| {a} | Colour | {b} | What it carries |", "|---|---|---|---|"] + [f"| {p} | {c} | {q} | {t} |" for p, q, c, t in wires])

if __name__ == "__main__":
    bad = check(); print("\n".join(bad) or "wires: the program agrees"); page = ROOT / "docs/wiring.md"
    if page.exists():
        page.write_text(re.sub(r"(<!-- cables -->\n).*?(<!-- end -->)", lambda m: m[1] + "\n\n".join(table(k) for k in CABLES) + "\n" + m[2], page.read_text(), flags=re.S))
    sys.exit(bool(bad))
