# User guide | Motion Sense Rev G

## What Motion Sense does
Motion Sense estimates the number of people inside a room by detecting the order in which two ultrasonic sensors are activated. It is intended for a single indoor doorway, with one person passing at a time.

For Rev G: With the display facing the operator, mount two
HC-SR04 modules so a person entering crosses the OUTSIDE zone first, then the INSIDE zone.
On exit the order reverses. One person should pass at a time. The LCD shows the current count;
green pulses for an entry and red pulses for an exit. It is not approved as a safety or occupancy compliance device.

```
                         WALKING DIRECTION
Outside corridor         A -> B              Inside room
                     [J2 / A] [J3 / B]
                          |       |
                 4-wire harnesses (one each)
                          |       |
         LCD (DS1) ---  Motion Sense Rev G  --- ISP J1 (technician only)
               +/- --- SW1/SW2 | D1/D2 LEDs
                             U2 header
                         PowerBoost 1000C
                  J5 USB-C (5 V)  J4 protected 1S cell
```

## External wiring (power off)
Use the final schematic, pin map and pad-one indicators; match module labels, not assumptions about connector orientation.
Do not reverse polarity, connect hot, or use arbitrary pin-compatible modules.

| Interface | Pin-by-pin connection |
|---|---|
| J2 OUTSIDE and J3 INSIDE | 1 VCC, 2 TRIG, 3 ECHO, 4 GND. Connect each to named pin on its HC-SR04. |
| DS1 LCD | 1 GND, 2 +5 V, 3 VO (contrast), 4 RS, 5 R/W (GND), 6 E, 7–10 NC, 11–14 D4–D7, 15 A (through carrier R4), 16 K (GND). Check exact display. |
| U2 (PowerBoost harness) | 1 BAT, 2 USB, 3 EN NC, 4 GND, 5 regulated 5 V OUT, 6 VS, 7 LBO NC. Match named pads on external module. Do not confuse VS with 5 V. |
| J4 battery | 1 BAT+, 2 GND; protected 1S rechargeable LiPo only after cell rating and polarity verified. |
| J5 USB-C | Dedicated regulated 5 V supply, ≥2 A (3 A preferred); power only, not programming. Never simultaneously power module microUSB. |
| J1 ISP (technician) | 1 MISO, 2 VCC, 3 SCK, 4 MOSI, 5 RESET, 6 GND. Match target power/reference. |

## Operate after successful physical qualification
1. Ensure the room is empty or manually set the current count after powering on. Confirm the modules are installed
   on their respective sides and sensor windows unobstructed. A count of zero is not proof the room is empty.
2. Power using qualified battery/module/adapter per the wiring above. The LCD starts at zero. Adjust RV1 for contrast
   with a suitable insulated tool, if needed. The default 45 cm detection threshold and 55 cm release threshold require
   calibration to the actual entrance.
3. Pass through individually. Outside-then-inside increases the count; green LED indicates entry for 2 s.
   Inside-then-outside decreases the count (never below zero); red LED indicates exit for 2 s.
4. If the display differs from a verified manual count, press SW1 once for +1 or SW2 once for -1.
   Holding a button does not repeat; simultaneous presses are ignored. Count is capped at 9999.
5. Disconnect USB and battery for servicing or extended storage. Count resets on power loss; reconcile manually.

## Troubleshooting
- No display: turn off; inspect DS1 pin 1, backlight resistor, supply, RV1 and firmware/ISP.
- Count reversed: disconnect power and verify J2 outside vs J3 inside position.
- Missed/double counts: verify side by side passage is not occurring, spacing/threshold, orientation,
  cable continuity and sensor echo; test one sensor at a time and adjust firmware only after logging observations.
- Red/green dark: check LED polarity, R1/R2, supply, MCU pins A4/A5, and LED pulse timing.
- Hot components, unstable voltage, damaged cell or unusual odor: disconnect safely and stop use; have lab staff inspect.
