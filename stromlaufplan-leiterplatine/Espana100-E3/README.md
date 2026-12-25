# España 100 · Bedienfeld und Spanienkarte

**Hardware E3 · CAD-Stand D1 · Dokumentation vom 25.12.2026 · KiCad 10.0.8**

Die vierlagige Platine steuert 100 Paare aus Kontroll-LED und externer Stadt-LED. Für das Bedienfeld liegt ein gerouteter Entwurf vor. Die Karte wird über J11 bis J20 und die gemeinsame Rückleitung J3.3 verdrahtet.

## Fertigungsstatus

Für fünf unbestückte Platinen zur Selbstbestückung ist [E3.zip](06-Fertigung/E3.zip) der aktuelle Upload. Das [Prüfprotokoll](06-Fertigung/README.md) enthält Lagenfolge, Bohrdaten, lokale Warnungen und offene Punkte. Die kostenlose, unverbindliche Vorprüfung bei JLCPCB ist angefragt. Herstellerbericht und Freigabe stehen aus. Es wurde keine Bestellung ausgelöst.

## Projekt öffnen

Das gesamte Archiv entpacken und **Espana100.kicad_pro** öffnen. Hauptblatt, 14 Unterblätter, Bibliothekstabellen und A3-Zeichnungsrahmen zusammen im Projektordner belassen. Im Platineneditor enthält die Benutzerlage für Zeichnungen acht bearbeitbare Bemaßungen. Die mechanischen PDFs ergänzen die Maße und Bohrbilder für den Ausdruck.

**Prüfstatus** · KiCad meldet 0 ERC-Fehler, 0 ERC-Warnungen, 0 DRC-Verstöße, 0 unverbundene Pads und 0 Abweichungen zwischen Platine und Schaltplan. 41 absichtlich freie Pins sind gekennzeichnet. Die Rohberichte nennen die geprüften bzw. ausgelassenen Regelarten. Alle 100 Kanäle stimmen mit den Verdrahtungsregeln überein.

**Vor einer Bestellung** · Für 141 Lötpositionen fehlen konkrete Typnummern. C40 ist mit 470 µF und unterschiedlichen Spannungsangaben (10 V bzw. 25 V) dokumentiert. Bauform und Typ abgleichen. Für F1 sind Halter und Einsatz getrennt zu prüfen. Auslegung der Sicherung, Fertigerprüfung, Firmware auf dem XIAO und Lastversuch am Muster stehen aus. Die Normenübersicht dokumentiert die angewandten Entwurfsregeln und ihre Grenzen. Es liegt keine Fertigungsfreigabe vor.

## Unterlagen finden

| Ablage | Inhalt |
|---|---|
| [Prüfbericht](Espana100-E3-Pruefbericht.pdf) | Prüfstatus, offene Punkte, Inbetriebnahme ab Seite 5, Normen, Datenblattlinks, Messprotokoll und 100 Signalwege |
| [01-Schaltplan](01-Schaltplan) | A3-PDF und 15 SVG. Blatt 01 enthält Versorgung und Steuerung, 02–14 die Kanäle 001–100 und 15 die Kartenstecker. Der ergänzende Anschlussplan und das Funktionsbild stammen aus dem E3-Archiv. |
| [02-Layout](02-Layout) | A3-PDF mit Bestückungsdruck, Referenzplänen beider Seiten und vier Kupferlagen. Die SVG-Dateien zeigen die CAD-Lagen und zwei kombinierte Außenansichten. |
| [03-Mechanik](03-Mechanik) | Bemaßte Gesamtansichten in A3 und überlappende A4-Blätter, jeweils 1:1 |
| [04-Verzeichnisse](04-Verzeichnisse) | Stücklisten, 117 Steckkontakte, 1 865 logische Pins, Kanalzuordnung, Padkoordinaten, [Normen und Datenblätter](04-Verzeichnisse/Quellen.md) |
| [05-Pruefung](05-Pruefung) | KiCad-Protokolle, XML-Netzliste, Positions- und Geometrievergleich, E3-Randabstände und Testausgaben |
| [06-Fertigung](06-Fertigung) | E3.zip für JLCPCB und ursprünglicher D1-Export zum Vergleich. Stückliste (BOM) und Positionsliste (CPL) liegen separat. |
| [Software](Software) | XIAO-Sketch, Zuordnung der Städte und Gruppengenerator aus E3 |
| [Test](Test) | Elektrischer Sollvergleich und Simulation der Bedienlogik auf dem Rechner |

Die Tabellen in 04-Verzeichnisse verwenden UTF-8 und Semikolon als Trennzeichen. ID, Kennzeichen und Pinbezeichnungen als Text importieren, damit führende Nullen und Zeichenfolgen wie `-J11:1` erhalten bleiben.

## Maßhaltig drucken

Die Platine misst 250 × 250 mm. Ein einzelnes A4-Blatt hat nur 210 mm Papierbreite an der kurzen Seite. Im A4-Satz bilden Seite 1 und 2 die Oberseite, Seite 3 und 4 die Unterseite. Im Druckdialog Querformat, **100 % / Tatsächliche Größe** und keine weitere Kachelung wählen. Die Kontrollstrecke muss 50 mm messen. Die Passkreuze bei Y = 125 mm mit 30 mm Überlappung zur Deckung bringen. Die Unterseite zeigt die Ansicht von hinten mit USB oben. Kein zweites Mal spiegeln. Auf A3 passt jede Seite ungeteilt.

## Prüfungen wiederholen

Für die CAD-Prüfung werden KiCad 10 mit kicad-cli und Python 3 benötigt. Die separate Hostsimulation benötigt einen C++17-Compiler. Im entpackten Projektordner unter macOS oder Linux ausführen.

```sh
sh Test/pruefen.sh
sh Test/test.sh
```

Der erste Aufruf erzeugt eine frische Netzliste, prüft die elektrischen Regeln (ERC), die Kanalzuordnung, die Layoutregeln (DRC) und den Abgleich von Schaltplan und Platine. Die mitgelieferten Prüfprotokolle bleiben erhalten. Die Hostsimulation prüft die Bedienlogik mit nachgebildeten Eingängen und Ausgängen. Für einen reinen Sollvergleich des gelieferten XML-Exports genügt `python3 Test/kanaltest.py`. Die Datei `SHA256SUMS.txt` enthält die Prüfsummen des Auslieferungsstands.

## Bedienung

Beim Einschalten ist die Auswahl leer. Die gemeinsame Helligkeit steht auf 10 %. Die Tasten wirken beim Loslassen. Die Zeit bezieht sich auf den entprellten Tastendruck.

| Tastendauer | Funktion |
|---|---|
| unter 0,8 s | Nur das gedrückte Städtepaar umschalten. Alle anderen Zustände bleiben erhalten. |
| 0,8 bis unter 2,5 s | Die zugehörige Region vollständig einschalten. Ist sie bereits vollständig an, geht sie aus. Andere Regionen bleiben unverändert. |
| ab 2,5 s | Alle 100 Paare einschalten. Sind alle an, gehen alle aus. |

Serieller Monitor über USB, 115200 Baud, Zeilenende LF oder CR+LF. Einen Befehl pro Zeile in Großbuchstaben senden. Die Antwort lautet `OK` oder `FEHLER`.

| Befehl | Ergebnis |
|---|---|
| `STADT 17` | Nur Stadt 017 leuchtet. |
| `PLUS 17` | Stadt 017 zusätzlich ein- oder wieder ausschalten. |
| `REGION 1` | Nur Gruppe 1 auswählen. |
| `GRUPPE 2` | Gruppe 2 gemeinsam umschalten. Die übrigen Gruppen behalten ihren Zustand. |
| `ALLE` / `AUS` | Alle auswählen / Auswahl löschen. |
| `PWM 25` | Gemeinsame Einschaltdauer auf 25 % einstellen. Werte von 0 bis 100 sind zulässig. |

Mit der mitgelieferten Zuordnung ergibt die Folge `REGION 1`, `GRUPPE 2`, `PLUS 25` insgesamt 21 ausgewählte Städte. `PWM 0` blendet die Auswahl aus, ohne sie zu löschen. `PWM 100` gibt sie vollständig frei. Bei 500 Hz dauert eine Periode 2 ms. 25 % entsprechen ungefähr 0,5 ms Licht pro Periode. Unterschiedliche Helligkeiten je Region oder getrennte Helligkeiten für Bedienfeld und Karte sind in dieser Ausführung nicht vorgesehen.

## Städte und Regionen eintragen

1. In `Software/Staedte.csv` die Felder Stadt, Region und Gruppe bearbeiten. CSV mit Semikolon als Trennzeichen in UTF-8 speichern. ID und die elektrischen Spalten beibehalten. Den unveränderten Stand für die Zuordnung der Stecker aufbewahren.
2. Dieselbe Gruppennummer für alle Städte einer Region verwenden, auch über beliebig viele Stecker hinweg. Zulässig sind 1 bis 100, außerdem 0 für keine Region. Jede Stadt gehört höchstens einer Gruppe an. Der Name ist zur Dokumentation. Die Nummer steuert die Funktion.
3. Im Verzeichnis dieser README mit Python 3 den Befehl `python3 Software/gruppen.py` ausführen. Er erzeugt `Software/EspanaPWM/Gruppen.h`.
4. `Software/EspanaPWM/EspanaPWM.ino` in Arduino IDE für XIAO ESP32S3 mit USB CDC beim Start kompilieren und auf das Testgerät übertragen. Bei einem bereits programmierten Gerät wird dadurch die bisherige Anwendung ersetzt.

Die zehn vorbelegten Gruppen entsprechen den Tasterreihen 001–010 bis 091–100. Die tatsächlichen Städte und Regionen der Spanienkarte bleiben frei. Die Software lädt die CSV nicht zur Laufzeit.

## Lokale Bibliotheken

Die Schaltzeichen liegen in Espana.kicad_sym. Die mitgelieferten Footprints in EspanaE3.pretty basieren auf den [KiCad-Footprints](https://gitlab.com/kicad/libraries/kicad-footprints) der KiCad-Bibliotheksautoren. Die Strichbreiten des Bestückungsdrucks wurden für E3 auf mindestens 0,15 mm angepasst. Die Geometrie der Pads blieb erhalten. [KiCad-Bibliothekslizenz](https://www.kicad.org/libraries/license/) · [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) mit KiCad-Ausnahme für elektronische Entwürfe. Für optionale 3D-Modelle sind die KiCad-3D-Bibliotheken erforderlich.
