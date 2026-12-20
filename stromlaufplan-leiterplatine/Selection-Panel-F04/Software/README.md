# Lokale Software für Zehnermodule

Die Kopie basiert auf [unger-robotics/selection-panel, be37d53](https://github.com/unger-robotics/selection-panel/tree/be37d53b55629c7ec3100f650eae47278435562c). Die Änderungen sind lokal. Das GitHub-Repository bleibt unverändert. In diesem Paket sind Firmware und Pi-Server auf zwei Module (F04, 20 Paare) eingestellt. Die Testversionen im Ausgangsarchiv D01 waren auf ein Modul eingestellt.

## Anzahl festlegen

Im Ordner Software die tatsächlich angeschlossene Modulzahl setzen. Für zwei Platinen mit 20 Paaren ist der folgende Schritt bereits erledigt.

```bash
python3 module.py 2
```

Zulässig sind die ganzen Zahlen 1 bis 10. Für 100 Paare lautet der Befehl `python3 module.py 10`. Das Skript aktualisiert die Firmwarekonfiguration und den Serverquelltext im selben Ordner. Es greift auf keine Hardware zu. Nach jeder Änderung beide aktualisierten Teile verwenden.

1. `firmware` in PlatformIO öffnen. Die Umgebung `seeed_xiao_esp32s3` mit Arduino-ESP32 2.x nutzt die entsprechende LEDC-Schnittstelle. Firmware bauen und auf den XIAO von M1 übertragen.
2. Auf dem Pi die Ordner `server` und `dashboard` nebeneinander ablegen. Vorhandene Medien erhalten. Unter `server/media` pro ID je ein Paar `001.jpg` und `001.mp3` bis zur letzten ID bereitstellen. Mediendateien sind projektspezifisch und liegen dem Archiv nicht bei.
3. In der Python-Umgebung des Pi die Abhängigkeiten aus `server/requirements.txt` installieren und `python3 server/server.py` starten. Ein laufender alter Dienst muss vor dem Wechsel beendet sein. Standardport 8080, serielle Schnittstelle über SERIAL_PORT auswählbar. Das Dashboard ruft die Medienzahl beim Vorladen über `/status` ab.
4. Mit STATUS an der seriellen Schnittstelle die Zahlen BTNS und LEDS prüfen. Für einen unabhängigen seriellen Test den Pi-Server vorher beenden. Am Anfang und Ende jeder Zehnergruppe jeweils die LED und den gemeldeten PRESS-Wert prüfen.

## Datenzuordnung

Pro Platine sind je Richtung zwei vollständige Register erforderlich. Im zweiten Register zählen nur zwei Bits. Bei zwei Modulen laufen pro Richtung 32 Bit über den Bus, bei zehn Modulen 160 Bit. Eine lückenlos belegte Kette aus 13 Registern hat eine andere Belegung. Ein reines Hochsetzen der ursprünglichen Konstanten würde die sechs freien Bits je Modul übergehen.

Die Taste 11 belegt Byte 2, Bit 7. LED 11 belegt Byte 2, Bit 0. Die Taste 100 belegt Byte 19, Bit 6. LED 100 belegt Byte 19, Bit 1. Die Bytenummern beginnen bei null. Das Programm liest U3 vor U4 und sendet ab dem letzten Modul jeweils U2 vor U1. Der RCK-Impuls folgt nach allen Bytes.

Ein Modul nutzt den bisherigen Takt mit 500 kHz beim Lesen und 1 MHz beim Schreiben. Ab zwei Modulen ist ein Versuchswert von 125 kHz je Richtung eingestellt. Für 100 Paare ergeben 320 Takte bei 125 kHz rechnerisch 2,56 ms reine Übertragungszeit im 5-ms-Zyklus. Die reale Dauer einschließlich Software und die Signalqualität müssen am Aufbau geprüft werden. Der XIAO setzt die LED lokal. Der Pi sendet nach Ende der aktiven Wiedergabe LEDCLR. Ein erneuter Druck auf die noch aktive Auswahl erzeugt bei eingerasteter Auswahl kein neues PRESS.

## Tests

```bash
bash tests/run.sh
python3 tests/test_server.py
node tests/dashboard.cjs
```

Der erste Test nutzt einen C++17-Compiler und simulierte Arduino-, FreeRTOS- und SPI-Schnittstellen. Er prüft für jede Modulzahl alle Einzelkanäle, gleichzeitige Eingaben, freie Bits, LED-Zuordnung und Entprellung. Der zweite Test simuliert 100 Kanäle in einem temporären Verzeichnis und braucht Linux, Python und aiohttp. Der dritte nutzt Node.js und simulierte Medien. Diese Tests ersetzen weder einen Build für das Zielgerät noch eine Messung am Bus oder einen realen Audio-Test.
