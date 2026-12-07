#!/usr/bin/env python3
"""Zeichnet eine Vorschau des Spielfensters nach (bilder/vorschau.png) -
mit denselben Massen und Farben wie geosand.goc, aus einem Zwischenstand
des Pruefstands. Kein echtes Bildschirmfoto aus FreeGEOS.
Aufruf:  python3 preview.py [Schritt] [Bild]     (vorher: make -C test)"""
import os, subprocess, sys
from PIL import Image, ImageDraw, ImageFont

here = os.path.dirname(os.path.abspath(__file__))
step = sys.argv[1] if len(sys.argv) > 1 else '700'
lvl = sys.argv[2] if len(sys.argv) > 2 else '4'
out = subprocess.run([os.path.join(here, '..', 'test', 'solve'), '-s', step, lvl],
                     capture_output=True, text=True).stdout.splitlines()

COL = [(0x4A, 0x4C, 0x56), (0xFF, 0xEC, 0x1C), (0x2C, 0xE0, 0x30), (0x14, 0xE4, 0xF6),
       (0xA2, 0x22, 0xE6), (0xF8, 0xEE, 0xD4), (0xEE, 0x30, 0x30), (0x34, 0x64, 0xF0),
       (0xFF, 0x90, 0x14), (0xFF, 0x84, 0xD2), (0x92, 0x52, 0x20), (0xB4, 0xB4, 0xBC),
       (0x12, 0x90, 0x32), (0x22, 0x22, 0x2A), (0x14, 0x24, 0xA0), (0x00, 0xA0, 0xA4)]
BG, FRAME, FRAMED = (0xBC, 0xE4, 0xFC), (0xF2, 0xF5, 0xFA), (0x80, 0x88, 0xA0)
BAND, BANDL, TEXT = (0x5C, 0x64, 0x84), (0xA8, 0xB0, 0xC8), (0x22, 0x2A, 0x40)
PANEL, TILE, WALL, WALLL = (0x7C, 0x90, 0xC0), (0xDA, 0xE4, 0xF6), (0x68, 0x78, 0xA8), (0x9C, 0xAC, 0xD8)
ICE, ICED, CNT, BOXD = (0xA8, 0xE8, 0xFF), (0x24, 0x7C, 0xC8), (0x48, 0x58, 0x78), (0xC0, 0x50, 0x10)


def shade(c, s):
    if s < 0:
        return tuple(v * (16 + s) // 16 for v in c)
    return tuple(v + (255 - v) * s // 16 for v in c)


def font(size, bold=True):
    for f in ('DejaVuSans-Bold.ttf' if bold else 'DejaVuSans.ttf',):
        for d in ('/usr/share/fonts/truetype/dejavu/',):
            if os.path.exists(d + f):
                return ImageFont.truetype(d + f, size)
    return ImageFont.load_default()


grid, slots, rows, band = [], [], [], 0
for line in out:
    p = line.split()
    if p[0] == 'BAND':
        band, busy = int(p[1]), int(p[2])
    elif p[0] == 'SLOT':
        slots.append(tuple(int(v) for v in p[2:]))
    elif p[0] == 'ROW':
        rows.append([tuple(int(v) for v in f.split(',')) for f in p[1:]])
    elif p[0] == 'G':
        grid.append([ord(ch) - 97 for ch in p[1]])

W, H = 576, 376
TOP = 46
im = Image.new('RGB', (W + 8, H + TOP + 4), (170, 170, 170))
d = ImageDraw.Draw(im)
# Fensterrahmen wie Motif in FreeGEOS
d.rectangle([0, 0, W + 7, 20], fill=(0, 0, 170))
d.text((W // 2 - 30, 3), 'GeoSand', font=font(12), fill=(255, 255, 255))
d.rectangle([0, 21, W + 7, 41], fill=(170, 170, 170))
x = 8
for m in ('Datei', 'Spiel', 'Optionen'):
    d.text((x, 25), m, font=font(12, False), fill=(0, 0, 0))
    x += 70
ox, oy = 4, TOP


def R(x0, y0, x1, y1, c, r=0, outline=None):
    if r:
        d.rounded_rectangle([ox + x0, oy + y0, ox + x1 - 1, oy + y1 - 1], r, fill=c, outline=outline)
    else:
        d.rectangle([ox + x0, oy + y0, ox + x1 - 1, oy + y1 - 1], fill=c, outline=outline)


def E(x0, y0, x1, y1, c, outline=None):
    d.ellipse([ox + x0, oy + y0, ox + x1 - 1, oy + y1 - 1], fill=c, outline=outline)


def T(cx, y, s, size, c, bold=True):
    f = font(size, bold)
    w = d.textlength(s, font=f)
    d.text((ox + cx - w / 2, oy + y), s, font=f, fill=c)


R(0, 0, W, H, BG)
R(16, 16, 272, 272, FRAMED, 8)
R(18, 18, 270, 270, FRAME, 6)
for y in range(60):
    for x in range(60):
        v = grid[y][x]
        h = (x * 7 + y * 13 + ((x * y) >> 2)) & 7
        c = shade(COL[v], -3 if h == 0 else 3 if h == 5 else 0) if v else COL[0]
        R(24 + x * 4, 24 + y * 4, 28 + x * 4, 28 + y * 4, c)
R(16, 278, 272, 318, BANDL)
R(16, 280, 272, 316, BAND)
for i, (col, fill, cap, stream) in enumerate(slots):
    if not col:
        continue
    sx = 24 + (band + i * 64) % 320 - 40
    if sx + 32 < 16 or sx > 272:
        continue
    if stream >= 0:
        R(24 + stream * 4, 264, 27 + stream * 4, 290, COL[col])
    c = COL[col]
    d.polygon([(ox + sx + 2, oy + 290), (ox + sx + 30, oy + 290), (ox + sx + 26, oy + 313), (ox + sx + 6, oy + 313)],
              fill=c, outline=shade(c, -8))
    R(sx + 7, 294, sx + 10, 309, shade(c, 6))
    E(sx, 284, sx + 32, 297, c, outline=shade(c, -8))
    E(sx + 4, 286, sx + 28, 295, shade(c, -8))
    h = fill * 10 // cap
    if h:
        E(sx + 15 - h, 290 - h // 3, sx + 17 + h, 294, c)
    T(sx + 16, 320, '%d%%' % (fill * 100 // cap), 10, TEXT)
T(144, 346, 'Klick auf einen offenen Eimer!', 12, TEXT)
T(428, 8, 'Bild %s' % lvl, 20, BOXD)
names = ['Herz', 'Sonne', 'Haus', 'Regenschirm', 'Baum', 'Pilz', 'Fisch', 'Segelboot',
         'Blume', 'Iglu', 'Eisbecher', 'Rakete']
T(428, 34, names[int(lvl) - 1], 13, TEXT)
R(393, 55, 463, 91, FRAMED, 7)
R(396, 58, 460, 88, CNT, 5)
T(428, 62, '%d/5' % busy, 18, (255, 255, 255))
R(308, 96, 548, 372, PANEL, 8)
for r, row in enumerate(rows):
    for c, (wall, col, ice, opn) in enumerate(row):
        x, y = 318 + c * 44, 104 + r * 44
        if wall:
            R(x + 1, y + 1, x + 43, y + 43, WALL, 4)
            R(x + 3, y + 3, x + 41, y + 6, WALLL)
            continue
        R(x + 1, y + 1, x + 43, y + 43, TILE, 5)
        if ice:
            R(x + 1, y + 1, x + 43, y + 43, ICED, 8)
            R(x + 3, y + 3, x + 41, y + 41, ICE, 7)
            T(x + 22, y + 9, str(ice), 18, (255, 255, 255))
        elif col:
            k = COL[col]
            if opn:
                E(x + 4, y + 4, x + 40, y + 40, shade(k, -9))
                E(x + 3, y + 3, x + 38, y + 38, k, outline=(0, 0, 0))
                E(x + 9, y + 9, x + 32, y + 32, shade(k, -7))
                E(x + 12, y + 14, x + 30, y + 32, shade(k, -11))
            else:
                R(x + 4, y + 8, x + 40, y + 40, shade(k, -9), 10)
                R(x + 4, y + 6, x + 38, y + 37, k, 10, outline=shade(k, -9))
                R(x + 5, y + 26, x + 37, y + 36, shade(k, -5))
                E(x + 4, y + 20, x + 38, y + 32, k)
                E(x + 10, y + 9, x + 20, y + 15, shade(k, 7))
im.save(os.path.join(here, '..', 'bilder', 'vorschau.png'))
print('bilder/vorschau.png geschrieben')
