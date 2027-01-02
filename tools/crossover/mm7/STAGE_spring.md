# SPRING MAN'S STAGE (Rockman 7 FC `spring`): coils, enemies, Spring Man

Numbers in ($) are addresses in rm7fc.exe; ENGINE.md has the notation. "v" is a speed there: v/4 px a frame, one more each frame, 28 at most. Damage in bars
of 28, hp in buster hits (hp there / 10). Code here: `src/mm6_e7_spring.h`, `src/mm6_b7_spring.h`; the map with its coils: `sp_dress7`.

## Coils (TCoil1 $4AAF44, TCoil2 $4AB220): coil1 41 rows, coil2 4; 330 single ones
The placement gives the first cell, the way (Up, Down / Left, Right) and how many.
| | there | here |
|---|---|---|
| cell | WALL (15) in the hit map, the coil a picture over it | the same cell, the coil's resting picture is part of the background |
| Up ($4AAFCC) | his feet in the upper 8 px, falling or walking: v -20, with A held -30 | -81/16, with A -122/16 from the cell's top: the same height, 47 and 111 px |
| Down ($4AAF50) | his head from below: v +19 | 76/16 down |
| side ($4AB224, $4AB2E0) | pushes him off, 40/8 px a frame, one less each; in the air or with A held also up (-15) or down (+13); for the first 9 frames gravity is off | the same |
| motion | frames 1,2,3,1,4,1,0,1,0 of the sheet, 39 frames in all | the same, as a sprite; the cell shows what is behind it so long |
| sound | `coil1` | the same |

Differences: the coil's darkest colour ($13) is not drawn on the moving sprite (no palette row is free; the wall is nearly that colour). At most nine move at once.
MM6 stops him 8 px before a wall at the right and 9 px before one at the left, so the side coils are felt there.

## The way up (pages 5-7, 17-29)
The rooms are open at the top. `sp_up7` lets MM6's own room change upwards run without a ladder when his y is under 8 there; he keeps his speed (`sp_launch7`
keeps the launch speed per player, so letting A go does not cut a rise; A counts only at the moment of the contact: 111 px with it, about 50 without). The way up
from page 6 or 7, or from 20-22, goes to an *earlier* page, which is another routine of MM6 (3E:D5CD, the hook `mm6.mm7.up-left`). Down is MM6's falling.

The big room is 3 x 4 screens (17-19 over 20-22, 23-25 over 17-19, 27-29 over 23-25; 26 to the left of 27). MM6 changes rooms only at a page's edge, with the
picture on one page. Here he may leave at any x, with the picture between two pages (`own_cam7` keeps the common camera rule of the other stages out):
- `sp_room7` picks the page over or under him from the grid, not from the scroll object's exit, and turns the map part at once (`mm6_crossover_part`).
- MM6 lets a way up or down exist only while a scroll object (type $80, slot 22) is on the screen: `build_layout` puts one on each page 17-29.
- `rises()` and `page_match()` in mm6_world.c take $56 (the picture's x in the page) into account; it is 0 in all other rooms.
- `sp_twin7` copies nametable 0 to 1 while such a change runs, since both halves of the picture are then in the same one.
- `sp_mark7` starts the object list again one frame after the change (`mm6_crossover_list_from`), else nothing of the new row appears.
- Widescreen (mm6_world.c): a scroll object in the middle of the row does not end the room (`middle`), the picture beside the console's while it scrolls is
  taken from each room's own map part, and the console's outer 16 px on both sides are drawn anew (they are the same cells of the one nametable).
- Co-op: a coil takes both up when the leading player goes; `room_candidate` in mm6_coop.c wants a ladder ($94 = 4) of the other one, so alone they turn at the top.
- The camera never goes further left than the first page of a row (`sp_cam7`, 2027-01-01, F9 report 18ff65). MM6 stops it there by the last scroll object that came
  into the picture ($71), and with one on each page that is not always the row's first: 36 to 64 px into the row and back, and the camera went on to the page with the
  number before, the right end of another row; he fell out of that picture and died ("it won't scroll"). Random play from every page, 1500 frames each: 18 of 40 runs
  died before, none of 260 after (Mega Man, Proto Man, Bass, 4:3 and 16:9), but for spikes.
- Which part of the map is in (`mm6x7_part`, mm6_stage7.h): for a page of a room higher and wider than the picture the one that has the page beside it and those under
  (and over) both too. With the usual one, by the page's number alone, he was crushed in the air at the right of page 17 and 24: MM6 read leftover cells there.
- `k_dear` (mm6_stage7.h): chips whose tiles come first when a page has too many, here the stars, consoles and dials before the boss.
- `build_tiles7` (`big7`, `with7`, `span7`, `turn7_at`) picks the tile slots of these pages so that two rooms, one over the other, fit at any column.

How he gets through (page@x range where his feet meet the thing, y of his feet), A held at every contact:
- 18/19: spring blocks 18@107-165,135, 18@219-255,151 and 19@75-133,167 -> up to 24. From the floor of 20-22 any coil and then the block 22@43-101,103.
- 24: spring block 24@155-213,231 -> 24@123-181,104 -> right, onto the glove blocks at 24@248,68 and 25@16,36, or past them -> 25. (There is also
  25@107-165,231.) A fall between 24 and 25 ends on 19.
- 25: spring block 25@27-85,153 -> up right onto the coil row 25@96-224,48.
- 25 -> 29: **jump from the coil row at x 184 or more**. Further left (x under 184) his head meets the coils that hang from the platform over 29@48-176 and they throw
  him back down: at x 181 he comes back, at x 187 and 191 he passes.
- 29: once over the platform, left onto its coils 29@128-176,160, one more bounce, right, UP at the ladder x 200 (its lower end is at y about 80) -> 30, 31, 32.

## Enemies
| there | hp, touch | what it does | here |
|---|---|---|---|
| `coiln` TCoiln $4AB4DC | 3, 2 | sits 10 frames, hops 1 1/2 px a frame, v -26 and -20 by turns (84 and 50 px); turns at walls, falls back from a ceiling | same |
| `byon_block` TByonBlock $4ACA24 | none | 48 x 16; from above v -21, with A -31; from below +19; its picture swings 30 frames | same |
| `pblock` TPBlock $4AD36C | none, glove 2 | rests 180 frames, shakes 45, strikes 56 px far the way it looks, 30 frames out. Solid. Who leaves it while it rests turns it a quarter | same; whichever player leaves it |
| the one with `,true` ($4AD5A6) | | strikes left: pushes the pillar at page 27/26 out of the way, `eq` | same; the pillar is wall until then, back after a restart |
| `tom_daddy` TTomDaddy $4ABB40 | 5, 4 | somersaults on floor (Normal) or ceiling (Reverse), 32 px a round; turns at walls and edges, climbs down 32-px steps; from the ceiling it lets go over him | same, 13 boxes of its own ($4AC734) |
| `tpropellern` | 2, 2 | Burst Man's, blue sheet `tpropellern_b` | `ai_prop7` |
| `sgabyoru` | 1, 2 | Burst Man's, red sheet `sgabyoru_d` | `ai_gaby7` |
| `pforce` | | Burst Man's | as there |
| `eb` TEB $45F0BC | | the Energy Balancer, page 26 | gives MM6's own (the shop's); not there for who has it |

`joe` and `furisuku` are shared enemies (another file).

## Colour cycles
`spring_stg1` runs in rooms 0-2, 10 and 11, `spring_stg2` in room 3 ($4D8FB5, $4D1988): pages 0-7 and 32-33, pages 8-10. By the clock there (`sp_glow7`).

## Spring Man (TSpringMan $4AE1F4)
hp 280, touch 4, box (15,9)-(32,46) of 48 x 48. Sheet `springman`, 8 a row, looks right. His step list and its frame times are kept as they are
(`k_sp_frames7`, `k_sp_ticks7`, the numbers of the steps as there, from 24).

**Entrance** ($4AE22A): falls in the room's middle, lands (`etyakuti`), crouches 15 frames, hops right (v -26, 1 px a frame), again (v -12), crouches, pose, meter.

**Approach** ($4AF41C): looks to the middle (40 frames), crouches, jumps there (v -26, 52 frames); then straight up, and at the top he stays.
**Arms** ($4AF498): hanging, winds up twice round (24 frames), throws a fist (TSpringManPunch $4AF9D4) at Mega Man: 8 px a frame for 20 frames, 20 rest, 20 back; damage 3,
shots glance off; six rings between it and the shoulder. Twice. Then he falls.
**Coils** ($4AF4C8): throws two wild coils (TSpringManCoil $4AFCB8), one each way, unless one is left: 2 hits, damage 2, 1 1/2 px a frame, turn at walls, hop v -16. Then
three jumps at Mega Man (v -26, 52 frames, aimed 16 px short), then Approach.
**Grab** ($4AF4F8; test $4AEA2D, $4AF1BE): during those jumps, Mega Man 14-30 px before him and at his height, not hurt, not blinking: he holds him, jumps to the ceiling (v -39),
`eq`, the room shakes 60 frames, 6 bars, falls, and throws him behind him (45/8 px a frame, v -15, 90 frames blinking).
**Charged** ($4AF6E0, $4AF728): the Thunder Bolt during Approach, Coils or Charged: no damage; he falls to the floor and for 300 frames everything glances off; he draws Mega Man
to him, 2 px a frame, and grabs him when he is near. Again a Thunder Bolt while charged does nothing more. During Arms and Grab it glances off.
Wild Coil: glances off always.

| weapon there | damage of 280 | | |
|---|---|---|---|
| buster, half, full charge | 10, 10, 20 | **Slash Claw** | **40** |
| Freeze Cracker | 10 | Junk Shield | 10 |
| Thunder Bolt | 0, charges him | Scorch Wheel | 10 |
| Wild Coil | 0 | Noise Crush | 10 |
| Danger Wrap | 10 | | |

Differences: his chest bulbs' $37 is drawn $34 (a sprite has three colours); MM6 begins his last short fall itself, so his meter starts there; his body has no
separate second box. In two-player games he aims at the nearer player and holds one; the other can hit nothing then, as he is out of reach of shots while he grabs.
