"""Erzeugt die Zuordnung der Region pro Stadt in der Arduino-Firmware."""
import csv
from pathlib import Path
src=Path(__file__).resolve().parent
with (src/'Staedte.csv').open(encoding='utf-8-sig') as file:
    rows=list(csv.DictReader(file,delimiter=';'))
if len(rows)!=100 or sorted(int(r['ID']) for r in rows)!=list(range(1,101)):
    raise SystemExit('Genau die IDs 1 bis 100 erforderlich.')
rows.sort(key=lambda r:int(r['ID']))
groups=[int(r['Gruppe']) for r in rows]
if any(g<0 or g>100 for g in groups):
    raise SystemExit('Gruppe muss 0 (ohne Gruppe) oder 1 bis 100 sein.')
with (src/'EspanaPWM'/'Gruppen.h').open('w',encoding='utf-8') as out:
    out.write('#pragma once\n#include <stdint.h>\nstatic const uint8_t groupId[100]={\n')
    for i in range(0,100,10):
        out.write('  '+', '.join(map(str,groups[i:i+10]))+',\n')
    out.write('};\n')
