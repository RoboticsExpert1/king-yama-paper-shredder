# King Yama: a 3D-Printed Two-Stage Paper Shredder (28BYJ-48, Arduino Uno)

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

> **Video and written guide.** The video shows how it was made, the assembly and how to use it. The assembly starts at **[11:16](https://youtu.be/iL96nLNvyPU?t=676)**. The rest is written here: [Printed parts](#printed-parts) · [Purchased parts](#purchased-parts) · [Wiring](#wiring) · [Firmware](#firmware) · [Assembly](#assembly)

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

- **Stage 1.** Two rollers with seven toothed discs each turn towards each other and tear the sheet. Combs between the discs keep paper from wrapping around them.
- **Stage 2.** The pieces fall onto a shaft with 21 hooks. The hooks pass between two fixed combs and tear the pieces again. Everything then drops into the bin in the belly.
- **Motor or hand.** The motor drives the rollers through a 100:1 gear train. Push the lever on the left side all the way over and the motor gear comes out of mesh. Then you can turn the crank by hand.

![The lever swings the motor gear in and out of mesh](docs/lever.gif)

## Printed parts

Printed on a Bambu Lab P2S with PLA, 0.4 mm nozzle, 0.24 mm layers (0.2 mm for the six `Shaft` files): 12 plates, about 36 hours. The longest part is 197 mm and the tallest is 160 mm. The files in [3D Model/STL/](3D%20Model/STL) are already in their print orientation.

| File | Qty | Colour | Walls | Infill |
|---|---|---|---|---|
| `01_Shaft_Front.stl`, `02_Shaft_Rear.stl`, `12_Shaft_I3.stl`, `15_Shaft_I2.stl`, `17_Shaft_I1.stl` | 1 each | black | 3 | 15 % |
| `40_Shaft_Hook_infill100.stl` | 1 | black | 3 | **100 %** |
| `03_Tear_Disc_Front_x7.stl` | 7 | red | 3 | 15 % |
| `04_Tear_Disc_Rear_x7.stl` | 7 | white | 3 | 15 % |
| `05_Sync_Gear_Front.stl`, `06_Sync_Gear_Rear.stl` | 1 each | black | 3 | 15 % |
| `07_Gear30.stl` | 1 | white | 4 | 25 % |
| `13_Pinion12_infill100.stl` | 1 | white | 4 | **100 %** |
| `26_Motor_Pinion_infill100.stl`, `45_Pinion14_infill100.stl` | 1 each | red | 4 | **100 %** |
| `41_Hook_Disc_x21_infill100.stl` | 21 | red | 3 | **100 %** |
| `44_Gear56_infill100.stl` | 1 | pink | 3 | **100 %** |
| `10_Comb_Front.stl`, `11_Comb_Rear.stl`, `42_Stator_Front.stl`, `43_Stator_Rear.stl` | 1 each | baby blue | 2 | 8 % |
| `19_Wall_L.stl`, `20_Wall_R.stl` | 1 each | baby blue | 2 | 10 % |
| `21_Base.stl`, `24_Back_Plate.stl` | 1 each | white | 2 | 10 % |
| `23_Belly_Bin.stl` | 1 | pink | 2 | 10 % |
| `25_Front_Grille.stl` | 1 | black | 2 | 10 % |
| `58_Yama_Yoke.stl` | 1 | baby blue | 3 | 15 % |
| `29_Throat.stl`, `30_Jaw.stl`, `32_Yama_Head.stl` | 1 each | red | 2 | 4 to 6 % |
| `33_Mustache.stl`, `47_Beard.stl`, `51_Brow_L.stl`, `52_Brow_R.stl`, `53_Crown.stl`, `56_Crown_Board.stl` | 1 each | black | 2 | 4 to 6 % |
| `48_Tusk_L.stl`, `50_Teeth_Upper.stl`, `54_Crown_Plate.stl`, `55_Tusk_R.stl`, `57_Bead_Curtain.stl` | 1 each | white | 2 | 4 to 6 % |
| `49_Tongue.stl` | 1 | pink | 2 | 4 to 6 % |
| `08_Clamp_Front.stl`, `09_Head_Cam_Clamp.stl`, `46_Clamp_Hook.stl` | 1 each | black | 2 | 10 % |
| `14_Gear48.stl`, `18_Gear60_18.stl`, `28_Mode_Lever.stl` | 1 each | red | 2 | 10 % |
| `16_Gear54_18.stl` | 1 | white | 2 | 10 % |
| `27_Motor_Swing_Plate.stl`, `39_Crank.stl` | 1 each | pink | 2 | 10 % |
| `38_Eye_Clamp.stl` | 1 | baby blue | 2 | 10 % |

- **Supports:** automatic, but switch them **off** for the walls (19, 20), the throat (29) and the bin (23).
- **Wall generator:** use Arachne for the throat (29) and the bin (23).
- **Print the shafts, discs and gears first.** You can test stage 1 with the crank before you print the face.
- **Bolts go straight into 3.65 mm holes in the plastic.** Stop as soon as the head touches, or the thread strips.

## Purchased parts

| Item | Qty |
|---|---|
| M4 x 10 bolt (head up to 6.5 mm) | 56 |
| M4 x 12 bolt | 10 |
| M4 x 6 bolt | 7 |
| 688 bearing (8 x 16 x 5 mm) | 13 |
| 28BYJ-48 stepper motor (5 V) + ULN2003 driver | 1 |
| HC-SR04 ultrasonic sensor | 1 |
| Arduino Uno | 1 |
| Breadboard and jumper wires | 1 set |
| 5 V supply, 1 A or more | 1 |

If you only want the hand crank, you can leave out the electronics.

Where each one goes is in [English/BOM.md](English/BOM.md).

## Wiring

![Wiring order: sensor, Uno, driver, motor, power](docs/wiring.gif)

| Connection | Pins |
|---|---|
| HC-SR04 → Uno | TRIG → D6, ECHO → D7, VCC → 5V, GND → GND |
| ULN2003 → Uno | IN1 → D8, IN2 → D9, IN3 → D10, IN4 → D11 |
| Motor (28BYJ-48) | plugs into the ULN2003 board |
| Motor power | separate 5 V supply (1 A or more) → ULN2003 |
| Ground | GND of the supply → GND of the Uno |

The Uno and the driver sit on a breadboard outside the body. The motor cable leaves through the lower hole in the left wall, the sensor cable behind the head.

⚠️ Do not power the motor from the Uno 5V pin. Use the separate 5 V supply.

## Firmware

Open [English/firmware/PaperYama/PaperYama.ino](English/firmware/PaperYama/PaperYama.ino) in Arduino IDE 2, choose **Arduino Uno** and upload. No extra library is needed.

![Palm control: hand in front of the eyes, hand back, hand away](docs/palm_control.gif)

| Your hand | Shredder |
|---|---|
| Held 4 to 15 cm in front of the eyes for half a second | runs forward |
| Pulled back slowly | runs faster (fastest at 10 cm farther than where you started) |
| Taken away (beyond 30 cm) | turns back slowly for 30 seconds, then stops |
| Not there | motor off |

- The values you may want to change are at the top of the sketch.
- `REVERSE`: set it to `true` if forward and backward are swapped.
- `STEP_US`: raise it if the motor only buzzes.
- Serial, 115200 baud: shows the state, distance and speed.

## Assembly

The video shows the assembly step by step: **[11:16 Assembly](https://youtu.be/iL96nLNvyPU?t=676)**

## Limits

- **The motor is very slow.** At normal speed one turn of the rollers takes 8 minutes 32 seconds. For everyday use, turn the crank.
- One sheet at a time, 105 mm wide. I turned the crank too hard during filming and it broke.
- Stage 1 sometimes pushes a few pieces back up.
- This is a fun project, not a certified shredder. It has no security rating, so do not rely on it for sensitive documents.

## License

[LSC Personal Use License v1.2](LICENSE.en.md) (Korean original: [LICENSE](LICENSE)). Free for personal, non-commercial use. You may freely publish videos, photos and posts of what you built if you link to the original YouTube video or channel and, if you changed anything, say what differs from the original (section 3-1). Commercial use, company or institutional use, and redistributing the files need prior written permission.

Contact: Lsc_robots@naver.com

## Author

LEE SUCHEOL (이수철) · YouTube [Roboticist Lee Sucheol (@robotics_expert)](https://www.youtube.com/@robotics_expert) · GitHub [RoboticsExpert1](https://github.com/RoboticsExpert1)
