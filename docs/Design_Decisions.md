# Design decisions | Hardware and software
Design goal: reliable single-file directional counting while reducing implementation complexity and maintaining a reproducible carrier.
The Sept/Oct historical choices below come from the group documents; December decisions describe the selected Rev G architecture.
No performance superiority or unmeasured result is implied.

| Decision / goal | Alternatives considered | Selected option and rationale | Tradeoff / verification |
|---|---|---|---|
| Detect direction | Single PIR; dual PIR; camera; two distance sensors | Two HC-SR04 ultrasonic modules. Order of distinct zones encodes direction; distance threshold enables adjustable trigger; no imaging | Echo cross-talk, dead zones, simultaneous visitors; alternate pings and validate doorway |
| Controller | Arduino Uno/Nano; Raspberry Pi; bare ATmega | Arduino Uno prototype, then ATmega328P-PU DIP-28 at 16 MHz on custom board. Same instruction set/5V logic and easy socket/ISP assembly | Less compact than ATmega328P-AU TQFP-32; no built-in USB programming bridge |
| Display | I2C LCD backpack; 1.3 inch SH1106 OLED with AU branch; 4-bit parallel LCD | Rev F/G retains 16x2 HY1602E-compatible display with R/W grounded and 6 I/O signals; readable, familiar hardware, known mapping | More pins and wiring; verify exact module 5.2V compatibility and R4 backlight |
| Power | USB-only; discrete charger/boost; module-based | PowerBoost 1000C wired to U2 with J5 USB-C, J4 cell. Charging and boosting handled by mature external module | Not fully integrated, instructor approval required, nominal 5.2 V must be verified for every load |
| USB-C input | Legacy connector; USB-C PD or charge controller; 5V-only | 6-pin power-only USB-C receptacle with two independent 5.1k Rd resistors; dedicated regulated 5V adapter | No data or PD negotiation; do not connect both USB ports |
| Clock and reset | Internal RC; external crystal; external oscillator | 16MHz crystal, C4/C5 18pF C0G for 12pF CL estimate; reset 10k pull-up, ISP header | Verify fuse settings and oscillator start-up; short clock paths reduce parasitics |
| Rail quality | Single distant capacitor; distributed bypass | 100nF local VCC/AVCC and AREF bypass; local bulk at MCU/sensors; ground planes, TP1–TP5 | Confirm rail ripple and AVCC supply; nominal 5.2V module output is not proof actual limits satisfied |
| User correction | Reset only; automatic calibration; two buttons | SW1/SW2 external 10k pull-ups, 100nF RC, software 30ms debounce and active-low inputs | Manual correction requires accurate independent count, simultaneous press ignored |
| Indicator | Buzzer; steady LEDs; event LED pulse | Green for entry/red for exit, 220Ω each, 2s pulse; avoids audible disruption | Not a full-room alarm; 0805 orientation and current check |
| Layout | 4-layer or 2-layer; flying wires | 2-layer carrier 92 x 74 mm; 0.30mm signals, 0.65mm +5V, 0.70mm VBAT, 0.80mm VUSB trunk, 0.20mm clearance, both layers ground | 46 vias, local bypass, near-edge interfaces, four M3 holes; fit and manufacturing review pending |
| Firmware logic | Independently increment each sensor; delay-based; directional FSM | WaitClear, Idle, OutsideFirst, InsideFirst. Commit at second zone, lock until both clear; timeout and ambiguity rejection | A turn-around after both zones, missed echoes and separate events within timeout can miscount; physical tests needed |
| Sampling | Both sensors trigger simultaneously; sequential pings | Alternating pings 60ms apart, echo timeout 25ms, hysteresis (45/55cm) and two-sample qualification | 120ms per sensor; calibrate given traffic speed, sensors and room geometry |
| Software architecture | Monolithic loop; separate logic | Pure Counter/Zone/Button classes, hardware sketch and pin constants; C++11 test harness and Arduino core | Host tests pass; true AVR target build and flash remain required |
| State retention | EEPROM every event; network; volatile RAM | Count 0 at startup; 0–9999 saturation, operator correction, no writes/network | Loses count on power interruption; manually reconcile |

## Initial proof of concept (original report wording)

> Selected an Arduino UNO R3, HC-SR501 PIR motion sensor, red and green LEDs, a 16×2 I²C LCD, a momentary pushbutton, and 5 V USB power for a breadboard proof of concept. Can also be found in the original component-selection document.

The above is historical, not the final Rev G BOM. The [original diagrams and planning notes](history/Original_Project_Notes.md) show the progression to directional counting.

## Supporting engineering calculations
- LED estimate (green Vf≈2.1V): (5.2 − 2.1)/220 ≈ 14.1mA; red Vf≈2.0V: ≈14.5mA.
  Verify actual Vf, MCU current limits, and power; firmware lights one event LED at a time.
- Button RC: 10kΩ × 100nF = 1ms; 30ms software filtering handles mechanical bounce.
- Crystal load: CL≈(18pF×18pF)/(18pF+18pF)+3pF stray = 12pF; actual parasitic capacitance uncertain.
- Range: d(cm)≈pulse duration (μs)/58 for round trip at typical room temperature.
- Power budget (estimates, not readings): sensors 30mA, MCU 15mA, LCD/backlight 25mA,
  LED circuits up to 29mA (conservative simultaneous allowance), ≈99mA total.
  200mA design test load => 1.04W at 5.2V. With assumed 85% efficiency and 3.0V cell,
  estimated peak at this target = 1.04/(0.85×3.0) ≈ 0.41A; separately qualify 1A charge rating.
- PowerBoost uses external USB charging and load share; it is not a discrete on-board implementation.
- Schematic-to-board: 149 reference/pad identities matched in prior audit, 50 electrical footprints plus 4 holes.
  22 December repeat ERC/DRC/parity all zero; default ignored checks remain visible in reports.

## Sources
Original project definition, Sept 15 and Oct 14 team decisions, Oct 19 logbook, Oct 20 qualitative demonstration
(team confirmation), Dec 1 alternate hardware, Rev F and Rev G prior engineering documents in archive.
Manufacturer documentation: Microchip ATmega328P and AVR042; Adafruit PowerBoost 1000C product/pinouts/FAQ;
SparkFun HC-SR04 module; ECS 16MHz crystal candidate; specific part links in BOM.csv.
