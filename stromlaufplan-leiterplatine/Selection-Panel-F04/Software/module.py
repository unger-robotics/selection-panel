"""Aktualisiert die Modulzahl in Firmware und Pi-Server. Keine Hardwarezugriffe."""
from argparse import ArgumentParser
from pathlib import Path
import re
parser = ArgumentParser(description=__doc__)
parser.add_argument("anzahl", type=int, choices=range(1,11), help="bestückte Zehnermodule")
args = parser.parse_args()
root = Path(__file__).resolve().parent
edits = {}
for path, prefix in [("firmware/include/config.h", "#define PANEL_MODULES "),
                     ("server/server.py", "PANEL_MODULES = ")]:
    p = root / path
    updated, n = re.subn("^"+re.escape(prefix)+r"[0-9]+$", prefix+str(args.anzahl),
                         p.read_text(encoding="utf-8"),flags=re.M)
    if n != 1:
        parser.error(f"Einstellung in {p} fehlt oder ist nicht eindeutig")
    edits[p] = updated
for p, updated in edits.items():
    p.write_text(updated,encoding="utf-8")
print(f"{args.anzahl} Module, {10*args.anzahl} Paare, {2*args.anzahl} Bytes je Richtung.")
print("Firmware neu bauen und übertragen. Server mit der neuen Datei neu starten.")
