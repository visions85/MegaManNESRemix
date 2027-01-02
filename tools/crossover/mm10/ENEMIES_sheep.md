# MM10 enemies: Sheep Man's stage

Code: `src/mm6_e10_sheep.h` (the numbers and routine addresses are in each AI's comment). Normal difficulty.
"Seen" = in pictures of a run, at a real placement.

| id, name | what it does | set | class record | state / differences |
|---|---|---|---|---|
| 01050D00-3D CYBER_SPEACE_SET | groups of coloured blocks: Mega Man steps on one, the group blinks and vanishes; all are back when he starts again after a death | - (map cells) | $802F9880 | seen; see below |
| 01050800-03 BOONE_BLOCK | block n is there for 128 of every 256 frames, from frame 64 n | $20 | $802F6160 | seen, stood on, fell when it left; its black outline is in the finished picture only (`E10_MAPS`), the 8 black lines under it are left out |
| 01051603-05 RUNNER | treadmill: walking on it charges power for the steps near it | $68 | $8030ABE0 | seen; MM10 keeps the power for each area, here one set of bytes (only one area is ever near) |
| 01051600 / 01 RUNNER | step that folds out right / left while there is power | $68 | $8030ABE0 | seen, stood on; drawn in black, white and skin (the green and red light and the orange bar are lost); its box is 26 px, centred, for MM10's 20 px, 3 px off. Its top is on the 16 px row its place is in ($801080D4) |
| 01021800-03 RIDE_ZAKO | head on a tower of segments, sends waves; a dead segment drops the tower, another grows; it sinks under Mega Man | $36 | $802F96F0 | seen: waves both ways, segments and head shot dead, ridden down, growing back; the cap does not bounce shots, and is a floor only from above, while he is over it and near (shots from higher up hit the head) |
| 01022200 / 01 PARTS_HEAD | flies, dives on parts and joins them | $45 | $803036F8 | seen; its contact hurt, shot dead |
| (joined parts) | the parts a head took do not come back while their place is in the picture, a wide one too (`mm6_en9x_used`) | | | |
| 01041300 PARTS_TYPE A | with a head: a turret, two shot heights | $45 | $80306980 | seen, shot dead |
| 01041301 PARTS_TYPE B | with a head: flies in waves behind a shield and drops bombs | $45 | $80306980 | seen: shots bounce off its front, three in the back kill it; motion 7 is not shown (MM10 leaves it at once) |
| 01022100-02 MOUSE_POINTER | drags a window open, which becomes four spinning squares | $42 | $80303470 | seen, shot dead; its colours are off where two other kinds are near (first screens and the last BOONE row): three palettes for two rows (right in the picture: "Extra colours", `../mm9/MM9_STAGES.md`) |

- The mini-boss of the 13th screen is not here (none of these kinds is part of it). SHILD_ATTACKER is in `mm6_e10_chill.h`.
- B's shield is class 6 while a shot comes at its front, else class 1: MM6's class 3 bounced shots from both sides in the test runs.
- Where the object list is nearly full (the 16th screen) a tower is a few segments short: two places stay free for its waves.
- More than eight sprites on a line flicker, as everywhere in MM6 (the turret, next to steps).

## The blocks that vanish

Not in MM6's object list. They are switch cells (group `M10_SW_CYBER`); `cyber_tick` finds the group under Mega Man's feet and keeps its
state. The shadow painted under groups that stand on each other is a still picture. Mega Man's half width is taken as 8 px.
