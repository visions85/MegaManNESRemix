# ENGINE: Rockman 7 FC, what Burst Man's stage needs

Numbers in (parentheses, hex) are addresses in rm7fc.exe. INFERRED = concluded, not read directly.
Read from the program with a decoder of our own (not in this repository).

## 0. Corrections to the notes you started from
- **Collision byte 15 is SOLID, 0 is air** (solid test 4CCB90). Only 0,1,2,3,15 occur in burst.dat.
- **Animation lists: "-n" means "jump to entry number n, counted from 1"**, not "go back n" (4D2200, 45DD98, 461375). `0,1,-1,2,3,-4` = loop A is entries 1-2, loop B is entries 4-5.
- **burst.dat is planar**, not 5-byte cells: 12-byte header (dword 4000, width px 4864, height px 1344), then W*H words layer 0, W*H words layer 1, W*H collision bytes, row by row; W=304, H=84 (loader 45B024; checked: every room prints as a clean map).
- **There are no conveyor belts** in this stage. The four "moving" wall chips are bumpers in the boss room only (section 8).
- The [SceneChange] sixth parameter ($0 / $7C) is stored (4CD748) and never read again.

## 1. Time and numbers
- 60 frames a second, one game step per frame (OnIdle waits for 1/60 s, constant 0.01666666667 at 4E1FA7/4E2232; frame counter game+40C, 4E24AD). 8.8 fixed point is fine: speeds are doubles such as 0.75, 1.4, 0.3.
- Screen 256x224. Everything is in pixels, y grows downwards.
- Object position: doubles (+20 x, +28 y) plus integer copies = truncated (+14, +18) (4D2018, 4D203C). (x,y) is the sprite's top left corner. All tests use the integer copy.
- Vertical speeds are usually an integer counter `vy` divided by 4, 5, 8, 10, 16 or 48 on use. Order in nearly every object: **move by vy first, then change vy.**
- Angles: degrees, 0 = right, 90 = up; x += cos*speed, y -= sin*speed (4D20A0).
- `Random(n)` = 0..n-1 (403164).
- Placement text `a+b` / `a-b` = a*16 +/- b pixels, plain `a` = a*16 (459940).
- Facing (+40): 0 = right (picture as drawn in the sheet), 1 = left (mirrored). Placement default is 1 = left (4CD80B). **Boxes are never mirrored.**

## 2. Animation (4D2200, enemies 45FF78)
Two lists: frames and ticks. The step's frame is shown for exactly `ticks[step]` frames; ticks 0 = hold forever. When the next entry is -n: loops+1 and step = n-1 (0-based). Sheets are cut row by row, left to right. Drawing advances the animation, so it runs after the object's own code; "tick 0" is the first frame a step is visible to the code.
In these files "step k" is the 0-based index in the list, "frame" is the sheet cell.

## 3. Boxes
Four boxes, each left,top,right,bottom relative to (x,y); overlap tests are strict (`<`), an all-zero box is switched off. In enemydata the 16 numbers are, in order:
1. **hurts the player** (4602A8), 2. **can be hit by shots** (460350), 3. **deflects shots** (tested before box 2, 460350), 4. **solid for the player** (460708).
Player's own box: standing/running (10,9,21,31), in the air (10,3,21,25), sliding (6,16,24,30), on a ladder (9,5,22,27) (491690).

## 4. Order inside a frame (4D603C)
scene change checks -> palette animation -> player shots move -> enemies (active: act, then despawn test; inactive: spawn test) -> enemy attacks and items -> player -> effects -> water -> collisions: enemies touch player, enemy attacks touch player, then each shot against enemies and against enemy attacks -> remove dead -> draw.
Draw order, back to front (4D7607-4D7722, 4CC050): layer 0 (with the water inside it) -> items -> enemies -> enemy attacks -> player -> player shots -> effects -> **layer 1** -> meters.
**Layer 1 is in front of everything, the player too** (4CC050). In burst.dat layer 1 holds only 24 cells, all chip $1B: the three shutters.

## 5. Enemies: appear, disappear, respawn (45FDA0, 45FE50)
- Appears when its *placement point* is within camX-w <= x <= camX+256 and camY-h <= y <= camY+224 (w,h = sprite size). State fully reset (45FEC0: position, facing, hp, timers, boxes, animation).
- Removed when its *current* position is x < camX-2w, x > camX+256+w, y < camY-2h or y > camY+224+h.
- After removal or death it may appear again only once the placement point has been outside the first window.
- A room change deletes and recreates every enemy of the room (4D0EA8).
- Enemy attacks vanish when wholly off screen (486DA8); player shots too (4C4E14).
- Bosses never despawn (46516C, 465170); the disappearing blocks neither (462FB0).

## 6. Damage
**To enemies:** hp -= table[shot kind] (4604F8; times RockmanATK % from the settings, default 100, 4E161B). Buster = 10, so "shots" = hp/10.
Default table (459AB0); an enemy overrides entries in its constructor:

| kind | weapon (constructor) | damage | kind | weapon | damage |
|---|---|---|---|---|---|
| 0 | buster (4C4EF0) | 10 | 9 | Slash Claw (4CA3FC) | 20 |
| 1 | half charge (4C516C) | 10 | 10 | Noise Crush (4C8F5C) | 20 |
| 2 | full charge (4C52EC) | 20 | 11 | Noise Crush, caught and charged (4C95AC) | 40 |
| 3 | Freeze Cracker (4C6558) | 15 | 12 | Danger Wrap bubble (4C5DBC) | 20 |
| 4 | Freeze Cracker splinter (4C685C) | 15 | 13 | Danger Wrap blast and mine (4C610C, 4C62E8) | 20 |
| 5 | Thunder Bolt (4C69A0) | 30 | 14 | Wild Coil (4C9920) | 20 |
| 6 | Thunder Bolt split (4C6D50) | 10 | 15 | Wild Coil, charged (4C9DB4) | 30 |
| 7 | Junk Shield (4C7020) | 10 | 16 | Super Arm rock (4C8120) | 40 |
| 8 | Scorch Wheel (4C7938) | 40 | 17 | Beat (4C8750) | 40 |

(English names of 10/11, 14/15: INFERRED from class names TCrashNoise1/2, TWildCoil1/2.)
- Table value 0 = the shot is deflected like armour (46048E): sound `atreflect`; the buster shot flies off up and back at 45 degrees, 4 px/f, box off (4C50D4, 4C5074); other shots become the small burst.
- Hit but alive: the enemy is not drawn for 3 frames (flash counter 7, hidden while it is 6,5,4) (460522). **Ordinary enemies have no invulnerable time.** Hit sound `athit` comes from the buster shot (4C5140).
- A shot is removed on a hit, except: half and full charge fly on **if they killed** (flag +49D, 4C4DC3), and kinds with +49E set never stop (Danger Wrap blast, Junk Shield, Super Arm, Beat, Slash Claw).
- Death (45FFB8): small burst `thiun` 32x32 frames 0,1,2, 4 frames each, centred on the enemy (48BB80), then the drop. No sound of its own.

**To the player** (48FDA8): hp -= 10*damage (EnemyATK default 100 -> factor 10, 4E170C-4E1722). hp max 280 = 28 bars, so **damage 1 = one bar**. All damage numbers in these files are in bars. Then: 30 frames of hurt pose, pushed 0.5 px/f away from his facing; 90 frames invulnerable from the hit; sound `damage`; leaves a ladder. While invulnerable nothing hits, but items are still collected (4D743B).
**Spikes (collision 2)** do 1000 damage = death, and are otherwise solid ground. Not tested while invulnerable (490A61, 490E2C, 491341): he can stand on them for those 90 frames. Points tested: standing/running (10,31),(21,31),(10,2),(21,2) (490A79-490AC1); in the air (10,2),(21,2),(10,25),(21,25) and the sides (10,15),(21,15) (490E44-490F2A, 490493); sliding (3,31),(15,31),(28,31) (491359).

**Drops** (460020): r = Random(128): 0 one-up; 1-15 small hp; 16-19 big hp; 20-44 small weapon; 45-49 big weapon; 50-127 nothing. A dropped item starts with vy=-10, then y += vy/4, vy+1 up to 28 (45DE3C); lives 240 frames, blinks (3 on, 3 off) in the last 60 (45DB54).

## 7. Terrain (cell = pixel/16)
| byte | meaning | test |
|---|---|---|
| 0 | air | 4CCB20 (0 or 1 = passable) |
| 1 | under water | 4CCCF0 |
| 2 | spikes: solid + deadly | 4CCC84 |
| 3 | ladder | 4CCD5C |
| 4 | slippery ground (Freeze Man, not here) | 4CCC1C |
| 15 | solid | 4CCB90 |
| 10, 14 | not in burst.dat (10: one cell in wily3; 14: turbo). Neither solid nor passable for the tests above; purpose NOT FOUND | - |

"SOLID" = byte 2, 4, 15 (or 31), or outside the map (4CCB90). "OPEN" = byte 0 or 1 (4CCB20).

## 8. Bumpers (4901DC)
Layer 0 chips $4C, $13E, $7D, $14E (4CCE30). In this stage they are only the boss room's side walls: left wall column x=288 rows 30-34, right wall column 303 rows 30-38.
- Bumper at player (9,16): push = +40; at (22,16): push = -40.
- Each frame x += push/8, push moves 1 towards 0 (48F694): 5 px/f falling to 0 over 40 frames, about 100 px in all.
- In the air with the jump button held: also vy = -24 (6 px/f up) (49062F, 490683).

## 9. Player
- Run 1.4 px/f, first step 0.2 (491CC0). Slide 2.5 px/f for 26 frames (491E4C, 491CA1). Ladder 1.3 px/f (48FB82).
- Jump: vy=-20, y += vy/4 (5 px/f) (491B7C); vy+1 each frame, at most 28 = 7 px/f (48FB11). Releasing jump while rising: vy=0 (48FB59).
- Meters: 280 for hp and for every weapon (28 bars of 10).
- Buster: at most 3 shots, 4 px/f (4C5074), 5 px/f for both charged shots; half charge at 30 frames, full at 90 (492807, 492815). Shot appears at (x+20 or x-20, y+3), in the air y-4, on a ladder y-2 (49325C). Shot sprites are 32x32 cells; boxes: buster (12,13,19,18), half charge (5,10,27,21), full (0,5,31,26).

### In water
"In water" is a flag (+558). Two kinds of water:
1. **Collision byte 1** (rooms 3-7), checked at player (16,16) with no moving surface: jump vy=-21; vy+1 only on every 3rd frame, at most 21 = 5.25 px/f (48FA95-48FAA0). Leaving it: vy = vy*3/4 if vy > -21. Splash + `waterin` both ways.
2. **Moving surface** (rooms 7, 8, 12, section 10): **he floats up**: vy-1 per frame down to -4 = 1 px/f up (48FAE7), and is held at the surface with his y = surface y. Jump there when y <= surface+1: vy = -21 (or -20 when not flagged), splash + `waterin` (48F362-48F3F4). He goes under when surface y <= his y. When the water drops and there is ground at y+26 he stands (INFERRED detail of the same routine: he walks normally as soon as the surface is below him).
Horizontal speed is the same as on land. No air limit. Air bubble every 192 frames at (16,13), facing left (8,13) (48FC93): `awa` 8x8, rises 1.5 px/f, sways +0.3 for 5 frames, -0.3 for 5 (48C0D8), vanishes where there is no water.
Splash `sibuki` 32x32, frames 0-3, 10 frames each, stays 4 px above the surface (48BF64, 48C018).

## 10. The rising and falling water (4D0A5C start, 4D0AB0 step, 4D0BDC draw)
Runs in **room 7, room 8 and room 12**, always started with base 848 when the room is entered (4D1053, 4D10DE, 4D10EF; table 4D0FB2). Switched off by every other room change (4D1E18). It does not depend on the player; it goes on for ever.
Surface y starts at 848. d = 848 - trunc(y).
- Rising: d<16: -0.25 px/f; d<96: -0.5; d<112: -0.25; at d>=112 turn round.
- Falling: d>96: +0.25; d>16: +0.5; d>0: +0.25; at 0 turn round.
So **848 -> 736 -> 848, about 289 frames each way, no pause** (112 px: 64+160+64 frames).
- Room 7 is y 896-1343, wholly below the surface: always full. Rooms 8 and 12 are y 672-895: the surface moves from row 53 up to row 46 and back.
- Drawn as `yakueki` 96x192: three 32-px-wide pictures, picture = (frame mod 60)/20, tiled every 32 px from the surface down. It goes behind every layer 0 chip except chip 0, which is drawn first (4CB685-4CB961): empty cells of rooms 8/12 are chip 0. Enemies and player are drawn on top, untinted.

## 11. Special room events (4D0F63-4D10FB)
- Room 5: spike ceiling of the crab room is closed: layer 0 row 70, columns 129-142 = chip $10D, collision 2; player flagged "in water".
- **Room 7** (after the crab): the same cells = chip $7C, collision 1, so the way up opens; palette `yakueki` starts; water starts; player put into the "air" state; camera at the bottom page. He floats up on his own at 1 px/f, steering between spikes; leaves at the top (y=56*16) with sdUp to room 8.
- Rooms 0 and 14: palette animation cleared.

## 12. Rooms, camera, shutters
Rooms are in 256x224 pages: [Camera] a,b,c,d,e,f: start point a*16,b*16; limits x c*256..e*256, y d*224..f*224 (4CD110).
- Camera x keeps player x+16 in the middle, inside the limits (458F94). Camera y: one-page rooms are fixed; in two-page rooms (7) it moves with him when he rises within 64 px of the top or falls below 160 px (459094).
- Start and restart: camera x = a*16-112, y = page of b; player drops in from 31 px above the page, 8 px/f, straight through everything down to b*16 (4D6114-4D6189).
- **Restart points:** start of stage = room 0; from entering **room 8** on = room 8 ([Continue]); from entering **room 15** on = **room 14** ([Boss] minus one, 4D0F4B-4D0F5D).
- Changes ([SceneChange] x,y,type,target; x,y*16):
  - sdDown: player x >= X, y >= Y and x-X < 128. Camera 4 px/f, player 0.4 px/f, 56 frames.
  - sdUp: x >= X, y <= Y. Camera -4, player -0.5. sdLadder: same, but only on a ladder and in the same 256-px page.
  - sdShatter: player x >= X-24 and y >= Y-2. Total 114 frames: 0-24 the shutter opens, one chip every 8 frames, from bottom row y+3 to top row y; 25-88 camera 4 px/f, player 0.85 px/f; 89-113 the next column (x+1) closes top to bottom, one chip every 8 frames, chip $1B; then the new room. Sound `shatter` at 0 and 89. The game stands still meanwhile. Shutters are layer 1, column x, 4 rows, chip $1B (4D6B79, 4D6E86).
  - The far half (column x+1) opens with the near one ($4CD4D6, $4D6DC5-$4D6EA0), so one sees into the next room while it is open. Here `mm6x7_far_shut` and `mm6x7_far_open` (mm6_stage7.h), `far_shut7` (mm6_e7.h).

## 13. Palettes
Sheet pixels are NES colour numbers 0-63; **pixels 128-191 are the same colours (value minus 128) in separate, animated slots.** A .pc file only changes those slots, so only pixels drawn with 128+ change. In this stage these are:
- `pc/burst.pc` (period 60, 8 steps of 7 frames, the last one 11): slots 141,142,143. Colours: 141: 0D,0B,1B,2B,3B,2B,1B,0B; 142: 0E,0E,0B,1B,2B,1B,0B,0E; 143: 0F,0F,02,12,22,12,02,0F. Checked over the whole map: only chips $91-$109 use them, in rooms 0, 11, 14 and 15 (the machines on the back wall glow green and blue). The code loops it without pause in rooms 0-3 and 8-15; in rooms 4-7 a started round ends and does not restart (4D8E44). Step = (counter-1) div 7, at most 7 (458471).
- `pc/yakueki.pc` (60 frames, 4 steps of 15): slot 182: 36,35,34,33; 167: 27,25,14,13; 151: 17,05,04,03. The orange liquid of rooms 3-7 (20 chips, $40, $50, $7C, $10D, $28D-$2CF) turns purple, once, on entering room 7.
- `pc/kanigansu.pc`: see BOSS_crab.md.
- [ChipAnim] (4CC9F4): 10 frames per picture; the list is `key, f1..fn`; period (n+1)*10; the first 10 frames show the key chip itself, then f1..fn. Driven by the common frame counter, so all chips run in step.

## 14. Items (45DE3C, 45DA00)
Sheet `item` 16x16 cells. Placed items stand still, never expire. Last placement number = its memory slot.
| item | gives | frames (10 each) | box | comes back? |
|---|---|---|---|---|
| oneup | 1 life, max 9 (45DFEC) | 34 | 0,0,15,15 | no, until the stage is started anew |
| ecan | 1 E-tank, max 4 (45E748) | 32,33 | 0,0,15,15 | no |
| hpbig | 100 hp = 10 bars (45E215) | 2,3 | 0,0,15,15 | after a death |
| hpsmall | 20 = 2 bars (45E0FD) | 0,1 | 4,8,11,15 | drop only |
| wpbig | 100 = 10 bars of the weapon in hand (45E626); with the energy balancer the emptiest weapon if the buster is held or it is full | 30,31 | 0,4,15,15 | after a death |
| rplate | **the letter plate R** of R-U-S-H (bit 0 of game+470; 45E990, 4CDB0C); the four together give the Rush armour (INFERRED). Kept in the save, once only | 4,8 | 0,0,15,15 | no |
Sound `oneup` for one-up, tank, plate; `hprecover` for energy. The game stands still while a meter fills. Life-type memory is cleared at stage start only (4D5C0C), energy-type also at each restart (4D60EA).

## 15. After the boss
BGM stops, sound `thiun`, 16 `thiun` pieces fly out: 8 at 1.2 px/f, 8 at 0.6 px/f, every 45 degrees, frames 0,1,2 at 5 each (48BD08). Frame 240: `victory` music. Frame 480: player walks to the screen middle (camX+112), jumps with vy=-30, stops at the top, absorbs the weapon, lands, teleports out (487858).

## Not found
Purpose of collision 10 and 14; purpose of the sixth shutter number (never read).
