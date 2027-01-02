# Mega Man 9 stages in the crossover

Source: the player's own Mega Man 9 (WiiWare, USA), decrypted and unpacked. No game data is in this
repository: `src/mm6_crossover9.c` holds offsets, a file checksum and the route of each ported stage.

Run: `--mm9-dir DIR --mm2-stage concrete` (or magma, hornet, galaxy, tornado, jewel, splash, plug). Route: `tools/crossover/qa/routes/mm9-concrete.route`
(pad only, start to the boss room). DIR holds `st01.bin` - `st08.bin`, `shp.bin` (the shop), `rockman9.brsar` (music and sounds; without it MM6's play), `wsc_nrm.bin`, `obj_dat.bin` and `obj_fnt.bin` (without the last three: terrain only), `demo03.bin`, `demo04.bin`, `demo05.bin`, `dm04_txt_en.bin`, `m_demo01_en.bin`, `font_pal.bin` (castle map and ending; without one of them neither comes), on their own or in the `.app` archives, at any depth (`src/mm6_versions.c`; any region).
Needed to play since 2026-12-25; headless runs go without it, and then nothing else changes.

What is not the same as in Mega Man 9 is listed in [DIFFERENCES.md](DIFFERENCES.md): change it with every change that adds, removes or
finds a difference.

## State (2026-12-20)

| | |
|---|---|
| Concrete Man (st08, crossover stage 83) | terrain, ladders, spikes, camera rooms, two checkpoints, boss doors |
| Moving blocks | done (`src/mm6_enemies9x.c`): the pit on pages 19-21 is crossed with the pad only; MM9's landing on their edges and the ride above the picture since issue 46 |
| Items | done: small / large life, large weapon energy and the 1-UP become MM6's own pickups (`mm6_en9x_item`); the 3 screws are E-tank objects of their own kinds (`mm6_tanks.c`, `mm6_shop.c`). They stay where they are placed; not checked: whether MM9 lets placed items fall |
| Shop and screws | done (`src/mm6_shop.c`, below) |
| Enemies | done, all seven kinds (below) |
| Boss | done: Concrete Man (below) |
| Weapons | done: Concrete Shot and the other seven bosses' (below) |
| Music and sounds | done (`src/mm6_music9.c`, below) |
| Boss intro | done, all eight (`src/mm6_intro9.c`, below) |
| Stage select | done (`src/mm6_select.c`, below) |
| Other seven Robot Masters (76-82) | terrain, moving parts, enemies, two mini-bosses and the bosses are done (below). Not played from start to finish; only single rooms and the boss rooms were tested |
| Wily 1-4 (84-87) | terrain, floating, moving colours, the enemies they share with the eight stages, songs, flow and save, the castle's own enemies, moving things and items (below). All bosses, Wily 2's mini-boss, Wily 4's teleporters and rematches, castle map and ending (below). Tested fight by fight, not played from start to finish |
| Special stage (88) | terrain, enemies, four mini-bosses, Fake Man, entry on the last select page, save (below). Every room change and the fight were tested one by one, not played from start to finish |
| Endless Attack (89-130) | 34 segments and 8 arenas: terrain, enemies, breakable blocks, the chooser, teleporters, the arenas' Robot Masters, screen count, level, one life, record in the save, entry on the last select page (below). All 42 starts, a teleporter chain, the record and 7 of the 8 arenas were tested; not played for long. The count shows at the top right in play (`mm6_end9_paint`, over the picture) |

## Stage file (stNN.bin, big-endian)

01 magma, 02 hornet, 03 galaxy, 04 tornado, 05 jewel, 06 splash, 07 plug, 08 concrete, 09-0c Wily 1-4.
u32 count, then count + 1 section offsets, stored shifted left by 1 (bit 0 is a flag).

- 0: three u32 offsets: blocks (4 x u16, TL TR BL BR: tile << 6, flips bit 4 x / bit 5 y, palette bits 0-3), a u16
  collision attribute per block, rooms (16 x 14 u16 block numbers).
- 1: 20-byte header (u16 at 4 = tile bytes / 8), 4bpp 8x8 tiles, 32-byte palettes. Palettes are **5-5-5
  RGB, red on top, with a 0 bit below** (`mm6_select_mm9_color`; read as RGB565 the blues and greys come out wrong).
- 2: more palettes, not used here. 3: empty in st08.
- 4, 5: palette cycles (water, lava, lights). Both begin with a u32 offset per set. 4, the colours: u8 frames, u8 first and u8 **last**
  colour (not a count), 0, then the frames' colours (u16 5-5-5). 5, the timing: a u16 offset per sequence (from the set), each of
  pairs u8 frame, u8 ticks; ticks $FE starts again, $FF stays. Which palette a set colours is in the DOL (calls of $800BB4E8 in the stages' handlers).
- 6: u32 offset, then stride, filler room, width, height, room grid.

Collision (st08, read off the map and confirmed by walking it): 0 air, 1 solid, 2 ladder, 3 ladder top, $801 spikes.
Bit $200 is drawn in front of the player: bushes, waterfalls and the false floor blocks (passable), or a solid
cell behind a waterfall ($201). $200 is inferred from where it stands, not from the code; Tornado's clouds have it too. Other stages also use $1001 (Tornado) and $8000 and up (Splash, Wily 2 / 4): unknown.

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
found), eggs and small birds drop nothing; shots use MM6's skin colour row.

Testing: `qa/routes/mm9-concrete.route` was made before the enemies and no longer reaches the boss room (knockback). To reach a room:
`--mm2-checkpoint 2410:PAGE` with the route line `2450 POKE 04CB EE`.

### Concrete Man's stage: issue 96 (all from MM9's program)
- **When a placement wakes** (`$800EA2E4`): its x within 144 px of the camera's centre, its y within 128. It sleeps again when it and its object are beyond 152 / 136, and can come once more. A wide picture shows more than
  that, so a place that makes things (birds: class `$802686A0`, `$8006DF4C`) must ask for itself: -16 to 271 on the screen.
- **Items** (pool 6, class `$80274B58`, `$8009C4E4`): byte 4 of the type's record is 2: down to the first cell that is neither air nor a ladder, and to that cell's top (`$800A43B4`). All of MM9's; MM10 has a few with 5: they stay.
- **Gates** (GATE_L) at x 2040, 2296, 2552 and 2808: each elephant has a room of one page and comes when he enters it.
- **Sounds**: `$17` SE_ENERGY is only the three rings after a Robot Master (`$800423BC`); refilling (`$800B593C`, `$800B5A38`) is `$06` SE_GAGE for each unit. MM10: `$23` and `$34`. Enemy bullets: `$3D` SE_EM_SHOT (`$80072D04`).
- **Mega Man in concrete** (`$800AF8CC`): motion `$19` of set `$140` (picture 18) in colour set 15. His colour sets are 8 colours each from `$8027EBA8`: 0 blue ... 14 ink, 15 concrete.

## Concrete Man (boss)

`ai_concrete` in `src/mm6_enemies9x.c` (the numbers are in the comment above `ai_con_body`), MM9 class `$80262CD8`, sprite set
`$40`. 28 hp, contact 5, concrete 4, 20 frames without damage after a hit. Three moves, picked by distance: concrete (three lobbed
shots, or one level one close up), a run to the wall, and a leap over Mega Man with a dive that stuns him on the ground for 70 frames.

- Wet concrete holds Mega Man (MM9's grey picture, below; no input) until 40 new button presses or until the boss strikes. The presses are counted from
  `$40` against the shot's own copy: `no_input` clears `$40`, so `$42` would show a held button as new every frame.
- Concrete on a wall or floor becomes a 16x16 block for 121 frames: solid, stops buster shots, broken by his run and landing.
- The room's two border columns are solid for him and the concrete (`con_solid`): the closed door is not solid in the map.
- MM6 runs the intro (`$93` in slot 8): `mm6_en9x_boss` gives it his drop and pose frames and the colours of sprite rows 2 and 3.
  MM6 draws once in 4 frames while the bar fills (28 steps), so `mm6_en9x_pose` picks the picture for each step from MM9's ticks, called from
  the wait in that loop (`on_wait`, 3E:C5F6, `src/mm6_enemies.c`; 2026-12-24). **Do not change the tables** (`k_master[].intro`, `k_con_intro`)
  for this: they go into the cartridge's banks, and a savestate only loads with the same cartridge (`cyc_prg_hash`). MM10's hold steps already.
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
- Ownership is `s9_won`, a bit for each MM9 stage, not the beaten mask (64 bits; these are stages 76-83). Save: byte 50, still version 17.
- Menu: MM9's two columns are at the right end, so last in the L / R order.
- Differs from MM9: every ordinary enemy up to 40 px wide can become a block (MM9 lists 37 kinds); conveyor belts do not move
  blocks; bosses take buster damage (1), except Galaxy Man, who is weak to it as in MM9 (4).
- Savestates belong to one build (the engine checks the patched cartridge), so ones from before the weapon do not load.
- QA: `MM6_WPN_CONCRETE=1` owns it, with `MM6_WPN_EQUIP=50` it stays equipped. With the buster selected the pause menu opens on
  the row above the weapons: a route needs DOWN before LEFT / RIGHT scroll.

## The other seven weapons (51-57)

`src/mm6_wpn9.c`; costs, speeds and powers are in its header comment. 51 Magma Bazooka, 52 Hornet Chaser, 53 Black Hole Bomb,
54 Tornado Blow, 55 Jewel Satellite, 56 Laser Trident, 57 Plug Ball: 51 + the boss's stage slot. Concrete Man's is 50.

- Pictures: sprite sets `$101`-`$107`, listed in `nines` of `tools/crossover/weapons/gen_weapon_data.py`; the tiles come from the
  player's files.
- Boss damage: `k_dmg9` in `src/mm6_weak.c`, read from $80274588. Ordinary enemies take the shot's power.
- Black Hole Bomb's pull: `wpn_drag` / `mm6_weapons_drag` in `src/mm6_weapons.c` (MM9: hole class $8027EF60, caught state $800450DC).
  A caught enemy runs no AI and moves to the hole's middle at 4 - d/8 px a frame (d: how far it is; at least 1), through walls, and dies there of a
  normal hit. Which kinds: `mm6_enemies_drag` in `src/mm6_enemies.c`. `MM6_DRAG_TRACE=1` prints every catch.
- QA: `MM6_WPN_MM9=1` owns all eight, `MM6_WPN_FULL=1` keeps them full, `MM6_WPN_EQUIP=51` to `57`.

## Boss intro

`src/mm6_intro9.c`, from `st_start.bin` (8008B414). The whole picture follows from one tick, so the savestate holds only that. It
takes over at 3C:80C5 by returning into that routine's own last loop. Without the file MM6's screen comes.

- Trap: the code at 80097CA0-80099048 looks like it but is the weapon-get screen, which shares the file. It is not used: a new weapon is shown on MM6's screen, as for
  MM1-5 (`on_weapon_get` in `src/mm6_bosses.c`), until every game gets its own.

## Castle map and ending

`src/mm6_scene9.c` (files, drawing, host, map: 800841C0), `src/mm6_ending9.c` (begging scene 8008796C, two pages of text, staff roll
80092F20, last screen). They play in MM6's castle-map screen through `mm6_scene2.c`'s hooks, as the other games' scenes; `mm6_wily9.c`
asks for them (`mm6_scene9_begin`). MM6's screen is off meanwhile: `mm6_view.c` calls `mm6_scene9_paint`, which draws one 256x224
picture from the state. State: savestate record "mm6.scene9".

- demoNN.bin: section 0 screens (u16 x, y, w, h, then cells: tile << 6, $20 vflip, $10 hflip, palette), 1 fonts (20-byte headers with
  the first tile number and palette row), 4 colour frames {count, first, last, 0, colours}, 5 their scripts (read, and written out as
  numbers in the code).
- Begging scene: `k_scene` is MM9's director as a list of steps; it gives out cues ($02-$24), the actors answer with `ff`.
- Staff roll: everything follows from one clock: pictures every $596 frames from $542, text every $134 from $40, two groups of the cast
  in each stretch of stars. The stars move line by line (`k_stars`).
- Messages: `m_demo01_en.bin`, entries $15-$29; its letters are `font_pal.bin`'s (1 bit, bit 0 left), codes from $3F on lie $1A lower there.
- Songs $06 map, $1E begging, $1D text pages, $1A staff roll.
- QA: `MM6_SCENE9=map:0..3|ending|pages|roll|last` (the first time the centre of the MM9 page is chosen; `MM6_SELECT_PAGE=9
  MM6_WILY9_OPEN=1`), `MM6_SCENE9_TRACE=1`, `MM6_WILY9_CLEAR=N`. Pictures: `--present-out FILE --present-every N`.

## Music and sounds

`src/mm6_music9.c`: a sequencer and sample player for `rockman9.brsar` (NW4R sound archive; its head comment has the format
and the rules). Not a 2A03: MM9 plays short sampled pulse / triangle loops and drum samples from four sequences a song.

- Songs: the stage, the boss fight, the stage start (also under the boss intro), stage clear, weapon get, game over and the
  shop (what played before comes back after it). Asked for by MM6's own requests (`mm9_song_for`, `mm6_music.c`); the other
  stages have theirs, and the MM9 page of the stage select its own theme. The continue screen keeps its random pick of the six games.
- Effects (`k_se`: the whole table $80280440, u16 sound, u8 channels, u8 priority): the moving parts, all enemies that have one in MM9, the boss, Concrete Shot (in every game's stages), the shop and screw
  pickups. Mega Man's own sounds, enemy hits and the boss bar stay MM6's. `SFX9(mm9, mm6)` names the MM6 stand-in. The pit
  robot's shot and rubble keep MM6's: no call for them was found in MM9's code.
- MM9's rule is kept: an effect takes NES channels (music is silent on them meanwhile) and yields to a more important one.
- Two faults until 0.98.2 (issue 11: "missing some channels"). A sequence got three tracks, but eleven songs open up to six, and ten of them
  lost notes (Splash Woman, Plug, Hornet, Tornado and Jewel Man, Wily 1, Fake Man, Endless, the title, the staff roll). And a track ended when it came within
  five bytes of its file's end, where some songs keep a phrase they repeat: the boss song's drums stopped after 30 s, Wily 3's melody after 34 s, Magma
  Man's drums too, and four of MM10's songs (Blade Man, Wily 1 B, the castle, weapon get). Now every note of the 33 songs is heard, checked note by note for 90 s against the sequences.
- Loudness: `GAIN` puts the stage music at the A-weighted level of the other games' (about 1,060 against 830-1,470).
- Checked: pitch and time of the notes in recordings against a separate decoder of the sequences (best at 0 ms and at the
  right key); not against a recording of the real MM9. State: `mm6.music9`, empty while nothing plays.
- Trap: the waves sound an octave above their key numbers (key 60 plays 523 Hz), so sequence keys read an octave low.
- Trap: a wave's loop end is the last sample played, not one past it.
- QA: `MM6_MUSIC_DEBUG=1` prints each song and effect; record with `--wav-out`.


## Moving colours and the front layer

`src/mm6_crossover9.c`. `k_cycle` lists stage, set, palette and kind; `cycles_step` runs the clocks, `page_colours` gives the page's 16 colours.

- Most sets just run. Not so: Splash's water goes with the room's depth (map $802785BC); Tornado's clouds go with the sky (five
  backdrops, $802778A4: clear, two steps, night, storm); Plug's lights are out in rooms x 9-18, y 3 ($800A1860); Wily 1's sky goes
  with the room (`k_zone`, map $80279CAC / $8027D2D1, $800A2060): evening, red, night, lightning.
- The palette of a set is r7 / $20 at the stage handler's call of $800BB4E8.
- Fake Man (set 0, palette 4, $800A31D8) and Endless Attack (sets 0 and 1, palettes 3 and 6, $800A2F74) just run; they stood still until 2026-12-27.
- The colours go to the PPU by `on_nmi9` (hook `mm6.mm9.palette`, 3E:C02E), never by MM6's `$46`. `$46` sends all 32 in some 750 cycles, so a full room
  lost a frame now and then; and MM6 sends graphics ($84, 3E:C79C) only in frames without it: with Galaxy's grid, new in every frame, a restart waited
  forever on a black screen.
- Rooms with more than four palettes: the one with the fewest cells takes another's colours (`fit_palettes`, `MM6X_LAYOUT=1` lists them). From Fake Man's stage
  on, a still wall takes a moving row's colours only when no still one is nearer. `MM6X_DEBUG=1` lists the pages each cycle moves.
- Front: `mm6x9_front(x, y)` says whether an 8 x 8 part is over cells with $200. `on_part9` (hooks `mm6.mm9.front0-3`, where MM6 has
  just written a sprite part) sets the NES's priority bit; the no-flicker and wide views ask the same function.
- No flicker: the sprites are read before `mm6_en9x_dma` gives them real tiles, so `mm6_en9x_vtile` looks the tile up. Without it
  enemies are scrambled there.
- State: `mm6.mm9.colours` (the clocks).

## The other seven stages

Code: routes in `src/mm6_crossover9.c` (`k_route`), moving parts in `src/mm6_gimmicks9x.h`, enemies in `src/mm6_robots9x.h`, bosses and
mini-bosses in `src/mm6_masters9x.h`. The three headers are parts of `src/mm6_enemies9x.c`, which holds the table of kinds (`k_type`).

- **Wind** (Tornado): $80 a frame, left on pages 16-20, right on 21-25, and only while Mega Man is in the air: his grounded states
  leave it out. Zone map $802775F8: an 8-byte header, then a u16 per screen, 32 to a row; the top nibble is the handler (zones 5, 8
  and 9 blow). Never while the next room scrolls in (`en_room_scroll`, `src/mm6_enemies.c`: up or down `$58`, sideways a task inside
  3E:D71C / 3E:D75B): MM6 then moves Mega Man by an exact way, and a push leaves him beside the camera's page, which never finds him
  again. Anything new that pushes him by `en_push_player` where rooms change asks it too (Pump Man's current, Commando Man's sandstorm,
  Toad Man's rain do).
- **Warp holes** (Galaxy): the id's fourth byte pairs them (n ^ 1). They use stage bytes 8-13 (`WR_*`), so Galaxy Man may not.
  They leave a man below the picture alone (y >= $F0): MM6 has already taken his life there.
- **Stage bytes** are 16 per stage and shared by the moving parts, the mini-boss and the boss. Check `WR_*`, `LF_*`, `MS_*`, `STC_*` first.
- **Limits**: 128 kinds in all (the masks are 128 bit, `Kinds`), 30 kinds and about 14 KB of sprite layouts per stage. A full bank
  leaves the stage without enemies and prints "sprite bank full"; Hornet Man's is the tightest. Frames that are never shown are left empty.

**Bosses** (`k_master`, `ai_magma` ... `ai_plug`): 28 hp, MM9's moves and speeds; what they shoot is the same kind with phase $80 and up.
`make_master` cuts each picture into as few sprites as it can and picks one of two black / white rows per picture. Weaknesses (`k_weak9` in
`src/mm6_weak.c`) are our picks among the weapons there are. `MM6_ENEMY_TRACE=1` prints the moves.

**Dragon** (01010200, Magma page 10) and **stone head** (01010800, Jewel page 11): 15 hp. The dragon holds Mega Man back at the right edge, the
stone head keeps the far shutter closed, until they are dead. MM9's dragon is 176 x 57 px in 11 sprites: here it is the skull, three
flames and the tail flame; the spine and legs are left out, and it flickers when its parts share lines.

**Rope platforms** (Tornado, `ai_roll`): one turn in 64 frames while he stands on one. Mega Man himself stays standing on top; a second
object shows MM9's pictures (set `$140`, frames 26-30) and his own sprite is hidden. Jumping in the lower half lets go.
Everybody else (`src/mm6_turn.c`, drawn over that object by `mm6_view.c`): without his helmet set `$141`, the same frames; Proto Man frames
27-31 of MM9's download 01 (`o180.bin`, `f180.bin`; not asked for by the launcher, so his is made up without it). Bass and Jet, Power and Super Mega Man turn in no
game (MM10's set `$143` stops at the Treble Boost): theirs are put together from strips of their own standing and ladder pictures and of set `$140`'s
(`k_strip`), Proto Man in an armour with the head of his own turn. With two players everybody is drawn so, each by the platform he is on.

**Ink** (Splash, `ink_hit`): the octopus' ball gives Mega Man MM9's colour set `$0E` (80076CD8 -> 800B6534) until he takes another weapon
or starts again. It uses stage bytes 11 and 12, which Splash Woman leaves alone.

Two kinds that meet in a room may have to share a colour row: 4 to 10 such
clashes a stage (none in Galaxy), printed by `MM6X_DEBUG=1`.

Testing a room: `--mm2-checkpoint 2410:PAGE`, with `2450 POKE 04CB EE`. Where the middle of a page is a pit he falls without dying and enemies
and warps ignore him: poke $0486 / $04CB / $04B4 (x, y, y page) to solid floor first.

## Hero and Superhero Mode (DLC)

`wsc_hrd.bin` / `wsc_exp.bin` have the form of `wsc_nrm.bin`, with other placements and no new kind of object; nothing else in MM9 asks for the mode
(game state + $227D, only read by the file loader 800E9D0C and the select page's label 800D6780). Both files are needed to play since 2026-12-25 (all downloads are; headless runs go without): beside the others, or in a
`dlc` folder next to the game's (`dlc/02_00000002/wsc_hrd.bin`, `dlc/03_00000003/wsc_exp.bin`).

- **Banks**: each mode has a copy of all MM9 banks (106, `MM6X_MM9_BANKS`) after the others; `mm6x9_bank0` in the bank macros of `mm6_crossover.h` is the
  chosen one's offset. Hornet Man's placed blocks are terrain, so terrain is copied too. Without the files the cartridge is as before.
- **Tables** in C are there for one mode at a time: `mm6_crossover_set_mm9_mode` makes them again (`install9`) and compares the banks with the cartridge's. The enemies' tables are
  built at the start and copied back (`built_copy`, 0.3 s saved at each change): a new table the build writes must go in its list.
- **Menu** (`mm6_select.c`, `menu_*`): opens on the MM9 page when a stage is picked and there is more than one version; the chosen mode stays until the next pick.
- **Clears**: `mm6_bosses_clears9(mode)`, `mm6_bosses_beaten9()` = any version; the castle's progress in `mm6_wily9.c`, `S.v[mode]`. Save version 19 (bytes 54-59).
- Savestates: the mode is the second byte of "mm6.crossover". Tank keys: stage numbers 100-111 (Hero), 112-123 (Superhero).
- **Shared list entries** (`mate`, `stack`): MM6 has 128 list entries a stage, Wily 2 needs 150 in Superhero Mode.
- QA: `MM6_MM9_MODE=1` / `2` takes the place of the normal mode.

## Special stage: Fake Man (DLC)

Stage 12 of MM9 (`SPECIAL`), crossover stage 88 (`MM6X_SPEC9`). Files: `st0e.bin` (29 pages), `wsc_sp0.bin` (placements), `o182.bin` and `f182.bin` (Fake Man, set $182), beside
the game's or in `dlc/05_00000005`. All needed to play, and checked by hash; in a headless run without them the cartridge ends before this stage's banks and the select page has no Fake Man.

- **Rooms**: `k_route[12]` in `src/mm6_crossover9.c`. Pages 13-14 have shutters like the boss corridor's; page 12 has the flower's hatch (as Hornet Man's page 10).
  Four mini-bosses; pages 14, 16 and 18 stay shut until theirs is beaten.
- **Sprites**: 20 kinds do not fit one bank pair, so this stage has two (`PAIRS`, `StageSprites.pair`) and each kind says which is its own.
- **The same in all three modes**: one set of placements, tanks keep key 88. Its file's one colour cycle runs all over the stage ($800A31D8; an earlier note here said that nothing starts it, which was wrong).
- **Fake Man** (`ai_fake`, `src/mm6_masters9x.h`): 28 hp, body and shots 4. He walks; B starts his round: hop back and 2 low shots, long jump and 2 aimed shots, jump and 2 level
  shots, then he reloads. Damage row: id $0E, so row 12 of $80274588 (row = id - 2, **13 words a row**: buster 1 / 2 / 3, Magma, Hornet, Hole, Jewel, Tornado, Trident, Plug,
  Concrete, charged Magma, one unknown): Jewel Satellite 3, full charge 3, else 1. His shot is the common pellet (set 0 frame 25).
- **Select page** (`src/mm6_select.c`, `FAKE_CELL`): on the SPECIAL page (till 2026-12-26 on BOSS REMATCH), right of the centre. Grey until `fake_open()`: all eight bosses and the castle in one version,
  whichever (user, 2027-01-02, issue 145; before, in every version that is installed). Picked while grey, a box shows what is missing in each version.
- **Beaten**: no weapon and no weapon-get screen; `mm6_bosses_special9()`, save version 20, byte 60 bit 0.
- QA: `--mm2-stage special9`, `MM6_SPECIAL9_OPEN=1` opens him on the select page.

## Endless Attack (DLC)

Stage 13 of MM9's files (`END9` in `src/mm6_crossover9.c`), crossover stages 89-130 (`MM6X_END9_FIRST`; `endless0` .. `endless33` and `endless-b0` .. `endless-b7` for
`--mm2-stage`). Files: `st0d.bin` (the whole map, 34 x 19 rooms) and `wsc_ato.bin` (placements, part 13) in `dlc/04_00000004` or beside the game's; needed to play, checked by hash.
Flow: `src/mm6_end9.c`.

- **Map to stages**: MM9's map is one stage; here each segment (`k_end9[0-33]`: MM9's start, way through the grid, start place, table $80268C20) and each arena
  (`k_end9[34-41]`, table $80268BC0: corridor, the Robot Master's room, the teleporter's room) is a stage of its own, so one alias set and banks each
  (`MM6X_SET_END9 + e`, banks 1076-1354). Every segment is 6 rooms (segment 23: 4).
- **Palettes**: the file's palettes hold up to five themes; `groups()` splits a palette's cells into groups of at most three colours (numbers of the same colour
  count as one) and gives the others free numbers 8-15. Bank $37 has palette room up to stage 111 only: stages 112-130 read theirs through PRG read
  overrides over stage 89's place (`end9_palette`, set on each `mm6_crossover_choose`).
- **Chooser** ($80072674, state $80304B68): five segments, then an arena; a segment not played since the last boss and not the last; the boss one not fought in
  this cycle of eight, not the last. After the eighth, each segment after a boss raises the level (at most 28), added to the damage he takes ($8009A044:
  `on_hurt` in `mm6_enemies.c`). Random numbers r = r * $41C64E6D + $3039; `(r >> 16) % 34`, `(r >> 16) & 7`.
- **Teleporters** (TRANSFER_AUTO 01051300, class $80280360): one in each stage's last room (`k_gate` in `src/mm6_end9.c`); drawn by the background (the hatch over the
  pad). Mega Man on it is taken by MM6's reload ($F0 = 2, no life lost), his energy kept, landing at MM9's start place.
- **Arenas**: boss ids 09 0A 05 07 06 04 0B 0C (scripts $80271F58) = Galaxy, Concrete, Splash, Plug, Tornado, Magma, Jewel, Hornet (the same order as Wily 4's
  teleporters). The Robot Master is a guest as in Wily 4's rematches (`mm6_end9_guest`, `mm6_wily9h_intro`). The rooms are gates (`gates = 3`); the shutters'
  doorways are opened at conversion, and `fight()` keeps him in the room till the boss is beaten.
- **Screen count** ($8007245C): a room not among the last 8 adds 1 (at most 99999). One life: a death ends the run, back to the select page; the best count is
  save version 21, bytes 61-63; the select cell shows BEST and LAST.
- **Select page**: its cell on the ENDLESS page (`PAGE_END`, `tools/crossover/NES_ENDLESS.md`; till 2026-12-23 above Fake Man on BOSS REMATCH), open from the start; its picture is an infinity sign made here (`k_end_pic` in `src/mm6_select.c`: MM9 has no NES-size picture for it) with the game's number over it.
- QA: `MM6_END9_SEED=n`, `MM6_END9_WARP=n` (take the teleporter n frames in), `MM6_END9_STAGES=m` (die in the m-th), `MM6_END9_BOSS_HP=n`, `MM6_END9_LEVEL=n`,
  `MM6_END9_TRACE=1`.

## Wily's castle

Stages 84-87 (`wily9-1` .. `wily9-4` for `--mm2-stage`). Routes [8]-[11] in `k_route`; flow in `src/mm6_wily9.c`, made like `src/mm6_wily5.c`.

- **Way in**: the centre of the MM9 select page, once all eight bosses are beaten. Save version 18: castle beaten, flags, rematches.
- **Route**: `link` gives ways that do not go to the next page (Wily 2: 18-20, 19-21, 21-28), `loose` the first page reached by teleporter only.
  Pages: Wily 1 dragon 11, boss door 21, boss 23; Wily 2 mini-boss 9, corridor 26, boss 25-22 (right to left); Wily 3 shafts 3-6 and 15-18,
  boss 28; Wily 4 teleporters 9, rematches 10-17, last fights 18.
- **Clear**: every boss calls `mm6_wily9_boss_down`. Trap: $30 is not the player's state, use $94 (0-2: on the ground).
- **Wily 1's boss** (`ai_pusher` in `src/mm6_castleboss9x.h`; DOL classes 3 / $21 / $2F, set $35): the stage file does not place it, so `k_guard` in
  `mm6_enemies9x.c` adds it on page 23. Slot 8 owns the bar, four totems, four balls, at most five shots. `pu_draw` draws whatever stands still into the
  background, into every tile id the room does not use (the camera is locked). The wall's open cells are switch group 7, picture only.
  Test: `--mm2-checkpoint 2410:22`, walk right. Tornado Blow (weapon 54) is the quickest way to win it.
- **Wily 4's teleporters and rematches** (`src/mm6_wily9h.c`, like `src/mm6_wily4h.c`; DOL class `$80280310`, links `$80281EB0`, flags `$80280340`):
  page 9, nine lights (01051200, `ai_gate`), the ninth only when all eight are beaten. In MM9 the ninth is its light alone: the map has eight blank
  blocks there ($32, $33 .. $62, $63, beside the other tubes' $30, $31 .. $60, $61), and nothing else reads the eight wins ($80280340) or changes that room. Here it has a tube like the others
  (user, issue 137: "Add a tube"): switch group `M9_SW_TUBE`, `tube` in `mm6_crossover9.c` and `mm6_wily9h.c`; head and base solid, the glass in front of him (`mm6x9_front`). It waits while a player
  stands in its place (a savestate from before it: he would be crushed). A rematch is a guest: `mm6_wily9h_guest` makes `stage_now` /
  `page_now` in `mm6_enemies.c` answer with the Robot Master's own stage and its last page, so his kinds, sprites, colours and damage are his; all eight
  together would not fit in one stage's sprite bank (25 KB of 14). The terrain stays Wily 4's (`mm6_crossover_mm2_tile`). `guest()` must also call
  `mm6_enemies_choose`, or the sprites come from the wrong bank. Won: the large life he leaves is the way back, to the teleporter he was entered by.
  A death starts at the teleporters with the rematches kept. QA: `MM6_WILY9_MASK=FF` (won ones, hex), `MM6_WILY9_REFIGHT_HP=1`.
- **Floating** (Wily 3, objects 01051000 / 01051001, DOL 800D2E8C; `float_area`): $48 up against gravity's $40, limit $80 a frame; he cannot walk, each shot pushes
  him $80 the other way. `on_up9` changes the room at the top as from a ladder. The ladders out are at x $38 (page 6) and x $28 (page 18).
- **Its own enemies and things** (`src/mm6_castle9x.h`, numbers from the DOL's master table $80280390): police robots 01021b00 (record parameter 1:
  green), propellers 01050fnn, Trident blocks 01050100, painting robots 01021dnn, beams 01050300, lava across a room 01050600 / 01 / 09 / 0a / 0b,
  Met under a 1-UP 01020001. Items: 02060002 small weapon energy, 05 E tank, 06 M tank. The low nibble of an attack's type is its weapon: 1 magma,
  3 black hole, 4 jewel, 5 tornado, 6 trident, 8 concrete.
- **Cells that change** (`s_alt` in `mm6_crossover9.c`): each has a block id of its own from the top (switch groups 5 blocks, 6 painted floors). Painted
  floors are pictures without collision. A page in two parts of the map must get the same id in both (`sw_tsa`). Wily 2 needs four parts ({5, 11, 18}).
  MM6 often shows the next page wrapped in the same nametable: `mm6_crossover_switch` and `en_put_cell` both ask `en_nt_wraps`.
- **Lava across a room**: background tiles made from sprite set $64 in BG row 3 of pages 14-16; stone is the same tiles in row 0. Broken stone does not
  restart the cycle: the rest of the stone's time, of the flow and of the wait go by first, as in MM9.
- **Sprite colours**: `view_colours` gives rows 2 and 3 to the kinds in view (castle only; the other stages keep one choice per page).
- **Wily 2's shark** (`ai_shark` in `src/mm6_castleboss9x.h`; DOL classes 0 / $1E, sets $2D, $2E): tail, body and head on pages 25, 24, 23, a
  `k_guard` object on each; page 22 is never entered. `shark_tick` runs once a frame: it composes the parts in view from MM9's pictures
  (`sk_scene`), fits each 16 x 16 cell to one of three colour rows and writes cells and tiles (`sk_draw`, at most 169 tiles of 253), and
  holds the camera (`$71`) and Mega Man in the room. State: 15 bytes of stage RAM (`SM_*`). Slot 8 owns the bar and is also what hurts him.
- **Dying in that fight**: MM6 sets `$71` only from a scroll object, and the corridor (page 26) has none near: `shark_tick` frees it there. The bar's
  flag `$0642` makes MM6 draw its boss door at the left edge after a restart: `mm6_wily9_stage_begin` clears it in the stages without one.
- **Wily 2's shutters** (`shutter9w`, `shutters_left`): page 26's left edge and the edge to page 27, switch cells that open and close again.
- **Wily 3's Twin Devil** (`ai_twin`, `twin_draw` in `src/mm6_castleboss9x.h`; DOL class 14 `$80263760`, code 8002206C, balls class $29 `$802684A0`, set $50):
  page 28, a `k_guard` object. Two bodies of 12 pieces; every 48 frames one piece turns into a ball and crosses to the other side by fixed lists
  (order, place); when all 24 are over, the bodies pass each other ($160 a frame). Only the ball with the eye can be hurt. The state is in stage RAM
  (which places are taken, side, height); byte 0 stays free for the floating rooms.
- **Wily 3's shutters** (`shutter9f`, `shutters_down`): the last row of pages 26 and 27, the same row again as the top of the page below, and
  page 27's own first row. All of them must be open before he falls through: a closed cell at the top of the room below crushes him.
- **Spike gap** (`hatch_page`, `hatch_open`): Hornet page 10 and Wily 2 page 9, the same mini-boss (`T_PIERO`); it opens when the mini-boss is beaten.
- **Restart at x $50** (Wily 3, page 26): MM6 uses the landing height only at x $80; `on_beam_floor` does it there.
- **Wily 4's last fights** (`ai_wily`, `wily_part`, `wily_draw` in `src/mm6_castleboss9x.h`; DOL class 13 `$802631E0`, code 8001FF78-8002206C; parts class $28
  `$80268128`, code 8006A46C-8006CA38; sets $47 machine, $48 jaw, eggs and flames, $49 capsule and balls, $4E Wily): page 18, a `k_guard` object. Three bars of 28:
  the machine with its skull (only an egg shot back for the third time hurts it, 4 each), without it (two moves, never one three times running; the jaw can be hurt),
  the capsule (20 places, three moves). Then Wily falls out and runs off to the right. Slot 8 owns the bar; it is where the machine touches Mega Man, or the
  capsule itself. Machine and capsule are composed from MM9's pictures each frame like the shark (248 tiles; `bt_cell` joins near-equal ones when they run out:
  `near_`). The floor's top is y 208. The sprites of four sets share one kind: `wily_canvas` gives them common colour numbers, and `wily_draw` sets sprite
  rows 2 and 3 for eggs and flames, then for the balls. State: 16 bytes of stage RAM (`WM_*`). The castle's bosses choose by `chance`
  (`mm6_tanks_random`; `rnd` is mostly the frame count). Trap: both only read MM6's bytes and do not step them,
  so never loop on it until it gives something else. QA: `MM6_WILY9_FORM=2` / `3` starts at that form; enter with `MM6_WILY9_MASK=FF` and the ninth
  teleporter (a start on page 18 goes back to page 9).
- Songs $11, $02, $12, $13, the last fights $19 (table at file offset 26EF26 of the DOL). Not compared by ear or recording.
- QA: `MM6_WILY9_OPEN=1` opens the castle, `MM6_WILY9_CLEAR=N` clears each stage after N frames, `MM6_WILY9_TRACE=1` prints the flow.
  A start in the middle of a row of rooms cannot scroll left or right: start at its first or last page.

## Played start to finish (2026-12-26)

All stages, the castle to its ending, the special stage and every segment of Endless Attack (as far as its last room) were won with inputs
only, each win played again from power-on. What stopped or spoiled a run, and where it is put right:

- **Wily 1**: the warp holes did nothing, so the stage could not be finished. `warps` / `on_warp_crush` (hook `mm6.mm9.warp-crush`, 38:8E62:
  the flight goes through 32 px of wall); the flight's place comes from the time left, not from where he is. Its swing has a rope, its lava a
  direction, and its dragon cannot be walked past.
- **Wily 2**: the octopuses' ink (as Splash Woman's) and the way over the spikes into the shaft of page 8 (`reach`, below).
- **Wily 4**: with the capsule high at its last hit Wily jumped out of the picture, MM6 took him away and the stage never ended.
- **Fake Man, Endless**: the energy beams were not drawn (`draw_beams`), and Endless Attack's octopuses had no ink.
- **Tornado Blow** never slowed his fall: Mega Man's own y speed is $05C8.$05B1 (+ = down), not the $05F6 of the other objects. Two rules for
  whoever writes it: a fraction of 0 is standing to MM6 (38:8441), and its low digit $C says that letting go of A cuts the jump (38:845F).
- **Ladders under a ceiling** (Endless segments 13, 25, 33; MM10's Wily 4 and 5): MM6 took him into the ceiling and crushed him.
  `ladder_top` stops him with his head at it.
- **A pit down in the left half of a page** while the picture is still on its way there (Endless segment 1): MM6 went to the wrong room.
  `mm6_en9x_pit_cam` (used by `mm6_jetski5.c`) runs the camera on to the page's edge first.
- **Reach** (`reach`): MM9 moves him $160 a frame in the air, MM6 $14C. Two places need the difference, and only they get it: Endless segment
  13 (ladders over spikes) and Wily 2's page 8. Segment 20's pits need Rush in MM9 too, and segment 16's green blocks the Laser Trident.
- **Water** (`water_1`): MM9 and MM10 have gravity $16 while any part of him is in it ($800B4B24, $80072540), MM6 $18 and only while his head is.
  Jumps in deep water are 13-17 px higher than with MM6's. It holds in all their stages.
- **Rush Jet** (`owned_by`, `src/mm6_weapons.c`) comes with four of MM9's eight too, as in MM9, not with Needle Man only: the long spikes of
  Wily 1's page 19 were only crossed with it.
- **Wily 2, page 20**: its way on goes left over the ceiling into page 19, so the two scroll as one room. On the floor below, the picture
  followed him to the ladder down (x 40), up to 30 px into page 19, and the room below was then drawn from the wrong place. `mm6_en9x_cam_held` (used by
  `mm6_jetski5.c`) keeps it at the page's edge there. No gate bit for page 19: that shuts the way on.

Tried again as Proto Man, as Bass and with two players (2026-12-26): from Mega Man's wins, every room above and every one of MM10's
(`../mm10/MM10_STAGES.md`) is passed by all three; in two-player games stepping back in them gives the same frames again. Found and put right:

- **Ink**: Bass and Proto Man have their own colours and stayed as they were (`inked`, `src/mm6_view.c`). With two players the ink was one for both and
  went to the leader; now each has his own (`ink_of`), and he who comes back is clean.
- **Warp holes, quicksand** with two players: see "Who is dead" in `../COOP.md`. While one flies through Wily 1's holes the other falls into the lava, as in
  Galaxy Man's stage: a hole takes one at a time.

Not played: real online matches through these rooms; the teleporter at a segment's end.

## Extra colours (user, 2026-12-28)

MM9 and MM10 give each enemy a palette of 15 colours; the console has four sprite rows of 3, one of them Mega Man's. So kinds share rows, and a
second enemy in view could show the first one's colours: a Met turned pale beside a snowman. Now the PICTURE has every enemy's own colours, in all
MM9 and MM10 stages (their castles, special stages and Endless modes too) and in MM7's. The rows, the cartridge, the game and the save states are as ever.

- `own_table` (`mm6_enemies9x.c`) knows each kind's colours for each of its tiles; `mm6_en9x_own()` gives them when the sprite's row shows another
  kind's. A colour in the row that is no kind's of the stage is one the game moves (a flash, the dark): it stays. A fade darkens them with the rest.
- A tile with more colours than a sprite can have (two palette groups in one row, a shade folded into another, the fourth colour of a group, which
  the console's tile leaves open) keeps each pixel's (`s_true`, made with the tile, 8192 at most; 2069 are used, MM7's 531 with them). A tile that two pictures of a
  kind share with other colours stays as the console has it. Where there is no room for a tile, it does too: never its group's palette alone, for
  a group folded into another by `E10_MAPS` may be all black there (Strike Man's ball was a black disc for a while).
- 4:3 with the console's flicker: the console's own sprites, and only their colours change (`mm6_sprites_own`). Widescreen or no flicker: the sprite
  list has them (`Part.colors[0] == OWN`; a pixel over 63 is 64 + its colour).
- Not changed: Robot Masters (they have rows of their own), bosses that are drawn into the background, and MM10's Weapons Archive (its code sets the
  rows, `ar_colours`; its weapons' set has black there). A new kind whose code does that must be left out in `own_table` too.
- The row a wish gets (`wish_row`) replaces the sprite's row 1 in `mm6_en9x_dma`. v0.98.8 put it on top of the 1: row 2 became row 3. In 4:3 with
  the console's flicker the Mets of Galaxy Man's stage were green, or black on black, plasma balls in Plug Man's red, and cannonballs in Splash
  Woman's green.
- Not colours, but found with them: Mega Man's bubbles and splash (`mm6_water.c`) take a sprite tile for themselves, and `mm6_en9x_dma` did not know
  it. An enemy whose tile had been in that place before took it back in every picture: Splash Woman's bubbles had holes and his splash black bits (in
  every release up to v0.98.8), and in MM7's Burst Man stage a bubble stood in the crab. Now a place that a sprite names itself is its own, and `mm6_en9x_shows()` tells `mm6_water.c` which places are on
  the screen.
- `MM6_EXTRA_COLORS=0` switches it off (QA). `--screenshot` is the console's picture, without them; `--present-out` has them.
  `MM6X_DEBUG=1` lists each stage's table. `~/play910/i22/full.py` plays recorded wins with and without them at once and compares pictures and saves.

## Pixel order

In all of MM9's 4bpp tiles (stage, sprites, shop, portraits) the **low nibble is the left pixel**. Read the other way round every
pair of pixels is swapped: the picture is recognisable but ragged (comb-like teeth, stepped diagonals). Compare with the Wii game
in an emulator, not with how plausible it looks.

## Stage select page

Page 9 of `src/mm6_select.c`, between MM6's page and the rematch room's; there only when an MM9 stage is installed.

- Portraits: `obj_fnt.bin` part 3, 16 tiles each from tile 16 on, in the order of the cells; six palettes follow the tiles.
  DOL tables: cell -> motion $80280760, cell -> stage $80280770 (8 5 2 4 - 7 3 1 6), motion -> palette $80280790. Checked
  against the Wii game in Dolphin: cells, names, palettes and pixels agree.
- Colours: six palettes do not fit MM6's three BG palettes, so the NES picture holds a fitted portrait and `mm6_select_paint`
  (called by `mm6_view.c`) paints MM9's own colours over it in the presented picture, only where exactly those tiles are shown
  and at MM6's fade level. `--screenshot` shows the fitted picture, `--present-out` the painted one.
- What stands out above two of the frames (tiles 244, 252) is left out.
- Cells without a stage here show their portrait but do not react. The page plays MM9's select theme.
- Beaten: own mask (`mm6_bosses_beaten9`, bit s = stage s), saved in byte 50 of the save, reversed: bit 0 is Concrete Man.
  His stage can be played again and the boss is there again.
- QA: `MM6_SELECT_PAGE=9` opens the select on it.

## Item shop and screws

`src/mm6_shop.c`. There only when `shp.bin`, `obj_dat.bin` and `obj_fnt.bin` are; without `--mm9-dir` nothing changes.

- Screws: small 2, large 20, at most 999. Placed ones as in MM9; in **every** stage a kill that MM6 leaves without an item
  drops one in 24 of 224 (MM9's 24/256 of all kills; MM6's own drop rates stay). 3 of the 24 are large (issue 106, 2026-12-30: as often as MM6's
  large life energy; MM9's enemies drop none). MM3's Surprise Box and MM5's Eddie give large ones too.
- **Every enemy can drop one (user, 2026-12-26: at the same rate).** Deaths without that roll have one of 24 in 256 of their own,
  for a screw only: MM6's big explosions (`big_kill` in `mm6_shop.c`), and in the converted games `en_screw()` at the end of the
  death: MM3's Bolton, Penpen Maker, Big Snakey and Tama; MM4's two lights-out enemies, hive, pillar, Escaroo and whale; MM5's
  drill and Octoper, and all that Gravity Hold throws up; MM9's chicks, dragon, stone head and the flower on the wheel; MM10's Fort, Goal, fire birds
  and Bulb. MM1's enemies keep MM1's own roll (a screw in about 7 of 100).
  Without one: bosses, shots and parts, what cannot be hurt, enemies that blow themselves up, MM5's shots washed away by Water Wave
  or Star Crash. In co-op there are no screws.
  A screw that finds every object slot taken waits up to 60 frames for one (`s_due`); where he could not get at it (spikes, the way
  down that opens) it is put beside the place.
- Shop: **B on the stage select**. Ten items at MM9's prices, and a W-tank (30 screws; user, 2026-12-21) in two rows (they scroll; the later items, prices and the pause menu: `../PAUSE_MENU.md`). Bought things are saved at once (save version 17).
- Eddie call and guard power up: the pause menu's items pane or tank box (Left / Right, shown when owned), or the Use-tank button in play. Beat
  call and shock guard work by themselves (pit; spikes). The costume changes Roll in the shop; the hairstyle changes Mega Man everywhere (below).
- Our choices: the texts are ours (MM9's stay in the player's files, unread); energy tanks and M-tanks stop at 9, as
  every tank (user, 2026-12-21; MM9 sells 1 M-tank). Off in co-op.
- **Hairstyle (user, 2026-12-22): on in play, in every game's stages.** `src/mm6_bass.c` [HAIR]: MM9's set $141 (laid out as $140, frames 0-28) over MM6's
  sprite as Bass is, `Mm6ProtoBody.who` 3, in MM6's own live colours (weapons, charging). Also: MM5's and MM9's weapon-get looks, MM9's last
  screen, MM10's scenes (set $89 has each motion again: 0-7 at 8-15, $10 at $11; dm01's pictures again as screens 2 and 3, same tiles), and the
  NOR box (needs MM10: set $27 frame 14). With the helmet still: Rush's adaptors and their change scene, the big portraits (MM2, 3, 4, 6
  weapon-get, select pages), the lives face, the other games' and MM9's story scenes, co-op. No game's files have those without it.
  **Blue Hair** (user, 2026-12-22) is the same in blue; eyes and mouths stay black (only patches of 10 dots or more turn blue).
  His hair is black: on a black background only the face shows (MM10's ending, MM9's last screen).
- Trap: 3E:D9CD (MM6's terrain probe) takes its object from $8F, not X.
- Trap: sprite set 1 (common items) ends inside its last tile and has no palette.
- QA: `MM6_SHOP=screws,eddie,beat,guard+2*charge,shock,on,has`, `MM6_SHOP_TRACE=1`, `MM6_SCREW_DROP=1` (2: large ones), `MM6_EDDIE_GIFT=0-6`.

## Fitting MM6

- A room is 14 rows, a page 15: rooms sit one row down; row 0 repeats the room above.
- MM6 allows 256 32x32 blocks per stage, Concrete Man's route needs 340. `M4Layout.split` converts a stage in two
  parts that overlap at a vertical room change; `tsa_part` re-points the stage's bank aliases by the camera's page.
- 5 BG palettes into 4 rows: `fit_palettes` shares a row between palettes never on screen together; where two pages need five, the
  least used one is shown in the nearest other one.
- Pages are limited to 32; Concrete Man uses 24.

`limits.py`, `blocks32.py`, `collide.py`, `spawns.py` and `render.py` are the analysis scripts (`python3 -I X.py DIR`,
DIR = tools/crossover/mm9; the environment variable MM9_FILES names the folder of the unpacked files).
