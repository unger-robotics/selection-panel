"""KiCad 10. Projektordner 02-Modul prüfen und ausschließlich die neun Fertigungsdateien verpacken."""
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
from datetime import datetime
import subprocess as sp
import shutil
import os
import tempfile

here=Path(__file__).resolve().parent
cli=os.environ.get('KICAD_CLI') or shutil.which('kicad-cli') or '/Applications/KiCad/KiCad.app/Contents/MacOS/kicad-cli'
if not Path(cli).is_file():
    raise SystemExit('KiCad 10 fehlt. KICAD_CLI auf den vollständigen Pfad von kicad-cli setzen.')
project=here/'02-Modul'
pcb=project/'SP10-Modul.kicad_pcb'
sch=pcb.with_suffix('.kicad_sch')
out=here/datetime.now().strftime('Export-%Y%m%d-%H%M%S')
out.mkdir()
data=out/'Daten'
data.mkdir()
def run(*a,env=None):
    sp.run([cli,*map(str,a)],check=True,cwd=project,env=env)
run('version')
run('sch','erc','--severity-all','--exit-code-violations','-o',out/'ERC.rpt',sch)
run('pcb','drc','--refill-zones','--all-track-errors','--schematic-parity','--severity-all',
    '--exit-code-violations','-o',out/'DRC.rpt',pcb)
# Lokales Farbprofil nur beim Schaltplanexport verwenden.
with tempfile.TemporaryDirectory() as work:
    colors=Path(work)/'10.0'/'colors'
    colors.mkdir(parents=True)
    shutil.copyfile(here/'Werkzeuge'/'Selection-F04.json',colors/'Selection-F04.json')
    env=dict(os.environ,KICAD_CONFIG_HOME=work)
    run('sch','export','pdf','--no-background-color','--theme','Selection-F04',
        '--exclude-pdf-property-popups','-o',out/'Stromlauf-und-Verbindungsplan-A3.pdf',sch,env=env)
    run('sch','export','svg','--no-background-color','--theme','Selection-F04',
        '-o',str(out/'SVG')+os.sep,sch,env=env)
run('pcb','export','pdf','--mode-single','--black-and-white','--include-border-title',
    '--no-property-popups','--layers','F.Silkscreen,Edge.Cuts,Dwgs.User',
    '--scale','1','-o',out/'Massblatt-A4-1zu1.pdf',pcb)
run('sch','export','netlist','--format','kicadxml','-o',out/'Netzliste.xml',sch)
run('pcb','export','gerbers' ,'--check-zones','--subtract-soldermask','--precision','6',
    '--layers','F.Cu,B.Cu,F.Mask,B.Mask,F.Silkscreen,B.Silkscreen,Edge.Cuts','-o',str(data)+os.sep,pcb)
run('pcb','export','drill','--format','excellon','--drill-origin','absolute','--excellon-zeros-format',
    'decimal','--excellon-units','mm','--excellon-separate-th','--generate-report',
    '--report-path',out/'Bohrungen.rpt','-o',str(data)+os.sep,pcb)
suffixes=['F_Cu.gtl','B_Cu.gbl','F_Mask.gts','B_Mask.gbs','F_Silkscreen.gto','B_Silkscreen.gbo','Edge_Cuts.gm1','PTH.drl','NPTH.drl']
files=[data/('SP10-Modul-'+s) for s in suffixes]
if not all(f.is_file() and f.stat().st_size>0 for f in files):
    raise SystemExit('Unvollständiger Export')
archive=out/'02-Modul-Neuexport.zip'
with ZipFile(archive,'x',compression=ZIP_DEFLATED,compresslevel=9) as z:
    for p in sorted(files):
        z.write(p,p.name)
print(archive)
