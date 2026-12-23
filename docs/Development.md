# Motion Sense · Development logbook

**ECET 230 · Fall 2026**  
[Project overview](../README.md) · [Design decisions](Design_Decisions.md) · [Testing](Testing.md)

## September 9 · Project definition

The original **Motion Detector Alert System** was designed to help event staff keep track of how many people are in a room. The count should increase when someone enters, decrease when someone leaves and update within one second.

[Original project definition](history/Original_Project_Definition_2026-09-09.pdf)

| Lillie’s block diagram | Kiymora’s block diagram |
| --- | --- |
| ![Lillie’s original block diagram](../visuals/Lillie_Block_Diagram.png) | ![Kiymora’s original block diagram](../visuals/Kiymora_Block_Diagram.jpg) |

*The team considered two block diagrams during project planning.*

## September 15 · Design decision document

We selected an Arduino UNO R3, an HC-SR501 PIR motion sensor, red and green LEDs, a 16 × 2 I²C LCD, a momentary pushbutton and 5 V USB power for the breadboard proof of concept. One question remained open. How could the system distinguish someone entering from someone leaving?

[Original design decision document](history/Design_Decisions_September.pdf)

## October · Component selection and breadboard integration

We tested the LCD and measured the distance from each HC-SR04 sensor before using the order of detection to determine direction.

| Prototype program | What we checked |
| --- | --- |
| [LCD display](../prototype/Display/Display.ino) | Display the two startup messages. |
| [Sensor distance](../prototype/Distance/Distance.ino) | Read both distances in centimeters through the Serial Monitor. |
| [Directional counting](../prototype/Direction/Direction.ino) | Increase the count for entry, decrease it for exit and wait until both sensors clear. |

## October 20 · Working team prototype

![Arduino Uno connected to a breadboard, two HC-SR04 modules, LCD and green LED](../visuals/October_Prototype.jpg)

*Breadboard photograph from the VENÉRA midterm presentation, slide 5.*

The team demonstrated the two sensors, occupancy count, LCD and green LED. The outside sensor followed by the inside sensor indicated entry. The reverse sequence indicated exit. The LCD sometimes failed to turn on and one sensor responded intermittently. We investigated the wiring and connections.

[Midterm code and test results, slides 12–15](history/Prototype_Slides.pdf)

## December 1 · Alternate schematic

We explored an ATmega328P-AU in a TQFP package with a 1.3-inch SH1106 OLED. The smaller controller and display introduced assembly and wiring trade-offs.

## December 8 · Revision F

We returned to the DIP ATmega328P-PU and LCD1602. The replaceable controller and familiar display interface supported the team’s priorities for fit and serviceability.

[Revision F change log](history/RevF_Change_Log.md)

## December 12–21 · Revision G layout and fabrication files

We reviewed the footprints, clearance and routing on the two-layer board. We exported the Gerbers and drill files and reviewed the order settings.

| [Routed PCB](../visuals/RevG_Layout.svg) | [KiCad rendering](../visuals/Report_Isometric.png) |
| --- | --- |
| ![Rev G traces and mounting holes](../visuals/RevG_Layout.png) | ![Isometric view of the DIP controller, headers, switches and crystal](../visuals/Report_Isometric.png) |

*The central DIP controller is replaceable. The crystal and decoupling components sit nearby. The USB-C connector and sensor and LCD headers are accessible at the edges.*

[Fabrication files](../fabrication/current) · [Ordering instructions](PCB_Ordering.md) · [Bill of materials](../hardware/BOM.csv)

## December 22 · Schematic and PCB review

A fresh check identified a mismatch at C7 and a missing symbol library. We restored the VUSB connection in the schematic, included the project library and repeated the checks.

[![Schematic overview](../visuals/RevG_Schematic.png)](../visuals/Motion_Sense_RevG_Schematic.pdf)

| Check | Corrected review candidate |
| --- | --- |
| [Electrical rules](../verification/ERC.txt) | 0 errors and 0 warnings |
| [PCB design rules](../verification/DRC.txt) | 0 violations and 0 unconnected pads |
| [Schematic and PCB parity](../verification/DRC.txt) | 0 issues |

[Revision notes](Revision.md) · [Original check reports](history/as-submitted)

## Individual contribution and group work

Kiymora worked on the physical wiring and hardware implementation. Lillie worked on documentation, alternative schematic designs and schematic corrections. The team considered component selection, power delivery, sensor connections and the transition from the breadboard to a standalone PCB. Following discussion with Professor Hansis, Lillie revised the KiCad schematic and electrical connections.

## Testing still required

The October demonstration established qualitative counting. Assembly, battery operation, timing and group passage remain unverified on the final PCB. The [testing document](Testing.md) includes the planned sequence of ten entries followed by ten exits and the one-second update objective.
