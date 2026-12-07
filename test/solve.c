/***********************************************************************
 *  GeoSand - Pruefstand
 *
 *  Spielt jedes Level mit der echten Spiellogik (slogic.h) und einem
 *  einfachen Spieler: Er schickt einen offenen Eimer aufs Band, wenn
 *  unten im Bild Sand seiner Farbe liegt, den die Eimer auf dem Band
 *  nicht schon holen. Schafft er jedes Level, ist jedes Level loesbar.
 *
 *  ./solve                alle Level aus levels_gen.h
 *  ./solve -q "<level>"   nur dieses Level, Rueckgabe 0 = geschafft
 *  ./solve -v             mit Zwischenstaenden
 *  ./solve -s 600 4       Zustand von Bild 4 nach 600 Schritten (fuer
 *                         tools/preview.py)
 ***********************************************************************/
#include "types.h"
#include "../GeoSand/slogic.h"
#ifndef NO_LEVELS
#include "levels_gen.h"
#endif

static int verbose;

/* Wie viele Koerner einer Farbe liegen in den untersten Reihen? */
static int
BottomCount(byte col, int rows)
{
    int x, y, n = 0;
    for (y = GH - rows; y < GH; y++)
        for (x = 0; x < GW; x++)
            if (gGrid[y][x] == col) n++;
    return n;
}

/* Wie tief liegt das tiefste Korn der Farbe (Koerner darunter)? */
static int
Depth(byte col)
{
    int x, y, best = 99999;
    for (x = 0; x < GW; x++) {
        int below = 0;
        for (y = GH - 1; y >= 0; y--) {
            if (gGrid[y][x] == col) {
                if (below < best) best = below;
                break;
            }
            if (gGrid[y][x]) below++;
        }
    }
    return best;
}

static int
Pick(void)
{
    int r, c, i, best = -1, bestScore = 0, onBand;
    for (r = 0; r < gRows; r++) {
        for (c = 0; c < BCOLS; c++) {
            int score;
            byte col;
            if (!bOpen[r][c]) continue;
            col = bColor[r][c];
            onBand = 0;
            for (i = 0; i < SLOTS; i++)
                if (sColor[i] == col) onBand += sCap[i] - sFill[i];
            score = BottomCount(col, 3) - onBand;
            if (score > bestScore) {
                bestScore = score;
                best = r * BCOLS + c;
            }
        }
    }
    if (best < 0 && sBusy == 0) {
        int d, bd = 99999;
        for (r = 0; r < gRows; r++)
            for (c = 0; c < BCOLS; c++)
                if (bOpen[r][c] && (d = Depth(bColor[r][c])) < bd) {
                    bd = d;
                    best = r * BCOLS + c;
                }
    }
    return best;
}

/* Notfall: lange nichts los - irgendeinen Eimer, dessen Sand am tiefsten liegt */
static int
PickAny(void)
{
    int r, c, d, bd = 99999, best = -1;
    for (r = 0; r < gRows; r++)
        for (c = 0; c < BCOLS; c++)
            if (bOpen[r][c] && (d = Depth(bColor[r][c])) < bd) {
                bd = d;
                best = r * BCOLS + c;
            }
    return best;
}

/* 0 = geschafft, sonst 1; *steps = Schritte */
static long stopAt = -1;               /* -s: Zwischenstand ausgeben */

static void
Dump(void)
{
    int x, y, r, c, i;
    printf("BAND %u %u\n", bandPos, sBusy);
    for (i = 0; i < SLOTS; i++) printf("SLOT %d %u %u %u %d\n", i, sColor[i], sFill[i], sCap[i], sStream[i]);
    for (r = 0; r < gRows; r++) {
        printf("ROW");
        for (c = 0; c < BCOLS; c++) printf(" %u,%u,%u,%u", bWall[r][c], bColor[r][c], bIce[r][c], bOpen[r][c]);
        printf("\n");
    }
    for (y = 0; y < GH; y++) {
        printf("G ");
        for (x = 0; x < GW; x++) printf("%c", 'a' + gGrid[y][x]);
        printf("\n");
    }
}

static int
Play(const char *lvl, long *steps, word seed)
{
    long t = 0;
    int wait = 0, p;
    word ev;

    LoadLevel(lvl);
    gRand = seed;
    for (t = 0; t < 200000; t++) {
        if (wait) wait--;
        else if (sBusy < SLOTS && ((p = Pick()) >= 0 || (gIdle > 90 && (p = PickAny()) >= 0))) {
            SendBucket((byte) (p / BCOLS), (byte) (p % BCOLS));
            wait = 10;                      /* ein Mensch klickt nicht schneller */
        }
        ev = Step();
        if (t == stopAt) {
            Dump();
            return 0;
        }
        if (ev & EV_DONE) {
            *steps = t;
            return 0;
        }
        if (ev & EV_STUCK) {
            if (verbose) {
                int i;
                printf("  verstopft nach %ld Schritten, %u Koerner, Band:", t, gGrains);
                for (i = 0; i < SLOTS; i++) printf(" %c%u/%u", colLetters[sColor[i]], sFill[i], sCap[i]);
                printf("\n  Brett:");
                {
                    int r, c;
                    for (r = 0; r < gRows; r++) {
                        printf(" |");
                        for (c = 0; c < BCOLS; c++)
                            printf(" %c%c%c", bWall[r][c] ? '#' : bColor[r][c] ? colLetters[bColor[r][c]] : '.',
                                   bIce[r][c] ? 'a' + bIce[r][c] - 1 : '0', bOpen[r][c] ? '*' : ' ');
                    }
                    printf("\n  unten:");
                    for (c = 0; c < GW; c++) printf("%c", gGrid[GH - 1][c] ? colLetters[gGrid[GH - 1][c]] : '.');
                    printf("\n");
                }
            }
            *steps = t;
            return 1;
        }
    }
    *steps = t;
    return 1;
}

int
main(int argc, char **argv)
{
    long steps;
    int bad = 0;
#ifndef NO_LEVELS
    int i;
#endif

    if (argc > 1 && !strcmp(argv[1], "-v")) {
        verbose = 1;
        argc--;
        argv++;
    }
#ifndef NO_LEVELS
    if (argc > 3 && !strcmp(argv[1], "-s")) {     /* -s Schritt Bild */
        stopAt = atol(argv[2]);
        return Play(levelSrc[atoi(argv[3]) - 1], &steps, 1);
    }
#endif
    if (argc > 2 && !strcmp(argv[1], "-q")) {
        /* mit drei verschiedenen Zufallsfolgen (Sand rutscht anders) */
        int r = 0;
        long most = 0;
        word seed;
        for (seed = 1; seed <= 3 && !r; seed++) {
            r = Play(argv[2], &steps, seed);
            if (steps > most) most = steps;
        }
        printf("%d %ld\n", r, most);
        return r;
    }
#ifndef NO_LEVELS
    for (i = 0; i < NUM_LEVELS; i++) {
        word seed;
        for (seed = 1; seed <= 3; seed++) {
            int r = Play(levelSrc[i], &steps, seed);
            printf("Bild %2d, Lauf %u: %s nach %ld Schritten (%ld s)\n", i + 1, seed,
                   r ? "NICHT geschafft" : "geschafft", steps, steps / 30);
            bad |= r;
        }
    }
#endif
    return bad;
}
