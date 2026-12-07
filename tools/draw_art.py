#!/usr/bin/env python3
"""Zeichnet die Bilder der Level (30 x 30 Punkte, ein Buchstabe je Farbe)
und gibt sie als Grundgeruest fuer tools/levels.txt aus. Nur einmal zum
Anlegen gebraucht - danach werden die Bilder direkt in levels.txt bearbeitet.

Farben: Y gelb  G gruen  C tuerkis  P lila  W creme  R rot  B blau
        O orange  K rosa  N braun  S grau  D dunkelgruen  X schwarz
        T dunkelblau  E dunkeltuerkis
Aufruf:  python3 draw_art.py > neu.txt"""
import math

N = 30


def canvas(c):
    return [[c] * N for _ in range(N)]


def rect(g, x0, y0, x1, y1, c):
    for y in range(max(0, y0), min(N, y1 + 1)):
        for x in range(max(0, x0), min(N, x1 + 1)):
            g[y][x] = c


def disc(g, cx, cy, r, c):
    for y in range(N):
        for x in range(N):
            if (x - cx) ** 2 + (y - cy) ** 2 <= r * r:
                g[y][x] = c


def ell(g, cx, cy, rx, ry, c, cond=lambda x, y: True):
    for y in range(N):
        for x in range(N):
            if ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= 1 and cond(x, y):
                g[y][x] = c


def poly(g, pts, c):
    for y in range(N):
        for x in range(N):
            px, py = x + 0.5, y + 0.5
            inside = False
            j = len(pts) - 1
            for i in range(len(pts)):
                xi, yi = pts[i]
                xj, yj = pts[j]
                if (yi > py) != (yj > py) and px < (xj - xi) * (py - yi) / (yj - yi) + xi:
                    inside = not inside
                j = i
            if inside:
                g[y][x] = c


def ground(g, y0, top, body):
    rect(g, 0, y0, N - 1, y0, top)
    rect(g, 0, y0 + 1, N - 1, N - 1, body)


def herz():
    g = canvas('C')
    disc(g, 10, 11, 5.6, 'R')
    disc(g, 19, 11, 5.6, 'R')
    poly(g, [(4.6, 13), (25.4, 13), (15, 25)], 'R')
    return g


def sonne():
    g = canvas('C')
    ground(g, 22, 'G', 'G')
    disc(g, 15, 11, 5, 'Y')
    for a in range(0, 360, 45):
        r = math.radians(a)
        for d in (7, 8):
            x, y = round(15 + d * math.cos(r)), round(11 + d * math.sin(r))
            if 0 <= y < 22:
                g[y][x] = 'Y'
    return g


def haus():
    g = canvas('C')
    ground(g, 24, 'G', 'D')
    rect(g, 7, 14, 22, 23, 'W')
    poly(g, [(4, 14.5), (26, 14.5), (15, 4)], 'R')
    rect(g, 13, 17, 16, 23, 'N')
    rect(g, 9, 16, 11, 18, 'B')
    rect(g, 18, 16, 20, 18, 'B')
    return g


def schirm():
    g = canvas('C')
    rect(g, 0, 26, N - 1, 26, 'Y')
    rect(g, 0, 27, N - 1, 28, 'G')
    rect(g, 0, 29, N - 1, 29, 'Y')
    ell(g, 15, 13, 13, 10, 'P', lambda x, y: y <= 13)
    ell(g, 15, 13, 11.5, 8.5, 'Y', lambda x, y: y <= 11)
    ell(g, 15, 13, 5.5, 8.5, 'G', lambda x, y: y <= 11)
    for x in range(2, 29):
        if x % 6 == 3:
            g[13][x] = 'C'
    rect(g, 14, 2, 15, 3, 'P')
    rect(g, 15, 12, 16, 22, 'W')
    rect(g, 11, 22, 16, 23, 'W')
    rect(g, 11, 20, 12, 21, 'W')
    return g


def baum():
    g = canvas('C')
    ground(g, 25, 'G', 'D')
    rect(g, 13, 16, 16, 25, 'N')
    disc(g, 15, 11, 8, 'D')
    disc(g, 14, 10, 6, 'G')
    for (x, y) in ((11, 8), (17, 12), (13, 14), (18, 7)):
        g[y][x] = 'R'
    return g


def pilz():
    g = canvas('C')
    ground(g, 25, 'G', 'D')
    rect(g, 11, 15, 18, 25, 'W')
    ell(g, 15, 15, 12, 10, 'R', lambda x, y: y <= 15)
    for (cx, cy, r) in ((10, 11, 1.6), (17, 8, 1.8), (21, 13, 1.5)):
        disc(g, cx, cy, r, 'W')
    return g


def fisch():
    g = canvas('B')
    rect(g, 0, 26, N - 1, N - 1, 'Y')
    ell(g, 13, 14, 9, 6, 'O')
    poly(g, [(20, 14), (28, 8), (28, 20)], 'O')
    rect(g, 7, 11, 8, 12, 'X')
    for (x, y) in ((5, 4), (7, 2), (21, 3), (24, 5)):
        g[y][x] = 'W'
    for x in (2, 4, 7, 22, 25, 27):
        rect(g, x, 22, x, 25, 'D')
    return g


def boot():
    g = canvas('C')
    rect(g, 0, 22, N - 1, N - 1, 'B')
    disc(g, 25, 5, 3, 'Y')
    poly(g, [(5, 21), (25, 21), (22, 25), (8, 25)], 'N')
    rect(g, 14, 4, 14, 20, 'N')
    poly(g, [(15, 4), (15, 19), (24, 19)], 'W')
    poly(g, [(13, 6), (13, 19), (6, 19)], 'W')
    return g


def blume():
    g = canvas('C')
    ground(g, 25, 'G', 'D')
    rect(g, 14, 15, 15, 25, 'D')
    poly(g, [(15, 21), (21, 17), (22, 19)], 'G')
    for a in range(0, 360, 60):
        r = math.radians(a)
        disc(g, 14.5 + 4.5 * math.cos(r), 10 + 4.5 * math.sin(r), 3.2, 'K')
    disc(g, 14.5, 10, 2.8, 'Y')
    return g


def iglu():
    g = canvas('T')
    rect(g, 0, 22, N - 1, N - 1, 'W')
    ell(g, 15, 22, 12, 11, 'S', lambda x, y: y <= 22)
    ell(g, 15, 22, 11, 10, 'W', lambda x, y: y <= 22)
    for y in (14, 18):
        for x in range(N):
            if g[y][x] == 'W':
                g[y][x] = 'S'
    ell(g, 15, 22, 4, 6, 'X', lambda x, y: y <= 22)
    for (x, y) in ((3, 3), (8, 6), (22, 2), (27, 7), (16, 4)):
        g[y][x] = 'W'
    return g


def eis():
    g = canvas('C')
    poly(g, [(8, 15), (22, 15), (15, 29)], 'O')
    for k in range(-14, 20, 4):
        for x in range(N):
            y = x + k
            if 0 <= y < N and g[y][x] == 'O':
                g[y][x] = 'N'
    disc(g, 15, 12, 6, 'K')
    disc(g, 15, 6, 4.5, 'W')
    disc(g, 15, 1.5, 1.3, 'R')
    return g


def rakete():
    g = canvas('T')
    for (x, y) in ((3, 4), (25, 3), (6, 18), (26, 15), (4, 27), (24, 25), (9, 10)):
        g[y][x] = 'W'
    ell(g, 15, 13, 5, 11, 'W')
    rect(g, 10, 6, 20, 6, 'R')
    disc(g, 15, 11, 2, 'C')
    poly(g, [(10, 17), (10, 24), (6, 25)], 'R')
    poly(g, [(20, 17), (20, 24), (24, 25)], 'R')
    poly(g, [(12, 24), (18, 24), (15, 29)], 'O')
    rect(g, 14, 24, 16, 26, 'Y')
    ell(g, 15, 2, 2, 2.5, 'R', lambda x, y: y <= 3)
    return g


LEVELS = [('Herz', herz), ('Sonne', sonne), ('Haus', haus), ('Regenschirm', schirm),
          ('Baum', baum), ('Pilz', pilz), ('Fisch', fisch), ('Segelboot', boot),
          ('Blume', blume), ('Iglu', iglu), ('Eisbecher', eis), ('Rakete', rakete)]

if __name__ == '__main__':
    for name, f in LEVELS:
        g = f()
        print('= %s' % name)
        for row in g:
            print(''.join(row))
        print()
