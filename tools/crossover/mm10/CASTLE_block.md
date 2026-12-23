# Block Devil (MM10 Wily 3, stage slot MM6X_X9_MM10 + 10, page 35)

Code: `src/mm6_c10_block.h` (the head comment has every number of the round).

## DOL
| what | where |
|---|---|
| class 1 index $12 | record $8030D3D8, init $80117570, run $80117758, states $8030D42C |
| states 0-4 | intro $80117868, gather $80117A9C, fight $80117DBC, scatter $801182B8, throw $80118620 |
| defeat | $8011897C; the parts' own $8011A0A0 |
| parts | record $8030D4E0, init $80118B3C, run $80118C20; variants: block $80119110, eye $801198A4, aimed shot $80119C2C, beam $80119EB8, lights $80119F08 |
| blocks' ways | points $8030D7D0, counts $8030D810, groups $8030D5D8, pictures $8030D870 |
| by difficulty | blocks' speed $8030D860, core's $8030D4B0, body's $8030D4A0, throw interval $8030D4D0, beams $8067B434, shots $8030D880 / $8030D890 |
| hurt and touch boxes | $8030D440 |
| damage row | class byte $0B: row index 10 of $802EAEA0 (22 words a row): buster 1, full charge 3, Thunder Wool's lightning (id 10) 3, Rebound Striker (id 11) 2, all else 1 |
| pictures | set $80 |

Superhero Mode is Hard (difficulty 3).

## Here
- The six floor cells are open in MM10's map. The stage is built with blocks there (block $261) and switch group `M10_SW_BLOCKS` (11) opens them.
  `block_tick10` (from `tick_wily3`) closes them on every other page and when Mega Man beams in.
- Resting blocks, body and flash are drawn into the background each frame, in a BG row the room does not use. The rest is sprites.
- State is in stage RAM bytes 1-15; byte 0 is the lift's.

## Differences
- The core waits at y 246 and 12 frames, MM10 at y 272 (MM6 y).
- After the defeat the floor is closed; MM10 leaves the holes.
- A scattered defeat bursts four blocks every 4 frames, and at most as many as there are free objects.
- The eye looks in 16 directions; the background blocks have three violets, white counts as the lightest.
- The body's touch boxes are four rows, not one a block.
- While the core charges at the top, part of the energy bars drops out (eight sprites a line).
- He has no row in the weakness chart (`mm6_weak_hit` knows no castle stage); the two weapons' damage is in `ai_block10`.

## Testing
`castle/run.sh block ROUTE wily10-3 35 ...` with `MM6_QA_BEAM=88:180`, energy held and `HOLD 0486 58` (x between the pits) shows a whole round in 3600 frames.
`MM6_MM9_MODE=2` for Hard; `MM6_WPN_MM10=1 MM6_WPN_FULL=1 MM6_WPN_EQUIP=62` (63) for the weapons.
