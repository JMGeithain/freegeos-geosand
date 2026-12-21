# GeoSand für FreeGEOS

Ein Bild aus buntem Sand – nach dem Vorbild der iPhone-Spiele
**„Sand Loop“** und **„Cube Smash“**. Unten rechts stehen Eimer im Brett,
unter dem Bild läuft ein Band mit fünf Plätzen im Kreis. Jeder Eimer auf
dem Band saugt den Sand seiner Farbe aus der untersten Reihe des Bildes,
der Sand darüber rutscht nach. Ist das Bild leer, ist es geschafft.
Haben die fünf Eimer auf dem Band nichts mehr zu tun, ist das Band
verstopft.

![Vorschau](bilder/vorschau.png)

*(Vorschau nachgezeichnet aus der Spiellogik – kein Bildschirmfoto aus FreeGEOS.)*

## Installation

`fertig/geosand.geo` (oder `geosandec.geo`, die Fehlerprüf-Version) in den
Ordner `WORLD` der FreeGEOS-Installation kopieren und im GeoManager
„GeoSand“ starten.

## Spielregeln

* Nur **offene Eimer** (von oben zu sehen, mit Öffnung) lassen sich
  anklicken – sie haben einen freien Weg zur oberen Kante des Bretts.
  Umgedrehte Eimer kommen erst frei, wenn die Eimer davor weg sind.
* **Mauern** im Brett versperren den Weg.
* **Eis** mit Zahl taut mit jedem Eimer, der aufs Band geht, um eins ab
  und gibt dann den Eimer darunter frei.
* Alle Eimer einer Farbe fassen zusammen genau so viel Sand, wie im Bild
  von dieser Farbe liegt. Die Prozentzahl unter dem Eimer zeigt, wie voll
  er ist; bei 100 % verschwindet er und macht seinen Platz frei.
* Die Anzeige **n/5** zeigt, wie viele Plätze auf dem Band belegt sind.

## Steuerung

| Taste | Wirkung |
|---|---|
| Mausklick auf einen Eimer | aufs Band schicken |
| Pfeiltasten | Eimer im Brett wählen |
| Leertaste, Eingabe | gewählten Eimer schicken / im Kasten: weiter |
| P, Esc | Pause |
| F2, R | Bild von vorn |
| F1 | Hilfe |

## Bilder

1. Herz · 2. Sonne · 3. Haus · 4. Regenschirm · 5. Baum · 6. Pilz ·
7. Fisch · 8. Segelboot · 9. Blume · 10. Iglu · 11. Eisbecher · 12. Rakete

Erreichte Bilder werden in der GEOS.INI gemerkt (`[GeoSand] Level`) und
sind dann unter *Spiel → Bild wählen* freigeschaltet.

## Menüs

* **Datei** – Info über GeoSand (mit Logo wie bei Rechner, Metronom und GeoBounce)
* **Spiel** – Bild von vorn, Pause, Bild wählen
* **Optionen** – Ton an/aus, 16 Farben / Echtfarben (RGB); bei 16-Farben-Treibern
  wird automatisch „16 Farben“ gewählt. In Echtfarben hat jedes Sandkorn
  eine leicht eigene Tönung.

## Aufbau

| Datei | Inhalt |
|---|---|
| `GeoSand/geosand.goc` | Oberfläche, Zeichnen, Ablauf, Klänge |
| `GeoSand/slogic.h` | Spiellogik in reinem C (Sand, Band, Brett, Eis) |
| `GeoSand/slevels.goh` | Bilder und Bretter – erzeugt aus `tools/levels.txt` |
| `GeoSand/sicon.goh` | Programmsymbol – erzeugt mit `tools/make_icon.py` |
| `GeoSand/slogo.goh` | Logo im Info-Fenster |
| `test/solve.c` | Prüfstand: spielt jedes Bild mit der echten Spiellogik durch |

Das Bild hat 60 × 60 Sandkörner zu je 4 × 4 Punkten; die Vorlage in
`levels.txt` ist 30 × 30, jeder Buchstabe wird zu 2 × 2 Körnern. Ein
Schritt dauert 1/30 s. Gezeichnet werden pro Schritt nur die Körner, die
sich geändert haben, und das Band. Band, Brettfelder und Zähler werden
erst unsichtbar in eine Bitmap gemalt und dann in einem Stück kopiert –
so flackert nichts (Bitmap-Format passend zur Anzeige: 4, 8 oder 24 Bit,
in einer temporären VM-Datei im Papierkorb).

### Eigene Bilder

`tools/levels.txt` bearbeiten (Erklärung oben in der Datei), dann

```
python3 tools/make_levels.py
make -C test test
```

Neue Bretter zu neuen Bildern legt `tools/make_boards.py` an (es probiert
Bretter aus, bis der Prüfstand das Bild schafft); die Bilder selbst
stammen aus `tools/draw_art.py`.

### Bauen

Wie Rechner, Metronom und GeoBounce mit dem FreeGEOS-SDK und Open Watcom –
siehe `.github/workflows/bauen.yml`. Die Bilder liegen in den Ressourcen
`LevelData` und `LevelData2`, alle Texte in `StringsUI` – im ResEdit
übersetzbar.

Kennung `GSND`, Hersteller-ID 16506.

---
2026 © by Möllerjaner – Johannes Möller, Syhra · Apache-2.0
