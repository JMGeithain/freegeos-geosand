#!/usr/bin/env python3
"""Legt zu jedem Bild ein Eimer-Brett an und prueft es mit dem Pruefstand.

Liest die Bilder aus einer Datei im Format von levels.txt (Abschnitte
"= Name" mit 30 Bildzeilen; ein vorhandenes BRETT wird ersetzt) und
schreibt levels.txt mit Brettern. Pro Farbe so viele Eimer, dass jeder
etwa ZIEL Koerner fasst. Eimer, deren Sand unten im Bild liegt, kommen
nach oben; je spaeter das Level, desto mehr Mauern und Eis. Jedes Brett
wird mit test/solve_q durchgespielt (vorher: make -C test solve_q).

Aufruf:  python3 make_boards.py bilder.txt > levels.txt"""
import os, random, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

here = os.path.dirname(os.path.abspath(__file__))
SOLVE = os.path.join(here, '..', 'test', 'solve_q')
ZIEL = 160
COLS, ROWS = 5, 6

# Mauerbilder (Zeile, Spalte) - wie im Vorbild symmetrisch
WALLS = [
    [],
    [],
    [(2, 2)],
    [(1, 1), (1, 3)],
    [(1, 1), (1, 3), (3, 2)],
    [(1, 2), (2, 1), (2, 3)],
    [(1, 1), (1, 3), (2, 2), (3, 1), (3, 3)],
    [(1, 0), (1, 4), (2, 2), (3, 2)],
    [(1, 1), (1, 3), (2, 2), (3, 1), (3, 3)],
    [(1, 2), (2, 1), (2, 3), (4, 2)],
    [(1, 1), (1, 3), (2, 2), (3, 1), (3, 3)],
    [(1, 1), (1, 3), (2, 1), (2, 3), (4, 2)],
]
ICE = [0, 0, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4]


def read(path):
    levels, cur, mode = [], None, None
    for line in open(path, encoding='utf-8'):
        line = line.rstrip('\n')
        if line.startswith('= '):
            cur = [line[2:].strip(), []]
            levels.append(cur)
            mode = 'bild'
        elif cur is None or line == '#' or line.startswith('# '):
            continue
        elif line.strip() == 'BRETT':
            mode = 'brett'
        elif line.strip() == 'BILD':
            mode = 'bild'
        elif line.strip() and mode == 'bild':
            cur[1].append(line.strip())
    return levels


def plan(art, idx, rnd):
    cnt, depths = {}, {}
    for y, row in enumerate(art):
        for x, ch in enumerate(row):
            cnt[ch] = cnt.get(ch, 0) + 4
            depths.setdefault(ch, []).extend([(29 - y) * 2] * 4)
    buckets = []
    for ch in sorted(cnt):
        n = max(1, round(cnt[ch] / ZIEL))
        d = sorted(depths[ch])
        for k in range(n):
            buckets.append((d[min(len(d) - 1, int((k + 0.5) * len(d) / n))] + rnd.uniform(-6, 6), ch))
    buckets.sort()
    walls = list(WALLS[min(idx, len(WALLS) - 1)])
    while len(buckets) + len(walls) > COLS * ROWS:
        walls.pop()
    rows = min(ROWS, -(-(len(buckets) + len(walls)) // COLS))
    # Felder, die auch ohne Eimer keinen Weg nach oben haben, werden Mauer
    reach = {(0, c) for c in range(COLS) if (0, c) not in walls}
    todo = list(reach)
    while todo:
        r, c = todo.pop()
        for rc in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
            if 0 <= rc[0] < rows and 0 <= rc[1] < COLS and rc not in walls and rc not in reach:
                reach.add(rc)
                todo.append(rc)
    walls += [(r, c) for r in range(rows) for c in range(COLS)
              if (r, c) not in reach and (r, c) not in walls]
    cells = [(r, c) for r in range(rows) for c in range(COLS) if (r, c) not in walls]
    assert len(cells) >= len(buckets)
    # obere Zeilen zuerst, innerhalb der Zeile zufaellig
    cells.sort(key=lambda rc: (rc[0] + rnd.uniform(-0.6, 0.6), rnd.random()))
    board = [['..'] * COLS for _ in range(rows)]
    for (r, c) in walls:
        if r < rows:
            board[r][c] = '#0'
    order = []
    for (need, ch), (r, c) in zip(buckets, cells):
        board[r][c] = ch + '0'
        order.append((r, c))
    # Eis auf spaete Eimer am Rand
    late = [rc for rc in order[len(order) // 2:] if rc[0] >= 1]
    rnd.shuffle(late)
    nice = ICE[min(idx, len(ICE) - 1)]
    for k, (r, c) in enumerate(late[:nice]):
        pos = order.index((r, c))
        # taut sicher, bevor die freien Eimer ausgehen
        n = max(2, min(pos // 2 + rnd.randint(-1, 2), (len(order) - nice) // 2))
        board[r][c] = board[r][c][0] + ('%d' % n if n < 10 else chr(ord('A') + n - 10))
    return board


def level_string(board, art):
    return ''.join(''.join(row) for row in board) + '|' + ''.join(art)


def main():
    levels = read(sys.argv[1])
    out = ['# GeoSand - Level',
           '#',
           '# Jedes Level: "= Name", dann BRETT (Zeilen mit 5 Feldern) und BILD',
           '# (30 Zeilen mit je 30 Buchstaben, ein Buchstabe = 2 x 2 Sandkoerner).',
           '#',
           '# Farben: Y gelb  G gruen  C tuerkis  P lila  W creme  R rot  B blau',
           '#         O orange  K rosa  N braun  S grau  D dunkelgruen  X schwarz',
           '#         T dunkelblau  E dunkeltuerkis',
           '#',
           '# Brett-Feld (2 Zeichen): ".." frei, "#0" Mauer, Farbe + Eis, z. B.',
           '# "C0" tuerkiser Eimer, "R5" roter Eimer unter Eis, das nach 5 Eimern',
           '# taut (10..35 = A..Z). Jeder Eimer einer Farbe fasst gleich viel; die',
           '# Koerner einer Farbe werden auf ihre Eimer verteilt.',
           '#',
           '# Nach dem Aendern:  python3 make_levels.py  und den Pruefstand laufen lassen.',
           '']
    for idx, (name, art) in enumerate(levels):
        assert len(art) == 30 and all(len(r) == 30 for r in art), name
        found = None
        with ThreadPoolExecutor(8) as ex:
            for base in range(0, 400, 8):
                boards = [plan(art, idx, random.Random(idx * 1000 + seed))
                          for seed in range(base, base + 8)]
                runs = list(ex.map(lambda b: subprocess.run(
                    [SOLVE, '-q', level_string(b, art)], capture_output=True, text=True), boards))
                for k, res in enumerate(runs):
                    if res.returncode == 0:
                        found = (base + k, boards[k], res)
                        break
                if found:
                    break
        if not found:
            sys.exit('Kein loesbares Brett fuer %s' % name)
        seed, board, res = found
        print('%2d %-12s Versuch %3d, %s Schritte' % (idx + 1, name, seed, res.stdout.split()[1]),
              file=sys.stderr)
        out.append('= %s' % name)
        out.append('BRETT')
        out += [' '.join(row) for row in board]
        out.append('BILD')
        out += art
        out.append('')
    print('\n'.join(out))


if __name__ == '__main__':
    main()
