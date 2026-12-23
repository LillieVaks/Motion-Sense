# Updated project definition | December 21, 2026
Original: September 9, 2026, "ECET 230 - Project Definition," Kiymora Thompson; see the [original project definition](history/Original_Project_Definition_2026-09-09.pdf).

**Product:** Motion_Sense (Motion Detector Alert System / Motion Sense).
**Purpose:** Monitor a single indoor doorway and estimate the number of occupants, supporting event and room operations.
**Users:** Venue staff or room monitors; educational prototype, never a sole safety, evacuation or capacity control.

## Original project goals (verbatim)

From the September 9 project definition:

- A system that detects when people enter or leave a room or a certain area
- The system keeps track of how many people are currently inside the room or area
- Count how many people are inside a room
- Detect when a person is entering or leaving
- For someone who works in event planning, they would use this device to keep track of room occupancy so it doesn't get crowded.
- Use a microcontroller
- Keep count from going below zero
- Increase and decrease the count when someone leaves or enters
- Display the current number of people in the room or area

Original acceptance: “Correctly detects people coming and going” and “Updates the count within a second”. The latter is an original target, not a measured Rev G result.

The original concept used optional buzzer and full-room indication; the [design history](history/Original_Project_Notes.md) separates those goals from the current implementation.

## Scope and acceptance
- Directional entry and exit using two spatially offset HC-SR04 modules; outside followed by inside = entry, reverse = exit.
- Count must never be negative; starts at zero and displayed continuously. Manual up/down correction via buttons.
- Target display update within one second of a complete valid passage, from original definition; verify with measured tests.
- Green LED for entry, red for exit (two seconds); not a capacity alarm in Rev G.
- Automatic monitoring while powered; no camera, identity collection, or network needed.
- One person at a time, single indoor opening, stable sensor mounting, no obstructions, normal room conditions.
- Limitations: group/side-by-side passages, turnaround, blockage, missing echo, unrelated sequential motion,
  resets and changing doorway distance may cause under-/overcounting. No persistent storage or automatic capacity alarm.

## Architecture and deliverables
ATmega328P DIP-28/16 MHz custom carrier; external PowerBoost 1000C and 1S protected battery, USB-C power-only input,
parallel LCD1602, sensor headers, two buttons, red/green LEDs, ISP, and test points.
Deliverables: reproducible KiCad project, manufacturing files, BOM, documentation, firmware,
physical validation protocol and revision history. Original planned PIR concept superseded by two ultrasonic sensors.
Future: qualify on-site accuracy, improve group-pass/turnaround logic, add configurable capacity warnings and persistence.
