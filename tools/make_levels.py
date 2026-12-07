#!/usr/bin/env python3
"""Macht aus tools/levels.txt die Datei GeoSand/slevels.goh.

Jedes Level wird ein Chunk "Brett|Bild": das Brett zeilenweise mit je
2 Zeichen pro Feld, danach die 30 x 30 Bildpunkte. Namen werden in den
GEOS-Zeichensatz umgesetzt (oktal, weil goc nach \\x8a auch folgende
Hex-Ziffern liest). Aufruf:  python3 make_levels.py"""
import os, sys

here = os.path.dirname(os.path.abspath(__file__))
GEOS = {'ä': 0o212, 'ö': 0o232, 'ü': 0o237, 'ß': 0o247,
        'Ä': 0o200, 'Ö': 0o205, 'Ü': 0o206}
LETTERS = set('YGCPWRBOKNSDXTE')
MAX_LEVELS = 12                          # je 6 in LevelData und LevelData2


def geos(s):
    return ''.join('\\%03o' % GEOS[ch] if ch in GEOS else ch for ch in s)


def read_levels():
    levels, cur, mode = [], None, None
    for line in open(os.path.join(here, 'levels.txt'), encoding='utf-8'):
        line = line.rstrip('\n')
        if line == '#' or line.startswith('# '):     # Kommentar (Brettzeilen beginnen mit "#0")
            continue
        if line.startswith('= '):
            cur = {'name': line[2:].strip(), 'brett': [], 'bild': []}
            levels.append(cur)
        elif line.strip() in ('BRETT', 'BILD'):
            mode = line.strip().lower()
        elif line.strip() and cur is not None:
            cur[mode].append(line.split() if mode == 'brett' else line.strip())
    return levels


def check(lv):
    name, brett, bild = lv['name'], lv['brett'], lv['bild']
    assert 1 <= len(brett) <= 6 and all(len(r) == 5 for r in brett), name + ': Brett 5 breit, 1..6 hoch'
    assert len(bild) == 30 and all(len(r) == 30 for r in bild), name + ': Bild 30 x 30'
    colors = {ch for r in bild for ch in r}
    assert colors <= LETTERS, name + ': unbekannte Farbe %s' % (colors - LETTERS)
    have = {}
    for r in brett:
        for f in r:
            assert len(f) == 2, name + ': Feld ' + f
            if f[0] not in '.#':
                assert f[0] in LETTERS, name + ': Eimerfarbe ' + f
                have[f[0]] = have.get(f[0], 0) + 1
    for ch in colors:
        assert ch in have, '%s: kein Eimer fuer Farbe %s' % (name, ch)
    for ch in have:
        assert ch in colors, '%s: Eimer %s, aber keine Farbe im Bild' % (name, ch)
    return have


def main():
    levels = read_levels()
    assert len(levels) == MAX_LEVELS, 'genau %d Level (geosand.goc kennt Level1..Level12)' % MAX_LEVELS
    p = ['/* Erzeugt von tools/make_levels.py aus tools/levels.txt - nicht von Hand aendern */\n',
         '\n@start LevelData, data;\n\n']
    for i, lv in enumerate(levels):
        if i == 6:                          # zweite Haelfte in eigene Ressource
            p.append('@end LevelData;\n\n@start LevelData2, data;\n\n')
        have = check(lv)
        p.append('/* %d: %s - %d Eimer */\n' % (i + 1, lv['name'], sum(have.values())))
        p.append('@chunk char Level%d[] =\n' % (i + 1))
        lines = ['"%s"' % ''.join(r) for r in lv['brett']]
        lines[-1] = lines[-1][:-1] + '|"'
        lines += ['"%s"' % r for r in lv['bild']]
        p.append('\n'.join('    ' + l for l in lines))
        p.append(';\n\n')
        cnt = {}
        for r in lv['bild']:
            for ch in r:
                cnt[ch] = cnt.get(ch, 0) + 4
        print('%2d %-12s %s' % (i + 1, lv['name'], '  '.join(
            '%s:%dx%d' % (ch, have[ch], cnt[ch] // have[ch]) for ch in sorted(have))), file=sys.stderr)
    p.append('/* Namen der Level (im ResEdit uebersetzbar) */\n')
    p.append('@chunk char StrLevelNames[] = "%s";\n\n' % geos('|'.join(l['name'] for l in levels)))
    p.append('@end LevelData2;\n\n' if len(levels) > 6 else '@end LevelData;\n\n')
    p.append('#define NUM_LEVELS %d\n' % len(levels))
    open(os.path.join(here, '..', 'GeoSand', 'slevels.goh'), 'w').write(''.join(p))


if __name__ == '__main__':
    main()
