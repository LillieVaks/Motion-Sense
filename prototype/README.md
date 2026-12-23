# Arduino Uno experiments

Use each folder as a separate sketch. These are formatted transcriptions from [midterm slides 12–14](../docs/history/Prototype_Slides.pdf). The Uno pin assignments differ from the Rev G PCB.

1. **Display** prints two startup messages with RS, E and D4–D7 on digital pins 7–12.
2. **Distance** reports centimeters or missing echoes at 9600 baud. Outside trigger/echo use D2/D3 and inside use D4/D5.
3. **Direction** uses the same sensors to log entry and exit. The serial sketch has no LCD or LED output. Its timeout is checked after the second sensor condition, so a late trigger can still count on the first iteration past 2.5 seconds. Rev G checks elapsed time first.
