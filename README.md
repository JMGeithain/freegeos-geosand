# GeoSand 1.0.3 für FreeGEOS

**Version 1.0.3 (29. Dezember 2026):** Ursache der Schraffur beim wiederholten Info-Öffnen behoben: Der GString des Info-Logos fehlte die Endemarke `GSEndString()` (die Programmsymbole hatten sie schon). Minimal-App unter ISUI 1280×1024: ohne Endemarke 8/8 Varianten mit Artefakten ab dem 2. Öffnen, mit Endemarke zweimal 5× pixelgleich sauber, Logo sichtbar und transparent. Nur diese eine Zeile im Logo plus Versionsnummer geändert, sonst unverändert. Von Johannes auf seinem System bestätigt und hochgeladen.

**Version 1.0.2 (28. Dezember 2026):** Im Info-Fenster steht jetzt zusätzlich „Programmiert mit Hilfe von KI (Muse, ChatGPT und Claude)“. Sonst unverändert gegenüber 1.0.1.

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

`fertig/geosand.geo` (35.094 Byte, normale Fassung) oder
`fertig/geosandec.geo` (40.914 Byte, Fehlerprüf-/EC-Fassung) in den
Ordner `WORLD` der FreeGEOS-Installation kopieren (nur eine der
beiden) und im GeoManager „GeoSand“ starten.

Dazu die echte Hilfe `fertig/GEOSANDH.000` (Langname „GeoSand Hilfe“,
18.888 Byte) in den Ordner `USERDATA\HELP` kopieren. Dann öffnen
**F1** und das „?“ in der Titelleiste dieselbe Hilfe
(Inhaltsverzeichnis TOC).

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

## F1-Hilfe (1.0.1, 25. Dezember 2026)

Aus `hilfe/geosand.txt` wurde die compilierte Hilfedatei
`fertig/GEOSANDH.000` („GeoSand Hilfe“, 18.888 Byte) erzeugt
(mit `tools/hilfe.py`; Inhaltsverzeichnis mit blauen Pfeilen). Sie gehört nach `USERDATA\HELP`; nur eine
Sprachfassung mit demselben Langnamen darf dort liegen.

In 1.0 löste F1 die Hilfe noch selbst per
`HelpSendHelpNotification()` mit String-Literalen aus dem
beweglichen, verwerfbaren DrawCode-Segment aus – wie GeoWeihnacht
bis 1.3, wo F1 mit installierter Hilfedatei mit KR-09 abstürzte,
während der Fragezeichen-Knopf dieselbe Hilfe sauber öffnete.
1.0.1 löst die Hilfe gar nicht mehr selbst aus: F1 geht per
`MSG_META_FUP_KBD_CHAR` an die Oberfläche, die sie über
`ATTR_GEN_HELP_FILE` (Programmobjekt) und
`ATTR_GEN_HELP_CONTEXT "TOC"` (Hauptfenster) öffnet – derselbe Weg
wie der Fragezeichen-Knopf.

Geprüft in FreeGEOS unter Basebox (800 × 600, Hilfe in
`USERDATA\HELP`, normale und EC-Fassung, beide Builds 0 Warnungen/
0 Fehler, Host-Prüfstand alle 12 Bilder lösbar): F1 öffnet die
Hilfe, darin scrollen (Steuerung/Optionen), Contents, schließen,
„?“ öffnet dieselbe Hilfe; danach Eimer aufs Band (1/5, Prozent
läuft), Pause mit P, Info „Version 1.0.1“
(`bilder/hilfe-f1.png`, farbkorrigiert). Noch nicht hochgeladen,
Retest auf dem Zielsystem steht aus.
