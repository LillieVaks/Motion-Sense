# Original project definition and planning

This page preserves the team's early thinking. The current [Rev G project definition](../Project_Definition.md), [wiring](../User_Guide.md) and [BOM](../../hardware/BOM.csv) supersede the early component plans.

## Original project definition

[September 9, 2026 — original project definition PDF](Original_Project_Definition_2026-09-09.pdf), credited to Kiymora Thompson.

> A system that detects when people enter or leave a room or a certain area

> For someone who works in event planning, they would use this device to keep track of room occupancy so it doesn't get crowded.

## Original concept illustrations and block diagrams

Extracted from the supplied *Final Report .docx.pdf*. These are original project planning visuals, not photos or schematics of the completed Rev G PCB.

![Original smart event counter concept](../../visuals/Original_Concept.jpg)

*Historical concept: originally considered PIR sensors, a buzzer, reset, and full-room indication. These are not all present in Rev G. Accuracy and capacity claims in the illustration are aspirational, not measured results.*

### Lillie's original block diagram

![Lillie's original project block diagram](../../visuals/Lillie_Block_Diagram.png)

### Kiymora's original block diagram

![Kiymora's original project block diagram](../../visuals/Kiymora_Block_Diagram.jpg)

## Original planning priorities

From the original final report:

> Battery life. The motion sensor/decision in our case is the most important. Identify criteria. Cost criteria are they conflicting

The original definition also specifies:

- Correctly detects people coming and going
- Updates the count within a second

The final implementation uses the order of two HC-SR04 ultrasonic detection zones, rather than the initial PIR concept. Battery runtime, full-room warnings, and the one-second acceptance target require further verification. The October 20 group prototype demonstrated directional counting, LCD and green LED qualitatively; it did not validate the current routed PCB.
