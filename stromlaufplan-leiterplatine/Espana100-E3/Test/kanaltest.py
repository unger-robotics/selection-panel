"""Prüft die exportierte KiCad-XML-Netzliste gegen die Verdrahtungsregeln von España 100."""
import sys, csv, re, xml.etree.ElementTree as ET
from pathlib import Path
base = Path(__file__).resolve().parents[1]
file = Path(sys.argv[1]) if len(sys.argv)>1 else base/'05-Pruefung/Netzliste.xml'
xml = ET.parse(file)
pins = {}
for net in xml.findall('.//net'):
    for node in net:
        p = node.get('ref'), int(node.get('pin'))
        if p in pins: raise ValueError(f'Pin zweimal vorhanden: {p}')
        pins[p] = net.get('name')
expect = {}
def rule(ref, *names):
    for i, name in enumerate(names, 1):
        expect[ref,i] = name
rule('J1','D0_RAW','D1_RAW','D2_RAW',None,None,None,None)
rule('J2',None,'GND','3V3','MOSI','MISO','SCK',None)
rule('J3','5V_EXT','GND','GND')
rule('F1','5V_EXT','5V_LED')
rule('C40','5V_LED','GND')
for i,pair in enumerate(['OE_N 3V3','RCK GND','KS13 3V3','SCK CLK_L','SCK CLK_R','D0_RAW RCK','D1_RAW PS','D2_RAW OE_N'],201):
    rule(f'R{i}',*pair.split())
for i in range(1,14):
    ids=range(8*i-7,8*i+1)
    d=[f'DRV{n:03}' if n<=100 else None for n in ids]
    k=[f'KEY{n:03}' if n<=100 else '3V3' for n in ids]
    o=[f'OUT{n:03}' if n<=100 else None for n in ids]
    rule(f'U{i}',*d[1:],'GND',f'LS{i}' if i<13 else None,'3V3','CLK_L','RCK','OE_N','MOSI' if i==1 else f'LS{i-1}',d[0],'3V3')
    rule(f'U{i+13}',k[0],None,'MISO' if i==1 else f'KS{i-1}',*k[4:],'GND','PS','CLK_R',f'KS{i}',None,*k[3:0:-1],'3V3')
    rule(f'U{i+26}',*[v or 'GND' for v in d],'5V_LED','GND',*o[::-1])
    rule(f'C{i}','3V3','GND')
    rule(f'C{i+13}','3V3','GND')
    rule(f'C{i+26}','GND','5V_LED')
with (base/'Software/Staedte.csv').open(encoding='utf-8-sig') as f:
    rows=list(csv.DictReader(f,delimiter=';'))
if len(rows)!=100: raise ValueError('Städteliste muss 100 Zeilen enthalten')
for n,row in enumerate(rows,1):
    g,b=divmod(n-1,8)
    j,p=divmod(n-1,10)
    r=f'J{j+11}'
    q=f'OUT{n:03}'
    a=f'/K{g+1:02}/AN{n:03}'
    key=f'KEY{n:03}'
    m=f'MAP{n:03}'
    rule(f'R{n}',q,a)
    rule(f'D{n}','GND',a)
    rule(f'R{n+100}','3V3',key)
    rule(f'SW{n}',key,'GND')
    rule(f'R{n+300}',q,m)
    expect[r,p+1]=m
    for field,v in dict(ID=f'{n:03}',Stecker=r,Pin=p+1,Treiber=f'U{27+g}',Ausgang_Pin=18-b,LED_Panel=f'D{n}',R_Panel=f'R{n}',R_Karte=f'R{n+300}',Taster=f'SW{n}').items():
        if row[field]!=str(v): raise ValueError(f'Kanal {n}, Spalte {field}, Sollwert {v}')
if set(expect)!=set(pins): raise ValueError(f'Fehlende oder zusätzliche Pins: {set(expect)^set(pins)}')
for (r,p),v in expect.items():
    u=pins[r,p]
    if (v is not None and u!=v) or (v is None and not u.startswith('unconnected-')):
        raise ValueError(f'{r}.{p} soll {v} sein, ist {u}')
print('Bestanden. Alle',len(pins),'logischen Pins entsprechen der Sollzuordnung.')
print('100 Taster, 100 Kontroll-LEDs, 100 Kartenausgänge und 100 Einträge aus Staedte.csv geprüft.')
print('13 Register je Kette, 13 Treiber, alle Reservepins, Entkopplungen und Versorgungspins geprüft.')
print('Bewusst offene Schaltplanpins:',sum(n is None for n in expect.values()))
