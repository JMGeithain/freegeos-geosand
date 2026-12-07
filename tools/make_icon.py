#!/usr/bin/env python3
"""Programmsymbol von GeoSand: ein kleines Sandbild (Himmel, Sonne, Wiese)
im hellen Rahmen, aus dem unten Sand in einen lila Eimer rieselt - auf
durchsichtigem Grund. Gezeichnet Punkt fuer Punkt in den 16 GEOS-Farben.

Erzeugt GeoSand/sicon.goh (gross 64x40, normal 48x30, klein 32x20,
Werkzeug 15x15 - alle 4 Bit mit Maske), icon/geosand-64x40.pcx zum
Nachbearbeiten im Icon-Editor und icon/vorschau.png.
Aufruf:  python3 make_icon.py"""
import os
from PIL import Image

here = os.path.dirname(os.path.abspath(__file__))
GEOS = [(0, 0, 0), (0, 0, 170), (0, 170, 0), (0, 170, 170), (170, 0, 0), (170, 0, 170),
        (170, 85, 0), (170, 170, 170), (85, 85, 85), (85, 85, 255), (85, 255, 85),
        (85, 255, 255), (255, 85, 85), (255, 85, 255), (255, 255, 85), (255, 255, 255)]
T = -1
BLACK, DGREEN, MAGENTA, LGRAY, DGRAY, LGREEN, LCYAN, YELLOW, WHITE = 0, 2, 5, 7, 8, 10, 11, 14, 15


def put(img, x, y, c):
    if 0 <= y < len(img) and 0 <= x < len(img[0]):
        img[y][x] = c


def rect(img, x0, y0, x1, y1, c):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            put(img, x, y, c)


def ell(img, cx, cy, rx, ry, c):
    for y in range(len(img)):
        for x in range(len(img[0])):
            if ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= 1.0:
                img[y][x] = c


def icon(W, H, tool=False):
    img = [[T] * W for _ in range(H)]
    if tool:                                   # nur der Eimer mit Sand
        rect(img, 2, 5, 12, 13, MAGENTA)
        rect(img, 1, 3, 13, 5, MAGENTA)
        rect(img, 3, 3, 11, 4, YELLOW)
        rect(img, 6, 0, 7, 2, YELLOW)
        for y in range(5, 14):
            put(img, 1 if y < 9 else 2, y, BLACK)
            put(img, 13 if y < 9 else 12, y, BLACK)
        rect(img, 2, 14, 12, 14, BLACK)
        return img
    s = H / 40.0
    # Bild im Rahmen, links oben
    fx0, fy0 = round(4 * s), round(1 * s)
    fx1, fy1 = round(36 * s), round(24 * s)
    rect(img, fx0, fy0, fx1, fy1, DGRAY)
    rect(img, fx0 + 1, fy0 + 1, fx1 - 1, fy1 - 1, WHITE)
    b = max(2, round(3 * s))
    px0, py0, px1, py1 = fx0 + b, fy0 + b, fx1 - b, fy1 - b
    rect(img, px0, py0, px1, py1, LCYAN)
    hg = py1 - round((py1 - py0) * 0.28)
    rect(img, px0, hg, px1, py1, LGREEN)
    rect(img, px0, hg, px1, hg, YELLOW)
    ell(img, px0 + (px1 - px0) * 0.68, py0 + (hg - py0) * 0.42, max(1.5, 4 * s), max(1.5, 4 * s), YELLOW)
    # ein Loch unten rechts, wo der Sand herauslaeuft (dunkler Trichter)
    hx = px1 - round(2 * s)
    for k in range(max(2, round(4 * s))):
        rect(img, hx - k, py1 - k, hx + k, py1 - k, DGRAY)
    # Sandstrahl
    ex = round(48 * s)
    sy = fy1 + 1
    by = round(22 * s)
    # Eimer rechts unten
    bw, bh = round(20 * s), round(12 * s)
    bx0 = min(W - bw - 1, round(36 * s))
    by0 = H - bh - 1
    for y in range(by0, H - 1):
        t = (y - by0) / max(1, bh)
        inset = round(t * 3 * s)
        rect(img, bx0 + inset, y, bx0 + bw - inset, y, MAGENTA)
        put(img, bx0 + inset, y, BLACK)
        put(img, bx0 + bw - inset, y, BLACK)
    rect(img, bx0 + round(3 * s), H - 1, bx0 + bw - round(3 * s), H - 1, BLACK)
    ell(img, bx0 + bw / 2, by0, bw / 2 + 0.5, max(1.2, 3 * s), MAGENTA)
    ell(img, bx0 + bw / 2, by0, bw / 2 - 1.5, max(0.8, 2 * s), BLACK)
    ell(img, bx0 + bw / 2, by0 + 0.4 * s, bw / 2 - 3 * s, max(0.6, 1.4 * s), YELLOW)
    if s >= 0.7:
        rect(img, bx0 + round(4 * s), by0 + round(5 * s), bx0 + round(5 * s), H - round(4 * s), WHITE)
    # Strahl vom Loch zum Eimer (schraeg, Koerner)
    cx = bx0 + bw // 2
    y0, y1 = py1 + 1, by0 - 1
    for y in range(y0, y1 + 1):
        f = (y - y0) / max(1, y1 - y0)
        x = round(hx + (cx - hx) * f)
        put(img, x, y, YELLOW)
        put(img, x + 1, y, YELLOW)
        if s >= 0.7:
            put(img, x + 2, y, YELLOW)
    return img


SIZES = [
    ('GSLargeIconMoniker', 'large', 'icon', 64, 40),
    ('GSSmallIconMoniker', 'standard', 'icon', 48, 30),
    ('GSTinyIconMoniker', 'tiny', 'icon', 32, 20),
    ('GSMiniIconMoniker', 'tiny', 'tool', 15, 15),
]


def bitmap(img):
    W = len(img[0])
    out = []
    for row in img:
        for x in range(0, W, 8):
            b = 0
            for k in range(8):
                if x + k < W and row[x + k] != T:
                    b |= 0x80 >> k
            out.append(b)
        for x in range(0, W, 2):
            a = max(row[x], 0)
            b = max(row[x + 1], 0) if x + 1 < W else 0
            out.append((a << 4) | b)
    return out


def fmt(d):
    return ',\n'.join('\t\t' + ', '.join('0x%02x' % v for v in d[i:i + 16])
                      for i in range(0, len(d), 16))


def to_image(img, bg):
    W, H = len(img[0]), len(img)
    im = Image.new('RGB', (W, H), bg)
    for y in range(H):
        for x in range(W):
            if img[y][x] != T:
                im.putpixel((x, y), GEOS[img[y][x]])
    return im


parts = ['/* Erzeugt von tools/make_icon.py - GeoSand-Symbol (Sandbild, Eimer) */\n\n']
imgs = []
for name, size, style, W, H in SIZES:
    img = icon(W, H, tool=(style == 'tool'))
    imgs.append(img)
    d = bitmap(img)
    parts.append('@visMoniker %s = {\n    size = %s;\n    style = %s;\n    aspectRatio = normal;\n'
                 '    color = color4;\n    cachedSize = %d, %d;\n    gstring {\n'
                 '\tGSDrawBitmapAtCP(%d),\n\tBitmap(%d, %d, BMC_UNCOMPACTED, (BMF_4BIT | BMT_MASK)),\n'
                 '%s,\n\tGSEndString()\n    }\n}\n\n' % (name, size, style, W, H, len(d) + 6, W, H, fmt(d)))
with open(os.path.join(here, '..', 'GeoSand', 'sicon.goh'), 'w') as f:
    f.write(''.join(parts))

pal = Image.new('P', (64, 40))
flat = []
for c in GEOS:
    flat += list(c)
pal.putpalette(flat + [0] * (768 - len(flat)))
pal.putdata([15 if v == T else v for row in imgs[0] for v in row])
pal.save(os.path.join(here, '..', 'icon', 'geosand-64x40.pcx'))

row = []
for bg in ((255, 255, 255), (170, 170, 170)):
    ims = [to_image(i, bg).resize((len(i[0]) * 4, len(i) * 4), Image.NEAREST) for i in imgs]
    w = sum(i.width for i in ims) + 20 * len(ims)
    canvas = Image.new('RGB', (w, 170), bg)
    x = 10
    for i in ims:
        canvas.paste(i, (x, 5))
        x += i.width + 20
    row.append(canvas)
prev = Image.new('RGB', (row[0].width, 340))
prev.paste(row[0], (0, 0))
prev.paste(row[1], (0, 170))
prev.save(os.path.join(here, '..', 'icon', 'vorschau.png'))
print('sicon.goh, geosand-64x40.pcx und vorschau.png geschrieben')
