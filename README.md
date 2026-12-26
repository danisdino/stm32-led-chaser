# STM32 LED Chaser: my first KiCad project

A tiny board with a bare STM32, four LEDs and two buttons. I routed it by hand and designed a case for it in SolidWorks.

![3D render of the board](images/board.jpg)

**Status:** The design is done and KiCad shows 0 DRC errors. I haven't ordered, built or tested the board yet.

## What's on it

| Part | Job |
|---|---|
| STM32F103C8T6 | microcontroller |
| USB-C connector | power only, 5 V |
| AP2112K-3.3 | turns 5 V into clean 3.3 V |
| Active 8 MHz oscillator | clock |
| 4 LEDs + 1 power LED | light show and power indicator |
| 2 buttons | RESET and USER |
| 5-pin SWD header | programming |

It's 40 × 20 mm, 2 layers, 1.6 mm thick, with 33 parts. The small ones are 0402.

![Schematic](images/schematic.png)

## What it does

There are two sketches for the Arduino IDE (with STM32duino):

- **`firmware/led_chaser`**: The four LEDs light up one after another. Hold USER and it speeds up.
- **`firmware/led_effects`**: Six effects. Short press on USER for the next effect, long press to change the speed.

| No. | Effect |
|---|---|
| 1 | Chaser |
| 2 | Back and forth |
| 3 | Chaser with a fading tail |
| 4 | Alternating blink |
| 5 | Binary counter, 0 to 15 |
| 6 | Fill up, then empty |

Both compile for the STM32F103C8. They haven't run on real hardware yet.

| Function | Pin |
|---|---|
| LED 1 to 4 | PA8, PB15, PB14, PB13 |
| USER button | PB12 |
| SWDIO / SWCLK | PA13 / PA14 |

## How I got here

1. **Learned KiCad:** I started from zero. The task was to get a microcontroller onto my own board.
2. **Schematic:** Claude (AI) drew it from our requirements. I rearranged it, and a colleague and I corrected it several times.
3. **Placed the parts:** caps right next to their pins, connectors at the edge.
4. **Routed the board:** by hand on two layers, with a ground plane and vias.
5. **Fixed the errors:** until the DRC was down to 0.
6. **Cleaned up:** cut the board down to 40 mm, removed vias it didn't need, redid the labels.
7. **Built the case in SolidWorks:** bottom, lid with a light bar for the LEDs, buttons, then checked it all as an assembly.

## What we had to fix along the way

The AI's first draft looked neat, but it wasn't usable. Here's what changed:

| Before | After | Why |
|---|---|---|
| No power connector, 3.3 V came from nowhere | USB-C connector and an LDO | The board can't run on its own without a supply |
| No reset button, no reset on the SWD header | RESET button, NRST goes to the SWD header too | The programmer can restart the chip |
| NRST only had a capacitor | Added 10 kΩ to 3.3 V | A solid level instead of relying on the chip's internal resistor |
| LDO enable pin wired directly | Goes through 10 kΩ | Clean level at power-up |
| Caps drawn on one shared line | Each cap has its own 3.3 V and GND | You can tell which cap belongs to which pin |
| PWR_FLAG in the middle of the circuit | Placed separately at 5 V and GND | It's only there for the rule check |
| Cap values picked by feel | Values from the datasheet, like 10 nF and 1 µF on VDDA, plus 100 nF on VBAT | The datasheet wins |
| Big crystal with two caps | Small active oscillator | Fewer parts, less space |
| Oscillator footprint didn't match the datasheet | Custom footprint that does | Otherwise the part won't solder right |
| 0805 parts | 0402 parts | Closer to the chip, easier to route |
| Button footprint missing in KiCad 10, USB shield not connected | PTS810 buttons, shield tied to GND | The AI had only checked against KiCad 7 |
| Awkward pins for LEDs and button | Moved to PA8 and PB12 to PB15 | Shorter traces |
| Case floor was 4.7 mm thick | 2 mm | The cut wasn't deep enough, so the board sat too high |

## What I learned

- Datasheet over gut feeling, for values and for footprints.
- Every supply pin gets its own cap, right next to it.
- Zero errors in the check doesn't mean the circuit makes sense. Have someone experienced look it over.
- AI saves a lot of work, but you have to check it just like anything else.

## Folders

| Folder | What's inside |
|---|---|
| main folder | KiCad project, open `STM32_LED.kicad_pro` (KiCad 10) |
| `docs` | schematic as PDF |
| `firmware` | the two LED sketches |
| `production` | parts list |
| `3d` | STEP file of the board |
| `libs` | custom footprints |

The SolidWorks files for the case aren't in here yet.

## Heads-up for programming

Some ST-Link clones put out 3.3 V on pin 1. If USB is plugged in, leave that pin disconnected.
