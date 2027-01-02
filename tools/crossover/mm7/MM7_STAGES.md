# Mega Man 7's stages

Source: **Rockman 7 FC** (Mend, 2008), Mega Man 7 redrawn for the NES. The player downloads it and names its folder
(`--mm7-dir`, or the launcher): the user decided on 2026-12-28 that no file of it is in the repository or in the program. `src/mm6_rm7fc.c` finds the
files by their contents, in the `.zip` too; `src/mm6_rm7fc.inc` is the list, written by `files.py`. The maps, pictures and sounds are read from the files; how things
behave is from the program, `rm7fc.exe` (final2), which is not in the repository. What was read there: `ENGINE.md` (player, camera, water,
maps, items), `ENEMIES_burst.md`, `ENEMIES_shared.md`, `BOSS_crab.md`, `BOSS_burst.md`, `STAGE_NAME.md` for each of the other seven (rooms, enemies,
boss, what differs), `MM7_WEAKNESS.md`, `WEAPON_NAME.md`.

MM7 is game 7: crossover stages 189-200 (the eight Robot Masters, then Wily 1-4: `CASTLE.md`), weapons 69-76, both by this order:
Burst, Spring, Freeze, Slash, Cloud, Junk, Turbo, Shade. All eight are done (2026-12-27). Save version 32 keeps the
bosses beaten and the weapons won in one byte.

| part | file |
|---|---|
| maps, tiles, palettes, the rising liquid | `src/mm6_stage7.h` (part of `mm6_crossover9.c`) |
| what all stages share, Burst Man's enemies, the crab | `src/mm6_e7.h` (part of `mm6_enemies9x.c`) |
| enemies of several stages, Eddie, Truck Joe | `src/mm6_e7_shared.h` |
| a stage: its enemies, gimmicks, mini-bosses, Proto Man | `src/mm6_e7_NAME.h` |
| its Robot Master | `src/mm6_b7_NAME.h` (Slash Man's T. rex: `mm6_b7_slash_king.h`) |
| weapons | `src/mm6_wpn7.c`, `WEAPONS.md` |
| music, sounds | `src/mm6_music7.c`, `MM7_SOUND.md` |
| select page | `src/mm6_select.c` (page 14, between MM6's and MM9's), `src/mm6_sellook7.c` |
| the screen before the stage | `src/mm6_intro7.c`, run by `mm6_intro9.c` |
| the opening and the title | `src/mm6_title7.c`, `../title/TITLE_MM7.md` |
| the weapon-get screen | `src/mm6_wget7.c`, `../wget/WGET_MM7.md` |
| rematch room, Endless, Megalopolis, jukebox | `../hub/BOSSROOM_DESIGN.md`, `../NES_ENDLESS.md`, `../MEGALOPOLIS.md`, `../JUKEBOX.md` |

## Not as in Rockman 7 FC

- **Rooms** are 16 x 14 cells there and here. MM6's screen is a cell higher at the top and the bottom: what the map has above and below is shown.
- **Tiles**: a room may use more than the NES's 256 at once (Burst Man's third page: 277). There the most alike, a few pixels apart, are drawn as one.
- **Mega Man** is the remix's: MM6's movement and water, 28 bars. Enemies hurt as much as there.
- **Sprites**: at most eight in a line, as on the NES (not with "less flicker" on). The demake draws any number.
- **Rapid hits**: 60 frames of safety after a hit on Burst Man, as there; MM6's own flashing.
- **Beaten Robot Masters** are each character's own (`mm6_bosses_clears7`, save version 37, 2027-01-01, F9 report 18ff65), their weapons everyone's (`mm6_weapons_mm7`). Before
  that one list served for both, here and in MM10 (`mm6_bosses_clears10`). Whose an older save's are it does not say: `mm6_char_old_clears` has the rule.
- **The letter plates R, U, S, H** are where they are there (since 2026-12-29, issue 49) and show on the pause menu's items side. There the four make the Rush armour,
  here too: the Super Adapter, S in the pause menu's top row (`SUPER_ADAPTER.md`). Jet and Power stay MM6's way.
- **Tall rooms** scroll up and down as there (issue 48, `src/mm6_tall.c`). With two players they are pages.
- **Select**: "MEGA MAN 7" stands for PRESS START. All eight can be chosen. The mark in the centre
  leads to the castle once all eight are beaten. (A beaten boss's cell is black, as there; the Rush letter plates it shows in four of them are not shown.)
- **The screen before the stage** begins after MM6's fade, not on the select itself, and its stars have other lengths.
- **The entrance** of Burst Man in his bubble is the demake's; MM6's lightning is left out.

## How the stage files are put together

`mm6_e7_all.h` includes the shared file and the seven stage files once for each part of `mm6_e7.h` (`E7_ENUM`, `E7_KINDS`, `E7_SPAWN`, `E7_STAGES` ...), and each file
has an `#ifdef` for the parts it fills. A stage's own rules are the fields of `Stage7` (`mm6_e7.h`: once a frame, for each player, the colours, the camera, the
entrance ...), its changing cells `NAME_change7` and `NAME_cell7` (`mm6_stage7.h`). For all of them:

- **Ways up and down in the middle of a row** (`ways_cam7`): MM6 changes rooms only while the picture stands at a page's edge. On such a ladder's end, or in the
  fall, the picture runs there and he waits for it. Which pages: worked out from the map (`mm6x7_ways`).
- **Sprites**: a stage of MM7 may have 3584 tiles for its objects (every other stage: 1792). A tile's number then has a bit more, bit 7 of the sprite's attribute (`mm6_enemies9x.c`).
- **Own colours** (`../mm9/MM9_STAGES.md`, "Extra colours"): the picture has every enemy's own, also where two kinds in view want the same row and where
  `k_as7` draws a colour as another or not at all. `frame7` keeps them with each tile (`s_true`). Here the Robot Masters have them too. A stage's `made` part that
  copies sprites by hand must copy their `s_sg` with them (Cloud Man's chains do).
- **Changing cells**: one list for all games' stages, `s_alt` in `mm6_crossover9.c`. When it is full the rest is left out with only a line in the log
  ("too many changing cells"): doors that do not open, floors that are not there. Look for that line after adding a stage.
- **A stage's memory** is `ram7()` (72 bytes, in every save state; 0 at a start and a restart). 48-63 and the swimming are a player's own: `own_swap7` puts the
  second player's there while `each` runs for him. The boss door's place is in the crossover's slot record (5 bytes; 4 in older states).
- **Buttons** in `each` or at the frame's end: `mm6_coop_held()` and `mm6_coop_down()`, not `$40` and `$42`. With two players those are the leading one's, and what
  was pressed is used up by then (Burst Man's liquid let nobody jump out, coils and magnets followed the wrong player's stick).
- **Up into the next room without a ladder** (coils, the liquid): `up7` / `up7_left`. `mm6_coop.c` asks the same rule through `mm6_enemies_rises`, or one player goes alone.
- **A wall that is not seen** and only holds him back: in `mm6_enemies_unseen_wall` as well. Bass's shots end at walls: the lion lorry could not be beaten by him.
- **What starts to move when it comes into view** starts sooner in a wide picture. When two of them must meet, tie one to the other (Cloud Man's third cloud, `ai_cl_kumo7`).

## Tests (2026-12-28)

Inputs found by a search (`~/mm7-remix-test/play`, not in the repository) and played again from power-on in one run of the shipping program.
**His life was held at full in all of them** (`HOLD 03E5 1B`): they show that a stage can be got through and its boss beaten, not how hard it
is. Nobody has played the stages by hand yet.

| | |
|---|---|
| start to finish, with the boss, Mega Man | all eight |
| to the boss's door: Proto Man; Bass; two players; Mega Man in 16:9 | all eight, each of the four |
| step back over a whole winning run (13 frames, played again), and over the two-player runs | the game is the same, all eight; for about 1.5 s after four of the wins only "draw this again" flags differ |
| online match between two programs, wrong guesses forced | same state at the end, all eight; the first 6000 frames of each |
| older stages against v0.98.7 (Blade, Galaxy, Gemini, Commando Man: one place each, 215 pictures) | nothing differs |
| older weapons against v0.98.5 (1, 30, 47, 66: 330 pictures and the sound each) | nothing differs |

Save states (F7) of older versions do not load ("another program"), as after every change to stage data. Saved games do.

**Again with main's v0.98.8 and issues 27 and 28 merged in** (same day), life held as above:

- All eight won from power-on. Slash and Cloud Man's runs are new: the old ones pressed A in a slide, which jumps now (issue 26; with
  `MM6_SLIDE_STOPS=1` the old ones win too).
- Step back over the eight wins: the game is the same. Online matches (6000 frames each, wrong guesses forced): the same state on
  both sides at the end, all eight.
- Started, and restarted at both checkpoints, with nobody touching the controls: nothing kills him, all eight. Two players: the second one's beam comes
  down where he then stands, all eight.
- Twelve stages of MM1 to MM5 against main, the first 3800 frames: game, sound and picture the same. Blade, Pump, Hornet and Galaxy Man won in
  both: the same pictures but for the Mets of Galaxy Man's (`wish_row`, MM9_STAGES.md), and the same saves (one byte more, MM7's wins).
- To the boss's door again, one walk for each stage: Proto Man (Burst, Shade), Bass (Spring, Turbo; the search never kept firing at the lion lorry, so that fight was played by a written-out route: 24 hits, as before), two players
  (Freeze, Slash), Mega Man in 16:9 (Junk, Cloud). Not all four in all eight this time.

Found by the step back, and older than these stages: a state loaded with the pause menu open left it two columns. Records are read in the
**order of their names** (`mod_savestate.c`), not of their registration: one that needs another must be named after it (`mm6.weapons.strip`).

## A new stage

1. `files.py FOLDER NAME ...` puts its files on the list: its map (`stg/NAME.dat`, `NAME.stg` texts), `image/stg_NAME.bmp`, the enemies' pictures, `pc/NAME.pc`, `bgm`, `se`; only what is used.
2. `mm6_rm7fc.c` `k_stage`, `mm6_stage7.h` `k_cycle7`, `mm6_crossover9.c` the stage's rows (path, checkpoints, doors), `mm6_crossover.c` `k_names`.
3. `mm6_e7.h`: the kinds (ids `M7(n)`), spawns by name in `k_spawn7`.
4. The boss: `E7_MASTERS`, his file, `mm6_weak.c` `k_weak7` and `k_dmg7`; `mm6_intro7.c` `k_boss`; `mm6_music7.h` his song's request.
5. The weapon: `tools/crossover/weapons/rm7_weapons.py`, `mm6_wpn7.c`.
6. Look at every change of rooms up and down, picture by picture: `tiles7` writes only the tiles of the columns on the screen, so that the
   room he leaves keeps its own until it is out of sight. Then the tests of `tools/crossover/COOP.md` (step back, two players) in the new rooms.
