#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
KICAD=${KICAD_CLI:-kicad-cli}
if ! command -v "$KICAD" >/dev/null; then KICAD=/Applications/KiCad/KiCad.app/Contents/MacOS/kicad-cli; fi
mkdir -p verification fabrication/current
"$KICAD" sch erc --exit-code-violations -o verification/ERC.txt hardware/Motion_Sense_RevG.kicad_sch
"$KICAD" pcb drc --schematic-parity --exit-code-violations -o verification/DRC.txt hardware/Motion_Sense_RevG.kicad_pcb
"$KICAD" pcb export gerbers --layers F.Cu,B.Cu,F.Mask,B.Mask,F.Silkscreen,B.Silkscreen,Edge.Cuts -o fabrication/current/ hardware/Motion_Sense_RevG.kicad_pcb
"$KICAD" pcb export drill --format excellon --excellon-separate-th -o fabrication/current/ hardware/Motion_Sense_RevG.kicad_pcb
(cd fabrication/current && zip -j ../Motion_Sense_PCBWay.zip ./*.g* ./*.drl)
