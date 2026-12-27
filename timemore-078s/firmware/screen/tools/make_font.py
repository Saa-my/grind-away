# Makes include/font.h: anti-aliased letters on 16 levels. Run it with a Python that has Pillow.
import os
from PIL import Image, ImageDraw, ImageFont
ici = os.path.dirname(os.path.abspath(__file__))
TOUT = ''.join(map(chr, range(32, 127))) + 'éèêàâçùûôîÉÀ·°'
POLICES = [('SemiBold', 150, '0123456789.-'), ('SemiBold', 52, '0123456789:.- g'), ('Medium', 27, TOUT)]
octets, glyphes, tables = bytearray(), [], []
for graisse, taille, lettres in POLICES:
    f = ImageFont.truetype(f'{ici}/BarlowSemiCondensed-{graisse}.ttf', taille)
    chiffre = max(round(f.getlength(c)) for c in '0123456789')
    haut = -f.getbbox('0', anchor='ls')[1]                    # y = 0 at the top of the digits
    tables.append((len(glyphes), len(lettres)))
    for c in sorted(lettres):
        x0, y0, x1, y1 = f.getbbox(c, anchor='ls'); av = round(f.getlength(c)); dx = x0
        if c.isdigit(): dx += (chiffre - av) // 2; av = chiffre   # digits of equal width: nothing moves when the value changes
        w, h = max(0, x1 - x0), max(0, y1 - y0)
        glyphes.append((ord(c), len(octets), w, h, dx, y0 + haut, av))
        if not w or not h: continue
        im = Image.new('L', (w, h)); ImageDraw.Draw(im).text((-x0, -y0), c, font=f, fill=255, anchor='ls')
        p = [(v + 8) // 17 for v in im.tobytes()]
        for y in range(h):
            r = p[y * w:(y + 1) * w] + [0] * (w % 2)
            octets += bytes(r[i] << 4 | r[i + 1] for i in range(0, len(r), 2))
with open(f'{ici}/../include/font.h', 'w') as s:
    s.write('// Made by tools/make_font.py. Barlow Semi Condensed, OFL 1.1 licence.\n#pragma once\n#include <stdint.h>\n')
    s.write('struct Glyphe { uint16_t c; uint32_t debut; uint8_t w, h; int8_t dx; int16_t dy; uint8_t av; };\nstruct Police { uint16_t premier, nombre; };\n')
    s.write('constexpr Police POLICES[] = {' + ', '.join('{%d, %d}' % t for t in tables) + '};\n')
    s.write('constexpr Glyphe GLYPHES[] = {' + ','.join('{%d,%d,%d,%d,%d,%d,%d}' % g for g in glyphes) + '};\n')
    s.write('constexpr uint8_t POINTS[] = {' + ','.join(map(str, octets)) + '};\n')
print(len(octets), 'bytes,', len(glyphes), 'letters')
