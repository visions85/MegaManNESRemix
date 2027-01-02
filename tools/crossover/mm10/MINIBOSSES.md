# The mini-bosses of Strike Man's, Sheep Man's and Solar Man's stages

Code: `src/mm6_e10_mini.h`; the comment over each has every number of its moves. Blade Man's Fort is in `src/mm6_blade10x.h`
(MM10_STAGES.md). Pump, Chill, Commando and Nitro Man's stages have none. MM10 makes them from its table of boss rooms, not from
the stage's list of objects, so `k_mini10` places them.

| | room (crossover page) | class 1 record, init, run | set | HP (MM10's / 2) |
|---|---|---|---|---|
| goalkeeper `T_GOAL10` | Strike 5 and 16 | index 5: $802F5898, $800B5A80, $800B5C98; parts class 2 index $0A $802F5B48 | $26 | 15 |
| fire birds `T_FIRE10` | Solar 9 | index $0A: $80300D60, $800DEE14, $800DEF2C; birds class index $1C ($800DDD44, $800DDEFC); embers $802E9678 index $12 | $3E | 20 each |
| light bulb `T_BULB10` | Sheep 12 | index 9: $802F93B8, $800D40F8, $800D42E4; parts class 2 index $17 $802F9200; blocks $802F6160 (state 1 $800BE57C) | $34 | 20, jellyfish 3 |

## Rooms
- Shutters: `shutter10` cells are switch cells (`M9_SW_SHUT`), opened and closed by `mini_gate`. They open when Mega Man is near and shut behind him.
- `M10_SW_EXIT` cells are what a beaten mini-boss opens (`mini_cells10`): the floor (Strike 5, Sheep 12) or the right wall (Strike 16). Solar
  Man's birds open the shutter on the right.
- The goalkeeper's ball asks for solid objects with the walls ($8005D7E8, $8005DAC4) and the floor ($8005D208): it bounces off a fist (`fist_at`, `mm6_e10_mini.h`).
- `M10_SW_GOAL` is the goal's crossbar, closing over the gap two cells at a time.
- Equal cells share one id (`convert_stage`), and closing a cell gives it its palette back (`mm6_crossover_unswitch`, MM10's stages only).
- A restart loads the room afresh, as in MM10.

## Drawing
The bulb, its pipes and belts are 224 x 192 px, too big for sprites. `bulb_draw` puts them into the background each frame with the
routine the Fort uses (`bg_pic`), in rows 0, 1 and 3; about 126 tiles at most, of 174 free ones. For that the belts' map tiles and
page 13's count as free: the bulb is gone before page 13 comes into sight. If `bg_pic` runs out of tiles, cells stay empty.

A stage may hold fewer than 256 frames over all its kinds; past that the log says "too many frames" and **all** objects of the stage are off.
Sheep Man's stage is close to it: `make_kind` limits the frames of `T_BOONE10`, `T_RUN10` and `T_BULB10`.

The second fire bird (it comes in at the left, high) has set $3E's second colours, purple, and so have its flames in a dash; the embers are orange from
both: MM10 adds the bird's number to its colour row (object byte $2F: $800DDDB8, $800DDB3C, read at $80093FE0). Here it is a kind of its own,
`T_FIRE10P`, with sprite row 2 (reported 2027-01-02: both were orange).

## Differences
- All: Normal's numbers for every difficulty. The stage song goes on.
- Goalkeeper: no dizzy state; when one of both fists hits, the other does not leave with it.
- Bulb: no second spark behind each charge; the rocks are in the jellyfish's skin colour in the console's picture (grey in the finished one: `mm9/MM9_STAGES.md` "Extra colours"); the belts' and the defeat's details are simpler.
- Bulb: its jellyfish pass through the floor.
- Bulb, the light ($800D4028, $800D4600, $800D3910): Normal's 90 frames from the last charge that comes in, 10 more for one that comes when it is at 30; a belt sends at most two
  charges while it is lit. Its four blocks come without a sound, MM10's state 1 ($800BE57C).

## Test
`--mm2-stage strike|sheep|solar --mm2-checkpoint 2410:PAGE` with the page above. `MM6_ENEMY_TRACE=1` prints every hit; `POKE 056C+slot 11` is a plain
shot's hit (the bulb takes it only while lit). To test an entry, start on the page before it, but not with Mega Man's x over the shutter:
it opens under the teleport beam, which then never lands.

## In the castle (2026-12-22)
- Wily 2 page 8: Solar Man's fire birds; beaten, the gate on the right opens. Page 13: Sheep Man's light bulb (variant 1), lit by the belts; beaten, the floor opens
  (group `M10_SW_EXIT` = 1). Its room has other colour rows: the bulb brings its own (rows 1-3, two of them lent for the fight).
- Gates: `k_gate10[]` in `src/mm6_e10_mini.h` (stage, page, next page, upright or floor, where, whether a fight holds it).
- Checked: beaten and passed; a death afterwards shuts them again (or keeps the Archive's open past its restart); savestates; Superhero Mode.
