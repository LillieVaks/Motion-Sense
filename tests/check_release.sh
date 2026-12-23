#!/usr/bin/env sh
set -eu
cd "$(dirname "$0")/.."
sh tests/run_host_tests.sh
KICAD=${KICAD_CLI:-kicad-cli}
if ! command -v "$KICAD" >/dev/null; then KICAD=/Applications/KiCad/KiCad.app/Contents/MacOS/kicad-cli; fi
mkdir -p verification
"$KICAD" sch erc --severity-all --exit-code-violations -o verification/ERC.txt hardware/Motion_Sense_RevG.kicad_sch
"$KICAD" pcb drc --severity-all --schematic-parity --exit-code-violations -o verification/DRC.txt hardware/Motion_Sense_RevG.kicad_pcb
