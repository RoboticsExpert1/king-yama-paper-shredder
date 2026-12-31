# King Yama Paper Shredder (two-stage, 3D printed, Arduino Uno, 28BYJ-48)

[English](README.md) | [한국어](README.ko.md)

[![Watch the build video](https://img.youtube.com/vi/iL96nLNvyPU/maxresdefault.jpg)](https://youtu.be/iL96nLNvyPU)

[![The printed shredder pulling in a sheet with the hand crank](docs/operation.gif)](https://youtu.be/iL96nLNvyPU)

A desktop paper shredder with the face of King Yama, the judge of the underworld in Korean folklore. I designed it with an AI (Claude Opus) and then gave the shredded paper to another AI to see if it could read it. It is fully 3D printed and runs from a hand crank or a small stepper motor that you control with your palm.

- 52 STL files, 84 printed pieces, about 975 g of PLA
- Paper: one sheet at a time, A4 cut in half lengthwise (105 x 297 mm)
- 73 M4 bolts, 13 688 bearings, no nuts and no glue

| | |
|---|---|
| Video | https://youtu.be/iL96nLNvyPU |

> **Audio and subtitles in 21 languages.** In the video settings, pick your language under Audio track, or turn on CC for subtitles: Korean, Dutch, German, Russian, Vietnamese, Bengali, Spanish, Arabic, English, Ukrainian, Italian, Indonesian, Japanese, Chinese (Traditional), Thai, Turkish, Portuguese, Polish, French, Filipino, Hindi.

> **Video and written guide.** The video shows the parts, assembly, wiring and code. The same steps are written here: [Printed parts](#printed-parts) · [Purchased parts](#purchased-parts) · [Wiring](#wiring) · [Firmware](#firmware) · [Assembly](#assembly)

> ⚠️ **Keep fingers, hair and neckties away from the rollers and hooks.** Unplug the power before cleaning. If paper jams, do not force it: turn the crank backwards.

## What's in this repo

| Path | Contents |
|---|---|
| [3D Model/STL/](3D%20Model/STL) | 52 STL files, already in print orientation |
| [English/](English) | **English version**: code comments and serial messages in English (everything below is inside it) |
| [한국어/](한국어) | The same files in Korean |
| [English/firmware/PaperYama/](English/firmware/PaperYama) | Arduino sketch |
| [English/BOM.md](English/BOM.md) | Full parts list: bolts, bearings, electronics, every printed part |
| [docs/](docs) | Images used in this README |

## How it works

![Cutaway view: two rollers tear the paper, the hooks below tear the pieces again](docs/cutaway.gif)

1. **Stage 1.** Two rollers with seven toothed discs each turn towards each other and tear the sheet. Combs between the discs keep paper from wrapping around them.
2. **Stage 2.** The pieces fall onto a shaft with 21 hooks. The hooks pass between two fixed combs and tear the pieces again.
3. **Bin.** Everything drops into the bin in the belly.

The motor drives the rollers through a 100:1 gear train. A lever on the left side swings the motor gear out of mesh, and then you can turn the crank by hand.

![The lever swings the motor gear in and out of mesh](docs/lever.gif)

## Printed parts

All STL files are already in print orientation. `x7` or `x21` in a file name means print that many; print the rest once. Quantities and colours are in [English/BOM.md](English/BOM.md).

I printed everything in PLA on a Bambu Lab P2S (0.4 mm nozzle): 12 plates, about 36 hours. The longest part is 197 mm and the tallest is 160 mm.

| Parts | Layer | Walls | Infill |
|---|---|---|---|
| Shafts 01, 02, 12, 15, 17 | 0.2 mm | 3 | 15% |
| Hook shaft 40 | 0.2 mm | 3 | **100%** |
| Tear discs and sync gears 03 to 06 | 0.24 mm | 3 | 15% |
| 30T gear 07 | 0.24 mm | 4 | 25% |
| Pinions 13, 26, 45 | 0.24 mm | 4 | **100%** |
| Hook discs 41, 56T gear 44 | 0.24 mm | 3 | **100%** |
| Combs 10, 11, 42, 43 | 0.24 mm | 2 | 8% |
| Frame 19, 20, 21, 23, 24, 25 | 0.24 mm | 2 | 10% |
| Face and throat 29, 30, 32, 33, 47 to 57 | 0.24 mm | 2 | 4 to 6% |
| Yoke 58 | 0.24 mm | 3 | 15% |
| Everything else | 0.24 mm | 2 | 10% |

- **Supports:** automatic, but switch them **off** for the walls (19, 20), the throat (29) and the bin (23).
- Use the Arachne wall generator for the throat (29) and the bin (23).
- Print the shafts, discs and gears first. You can test stage 1 with the crank before you print the face.
- Bolts go straight into 3.65 mm holes in the plastic. Stop as soon as the head touches, or the thread strips.

## Purchased parts

| Item | Qty |
|---|---|
| M4x10 bolt (head up to 6.5 mm) | 56 |
| M4x12 bolt | 10 |
| M4x6 bolt | 7 |
| 688 bearing (8 x 16 x 5 mm) | 13 |
| 28BYJ-48 stepper motor (5 V) + ULN2003 driver | 1 |
| HC-SR04 ultrasonic sensor | 1 |
| Arduino Uno | 1 |
| Breadboard and jumper wires | 1 set |
| 5 V supply, 1 A or more | 1 |

If you only want the hand crank, you can leave out the electronics.

## Wiring

![Wiring order: sensor, Uno, driver, motor, power](docs/wiring.gif)

| Connection | Pins |
|---|---|
| HC-SR04 | TRIG to D6, ECHO to D7, VCC to 5V, GND to GND |
| ULN2003 | IN1 to IN4 to D8 to D11 |
| Motor | plug into the ULN2003 board |
| Motor power | separate 5 V supply (1 A or more) to the ULN2003, not from the Uno |
| Ground | connect the GND of the supply and the GND of the Uno |

The Uno and the driver sit on a breadboard outside the body. The motor cable leaves through the lower hole in the left wall, the sensor cable behind the head.

## Firmware

Open [English/firmware/PaperYama/PaperYama.ino](English/firmware/PaperYama/PaperYama.ino) in the Arduino IDE, choose Arduino Uno and upload. No libraries are needed.

![Palm control: hand in front of the eyes, hand back, hand away](docs/palm_control.gif)

| Your hand | Shredder |
|---|---|
| Held 4 to 15 cm in front of the eyes for half a second | runs forward |
| Pulled back slowly | runs faster (fastest at 10 cm farther than where you started) |
| Taken away (beyond 30 cm) | turns back slowly for 30 seconds, then stops |
| Not there | motor off |

The values you may want to change are at the top of the sketch. If forward and backward are swapped, set `REVERSE` to `true`. If the motor only buzzes, raise `STEP_US`. The Serial Monitor (115200) shows the state, distance and speed.

## Assembly

![Assembly order](docs/assembly.gif)

Front means the side with the face. Left and right are as you look at the face: motor on the left, crank on the right. Numbers are the first two digits of the file names. Use M4x10 unless another length is given.

**Shafts**

1. Front roller: slide seven discs (03), the sync gear (05) and the clamp ring (08) onto shaft 01. Each disc fits only when its pin meets the hole in the next one. Fix the ring with M4x6.
2. Rear roller: 30T gear (07) first, then seven discs (04), the sync gear (06) and the cam ring (09) onto shaft 02. M4x6.
3. Push the pinion (13) onto shaft 12.
4. Slide 21 hooks (41) and the clamp ring (46) onto shaft 40. The hook stack should measure about 117.6 mm. M4x6.

**Body**

5. Press six bearings into the inside of each wall (19, 20) and one into the outside of the right wall.
6. Lay the left wall flat. Mesh the two rollers in your hands and set them in together. **The one notched tooth of gear 05 must sit between the two notched teeth of gear 06.**

   ![Match the notched teeth of the two sync gears](docs/sync_gears.gif)

7. Put in shaft 12 **first**, then push the rear comb (11) and the front comb (10) up from below. In any other order they do not fit.
8. Add the hook shaft, the fixed combs (43 rear, 42 front) and shafts 15 and 17.
9. Stand up the back plate (24), front grille (25) and throat (29). Lower the right wall on top and fix it with 14 bolts. Stand the body up and fix the left wall with 14 more.

**Face**

10. Jaw (30): tongue (49) from below with 2 bolts, tusks (48, 55) with 1 each, beard (47) with 2 **M4x12**. Push the jaw straight onto the front of the throat and fix it from below with 2 bolts.
11. Head (32): plug the sensor into the eyes from behind and close it with the eye clamp (38), 2 bolts.
12. Upper teeth (50) with the mustache (33) over them: 2 **M4x12** from inside the head.
13. Crown plate (54) onto the crown (53), 1 bolt. Crown onto the head, 2 bolts. Eyebrows (51, 52), 1 bolt each.
14. Bead curtain (57) onto the crown board (56), 2 **M4x12**. Board onto the crown from inside the head, 2 **M4x12**. You need a driver at least 150 mm long here.
15. Yoke (58) under the head, 4 bolts. Set the head on the body and fix it through each wall with 1 **M4x12**.

**Base and gears**

16. Base (21) between the walls, 4 bolts.
17. Left side: gears 14, 16 and 18 in this order, 1 bolt each. Fix the motor to its plate (27) with 2 **M4x6**, push on the motor pinion (26), then mount the plate and the lever (28) with 1 bolt each.
18. Right side: push the 56T gear (44) all the way onto the square end of the hook shaft and tighten the two **M4x6** set screws in turn. Pinion 45 and the crank (39), 1 bolt each.
19. Slide in the bin (23).

To use the crank, push the lever all the way over so the motor gear comes out of mesh.

## Limits

- **The motor is very slow.** At normal speed one turn of the rollers takes 8 minutes 32 seconds. For everyday use, turn the crank.
- One sheet at a time, 105 mm wide. I turned the crank too hard during filming and it broke.
- Stage 1 sometimes pushes a few pieces back up.
- This is a fun project, not a certified shredder. It has no security rating, so do not rely on it for sensitive documents.

## License

[LSC Personal Use License v1.1](LICENSE.en.md) (Korean original: [LICENSE](LICENSE)). Free for personal, non-commercial use. Company or institutional use, redistribution, and publishing content made with these files need prior written permission (section 3-1).

## Author

LEE SUCHEOL (이수철) · YouTube [@robotics_expert](https://www.youtube.com/@robotics_expert) · GitHub [RoboticsExpert1](https://github.com/RoboticsExpert1)
