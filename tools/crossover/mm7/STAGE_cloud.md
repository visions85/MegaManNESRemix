# Cloud Man's stage (MM7 slot 4)

Code: `src/mm6_e7_cloud.h` (what lives there), `src/mm6_b7_cloud.h` (Cloud Man). Addresses are those of the demake's program (Rockman 7 FC, image base
$400000); its numbers are 60ths of a second and its own pixels, which are ours. Bars = its damage / 10. Pages are the numbers of the route in `k_route[MM7 + 4]`.

## The stage

34 pages, boss doors at 31 / 32, Cloud Man on 33. Restarts: pages 12 and 32 (the demake's scenes 2 and 10).

| pages | weather | what stands there |
|---|---|---|
| 0-6 | sun | five thunder acorns (2-4), weather doll (6) |
| 7-11 | rain | weather doll (8), two somersaulters (8, 9; orange, `pforce_a`), three thunder acorns that throw lightning (7, 8) |
| 12-15 | | four propeller bombers, three cloud lifts (13, 14) |
| 16-19, 20-21 | | the glass footholds, two egg birds (17, 18); 20-21 are the clouds over 17 and 18, he can fall out of them |
| 22-24, 26 | | the tower, two tanks |
| 25 | | Proto Man |
| 27-31 | | three egg birds, three fan robots (29, 30) |
| 32, 33 | | four sparks; the room |

**The weather** ($4D0D5C, $4D1232; drawn $4CC330). Sun, rain, snow. It is changed by the weather dolls only: a shot at the sunny one brings rain, Freeze Cracker at the
rainy one snow. In the second scene (7-11) it always rains, unless there is snow; from the sixth on (22) the sun shines. The rain colours are `teruteru.pc`'s last
step at once; snow has the normal colours. **Neither rain nor snow changes how he runs or jumps**: there is nothing in the player's code for it. What the snow is for: every
glass foothold is to be seen (chip + 16), and the clouds do not lie in a dark sky.

**The glass** ($4CBBF4-$4CC007). 63 cells of the footholds on pages 16-21 are see-through; one shows while he is within 64 px of it, both ways. They hold him always.
Here each has its own `Tile7.who`, its step in `ram7()`'s CL_SEEN7 (`cl_seen_tick7`, `cl_step7`).

**Lightning** (TKogorouThunder $489A34, $489C54, $489B3C, $489D48): 8 px a frame straight down, its tail grows a piece every 16 px, three at most; 2. Where it strikes something:
TLightning (`cloud_thunder` 0-5, 4 frames each). With each thunder the screen flashes white, 2 of 4 frames for 16 ($4CC878, $4E26C0).

**The picture on the way up and down** (`cl_cam7`). MM6 changes rooms by the camera's page and leaves the camera where it is. The ladders of pages 6 (x 104), 11 (x 56) and
18 (x 120) are left of the middle, so the picture had gone back with him, and he came out in the page before. On a ladder's end and in a fall out of the clouds the picture runs to
the page's edge first, 3 or 8 px a frame.

## Enemies

| | demake | what it does |
|---|---|---|
| thunder acorn | TKogorou $4955E8 | 2 bars, 2 by touch. In a pit; after 75 frames, when he is within 64 px, up 196 px at 3 px a frame. The sort with "true" lights its fuse and throws a lightning (30 + 28 frames). Down at 1 1/2 px, swaying 16 px (7 degrees a frame) |
| weather doll | TTeruteru $4959BC, $495B8C | hangs, up and down 24 px in 72 frames; 1 by touch, cannot be shot. Hit by what suits it, it turns round and falls away |
| cloud lift | TKumo $495D28 | round and round, 0.7 degrees a frame, 64 px (one of them 72 high); carries him. Freeze Cracker: ice for 120 frames, then the ice falls off in five lumps (TKumoIce $48CAF0) and bare iron is left. Thunder Bolt: 300 frames full of electricity, 1 by touch, carries nobody. Dark in the rain |
| egg bird | TDerapipi $496384 | 2 bars, 2 by touch, 2 px a frame at him; within 32 px it drops its egg and flies on, 11 px higher. Shot before that, both are gone |
| its egg | TDeraEgg $49663C | 2 bars, 2; breaks on the ground into two shells and eight chicks |
| its chicks | TDeraSmall $496EFC | 1 bar, 1. Out to eight places round the egg, wait there, 90 frames after they came all at him, 2 px a frame |
| fan robot | TBohuu $498230 | 8 bars, 2, does not move. 170 of 230 frames wind of 3/4 px within 128 px before it, by turns away from it and to it |
| sparks | TBiriBiri $498720 | only a picture, by turns, 28 of 60 frames |
| Proto Man | TCloudBlues $497D88 | see below |
| the floor's left end | TCloudAsiba $498498 | see the boss |
| propeller bomber, somersaulter, tank | TPropellerN, TPForce, TBTank | Burst Man's; the somersaulter in this stage's colours |

**Proto Man** (page 25, the side room over page 24). Mega Man walks to the left wall and turns round, the music stops, the whistle, he beams in and says two things: that special
weapons are not only for enemies, that he should try them in other places. He beams out and the song "cloud" starts again. **It is only a talk: he gives nothing** in the demake, so nothing here
either (his shield, TBluesShield, is TBlues's, another scene). A opens and shortens the words. Played as Proto Man or Bass the scene is left out. Once in a stage; after a
lost life he is there again.

## Cloud Man (TCloudMan $466288, ctor $465FA0)

28 bars, 4 by touch, 2 by all his lightning; 60 frames nothing more after a hit. Weakness: Danger Wrap, 3 bars a blast (`k_dmg7`, `k_weak7[4]` in `mm6_weak.c`
with what the other games have like it: Hyper Bomb, Crash Bomber, Hard Knuckle, Drill Bomb, Napalm Bomb, Flame Blast).
Each attack: thunder and a flash; 21 frames later lightning from above, which charges him for 36 frames (shots bounce off). His moves, in this order for good:

1. Up to y 48. Charged: a bolt at Mega Man (TCloudThunder1 $489D94, $48A3EC), 6 px a frame, down, 30 or 45 degrees. On the floor it becomes four balls.
2. Down to the floor. Charged: rain, and a storm to one side by chance, 1 1/2 px a frame, for as long as moves 2 and 3 last; colours `cloudman.pc`, 7 frames a step, the last stays.
3. On the floor, twice: charged: four balls (TCloudThunder2 $48A854, $48A990, $48AA34) along the floor, two each way, at 6 and 2 1/2 px a frame, as far as there is floor.
4. Up to y 132, the storm is over: 300 frames to and fro over the floor, to where Mega Man is.

The floor ends on both sides; under it is nothing. Its left end (TCloudAsiba, 48 x 16) shakes from frame 31 after he came in, and falls at 120.

## Different here, and why

- His room is 384 px wide in the demake, here one screen: 8 cells out of its middle are left out (`col7_of`, `mm6_stage7.h`).
- Rain, snow and storm are sprites (the NES has no second layer to spare), one large object and one more on each side in the wide picture.
- The bolt at Mega Man is three objects, one after the other (8 sprites a line).
- The falling floor's end is background until he may move, then an object: its blue is one step off then, the room has no colour row to spare.
- An acorn's rain colours, the doll's and the cloud's are drawn with the two colour rows a room has.
- `turanattori`, `gobottu`, `joe`, `eddie`: the shared helper's. `uplate` is a letter plate for Rush, left out in this remix.
