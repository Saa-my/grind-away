"""Small drawing kit shared by the picture scripts: SVG text in, PNG or JPG out through headless Chrome."""
import html, pathlib, shutil, subprocess, sys, tempfile
from wiring import COLOURS, ROOT

CHROME = shutil.which("google-chrome") or shutil.which("chromium") or "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"
IMG = ROOT / "docs/img"
INK, GREY, RED, BLUE, GREEN, ORANGE = "#1b1e22", "#5d6670", "#d3252b", "#1b62b5", "#1d7f3e", "#e07a00"
FONT = "".join(f'@font-face{{font-family:Barlow;font-weight:{w};src:url("file://{ROOT}/firmware/screen/tools/BarlowSemiCondensed-{n}.ttf")}}' for n, w in (("Medium", 500), ("SemiBold", 700)))
HEADS = "".join(f'<marker id="h{c[1:]}" viewBox="0 0 10 10" refX="7" refY="5" markerWidth="3.4" markerHeight="3.4" orient="auto-start-reverse"><path d="M0 0L10 5L0 10Z" fill="{c}"/></marker>' for c in (INK, GREY, RED, BLUE, GREEN, ORANGE))

def shot(page, out, w, h, scale=2):
    """Photograph an HTML page of w × h pixels."""
    with tempfile.TemporaryDirectory() as d:
        f = pathlib.Path(d, "p.html"); f.write_text(page); png = pathlib.Path(d, "p.png")
        subprocess.run([CHROME, "--headless", "--disable-gpu", "--hide-scrollbars", "--allow-file-access-from-files", f"--force-device-scale-factor={scale}", f"--window-size={w},{h}", f"--screenshot={png}", f"file://{f}"], check=True, capture_output=True)
        out = pathlib.Path(out); out.parent.mkdir(parents=True, exist_ok=True); shutil.copy(png, out)

def page(body, w, h, css=""): return f'<meta charset="utf-8"><style>{FONT}*{{box-sizing:border-box}}body{{margin:0;width:{w}px;height:{h}px;background:#fff;font-family:Barlow,sans-serif}}{css}</style>{body}'
def svg(g, w, h): return f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}" fill="none" font-family="Barlow"><defs>{HEADS}</defs>{g}</svg>'
JOBS = []
def save(name, g, w, h):
    """Queue a picture for docs/img. The name ends in .jpg for photos. Without an ending it becomes a PNG."""
    JOBS.append((name if name.endswith(".jpg") else name + ".png", g, w, h)); print("picture", name)
def flush(scale=1.5, most=6000):
    """Photograph the saved pictures. Chrome starts slowly, so each page holds many of them."""
    from PIL import Image
    while JOBS:
        lot, high = [], 0
        while JOBS and (not lot or high + JOBS[0][3] <= most): lot.append(JOBS.pop(0)); high += lot[-1][3]
        wide = max(j[2] for j in lot)
        with tempfile.TemporaryDirectory() as d:
            shot(page("".join(f'<div style="height:{h}px">{svg(g, w, h)}</div>' for _, g, w, h in lot), wide, high + 4), f"{d}/all.png", wide, high + 4, scale); im = Image.open(f"{d}/all.png").convert("RGB"); y = 0
            for name, _, w, h in lot: (IMG / name).parent.mkdir(parents=True, exist_ok=True); im.crop([round(v * scale) for v in (0, y, w, y + h)]).save(IMG / name, optimize=True, quality=86); y += h

def text(x, y, t, size=28, colour=INK, anchor="middle", bold=True, halo=False):
    lines = str(t).split("\n"); h = ' stroke="#fff" stroke-width="7" paint-order="stroke" stroke-linejoin="round"' if halo else ""
    return "".join(f'<text x="{x:.1f}" y="{y + i * size * 1.18:.1f}" font-size="{size}" fill="{colour}" text-anchor="{anchor}" font-weight="{700 if bold else 500}"{h}>{html.escape(l)}</text>' for i, l in enumerate(lines))
def box(x, y, w, h, fill="#fff", stroke=INK, r=14, sw=3, dash=""): return f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="{fill}" stroke="{stroke}" stroke-width="{sw}"' + (f' stroke-dasharray="{dash}"' if dash else "") + "/>"
def dot(x, y, r=9, fill="#fff"): return f'<circle cx="{x}" cy="{y}" r="{r}" fill="{fill}" stroke="{INK}" stroke-width="3.5"/>'
def path(d, colour, width=9):
    """A wire. The dark edge keeps white and yellow wires visible."""
    c = COLOURS.get(colour, colour)
    return f'<path d="{d}" stroke="{INK}" stroke-width="{width + 4}" stroke-linejoin="round" stroke-linecap="round"/><path d="{d}" stroke="{c}" stroke-width="{width}" stroke-linejoin="round" stroke-linecap="round"/>'
def arrow(d, colour=RED, width=8, both=False): return f'<path d="{d}" stroke="{colour}" stroke-width="{width}" stroke-linejoin="round" marker-end="url(#h{colour[1:]})"' + (f' marker-start="url(#h{colour[1:]})"' if both else "") + "/>"
def resistor(x, y, upright=False, w=62, h=24):
    if upright: w, h = h, w
    return f'<rect x="{x - w / 2}" y="{y - h / 2}" width="{w}" height="{h}" rx="7" fill="#d9c49a" stroke="{INK}" stroke-width="3"/>'
def callout(x, y, lx, ly, title, sub="", colour=INK, anchor="start", size=30):
    ex = lx - 14 if anchor == "start" else lx + 14 if anchor == "end" else lx
    return f'<path d="M{x} {y}L{ex} {ly - size * .3}" stroke="#fff" stroke-width="7"/><path d="M{x} {y}L{ex} {ly - size * .3}" stroke="{colour}" stroke-width="3"/>' + dot(x, y, 7, colour) + text(lx, ly, title, size, colour, anchor) + (text(lx, ly + size * 1.05, sub, size * .78, GREY, anchor, False) if sub else "")
