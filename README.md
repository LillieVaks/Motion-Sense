# Motion Sense

**Bidirectional occupancy motion sensor** · NJIT ECET 230 · Fall 2026

[Design decisions](docs/Design_Decisions.md) · [Schematic](visuals/Motion_Sense_RevG_Schematic.pdf) · [Bill of materials](hardware/BOM.csv) · [Firmware](firmware/Motion_Sense) · [Test plan](docs/Testing.md)

![KiCad render of the two-layer Rev G carrier, showing the unpopulated board](visuals/RevG_3D.png)

A single motion sensor can tell us someone moved near a doorway. To tell which way they walked, we placed one ultrasonic sensor on each side. Motion Sense uses the order of the two detections to update a local count without recording images or identifying visitors.

> **Rev G · Engineering review**  
> The team demonstrated directional counting on a breadboard. The custom board passes the configured KiCad checks. Assembly, calibration and physical acceptance tests remain open.

## One doorway, two directions

| First detection | Second detection within 2 s | Result on the LCD | Indicator |
| --- | --- | --- | --- |
| Outside · J2 | Inside · J3 | Increase by one, up to 9,999 | Green for 2 s |
| Inside · J3 | Outside · J2 | Decrease by one, stopping at zero | Red for 2 s |
| Both together or an incomplete crossing | No valid sequence | Keep the current count | No new pulse |

The controller alternates pings every 60 ms. A zone activates at 45 cm or closer and clears above 55 cm. Two consecutive readings must agree before a zone changes state. After a passage, both zones must clear before another count. These distances are starting values for calibration.

**Try an example.** Start at 12. Walk in and pause under the inside sensor. The display changes to 13 and stays there while the doorway is blocked. Clear both sensors, then walk out. The count returns to 12.

## Explore the board

| [Copper and silkscreen](visuals/RevG_Layout.svg) | [Full schematic PDF](visuals/Motion_Sense_RevG_Schematic.pdf) |
|:---:|:---:|
| ![PCB layout](visuals/RevG_Layout.png) | ![Rev G schematic overview](visuals/RevG_Schematic.png) |

Open [Motion_Sense_RevG.kicad_pro](hardware/Motion_Sense_RevG.kicad_pro) in KiCad 10. Keep the local symbol and footprint libraries beside the project.

| Subsystem | Rev G implementation | Reference |
| --- | --- | --- |
| Controller | ATmega328P-PU, DIP-28, 16 MHz external crystal | [MCU pins](hardware/MCU_Pin_Assignments.csv) |
| Interface | Parallel LCD1602, two correction buttons, two LEDs | [Wiring and operation](docs/User_Guide.md) |
| Sensing | Two external HC-SR04 modules | [Counting logic](firmware/Motion_Sense/Counter.h) |
| Power | USB-C power input and external PowerBoost 1000C interface | [Test points](hardware/Test_Point_Reference.csv) |
| Fabrication | Two copper layers, 92 × 74 mm, nominal 1.6 mm FR-4 | [Ordering notes](docs/PCB_Ordering.md) · [Gerbers and drills](fabrication/current) |

## From VENÉRA to Motion Sense

1. **September · Define the problem.** The [project brief](docs/Project_Definition.md) called for a count that updates within one second. Our [original design decision document](docs/history/Design_Decisions_September.pdf) proposed PIR sensing and an I²C LCD. A single PIR event left direction unresolved.
2. **October · Test the sequence.** We tested the LCD and distance readings separately before combining the two sensing zones. The [midterm slides](docs/history/Prototype_Slides.pdf) and [three Arduino sketches](prototype) document the 30 cm threshold, 2.5 s timeout and intermittent hardware issues.
3. **December · Integrate the controller.** Rev G moved to a standalone microcontroller, added manual corrections and separated the [hardware interface](firmware/Motion_Sense/Motion_Sense.ino) from the counting logic. See the [revision notes](docs/Revision.md) and [early block diagrams](docs/history/Original_Project_Notes.md).

## Reproduce the checks

Run the following from the repository root with a C++11 compiler, KiCad 10 and Python 3.

```sh
sh tests/check_release.sh
python3 tests/check_documentation.py
```

| Evidence | Result |
| --- | --- |
| [Counter and simulated sketch](verification/Host_Tests.txt) | Passed, including timeouts, held sensors, rollover and button debounce |
| [Electrical rules](verification/ERC.txt) | 0 errors and 0 warnings |
| [Board rules and schematic parity](verification/DRC.txt) | 0 violations, 0 unconnected pads and 0 parity issues |
| [Documentation audit](verification/Documentation_Audit.txt) | 50 component references and 28 MCU pins matched |

For the AVR build, follow [firmware setup](firmware/README.md). Use J1 for ISP programming. J5 supplies power only.

**Bench work still needed.** Verify the power module, connector orientation and display fit before fabrication. Test single-file traffic and closely spaced visitors separately. A missing echo looks like a clear zone, and two people walking together may produce one count. The count resets when power is lost.

---

**Team** · Gabriel Huayunga Navarro · Kiymora Thompson · Lillie Vaks  
New Jersey Institute of Technology · ECET 230
