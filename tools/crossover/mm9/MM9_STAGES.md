# Mega Man 9 stages in the crossover

Source: the player's own Mega Man 9 (WiiWare, USA), decrypted and unpacked. No game data is in this
repository: `src/mm6_crossover9.c` holds offsets, a file checksum and the route of each ported stage.

Run: `--mm9-dir DIR --mm2-stage concrete`. Route: `tools/crossover/qa/routes/mm9-concrete.route`
(pad only, start to the boss room). DIR holds `st08.bin`, `shp.bin` (the shop), `rockman9.brsar` (music and sounds; without it MM6's play), `wsc_nrm.bin`, `obj_dat.bin` and `obj_fnt.bin` (without the last three: terrain only), or is a folder above `02_0000000d/` or
`game/02_0000000d/`. The option is optional: without it nothing else changes.

## State (2026-12-19)

| | |
|---|---|
| Concrete Man (st08, crossover stage 83) | terrain, ladders, spikes, camera rooms, two checkpoints, boss doors |
| Moving blocks | done (`src/mm6_enemies9x.c`): the pit on pages 19-21 is crossed with the pad only |
| Items | done: small / large life, large weapon energy and the 1-UP become MM6's own pickups (`mm6_en9x_item`); the 3 screws are E-tank objects of their own kinds (`mm6_tanks.c`, `mm6_shop.c`). They stay where they are placed; not checked: whether MM9 lets placed items fall |
| Shop and screws | done (`src/mm6_shop.c`, below) |
| Enemies | done, all seven kinds (below) |
| Boss | done: Concrete Man (below) |
| Weapon | done: Concrete Shot (below) |
| Music and sounds | done (`src/mm6_music9.c`, below) |
| Not done in it | his own intro screen (MM6's stock one is shown, with MM9's tune), stage select entry, water and waterfall animation, things drawn in front of the player |
| Other seven Robot Masters (76-82), Wily 1-4 | numbers reserved for 76-82; no routes |

## Stage file (stNN.bin, big-endian)

01 magma, 02 hornet, 03 galaxy, 04 tornado, 05 jewel, 06 splash, 07 plug, 08 concrete, 09-0c Wily 1-4.
u32 count, then count + 1 section offsets, stored shifted left by 1 (bit 0 is a flag).

- 0: three u32 offsets: blocks (4 x u16, TL TR BL BR: tile << 6, flips bit 4 x / bit 5 y, palette bits 0-3), a u16
  collision attribute per block, rooms (16 x 14 u16 block numbers).
- 1: 20-byte header (u16 at 4 = tile bytes / 8), 4bpp 8x8 tiles, 32-byte palettes. Palettes are **5-5-5
  RGB, red on top, with a 0 bit below** (`mm6_select_mm9_color`; read as RGB565 the blues and greys come out wrong).
- 2: palette animation. 3: empty in st08. 4, 5: small, not decoded.
- 6: u32 offset, then stride, filler room, width, height, room grid.

Collision (st08, read off the map and confirmed by walking it): 0 air, 1 solid, 2 ladder, 3 ladder top, $801 spikes.
Bit $200 is drawn in front of the player: bushes, waterfalls and the false floor blocks (passable), or a solid
cell behind a waterfall ($201). $200 is inferred from where it stands, not from the code. Other stages also use $1001 (Tornado) and $8000 and up (Splash, Wily 2 / 4): unknown.

Placements: `wsc_nrm.bin` part NN: 12-byte type records (u32 type id first), then 8-byte spawns (0, x, y, type
index) in stage pixels. The file also holds the types' names, in type order (`spawns.py` prints them).
st08: 020600xx items (life / weapon energy S L, 1-UP, screws), 010500xx camera gates and boss doors, 010504xx the
moving blocks, 01020000 METTOLE, 010210xx CANNON, 01020200 GABYOU, 01020e00 SPIDER_ROBO, 01021500 JUMP_ROBO, 01021600
HOLE_ZAKO, 010226xx ELEPHANT, 01022a00 BARD_ZAKO.
Player spawns (DOL $802711D4 for st08): 20 bytes: camera x, y, player x, y (8.8), facing; start, checkpoint 1, 2.

## Objects

`src/mm6_enemies9x.c` documents the three files and is the place to add kinds: `k_type` (type id, sprite set, box), an AI in
`mm6_ai9`. `obj_dat.bin` part = sprite set (layouts, motions), `obj_fnt.bin` the same part's 4bpp tiles and palette. All
sprite sizes and flips are read; attributes other than 0 are refused. Rooms (runs of pages) get two sprite colour rows and 96
sprite tiles of their own; `MM6X_DEBUG=1` prints them.

Where the code is (DOL addresses): object classes are records {init, run, end, base init, $800E8C9C}; a master table per
family lists them by the type's third byte. 0105xxxx: master $80280390 (kind 4, the blocks: $8027F888). The init reads the
type's fourth byte for its state table and sprite set (r13 = $804F4660). Object fields: $60 / $64 x / y, $6C y speed, $74 y
acceleration (all 8.8), $3C the solid box, $14 the type's fourth byte, $12 the step, $16 a timer.
`$800B6010` = the player stands on the object, `$80080484` = how far it is outside the 256 x 224 view.

## Concrete Man's enemies

| Type id | | Hits (buster) | Contact |
|---|---|---|---|
| 01020200 | Gabyoall: buster shots stop it for 120 frames, other weapons destroy it | - | 3 |
| 01020E00 | spider robot on its thread | 2 | 3 |
| 01021000 / 01 | cannon, facing left / right | 6 | 3 |
| 01021500 | jumping robot | 6 | 4 |
| 01021600 | pit robot, rises out of a pit and shoots both ways | 1 | 3 |
| 01022A00 | bird with an egg, which lets small birds out | 1 | 4 |
| 01022600 / 01 | elephant, with the rolling / the bouncing ball (pages 8, 10 / 9); locks the camera | 15 | 5 |

**The elephant** needs up to 103 sprite tiles, an NES has 64 sprites. Its teal body is drawn into the background: composed over
the stage's cells each frame, tiles after the stage's own (`mm6x9_ntiles`), colours in a BG row its pages do not use
(`mm6x9_row_free`). Eye, tusks, tongue and the ball are sprites. Pictures that follow each other have sprite tile ids of their
own, and the background follows one frame behind, with the sprites. With the ball, its details and the player on a line there are
up to 12 sprites where an NES shows 8, so the ball flickers.

Differs from MM9: one hit box per enemy; kills use MM6's explosion and item roll (MM9's drop table is filled at run time, not
found), eggs and small birds drop nothing; no reactions to MM9's own weapons; shots use MM6's skin colour row.

Testing: `qa/routes/mm9-concrete.route` was made before the enemies and no longer reaches the boss room (knockback). To reach a room:
`--mm2-checkpoint 2410:PAGE` with the route line `2450 POKE 04CB EE`.

## Concrete Man (boss)

`ai_concrete` in `src/mm6_enemies9x.c` (the numbers are in the comment above `ai_con_body`), MM9 class `$80262CD8`, sprite set
`$40`. 28 hp, contact 5, concrete 4, 20 frames without damage after a hit. Three moves, picked by distance: concrete (three lobbed
shots, or one level one close up), a run to the wall, and a leap over Mega Man with a dive that stuns him on the ground for 70 frames.

- Wet concrete holds Mega Man (grey, no input) until 40 new button presses or until the boss strikes. The presses are counted from
  `$40` against the shot's own copy: `no_input` clears `$40`, so `$42` would show a held button as new every frame.
- Concrete on a wall or floor becomes a 16x16 block for 121 frames: solid, stops buster shots, broken by his run and landing.
- The room's two border columns are solid for him and the concrete (`con_solid`): the closed door is not solid in the map.
- MM6 runs the intro (`$93` in slot 8): `mm6_en9x_boss` gives it his drop and pose frames and the colours of sprite rows 2 and 3.
- Sprite tiles: his 13 pictures do not fit together. The pass at 3F:E1E1 notes which one it draws and the NMI hook at 3E:C02E
  loads its tiles (up to 37) with the sprite DMA. Loading them from the main loop garbles him on busy frames. Each picture is cut
  into 8-line bands with as few sprites as possible; alone he stays within 8 a line but for 4 lines of one picture. With Mega Man
  or concrete on the same lines he flickers as on a NES (the NO FLICKER option stops it).
- Damage (`boss_hits`, `k_concrete` in `src/mm6_weak.c`): buster 1, full charge 3; weak (3) to Hyper Bomb, Crash Bomber, Hard
  Knuckle, Drill Bomb, Napalm Bomb and Flame Blast. These picks are ours: MM9's own weaknesses are MM9 weapons.

Testing: `--mm2-checkpoint 2410:22` (the corridor before the door; 23 = the room itself), then `POKE 04CB EE` at 2450.
`MM6_ENEMY_TRACE=1` prints his moves, stuck / free, stun and where each block lands. `qa/hit_probe.py concrete` does not reach him:
its menu keys now open Cut Man's stage (look for `stage 83` in the hit lines).

## Concrete Shot (weapon 50)

`src/mm6_wpn9_concrete.c` (MM9's numbers are in its header comment), won from Concrete Man. 2 of 28 units a shot, three shots and
blocks out at once. On terrain it hardens in 8 frames into a solid 16x16 block for 120 frames, 30 once Mega Man stands on it.
An enemy it kills becomes a falling block where it was; one that survives takes the shot.

- Tiles: sprite set `$108`, 24 tiles after a **12-byte** header (other sets: 20) and no palette. `mm6_en9x_weapon_chr` converts
  them at start. Two tile sets: the rubble and the flying shot do not fit together, so a block that breaks while a shot
  flies shows its cracked picture instead.
- Ownership is `s9_concrete`, not a bit of the beaten mask (64 bits, stage 83). Save: byte 50, still version 17.
- Menu: its own column MM9 at the right end, so last in the L / R order.
- Differs from MM9: every ordinary enemy up to 40 px wide can become a block (MM9 lists 37 kinds); conveyor belts do not move
  blocks; bosses take buster damage (1), as the boss weak to it in MM9 is not in.
- Savestates belong to one build (the engine checks the patched cartridge), so ones from before the weapon do not load.
- QA: `MM6_WPN_CONCRETE=1` owns it, with `MM6_WPN_EQUIP=50` it stays equipped. With the buster selected the pause menu opens on
  the row above the weapons: a route needs DOWN before LEFT / RIGHT scroll.

## Music and sounds

`src/mm6_music9.c`: a sequencer and sample player for `rockman9.brsar` (NW4R sound archive; its head comment has the format
and the rules). Not a 2A03: MM9 plays short sampled pulse / triangle loops and drum samples from four sequences a song.

- Songs: the stage, the boss fight, the stage start (also under MM6's boss intro), stage clear, weapon get, game over and the
  shop (what played before comes back after it). Asked for by MM6's own requests (`mm9_song_for`, `mm6_music.c`); the other
  stages need only their song's number there. The continue screen keeps its random pick of the six games.
- Effects: the blocks, all enemies that have one in MM9, the boss, Concrete Shot (in every game's stages), the shop and screw
  pickups. Mega Man's own sounds, enemy hits and the boss bar stay MM6's. `SFX9(mm9, mm6)` names the MM6 stand-in. The pit
  robot's shot and rubble keep MM6's: no call for them was found in MM9's code.
- MM9's rule is kept: an effect takes NES channels (music is silent on them meanwhile) and yields to a more important one.
- Loudness: `GAIN` puts the stage music at the A-weighted level of the other games' (about 1,060 against 830-1,470).
- Checked: pitch and time of the notes in recordings against a separate decoder of the sequences (best at 0 ms and at the
  right key); not against a recording of the real MM9. State: `mm6.music9`, empty while nothing plays.
- Trap: the waves sound an octave above their key numbers (key 60 plays 523 Hz), so sequence keys read an octave low.
- Trap: a wave's loop end is the last sample played, not one past it.
- QA: `MM6_MUSIC_DEBUG=1` prints each song and effect; record with `--wav-out`.

## Item shop and screws

`src/mm6_shop.c`. There only when `shp.bin`, `obj_dat.bin` and `obj_fnt.bin` are; without `--mm9-dir` nothing changes.

- Screws: small 2, large 20, at most 999. Placed ones as in MM9; in **every** stage a kill that MM6 leaves without an item
  drops a small one in 24 of 224 (MM9's 24/256 of all kills; MM6's own drop rates stay).
- Shop: **B on the stage select**. Ten items at MM9's prices. Bought things are saved at once (save version 17).
- Eddie call and guard power up: the pause menu's tank box (Left / Right, shown when owned) or the Use-tank button. Beat
  call and shock guard work by themselves (pit; spikes). Costume and hairstyle change the two figures in the shop.
- Our choices: the texts are ours (MM9's stay in the player's files, unread); energy tanks stop at 4, because a save
  gives back at most 4; the hairstyle shows only in the shop, not on Mega Man in play. Off in co-op.
- Trap: 3E:D9CD (MM6's terrain probe) takes its object from $8F, not X.
- Trap: sprite set 1 (common items) ends inside its last tile and has no palette.
- QA: `MM6_SHOP=screws,eddie,beat,guard,shock,looks`, `MM6_SHOP_TRACE=1`, `MM6_SCREW_DROP=1`, `MM6_EDDIE_GIFT=0-6`.

## Fitting MM6

- A room is 14 rows, a page 15: rooms sit one row down; row 0 repeats the room above.
- MM6 allows 256 32x32 blocks per stage, Concrete Man's route needs 340. `M4Layout.split` converts a stage in two
  parts that overlap at a vertical room change; `tsa_part` re-points the stage's bank aliases by the camera's page.
- 5 BG palettes into 4 rows: `build_palettes` shares a row between palettes never on screen together.
- Pages are limited to 32; Concrete Man uses 24.

`limits.py`, `blocks32.py`, `collide.py`, `spawns.py` and `render.py` are the analysis scripts (`python3 -I X.py DIR`,
DIR = tools/crossover/mm9; the environment variable MM9_FILES names the folder of the unpacked files).
