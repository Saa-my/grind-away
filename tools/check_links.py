"""Checks every link, picture and heading anchor of the Markdown pages. Run: python3 tools/check_links.py"""
import pathlib, re, sys
ROOT = pathlib.Path(__file__).resolve().parent.parent
pages = [p for p in ROOT.rglob("*.md") if ".pio" not in p.parts]
def slug(h):
    h = re.sub(r"\[([^]]*)\]\([^)]*\)", r"\1", h).replace("`", "").replace("*", "").strip().lower()
    return re.sub(r"[^\w\- ]", "", h).replace(" ", "-")
def anchors(p): return {slug(m) for m in re.findall(r"^#{1,6} (.+)$", p.read_text(), re.M)}
bad, n = [], 0
for p in pages:
    s = p.read_text()
    for t in re.findall(r"\]\(([^)\s]+)\)", s) + re.findall(r'src="([^"]+)"', s):
        if t.startswith(("http", "mailto")): continue
        n += 1; f, _, a = t.partition("#"); q = (p.parent / f).resolve() if f else p
        if not q.exists() or ROOT not in q.parents: bad.append(f"{p.relative_to(ROOT)}: {t}")
        elif a and a not in anchors(q): bad.append(f"{p.relative_to(ROOT)}: no heading for {t}")
print("\n".join(bad) or f"links: {n} checked on {len(pages)} pages, all good"); sys.exit(bool(bad))
