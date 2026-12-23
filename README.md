# Motion Sense

**Bidirectional occupancy motion sensor · NJIT ECET 230 · Fall 2026**

[Development logbook](docs/Development.md) · [Design decisions](docs/Design_Decisions.md) · [Schematic](visuals/Motion_Sense_RevG_Schematic.pdf) · [Bill of materials](hardware/BOM.csv) · [Testing](docs/Testing.md)

Motion Sense estimates the number of people in an indoor room by monitoring a single doorway. Sensor A sits outside the door and sensor B sits inside. The order in which a person crosses the two sensing zones determines whether the count increases or decreases.

| **October 20 · Working prototype** | **December · Rev. G PCB design** |
|:---:|:---:|
| [![Arduino, breadboard, LCD and two ultrasonic sensors](visuals/October_Prototype.jpg)](visuals/October_Prototype.jpg) | [![KiCad rendering with the DIP controller, crystal, buttons and headers](visuals/Report_Isometric.png)](visuals/Report_Isometric.png) |
| Breadboard photograph from the midterm presentation | Isometric KiCad rendering from the final report |

## User documentation

| Detection sequence | Direction | Occupancy |
| --- | --- | --- |
| A → B | Entering | Increase by one |
| B → A | Leaving | Decrease by one, down to zero |

The LCD displays the count and the LEDs indicate direction. SW1 adds one and SW2 subtracts one for manual corrections. The count resets to zero when power is cycled.

[External wiring and operation](docs/User_Guide.md) · [Arduino prototype programs](prototype) · [Rev. G firmware](firmware/Motion_Sense)

## Development logbook

| Date in 2026 | Activity and result |
| --- | --- |
| September 9 | Defined the room occupancy counter and the one-second update objective. |
| September 15 | Selected the Arduino UNO, PIR sensor, I²C LCD, LEDs, pushbutton and USB power for the initial concept. |
| October 20 | Demonstrated directional counting with two HC-SR04 sensors, the LCD and green LED. |
| December 1 | Explored the ATmega328P-AU and SH1106 OLED. |
| December 8 | Used the DIP ATmega328P-PU and LCD1602 in Rev. F. |
| December 12–21 | Reviewed footprints, clearance and routing and exported Rev. G fabrication files. |
| December 22 | Corrected the C7 connection, restored the symbol library and repeated the KiCad checks. |

**[Open the illustrated logbook with the original block diagrams, prototype tests and design revisions](docs/Development.md)**

## KiCad project

The standalone two-layer PCB uses an ATmega328P-PU, a 16 MHz crystal, a parallel 16 × 2 LCD, two external HC-SR04 sensors, two pushbuttons, LEDs and a wired PowerBoost interface. Ten test points and the ISP header support testing and programming.

| [PCB layout](visuals/RevG_Layout.svg) | [Schematic PDF](visuals/Motion_Sense_RevG_Schematic.pdf) |
|:---:|:---:|
| ![Routed board layout](visuals/RevG_Layout.png) | ![Rev G schematic](visuals/RevG_Schematic.png) |

[KiCad source and libraries](hardware) · [Test points](hardware/Test_Point_Reference.csv) · [Gerbers and drills](fabrication/current) · [Ordering instructions](docs/PCB_Ordering.md)

## Testing and results

The October prototype demonstrated directional counting. The corrected Rev. G schematic had [zero ERC errors or warnings](verification/ERC.txt). The PCB had [zero DRC violations, unconnected pads or schematic parity issues](verification/DRC.txt).

Physical testing of the final PCB remains open. The one-second update time is a project objective. Battery operation, assembly and group passage still require verification.

---

**Gabriel Huayunga Navarro · Kiymora Thompson · Lillie Vaks**  
New Jersey Institute of Technology · ECET 230
