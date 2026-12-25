# Changelog

Alle relevanten Aenderungen am Projekt werden in dieser Datei dokumentiert.

Format basiert auf [Keep a Changelog](https://keepachangelog.com/de/1.0.0/).
Versionierung folgt [Semantic Versioning](https://semver.org/lang/de/).

---



## Versionsschema

```
MAJOR.MINOR.PATCH

MAJOR - Inkompatible API-Aenderungen
MINOR - Neue Features (rueckwaertskompatibel)
PATCH - Bugfixes (rueckwaertskompatibel)
```

## Aenderungstypen

- **Hinzugefuegt** - Neue Features
- **Geaendert** - Aenderungen an bestehenden Features
- **Veraltet** - Features die bald entfernt werden
- **Entfernt** - Entfernte Features
- **Behoben** - Bugfixes
- **Sicherheit** - Sicherheitsrelevante Aenderungen

---

## [Unreleased]

### Hinzugefügt

- España 100 E3 – [Fertigungsarchiv und Prüfprotokoll](stromlaufplan-leiterplatine/Espana100-E3/06-Fertigung/README.md) für fünf unbestückte Platinen zur Selbstbestückung. Kostenlose technische Vorprüfung am 25.12.2026 angefragt. Keine Fertigungsfreigabe.

- **Stromlaufpläne und Leiterplatten** in `stromlaufplan-leiterplatine/`:
  - `Prototyp10/`: Lochraster-Prototyp Rev. 1.4 mit Funktionsschaltplan, Schaltplan-PDF und Fotos mit Pin-1- und Sockelbelegung
  - `Selection-Panel-F04/`: 20 Kanäle aus zwei Zehnermodulen (M1, M2) mit Kabel K1; KiCad-10-Projekt, Stromlauf- und Verbindungsplan, Maßblatt, Stücklisten mit Reichelt-Import, Gerber-Archiv, Prüfberichte und Exportskript `export_f04.py`. LED-Vorwiderstände R1–R10 jetzt 330 Ω statt 3 kΩ.
  - `Espana100-E3/`: vierlagige Platine für 100 Kanäle (Kontroll-LED und Stadt-LED je Kanal) mit KiCad-10-Projekt, Stromlaufplan, Layout, Maßzeichnungen, Verzeichnissen, Prüfprotokollen und Fertigungsdaten. Entwurf ohne Fertigungsfreigabe.

### Geändert

- README: Hinweis, dass Firmware und Server zusammengehören und nicht zum gleichnamigen 10-Kanal-Panel in `embedded_projekt` (binäres Protokoll) passen; Skalierung auf 100 Taster als Liste der drei Stellen Firmware, Server und Medien
- **Server**: Serial-Port kommt aus der Umgebungsvariable `SERIAL_PORT` statt aus dem Code. Ohne Angabe sucht der Server bei jedem Verbindungsversuch nach `/dev/serial/by-id/usb-Espressif*` (Fallback `/dev/ttyACM0`) und warnt bei mehreren Treffern. `/status` zeigt den genutzten Port. Fehlt das Gerät, steht „Serial-Port nicht gefunden“ im Log statt eines stty-Fehlers.
- **Dokumentation**: README und CLAUDE.md überarbeitet und mit Firmware und Server abgeglichen. systemd-Vorlage in PI-INTEGRATION mit `Environment=SERIAL_PORT=…`.

### Entfernt

- Defekter Build-Stub `doc/latex/main/out/praesentation.pdf` aus der Versionsverwaltung. `doc/latex/build/` und `doc/latex/main/out/` werden ignoriert.

### Behoben

- **Testmedien-Generator**: `scripts/generate_test_media.sh` löschte ohne Zielangabe alle `*.jpg` und `*.mp3` in `server/media/` vor der ersten Konvertierung; schlug diese fehl, waren die eingecheckten Medien verloren. Jetzt entstehen alle Dateien in einem Zwischenordner und werden geprüft (Bild lesbar, Audio mit Laufzeit), bevor sie übernommen werden. Standardziel ist `server/media-test/`; ein nicht leeres Ziel wird nur mit `--ersetzen` angefasst, und die bisherigen Medien wandern dann nach `<Ziel>.vorher-<Zeitstempel>/`. Schrift für ImageMagick 7 wird ausdrücklich gesetzt (`TESTMEDIEN_FONT`, sonst Systemschrift); ohne sie scheiterte die Bilderzeugung mit Homebrew-ImageMagick.
- **Dokumentation**: Nicht existierende Serial-Befehle (`TEST`, `STOP`, `QRESET`, `HELLO`) entfernt. STATUS-Ausgabe (`CURLED`, `BTNS`, `LEDS`, `HEAP`, `MODE`, `OK`), HELP-Ausgabe und Firmware-Versionsstring (`FW selection-panel v2.5.1`) an die Firmware angepasst. Bit-Mapping-Beispiel korrigiert (Taster 1 = IC0 Bit 7).

### Sicherheit

- Private Angaben aus Doku und Bildern entfernt: Hostname, IP-Adresse und MAC-Adressen durch Beispielwerte ersetzt. In den Screenshots Browser-Leisten und Lesezeichen abgeschnitten oder verpixelt.
- `.gitignore` um `CLAUDE.local.md`, `.claude/settings.local.json` und `.env` ergänzt.

## [2.5.3] - 2026-01-31

### Geaendert

- **Projektstruktur**: Reorganisiert fuer bessere Trennung
  - `server/` - Python Backend + Medien
  - `dashboard/` - Web Frontend (index.html + static/)
  - `firmware/` - ESP32 Firmware (unveraendert)
- Server-Pfade angepasst fuer neue Struktur
- Dokumentation aktualisiert (CLAUDE.md, README.md)
