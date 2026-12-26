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

/* Lesehilfe: Die Oberflaeche (geosand.goc) laedt ein Level mit
 * LoadLevel, schickt per SendBucket Eimer aufs Band und ruft
 * 30-mal je Sekunde Step. Step bewegt das Band, laesst Eimer
 * saugen und Sand fallen und meldet als EV_*-Bits, was passiert
 * ist (Klang, Anzeige, Levelende). Gezeichnet wird hier nichts;
 * SlotX sagt der Oberflaeche nur, wo ein Platz gerade steht. */
#define GW          60          /* Bild: Koerner waagerecht */
#define GH          60          /* Koerner senkrecht */
#define ART         30          /* Vorlage im Level: 30 x 30, je 2 x 2 Koerner */
#define GRAIN       4           /* Punkte je Korn */

/* Das Bild ist ein Kornfeld von 60 x 60; die Levelvorlage ist
 * 30 x 30 und wird beim Laden auf 2 x 2 Koerner je Punkt
 * vergroessert. GRAIN = 4 Punkte je Korn macht das Bild
 * 240 Punkte breit. Diese Zahlen haengen an Levelformat und
 * Fenster; wer sie aendert, muss die Level neu erzeugen. */
#define BCOLS       5           /* Brett */
#define BROWS       6

/* Das Brett unten rechts hat 5 Spalten und hoechstens 6 Zeilen;
 * gRows sagt, wie viele Zeilen das geladene Level wirklich hat. */
#define SLOTS       5           /* Plaetze auf dem Band */
#define LOOP        320         /* Laenge des Bandes rundherum (Punkte) */
#define SLOT_DIST   (LOOP / SLOTS)
#define VIS_OFF     40          /* Bandstelle, die am linken Bildrand steht */
#define BK_W        32          /* Eimer auf dem Band: Breite */
#define BAND_SPEED  2           /* Punkte je Schritt */
#define SUCK_RATE   2           /* Koerner je Schritt und Eimer */
#define IDLE_LIMIT  (LOOP / BAND_SPEED + 20)   /* eine ganze Runde nichts */

/* Das Band ist ein Kreis von LOOP = 320 Punkten mit SLOTS = 5
 * Plaetzen im Abstand SLOT_DIST. bandPos ist die Lage des
 * Kreises, SlotX rechnet daraus die Bildschirmstelle eines
 * Platzes; VIS_OFF verschiebt den Nullpunkt so, dass Platz 0
 * beim Start am linken Bildrand steht. BAND_SPEED und
 * SUCK_RATE bestimmen das Tempo: 2 Punkte und bis zu 2 Koerner
 * je Schritt. IDLE_LIMIT ist eine ganze Bandrunde plus
 * Zuschlag - so lange darf nichts passieren, bevor Step das
 * Level als festgefahren meldet. Die genauen Werte sind
 * Erfahrungswerte ohne vermerkte Herleitung. */
#define NUM_COLORS  15          /* Farben 1..15, 0 = leer */

/* 15 Farben, weil die GEOS-Palette 16 Farben hat und 0 fuer
 * leer frei bleiben muss. */
/* Ereignisse eines Schritts */
#define EV_POUR     0x0001      /* irgendwo floss Sand */
#define EV_FULL     0x0002      /* ein Eimer ist voll */
#define EV_DONE     0x0004      /* Bild leer */
#define EV_STUCK    0x0008      /* nichts geht mehr */
#define EV_GRAINS   0x0010      /* Koerner haben sich bewegt */

/* EV_POUR und EV_GRAINS getrennt, weil die Oberflaeche fuer
 * fliessenden Sand und fuer rutschende Koerner verschieden
 * zeichnet/klingt; EV_STUCK ist die Festgefahren-Meldung. */
/* Ergebnis von SendBucket */
#define SEND_OK     0
#define SEND_NOWAY  1           /* Eimer hat keinen Weg nach oben */
#define SEND_FULL   2           /* Band voll */

/* ---------- Zustand ---------- */

/* SendBucket unterscheidet die Ablehnungsgruende, damit die
 * Oberflaeche dem Spieler sagen kann, ob der Eimer keinen Weg
 * hat oder nur das Band voll ist. */
byte  gGrid[GH][GW];            /* Farbe je Korn, 0 = leer */
word  gGrains;                  /* Koerner im Bild */

byte  bColor[BROWS][BCOLS];     /* Eimerfarbe (auch unter Eis), 0 = keiner */
byte  bWall[BROWS][BCOLS];      /* Mauer */
byte  bIce[BROWS][BCOLS];       /* Eis: so viele Eimer noch, 0 = kein Eis */
byte  bOpen[BROWS][BCOLS];      /* Eimer hat Weg nach oben */
word  bCap[BROWS][BCOLS];       /* Fassungsvermoegen */
byte  gRows;                    /* Zeilen im Brett */

/* Zustand in drei Gruppen: Bild (gGrid, gGrains), Brett
 * (bColor/bWall/bIce/bOpen/bCap je Feld) und Band (sColor/
 * sFill/sCap/sStream je Platz). bOpen wird von UpdateOpen
 * gepflegt und nie von Hand gesetzt. sStream merkt die Spalte,
 * aus der zuletzt Sand in diesen Eimer floss, damit die
 * Oberflaeche den Strahl malen kann; -1 heisst kein Strahl. */
word  bandPos;                  /* Lage des Bandes 0..LOOP-1 */
byte  sColor[SLOTS];            /* Eimer auf dem Platz, 0 = frei */
word  sFill[SLOTS], sCap[SLOTS];
sword sStream[SLOTS];           /* Spalte, aus der zuletzt Sand floss, -1 = keine */
byte  sBusy;                    /* belegte Plaetze */
word  gIdle;                    /* Schritte ohne Bewegung */
word  gSent;                    /* Eimer aufs Band geschickt */

/* gIdle zaehlt Schritte ohne jede Bewegung, gSent die je aufs
 * Band geschickten Eimer (Anzeige und Eis-Tauen haengen daran
 * bzw. an SendBucket). */
static word gRand = 1;

static word
/* Kleiner Zufall (LCG mit den ueblichen Konstanten 25173 und
 * 13849) nur fuer die Fallrichtung der Koerner; genommen werden
 * die hohen Bit. Kein Anspruch an Guete, nur Abwechslung, damit
 * der Sand nicht immer gleich rutscht. Startwert fest 1: Der
 * Ablauf ist damit wiederholbar, was dem Pruefstand hilft. */
Rnd(void)
{
    gRand = gRand * 25173U + 13849U;
    return gRand >> 8;
}

/* ---------- Farbe aus Buchstabe ---------- */

static const char colLetters[NUM_COLORS + 1] = " YGCPWRBOKNSDXTE";

static byte
/* colLetters bildet den Buchstaben der Levelvorlage auf die
 * Farbnummer ab; die Reihenfolge ist die des Levelformats und
 * darf nicht umsortiert werden, sonst faerben sich alle Level
 * um. Das Leerzeichen an Stelle 0 steht fuer leer. Unbekannte
 * Buchstaben geben 0 (leer) statt eines Fehlers. */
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
/* UpdateOpen ist eine Flutfaerbung vom oberen Brettrand: Erst
 * sind freie Felder der obersten Zeile erreichbar, dann waechst
 * die erreichbare Flaeche ueber freie Nachbarn, bis sich nichts
 * mehr aendert. Mauer, Eis und Eimer blockieren. Danach ist ein
 * Eimer offen, wenn er oben steht oder an ein erreichbares
 * freies Feld grenzt. Die einfache Wiederholung statt einer
 * Warteschlange reicht, weil das Brett nur 5 x 6 Felder hat. */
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
/* AnyOpen: Kann ueberhaupt noch ein Eimer nachkommen? Step
 * braucht das fuer die Festgefahren-Erkennung. */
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
/* LoadLevel liest erst das Brett (zwei Zeichen je Feld, bis zum
 * '|'), dann das Bild. Die Zeilenzahl des Bretts folgt aus der
 * Laenge vor dem Strich. Beim Bild wird jeder Vorlagenpunkt zu
 * 2 x 2 Koernern; cnt[] zaehlt dabei die Koerner je Farbe.
 * Danach wird die Kapazitaet jedes Eimers aus der Kornzahl
 * seiner Farbe geteilt durch die Zahl ihrer Eimer bestimmt, der
 * Rest geht einzeln an die ersten Eimer (seen[] zaehlt mit) -
 * so fasst die Summe aller Eimer genau das Bild, kein Korn
 * bleibt uebrig und keiner muss ueberlaufen. Zuletzt Band und
 * Zaehler zuruecksetzen und bOpen neu bestimmen. */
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
/* SlotX: Stelle des Platzes i relativ zum linken Bildrand.
 * Negativ oder groesser als die Bildbreite heisst: Der Eimer
 * ist gerade ausserhalb des sichtbaren Bandstuecks unterwegs
 * und saugt nicht (siehe Suck). */
SlotX(byte i)
{
    return (sword) ((bandPos + (word) i * SLOT_DIST) % LOOP) - VIS_OFF;
}

/* Eimer aus dem Brett aufs Band */
static byte
/* SendBucket prueft erst Weg und freien Platz, waehlt dann den
 * freien Platz, der als naechster links ins Bild kommt (kleinste
 * Reststrecke d auf dem Kreis), damit der Eimer nicht erst eine
 * fast ganze Runde leer mitfaehrt. Der Eimer verlaesst das
 * Brett (Feld wird frei), alles Eis taut um eins ab und bOpen
 * wird neu bestimmt, weil sich Wege geoeffnet haben koennen.
 * gIdle faellt auf null: Ein neuer Eimer ist Fortschritt, auch
 * wenn er noch nichts gesaugt hat. */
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
/* Gravity laeuft von unten nach oben, damit ein Korn pro Schritt
 * nur eine Zeile faellt und nicht in einem Durchlauf bis unten
 * durchrutscht. Die Spaltenrichtung wechselt zufaellig je Zeile,
 * sonst entstuende ein sichtbarer Links- oder Rechtsdrall.
 * Schraeg geht es nur, wenn Ziel und Nachbarfeld frei sind:
 * Nur die Oberflaeche rutscht ab, das Bild sackt als Ganzes
 * nach, statt sich zu mischen. Rueckgabe: hat sich etwas bewegt
 * (fuer EV_GRAINS und gIdle). */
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
/* Suck nimmt bis zu SUCK_RATE Koerner der eigenen Farbe aus der
 * untersten Bildzeile ueber dem Eimer. Gesucht wird von der
 * Mitte nach aussen (k-Wechsel links/rechts), damit der Strahl
 * moeglichst mittig ueber dem Eimer steht. Die Spalten c0..c1
 * sind der Eimerbereich abzueglich eines kleinen Rands (2 bzw.
 * 3 Punkte), damit kein Korn vom Nachbareimer genommen wird.
 * Ist der Eimer voll, hoert das Saugen sofort auf; Step raeumt
 * ihn dann ab. */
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
/* Step-Reihenfolge: Band weiter, jeder Eimer saugt, volle
 * Eimer verschwinden und geben ihren Platz frei, dann faellt
 * der Sand nach. Erst danach die Endfragen: Bild leer heisst
 * geschafft (EV_DONE, sofort zurueck). Festgefahren ist es,
 * wenn eine ganze Runde nichts floss und kein Eimer mehr
 * nachkommen kann, oder wenn gar kein Eimer auf dem Band ist
 * und keiner offen ist - dann kann der Spieler nichts mehr tun.
 * gIdle zaehlt nur, solange Eimer auf dem Band sind; ohne Eimer
 * ist Warten kein Festfahren, der Spieler waehlt in Ruhe. */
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
