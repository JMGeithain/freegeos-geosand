/***********************************************************************
 *
 *  PROJEKT:   GeoSand 1.0 fuer FreeGEOS
 *  DATEI:     slogic.h  -  Spiellogik (reines C, ohne GEOS-Aufrufe)
 *
 *  Wird von geosand.goc eingebunden und vom Pruefstand (test/) mit
 *  gcc uebersetzt.
 *
 *  Das Bild besteht aus 60 x 60 Sandkoernern. Unter dem Bild laeuft ein
 *  Band mit 5 Plaetzen im Kreis. Ein Eimer auf dem Band saugt Koerner
 *  seiner Farbe aus der untersten Reihe des Bildes; darueber rutscht
 *  der Sand nach. Ist der Eimer voll, verschwindet er und macht seinen
 *  Platz frei. Leer ist das Bild = Level geschafft.
 *
 *  Unten rechts stehen die Eimer im Brett (5 Spalten). Nur Eimer, die
 *  einen freien Weg nach oben haben, koennen aufs Band. Eis taut mit
 *  jedem Eimer, der aufs Band geht, um eins ab und gibt dann den Eimer
 *  darunter frei. Ein Schritt = 1/30 s.
 *
 *  SPDX-License-Identifier: Apache-2.0
 *  2026 (c) Johannes Moeller, Syhra
 *
 ***********************************************************************/

#define GW          60          /* Bild: Koerner waagerecht */
#define GH          60          /* Koerner senkrecht */
#define ART         30          /* Vorlage im Level: 30 x 30, je 2 x 2 Koerner */
#define GRAIN       4           /* Punkte je Korn */

#define BCOLS       5           /* Brett */
#define BROWS       6

#define SLOTS       5           /* Plaetze auf dem Band */
#define LOOP        320         /* Laenge des Bandes rundherum (Punkte) */
#define SLOT_DIST   (LOOP / SLOTS)
#define VIS_OFF     40          /* Bandstelle, die am linken Bildrand steht */
#define BK_W        32          /* Eimer auf dem Band: Breite */
#define BAND_SPEED  2           /* Punkte je Schritt */
#define SUCK_RATE   2           /* Koerner je Schritt und Eimer */
#define IDLE_LIMIT  (LOOP / BAND_SPEED + 20)   /* eine ganze Runde nichts */

#define NUM_COLORS  15          /* Farben 1..15, 0 = leer */

/* Ereignisse eines Schritts */
#define EV_POUR     0x0001      /* irgendwo floss Sand */
#define EV_FULL     0x0002      /* ein Eimer ist voll */
#define EV_DONE     0x0004      /* Bild leer */
#define EV_STUCK    0x0008      /* nichts geht mehr */
#define EV_GRAINS   0x0010      /* Koerner haben sich bewegt */

/* Ergebnis von SendBucket */
#define SEND_OK     0
#define SEND_NOWAY  1           /* Eimer hat keinen Weg nach oben */
#define SEND_FULL   2           /* Band voll */

/* ---------- Zustand ---------- */

byte  gGrid[GH][GW];            /* Farbe je Korn, 0 = leer */
word  gGrains;                  /* Koerner im Bild */

byte  bColor[BROWS][BCOLS];     /* Eimerfarbe (auch unter Eis), 0 = keiner */
byte  bWall[BROWS][BCOLS];      /* Mauer */
byte  bIce[BROWS][BCOLS];       /* Eis: so viele Eimer noch, 0 = kein Eis */
byte  bOpen[BROWS][BCOLS];      /* Eimer hat Weg nach oben */
word  bCap[BROWS][BCOLS];       /* Fassungsvermoegen */
byte  gRows;                    /* Zeilen im Brett */

word  bandPos;                  /* Lage des Bandes 0..LOOP-1 */
byte  sColor[SLOTS];            /* Eimer auf dem Platz, 0 = frei */
word  sFill[SLOTS], sCap[SLOTS];
sword sStream[SLOTS];           /* Spalte, aus der zuletzt Sand floss, -1 = keine */
byte  sBusy;                    /* belegte Plaetze */
word  gIdle;                    /* Schritte ohne Bewegung */
word  gSent;                    /* Eimer aufs Band geschickt */

static word gRand = 1;

static word
Rnd(void)
{
    gRand = gRand * 25173U + 13849U;
    return gRand >> 8;
}

/* ---------- Farbe aus Buchstabe ---------- */

static const char colLetters[NUM_COLORS + 1] = " YGCPWRBOKNSDXTE";

static byte
ColorOf(char ch)
{
    byte i;
    for (i = 1; i <= NUM_COLORS; i++) {
        if (colLetters[i] == ch) return i;
    }
    return 0;
}

/* ---------- Brett ---------- */

/* Welche Eimer haben einen Weg nach oben? Freie Felder, die von der
 * oberen Kante aus erreichbar sind, und Eimer daneben. */
static void
UpdateOpen(void)
{
    byte reach[BROWS][BCOLS];
    byte r, c, changed;

    for (r = 0; r < BROWS; r++) {
        for (c = 0; c < BCOLS; c++) {
            reach[r][c] = 0;
            bOpen[r][c] = 0;
        }
    }
    for (c = 0; c < BCOLS; c++) {
        if (!bWall[0][c] && !bIce[0][c] && !bColor[0][c]) reach[0][c] = 1;
    }
    do {
        changed = 0;
        for (r = 0; r < gRows; r++) {
            for (c = 0; c < BCOLS; c++) {
                if (reach[r][c] || bWall[r][c] || bIce[r][c] || bColor[r][c]) continue;
                if ((r > 0 && reach[r - 1][c]) || (r + 1 < gRows && reach[r + 1][c]) ||
                    (c > 0 && reach[r][c - 1]) || (c + 1 < BCOLS && reach[r][c + 1])) {
                    reach[r][c] = 1;
                    changed = 1;
                }
            }
        }
    } while (changed);
    for (r = 0; r < gRows; r++) {
        for (c = 0; c < BCOLS; c++) {
            if (!bColor[r][c] || bIce[r][c]) continue;
            if (r == 0 || reach[r - 1][c] ||
                (r + 1 < gRows && reach[r + 1][c]) ||
                (c > 0 && reach[r][c - 1]) || (c + 1 < BCOLS && reach[r][c + 1])) {
                bOpen[r][c] = 1;
            }
        }
    }
}

static Boolean
AnyOpen(void)
{
    byte r, c;
    for (r = 0; r < gRows; r++) {
        for (c = 0; c < BCOLS; c++) {
            if (bOpen[r][c]) return TRUE;
        }
    }
    return FALSE;
}

/* ---------- Level laden ----------
 * Aufbau: Brett "rows*5 Felder, je 2 Zeichen" | Bild "30*30 Buchstaben"
 * Feld: erstes Zeichen '.' frei, '#' Mauer, sonst Eimerfarbe;
 *       zweites Zeichen Eis: '0' keins, '1'..'9', 'A'..'Z' = 10..35 */
static void
LoadLevel(const char *s)
{
    word i, n, x, y, cnt[NUM_COLORS + 1], seen[NUM_COLORS + 1], num[NUM_COLORS + 1];
    byte r, c, col;
    char ch;

    for (r = 0; r < BROWS; r++) {
        for (c = 0; c < BCOLS; c++) {
            bColor[r][c] = bWall[r][c] = bIce[r][c] = 0;
            bCap[r][c] = 0;
        }
    }
    n = 0;
    while (s[n] && s[n] != '|') n++;
    gRows = (byte) (n / (2 * BCOLS));
    if (gRows > BROWS) gRows = BROWS;
    for (i = 0; i < (word) gRows * BCOLS; i++) {
        r = (byte) (i / BCOLS);
        c = (byte) (i % BCOLS);
        ch = s[2 * i];
        if (ch == '#') bWall[r][c] = 1;
        else if (ch != '.') bColor[r][c] = ColorOf(ch);
        ch = s[2 * i + 1];
        if (ch >= '1' && ch <= '9') bIce[r][c] = (byte) (ch - '0');
        else if (ch >= 'A' && ch <= 'Z') bIce[r][c] = (byte) (ch - 'A' + 10);
    }
    s += n;
    if (*s == '|') s++;

    for (i = 0; i <= NUM_COLORS; i++) cnt[i] = seen[i] = num[i] = 0;
    gGrains = 0;
    for (y = 0; y < ART; y++) {
        for (x = 0; x < ART; x++) {
            col = (*s) ? ColorOf(*s++) : 0;
            gGrid[2 * y][2 * x] = gGrid[2 * y][2 * x + 1] = col;
            gGrid[2 * y + 1][2 * x] = gGrid[2 * y + 1][2 * x + 1] = col;
            if (col) {
                cnt[col] += 4;
                gGrains += 4;
            }
        }
    }
    /* Fassungsvermoegen: Koerner der Farbe gleichmaessig auf ihre Eimer */
    for (r = 0; r < gRows; r++) {
        for (c = 0; c < BCOLS; c++) num[bColor[r][c]]++;
    }
    for (r = 0; r < gRows; r++) {
        for (c = 0; c < BCOLS; c++) {
            col = bColor[r][c];
            if (!col) continue;
            bCap[r][c] = cnt[col] / num[col] + (seen[col] < cnt[col] % num[col] ? 1 : 0);
            seen[col]++;
        }
    }
    for (i = 0; i < SLOTS; i++) {
        sColor[i] = 0;
        sFill[i] = sCap[i] = 0;
        sStream[i] = -1;
    }
    sBusy = 0;
    bandPos = 0;
    gIdle = 0;
    gSent = 0;
    UpdateOpen();
}

/* Linke Kante des Platzes auf dem Bildschirm, relativ zum linken
 * Bildrand (kann negativ oder > Bildbreite sein) */
static sword
SlotX(byte i)
{
    return (sword) ((bandPos + (word) i * SLOT_DIST) % LOOP) - VIS_OFF;
}

/* Eimer aus dem Brett aufs Band */
static byte
SendBucket(byte r, byte c)
{
    byte  i, best = SLOTS, rr, cc;
    sword d, bestD = 0x7fff;

    if (r >= gRows || c >= BCOLS || !bOpen[r][c]) return SEND_NOWAY;
    if (sBusy >= SLOTS) return SEND_FULL;
    /* der freie Platz, der als naechster links ins Bild kommt */
    for (i = 0; i < SLOTS; i++) {
        if (sColor[i]) continue;
        d = -BK_W - SlotX(i);               /* Weg bis zum linken Bildrand */
        while (d < 0) d += LOOP;
        if (d < bestD) {
            bestD = d;
            best = i;
        }
    }
    if (best >= SLOTS) return SEND_FULL;
    sColor[best] = bColor[r][c];
    sCap[best] = bCap[r][c];
    sFill[best] = 0;
    sStream[best] = -1;
    sBusy++;
    gSent++;
    bColor[r][c] = 0;
    bCap[r][c] = 0;
    gIdle = 0;
    for (rr = 0; rr < gRows; rr++) {           /* Eis taut */
        for (cc = 0; cc < BCOLS; cc++) {
            if (bIce[rr][cc]) bIce[rr][cc]--;
        }
    }
    UpdateOpen();
    return SEND_OK;
}

/* ---------- Sand ---------- */

/* Sand faellt: von unten nach oben, gerade oder schraeg. Schraeg nur,
 * wenn auch daneben frei ist - so rutscht nur die Oberflaeche ab und
 * das Bild sackt als Ganzes nach, statt sich zu mischen. */
static Boolean
Gravity(void)
{
    sword x, y, d, i, dir;
    byte  v;
    Boolean moved = FALSE;

    for (y = GH - 2; y >= 0; y--) {
        dir = (sword) ((Rnd() >> 3) & 1);
        for (i = 0; i < GW; i++) {
            x = dir ? i : GW - 1 - i;
            v = gGrid[y][x];
            if (!v) continue;
            if (!gGrid[y + 1][x]) {
                gGrid[y + 1][x] = v;
                gGrid[y][x] = 0;
                moved = TRUE;
                continue;
            }
            d = (Rnd() & 0x10) ? 1 : -1;
            if (x + d >= 0 && x + d < GW && !gGrid[y + 1][x + d] && !gGrid[y][x + d]) {
                gGrid[y + 1][x + d] = v;
                gGrid[y][x] = 0;
                moved = TRUE;
            } else if (x - d >= 0 && x - d < GW && !gGrid[y + 1][x - d] && !gGrid[y][x - d]) {
                gGrid[y + 1][x - d] = v;
                gGrid[y][x] = 0;
                moved = TRUE;
            }
        }
    }
    return moved;
}

/* Eimer saugt aus der untersten Reihe unter sich */
static Boolean
Suck(byte i)
{
    sword x0 = SlotX(i), c0, c1, mid, k, x, got = 0;

    sStream[i] = -1;
    if (x0 + BK_W <= 0 || x0 >= GW * GRAIN) return FALSE;
    c0 = (x0 + 2) / GRAIN;                  /* Spalten ueber dem Eimer */
    if (x0 + 2 < 0) c0 = 0;
    c1 = (x0 + BK_W - 3) / GRAIN;
    if (c1 >= GW) c1 = GW - 1;
    if (c0 > c1) return FALSE;
    mid = (c0 + c1) / 2;
    /* von der Mitte nach aussen suchen */
    for (k = 0; k <= c1 - c0 + 1 && got < SUCK_RATE; k++) {
        x = (k & 1) ? mid + (k + 1) / 2 : mid - k / 2;
        if (x < c0 || x > c1) continue;
        if (gGrid[GH - 1][x] == sColor[i]) {
            gGrid[GH - 1][x] = 0;
            gGrains--;
            sFill[i]++;
            got++;
            sStream[i] = x;
            if (sFill[i] >= sCap[i]) break;
        }
    }
    return got != 0;
}

/* Ein Schritt: Band weiter, saugen, Sand faellt */
static word
Step(void)
{
    word ev = 0;
    byte i;

    bandPos = (bandPos + BAND_SPEED) % LOOP;          /* Band laeuft nach rechts */
    for (i = 0; i < SLOTS; i++) {
        if (!sColor[i]) continue;
        if (Suck(i)) ev |= EV_POUR;
        if (sFill[i] >= sCap[i]) {
            sColor[i] = 0;
            sStream[i] = -1;
            sBusy--;
            ev |= EV_FULL;
        }
    }
    if (Gravity()) ev |= EV_GRAINS;
    if (!gGrains) {
        ev |= EV_DONE;
        return ev;
    }
    if (ev & (EV_POUR | EV_GRAINS)) {
        gIdle = 0;
    } else if (sBusy && gIdle < 0xfff0) {
        gIdle++;
    }
    /* eine ganze Runde nichts, und kein Eimer kann mehr nachkommen */
    if (gIdle >= IDLE_LIMIT && (sBusy >= SLOTS || !AnyOpen())) ev |= EV_STUCK;
    if (!sBusy && !AnyOpen()) ev |= EV_STUCK;
    return ev;
}
