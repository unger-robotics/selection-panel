# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Projektübersicht

Selection Panel ist ein modulares Eingabesystem mit 10-100 physischen Tastern und LED-Feedback. Ein ESP32-S3 (XIAO) übernimmt die Echtzeit-I/O (200 Hz) über Schieberegister, während ein Raspberry Pi 5 die Anwendungslogik ausführt (Medienwiedergabe, Web-Dashboard).

```
Raspberry Pi 5          USB-CDC @ 115200        ESP32-S3 XIAO
(aiohttp + WebSocket) ◀───────────────────────▶ (FreeRTOS)
       │                    PRESS 001              │
       │                    LEDSET 001             │ SPI-Bus
       ▼                                           ▼
Browser Dashboard                           CD4021B (Taster)
                                            74HC595 (LEDs)
```

## Öffentliches Repository

Das Repository ist öffentlich auf GitHub (`unger-robotics/selection-panel`). Für alle committeten Dateien gilt:

- **Keine privaten Infrastruktur-Daten**: keine echten Hostnamen, IP-Adressen, SSH-Konfigurationen oder Gerätekennungen (z. B. MAC-Adressen im by-id-Pfad).
- **Beispielwerte verwenden** (Raspberry-Pi-OS-Standards): Hostname `raspberrypi` / `raspberrypi.local`, Benutzer `pi`, IP `192.168.x.x`, Gerät `/dev/serial/by-id/usb-Espressif_..._XX:XX:XX:XX:XX:XX-if00`. In Befehlen für Claude: `$PI_HOST`.
- **Gerätespezifisches gehört in Umgebungsvariablen**, nicht in den Code (z. B. `SERIAL_PORT`).
- **Keine Secrets**: keine Passwörter, Tokens, Schlüssel, E-Mail-Adressen; `.env`, `*.local.*` und `.claude/settings.local.json` nie committen.
- **Bilder und Screenshots** vor dem Hinzufügen prüfen (Browser-Leisten, Lesezeichen, Adresszeilen, Netzwerknamen).
- **Persönliche Werte** (Hostname, Pfade, Gerätepfad) stehen in `CLAUDE.local.md` (per `.gitignore` ausgeschlossen) und werden von dort gelesen, nicht in Repo-Dateien übernommen.

## Projektstruktur

```
selection-panel/
├── firmware/           # ESP32-S3 Firmware (PlatformIO) → siehe firmware/CLAUDE.md
├── server/             # Python Backend
│   ├── server.py
│   ├── requirements.txt
│   └── media/          # Medien-Dateien (001.jpg, 001.mp3, ...)
├── dashboard/          # Web Frontend
│   ├── index.html
│   └── static/         # app.js, styles.css, favicon.ico
├── doc/
│   ├── md/             # Markdown-Doku (Hauptquelle)
│   ├── latex/          # LaTeX-Quellen der PDFs → siehe doc/latex/CLAUDE.md
│   └── html/           # Pandoc-HTML aus doc/md (_site/ generiert, nicht im Repo)
├── scripts/            # Hilfsskripte
├── hardwaretest/       # Hardware-Testphasen 1-7 → siehe hardwaretest/CLAUDE.md
├── stromlaufplan-leiterplatine/  # Schaltpläne und Platinen (KiCad 10)
│   ├── Prototyp10/           # Lochraster-Prototyp Rev. 1.4 (10 Kanäle)
│   ├── Selection-Panel-F04/  # 20 Kanäle, zwei Zehnermodule + Kabel K1
│   └── Espana100-E3/         # 100 Kanäle, vierlagige Platine, Entwurf
├── CHANGELOG.md        # Keep a Changelog, SemVer
└── README.md
```

### Stromlaufpläne und Leiterplatten

- Jedes KiCad-Projekt (`Selection-Panel-F04/02-Modul/`, `Espana100-E3/`) hat eigene Symbol- und Footprint-Bibliotheken (`*.kicad_sym`, `*.pretty/`, `sym-lib-table`, `fp-lib-table`). Gleiche Footprints in beiden Projekten sind gewollt, nicht zusammenlegen.
- Einstieg und Prüfstatus stehen in der `README.md` des jeweiligen Projekts. Die CSV-Verzeichnisse und Prüfberichte sind Momentaufnahmen. Neu erzeugen mit `python3 export_f04.py` (F04) bzw. `sh Test/pruefen.sh` (España 100), beides braucht KiCad 10 mit `kicad-cli`.
- CSV-Dateien: UTF-8, Semikolon als Trennzeichen; IDs und Kennzeichen als Text behandeln (führende Nullen, `-J11:1`).

## Build-Befehle

### ESP32 Firmware (PlatformIO)

```bash
cd firmware
pio run                       # Kompilieren
pio run -t upload             # Auf Gerät flashen
pio device monitor            # Serial-Monitor (115200 Baud)
pio run -t upload -t monitor  # Build + Flash + Monitor
pio run -e debug              # Debug-Build (CORE_DEBUG_LEVEL=4)
pio run -t clean              # Clean Build

# Code-Qualität
./tools/format.sh             # Code formatieren (clang-format)
./tools/lint.sh               # Statische Analyse (cppcheck)
```

### Python-Server (Raspberry Pi)

```bash
cd ~/selection-panel/server
source ../venv/bin/activate
python server.py           # Server starten auf Port 8080
SERIAL_PORT=/dev/serial/by-id/usb-Espressif_... python server.py  # mit festem Port
# Dashboard: http://$PI_HOST:8080/

# Erstmaliges Setup (auf Pi)
python3 -m venv ~/selection-panel/venv
source ~/selection-panel/venv/bin/activate
pip install -r ~/selection-panel/server/requirements.txt
sudo usermod -aG dialout $USER   # Serial-Zugriff, danach neu einloggen
```

Der Server braucht nur `aiohttp`. Serial läuft ohne pyserial über `stty` + `os.open()`.

### Hilfsskripte

```bash
./scripts/generate_test_media.sh      # Erzeugt 001-010.jpg/.mp3 in server/media-test/ (ImageMagick, ffmpeg, bc); --ersetzen setzt sie mit Sicherung in ein bestehendes Ziel ein
./scripts/optimize-project-images.sh  # Bilder für Web optimieren
./scripts/rename_images.sh            # Bilder umbenennen (001.jpg, ...)
./scripts/rename_sounds.sh            # Audio umbenennen (001.mp3, ...)
./scripts/convert_mov_to_mp4.sh       # MOV → MP4 konvertieren
python3 scripts/md_to_html_converter.py  # doc/md → doc/html/_site (benötigt pandoc, nicht committen)
```

### Dokumentation (LaTeX)

```bash
cd doc/latex
make            # Alle PDFs bauen (XeLaTeX + latexmk), Ausgabe in build/
make clean      # Temp-Dateien löschen
```

### HTTP-Endpoints testen

```bash
PI_HOST=<pi-host>                         # Wert aus CLAUDE.local.md
curl http://$PI_HOST:8080/status | jq     # Server-Status
curl http://$PI_HOST:8080/health          # Health-Check (200/503)
curl http://$PI_HOST:8080/test/play/5     # Tastendruck simulieren (1-basiert!)
curl http://$PI_HOST:8080/test/stop       # Wiedergabe stoppen
```

### Serial-Tests (auf Pi ausführen)

```bash
# ESP32-Gerät finden (stabiler by-id Pfad)
SERIAL_PORT=$(ls /dev/serial/by-id/usb-Espressif* 2>/dev/null | head -1)

# Testbefehle senden
stty -F $SERIAL_PORT 115200 raw -echo
echo "PING" > $SERIAL_PORT       # Erwartet: PONG
echo "STATUS" > $SERIAL_PORT     # Aktuellen Zustand anzeigen
echo "LEDSET 001" > $SERIAL_PORT # LED 1 setzen (One-Hot)
echo "LEDCLR" > $SERIAL_PORT     # Alle LEDs aus

# Interaktiver Modus
screen $SERIAL_PORT 115200   # Beenden: Ctrl+A, K, Y
```

Läuft der systemd-Service, belegt er den Port. Vor manuellen Serial-Tests stoppen: `sudo systemctl stop selection-panel`.

### Deployment (Entwicklungsrechner → Pi)

```bash
# Mit Git (empfohlen)
git add -A && git commit -m "..." && git push
ssh $PI_HOST "cd ~/selection-panel && git pull && sudo systemctl restart selection-panel"

# Alternativ mit rsync (ohne Commit)
rsync -avz --delete \
    --exclude='firmware' --exclude='hardwaretest' --exclude='venv' \
    --exclude='.git' --exclude='__pycache__' \
    . $PI_HOST:~/selection-panel/
```

### systemd-Service

```bash
sudo systemctl restart selection-panel  # Neu starten
sudo systemctl status selection-panel   # Status
journalctl -u selection-panel -f        # Live-Logs
```

Die Unit startet den Server über `flock -n /var/lock/esp32-serial.lock`, damit andere Programme auf dem Pi nicht gleichzeitig auf den ESP32-Port zugreifen. Den Port setzt `Environment=SERIAL_PORT=...` in der Unit. Vorlage: `doc/md/PI-INTEGRATION.md`.

## Architektur

### Firmware-Schichtenmodell (Abhängigkeiten nur nach unten)

| Schicht | Verzeichnis | Verantwortung |
|---------|-------------|---------------|
| Entry | `main.cpp` | Queue-Erstellung, Task-Start |
| App | `src/app/` | FreeRTOS Tasks (io_task @ 200Hz, serial_task) |
| Logic | `src/logic/` | Entprellung (30ms), Auswahllogik |
| Driver | `src/drivers/` | CD4021B (Taster-Input), 74HC595 (LED-Output) |
| HAL | `src/hal/` | SPI-Bus-Abstraktion mit Mutex |

### Kritische Design-Entscheidungen

- **Gemeinsamer SPI-Bus**: CD4021B (MODE1, 500kHz) und 74HC595 (MODE0, 1MHz) teilen SCK. `SpiGuard` (RAII) stellt korrekten Modus-Wechsel sicher.
- **First-Bit-Problem**: CD4021B gibt Q8 sofort nach Parallel-Load aus, vor dem ersten Takt. Lösung: `digitalRead()` erfasst es vor dem SPI-Transfer in `cd4021.cpp`.
- **Queue-Entkopplung**: io_task blockiert nie; serial_task kann langsam sein. LogEvent-Queue liefert atomare Snapshots.
- **Active-Low Taster**: Pull-up-Widerstände bedeuten 0 = gedrückt. Nutze `activeLow_pressed()` aus `bitops.h`.
- **LED-Refresh**: Wegen geteiltem SPI-Bus wird LED-Zustand jeden Zyklus aufgefrischt, um Glitches zu verhindern.

### FreeRTOS-Timing

- Core 0: Reserviert für WiFi/BLE Stack
- Core 1: Anwendung (IO + Serial Tasks)
- IO-Task Priorität: 5 (hoch, muss 200Hz jitterfrei halten)
- Serial-Task Priorität: 2 (darf drosseln, darf IO nicht blockieren)
- 5ms Zyklus-Budget: ~120µs genutzt (2.4%), bei 100 Tastern ~600µs (12%)

### Server-Architektur

- **aiohttp + asyncio**: Non-blocking I/O für WebSocket und Serial
- **Thread-basierter Serial-Reader**: Behandelt USB-CDC-Fragmentierung mit 50ms Timeout (`FRAGMENT_TIMEOUT_MS`), Reconnect bei Verbindungsverlust
- **Preempt-Policy**: Neuer Tastendruck stoppt sofort die aktuelle Wiedergabe (`stop` + `play` parallel per `asyncio.gather`)
- **Wiedergabe-Ende**: `ended` vom Browser schaltet per `LEDCLR` ab, aber nur wenn die ID noch aktuell ist (Race-Schutz)

## Konfiguration

### Firmware (`firmware/include/config.h`)

```cpp
constexpr uint8_t BTN_COUNT = 10;           // Skalierbar auf 100
constexpr uint8_t LED_COUNT = 10;
constexpr uint32_t IO_PERIOD_MS = 5;        // 200 Hz
constexpr uint32_t DEBOUNCE_MS = 30;
constexpr bool LATCH_SELECTION = true;      // Auswahl bleibt nach Loslassen
constexpr bool SERIAL_PROTOCOL_ONLY = true; // Debug-Logs für Pi deaktivieren
```

### Server (`server/server.py`)

- `PROTOTYPE_MODE = True` für 10 Medien, `False` für 100
- `ESP32_SETS_LED_LOCALLY = True` - ESP32 setzt LED bei Tastendruck selbst
- `HTTP_PORT = 8080`
- Serial-Port über Umgebungsvariable `SERIAL_PORT` (by-id Pfad). Ohne Angabe sucht `resolve_serial_port()` bei jedem Verbindungsversuch nach `SERIAL_PORT_PATTERN` (`/dev/serial/by-id/usb-Espressif*`), sonst `SERIAL_PORT_FALLBACK` (`/dev/ttyACM0`). Bei mehreren ESP32 nimmt sie den ersten Treffer und warnt; dann `SERIAL_PORT` setzen. `/status` liefert den genutzten Port.

### Versionen

- Projektversion (aktuell 2.5.3): `VERSION` in `server/server.py`, `CHANGELOG.md`, `README.md`
- Firmware-Versionsstring separat in `firmware/src/app/serial_task.cpp` (`FW selection-panel v2.5.1`, an zwei Stellen) - bei Versionssprung mit anpassen
- Änderungen in `CHANGELOG.md` eintragen (Keep a Changelog, deutsch)

## Protokoll-Referenz

**Wichtig:** Alle IDs sind 1-basiert und 3-stellig formatiert (001-100).

**Boot-Sequenz:** Host darf erst nach Empfang von `READY` Befehle senden. Timeout: 5 Sekunden.

### Serial (ESP32 → Pi)
- `READY` - Boot abgeschlossen
- `FW <version>` - Firmware-Version
- `PRESS 001` - Taster gedrückt
- `RELEASE 001` - Taster losgelassen
- `PONG` - Antwort auf PING
- `OK` - Befehl ausgeführt
- `ERROR <msg>` - Fehler (`INVALID_ID`, `UNKNOWN_CMD`)

### Serial (Pi → ESP32)
- `LEDSET 001` - One-Hot: nur diese LED an
- `LEDON/LEDOFF 001` - Additiv ein/aus
- `LEDCLR` / `LEDALL` - Alle aus/an
- `PING` / `STATUS` / `VERSION` / `HELP`

Andere Befehle beantwortet die Firmware mit `ERROR UNKNOWN_CMD`.

### WebSocket (Server ↔ Browser, `/ws`)
- Server → Browser: `{"type":"play","id":3}`, `{"type":"stop"}`
- Browser → Server: `{"type":"ended","id":3}`, `{"type":"ping"}` (wird ignoriert)

### HTTP
- `/` Dashboard, `/static/`, `/media/`, `/favicon.ico`
- `/status` (JSON), `/health` (200/503)
- `/test/play/{id}` (1-basiert), `/test/stop`

## Coding-Standards

| Element | Stil | Beispiel |
|---------|------|----------|
| Dateien | snake_case | `spi_bus.cpp` |
| Typen (Struct) | snake_case + `_t` | `log_event_t` |
| Typen (Enum) | snake_case + `_e` | `led_command_e` |
| Funktionen | snake_case | `start_io_task` |
| Klassen | PascalCase | `SpiBus` |
| Private Member | `_` Präfix | `_mtx` |
| Konstanten | UPPER_SNAKE_CASE | `BTN_COUNT` |

**Regeln:**
- Hardware-Zugriff nur über HAL/Drivers-Schichten
- Keine Magic Numbers - nutze `config.h`
- Kein `Serial.print()` im IO-Task-Pfad (Queue zum serial_task nutzen)
- Kein blockierendes `delay()` in Tasks (`vTaskDelayUntil` verwenden)

## Debugging

Ausführliches Logging in `config.h` aktivieren:
```cpp
constexpr bool LOG_VERBOSE_PER_ID = true;
constexpr bool LOG_ON_RAW_CHANGE = true;
constexpr bool SERIAL_PROTOCOL_ONLY = false;
```

Achtung: Mit `SERIAL_PROTOCOL_ONLY = false` kann der Pi-Server Debug-Zeilen fehlinterpretieren. Nur ohne laufenden Server verwenden.

STATUS-Ausgabe verstehen:
```
CURLED 5             ← Aktive Auswahl (Tastendruck oder LEDSET, 1-basiert, 0 = keine)
BTNS 10              ← Anzahl Taster (BTN_COUNT)
LEDS 10              ← Anzahl LEDs (LED_COUNT)
HEAP 372756          ← Freier Heap-Speicher
MODE PROTOTYPE       ← PROTOTYPE (≤10 Taster) oder PRODUCTION
OK
```

## Skalierung auf 100 Taster

Zwei Konstanten in `config.h` ändern:
```cpp
constexpr uint8_t BTN_COUNT = 100;
constexpr uint8_t LED_COUNT = 100;
```

`BTN_BYTES`/`LED_BYTES` berechnen sich automatisch auf 13. SPI-Transferzeit steigt von ~40µs auf ~320µs (innerhalb des 5ms-Budgets). Server: `PROTOTYPE_MODE = False` setzen.

## Pin-Belegung (XIAO ESP32-S3)

| Pin | GPIO | Funktion | Chip |
|-----|------|----------|------|
| D0 | GPIO1 | LED_RCK (Latch) | 74HC595 |
| D1 | GPIO2 | BTN_PS (Parallel/Shift) | CD4021B |
| D2 | GPIO3 | LED_OE (PWM) | 74HC595 |
| D8 | GPIO7 | SCK (gemeinsamer Takt) | Beide |
| D9 | GPIO8 | BTN_MISO | CD4021B |
| D10 | GPIO9 | LED_MOSI | 74HC595 |

Reserviert: GPIO0 (Boot), GPIO43/44 (USB Serial), GPIO19/20 (USB D+/D-)
