# Selection Panel

**10–100 Taster mit LEDs, gesteuert über ESP32-S3 und Raspberry Pi**

Version 2.5.3 | Phase 7 (Pi-Integration abgeschlossen) | [Changelog](CHANGELOG.md)

![Prototyp mit 10 Tastern, 10 LEDs, 2× 74HC595 und 2× CD4021B](doc/latex/images/prototyp-v2-front.png)

## Überblick

Das Selection Panel ist ein modulares Eingabesystem mit physischen Tastern und LED-Feedback. Ein ESP32-S3 (Seeed XIAO) liest die Taster über CD4021B-Schieberegister ein und steuert die LEDs über 74HC595. Ein Raspberry Pi 5 übernimmt die Anwendungslogik: Jeder Tastendruck startet im Web-Dashboard ein Bild mit Audio (aiohttp + WebSocket).

```
┌───────────────────┐     USB-CDC      ┌───────────────────┐
│   Raspberry Pi 5  │◀────────────────▶│   ESP32-S3 XIAO   │
│                   │   115200 Baud    │                   │
│  • Media Server   │                  │  • 200 Hz I/O     │
│  • Web Dashboard  │   PRESS 001      │  • Entprellung    │
│  • HTTP/WebSocket │   LEDSET 001     │  • LED-PWM        │
└─────────┬─────────┘                  └─────────┬─────────┘
          │ WebSocket                            │ SPI (gemeinsamer SCK)
          ▼                   ┌──────────────────┴──────────────────┐
   ┌─────────────┐            │                                     │
   │   Browser   │      ┌─────┴─────┐                         ┌─────┴─────┐
   │ Bild + Audio│      │  CD4021B  │                         │  74HC595  │
   └─────────────┘      │  Taster   │                         │   LEDs    │
                        └───────────┘                         └───────────┘
```

> **Firmware und Server gehören zusammen.** `firmware/` und `server/` dieses Repositorys sprechen das Textprotokoll unten (`PRESS 001`, `LEDSET 001`, 115200 Baud) und werden nur gemeinsam aktualisiert; die Firmware meldet ihre Version mit `FW <version>`. Das 10-Kanal-Panel im Repository [embedded_projekt](https://github.com/unger-robotics/embedded_projekt) heißt ebenfalls Selection-Panel, nutzt aber ein binäres Protokoll (COBS, CRC16) mit Python-Bridge. Firmware und Gegenstelle der beiden Projekte passen nicht zueinander.

## Features

- **10–100 Taster** mit zeitbasierter Entprellung (30 ms)
- **10–100 LEDs**, globale Helligkeit per PWM am OE-Pin des 74HC595
- **FreeRTOS** auf dem ESP32-S3: I/O-Task mit 200 Hz, getrennt vom Serial-Task
- **Zeilenbasiertes Serial-Protokoll** (USB-CDC), robust gegen Fragmentierung
- **Web-Dashboard** mit Bild- und Audiowiedergabe, automatischem Reconnect
- **Preempt-Policy**: Ein neuer Tastendruck stoppt sofort die laufende Wiedergabe
- Skalierung auf 100 Taster über zwei Konstanten

## Projektstruktur

```
selection-panel/
├── firmware/       # ESP32-S3 Firmware (PlatformIO, FreeRTOS)
├── server/         # Python-Backend (aiohttp) + media/ (001.jpg, 001.mp3, …)
├── dashboard/      # Web-Frontend (index.html, static/)
├── doc/            # Dokumentation (md/, latex/, html/)
├── scripts/        # Hilfsskripte (Testmedien, Bild-/Audio-Konvertierung)
├── hardwaretest/   # Hardware-Testphasen 1–7
└── stromlaufplan-leiterplatine/  # Schaltpläne und Platinen (KiCad 10)
```

## Hardware

| Komponente    | Typ                        | Anzahl (Prototyp) |
|---------------|----------------------------|-------------------|
| XIAO ESP32-S3 | Mikrocontroller            | 1                 |
| Raspberry Pi 5| Host (Server + Dashboard)  | 1                 |
| CD4021B       | Schieberegister (Eingang)  | 2                 |
| 74HC595       | Schieberegister (Ausgang)  | 2                 |
| Taster        | 6×6 mm                     | 10                |
| LED           | 5 mm                       | 10                |
| Widerstand    | 220–330 Ω (LED, je Farbe)  | 10                |
| Widerstand    | 10 kΩ (Pull-up)            | 10                |
| Kondensator   | 100 nF (je IC)             | 4                 |

### Pin-Belegung (XIAO ESP32-S3)

| Pin | GPIO  | Funktion                | Chip    |
|-----|-------|-------------------------|---------|
| D0  | GPIO1 | LED_RCK (Latch)         | 74HC595 |
| D1  | GPIO2 | BTN_PS (Parallel/Shift) | CD4021B |
| D2  | GPIO3 | LED_OE (PWM)            | 74HC595 |
| D8  | GPIO7 | SCK (gemeinsamer Takt)  | beide   |
| D9  | GPIO8 | BTN_MISO                | CD4021B |
| D10 | GPIO9 | LED_MOSI                | 74HC595 |

Schaltung, Vorwiderstände und Kaskadierung: [firmware/docs/HARDWARE.md](firmware/docs/HARDWARE.md)

## Schnellstart

### 1. Firmware flashen

Voraussetzung: [PlatformIO](https://platformio.org/)

```bash
cd firmware
pio run -t upload -t monitor
```

Erwartete Ausgabe:

```
READY
FW selection-panel v2.5.1
```

### 2. Server auf dem Raspberry Pi einrichten

```bash
git clone https://github.com/unger-robotics/selection-panel.git
cd selection-panel
python3 -m venv venv
source venv/bin/activate
pip install -r server/requirements.txt

# Zugriff auf den Serial-Port erlauben (danach neu einloggen)
sudo usermod -aG dialout $USER
```

Der Server sucht den ESP32 automatisch unter `/dev/serial/by-id/usb-Espressif*`. Sind mehrere ESP32 angeschlossen, den Port über die Umgebungsvariable `SERIAL_PORT` festlegen:

```bash
ls /dev/serial/by-id/
# z. B. usb-Espressif_USB_JTAG_serial_debug_unit_XX:XX:XX:XX:XX:XX-if00

export SERIAL_PORT=/dev/serial/by-id/usb-Espressif_USB_JTAG_serial_debug_unit_XX:XX:XX:XX:XX:XX-if00
```

### 3. Medien bereitstellen

Pro Taster ein Bild und eine Audiodatei in `server/media/`, 1-basiert und dreistellig benannt: `001.jpg` + `001.mp3`, `002.jpg` + `002.mp3`, …

Für 10 Taster liegen Testmedien bereits im Repository. Weitere Testmedien erzeugen (benötigt ImageMagick, ffmpeg, bc):

```bash
./scripts/generate_test_media.sh 100                         # neu nach server/media-test/, server/media bleibt unberührt
./scripts/generate_test_media.sh 100 server/media --ersetzen # in server/media einsetzen
```

Der Generator erzeugt und prüft alle Dateien zuerst in einem Zwischenordner. Bei einem Fehler bleibt das Ziel unverändert. Ohne `--ersetzen` muss das Ziel leer sein; mit `--ersetzen` wandern die bisherigen Medien nach `server/media.vorher-<Zeitstempel>/`, gelöscht wird nichts. Optionen: `./scripts/generate_test_media.sh --help`.

### 4. Server starten

```bash
cd server
source ../venv/bin/activate
python server.py
```

Dashboard im Browser öffnen: `http://<pi-hostname>:8080/` (z. B. `http://raspberrypi.local:8080/`)

Für den Dauerbetrieb als systemd-Service (mit `Environment=SERIAL_PORT=…`) siehe [doc/md/PI-INTEGRATION.md](doc/md/PI-INTEGRATION.md).

### Minimales Python-Beispiel

Ohne Server direkt mit dem ESP32 sprechen (benötigt `pip install pyserial`):

```python
import serial

PORT = "/dev/serial/by-id/usb-Espressif_..."  # eigenen Pfad eintragen

with serial.Serial(PORT, 115200, timeout=5) as ser:
    # Erst nach READY Befehle senden
    while ser.readline().decode().strip() != "READY":
        pass

    while True:
        line = ser.readline().decode().strip()
        if line.startswith("PRESS"):
            btn_id = line.split()[1]
            print(f"Taster {btn_id} gedrückt")
            ser.write(f"LEDSET {btn_id}\n".encode())
```

## Protokoll

**Wichtig:** Alle IDs sind 1-basiert und dreistellig formatiert (`001`–`100`). Der Host sendet erst nach `READY` Befehle.

### Serial: ESP32 → Pi

| Nachricht      | Beschreibung                                   |
|----------------|------------------------------------------------|
| `READY`        | Boot abgeschlossen                             |
| `FW <version>` | Firmware-Version                               |
| `PRESS <id>`   | Taster gedrückt                                |
| `RELEASE <id>` | Taster losgelassen                             |
| `PONG`         | Antwort auf `PING`                             |
| `OK`           | Befehl ausgeführt                              |
| `ERROR <msg>`  | Fehler (`INVALID_ID`, `UNKNOWN_CMD`)           |

### Serial: Pi → ESP32

| Befehl        | Beschreibung                                  |
|---------------|-----------------------------------------------|
| `LEDSET <id>` | One-Hot: nur diese LED an                     |
| `LEDON <id>`  | LED einschalten (additiv)                     |
| `LEDOFF <id>` | LED ausschalten                               |
| `LEDCLR`      | Alle LEDs aus                                 |
| `LEDALL`      | Alle LEDs an                                  |
| `PING`        | Verbindung prüfen → `PONG`                    |
| `STATUS`      | Zustand (`CURLED`, `BTNS`, `LEDS`, `HEAP`, `MODE`) |
| `VERSION`     | Firmware-Version                              |
| `HELP`        | Befehlsübersicht                              |

### WebSocket (`/ws`)

| Richtung          | Nachricht                     |
|-------------------|-------------------------------|
| Server → Browser  | `{"type":"play","id":3}`      |
| Server → Browser  | `{"type":"stop"}`             |
| Browser → Server  | `{"type":"ended","id":3}`     |

### HTTP-Endpoints

| Endpoint            | Beschreibung                          |
|---------------------|---------------------------------------|
| `/`                 | Dashboard                             |
| `/status`           | Server-Status (JSON)                  |
| `/health`           | Health-Check (200 / 503)              |
| `/test/play/<id>`   | Tastendruck simulieren (1-basiert)    |
| `/test/stop`        | Wiedergabe stoppen                    |

Vollständige Spezifikation: [doc/md/PROTOCOL.md](doc/md/PROTOCOL.md)

## Konfiguration

### Firmware (`firmware/include/config.h`)

```cpp
constexpr uint8_t BTN_COUNT = 10;           // Skalierbar auf 100
constexpr uint8_t LED_COUNT = 10;
constexpr uint32_t IO_PERIOD_MS = 5;        // 200 Hz
constexpr uint32_t DEBOUNCE_MS = 30;
constexpr bool LATCH_SELECTION = true;      // Auswahl bleibt nach Loslassen
constexpr uint8_t PWM_DUTY_PERCENT = 50;    // LED-Helligkeit
constexpr bool SERIAL_PROTOCOL_ONLY = true; // nur Protokoll, keine Debug-Logs
```

### Server (`server/server.py`)

```python
PROTOTYPE_MODE = True          # True = 10 Medien, False = 100
ESP32_SETS_LED_LOCALLY = True  # ESP32 setzt die LED bei Tastendruck selbst
HTTP_PORT = 8080
```

| Umgebungsvariable | Beschreibung                                                                                   |
|-------------------|------------------------------------------------------------------------------------------------|
| `SERIAL_PORT`     | Serial-Port zum ESP32. Ohne Angabe: erster Treffer für `/dev/serial/by-id/usb-Espressif*`, sonst `/dev/ttyACM0` |

### Skalierung auf 100 Taster

Drei Stellen gehören zusammen und werden gemeinsam umgestellt:

1. Firmware: in `firmware/include/config.h` `BTN_COUNT` und `LED_COUNT` auf `100` setzen, neu flashen. Die Byte-Anzahl der Schieberegister-Kette berechnet sich automatisch (13 Bytes); die SPI-Transferzeit bleibt mit ca. 320 µs deutlich im 5-ms-Zyklus.
2. Server: in `server/server.py` `PROTOTYPE_MODE = False` setzen (`NUM_MEDIA` = 100).
3. Medien: `001.jpg` + `001.mp3` bis `100.jpg` + `100.mp3` in `server/media/` (Testmedien siehe „Medien bereitstellen“). Der Server prüft den Bestand beim Start und meldet fehlende Dateien im Log.

Steht der Server noch auf 10 Medien, verwirft er die Taster 11 bis 100 mit der Warnung „Button-ID ausserhalb Bereich“. Fehlende Medien meldet er beim Start als „Fehlende Medien“.

## Dokumentation

| Dokument                                                                | Beschreibung                    |
|-------------------------------------------------------------------------|---------------------------------|
| [QUICKSTART.md](doc/md/QUICKSTART.md)                                   | Schnelleinstieg                 |
| [VORAUSSETZUNGEN.md](doc/md/VORAUSSETZUNGEN.md)                         | Benötigte Hard- und Software    |
| [SELECTION-PANEL-ARCHITEKTUR.md](doc/md/SELECTION-PANEL-ARCHITEKTUR.md) | Systemarchitektur               |
| [SPEC.md](doc/md/SPEC.md)                                               | Spezifikation                   |
| [PROTOCOL.md](doc/md/PROTOCOL.md)                                       | Serial- und WebSocket-Protokoll |
| [PI-INTEGRATION.md](doc/md/PI-INTEGRATION.md)                           | Raspberry-Pi-Setup, systemd     |
| [RUNBOOK.md](doc/md/RUNBOOK.md)                                         | Betrieb und Fehlersuche         |
| [COMMANDS.md](doc/md/COMMANDS.md)                                       | Befehlsreferenz                 |
| [ROADMAP.md](doc/md/ROADMAP.md)                                         | Entwicklungsphasen              |
| [GLOSSAR.md](doc/md/GLOSSAR.md)                                         | Begriffe                        |
| [firmware/docs/HARDWARE.md](firmware/docs/HARDWARE.md)                  | Schaltung, Pin-Belegung         |
| [firmware/docs/DEVELOPER.md](firmware/docs/DEVELOPER.md)                | Firmware-API, Timing            |
| [firmware/docs/ALGORITHM.md](firmware/docs/ALGORITHM.md)                | Entprellung, Bit-Mapping        |
| [hardwaretest/README.md](hardwaretest/README.md)                        | Hardware-Testphasen             |

### Stromlaufpläne und Leiterplatten

| Ordner | Inhalt |
|--------|--------|
| [Prototyp10](stromlaufplan-leiterplatine/Prototyp10/) | Lochraster-Prototyp Rev. 1.4 mit 10 Kanälen: Funktionsschaltplan, Schaltplan-PDF, Fotos mit Pin-1- und Sockelbelegung |
| [Selection-Panel-F04](stromlaufplan-leiterplatine/Selection-Panel-F04/) | 20 Kanäle aus zwei Zehnermodulen und Kabel K1: KiCad-Projekt, Stromlauf- und Verbindungsplan, Stücklisten, Gerber-Daten, Prüfberichte |
| [Espana100-E3](stromlaufplan-leiterplatine/Espana100-E3/) | 100 Kanäle auf einer vierlagigen Platine. [E3.zip](stromlaufplan-leiterplatine/Espana100-E3/06-Fertigung/E3.zip) für die unbestückte Platine und [Prüfstatus vom 25.12.2026](stromlaufplan-leiterplatine/Espana100-E3/06-Fertigung/README.md). Herstellerfreigabe ausstehend. |

Die KiCad-Projekte sind mit KiCad 10 erstellt. Einstieg und Prüfstatus stehen jeweils in der README des Ordners.

Die LaTeX-Quellen der PDF-Dokumentation liegen in [`doc/latex/`](doc/latex/) (Build mit `make`, XeLaTeX + latexmk).

## Entwicklungsphasen

| Phase | Status | Beschreibung                               |
|-------|--------|--------------------------------------------|
| 1–6   | ✅     | ESP32 → LEDs → Taster → FreeRTOS → Modular |
| 7     | ✅     | Raspberry-Pi-Bridge (Serial + WebSocket)   |
| 8     | 🔲     | 100 Taster + LEDs + Multimedia             |

## Lizenz

[MIT License](LICENSE) – © 2026 Unger Robotics

## Autor

Jan Unger

## Credits

Unterstützt durch KI-Tools (Claude Code, ChatGPT).
