"""Draws the wiring pictures of the DF64 Gen 2 mod. Run: python3 tools/diagrams.py     needs Pillow and Google Chrome"""
from draw import BLUE, GREY, INK, RED, arrow, box, flush, save, text

def overview():
    card = lambda x, y, w, h, t, sub, c="#fff": box(x, y, w, h, c, sw=5) + text(x + w / 2, y + 48, t, 36) + text(x + w / 2, y + 88, sub, 27, GREY, bold=False)
    g = f'<rect x="20" y="70" width="560" height="560" rx="20" fill="#fdeaea" stroke="{RED}" stroke-width="4" stroke-dasharray="16 10"/>' + text(300, 50, "Mains, 230 V. Nothing here is opened.", 32, RED)
    g += f'<rect x="700" y="70" width="680" height="560" rx="20" fill="#e8f0fa" stroke="{BLUE}" stroke-width="4" stroke-dasharray="16 10"/>' + text(1040, 50, "12 V or less, safe to touch", 32, BLUE)
    g += card(150, 110, 300, 110, "Wall socket", "") + card(150, 280, 300, 130, "Smart plug", "Shelly Plug S Gen3", "#fff") + card(150, 470, 300, 130, "DF64 Gen 2", "its button stays pressed in", "#e9edf2")
    g += arrow("M300 222V270", RED, 12) + arrow("M300 412V460", RED, 12)
    g += card(740, 270, 270, 150, "Screen", "round, with its knob", "#e9edf2") + card(740, 480, 270, 120, "Scale board", "reads the load cell", "#e9edf2") + card(1100, 480, 250, 120, "Load cell", "under the plate", "#e9edf2") + card(1100, 285, 250, 120, "12 V supply", "class II, 1 A", "#fff")
    g += arrow("M1095 345H1020", INK, 10) + arrow("M1095 540H1020", INK, 10) + arrow("M875 475V430", INK, 10) + arrow("M730 345H462", BLUE, 9, True) + text(640, 315, "Wi-Fi", 32, BLUE) + text(640, 390, "no wire", 27, BLUE, bold=False)
    g += text(895, 462, "cable 1", 26, GREY, "start", False) + text(1055, 518, "cable 2", 24, GREY, bold=False)
    save("overview", g, 1400, 650)

if __name__ == "__main__": overview(); flush()
