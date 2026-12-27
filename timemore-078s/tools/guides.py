"""Builds the four assembly guides from steps.py: step pictures, Markdown pages and PDF files.

Run: python3 tools/guides.py [screen dock hopper doser]     needs Pillow and Google Chrome
"""
import html, json, pathlib, re, subprocess, sys, tempfile
from draw import BLUE, CHROME, FONT, GREEN, IMG, INK, RED, arrow, box, flush, save, text
from steps import GUIDES
from wiring import ROOT

DATA = ROOT / "tools/data/steps"
BRASS, STEEL = "#dcb032", "#7fa9dc"
def big(a, b, t=""):
    d = "M%.0f %.0fL%.0f %.0f" % (*a, *b); side = 0 if abs(b[0] - a[0]) < 60 else (-1 if b[0] > a[0] else 1) * 34
    return f'<path d="{d}" stroke="#fff" stroke-width="22" stroke-linecap="round"/>' + arrow(d, RED, 12) + (text(a[0] + side, a[1] + (-16 if b[1] >= a[1] else 44), t, 42, RED, halo=True) if t else "")

# ------------------------------------------------------------------ drawings used instead of a photo, 1000 wide
def insert():
    g = text(500, 50, "Cut through the part", 38) + box(300, 78, 26, 26, "#58b7e8", r=3) + text(340, 102, "epoxy", 32, anchor="start", bold=False) + box(520, 78, 26, 26, BRASS, r=3) + text(560, 102, "brass insert", 32, anchor="start", bold=False)
    for i, (t, dy) in enumerate((("1. Dry", -150), ("2. Epoxy around", -150), ("3. Level", 0))):
        x = 170 + i * 330; g += f'<path d="M{x-140} 400H{x-50}V560H{x+50}V400H{x+140}V660H{x-140}Z" fill="#f4b266" stroke="{INK}" stroke-width="5"/>'
        if i: g += "".join(f'<rect x="{x+s*44-5}" y="{415 if i == 2 else 400+dy}" width="10" height="{105 if i == 2 else 100}" fill="#58b7e8"/>' for s in (-1, 1))
        g += f'<rect x="{x-39}" y="{400+dy}" width="78" height="125" fill="{BRASS}" stroke="{INK}" stroke-width="5"/>' + "".join(f'<path d="M{x-39} {400+dy+q}h78" stroke="{INK}" stroke-width="2.5"/>' for q in (25, 50, 75, 100))
        g += (big((x + 88, 270), (x + 88, 360)) if dy else "") + text(x, 725, t, 38)
    return g + f'<path d="M640 400H1000" stroke="{GREEN}" stroke-width="4" stroke-dasharray="14 8"/>', 760
def usb():
    g = text(225, 300, "Computer", 36) + f'<rect x="60" y="320" width="330" height="210" rx="14" fill="#cfd6de" stroke="{INK}" stroke-width="5"/><rect x="85" y="342" width="280" height="166" fill="#fff" stroke="{INK}" stroke-width="3"/><path d="M20 535H430L450 570H0Z" fill="#aab3bd" stroke="{INK}" stroke-width="5"/><path d="M430 552C540 552 500 450 610 450" stroke="{INK}" stroke-width="12"/>'
    g += text(525, 405, "USB", 36) + text(775, 340, "Screen A", 36) + box(610, 360, 330, 180, "#e9edf2") + box(640, 385, 230, 130, "#111", r=6) + text(755, 468, "18.0 g", 52, "#fff") + f'<path d="M820 540V628" stroke="{INK}" stroke-width="8"/><circle cx="820" cy="690" r="62" fill="#c9ced4" stroke="{INK}" stroke-width="5"/>' + arrow("M735 740A100 100 0 0 1 735 640", RED, 10) + text(700, 702, "turn, then press", 36, RED, "end")
    return g + box(100, 30, 300, 120, sw=5) + f'<path d="M90 15L410 165M90 165L410 15" stroke="{RED}" stroke-width="14"/>' + text(250, 105, "Grinder", 44, halo=True) + text(440, 104, "not connected to the screen", 36, RED, "start"), 780
def fork():      # side view, 8 px per mm
    X = lambda x: 60 + (x - 30) * 8
    Z = lambda z: 130 + (170 - z) * 8
    R = lambda x0, x1, z0, z1, c: f'<rect x="{X(x0):.0f}" y="{Z(z1):.0f}" width="{(x1-x0)*8:.0f}" height="{(z1-z0)*8:.0f}" fill="{c}" stroke="{INK}" stroke-width="4"/>'
    g = R(32.5, 90.5, 138.5, 164, "#dfe3e7") + R(114, 134, 100, 155.5, "#b9bfc6") + R(109.2, 114, 110, 155.5, "#d99a3c") + R(98, 121.75, 136, 141, "#4f86c6") + R(93.2, 98.2, 134.2, 142.8, "#4f86c6")
    g += f'<g transform="translate({X(94)} {Z(138.5)}) rotate(-20)"><rect x="-470" y="-15" width="470" height="30" fill="#444"/><circle r="17" fill="#444"/></g>' + big((X(47), Z(107)), (X(68), Z(114.8)))
    return g + text(500, 50, "Side view, cut open", 38) + text(X(61.5), Z(151), "spout of the grinder", 38) + text(X(124), Z(118), "4", 48) + text(X(111.6), Z(158), "5", 48) + text(X(47), Z(100), "ball-end key, from below", 36, RED, "start") + text(X(99), Z(146), "screw", 36, BLUE), 760
def path_():      # seen from above, front of the grinder on the left
    g = box(0, 0, 1000, 1000, r=40, sw=10) + text(500, 100, "seen from above", 76) + box(90, 560, 290, 290, "#dfe3e7", r=60, sw=8) + text(235, 725, "spout", 76) + box(700, 540, 230, 330, "#b9bfc6", r=0, sw=8) + text(815, 725, "column", 66)
    return g + box(430, 190, 110, 200, "#d99a3c", r=0, sw=8) + f'<g transform="translate(485 420) scale(2.2)">{big((0, 0), (0, 95))}</g><g transform="translate(520 740) scale(2.2)">{big((0, 0), (48, 0))}</g>' + text(420, 530, "1", 90, RED) + text(580, 890, "2", 90, RED)
def stop():
    return box(0, 0, 1000, 1000, r=40, sw=10) + f'<path d="M80 160H420V520H80ZM580 160H920V520H580Z" fill="#c9ced4" stroke="{INK}" stroke-width="8"/><path d="M80 700H920V880H80Z" fill="#9aa1a8" stroke="{INK}" stroke-width="8"/><rect x="420" y="250" width="160" height="350" fill="{STEEL}" stroke="{INK}" stroke-width="8"/><path d="M620 600H860M620 700H860" stroke="{RED}" stroke-width="8"/>' + text(740, 672, "0.3 mm", 80, RED) + text(500, 120, "part 3", 80) + text(500, 815, "part 1", 80)
DRAWN, INSET = dict(insert=insert, usb=usb, fork=fork), dict(path=path_, stop=stop)

# ------------------------------------------------------------------ step photo with its numbers, arrows and screw lines
def photo(guide, i, step, P):
    k = lambda p: (p[0] * 1000, p[1] * 1000)
    g = f'<image href="file://{DATA}/{guide}/{i:02}.jpg" width="1000" height="1000"/>'
    for pts, c in P["wires"]:
        d = "M" + "L".join("%.0f %.0f" % k(p) for p in pts); g += "".join(f'<path d="{d}" stroke="{q}" stroke-width="{w}" stroke-linejoin="round"/>' for q, w in (("#fff", 15), (c, 8)))
    for a, b in P["screws"]: g += '<path d="M%.0f %.0fL%.0f %.0f" stroke="%s" stroke-width="4" stroke-dasharray="13 8" marker-end="url(#h%s)"/>' % (*k(a), *k(b), BLUE, BLUE[1:])
    for a, b, t in P["arrows"]: g += big(k(a), k(b), t)
    B = [[n, x * 1000, y * 1000] for n, x, y in P["numbers"] if 0 <= x <= 1 and 0 <= y <= 1]
    for _ in range(60):             # push apart the number bubbles that touch
        for u in range(len(B)):
            for w in range(u):
                dx, dy = B[u][1] - B[w][1], B[u][2] - B[w][2]; d = (dx * dx + dy * dy) ** .5 or 1
                if d < 70: q = (72 - d) / 2; dx = dx or 1; B[u][1] += dx / d * q; B[u][2] += dy / d * q; B[w][1] -= dx / d * q; B[w][2] -= dy / d * q
    for n, x, y in B: g += f'<circle cx="{x:.0f}" cy="{y:.0f}" r="32" fill="{INK}" stroke="#fff" stroke-width="5"/>' + text(x, y + 14, n, 42, "#fff")
    badge = "Part turned upside down" if step.get("flip") else step.get("badge")
    if badge: g += box(8, 8, len(badge) * 16 + 50, 60, BLUE, BLUE, 30) + text(33, 51, badge, 37, "#fff", "start")
    if step.get("inset"): g += f'<g transform="translate(655 655) scale(.34)">{INSET[step["inset"]]()}</g>'
    return g

def screw(kind, d, l, x, y, s=7):
    """Screw or small part drawn at s pixels per mm."""
    st = f'fill="{BRASS if kind == "insert" else STEEL}" stroke="{INK}" stroke-width="2.5"'; r, rc = d / 2, lambda a, h, w, H, st: f'<rect x="{x+a*s:.1f}" y="{y+h*s:.1f}" width="{w*s:.1f}" height="{H*s:.1f}" rx="2" {st}/>'
    if kind == "res": return f'<path d="M{x} {y}h{26*s}" stroke="{INK}" stroke-width="4"/>' + rc(8, -1.7, 10, 3.4, f'fill="#d9c49a" stroke="{INK}" stroke-width="2.5"')
    if kind == "cond": return f'<path d="M{x} {y-9}h{8*s}M{x} {y+9}h{8*s}" stroke="{INK}" stroke-width="3.5"/>' + rc(7, -3, 12, 6, f'fill="#4b5c86" stroke="{INK}" stroke-width="2.5"')
    if kind == "module": return rc(0, -5, 20, 10, f'fill="#2f8f57" stroke="{INK}" stroke-width="2.5"') + rc(7, -2.5, 6, 5, 'fill="#222"')
    head = dict(cap=d, hex=1.4 * r, thumb=8, csk=r).get(kind, 0); g = ""
    if kind in ("cap", "hex"): g = rc(0, -1.8 * r, head, 3.6 * r, st)
    if kind == "thumb": g = rc(0, -2.4 * r, head, 4.8 * r, st) + "".join(f'<path d="M{x} {y+k*r*s:.1f}h{8*s}" stroke="{INK}" stroke-width="1.5"/>' for k in (-1.6, -.8, 0, .8, 1.6))
    if kind == "csk": g = f'<path d="M{x} {y-1.9*r*s:.1f}V{y+1.9*r*s:.1f}L{x+r*s:.1f} {y+r*s:.1f}V{y-r*s:.1f}Z" {st}/>'; l -= r
    g += rc(head, -r, l, d, st) + ("".join(f'<path d="M{x+(head+.5+i*.9)*s:.1f} {y-r*s:.1f}l3 {d*s:.1f}" stroke="{INK}" stroke-width="1.2"/>' for i in range(int((l - 1) / .9))) if kind != "insert" else f'<path d="M{x+l/2*s:.1f} {y-r*s:.1f}v{d*s:.1f}" stroke="{INK}" stroke-width="4"/>')
    if kind == "nylon": g += rc(head + l - 2, -.8 * r, 2, 1.6 * r, f'fill="#fff" stroke="{INK}" stroke-width="2"')
    if kind == "thumb": e = x + (head + l) * s; g += f'<path d="M{e:.1f} {y-.7*r*s:.1f}l{r*s:.1f} {.7*r*s:.1f}l{-r*s:.1f} {.7*r*s:.1f}Z" {st}/>'
    return g

def sheet(guide, G):
    """One picture with every printed part, bought part and screw."""
    g, W, C = text(30, 50, "Parts", 40, anchor="start"), 1400, 5
    for i, (n, t) in enumerate(G["parts"]):
        x, y = 30 + i % C * 270, 75 + i // C * 285
        g += box(x, y, 258, 272, stroke="#c4cad0", sw=2) + f'<image href="file://{DATA}/{guide}/p{i+1:02}.jpg" x="{x+29}" y="{y+12}" width="200" height="200"/><circle cx="{x+32}" cy="{y+32}" r="24" fill="{INK}"/>' + text(x + 32, y + 43, n, 31, "#fff") + text(x + 129, y + 250, t, 25 if len(t) < 24 else 22)
    y = 75 + -(-len(G["parts"]) // C) * 285 + 50; g += text(30, y, "Screws and small parts", 40, anchor="start"); y += 60
    for i, (q, t, kind, d, l, note) in enumerate(G["screws"]):
        x, yy = 30 + i % 2 * 690, y + i // 2 * 78
        g += text(x + 60, yy + 12, f"{q} ×", 34, anchor="end") + screw(kind, d, l, x + 80, yy) + text(x + 310, yy + (12 if not note else -2), t, 30, anchor="start") + (text(x + 310, yy + 25, note, 23, "#5d6670", "start", False) if note else "")
    y += -(-len(G["screws"]) // 2) * 78; g += text(30, y + 20, "In the step pictures", 40, anchor="start"); y += 45; x = 30
    for c, t in (("#e6a84e", "the part you add"), ("#c9ced4", "already in place"), ("#3f7fd0", "screw"), (BRASS, "insert")): g += box(x, y, 34, 34, c, r=6, sw=2) + text(x + 46, y + 28, t, 30, anchor="start", bold=False); x += 110 + len(t) * 14
    g += f'<circle cx="{x+17}" cy="{y+17}" r="20" fill="{INK}"/>' + text(x + 17, y + 27, "1", 28, "#fff") + text(x + 48, y + 28, "part number", 30, anchor="start", bold=False)
    save(f"steps/{guide}-parts", g, W, y + 60)

# ------------------------------------------------------------------ pages
RISK = "If you open or change your grinder and it breaks, you alone are responsible. The authors are not responsible for damage, injury or a lost warranty. Mains voltage can kill, and a motor driven outside its original speed range can burn. Nobody has built or tested this mod yet. Read the whole project and every warning before you touch anything."
def pictures(guide, i, s): return [f"steps/{p}.png" if p in DRAWN else f"{p}.png" for p in s["pic"]] if "pic" in s else [f"steps/{guide}-{i:02}.jpg"]
def markdown(guide, G):
    o = ["<!-- Written by tools/guides.py from tools/steps.py. Edit steps.py, not this page. -->", f"# {G['title']}, assembly guide", "", G["intro"], "", f'<img src="img/{G["hero"]}.jpg" width="720" alt="3D render of the {G["title"].lower()} on the grinder">', ""]
    o += ["> [!CAUTION]", "> **At your own risk.** " + RISK] + ([">", "> " + G["banner"]] if G.get("banner") else []) + [""]
    o += [f"[Print this guide (PDF)](pdf/{G['file']}.pdf) · [Files to print and order](../hardware/{G['folder']}/README.md) · [Back to the start](../README.md)", "", "## Before you start", ""] + ["- " + b for b in G["before"]]
    o += ["", "## What you need", "", f'<img src="img/steps/{guide}-parts.png" width="860" alt="Every part and screw of this guide. The list below names them.">', "", "Parts: " + ", ".join(f"**{n}** {t[0].lower() + t[1:] if t[1].islower() and t.split()[0] not in ('Waveshare', 'Grayhill', 'Bourns') else t}" for n, t in G["parts"]) + ".", "", "| Quantity | Screw or small part | Remark |", "|---:|---|---|"] + [f"| {q} | {t} | {n} |" for q, t, _, _, _, n in G["screws"]]
    o += ["", "Tools: " + ", ".join(t[0].lower() + t[1:] if not t.startswith(("USB",)) else t for t in G["tools"]) + "."]
    for i, s in enumerate(G["steps"], 1):
        o += ["", f"## Step {i}. {s['t']}", ""]
        for p in pictures(guide, i, s): o += [f'<img src="img/{p}" width="{560 if "steps/" in p else 860}" alt="Step {i}. {s["t"]}">', ""]
        if s.get("w"): o += ["> [!WARNING]", "> " + s["w"], ""]
        if s.get("n"): o += [f"**You need** {join(s['n'])}.", ""]
        o += [f"{k}. {d}" for k, d in enumerate(s["d"], 1)] + ["", f"**You should see:** {low(s['s'])}"] + (["", f"<sub>{s['note']}</sub>"] if s.get("note") else [])
    (ROOT / f"docs/{G['file']}.md").write_text("\n".join(o + ["", "## After the last step", ""] + ["- " + e for e in G["end"]]) + "\n")
def join(l): return l[0] if len(l) == 1 else ", ".join(l[:-1]) + " and " + l[-1]
def low(t): return t if re.match(r"[A-Z0-9]\w*[A-Z0-9]|USB|An? M\d", t) else t[0].lower() + t[1:]

CSS = FONT + """@page{size:A4;margin:12mm 13mm 15mm;@bottom-left{content:"TITLE. Drawn from the 3D model, never built. If a part needs force, stop and measure.";font:8pt Barlow;color:#5d6670}@bottom-right{content:counter(page) " / " counter(pages);font:8pt Barlow;color:#5d6670}}
*{box-sizing:border-box;-webkit-print-color-adjust:exact}body{margin:0;font:500 12.5pt/1.35 Barlow;color:#1b1e22}h1{font-size:28pt;margin:0;line-height:1.1}h2{font-size:16pt;margin:4mm 0 1.5mm}p{margin:1.5mm 0}img{display:block}ul,ol{margin:0;padding-left:6mm}li{margin-bottom:1mm}.hero{width:100%;height:78mm;object-fit:cover;border-radius:2mm;margin:4mm 0}.sheet{width:100%;max-height:225mm;object-fit:contain;break-before:page}
.warn,.ok{border-left:1.6mm solid #d3252b;background:#fdeaea;padding:2mm 3mm;margin:0 0 2.5mm;border-radius:1mm}.ok{border-color:#1d7f3e;background:#e8f5ec;margin:2.5mm 0 0}.ban{background:#d3252b;color:#fff;font-weight:700;padding:3mm;border-radius:1.5mm;margin:3mm 0}
.step{break-inside:avoid;border-top:.5mm solid #1b1e22;padding:3mm 0 5mm}.step h3{display:flex;gap:3mm;align-items:center;font-size:17pt;margin:0 0 3mm;line-height:1.1}.step h3 span{background:#e07a00;color:#fff;border-radius:2mm;min-width:10mm;text-align:center;padding:1mm 2mm}.two{display:grid;grid-template-columns:106mm 1fr;gap:5mm}.two img{width:106mm}.wide img{max-width:100%;max-height:92mm;margin:0 auto 3mm}.need{color:#1b62b5;font-weight:700;margin:0 0 2mm}.note{font-size:9.5pt;color:#5d6670}"""
def pdf(guide, G):
    E = lambda t: re.sub(r"\[([^]]+)\]\(([^)]+)\)", lambda m: f"{m[1]} (docs/{m[2]})", html.escape(t)); li = lambda l: "".join(f"<li>{E(x)}</li>" for x in l); pic = lambda p: f'<img src="file://{IMG}/{p}">'
    h = f'<h1>{E(G["title"])}</h1><p>Assembly guide for the Timemore 078S mod. {E(G["intro"])}</p><div class="ban">At your own risk. {E(RISK)}</div>' + (f'<div class="ban">{E(G["banner"])}</div>' if G.get("banner") else "") + f'<img class="hero" src="file://{IMG}/{G["hero"]}.jpg"><div class="warn"><b>Before you start</b><ul>{li(G["before"])}</ul></div><h2>Tools</h2><ul>{li(G["tools"])}</ul><img class="sheet" src="file://{IMG}/steps/{guide}-parts.png"><div style="break-after:page"></div>'
    for i, s in enumerate(G["steps"], 1):
        body = (f'<div class="warn"><b>Warning.</b> {E(s["w"])}</div>' if s.get("w") else "") + (f'<p class="need">You need {E(join(s["n"]))}.</p>' if s.get("n") else "") + f'<ol>{li(s["d"])}</ol><div class="ok"><b>You should see:</b> {E(low(s["s"]))}</div>' + (f'<p class="note">{E(s["note"])}</p>' if s.get("note") else "")
        pics = "".join(pic(p) for p in pictures(guide, i, s)); h += f'<div class="step"><h3><span>{i}</span>{E(s["t"])}</h3><div class="{"wide" if "pic" in s else "two"}"><div>{pics}</div><div>{body}</div></div></div>'
    h += f'<div class="step"><h3>After the last step</h3><ul>{li(G["end"])}</ul></div>'
    out = ROOT / f"docs/pdf/{G['file']}.pdf"; out.parent.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory() as d:
        f = pathlib.Path(d, "g.html"); f.write_text(f'<!doctype html><html lang="en"><meta charset="utf-8"><title>{E(G["title"])}</title><style>{CSS.replace("TITLE", G["title"])}</style>{h}')
        subprocess.run([CHROME, "--headless", "--disable-gpu", "--allow-file-access-from-files", "--no-pdf-header-footer", f"--print-to-pdf={out}", f"file://{f}"], check=True, capture_output=True)
    print("pdf", out.name)

if __name__ == "__main__":
    names = sys.argv[1:] or list(GUIDES)
    for n, f in DRAWN.items(): g, high = f(); save(f"steps/{n}", g, 1000, high)
    for n in names:
        P = json.loads((DATA / n / "points.json").read_text()); sheet(n, GUIDES[n])
        for i, s in enumerate(GUIDES[n]["steps"], 1):
            if "pic" not in s: save(f"steps/{n}-{i:02}.jpg", photo(n, i, s, P[str(i)]), 1000, 1000)
    flush(.9, 12000)
    for n in names: markdown(n, GUIDES[n]); pdf(n, GUIDES[n])
