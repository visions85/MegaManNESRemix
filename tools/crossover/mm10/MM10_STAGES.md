# Mega Man 10 stages in the crossover

Source: the player's own Mega Man 10 (WiiWare, USA), decrypted and unpacked. No game data is in this repository:
`src/mm6_crossover9.c` holds offsets, a file checksum and the route of each ported stage.

Run: `--mm10-dir DIR --mm2-stage blade`. DIR holds `st01.bin` - `st08.bin`, on their own or in the `.app` archives, at any depth (`src/mm6_versions.c`; any region).
Needed to play since 2026-12-25; headless runs go without it, and then nothing else changes (MM9's stages give the same pictures with and without it).

## How it is built

MM10 runs on MM9's engine and its files have MM9's format (`../mm9/MM9_STAGES.md`: stage file, palettes, collision, placements).
So MM10's stages are converted by MM9's code, `src/mm6_crossover9.c`, as its stages 55 up:

- Crossover stages 131-138 (`MM6X_MM10_FIRST`, game 10). `mm6x_x9_stage(k)` gives mm6_crossover9.c's index for MM9 and MM10;
  `mm6x_mm9_stage(k)` stays MM9's alone, so MM9's enemies, music, intro, shop and save never see an MM10 stage.
- Banks 1355-1439, after Endless Attack's (`MM6X_MM10_*` in `src/mm6_crossover.h`); alias set `MM6X_SET_MM10`.
- Palettes: bank $37 has room for stages 0-111 only, so MM10's are read through the same override as Endless Attack's (`pal_high`).

## State (2026-12-22)

| | |
|---|---|
| Blade Man (st01, crossover stage 131) | terrain, ladders, spikes, rooms, restarts, boss doors: all 24 pages draw; the climb from page 5 to 6 (the block-set split) works. Not played from start to finish |
| Blade Man's enemies, items, seesaws, the Fort mini-boss | in (`src/mm6_blade10x.h`; below). MM10's HP and damage; the four Commando Bomb blocks. Sounds: MM10's own (MM10_SOUND.md); the mini-boss keeps the stage song |
| Blade Man himself | in (`ai_blade10`, below): MM6's boss room, intro and bar; before the stage MM10's own screen (`src/mm6_intro10.c`, below); weak to explosives (MM10_WEAKNESS.md); fought and beaten on screen; beaten, he gives Triple Blade. MM10's boss song and sounds (MM10_SOUND.md). |
| Weapons | Triple Blade (weapon 58, `src/mm6_wpn10.c`, below): the select's MM10 column, its weapon-get screen, kept in save states and the save file (version 23, file byte 116). Weaknesses: MM10_WEAKNESS.md |
| Music and sounds | in: MM10's own from the player's `rockman10.brsar` (`src/mm6_music10.c`; MM10_SOUND.md). Without it MM6's music and MM9's / MM6's sounds stand in |
| Select page | page 10 in MM10's own look, all eight portraits, Blade Man's cell playable (`MM10_SELECT.md`) |
| The other seven stages | terrain, enemies, gimmicks, Robot Masters (below, `ENEMIES_*.md`, `BOSS_*.md`), mini-bosses (`MINIBOSSES.md`) and weapons are in |
| The castle (st09-st0d) | terrain, room links, restarts, stage chain, save, teleporters, Wily 3's lift in; its own enemies (`ENEMIES_wily.md`), five bosses, Wily 2's two mini-bosses, gates, map, story and ending (`CASTLE_*.md`) in (see "Wily's castle") |

## Stage files

st01 Blade, st02 Pump, st03 Chill, st04 Commando, st05 Sheep, st06 Strike, st07 Nitro, st08 Solar; st09-st0d the castle, Wily 1-5, st12 and
st13 not identified. Placements: `wsc_esy.bin`, `wsc_nrm.bin`, `wsc_hrd.bin` (Easy / Normal / Hard), also `wsc_exp.bin` and `wsc_rts.bin`.
Same type ids as MM9 (`spawns.py`): GATE_* 0105xxxx, items 0206xxxx; MM10 also places RETRY_POINT_1 / 2 (10041900).

Spawn records: MM9's format (camera x, y, player x, y in 16.16 units of 256 px, facing), three a stage followed by the count and a pointer
to them. Found by that shape; Blade Man's are at DOL $802F2B14 - 60: (640, 1088), (2944, 640), (4992, 1312).

## Blade Man

Route `[MM10 + 0]` in `k_route`: right from (2, 4), up the shaft (6, 3)-(6, 2), right through the fort's room (10, 2: GATE_L_BOSS in, GATE_L
out: `gates` 9, 10), down at x 11 to (11, 5), right to the boss doors on pages 21 and 22; boss room page 23. Restarts pages 11 and 22.
Blocks: 3 parts, split at pages 6 and 14 (both vertical room changes; two parts do not fit MM6's 256 32x32 blocks).

Testing: `--mm2-checkpoint 2410:PAGE` with the route line `2450 POKE 04CB EE` (`~/mm10-remix-test/`). The beam lands at column 8, which is
over spikes on pages 4, 8, 16, 17 and 18.

## Blade Man's enemies

MM10 reuses MM9's type ids with other meanings, so the engine keeps its ids as `M10(id)` = id | $40000000 (items, 0206xxxx, stay as
they are; W_CAN 0b is a W-tank). The kinds are built by `src/mm6_enemies9x.c` from MM10's `obj_dat.bin` / `obj_fnt.bin` (game 9 to
the engine, so their AI goes through `mm6_ai9`); the AI is in `src/mm6_blade10x.h`, each with the DOL addresses it follows.

| Placement | Kind | Sprite set, class | State |
|---|---|---|---|
| 01020100 SPRINGER | walks; speeds up towards Mega Man; touched or shot, springs and throws 4 pellets | 4, $802E8EC0 | in |
| 01020200 BUKIZAKO | flying axe: rises, hovers, dives into the floor | 5, $802E90E0 | in |
| 01020300 AIRSHOTEM | propeller gunner: flies one way, bobbing, shoots ahead | 6, $802F0ED0 | in |
| 01020400 / 01 JUMP-SPIDER | ceiling: crawls, drops; floor: jumps at Mega Man | $C, $802F1238 | in (no thread) |
| 01020b00 CANNON | aims in 9 steps, fires shells that burst | $14, $802F3350 | in |
| 04050600 SEESAW | pod with two platforms; the raised one turns them over and the pod rolls; goes home after 240 frames | $1C, $802F47E0 | in (no arm links) |
| 01010400 FORT | the mini-boss (page 10): centre window, two tower windows with cannons, a gate that lets out tanks; a white flag when beaten | $25 (body $24), $802F5C50 | in (below) |
| 02050f00-03 BRECK_BLOCK_CB_0-3 | blocks for Commando Bomb | none | in (below) |

DOL facts used: r13 = $80680C40; difficulty byte $80510660 + 8 (0 Easy, 1 Normal, **3 Hard**: the menu's table $8067B6F0; 2 is never chosen); object spawn switch $800952A4 (class = the id's 2nd
byte, index the 3rd); a class record is {init, run, end, base, $800934B8, ...}; `li r4,SET; bl $80093DEC` in an init names the sprite
set. Object fields: +$60 / +$64 x / y (8.8), +$68 / +$6C vx / vy, +$11 state, +$12 step, +$A bit $10 facing right.
Motions (`motions.py`): u16 offsets, then (frame, ticks) pairs ending 00fe (loop) or 00ff (stop).

### HP and damage

HP is argument r5 of $80093BB8 in an object's init. An ordinary enemy loses twice the shot's power (every weapon but id 14, which counts
once), the buster's power being 1, so HP here = MM10's / 2: springer 1 (only ice and
explosives get through its shell, everything else bounces and sets it springing: `shell10`, `mm6_blade10x.h`), axe 3, propeller gunner 1, spider 2, cannon 6, fort 12, its windows
7, shell 1. By touch 3 (springer, axe, gunner, spider, cannon, fort shells). Checked in play: the cannon falls to 6 plain shots, the gunner to 1, the axe loses 1 of 3 a shot.

### The Commando Bomb's blocks

Class 2 index $0F (record $803035B0). MM10's map holds the cells broken; the object writes the whole block over them (tables $80303640
whole, $80303688 broken) and puts the map back when weapon id 8, the Commando Bomb's blast, touches it. Here they are solid switch cells
(`cblock10` in `src/mm6_crossover9.c`), groups $10-$13 as MM2's Crash Bomber walls, so **every explosive weapon breaks them** (user's rule
for such walls; MM10 has only the Commando Bomb); `ai_cblock10` adds the explosion and its sound ($1F). Only the solid upper row of the
2 x 2 ones stops anything, as in MM10. They guard a large screw (page 4), a W-tank between two on page 18, a 1-UP (page 19). Tested with
Drill Bomb (0 and 3) and Crash Bomber (2); block 1 is made the same way. `MM6_CRASH_TRACE=1` logs them.

### Colours

Every colour in MM10's files is one of the classic NES emulator palette, and `mm6_select_mm9_color` picks the code that looks like it here, as for MM9. Compared with
frames of the Wii game: the ground's shade 8B7300 is NES $18, which this program's palette shows greener (so it is drawn as $17). Two sprite rows are free for
enemies, so where three kinds meet some take another's colours; `MM6X_DEBUG=1` lists them: spiders on pages 2, 13-15, 17, 18; cannon 6, 14;
seesaw 6, 7, 14, 15, 18, 19; propeller gunner 7-9, 20, 21.

### Moving colours

Until 2026-12-27 (issue 17) everything that moves by its colours stood still in MM10's stages: belts, water, rain, snow, sand, lava, lamps, circuits. Files and code are
MM9's (`../mm9/MM9_STAGES.md`, "Moving colours"): sections 4 and 5 of stNN.bin, and which palette a set colours is r7 / $20 at the stage handler's call of $80070D24
(id r3 = $8000 | set << 8, sequence r4). The table is `k_cycle` in `src/mm6_crossover9.c`. Set -> palette:

| Stage (handler) | Sets |
|---|---|
| Pump | 0 -> 2, 1 -> 3 |
| Chill | 0 -> 1, 1 -> 3 |
| Commando | 0 -> 2 |
| Sheep | 0 -> 0 |
| Nitro | 0 -> 2, 1 -> 3 |
| Solar $8005C858 | 0 -> 0, 1 -> 1, 2 -> 2, 3 -> 3 (belts), 4 -> 6 |
| Wily 1 $800EA868 | 0 -> 4, 1 -> 3, 2 -> 7 (the Archives' light) |
| Wily 2 $800ED47C | 0 -> 3, 1 -> 1 (belts) |
| Wily 3 $800EF21C | 0 -> 2, 1 -> 3, 2 -> 4 |
| Wily 4 $801092A0 | 0 -> 0, 1 -> 1, 2 -> 2, 3 -> 3, 4 -> 4, 5 -> 5 |
| Wily 5 $801090A8 | 0 -> 0 |
| Enker $800FDB28 | 0 -> 1 (belts) |
| Punk $801001A8 | 0 -> 3, 1 -> 2, 2 -> 4, 3 -> 5 |
| Ballade $801007E4 | 0 -> 4 (belts) |
| Endless Attack $8011B858 | 0 -> 5, 1 -> 8 (belts), 2 -> 9, 3 -> 10, 4 -> 1, 5 -> 11, 6 -> 12, 7 -> 0 (table $8067B4F0) |

Blade and Strike have none. Belts: three greens going round, 6 frames each (their palette's white is never seen). All just run, but:

- **Wily 1, set 2**: an Archive's room is dark until it wakes ($8010FE10 sets the state 0, 1, 2 at 0, 10 and 20 frames; `mm6_c10_archive_light`), then stays lit.
- **Wily 4, sets 0-3**, only in the eight lights' room and the one after it: black for 60 frames after he comes in, then the light comes up; the big screen
  (set 1) shows sequence 1 meanwhile, then sequence 0. A restart there finds it lit.

A belt keeps its colour row where a room has more than four palettes (`CY_BELT`): Ballade's page 9 had gold belts before, two Endless Attack segments blue or brown ones. Something
else gives way: the blinds on Ballade's page 10 are dark purple, not dark red; one column (5 cells) on Punk's page 11 is green (MM10: purple; before: red); the
4-cell ice box on Wily 2's page 0 is orange in the console's picture and painted in its own blue in the presented one (`mm6x_ice10_paint`, issue 144); spikes in Endless Attack's segments 13 and 24 have other colours.

### The Fort

Decoded from the centre's record $802F5C50 (init $800B9460, run $800B9698) and its parts' record $802F5E88 (class 2 index $12:
per-state tables at +$18 / +$40, offsets from the floor at +$F8, hit data at +$68 window, +$98 tank, +$B0 cannon; the shell is
class $B, $800BD70C). Hit data: 2 flag bytes (hurt box, attack box), then offset and full size as 8.8 (window 23 x 12, 2 px down;
tank 26 x 13 with no hurt box; cannon 18 x 11). Parts, from the floor below the centre: windows (-48, -84) and (48, -84) with 7 HP,
gate (0, 0), cannons (+-48, -104), body (0, 0, set $24 frame 0, 130 x 104), tanks (0, -8 / -24), flag (7, -60). The centre is the
placement, 52 px up, 12 HP.

Round (Normal): 30 frames; the centre looks down 28; the gate opens (frames 1-4, 6 ticks each), two tanks 40 frames apart (lanes
$200 on the floor / $2C0 16 px up, alternating, the first random), closes. Then each living tower in turn: the centre blinks and
looks at it 30 frames; the tower blinks, looks at the centre 30, then at Mega Man; its cannon turns a step every 8 frames to one of 5
angles (over 96 / 48 px away: 2 / 1 steps from straight up), 20 frames, one shell (up at $400, level on the outer angles; across
his distance in the time it falls, at least $200, straight up at most $200; +$40 a frame down up to $700; 1 HP), 20 frames, back.
The centre beaten: 4 explosions 15 frames apart, the gate stays open and lets out two tanks every 160 frames. Both towers beaten
too: 60 frames, the flag rises 16 px, 120 frames, the way on opens. Until then Mega Man is kept in the room.

In the crossover: the body (and the gate's shutter over it) is drawn into the background each frame by `fort_tick` (MM6 clears the
objects when a room changes), in BG rows 1-3, which page 10 does not use itself and lends (`mm6x9_row_own`, `mm6x9_lend_rows`: the
row's palette is the fort's while the camera is on page 10); while page 11 scrolls in, in row 1 only (the one both leave free) and only
cells well on the screen. Its 92 tiles replace tiles neither page 10 nor 11 shows; they go back when the camera has left page 10.
**Difference:** MM6's jump-shot reaches 65 px up and a tower window is 76-88 px up, so an invisible box 20 px tall under each window
passes its hits on (the fort waits for both towers). MM10's own jump was not measured.

Testing: crossover checkpoint pages, not MM10's: 3 and 12 spiders, 4-5 springers (4: the beam lands in spikes), 5 axes, 6 and 14
cannons, 7 seesaw and propeller gunners, 13 axes and spiders, 10 the fort's room. `MM6X_DEBUG=1` lists each room's kinds.

## Blade Man (the boss)

Class 1 index 0 (record $802F2650: init $8009D748, run $8009D8F8, states intro $8009D9B8, travel $8009DC8C, perch $8009E118;
his code ends at $8009F024); his blades are their own class (record $802F3420, run $800A2530). Sprite set $13. In the
crossover he is MM9's kind of Robot Master (`k_master` / `k_type` entries, `mm6_en9x_boss`), so MM6's boss room, its intro
(the fall, the crouch, MM10's motion 1) and the bar are used; `s_boss9` in mm6_enemies.c is indexed by `mm6x_x9_stage` and
MM10's stage kinds are game 9's. The AI and its numbers are in the comment above `ai_blade10` (`src/mm6_blade10x.h`).

- 28 hits, 20 frames without hits after one, 5 by touch, a blade 4. Nothing random: he goes round floor, right wall,
  ceiling, left wall (or back), clings 40 frames at each, fans 3 blades at Mega Man (5 in Superhero Mode, MM10's Hard),
  and before the floor dives at Mega Man and slides (Superhero Mode, MM10's Hard: then a dash along the floor, and flights slow to $580, not $500). Shot while clinging, he turns back (at most twice running).
- His air and dive pictures have their origin at his middle, as MM10's do (k_type `free`), so his box is centred on him
  everywhere. Colours: rows 2 / 3 = black, white, magenta / black, orange, white.
- Room: the walls are the page's border columns (16 / 240, as Concrete Man's), the ceiling and floor are probed.
- **Differences:** (sounds: MM10's blade throw $3F, Normal's, and wall landing $4E; MM9's shot / landing without MM10's archive); the 36-frame invulnerability some weapons get
  in MM10 is not there (not decoded which).
  Not seen on screen: a turn-back after a hit.

Testing: `--mm2-checkpoint 2410:22`, then right through the doors (`~/mm10-remix-test/boss/`); `MM6_ENEMY_TRACE=1` logs
his moves ("[master] travel 1 -> 2", "fan at 2: ..."); `POKE 03ED 01` (slot 8's hp) for the defeat.

### The screen before the stage

`src/mm6_intro10.c`, run by the hooks of MM9's (`mm6_intro9.c`): MM10's task $8004B7E8 and its boss object $800EFE28 / $800F0104 / $800F0264
from the player's `st_start.bin` and sprite sets $4C-$53; the steps and numbers are in the comment at its top. Compared with frames of
the Wii game: same order, places, colours and name; the stripes light up when he lands. Without the file MM6's screen comes.
**Differences:** 16 lines lower (whole attribute rows); black is drawn into the background, so he has no more sprites on a line than needed.
All eight have it: a master's sprite set, name and stripe colours (his five steps of the 46) are all in stage order.

## Triple Blade (weapon 58)

Blade Man's weapon, decoded from MM10's DOL (fire $8006B294, spawner $8007A86C, flight $8007AD38, its ends $8007AE10,
on a hit $8007B1B4); the numbers are in the comment at the top of `src/mm6_wpn10.c`. MM10's weapons are numbered from 58
(`MM6_WEAPONS_MM10_FIRST`) and owned by Robot Master beaten (`s10_won`, `mm6_weapons_set_mm10`); the pause menu has an MM10
column (columns 16-17), after MM9's and before Rush's. Its tiles are sprite set $101 from `obj_fnt.bin`, converted after MM9's by `mm6_en9x_weapon_chr`
(tiles 117-144); its pictures are the generator's `tens` list (`tools/crossover/weapons/gen_weapon_data.py`): two tile
sets, the ground fan's and the air's, since one volley is out at a time. Mega Man's colours: $20 white, $14 purple (MM10's
palette 3, $802EE980: $FFFE, $B83E).

- New B press, 1 of 28 units a volley; only when the last volley is all gone. Three blades from 21 px ahead, 11 above his
  feet, straight on at $580: level, 16.9 and 33.75 degrees up, or, jumping, down. Through terrain; off screen + 4 px gone.
- Box 6 x 6, power 2; a boss takes 1, or the chart's damage when he is weak to it (MM10_WEAKNESS.md). An enemy it kills does not stop it; a shield sends it back
  up, harmless (MM10's reflect sound $3E).
- **Differences:** MM10 lets one volley hit a boss twice (blade ranks against his invulnerable frames); here the first
  blade takes his 20 frames. The throw sound is MM10's own (effect 2; MM9's shot without its archive). No menu icon was found in MM10's
  files: the icon is the steep blade's picture (MM10 frame 0).

- **Saving:** save file version 23 (`src/mm6_save.c`) adds file byte 116, `mm6_weapons_mm10()` (bit 0 Triple Blade);
  older saves load with none. Checked: beating Blade Man writes 1 there; CONTINUE loads it, and in another stage the pause
  menu (DOWN from the top row first, then RIGHT) reaches the MM10 column and the weapon fires.

Testing: `MM6_WPN_MM10=1 MM6_WPN_EQUIP=58` (owned and equipped) in `~/mm10-remix-test/tb/` (fire on the ground and
jumping at the stage's start) and `~/mm10-remix-test/tbb/` (against Blade Man: "[enemies] boss hit ... shot $E2").

## The other seven weapons (59-65, 2026-12-22)

`src/mm6_wpn10b.c`; costs, speeds, boxes, addresses and differences are in the comment at its top. Beating a master gives his weapon:

| | Weapon | Master | Menu | What it does |
|---|---|---|---|---|
| 59 | Water Shield | Pump | W.SHIELD | eight bubbles round Mega Man; B again lets them go in a widening ring |
| 60 | Chill Spike | Chill | C.SPIKE | an arc that sticks to floor, wall or ceiling as ice; an enemy it does not kill is frozen for 240 frames |
| 61 | Commando Bomb | Commando | COM.BOMB | steered with the pad; on terrain flames run along the surface. Breaks what bombs break |
| 62 | Thunder Wool | Sheep | T.WOOL | a rising cloud, then lightning down to the floor |
| 63 | Rebound Striker | Strike | R.STRIKE | bounces, faster and stronger each time |
| 64 | Wheel Cutter | Nitro | W.CUTTER | rolls and climbs; held against a wall it carries Mega Man up |
| 65 | Solar Blaze | Solar | S.BLAZE | a ball that splits into two arcs |

- Sprite sets $102-$108 (`mm6_en9x_weapon_chr`), pictures in the generator's `tens` list, colours from MM10's palettes ($802EE950; the wool's and the
  blaze's yellow is $27, as $28 is green in our palette). The arc's middle, drawn twice in MM10, is drawn once (sprites on a line).
- Frozen enemies use Ice Slasher's freeze: they stop where they are, also in the air (MM10's fall), and keep their colours. MM10 has the freeze on about 20 kinds, here
  every enemy but bosses has it.
- Saves: byte 116 has a bit for each (Sheep Man's seen). Savestates: record 112 bytes, 105 still loads by the code (not tried: the engine takes only states of the same build).
- Copy Robot does not use 59, 61, 62 and 64.
- Checked on screen: all seven fired, on floors and walls, the lift, steering, Blade Man's bomb blocks and Chill Man's ice, the menu, the award and weapon-get
  screen after each of the seven masters; a savestate with each one out replayed pixel for pixel. Not checked: the sounds by ear, shields and ladders.
  Each was also fired in a stage of another game (MM1-MM5, MM9). Water Shield's bubbles stay while Mega Man bursts, as Jewel Satellite's jewels do.

Testing: `~/mm10-remix-test/w10/run.sh STAGE PAGE WEAPON OUT FRAMES EVERY`; `MM6_BOSS_HP=n` caps a boss's energy at his first hit (to see an award quickly).

## The other seven stages: terrain (2026-12-22)

Pump, Chill, Commando, Sheep, Strike, Nitro and Solar Man's routes are in `k_route9` (`src/mm6_crossover9.c`) with their spawns, doors,
restarts, links where a way forks (Pump page 9, Commando page 5) and up to five parts of 256 blocks; more than 32 pages works (Pump 35,
Commando 37). Belts, water and ice act; the shutters of the mini-boss rooms work (MINIBOSSES.md).

- **Checked:** every page (209) beside MM10's own map; all eight stages start from the select page; the walk from the last room through
  both doors into the boss's room in all seven.
- **Colours:** the files' colours are an NES palette's, but not the renderer's; `mm6_select_mm9_color` maps
  them by look (for MM9 too).
- **Strike Man's rocket balls** (WAVE_NEEDLE / WAVE_LAND, `ai_wave10`): in; a shot starts them, not his touch (contacts $800A9580, flag 1); falling they hit him on the
  head (a second attack box, 5 / 3 damage). The lifts carry Mega Man over the last room's wall.
- `has_ai_in` (`src/mm6_enemies.c`) looked MM10's kinds up in MM2's table, so a kind whose number MM2 lacks was left out; fixed.
- **Mini-bosses** (Strike, Sheep, Solar): in, see MINIBOSSES.md.

## The other seven stages: enemies and gimmicks (2026-12-22)

Every enemy and gimmick kind MM10 places in the seven stages is in, except the co-op blocks (MM10 deletes them with one player). One file a
stage, `src/mm6_e10_*.h`, read several times by `mm6_enemies9x.c` through `mm6_e10_all.h` (E10_ENUM the T_ numbers, E10_MAPS colour maps,
E10_ROWS the k_type entries, E10_CASES the AIs, E10_TICK a stage's own frame, E10_CODE). All of them end up in one C file: names must differ
between stages. Kinds may number 192 (`Kinds` in mm6_enemies9x.c).

What each does, its record in the DOL and how it differs from MM10: `ENEMIES_pump.md`, `_chill`, `_commando`, `_sheep`, `_strikesolar`, `_nitro`.
Kinds in several stages: shield attacker and Big Eye (chill's file), SU-JI (pump's), countdown bombs (nitro's).

Terrain that changes is switch cells (`add_alt`, 1024 for all stages; a full table is reported): groups 5 lockers, 8 `M9_SW_PIT` the mines' pits,
10 `M10_SW_ICE` the ice (9 is MM3's shutters), $10-$13 the bomb blocks, $40 on `M10_SW_CYBER` Sheep Man's vanishing sets. Stage RAM: chill's tick uses bytes 0-13,
nitro's traffic and pump's water their own; a kind that lives in several stages must not use it.

Not done: a play through each stage from start to end, the sounds by ear.

## The other seven Robot Masters (2026-12-22)

One file each, `src/mm6_b10_*.h`, read several times through `mm6_b10_all.h` (B10_ENUM, B10_MASTERS the k_master entry, B10_ROWS, B10_MATES kinds of their
own he makes, B10_CASES, B10_CODE), and one note each, `BOSS_*.md`. Common facts:

- Superhero Mode plays MM10's Hard, difficulty **3**: Pump Man's wave, Strike Man's spin, Chill Man's five spikes, Solar Man's rain, Commando Man's punch and Blade
  Man's dash exist only there.
- While the energy bar fills MM6 steps the intro's pictures once in 4 frames, about 28 steps in all: MM10's ticks are divided by 4.
- MM6's random numbers alone repeat a fight's moves from run to run: the frame, both positions and his hp are mixed in, with MM10's odds.
- A stage's own tick may use the stage RAM a boss's state is in (MS_A up): keep clear of it.
- A colour of 16 up in a k_master row is the next sprite set's (what he throws).

## Wily's castle (st09-st0d, 2026-12-22)
Crossover stages 139-143 (`MM6X_WILY10_FIRST`), MM10 stages 8-12 here. Routes, restarts and shutters: `k_route[MM10 + 8..12]` in
`src/mm6_crossover9.c`; the flow (select page's centre once all eight weapons are there, one stage after the other, save version 24): `src/mm6_wily10.c`;
Wily 4's ten teleporters and eight rematches: `src/mm6_wily10h.c`; each stage's frame and its own enemies: `src/mm6_e10_wily.h`.

| Stage | Pages | Restarts (page) | Boss: class 1 index, page (record, init, run) |
|---|---|---|---|
| Wily 1 | 46 | 5, 31, 44 | Weapons Archives $10, variants 0 / 1 / 2 on pages 4, 30, 45 ($8030C878, $8010FA28, $8010FCBC) |
| Wily 2 | 33 | 12, 29 | page 8 Solar's fire bird $0A ($80300D60), page 13 Sheep's bulbs $09 variant 1 ($802F93B8), page 32 the crab $0F ($8030AA28, $80106638, $80106954) |
| Wily 3 | 36 | 11, 34 | Block Devil $12, page 35 ($8030D3D8, $80117570, $80117758) |
| Wily 4 | 17 | 6, 7 | rematches on pages 8-15, Wily Machine $13, page 16 ($80310A68, $8011BED0, $8011C200) |
| Wily 5 | 19 | 14 | the capsule $11, page 18 ($8030C8F8, $80110848, $80110ACC) |

Bosses: `CASTLE_archive.md`, `CASTLE_crab.md`, `CASTLE_block.md`, `CASTLE_machine.md`, `CASTLE_capsule.md`; story, five maps, ending: `CASTLE_map.md`.
Switch groups of the castle: 12 the Block Devil's floor, 13 the second Archive's floor, 14 / 15 Wily 3's lift, $7F Wily 2's belts; 1 `M10_SW_EXIT` what a beaten mini-boss opens.
Wily 2's mini-bosses (pages 8 and 13) and the castle's gates: `MINIBOSSES.md`, `src/mm6_e10_mini.h` (`k_gate10`). The first two Archives' rooms have gates too, held
shut while the fight is on (`sram()[13]`); the Archive's floor ($170-$177) and Wily 4's shutters stay out of `shutter10`.
The castle's own enemies and hazards (presses, belt sensors, drill moles, lamps): `ENEMIES_wily.md`. The block for two players (COOP_BLOCK_WILY 02051205) is left out: MM10 removes it with one player.

### Wily 5's low gravity
The stage's own handler ($8010A69C) sets Mega Man's gravity to 40 % through $80074E40, on every page: $19 a frame, not $40, same start, same $700 at most
(`low_gravity10`, `src/mm6_e10_wily.h`). A full jump is 128 px high, elsewhere 52. Not while he is knocked back.

### Wily 3's lift
Class 5 index $11 (record $80305960, init $800EDCD0, run $800EDEE0, moving $800EE4D0, arrival $800EE738; set $48). It is not in the stage's placements;
shafts are pages 3-9 and 22-29. It waits 240 frames, rises $100 a frame; standing more than 16 px beside its middle steers it (+4 against the way it goes,
+2 up to $100, -2 with nobody at a side); at the top the way out is built a block every 5 frames (tables $80305A10, $80305A60).
**The camera** goes up with it, as in MM10 (`mm6_tall.c`: each shaft is a room higher than the picture). The stage's own routine ($800EF6C4, by way of
$802EA328[11]; its state at $8050FFEF) watches the doors: once he is through the one at the bottom (state 1) it runs script $80306788, which gives the camera
view $80306700 and the lift to follow (object 6); through the one at the top (state 3) script $803067A0 takes both away. View kind 3 ($8003F108) puts the
middle of the picture $5800 + $800 over the lift's from the first frame on, so the lift stays at y 208 of 224 lines wherever he is; it waits there and it stops
there, so the picture never stands against an end of the shaft. x is the room's. Who is under the picture's edge is lost ($80075714).
The shutter at the top waits for the lift (`mini_tick`): who flies ahead of it would leave the shaft out of the middle of a room (MM10: not looked up).
Differences: with two players the rooms change (as with Splash Woman's bubbles) and it comes along; it is 12 sprites wide and flickers;
the floor it starts from is made of the bridge's blocks (MM10's is not in the map: inferred), and it waits at x 128, MM10's at x 48, under the door
($803066E0, $803066F0). A search over its physics (8-frame steps) finds a way past the spikes in both shafts.

### Tests
`links.py STAGE.. | -r FILES` walks every link between rooms (`F` = frames). QA: `MM6_WILY10_OPEN=1` opens the castle, `MM6_WILY10_CLEAR=n` clears each stage
after n frames, `MM6_WILY10_TRACE=1`, `MM6_WILY10_MASK=hex` rematches won, `MM6_WILY10_REFIGHT_HP=n`, `MM6_QA_BEAM=x:y` where he lands on a QA restart.
A QA start on Wily 4's page 7 needs `MM6_WILY10_MASK=FF`: it is a restart only after the eight rematches (else he lands in the pipe and dies).
Links that a boss room (Wily 1 4-5, 30-31) or a press (Wily 2 11-12) stops in the walker are fine. Seen together 2026-12-22: select page, story, maps, five
stages, ending and back; every boss beaten with its energy cut short; savestates taken in each boss fight go on picture for picture in a fresh start.

## Played start to finish (2026-12-26)

As MM9's (`../mm9/MM9_STAGES.md`, same heading): all stages, the castle to its ending, the three special stages, every Endless segment.

- **Blade Man**: the Fort's door never opened, so the stage could not be finished (`shutter10`, `mm6_castle9x.h`). The seesaws' arms swung for
  ever, and two seesaws (pages 15, 19) went away at the picture's edge.
- **Strike Man**: the second goal was shut before he came (both have the same crossbar, so their cells share ids).
- **Sheep Man**: the fold-out steps vanished, and on page 15 the towers took their object places (`mm6_e10_sheep.h` keeps some free).
- **Punk**: the seesaw carts stood 16 px too deep, on the floor under the spikes instead of on their points: impassable (`ss_ground`). A cart
  lost its far platform when he walked back (`mm6_en9x_owned`: a part goes only with its owner).
- **Wily 5**: in the low gravity he hung in the landing, and a jump could not be cut short (the two rules on his y speed in MM9_STAGES.md).

## Tools

`mm10lib.py` (`MM10_FILES` names the folder of the unpacked files), `spawns.py`, `grid.py` (the room grid): `python3 -I X.py tools/crossover/mm10 STAGE`.
`sets.py` (frame 0 of each sprite set), `frames.py DIR OUT.png SET...` (every frame of sets), `motions.py SET...` (their motions).
