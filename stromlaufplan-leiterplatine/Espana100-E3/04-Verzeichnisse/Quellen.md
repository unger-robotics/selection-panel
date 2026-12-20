# España 100 E3 · Technische Quellen

## Normenbezug

Die Einordnung beruht auf den verlinkten Katalogangaben und den CAD-Prüfungen. Eine Prüfung aller Normabschnitte und eine formelle Konformitätsbewertung sind nicht erfolgt.

- [DIN EN 61082-1 · 2015-10](https://www.dinmedia.de/de/norm/din-en-61082-1/235350315) – Stromlaufplan, Netzbezeichnungen, Querverweise und Verzeichnis der 100 Signalwege.
- [IEC 60617 · Datenbank](https://webstore.iec.ch/en/publication/2723) – Schaltzeichen für Widerstand, LED, Kontakte und Sicherung. ICs sind projektspezifische Funktionsblöcke.
- [DIN EN IEC 81346-1 · 2024-07](https://www.dinmedia.de/de/norm/din-en-iec-81346-1/371543012) – Bestehende KiCad-Referenzen bleiben erhalten. Die Liste ergänzt die Produktsicht. Kein vollständiger Klassenschlüssel.
- [DIN EN 61666 · 2023-04](https://www.dinmedia.de/de/norm/din-en-61666/361067211) – Anschlussverzeichnis mit eindeutigem Pin je Betriebsmittel. J11.1 entspricht in der Liste −J11:1.
- [DIN EN ISO 7200 · 2004-05](https://www.dinmedia.de/de/norm/din-en-iso-7200/69093619) – Schriftfelder mit Projekt, Benennung, Dokumentnummer, Revision, Datum, Blatt und Status.
- [DIN EN ISO 5457 · 2017-10](https://www.dinmedia.de/de/norm/din-en-iso-5457/278410251) – Zeichnungsrahmen und Suchraster. Die A4-Teilblätter sind für einen überlappenden Werkstattausdruck eingerichtet.
- [DIN EN ISO 129-1 · 2022-02](https://www.dinmedia.de/de/norm/din-en-iso-129-1/333197796) – Maße, Mittellinien und Bohrungskoordinaten in mm. Toleranzen für die Gehäusefertigung bleiben festzulegen.
- [IPC-2221C · 2023-12](https://www.dinmedia.de/de/norm/ipc-2221c/377902590) – Allgemeiner Entwurfsbezug. KiCad prüft die Projektgrenzen für Leiterbahnen, Abstände und Bohrungen.
- [IPC-2222B · 2020-10](https://www.dinmedia.de/de/norm/ipc-2222b/332157026) – Starre Vierlagenplatine. Lagenfolge und Durchkontaktierungen dokumentiert. Keine Fertigungsklasse bestätigt.
- [ISO 11898-1 · 2024](https://www.iso.org/standard/86384.html) – Entfällt. Die Registerketten verwenden keine CAN-Frames.
- [ISO 11898-2 · 2026](https://www.iso.org/standard/90697.html) – Entfällt. Es gibt keinen CAN-Transceiver und keine Leitungen CAN_H oder CAN_L.
- [DIN 72552-2 · 2014-07](https://www.dinmedia.de/de/norm/din-72552-2/205509508) – Entfällt. J3 ist eine Laboreinspeisung. Die Kfz-Klemmen 30, 15 und 31 sind hier nicht vergeben.

## Datenblätter und Fertigung

Die Typen der Bestückungsanfrage sind Vorschläge. Der MF0-Link führt zum Serienblatt. Der Widerstandswert jeder Position steht in der Stückliste.

- [Texas Instruments · SN74HC595N](https://www.ti.com/lit/ds/symlink/sn74hc595.pdf) – U1–U13, Tabelle 5-1 und Funktion von OE.
- [Texas Instruments · CD4021BE](https://www.ti.com/lit/ds/symlink/cd4021b.pdf) – U14–U26, Pinbelegung und Zeitverhalten.
- [Toshiba · TBD62783APG](https://toshiba.semicon-storage.com/info/datasheet_en_20160511.pdf?did=30523) – U27–U39, DIP-18, Eingangsschwellen.
- [Seeed Studio · XIAO ESP32-S3](https://wiki.seeedstudio.com/xiao_esp32s3_pin_multiplexing/) – J1 und J2, Belegung des Moduls.
- [Espressif · ESP32-S3](https://documentation.espressif.com/esp32-s3_datasheet_en.pdf) – Kap. 3, GPIO3 beim Reset und JTAG-Auswahl.
- [Kingbright · L-7104MBDK](https://cdn-reichelt.de/documents/datenblatt/A500/L-7104MBDK_ENG_TDS.pdf) – LED, Datenblatt beim Händler, Einzelwerte prüfen.
- [JST · XH-Serie](https://www.jst.com/wp-content/uploads/2025/06/eXH.pdf) – B10B-XH-A, XHP-10 und Kontaktwahl.
- [Phoenix Contact · 1715734](https://www.phoenixcontact.com/de-de/produkte/leiterplattenklemme-mkds-15-3-508-1715734) – MKDS 1,5/3-5,08, Raster und Bohrungen.
- [Littelfuse · 559 / 560](https://www.littelfuse.com/assetdocs/littelfuse_fuse_holder_559_560_datasheet?assetguid=e5df74ca-cbc9-4ae3-a8e5-3d2504b27b6f) – Serie 560, Halter und Montagebild auf Seite 2.
- [Yageo · MF0-Serie](https://www.yageogroup.com/component-documentation/download/specsheet/MF0207FTE52-1M) – Serie MF0207, Abmessungen und Drahtformung.
- [Yageo · RC0805FR-0747RL](https://www.yageogroup.com/component-documentation/download/specsheet/RC0805FR-0747RL) – R204–R208, 47 Ω.
- [Yageo · RC0805FR-07330RL](https://www.yageogroup.com/component-documentation/download/specsheet/RC0805FR-07330RL) – R301–R400, 330 Ω.
- [JLCPCB · Bestückungsregeln](https://jlcpcb.com/help/article/terms-and-conditions-of-jlcpcb-assembly-service) – Gehäuseabstand zur Platinenkante.
- [JLCPCB · Prozessränder](https://jlcpcb.com/help/article/how-to-add-edge-rails-fiducials-for-pcb-assembly-order) – Nutzen, Passermarken und Werkzeugbohrungen.

## Projektdaten

Datenbasis sind die gelieferten KiCad- und Gerber-Archive E3 vom 20.12.2026. Die separate Funktionsgrafik und der Stromkostenrechner nennen E2. Die Schaltung und das Layout stammen ausschließlich aus E3. Die beigefügte Funktionsgrafik ist die E3-Fassung aus dem Projektarchiv.
