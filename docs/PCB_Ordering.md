# PCB ordering and assembly
**Status: fabrication hold**. Export files exist; no supplier order or physical board is confirmed.

The final report explains the layer choice: “We selected two copper layers to provide routing space for the microcontroller, display, sensors and power connections without the cost of a multilayer board.”

## Bare-board quote settings
- 92 x 74 mm, 2-layer, FR-4, nominal 1.6 mm, 1 oz copper (both sides).
- Green solder mask, white silkscreen, ENIG; standard routed outline (proposed settings from the final report).
- Four 3.2 mm nonplated mounting holes; plated through holes and USB connector plated slots.
- Electrical test requested; standard tolerances; select bare board only (no assembly/stencil).
- 7 layer files: GTL/GBL copper, GTS/GBS mask, GTO/GBO silk, GM1 board edge;
  separate PTH and NPTH metric Excellon drill files, Gerber job file.
- Paste layers not used for the hand-assembled board. If a stencil is requested, generate paste separately.

## Order procedure
1. Open the editable KiCad project, confirm DRC and board/connector fit; inspect Gerbers in Gerber Viewer.
2. Zip only the freshly exported files in fabrication/current/ (not reports, drill maps, BOM or KiCad sources).
3. Compare quotes from JLCPCB (https://jlcpcb.com/), PCBWay (https://www.pcbway.com/), or other course-approved fabricator.
   Review total cost, lead time, drill handling, ENIG finish and delivery; no quoted prices are represented as current.
4. On the fabricator preview verify outline 92 x 74 mm, layer alignment, 4 NPTH holes, plated slots, front/back
   copper, silk and mask. Resolve DFM warnings before approving.
5. Review BOM.csv; buy listed exact parts or documented equivalent parameters/footprint,
   plus sensors, LCD, PowerBoost module, qualified battery, USB adapter, harnesses and mounting hardware.
6. **Do not order until the external-module exception is confirmed, actual LCD/sensor supply tolerance and footprint
   compatibility are verified, and cell charging/discharge and polarity are qualified.** Assemble/test only after review.

The prior Rev G independent export audit found 7 layers, a closed 92 x 74 mm outline, correct drill registration
and four 3.2 mm mounting holes. The cleaned board was exported on December 22, 2026; vendor DFM and physical review are still pending.
