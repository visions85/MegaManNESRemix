# Sheep Man (MM10), the boss

Code: `src/mm6_b10_sheep.h` (`T_SHEEP10`, `ai_sheep10`). All numbers are from MM10's DOL. Stage `MM6X_X9_MM10 + 4`, last restart page 27, boss room MM6 page $1C.

## Records and addresses

| What | Address |
|---|---|
| Class 1 index 7: record, init, run | $802F8C58, $800CDCC0, $800CDE74 |
| Intro / fight / fall back | $800CDF7C / $800CE2E4 / $800CF034 |
| Sparks / clouds | $800CE520 / $800CE97C (places $800CEAD0, directions $800CECD4) |
| Which line he hops to | $800CDAF4 |
| Weakness callback | $800CDA20 |
| Class 12 (what he makes): record | $802F8138 |
| - cloud, lightning (falling, hanging, on the floor) | $800CC0CC, $800CC940, $800CCBE8, $800CCDD0 |
| - puffs, wave spark, floor spark | $800CCE74, $800CCF10, $800CD094 |
| Flash on the floor (class E) | $800CB098 |
| Tables: hops, cloud places, directions, puffs, floor spark speed | $802F8CA8, $802F8CC0, $802F8198, $802F8218, $802F8240 |

**Class byte 6** (+8 of his hurt-box entry, `06000001`), so his row of the damage table is $802EB0B0. By weapon id: buster (0) 1, id 1 3, id 2 4,
id 11 2, id 14 2, id 17 2, id 18 **5**, id 21 2, the rest 1. Which weapon id 18 is was not looked up. No entry in `mm6_weak.c` was made.

## What he does

28 hits, touch 4 (2 as the cloud). Each turn he faces Mega Man, waits 31 frames, attacks, waits 6. Sparks 9 times in 16, clouds 7; the same
one counted a third time becomes the other.

- **Sparks**: 21 frames of discharge, a spark that flies in waves (4; two paths in turn, low and high), then up to three hops away from Mega Man
  ($155 / $300, $180 / $400, $199 / $640, gravity $40) to the next of two lines 80 px from the sides. Already past the last one: clouds at once.
- **Clouds (Thunder Wool)**: he jumps straight up ($780), charges in the air, becomes four clouds (2 damage, 6 hits each). One goes over
  Mega Man, one to a random place of each of three rows. They travel one after the other, then each sparks 31 frames and drops lightning (4)
  for 33 frames, with a 64 px spread on the floor, and bursts. The last one is himself: only it hurts him, and its lightning sends a spark
  both ways along the floor ($480). 3 hp lost there, or its end, and he is back and falls.
- **Superhero Mode** (MM10's Hard, difficulty byte 3): clouds 17 frames apart, not 31; the first cloud's lightning makes floor sparks too; every landing of a
  hop makes them; they go $400.

## Colours

Set $2F, 34 pictures. Colours 1 pink, 2 orange, 3 black, 5 white. Row 2 (black, pink, white) the wool; row 3 (black, orange, white) skin,
sparks, lightning.

## Differences from MM10

- MM6 runs the intro and steps his pose once in 4 frames: durations are divided by 4; the intro's discharge sound is not played.
- 64 sprites: while more than one cloud is out, lightning pieces, floor spread and flash are drawn on alternate frames (they always hurt).
- 13 objects at most: when all are in use a cloud's lightning, a piece of it or the floor sparks come late, until one is free. In Superhero Mode
  this happens in nearly every cloud attack: a lightning was seen up to about 20 frames late.
- The weakness reaction (breaks off what he does) comes from a hit of 4 hp or more, not from weapon id 11 with strength 6 or more.
- MM10's special shots that destroy his sparks do not; boxes are centred (1 to 3 px off); the random start value is the engine's, the odds MM10's.
- Easy Mode's numbers are left out.

## How to test

Restart on page 27, walk right through the doors; the fight starts at frame 3328 (`run.sh sheep ROUTE sheep 27 FRAMES EVERY OUT`,
`MM6_MM9_MODE=2` for Superhero Mode). `POKE 03E5 1B` refills Mega Man (not 1C), `POKE 03ED 00` leaves the boss one hit. `POKE 0574 11` is a buster
hit on him, also as the cloud; `0581` the first other cloud. The log has `[master]` lines: move 1 think, 2 rest, 3 sparks, 4 clouds, 5 fall; hops; the
clouds' places (row.column); each lightning.

The weakness reaction was seen with its limit set to 3 for one run (a full charge); no weapon does 4 to him yet.
