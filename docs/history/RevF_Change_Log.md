# Engineering change log – Rev F audited release

| Area | Original photo / earlier revision | Audited implementation |
|---|---|---|
| Architecture | DIP-28, 16x2 LCD, HC-SR04 x2; older alternatives exist | Preserve photographed component architecture and exact DIP physical pin mapping; no unapproved OLED/TQFP swap |
| Supply | PowerBoost in photo, substituted discrete circuit in Rev E | Preserve Adafruit 1000C restored in baseline Rev F; explicit accessible VS and all module connections; wired carrier jumper interface documented |
| USB | 2-pin input / charging notes | Actual power-only 6-contact USB-C connector, separate CC resistors, dedicated adapter restriction, no dual-input use |
| Clock | Detached XTAL labels / 22pF | Direct pin9/10 wiring preserved; selected 12pF CL crystal, calculated 18pF C0G each, direct local ground |
| Power distribution | Separate labeled bypass section | Direct local VCC/AVCC and clock bypass; common rails; C15 added local MCU bulk; C9–C12 added outside/inside sensor bypass |
| Reset and ISP | Separate labels | Direct wires to MCU, pull-up, ISP and TP10 |
| LCD | Parallel 4-bit, uncertain backlight | Direct data/control wiring, contrast and RW grounding, defined E state using new R7 pulldown, R4 provisional pending exact module |
| Sensors | Labels with no diagnostics | Direct signal paths to MCU and test points, R8/R9 startup trigger pulldowns, local bypass |
| Buttons | Switch alone | Preserve external 10k pullups and 100nF RC debounce, direct continuous wiring |
| LEDs | Current limiting 220Ω | Direct current path, correct polarity, calculated nominal/worst illustrative current |
| Test points | Not in photographed schematic | All ten actual TP symbols and through-hole loop footprints; TP3 mapped to exposed VS |
| Libraries | External footprint references / project baseline | Bundle project-local symbol and footprint libraries; pad identities independently audited |
| Firmware | Earlier Arduino prototype conflicts with photographed LCD mapping | Explicit DIP pin table and header with remapping guidance; no claim of firmware build |
| Validation | Earlier ERC alone insufficient | Current ERC, netlist exhaustive endpoint comparison, label-removal check, pad-number audit, visual PDF inspection, BOM, power budget, hardware uncertainties |
