#!/bin/sh
# KiCad 10, Python 3. Protokolle im Lieferumfang bleiben erhalten.
set -eu
cd "$(dirname "$0")/.."
if ! command -v kicad-cli >/dev/null 2>&1 && [ -x /Applications/KiCad/KiCad.app/Contents/MacOS/kicad-cli ]; then
    PATH="/Applications/KiCad/KiCad.app/Contents/MacOS:$PATH"
    export PATH
fi
kicad-cli version
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
if ! kicad-cli sch erc --severity-all --exit-code-violations -o "$work/erc.rpt" Espana100.kicad_sch; then
    cat "$work/erc.rpt"
    exit 1
fi
cat "$work/erc.rpt"
kicad-cli sch export netlist --format kicadxml -o "$work/netz.xml" Espana100.kicad_sch
python3 Test/kanaltest.py "$work/netz.xml"
if ! kicad-cli pcb drc --refill-zones --schematic-parity --severity-all --all-track-errors --exit-code-violations -o "$work/drc.rpt" Espana100.kicad_pcb; then
    cat "$work/drc.rpt"
    exit 1
fi
cat "$work/drc.rpt"
