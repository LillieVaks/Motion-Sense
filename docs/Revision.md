# Rev G integration notes

The [submitted snapshot](history/as-submitted) retains the original schematic, Arduino sketch and the diagnostic reports reproduced before correction. Open the active project in the hardware folder for review.

- KiCad 10.0.8 flagged C7 pin 1 as disconnected. The routed pad was on /VUSB. A VUSB label at the free wire endpoint (124.46 mm, 35.56 mm) reconnects the schematic to that net. The PCB copper is unchanged. The local Motion_Sense symbol library came from the earlier Rev G project.
- The submitted LCD heading exceeded 16 characters. The current sketch uses “Motion Sense” on row one and the count on row two. The pin table describes the reset-default state of unused digital inputs.
- The fabrication folder contains a fresh export of the submitted PCB, with plated and nonplated drills separated. Superseded VENRA exports and KiCad session files are excluded.
- The prototype sketches were transcribed from slides 12–14. Each sketch runs independently on the Arduino Uno. The Rev G wiring and timing are different.
