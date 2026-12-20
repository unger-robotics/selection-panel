# Selection Panel F04 · 20 Kanäle

**Welcher Plan gilt für M1 und M2?** Beide Platinen nutzen das Zehnermodul der Hardware 1.5-M. Blatt 1 zeigt die Schaltung aller möglichen Bestückungsplätze einer Platine. Blatt 2 legt fest, welche Plätze auf M1 und M2 bestückt werden und wie das zehnadrige Kabel K1 die Module verbindet.

**Zeichnungsstand 20.12.2026 · Entwurf · KiCad 10.0.8**  
F04 basiert auf dem Stromlaufplan F03. **R1 bis R10 tragen je 330 Ω** statt 3 kΩ. Die beiden Platinen benötigen insgesamt 20 LED-Vorwiderstände. R11 bis R23 behalten 10 kΩ, davon werden 23 Stück bestückt. Die beiden Aufdrucke `330R` neben der LED-Reihe und der Index F04 kennzeichnen die neue Ausgabe. Die Änderungen betreffen keine Kupferbahnen, Bohrungen oder Steckverbindungen.

## Zeichnungen öffnen

| Zweck | Datei |
|---|---|
| Stromlaufplan und Verbindungsplan auf zwei A3-Blättern | [SP-02-EL · PDF](Zeichnungen/Selection-Panel-Stromlauf-und-Verbindungsplan-A3-F04.pdf) |
| Leiterplattenmaße auf A4, Druck in tatsächlicher Größe | [SP-02-ME · PDF im Maßstab 1:1](Zeichnungen/Selection-Panel-Massblatt-A4-F04.pdf) |
| Beide Pläne und die Leiterplatte bearbeiten | [KiCad-Projekt](02-Modul/SP10-Modul.kicad_pro) |
| Einzelblätter als Vektorgrafik | [Stromlaufplan](Zeichnungen/SP10-Modul.svg) und [Verbindungsplan](Zeichnungen/SP10-K1.svg) |
| Ergebnisse, Grenzen und Normen | [Prüfbericht F04](Pruefung/Normen-und-Pruefung-F04.md) |

Das gesamte Archiv entpacken. In KiCad den Schaltplan über das Projekt öffnen. Das Blattfeld unten auf Blatt 1 führt zum Verbindungsplan. Blatt 2 ist eine grafische Kabelzeichnung außerhalb der elektrischen Netzliste. Beim Ändern der Steckerbelegung auch die Kabelzeichnung und deren Listen anpassen.

Die Lesezeichen im A3-PDF führen zu Bauteilen und Suchfeldern. Die Bereiche über J3 und J4 verlinken auf das Kabelblatt. Von dort führen die Steckerüberschriften zurück zum jeweiligen Kontaktfeld. Beim Maßblatt die automatische Seitenanpassung ausschalten und die 100-mm-Strecke mit einem Lineal kontrollieren.

## Welches Bauteil ist gemeint?

Die fett gesetzten Kennzeichen beginnen mit einem Minuszeichen für den Produktaspekt. Die kürzeren KiCad-Referenzen stehen auch auf der Platine. Bei R und C decken sich Buchstabe und Nummer. J4 ist im Stromlaufplan als `-X4` bezeichnet. `-K101-X4:7` bedeutet M1, Steckverbinder J4, Kontakt 7.

| Aufdruck oder Projektname | Kennzeichen | Bedeutung |
|---|---|---|
| M1, M2 | -K101, -K102 | Signalverarbeitende Module am Kettenanfang und Kettenende |
| J1, J2 | -X1, -X2 | Buchsen für den XIAO ESP32-S3 |
| J3, J4 | -X3, -X4 | Eingang vom vorigen Modul und Ausgang zum folgenden Modul |
| U1 bis U4 | -K11 bis -K14 | Schieberegister für LED-Ausgabe und Tasterabfrage |
| D1 bis D10 | -P1 bis -P10 | Blaue Anzeige-LEDs |
| SW1 bis SW10 | -S1 bis -S10 | Taster, im Ruhezustand offen |
| R1 bis R23, C1 bis C4 | -R1 bis -R23, -C1 bis -C4 | Widerstände und Kondensatoren |
| Kabel K1 | -W1 | Zehnadrige Verbindung aus zwei Buchsen und Flachbandkabel |

Die Nummern und die Klassifizierung der beiden Module sind Projektentscheidungen. Die Bestelllisten und der Bestückungsdruck behalten ihre bisherigen Referenzen. Das Feld `BMK` enthält das lokale Betriebsmittelkennzeichen. Nach einer Neunummerierung in KiCad die Zuordnung im Feld und in den Tabellen prüfen.

## Anschlüsse und Bestückung

| Verzeichnis | Inhalt |
|---|---|
| [Betriebsmittel](Listen/Betriebsmittel-F04.csv) | 55 Positionen, Blattfeld, beide Modulkennzeichen, Bestückungsstatus |
| [Anschlüsse](Listen/Anschluesse-F04.csv) | 192 logische Anschlüsse mit Pin, Netz, Gegenstellen und Kennzeichen je Modul |
| [Kabel K1](Listen/Verbindungen-K1-F04.csv) | Zehn Adern zwischen M1 und M2 mit beiden Netznamen und Suchfeld |
| [Kanaltabelle](Listen/Kanaele-001-100.csv) | Für diesen Aufbau gelten die ersten 20 Einträge |
| [Bestückung M1](Listen/Bestueckung-Start.csv) und [Bestückung M2](Listen/Bestueckung-Ende.csv) | Montage nach Platinenaufdruck |
| [Stückliste](Listen/02-Modul-Stueckliste-F04.csv) und [Reichelt-Import](Listen/Reichelt-20-Kanaele-F04.csv) | Beide Platinen und K1, 11 Bestellpositionen mit 20 × METALL 330 |

**Beispiel für die Fehlersuche an Ader 7**  
M2 gibt Tasterdaten an U3, Pin 3 aus. Das Signal erreicht auf M2 über BTN_MISO den Kontakt J3:7. K1 verbindet diesen mit J4:7 auf M1. Hier trägt das Netz den Namen BTN_NEXT und führt zu U4, Pin 11. Die Messpunkte stehen auf Blatt 1 in den Feldern C1 und C2. Die Verbindung liegt auf Blatt 2 in C3.

## Aufbau und Prüfumfang

Auf M1 die Positionen J3 und R23 frei lassen. Auf M2 bleiben der XIAO, J1, J2, J4, R21 und R22 frei. Nur M1 speist die Kette. Für K1 die rote Ader auf beiden Seiten an Kontakt 1 legen. Das lose Kabel vor dem Einbau auf 1:1-Durchgang und auf Kurzschlüsse zwischen den Adern prüfen. Nur spannungsfrei stecken. Die älteren 14-poligen Kabel aus D01 und F01 sind inkompatibel.

Die blaue LED L-7104MBDK wird über 330 Ω angesteuert. Für eine Strommessung die mittlere Spannung direkt über dem betreffenden Vorwiderstand bestimmen. Bei 330 mV ergibt sich rechnerisch ein mittlerer Strom von 1,00 mA. Dies ist ein Rechenbeispiel. Die Helligkeit bei 3,3 V und 50 % Pulsweitenmodulation sowie das Zeitverhalten der Kette sind noch am Muster zu prüfen. Es liegt keine Fertigungsfreigabe vor.

Die [Steckerprüfung](02-Modul-Steckerpruefung-F04.pdf) und das [Prüfblatt am Tisch](Pruefblatt-20-Kanaele-F04.pdf) berücksichtigen 330 Ω. Die [Datenblätter](Listen/Datenblaetter.md) verlinken auf die Bezugsquellen. Das [Modell des Steckereinbauraums](Zeichnungen/02-Modul-Stecker-Einbauraum-F02.step) aus F02 gilt bei identischer Steckerposition weiterhin. Die [Software](Software/README.md) behält die bisherigen Einstellungen. Die Unterlagen in [Referenz-Lochraster-1.4](Referenz-Lochraster-1.4/) zeigen einen älteren Prototyp.

## Bestellung für 20 Kanäle

Für den Reichelt-Import die zweispaltige Datei `Reichelt-20-Kanaele-F04.csv` mit Artikelnummer und Menge verwenden. Der Artikel [METALL 330](https://www.reichelt.de/de/de/shop/produkt/widerstand_metallschicht_330_ohm_0207_0_6_w_1_-11733) von Yageo hat die Herstellerbezeichnung MF0207FTE52-330R, Bauform 0207, Toleranz ±1 % und Nennleistung 0,6 W. Bei 20 Stück zu 0,035 € beträgt der Positionspreis 0,70 € nach der am 20.12.2026 abgerufenen Preisstaffel. Die übrigen Preise stammen aus der Vorlage. Der XIAO gilt laut Ausgangsliste als vorhanden und ist vom Einkauf ausgenommen.

## Export aus KiCad 10

Das [Gerber-Archiv F04](Fertigung/02-Modul-JLCPCB-Gerber-F04.zip) enthält ein Platinenmotiv für beide Rollen. Ein kompletter Aufbau erfordert zwei Exemplare. Zum Prüfen und erneuten Export im entpackten Hauptordner ausführen.

```bash
python3 export_f04.py
```

Der Befehl erzeugt einen neuen Ordner mit Zeitstempel. Er prüft elektrische Regeln und Layout einschließlich Schaltplanabgleich und exportiert Zeichnungen, Netzliste, Bohrdaten und Gerber-Dateien. Die mitgelieferten PDFs haben zusätzliche Navigationsziele. Das Skript erzeugt die KiCad-Standardnavigation. Die CSV-Verzeichnisse und Prüfberichte im Projekt sind Momentaufnahmen und werden vom Skript nicht überschrieben.

## Herkunft und Lizenzhinweise

Ausgangsmaterial ist Selection Panel F03 auf Basis der Hardware 1.5-M aus F02. Die Rahmen nutzen die deutschen KiCad-Vorlagen A3 und A4 für ISO 5457 und ISO 7200 mit projektspezifischem Schriftfeld. Die lokalen Symbole wurden für die Darstellung angepasst. Für übernommene und angepasste KiCad-Bibliothekselemente gelten die [KiCad-Lizenzhinweise](https://www.kicad.org/libraries/license/) einschließlich [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) mit KiCad-Ausnahme. Die Rechte der jeweiligen Urheber bleiben unberührt.
