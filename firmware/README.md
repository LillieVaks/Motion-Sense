# Firmware build and program instructions

Target: ATmega328P-PU at 16 MHz external crystal, Arduino Uno pin definitions.
Source is the new Rev G integration implementation, not the original October breadboard sketch.
Use AVR Boards 1.8.6 and LiquidCrystal 1.0.7 (standard four-bit LCD library).
Run `sh firmware/build.sh` from the repository root after installing the core and library; Arduino IDE Verify should produce a successful AVR build.
Record its output and compiler version in verification/. Host build is not that build.

Use J1 2x3 ISP: 1 MISO, 2 target VCC, 3 SCK, 4 MOSI, 5 RESET, 6 GND.
USB-C J5 supplies power only; there is no USB serial bridge.
Select the actual programmer (e.g. USBasp if compatible); set target power appropriately, never
connect two power supplies. With a factory-fresh chip, verify clock and BOD fuse settings for a
16 MHz external crystal and the actual programming workflow; Arduino Uno "Burn Bootloader"
configures board fuses, but only do so with correct programmer, verified rail and installed crystal.
Use Sketch > Upload Using Programmer (or the equivalent Arduino CLI upload with the chosen programmer).
A factory default MCU does not run at 16 MHz until configured; incorrect fuses can prevent programming.
Do not program an unpowered/overvoltage board. For bench bring-up, use the isolated 5.0 V setup
in docs/Testing.md and an ISP that senses the target supply.

Constants: 45 cm detect, 55 cm release, 60 ms spacing between alternating trigger starts,
25 ms echo timeout, two consecutive samples for a state transition, 2 s sequence window,
30 ms button debounce, 2 s event LED indication. These are initial design settings, not calibrated results.
Tune on the real doorway and repeat the full test sequence. The LCD shows 0 to 9999, not a certified
capacity limit; the count resets to 0 after power interruption. Two simultaneous active zones at idle
are rejected; the count is locked until both zones clear after a decision. Two unrelated detections
within 2 s may still count; single-file use and sensor placement are mandatory. No echo is treated
as clear and cannot distinguish an unplugged sensor; inspect and test both sensors at startup.
