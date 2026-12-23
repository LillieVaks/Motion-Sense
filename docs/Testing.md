# Verification and acceptance | Rev G
**Current evidence:** KiCad ERC 0 errors/warnings, DRC 0 violations, 0 unconnected pads and 0 parity issues (22 Dec).
Host C++11 test and full sketch syntax/link smoke test PASS; host mock is not the AVR compiler.
October 20 POC was qualitatively demonstrated. No Rev G physical tests have been performed/recorded here.
Physical acceptance tests below are instructions, not fabricated results.

## Acceptance goals from the original project definition

- Correctly detects people coming and going
- Updates the count within a second

These are acceptance criteria, not measured Rev G performance.

## Outstanding source review

- The schematic’s “capacity buttons” and “Red exit/full” labels reflect earlier concepts. Current firmware uses SW1/SW2 to manually increase/decrease the occupancy count; D2 indicates exit only. Full-room indication is not implemented.
- The schematic requests defined unused GPIO states. D0, D1 and D10 are NC in the netlist and remain reset-default inputs in the current sketch; explicitly review their idle configuration during target integration.
- Rev G still uses a wired external PowerBoost module. Confirm this architecture is accepted under the course constraints before fabrication.

## Preflight procedure
- Review original BOM and pinout, actual physical footprint dimensions, module pin order, 5.2V load limits, battery
  manufacturer charging/discharge and polarity, and instructor approval. Use safe lab supervision.
- Inspect solder joints, orientation, continuity and shorts unpowered. Do not install MCU until isolated rail test.
- Disconnect U2, USB, battery and programmer power. Current-limited regulated 5.0V at TP4+/TP5−;
  start with conservative current limit and no modules, verify VCC/AVCC and GND. Stop on unexpected current/heat.
- Install MCU, then LCD, then one sensor at a time. Use a proper ISP, target clock, and qualified supply.
- With all bench sources removed, verify correctly wired PowerBoost/qualified protected cell and regulated output.
  Do not backfeed a power source. Inspect ripple and power/load behavior with appropriate equipment.

## Functional tests (record actual result, operator, date, and evidence)
| ID | Action | Acceptance criterion | Status |
|---|---|---|---|
| D1 | Reopen schematic and board; run ERC and DRC with parity | 0 violations, 0 unconnected, 0 parity issues | PASS digital 22 Dec |
| D2 | Run tests/run_host_tests.sh | All core assertions + full sketch host compilation/smoke pass | PASS host 22 Dec |
| D3 | Run firmware/build.sh with AVR Boards and LiquidCrystal | AVR compilation without error | Pending target build |
| P1 | Unpowered continuity and isolated bench rail | No shorts; TP4/TP5 correct; VCC/AVCC near 5.0V; current sensible | Pending |
| P2 | Power-on with clear doorway; LCD contrast set | Display "Count: 0"; no event LED; stable rail | Pending |
| P3 | Oscilloscope on TP6–TP9, move target near each sensor | ≥10µs trigger; alternating ≥60ms gap; plausible echo width ≈58µs/cm | Pending |
| P4 | 10 single-file entries, wait clear between | Display 1…10, green pulses about 2s, update within 1s of second zone | Pending |
| P5 | 10 reverse exits | 9…0, red pulses, update within 1s, no negative counts | Pending |
| P6 | Repeat exit at 0 | Count remains 0 | Pending |
| P7 | Hold outside only >2s, clear then hold both / start blocked | No count from invalid/ambiguous event; recover once clear | Pending |
| P8 | Slow and fast passages, vary spacing and threshold | Each complete valid single passage produces exactly one event; log misses | Pending |
| P9 | Press up/down separately, hold 3s; press both together | +1/-1 once, no repeat, zero floor, both ignored | Pending |
| P10 | Reboot / disconnect qualified power safely | Reset to zero; stable rearm; no unsupported persistence claim | Pending |
| P11 | Qualified module/cell with USB attached/removed under expected load | Check TP1/2/3/4 and no excessive temperature; every load within spec | Pending |
| P12 | Enclosure/mount check and 20 mixed single-file passages | Observe and record all misses, doubles, reversals and update latencies | Pending |

Record count before, expected count, observed count, latency (s), supply voltage and notes.
For a reproducible accuracy dataset record N controlled passages and correct single events,
then accuracy = correct events/N ×100%; report false counts separately. No measured accuracy is claimed.

## Sensor and rail test points
TP1 VUSB; TP2 VBAT; TP3 VSYS (not +5V); TP4 +5V (nominal 5.2V from module);
TP5 GND; TP6/7 outside trig/echo; TP8/9 inside trig/echo; TP10 RESET.
Use Test_Point_Reference.csv for expectations.
