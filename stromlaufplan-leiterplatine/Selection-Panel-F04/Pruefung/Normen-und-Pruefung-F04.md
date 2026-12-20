# Selection Panel · Prüfung der Zeichnungsausgabe F04

**Wie wurde die Umstellung auf 330 Ω geprüft?**  
Verglichen wurden die von KiCad 10.0.8 exportierten Netzlisten aus F03 und F04, die Leiterplattendaten, die Kontaktlisten und ein neuer Fertigungsexport. Der Vergleich erfasst das Zehnermodul mit den beiden Bestückungsvarianten M1 und M2 sowie das Kabel K1.

**Ergebnis vom 20.12.2026**  
Nur R1 bis R10 ändern ihren Wert von 3 kΩ auf 330 Ω. Die elektrische Zuordnung der Anschlüsse bleibt erhalten. Der Aufdruck auf der Vorderseite zeigt den neuen Wert und den Index F04. Die Pläne haben den Status Entwurf. Die Prüfung nutzt Projektdateien, öffentlich zugängliche Norminformationen, Zeichnungsvorlagen und Datenblätter. Ein vollständiger Abgleich mit sämtlichen Normvolltexten, eine Abnahme und Messungen am aufgebauten Gerät stehen aus.

## Umsetzung und Grenzen

| Regelwerk | Umsetzung in F04 | Umfang des Nachweises |
|---|---|---|
| [DIN EN 61082-1](https://www.dinmedia.de/de/norm/din-en-61082-1/235350315) | Blatt 1 trennt Schnittstellen, zehn LED-Zweige und zehn Tasterzweige. Blatt 2 zeigt eine Linie je Ader, Endpunkte, Signalrichtungen und Verweise. | Elektrische Netzliste und grafischer Kabelplan getrennt geprüft. |
| [IEC 60617](https://webstore.iec.ch/en/publication/2723) | Rechteckwiderstände, Kondensatoren mit zwei Platten, Diodenzeichen mit Lichtpfeilen, Taster als Schließer, Funktionsblöcke mit Pinbezeichnungen. | KiCad-Projektsymbole in Anlehnung an die grafischen Konventionen. Kein Einzelabgleich aller Zeichen mit dem vollständigen IEC-Datenbankbestand. Rauten und Kreuze kennzeichnen KiCad-Prüffunktionen. |
| [DIN EN IEC 81346-1](https://www.dinmedia.de/de/norm/din-en-iec-81346-1/371543012) und [Teil 2](https://www.dinmedia.de/de/norm/din-en-iec-81346-2/320735342) | Produktaspekt, Gliederung nach Hauptaufgabe, lokale BMK und vollständige Kennzeichen je Modul. Die Module sind als Verarbeitungseinheiten K101 und K102 eingeordnet. | Die Auswahl der Objektklassen und Nummern ist projektspezifisch. Eindeutigkeit aller 55 lokalen Kennzeichen geprüft. |
| [DIN EN 61666](https://www.dinmedia.de/de/norm/din-en-61666/361067211) | Kontaktbezeichnung mit Doppelpunkt, z. B. `-K101-X4:4`. Die Pin-Nummer folgt dem Bauteil. | Alle 192 Anschlüsse sind im neuen Verzeichnis enthalten. Das Steckbild zeigt Stifte von oben. Beim Blick in die Gegenbuchse die Ansicht beachten. |
| [DIN EN ISO 7200](https://www.dinmedia.de/de/norm/din-en-iso-7200/69093619) und [DIN EN ISO 5457](https://www.dinmedia.de/de/norm/din-en-iso-5457/278410251) | 180 mm breites Schriftfeld unten rechts, Dokumentkennung, Titel, Eigentümer laut Projekt, Bearbeitung, Datum, Index, Freigabefeld, Format und Seite. Rahmen mit Zentrier- und Schnittmarken. A3 mit 8 × 6, A4 mit 6 × 4 Suchfeldern. | Seitenformat und Darstellung der exportierten Zeichnungen kontrolliert. Freigabefeld offen. |
| [DIN EN ISO 129-1](https://www.dinmedia.de/de/norm/din-en-iso-129-1/333197796) | Nennmaße in Millimetern, X ab linker und Y ab oberer Kante, getrennte Maßlinien für LED- und Tasterreihe. Bohrbild, Achsteilung und 100-mm-Kontrollmaß. | Abgleich mit Platzierung und Bohrungen. Das Montageblatt enthält keine neu festgelegten Fertigungstoleranzen. |
| [IPC-2221C](https://www.dinmedia.de/de/norm/ipc-2221c/377902590) und [IPC-2222B](https://www.dinmedia.de/de/norm/ipc-2222b/332157026) | Zweilagige starre Platine. Projektregeln, Leiterbahnen, Vias, Bohrungen und Fertigungsexport geprüft. | Projektgrenzwerte sind keine nachgewiesenen IPC-Mindestwerte. Für eine vollständige Beurteilung fehlen u. a. vereinbarte Leistungs- und Fertigungsklasse, Fertigungstoleranzen sowie der thermische Lastnachweis. |
| [ISO 11898-1](https://www.iso.org/standard/86384.html) und [ISO 11898-2](https://www.iso.org/standard/90697.html) | Entfällt. U1 bis U4 bilden eine getaktete Schieberegisterkette mit 3,3-V-Logik. | Keine CAN-Schnittstelle, kein CAN-Transceiver, keine CAN-Busleitungen. |
| [DIN 72552-2](https://www.dinmedia.de/de/norm/din-72552-2/205509508) | Entfällt. Das Modul erhält seine Versorgung über den XIAO auf M1. | Keine definierten Fahrzeugklemmen. GND bleibt die lokale Signalmasse. |

## Elektrische Prüfung und Kabel

| Prüfung | Ergebnis |
|---|---|
| [Elektrische Regelprüfung (ERC)](F04-ERC.rpt) | 0 Fehler und 0 Warnungen. Die SPICE-Modellprüfung ist wie in F02 ausgenommen. |
| [Layoutregelprüfung (DRC)](F04-DRC.rpt) | Kupferflächen neu gefüllt, alle Leiterbahnfehler und Schaltplanübereinstimmung geprüft. 0 Verstöße, 0 offene Verbindungen und 0 Abweichungen zwischen Bauteilen und Footprints. |
| Schaltplanvergleich | Von 55 Positionen erhalten zehn den neuen Widerstandswert, die Herstellerbezeichnung MF0207FTE52-330R und die passende Reichelt-Zuordnung. Die übrigen 45 Werte und alle Footprints bleiben gleich. Alle 58 KiCad-Netze mit 192 logischen Pins stimmen einschließlich Namen, Funktion und elektrischem Typ überein. |
| Bestückung | M1 nutzt 53 und M2 nutzt 50 der 55 Positionen, jeweils ohne aufgesteckten XIAO und Kabel. H1 bis H4 sind mechanische Bohrungen. |
| Kanalprüfung | Für 001 bis 020 die zugehörigen Pins von U1/U2 über R1–R10 bis D1–D10 und von SW1–SW10 über die Eingänge U3/U4 mit R11–R20 abgeglichen. |
| [Kabelplan](../Listen/Verbindungen-K1-F04.csv) | Alle zehn Endpunktpaare anhand der Netzliste und der sichtbaren PDF-Beschriftung geprüft. Position der Pins 1–10 aus den Padkoordinaten beider Stecker abgeglichen. |
| Leiterplatte | 59 Footprints einschließlich vier Befestigungspositionen, 330 Leiterbahnsegmente, 17 Vias und zwei Masseflächen bleiben geometrisch unverändert. Neben der LED-Reihe steht an beiden Enden 330R. Die Platinenversion trägt den Index F04. |
| [Gerbervergleich](Gerbervergleich-F04.csv) | Nach Angleichung von Erstellzeit und Revisionsangabe sind acht der neun Dateien bytegleich. Nur der Bestückungsdruck auf der Vorderseite enthält andere Zeichen. Betroffen sind die Revisionsangabe und die zwei Wertangaben. |
| [Reichelt-Import](../Listen/Reichelt-20-Kanaele-F04.csv) | Alle elf Mengen entsprechen der Summe der Bestückungslisten für M1 und M2 einschließlich Kabel. Zehn Vorwiderstände je Platine ergeben 20 × [METALL 330](https://www.reichelt.de/de/de/shop/produkt/widerstand_metallschicht_330_ohm_0207_0_6_w_1_-11733). Bei den 10-kΩ-Widerständen ergeben zwölf auf M1 und elf auf M2 insgesamt 23 Stück. |

Blatt 2 ist eine grafische Verdrahtungszeichnung. Die elektrische Regelprüfung erfasst das Schaltungsmodell auf Blatt 1. Der separate Vergleich der Endpunkte ist nötig, weil eine grafische Linie auf Blatt 2 keine elektrische Verbindung in KiCad erzeugt.

### Zwei verschiedene Netznamen auf einer Ader

| Ader | Quelle | Ziel |
|---|---|---|
| 4 | M1, U2:9 über LED_NEXT und -K101-X4:4 | M2, -K102-X3:4 über LED_MOSI an U1:14 |
| 7 | M2, U3:3 über BTN_MISO und -K102-X3:7 | M1, -K101-X4:7 über BTN_NEXT an U4:11 |

Das Kabel ist gerade 1:1 belegt. Ein führender Schrägstrich in den exportierten Netznamen bezeichnet den KiCad-Blattpfad. Die aktive Polarität ergibt sich aus der Funktion des Eingangs. LED_OE gibt die Ausgänge bei LOW frei. BTN_PS lädt bei HIGH die parallelen Tasterzustände. Als Funktionsreferenz dienen die Datenblätter von Texas Instruments für [SN74HC595](https://www.ti.com/lit/ds/symlink/sn74hc595.pdf) und [CD4021B](https://www.ti.com/lit/ds/symlink/cd4021b.pdf).

## Mechanische Prüfung

Die Fräskontur reicht im KiCad-Koordinatensystem von (55, 52) bis (237, 137) mm. Das A4-Blatt verwendet als Ursprung die obere linke Platinenecke. Die Mittelpunkte der LEDs und Taster ergeben sich aus den jeweiligen Padkoordinaten einschließlich Bauteildrehung.

| Merkmal | Nennwert oder Befund |
|---|---|
| Kontur und Dicke | 182 × 85 mm bei 1,60 mm Dicke |
| H1 bis H4 | 4 × Ø 3,20 mm ohne Durchkontaktierung. Mittelpunkte in X bei 5 und 177 mm, in Y bei 5 und 80 mm |
| Achsen der Kanäle | X = 14,50 mm + (Kanal im Modul − 1) × 17 mm. Letzte Achse bei 167,50 mm |
| Achsen der beiden Reihen | LEDs bei Y = 48,25 mm und Taster bei Y = 72,00 mm. Abstand 23,75 mm |
| XIAO | Abstand der beiden Buchsenreihen 15,24 mm |
| [Bohrbericht](F04-Bohrungen.rpt) | 212 metallisierte Bauteilbohrungen, 17 Vias und 4 unbeschichtete Befestigungsbohrungen. Die Taster haben je vier physische Pads für zwei logische Kontakte. |
| Leiterbahnen | 271 Segmente mit 0,30 mm und 59 Segmente mit 0,50 mm Breite |
| Durchkontaktierungen | Ø 0,80 mm bei Bohrung Ø 0,40 mm. Geometrischer Restring vor Fertigungstoleranzen (0,80 − 0,40) / 2 = 0,20 mm |
| Projektregeln | Leiterbahnbreite mindestens 0,25 mm, Kupferabstand 0,20 mm, Kupfer zur Platinenkante 0,50 mm, Loch zu Loch 0,45 mm. Einstellungen aus F02 übernommen. |

## Was vor der Freigabe offen bleibt

1. Die blaue LED L-7104MBDK mit dem neuen Vorwiderstand 330 Ω bei 3,3 V und 50 % Pulsweitenmodulation am Muster beurteilen. Den mittleren Strom aus der mittleren Spannung am Widerstand ermitteln und zusammen mit der Helligkeitsbewertung im [Prüfblatt](../Pruefblatt-20-Kanaele-F04.pdf) festhalten.
2. K1 am losen Kabel prüfen. Takt und Daten mit der tatsächlichen Kabellänge sowie die Versorgung an beiden Modulen unter Last messen.
3. Steckrichtung, Freiraum, Widerstandsbiegung und mechanische Toleranzen am Muster prüfen. Für eine Fertigungsfreigabe Aufbau und Prozessgrenzen mit dem Hersteller vereinbaren.
4. Eine geforderte formale Konformitätsprüfung anhand der vollständigen, vereinbarten Normausgaben und der Einsatzbedingungen abschließen.
