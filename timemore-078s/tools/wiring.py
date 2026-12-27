"""Every wire of the mod, in one place. The diagrams and the tables in docs/wiring.md are made from this file.

    python3 tools/wiring.py          check the wires against the firmware, then rewrite the tables
"""
import pathlib, re, sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
COLOURS = dict(red="#d3252b", black="#222222", green="#2a9d4a", white="#ffffff", yellow="#f0c419", blue="#2f6fd0", orange="#f08a1c", purple="#8a4fc0")

# cable: (title, connector A, connector B, wires). Wire: (pin A, pin B, colour, what it carries)
CABLES = dict(
    screen=("Cable 5. Link board to screen", "Signal, link board side", "Screen", [
        ("start and stop", "GPIO13", "yellow", "starts and stops the motor"),
        ("speed", "GPIO14", "green", "speed setting"),
        ("take over", "GPIO4", "purple", "takes over from the speed knob"),
        ("ground", "GND", "black", "ground"),
        ("5 V supply", "VSYS", "red", "5 V supply"),
        ("rotation", "GPIO15", "blue", "motor rotation")]),
    knob=("Cable 6. Knob to screen", "Grayhill encoder", "Screen", [
        ("6", "VSYS", "red", "5 V supply"),
        ("1", "GND", "black", "ground"),
        ("5", "GPIO10", "yellow", "rotation, channel A"),
        ("4", "GPIO11", "green", "rotation, channel B"),
        ("3", "GPIO12", "blue", "press"),
        ("2", "GND", "black", "return of the press")]),
    scale=("Cable 7. Scale module to screen", "HX711 module", "Screen", [
        ("VCC", "3V3", "orange", "3.3 V supply, never 5 V"),
        ("GND", "GND", "black", "ground"),
        ("DT", "GPIO16", "yellow", "weight data"),
        ("SCK", "GPIO21", "purple", "clock")]),
    bar=("Cable 8. Weighing bar to scale module", "Weighing bar", "HX711 module", [
        ("red", "E+", "red", "supply of the gauges"),
        ("black", "E−", "black", "ground of the gauges"),
        ("green", "A+", "green", "signal, plus"),
        ("white", "A−", "white", "signal, minus")]),
    motor=("Doser. Motor driver and motor", "XIAO ESP32C6", "Driver DRV8833 or motor", [
        ("BAT +", "driver VIN", "red", "battery voltage"),
        ("BAT −", "driver GND", "black", "ground"),
        ("D6", "driver nSLEEP", "yellow", "wakes the driver"),
        ("D8", "driver AIN1", "green", "forward"),
        ("D9", "driver AIN2", "blue", "reverse"),
        ("D5", "motor yellow", "yellow", "turn counter"),
        ("D10", "motor black", "black", "supply of the turn counter"),
        ("GND", "motor blue", "blue", "ground of the turn counter")]),
    knob2=("Doser. Doser knob", "Bourns encoder", "XIAO ESP32C6", [
        ("A", "D3", "green", "rotation, channel A"),
        ("B", "D4", "blue", "rotation, channel B"),
        ("C", "GND", "black", "ground"),
        ("press", "D1", "yellow", "press"),
        ("press, other leg", "GND", "black", "return of the press")]),
    output=("Doser. Driver to motor, and battery", "From", "To", [
        ("driver AOUT1", "motor red", "red", "motor power"),
        ("driver AOUT2", "motor white", "white", "motor power"),
        ("battery +", "XIAO BAT +", "red", "3.7 V battery"),
        ("battery −", "XIAO BAT −", "black", "ground"),
        ("middle of the 2 × 200 kΩ", "D0", "purple", "battery level")]),
)
# where each screen pin is on the Waveshare ESP32-S3-AMOLED-1.91
PLACES = {"GPIO4": "H2, pin 10", "GPIO10": "H2, pin 9", "GPIO11": "H1, pin 9", "GPIO12": "H1, pin 10", "GPIO13": "H1, pin 11", "GPIO14": "H1, pin 12", "GPIO15": "H1, pin 14", "GPIO21": "H1, pin 17", "VSYS": "H2, pin 2", "GND": "H2, pin 3", "3V3": "H2, pin 5", "GPIO16": "H2, pin 7"}
XIAO = dict(D0="0", D1="1", D3="21", D4="22", D5="23", D6="16", D8="19", D9="20", D10="18")      # XIAO ESP32C6: printed name, GPIO number
RESISTORS = [("GPIO10", "3V3"), ("GPIO11", "3V3"), ("GPIO15", "3V3")]      # 10 kΩ each

def check():
    bad = []
    same = lambda what, want, got: want == got or bad.append(f"{what}: wiring.py says {want}, found {got}")
    pin = lambda cable, a: next(w[1] for w in CABLES[cable][3] if w[0] == a)
    src = (ROOT / "firmware/screen/src/main.cpp").read_text()
    const = dict(re.findall(r"\b(CODEUR_A|CODEUR_B|POUSSOIR|CONTACT|VITESSE|PRISE|HALL|SDA_|SCL_) = (\d+)", src))
    for name, cable, a in (("CODEUR_A", "knob", "5"), ("CODEUR_B", "knob", "4"), ("POUSSOIR", "knob", "3"), ("CONTACT", "screen", "start and stop"), ("VITESSE", "screen", "speed"), ("PRISE", "screen", "take over"), ("HALL", "screen", "rotation"), ("SDA_", "scale", "DT"), ("SCL_", "scale", "SCK")):
        same(f"screen {name}", pin(cable, a), "GPIO" + const.get(name, "?"))
    src = (ROOT / "firmware/doser/src/main.cpp").read_text()
    const = dict(re.findall(r"\b([A-Z_0-9]+) = (\d+)", src))
    for name, cable, a in (("PONT_ACTIF", "motor", "D6"), ("IN1", "motor", "D8"), ("IN2", "motor", "D9"), ("CODEUR", "motor", "D5"), ("HALL_ALIM", "motor", "D10")):
        pin(cable, a); same(f"doser {name}", XIAO[a], const.get(name))
    for name, cable, a in (("BOUTON_A", "knob2", "A"), ("BOUTON_B", "knob2", "B"), ("POUSSOIR", "knob2", "press"), ("BAT", "output", "middle of the 2 × 200 kΩ")):
        same(f"doser {name}", XIAO[pin(cable, a)], const.get(name))
    return bad

def table(k):
    title, a, b, wires = CABLES[k]
    where = lambda y: f"{y} ({PLACES[y]})" if b == "Screen" and y in PLACES else y
    return "\n".join([f"| {a} | {b} | Wire colour | What it carries |", "|---|---|---|---|"] + [f"| {x} | {where(y)} | {c} | {w} |" for x, y, c, w in wires])

if __name__ == "__main__":
    bad = check()
    print("\n".join(bad) or f"wiring: {sum(len(c[3]) for c in CABLES.values())} wires, no conflict with the firmware")
    for f in (ROOT / "docs").glob("*.md"):
        old = f.read_text()
        new = re.sub(r"(<!-- wires (\w+) -->\n).*?(<!-- end -->)", lambda m: f"{m[1]}\n{table(m[2])}\n\n{m[3]}", old, flags=re.S)
        if new != old: f.write_text(new); print("updated", f.name)
    sys.exit(bool(bad))
