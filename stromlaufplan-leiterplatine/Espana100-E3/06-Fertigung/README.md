# España 100 E3 – Fertigung und Prüfung

Stand 25.12.2026 · **Keine Fertigungsfreigabe**

Für die Anfrage bei JLCPCB gilt [E3.zip](E3.zip). Das Archiv beschreibt eine einzelne Platine. Geplant sind fünf unbestückte Exemplare zur Selbstbestückung. Bestückungsservice und Schablone bleiben deaktiviert. [Der ursprüngliche D1-Export](Espana100-E3-D1-Gerber.zip) bleibt zum Vergleich erhalten.

## Fertigungsvorgaben

| Merkmal | Vorgabe |
|---|---|
| Kontur | 250 × 250 mm, Einzelplatine |
| Material | FR-4, 1,6 mm |
| Kupfer | 4 Lagen, außen 1 oz, innen 0,5 oz |
| Lötstoppmaske | Grün, beidseitig |
| Oberfläche | Bleifreie Heißluftverzinnung (HASL) |

## Archiv prüfen

Alle elf Dateien liegen direkt im ZIP und beginnen mit `Espana100-`. Die Reihenfolge der Kupferlagen gilt von der Bauteilseite zur Unterseite.

| Funktion | Dateiendung bzw. Name nach dem Präfix |
|---|---|
| L1 / L2 / L3 / L4 | `F_Cu.gtl` / `In1_Cu.g1` / `In2_Cu.g2` / `B_Cu.gbl` |
| Lötstoppmaske oben / unten | `F_Mask.gts` / `B_Mask.gbs` |
| Bestückungsdruck oben / unten | `F_Silkscreen.gto` / `B_Silkscreen.gbo` |
| Kontur | `Edge_Cuts.gm1` |
| Metallisiert (PTH) | `PTH.drl` mit 1.855 Bauteilbohrungen und 450 Durchkontaktierungen |
| Nicht metallisiert (NPTH) | `NPTH.drl` mit 9 Montagebohrungen Ø 3,20 mm |

Im Ordner `06-Fertigung` lässt sich das Archiv unter macOS so kontrollieren.

```sh
unzip -t E3.zip
shasum -a 256 E3.zip
```

Erwarteter SHA-256-Wert für diesen Upload

```text
bbdb1d2a00a96a79c58cb5bda2be388c992e4a8f64881a3d77824d5432f7c60a
```

## Lokale Ergebnisse

- KiCad meldete beim Layoutcheck keine Regelverstöße, unverbundenen Pads oder Footprint-Fehler.
- Alle 2.314 Bohrungen stimmen bei einer Auflösung von 0,001 mm in Position und Durchmesser mit dem Layout überein. Alle 2.305 metallisierten Bohrungen haben auf jeder Kupferlage ein zentriertes Pad.
- Der kleinste Abstand zwischen Bohrungsrändern beträgt 0,549 mm. Der kleinste Kupferring um Bauteilbohrungen misst 0,35 mm, bei Durchkontaktierungen 0,15 mm. Die Stege der Lötstoppmaske sind rechnerisch mindestens 0,74 mm breit.
- **Zwei Importwarnungen** meldete Gerbonara für `NPTH.drl` in Zeile 12 und `PTH.drl` in Zeile 24. Der Befehl `G90` für absolute Koordinaten steht jeweils hinter dem Dateikopf. Der Positionsvergleich ergab keine Verschiebung. Ob die Warnungen mit der fehlenden Online-Auswertung zusammenhängen, ist ungeklärt.

## Selbstbestückung

Layout, [Stückliste](Espana100-E3-Komplett-BOM.csv) und [Positionsliste](Espana100-E3-Komplett-CPL.csv) enthalten dieselben 601 Referenzen. 591 Positionen liegen oben, J11 bis J20 unten. Die Positionsliste verwendet Gehäusemitten. Beide CSV-Dateien bleiben außerhalb des Fertigungsarchivs.

Die Stückliste enthält keine LCSC-Spalte. Für 141 Positionen fehlen Herstellerteilenummern. Vor dem Einkauf C40 (10 V oder 25 V), Bauform, Sicherung F1 und Halter klären. Die Verfügbarkeit ist zum Kaufzeitpunkt erneut zu prüfen.

## Ausstehende Herstellerprüfung

Der JLCPCB-Viewer erkannte vier Lagen und 250 × 250 mm. Ein automatischer JLCDFM-Bericht liegt bislang nicht vor. Am 25.12.2026 wurde für den vorhandenen E3-Upload eine kostenlose, unverbindliche Fertigbarkeitsprüfung mit PDF-Bericht angefragt. Die frühere E2-Anfrage zur Bestückung ist überholt. Es wurde weder bestellt noch bezahlt.

Nach Eingang des Berichts jede Meldung mit Lage, Position, Messwert, Grenzwert und Korrektur erfassen. Bei Änderungen am Layout die Fertigungsdaten neu exportieren, die Prüfungen wiederholen und die Prüfsummen aktualisieren. Die lokalen Ergebnisse ersetzen keine technische Freigabe durch den Hersteller.
