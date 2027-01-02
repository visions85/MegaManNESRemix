# Mega Man 6 Crossover: handoff for the next agent (2026-12-24)

## What the project is
A recomp-only C mod of Mega Man 6 (`/home/david/code/mega-mega-man/MegaManNESRemix`, branch
`main`). It puts the Robot Masters, stages, weapons and music of Mega Man 1-5 into MM6's engine,
alongside MM6's own eight. Everything from the other games is read at run time from the player's own ROMs
(`--mm-rom-dir DIR` or `--mmN-rom FILE`); the source holds only offsets and decoded numbers.
All six ROMs are required (user, 2026-12-14). `src/mm6_files.c` finds them: the command line, then the picks made in the
launcher's Games card (user, 2026-12-26: each ROM on its own, and the two folders of MM9 and MM10; kept in config.ini `[Game]`), then
folders. While one is missing the launcher does not start the game; a headless run lists it (stderr `[remix]`) and exits with status 1.
The select opens on MM1's page; page order MM1-MM6, MM9, MM10, SPECIAL (MM10's special stages, the boss rematch room, Fake Man), ENDLESS, WILY'S MEGALOPOLIS.

Crossover stage numbers (`Obj.stage`, `mm6_bosses` mask bits):
| range | game | stages |
|---|---|---|
| 0-7 | MM2 | Heat Air Wood Bubble Quick Flash Metal Crash |
| 8-15 | MM3 | Needle Magnet Gemini Hard Top Snake Spark Shadow |
| 16-23 | MM4 | Bright Toad Drill Pharaoh Ring Dust Dive Skull |
| 24-31 | MM5 | Gravity Wave Stone Gyro Star Charge Napalm Crystal |
| 32-37 | MM1 | Cut Ice Bomb Fire Elec Guts |
| 38-43 | MM2 Wily | Wily 1-6 (MM2 stages 8-13; `mm6x_is_wily2(k)`) |
| 44-54 | MM3 endgame | Doc Robot 1-4, Break Man, Wily 1-6 |
| 55-62 | MM4 endgame | Cossack 1-4, Wily 1-4 |
| 63-66 | MM1 Wily | Wily 1-4 (MM1 stages 6-9) |
| 67 | rematch room | `MM6X_HUB`, the centre of select page 11 (SPECIAL) |
| 68-75 | MM5 endgame | Dark Man 1-4, Wily 1-4 |
| 76-83 | MM9 | Magma Hornet Galaxy Tornado Jewel Splash Plug Concrete (MM9 st01-st08) |
| 84-87 | MM9 Wily | Wily 1-4 (st09-st0c) |
| 88 | MM9 special | Fake Man's special stage (st0e, DLC) |
| 89-130 | MM9 Endless | Endless Attack's 42 converted stages (st0d, DLC) |
| 131-138 | MM10 | its eight Robot Masters' stages |
| 139-143 | MM10 Wily | Wily 1-5 |
| 144-146 | MM10 special | Enker, Punk, Ballade (DLC) |
| 147-188 | MM10 Endless | Endless Attack's 42 stages (DLC); `MM6X_STAGES` = 189 |

Every one of these stages is playable from the stage select (one 3x3 page per game, MM1-MM6), with its enemies,
gimmicks, music, boss intro, boss fight and weapon. The weakness chart (`src/mm6_weak.c`,
`tools/crossover/bosses/WEAKNESS_CHART.md`) makes every boss weak to one weapon of each game, the MM2 fortress
bosses included (their own table in `mm6_weak.c`, indexed by MM2 boss_id 8-13). MM2's Wily Castle is playable
from the MM2 page's centre cell once its eight bosses are beaten (design: `tools/crossover/mm2/WILY_DESIGN.md`,
research `MM2_WILY.md`, flow `tools/crossover/FORTRESS_FLOW.md`). Every game now has its endgame the same way: MM1
(`mm1/WILY1_DESIGN.md`), MM3 (`mm3/WILY3_DESIGN.md`), MM4 (`mm4/WILY4_DESIGN.md`), MM5 (`mm5/WILY5_DESIGN.md`),
each with its castle map scenes and its own ending. Mega Man 9 and 10 are required to play since 2026-12-25 (user;
`src/mm6_files.c`), their downloads (DLC) too; headless runs, the QA routes of MM1-MM6, still go without them (see "Mega Man 9" and
`tools/crossover/mm10/MM10_STAGES.md`, `DLC_STAGES.md`).

## State of the tree (2026-12-24)
- Branch `main` holds everything: local `main` and `fork/main` are at `4a5bc49`: two players in the whole remix (`16c4b4f`), the F9
  bug report (`bc017f2`, `BUG_REPORT.md`; needs engine `9d7102d`), clean select page turns and MM9's entrance poses (`eab6477`;
  `select/SELECT.md` "Page turns", `mm9/MM9_STAGES.md`). HTTPS remote: push with `git -c credential.helper="!gh auth git-credential"`. Submodules:
  `nesrecomp` `mod/crossover-engine`, `recomp-ui` `mod/crossover-assist-bindings`, both on the forks.
- Merged branch `crossover/small-faults`: worktree `../MegaManNESRemix-coop`, its engine `../nesrecomp-coop`.
- Another worktree in use: `../MegaManNESRemix-bug` (`crossover/bug-report`). 20 older ones were removed 2026-12-24, all their branches kept. Older test scripts in `~/mm9-select-test`,
  `~/mm10-remix-test`, `~/super-test` and the like still name them (`MegaManNESRemix-mm10`...): point their paths at main before use.
- The folder was renamed from `MegaMan6NESRecomp`; the old name is a symlink that the QA scripts and the build folders'
  cached paths still use. The MacBook build folder still has the old name.
- Save version 30 (`src/mm6_save.c`). The engine takes 128 savestate records.
- Reference binary for `stock_regress.sh` / `crossover_regress.py`: build the newest commit you have verified.
- `shots/` is stray QA output: never commit it.

## What remains
1. **Play-through QA** (tools outside the repo: `/mnt/nvme/mm6-playthrough-qa` on this PC, also on the MacBook and Unraid). Won and replayed
   from power-on: the 73 stages of MM1-MM6, the 47 rematch-room fights of then + Break Man, MM5's castle bosses. Left: new game -> ending runs, and
   MM9 and MM10 (stages, castles, endings), which were tested room by room with pokes, never played through. MM9's ending music is not yet
   checked by ear.
2. **The Mac app** is from 2026-12-23 (`76255b8`): without MM10's bosses in the rematch room, the finished two-player mode and what came after.
3. **MM9 extras the user has not picked:** the challenges.
4. **Upstream PRs, open with no review yet (checked 2026-12-24):** mstan/nesrecomp#186 (HiDPI menu), mstan/nesrecomp#187 (GL 2.1 shaders).
   RetroPortingToolKit/recomp-ui#271 (native pickers) is merged. When the others are, rebase the forks' branches onto upstream.
5. **Possible goals, not started (ask the user):** older-macOS / Intel builds (libraries built from source with a deployment target).

Done since the last handoff, each with its notes: every game's Endless (`NES_ENDLESS.md`, MM9 / MM10 their own) and Super Endless
(`SUPER_ENDLESS.md`); Wily's Megalopolis, all castle stages in one run (`MEGALOPOLIS.md`); Mega Man 10 (`mm10/`); MM9's and MM10's bosses in the rematch room (`hub/BOSSROOM_DESIGN.md`); Proto Man, Bass and
the player select; each game's weapon-get and select screens; MM8's Power Shield and Step Booster, pause menu and shop (`PAUSE_MENU.md`);
stage sounds (`STAGE_SOUNDS.md`); STATS (`STATS.md`); the remix's own intro; two players (`COOP.md`);
the jukebox on the title menu, with shuffle, a queue and a widescreen layout (`JUKEBOX.md`, 2026-12-27).

## Mega Man 9
Seventh source, required to play (not in headless runs): `--mm9-dir DIR` (the player's own decrypted WiiWare files; never commit or send them).
All in `main`: the eight Robot Master stages with their enemies, bosses and weapons (50-57), MM9's music and sounds,
the item shop and screws, MM9's boss intro, Wily 1-4 with every castle boss, the castle map and the ending, Hero and
Superhero versions (DLC), Fake Man's special stage (stage 88, DLC) and Endless Attack (stages 89-130, DLC; cell on the
ENDLESS page). Everything is in `tools/crossover/mm9/MM9_STAGES.md`; every way the port differs from MM9 is in
`tools/crossover/mm9/DIFFERENCES.md` (keep it current with every MM9 change). Each new weapon is shown on a random game's
weapon-get screen (user, 2026-12-21). No MM9 code or data goes in the repo.

## Layout of the code
- Stage converters: `src/mm6_crossover.c` (MM2/MM3, the shared install / collision / ladder code),
  `mm6_crossover4.c` (MM4 + MM5 format), `mm6_crossover5.c` (MM5), `mm6_crossover1.c` (MM1, incl. its gimmick
  runtime and Elec Man's floor); `mm6_gimmick1.c` (MM1 appearing blocks, fire pillars, Guts lift).
- Enemies and bosses: framework `src/mm6_enemies.c` + `src/mm6_enemies_ai.h` (its top comment documents every
  game's conventions: read it first); generated kinds `src/mm6_enemies_data.h` from
  `tools/crossover/enemies/gen_enemy_data.py`; AIs `src/mm6_enemies<N>_<stage>.c`, bosses `src/mm6_boss<N>_<boss>.c`
  (MM2 ones have no digit). Notes: `tools/crossover/enemies/MM6_OBJECT_NOTES.md`.
- Weapons: `src/mm6_weapons.c` (+ `_data.h` from `tools/crossover/weapons/gen_weapon_data.py`), one file per
  weapon `src/mm6_wpn*_*.c`; notes `tools/crossover/weapons/MM6_WEAPON_NOTES.md`.
- MM2 Wily Castle: `mm6_wily2.c` (unlock, chaining on clear, continue, Wily 5 hub capsules / gate / Machine
  rooms, `MM6_WILY2_CLEAR` / `_HUB` / `_TRACE` QA env), `mm6_scene2.c` (castle intro + Wily map, re-implemented
  in C inside MM6's castle-map screen 3B:BB4C), `mm6_ending2.c` (MM2's ending, frame-identical to MM2),
  fortress bosses `mm6_boss2w.c` (shared kinds, damage `b2w_hits` + themed picks, bar, BG canvas/layer, input
  lock `b2w_lock_input`) and `mm6_boss2w_{dragon,pico,guts,boobeam,machine,alien}.c`, `mm6_enemies2w*.c` (Big
  Fish, drippers). `mm6_exit.c`: the pause menu's EXIT STAGE (every stage, MM6's too) and fortress resume.
- Others: `mm6_music.c` (each game's own sound driver), `mm6_select.c`, `mm6_intro.c`, `mm6_save.c` (save v21; older files still load),
  `mm6_tanks.c` (E/W/M tanks), `mm6_layer4.c` (split-screen BG layer), `mm6_gravity5.c`, `mm6_jetski5.c`,
  `mm6_train5.c`, `mm6_wname.c`, `mm6_host.c` (command-line options). Hooks into MM6's code are declared in
  `game.toml` (`[[mod_function_hook]]`, addr + length + crc32).
- Castles of the other games: `mm6_wily{1,3,4,5,9}.c` (flow), `mm6_wily{3,4,5,9}h.c` (hubs / refights),
  `mm6_scene{1..5,9}.c` (castle-map scenes), `mm6_ending{1..5,9}.c`, `mm6_boss{1,3,4,5}w_*.c` (castle bosses).
  Rematch room: `mm6_hub.c` (`tools/crossover/hub/BOSSROOM_DESIGN.md`). MM9: `mm6_crossover9.c`, `mm6_music9.c`,
  `mm6_end9.c` (Endless Attack), see `mm9/MM9_STAGES.md`.
- Japanese and Spanish text and Rockman's names: `mm6_lang.c` (setting, `mm6_tr`, `mm6_names`), `mm6_lang_ja.inc`, `mm6_lang_es.inc` and
  `mm6_lang_es_es.inc` (the texts; the last only what Spain says differently), `mm6_words.c` (letters over the console's own screens that these
  have no tiles for), `mm6_title_rock.c` (ROCKMAN titles from the player's Japanese ROMs). Every new text for the player needs an entry in
  Japanese and in Spanish: `tools/crossover/lang/README.md`, `check.py`, `untold.py`.
- Per-game research (from each game's code; exact numbers, offsets, no ROM bytes): `tools/crossover/mm1/`,
  `bosses/` (MM2), `mm3/`, `mm4/`, `mm5/`, `mm9/`. Disassemblies (read-only, never build them into a ROM):
  `/home/david/code/mega-mega-man/{mm1-plasticsmoke,mm1-lsmmega,mm2,mm4,mm5-lsmmega,mm6-rl}`.
- Engine: `nesrecomp/` (branch `mod/crossover-engine`; the mod uses `cyc_mod_*` APIs: expanded PRG + bank aliases,
  PRG read overrides, `cyc_mod_io_write`, function hooks up to 256).
- Launcher/menu UI: `recomp-ui/` (branch `mod/crossover-assist-bindings`). Both submodules track the visions85 forks
  (`fork` remote; `origin` is upstream: mstan/nesrecomp, RetroPortingToolKit/recomp-ui). An engine or UI change is
  committed and pushed in the submodule first, then the submodule pointer in this repo.

## Build, run, test
```
cd /home/david/code/mega-mega-man/MegaManNESRemix
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release "-DNESRECOMP_ROM=/mnt/games/MiSTer/games/NES/1 US - G-Q/Mega Man 6 (USA).nes"
ninja -C build
build/MegaManNESRemix "<MM6 ROM>" --mm-rom-dir "/mnt/games/MiSTer/games/NES/1 US - G-Q" --mm9-dir ../mm9-files --mm10-dir ../mm10-files
```
- `MM6_POS_LOG=1` prints the player every frame on a crossover stage (`[pos] frame xpage:x ypage:y hp ..
  pose .. flip .. pages N`, N = the stage's MM6 page count): the way to build and check routes (see
  `qa/routes/gravity-17-19.route`). `MM6X_LAYOUT=1` also lists stages whose boss walk-in stop was lowered.
- Headless QA: `--headless --frames N --input route.txt --screenshot out.png --shot-every K`,
  `--mem-frame F --mem-out mem.txt`, `--save-state F:file` / `--load-state file`, `--mm2-checkpoint 2440:PAGE`
  (+ route line `2450 POKE 03E5 80`) jumps to a page; `FRAME HOLD 03E5 1B` keeps HP full (start it after the POKE, or the jump never happens; `UNHOLD` ends it). Env:
  `MM6_ENEMY_TRACE=1`, `MM6_WPN_BEATEN=<hex 64-bit mask>` (all: `FFFFFFFFFFFF`), `MM6_WPN_MAGNET=1`, `MM6_WPN_CONCRETE=1`, `MM6_WPN_EQUIP=<1-50>` (keep that weapon equipped),
  `--weapon-cycle on` (L/R cycle weapons).
- **Regression rule:** MM6's own stages need not stay stock (user, 2026-12-11): mod features may change them,
  but every stock difference must be explained. Durable suite (2026-12-09):
  `tools/crossover/qa/stock_regress.sh NEW_BIN REF_BIN OUT_DIR` runs `tools/crossover/qa/routes/mm6-<stage>.route`
  (title -> select -> each of the 8 MM6 stages, then run/shoot/jump) for 4000 frames on both binaries and compares
  168 screenshots (~10 s). Reference binary: the last verified commit, e.g. `git archive HEAD | tar -x -C
  build-head/src`, symlink `nesrecomp`/`recomp-ui` to this checkout's, configure with the `-DNESRECOMP_ROM=...`
  above (or cmake stops) and `ninja -C build-head/b`. The stock routes play 4000 frames from each stage start, so
  they don't see the pause menu or Flame Man's late W-tank.
- **Crossover regression (2026-12-10):** `tools/crossover/qa/crossover_regress.py NEW_BIN REF_BIN OUT_DIR
  [--only stage,..] [--keep]` runs every `routes/x-*.route`: the 76 `x-<stage>-start` / `x-<stage>-boss` plus the hand-written
  set pieces and checks `x-charge-train10` / `-25`, `x-wave-jetski`, `x-wave-shaft`, `x-wave-bubbles`, `x-star-meteor`, `x-charge-bomb`,
  `x-crystal-bomb`, `x-gyro-lift`, `x-gravity-climbs` (each route's first line `# args:` holds its options) on
  both binaries, a screenshot every 250 frames, ~3 min on 12 cores; prints
  per differing route the first frame that differs and keeps only those screenshots (~8 MB a route; /tmp is a RAM
  disk). Same binary twice = all identical (deterministic). start: from the stage start, hp and lives held, run right
  shooting and jumping; boss: `--mm2-checkpoint` on the boss page (or the page before it: walks in through the
  door), turns and shoots both ways. `tools/crossover/qa/gen_crossover_routes.py [--only ..]` rewrites them and
  picks each boss page by trying the last 6 pages with `MM6_ENEMY_TRACE` until the boss takes a hit (~1 min);
  rerun it when a stage's layout or boss changes, then rebuild the reference from the same routes. A difference is
  not a failure by itself: check the screenshots and say which change explains it.
- macOS test build on the user's MacBook (ssh `macbook`): sync with
  `rsync -a --delete --exclude=/build --exclude=/build-mac --exclude=/shots --exclude=/build.log --exclude=/configure.log --exclude='.git' --exclude='*.o' ./ macbook:mm-build/MegaMan6NESRecomp/`
  then `ninja -C build-mac` there (Homebrew: `eval "$(/opt/homebrew/bin/brew shellenv zsh)"`). **Never drop
  `--exclude=/build-mac`.** `tools/crossover/package_macos.sh [--dmg]` (run on the Mac) makes a self-contained
  `~/Applications/Mega Man 6 Crossover.app` (+ `build-mac/Mega Man 6 Crossover.dmg`): the Homebrew dylibs
  (SDL2-compat + its dlopen'd SDL3, freetype, harfbuzz and deps) are copied into `Contents/Frameworks` and
  relinked to `@rpath`, ad-hoc signed. Nothing is written into the bundle: `src/mm6_macos.c` overrides
  `SDL_GetBasePath` with `MM6_BASE_DIR`, which the launcher sets to `~/Library/Application Support/Mega Man 6
  Crossover` (config, mods/state.toml, saves, diagnostics via `NESRECOMP_DIAGNOSTICS_DIR`, last-run.log;
  assets/ and mods/packages/ relinked into the bundle each launch). ROM folder: `MM6_ROM_DIR`, the remembered
  `rom-dir`, `ROMs/` there, `~/mm-roms`, else a one-time folder prompt. Limits: arm64 only, and the minimum
  macOS is whatever Homebrew's bottles were built for (27.2 on this Mac); not notarized (right-click > Open).
- CRT shaders (2026-12-09): `shaders/crt.glsl.in` (original, one pass) -> CMakeLists makes 5 variants (CRT Classic /
  Curved / Consumer TV / PVM, Scanlines) in `<build>/shader-presets`, staged as `assets/shaders` (launcher Shader list).
  The engine's shader path (`nesrecomp/runner/cyc/cyc_shader.c`) gained a GL 2.1 / GLSL 1.20 path (macOS's
  legacy context: no VAO / sampler objects) and sets libretro's `MVPMatrix`. Test a shader without a display:
  `xvfb-run -a build/MegaManNESRemix ROM --config X.ini --window-input route --exit-after N --present-out out.png
  --present-every N-1` with `NESRECOMP_NO_LAUNCHER=1` and `Shader = assets/shaders/<name>.glsl` under `[Display]`.
- macOS engine/UI fixes (2026-12-09, in the forks):
  - Browse buttons hung with a beach ball: tinyfd's osascript dialog opened behind the game. `recomp-ui`
    `src/common/launcher_files.c` now uses NSOpenPanel / NSSavePanel / NSAlert via the ObjC runtime (dlsym).
  - The L3+R3 in-game menu was a blank half-size box on Retina: `nesrecomp/runner/cyc/cyc_ui_imgui.cpp` sets the
    render scale to `DisplayFramebufferScale` around `ImGui_ImplSDLRenderer2_RenderDrawData`.
  - Upstream PRs (opened 2026-12-09, each a branch off upstream master on the fork; watch for review):
    mstan/nesrecomp#186 (HiDPI menu, branch `macos-hidpi-ingame-menu`), mstan/nesrecomp#187 (GL 2.1 shaders,
    `macos-gl21-shader-path`), RetroPortingToolKit/recomp-ui#271 (pickers, `macos-native-file-pickers`).
    If they merge, the forks' crossover branches can later rebase onto upstream without conflicts there.
- Testing the Mac app from here: run the bundled binary over ssh with `NESRECOMP_NO_LAUNCHER=1 MM6_BASE_DIR=<Support>
  NESRECOMP_DIAGNOSTICS_DIR=<tmp>` (without the last one the engine writes `Contents/MacOS/diagnostics`, which breaks
  the signature) and `--present-out` / `--present-every`. A window opens on the user's screen. Open the menu with
  `--virtual-pad` (`900 leftstick+rightstick` / `930 -`) and the user's config (it binds the menu to L3+R3; it is
  fullscreen, which also gives the pad focus); the menu pauses the game, so `--exit-after` never ends: kill the
  process. The user's display renders 6400x3600 (captures ~69 MB): shrink with `sips -Z 1400` before copying.

## Rules the user set
- Commit only when asked; push only when asked (to the visions85 forks via the `fork` remote).
- Use the `gh` command for everything on GitHub (user, 2026-12-29): issues, pull requests, releases, downloads, the API; not the
  website, plain `curl` or a GitHub connector. Name the repository each time, `-R visions85/MegaManNESRemix`: without it `gh`
  picks upstream (`mstan/MegaMan6NESRecomp`) here. Not signed in: `gh auth status`, then the user runs `gh auth login -h github.com`.
- Never put ROMs or ROM bytes in the repo or send them anywhere; read at run time, record offsets. Subagents often
  copy ROM tables into source: grep their output for long hex arrays before accepting it.
- Don't run `find` over `/mnt/games` (ROMs:
  `/mnt/games/MiSTer/games/NES/1 US - G-Q/`). Building a disassembly into a ROM image was denied: don't retry.
- zsh: guard every `rm` with `"${VAR:?}"`, `setopt nullglob` before globs. `local-ask` only for skimming big logs.
- State that changes during play lives in NES RAM or versioned savestate records, never C statics (savestates,
  rewind, netplay). New hooks must also be declared in `game.toml`.
- The user often follows over Remote Control: end with a complete answer and an explicit question when something
  is pending. If a subagent was denied permission, tell the user; don't do it for the subagent.
- **Deliberate limits (keep unless the user says otherwise):** the full charge does 3x the buster on every
  game's enemies; Guts Man's downward shake is shown as upward (MM6's mirroring blanks the screen otherwise).
  **Crossover balance (2026-12-10, user's call)** so the charge matters in MM1-MM3 as in MM4/MM5, in
  `src/mm6_enemies.c`: MM1-MM3 Robot Masters take 1 per plain shot (`BB`: 28 shots, 10 charged, as MM4/MM5). Weapons unchanged.
  `MM6_ENEMY_TRACE=1` now also logs every hit (shot byte, hp before/after). Checked: Heat Man 1/3 per plain/charged
  shot (QA trick: `POKE 056C+slot 11` drops a shot into a slot's
  inbox). Play-checked 2026-12-10 with `tools/crossover/qa/hit_probe.py`: MM1 bosses 28 plain shots;
  MM3 bosses 28 plain / 10 charged (Needle, Magnet, Gemini, Top, Shadow; Snake / Spark 1 per shot until the
  x $80 respawn dies; Hard's "page-24 respawn loop" was a QA error: the stage has pages 0-23, and
  `--mm2-checkpoint` now refuses a page past the last one instead of hanging on READY). **Fixed then:** MM3 bosses died one shot early (O_HP is
  MM3 hp - 1 for MM6's bar, but the death check was `<= 0`): now `< 0` like MM1/MM4/MM5, and Gemini's
  split `hp >= 14` (MM3: below 15); Gemini now splits after 14 hits, as in MM3.
  **MM1 / MM2 enemies have their own games' HP again (2026-12-30, user's call; issues 108, 117):** the balance above had also
  made 13 one-shot kinds take 2-3 plain shots (`k_buster_hits`, removed). MM1: 20 hp less the table's damage; MM2: the hits
  of Normal (damage doubled). An MM2 weapon weaker than the buster needs MM2's number of hits too: its first ones take no hp
  (`EN2_SHAKEN`), and the shot is used up (`mm2_deflect` sets its nibble to 1, or a Metal Blade would hit in every frame).

# Done, newest first
The sections below record finished work: what was built, where, and how it was checked.

## Done (2026-12-18, final check)
- **MM4 castle boss music**: `b4w_boss_music` sent MM6's one-byte $DC request (SOUND $0C), which another sound could overwrite in the same frame. Cockroach Twin (k 57) fought to the stage track. Fixed the same way as G3's MM5 fix: the new `mm6_music_mm4_track()` (src/mm6_music.c/.h) starts MM4 $11 directly. Checked with MM6_MUSIC_DEBUG: Cockroach Twin, Square Machine and Metall Daddy now start $11. Tagged [final].
- **MM3 castle (k 49-54)**: MM3's bank-$12 castle bosses all start MUSIC_BOSS $0D (mm3 src/bank12_fortress_bosses.asm). Wily Machine 3 and Gamma already started it on MM3's driver. Kamegoro Maker, Yellow Devil MK-II and Holograph sent MM6's one-byte $DC request, which was lost on W1 and W2 (they fought to the stage track). Fixed 2026-12-18: all three call `mm6_music_mm3(0x0D)`. Checked with MM6_MUSIC_DEBUG on x-wily3-{1,2,3}-fight: $0D at the bar fill (3707). The Wily 4 refights play $0C, as MM3's `init_boss_wait` does.
- **MM3 Robot Master fights**: played the castle's $0D; now $0C, MM3's Robot Master / Doc Robot / Break Man fight (`mm3_track_for`). Checked 2026-12-18 by pitch profile against a recording of MM3's 22 bosses: every fight up to Break Man matches $0C, Kamegoro Maker onwards $0D.
- **Combined tree vs HEAD 91c6134**:
  - stock_regress: 168/168 identical.
  - crossover_regress: 207/254 identical. The 47 that differ are all MM5 castle routes, which HEAD can't play.
  - x-wily5-flow (32000 frames): stages 68 to 75, then "castle cleared".
- **Walk routes**: x-dark5-1..4-walk (G4) and x-wily5-1..4-walk (G5).
- **QA tools**: copies of build-g3/g4/g5's qa dirs are in the session scratchpad only. The worker builds are deleted.

## Done (2026-12-17, S5): MM5's endgame stages + flow (WILY5_DESIGN.md work item 1)
- **Files:** new `src/mm6_wily5.c/.h` (flow); `mm6_crossover.h/.c`, `mm6_crossover5.c/.h` (castle converter),
  `mm6_crossover4.c` (sprite split), `mm6_layer4.c`, `mm6_enemies.c`, `mm6_music.c`, `mm6_tanks.c`, `mm6_bosses.c`,
  `mm6_exit.c`, `mm6_select.c`, `mm6_save.c`, `CMakeLists.txt` (mm6_wily5.c). **No new hooks** (227 still): the flow
  runs from `mm6_exit.c`'s CD84 / CDC3 / fade-in hooks and the crossover frame.
- **Numbering** (`mm6_crossover.h`): k 68-71 Dark Man 1-4 (MM5 stages $08-$0B), 72-75 Wily 1-4 ($0C-$0F);
  `MM6X_STAGES` 76 (the rematch room stays k 67). `MM6X_DARK5_FIRST` / `MM6X_WILY5X_FIRST` (`MM6X_WILY5` is still
  MM2's Wily 5), helpers `mm6x_is_dark5 / is_wily5 / is_mm5x`, `mm6x_mm5_stage(k)` (24-31 -> 0-7, 68-75 -> 8-15),
  `mm6x_game_of` = 5, alias set 12. `--mm2-stage` names `darkman1`..`darkman4`, `wily5-1`..`wily5-4`. Range audit:
  every `k - 24` / `k >= 24 && k < 32` MM5 test now goes through `mm6x_mm5_stage`; `mm6_bosses.c` only records
  k < 64 in its 64-bit beaten mask (a shift by k >= 64, e.g. the hub's 67, was undefined; now ignored).
- **Banks** (`MM6X_TOTAL_BANKS` 704 -> 744): 704-719 TSA/map (704 + 2j), 720 lists, 721-724 BG CHR (4 KB each),
  725-740 reserved for MM5 castle enemies (E5), 741-743 free.
- **Converter** (`mm6_crossover5.c`, ROM read at run time): block bank per stage F:$D4C2[s] (DM1-4 share bank 8,
  W3/W4 bank $0E), Wily 3 per screen F:$D793 (screens 8-15 = the Robot Masters' banks). Rooms: the boss door pair
  as the RM stages (DM1-3, W1, W2, W4: MM6 doors A/B, door 3 = 0); DM4 = a lone boss room (no doors, as MM5);
  W1 stops at room 15 (rooms 14-15 parm $80, junk after); W4 keeps room 6 after the machine room (the capsule
  room, walled off). Checkpoints from 17:$9169 + 6s (DM4 / W4 none; W3's second = the hub). Wily 3: pages 0-2
  walked (screens 0-2), then one locked page per pad destination from 1B:$8FBB drawn from Wily 3's own bank (hub
  page 3, the Wily Press page 4); the eight arenas (screens 8-15) are **not** converted: they are drawn from the
  Robot Masters' banks and would not fit one MM6 TSA (256 16x16); H5 should play them as guests in the RM
  stages' boss rooms (as `mm6_wily4h.c`). Music F:$D4D2 (castle tracks $08 / $09). Castle stages have **no
  enemies or set pieces** yet (E5 / H5).
- **Flow** (`mm6_wily5.c`, record `mm6.wily5`): the MM5 page centre opens with bits 24-31 beaten (DARK MAN
  CASTLE / DR.WILY CLEAR text, or C5's picture); the first time it calls C5's flash (stub: seen at once).
  START -> the stage reached (C5 scene if any). Clear: DM1->DM2->DM3->DM4 -> (reveal) -> W1..W4 -> castle
  cleared -> C5 ending or the MM5 page; without a scene the next stage loads at once ($F0 = 2: no refill).
  Wily 3: a death past the hub restarts at the hub. Energy (MM5's rule): HP full at each stage start, weapons
  carried; after a scene they are restored over CE58's refill; EXIT STAGE then the centre: energy as left
  (`mm6_exit.c` kept()); game over + continue: MM6's refill (MM5's continue refill 17:L865A).
- **Dispatch points:** C5 `mm6_scene5_begin(scene, arg)` (MM6_SCENE5_DARK_MAP 1 / REVEAL 2 / WILY_MAP 3 /
  ENDING 4), `mm6_scene5_flash_frame(t)`, `mm6_scene5_centre_draw(state)`; D5/W5 bosses
  `mm6_wily5_boss_down(k, hold)`; H5 `mm6_wily5_warp(k, page)`, `mm6_wily5_refights()/_set_refights()`,
  `mm6_wily5_hub_page()`, `mm6_wily5_page_of(k, screen)`. A stand-in for W3's first pad (03:$A47B pad 0) warps
  to the hub; H5 replaces it.
- **Save v16** (`mm6_save.c`): file bytes 40-42 = castle stages cleared (DM1-4 bits 0-3, W1-4 bits 4-7), flags
  (bits 0-2 stage reached, 6 flash seen, 7 cleared), W3 refights won; tank count moves to byte 43. v1-v15 load
  (castle bytes 0; checked with a v15 file made from a v16 one).
- **Routes:** `x-dark5-{1..4}-start`, `x-wily5-{1..4}-start` (stage start, run right, then `MM6_WILY5_PAGE` to
  door A's page -> doors -> boss room; DM3 to its corridor; DM4 straight to its boss room; W3 walks to pad 0 and
  the hub with no jump), `x-wily5-flow` (centre -> 8 stages -> MM5 page, save FF C0 00), `x-wily5-exit`.
  QA env: `MM6_WILY5_CLEAR=N`, `MM6_WILY5_PAGE=P[@F][,...]` (stage frames), `MM6_WILY5_TRACE=1`.
- **Regression** (reference = HEAD built in `build-s5ref/b`): stock 168/168 identical; crossover 207/207 existing
  routes identical (run in batches of 10 names: /tmp is a shared 7.8 GB tmpfs and a full run filled it). The 10
  that differ are S5's own: the 8 start routes and `x-wily5-exit` (the reference has no such stages: no
  screenshots) and `x-wily5-flow` (frame 1250: the MM5 page's centre, locked in the reference).
- **Gaps / blockers:** no enemies, bosses, set pieces on the castle stages. DM3: screens $10-$11 and $1A have no
  floor (the $4A/$4B BG platforms), so a run stops there. DM4: the $49 crusher room's yellow pillars (MM5
  "special" cells, attr 3) are solid; MM5's intended solution is still unknown, a run stops at x $98 on screen 0.
  W3: the hub's other pads, arenas and Wily Press exit (H5). Without C5 the centre goes through MM6's boss intro
  screen of the Blizzard slot (as MM1's Wily 2-4 did before C1).

## Done (2026-12-17, C5): MM5's endgame cutscenes (WILY5_DESIGN.md work item 2)

MM5's scenes re-implemented in C against a model of MM5's RAM/PPU (`Q5`, like C4's `Q4`), played in MM6's
castle-map screen through C3's dispatch (no new hooks); all art, text, palettes and sound ids read from the
MM5 ROM at run time (offsets in comments). Entry points in `src/mm6_scene5.h`; S5's flow (`mm6_wily5.c`)
already calls `mm6_scene5_begin`, `mm6_scene5_flash_frame` and `mm6_scene5_centre_draw`.
- Files: `src/mm6_scene5.c` (engine: screen draw / strip DA47 with $10/$F5/$F6 kept as DB23 does, NMI model,
  fades, entity render, the MM4-engine thread order (idle thread F:DB46 before the script), IRQ splits for
  modes 2 (F:C1A9, $2300) and 5 (F:C213, $7A/$7B), RNG DB49, sound ring -> `mm6_music_mm5_scene`; scripts:
  the Dark Man map 17:L9272, the Wily reveal 17:L9331 (DM4's floor under the mode-2 split, three typed
  messages, Proto Man, saucer, castle scroll) into the Wily map, the Wily map 17:L92CD/L92FD; the select
  centre pictures and flash 17:L8AF1), `src/mm6_scene5_int.h`, `src/mm6_scene5.h`, `src/mm6_ending5.c/.h`
  (bank $0E $A000: desert and saucer, walk-in, cast roll, staff, crawl, PRESENTED BY CAPCOM; exits on START
  or 600 frames into the last screen, then the MM5 select page).
- Shared [C5] edits: `mm6_scene2.c` (on_map/on_wait/active/wanted ask scene5), `mm6_ending2.c` (on_select),
  `mm6_crossover.c` (frame + enable), `mm6_music.c/.h` (`mm6_music_mm5_scene`), `mm6_layer4.c/.h`
  (`mm6x4_layer_ext4`, a fourth outside split owner), `mm6_select.c` (weak `mm6_scene5_centre_sprites` on
  page 5; centre_draw(0) for the closed MM5 centre), CMakeLists.txt.
- RAM: none in NES RAM; savestate record `mm6.scene5` (the whole model; script fingerprint checked).
- Ending skip: `mm6_scene5_skip_ending(now)` (mm6_skip.c's weak hook): 1 while the ending runs, now=1 ends it
  as the last screen's exit does. Checked: A held 3 s in the cast roll -> the MM5 page.
- Measured details: MM5 boots with PPUCTRL $88 (8x8 sprites at $1000, F:FE9C); a $2006 split address's
  fine Y comes from v bits 12-14 ($2300 -> fine Y 2) and the split lands on line+1; MM5's DAFC screen draw
  loses frames with rendering off (modelled, fitted per scene, one more in the ending's walk-in); the
  ending's opening keeps entity tick $9D = 207 and slot 0's y sub-pixel $80 from the W4 stage (measured).
- Select centre (MM5 page): Mega Man's face while closed, the 32-frame backdrop flash (16 x xor $3F), then
  Dark Man's face (patch $8E8F + sprites $8EB1), drawn into MM6's centre tiles with a per-block palette fit
  (as C4). Checked visually (closed / open / cleared), not against the MM5 recomp pixel by pixel.
- QA (`MM6_SCENE5=dmap:N|reveal|wmap:N|ending`, `MM6_SCENE5_AT`, `MM6_SCENE5_DEBUG`, `MM6_SCENE5_OFF`);
  routes x-scene5-{dmap,reveal,wmap,ending}. Verified against the MM5 recomp, every frame:
  dmap:0 2440-3320 pixel-identical (fade-in to fade-out; then MM6 reloads its stage);
  reveal 2427-6707 identical (text start to the Wily map's fade-out; before it MM5 fades its own DM4 stage);
  wmap:1 2437-3350 identical; ending 2437-13681 identical (fade-in to the end of the last screen's hold;
  MM5 holds it forever, the reference needs $2D=0 poked or it keeps the stage's HP bar).
  End to end: x-wily5-flow (centre -> DM1..DM4 with the Dark Man maps -> reveal -> W1..W4 with the Wily maps
  -> ending -> MM5 page) and x-wily5-exit run through. stock_regress 168/168 identical (vs MM6_SCENE5_OFF).
- Gaps: music/sfx ids queued as MM5 but not listened to; centre face colours are a palette fit.

## Done (2026-12-17, D5a): MM5 castle kinds, MM5 castle-boss base, Dark Man 1 / 2
- **Files:** `src/mm6_enemies5x.c/.h` (MM5 castle enemy-kind framework for k 68-75, sibling of S4's
  mm6_enemies4x: rooms = the layout's sections, objects = registered types + the items $B6, kinds built from MM5's
  spawn-code tables 1B:$9A42.. and anim banks, extra anims per kind; registration by weak per-worker functions
  `en5x_<w>_kind` / `en5x_<w>_types` for d5a d5b w5a w5b h5 e5, a repeated {type, screen} adds a room),
  `src/mm6_boss5w.c/.h` (the shared base: MM5 damage rows bank w $A800 + type, themed picks via `k_mm5x`, hits with
  MM5's 48-frame window / flash / tink, `b5w_barrier_class` (only buster + Rush bounce), slot-8 move, bar, input
  lock, boss music, the intro shell $B3 (0A:$A2B3: wait, fall, bar fill, morph by $A3CC/$A3D8/$A3E4[t]), the generic
  death $B4 (0A:$A129 -> 255 f -> victory $18 255 f -> teleport -> `mm6_wily5_boss_down`), BG / sprite colour and
  fade passthroughs to b4w for layer bodies, aim helper; per-worker weak `b5w_<w>_ai` / `b5w_<w>_frame`),
  `src/mm6_boss5w_dark.c` (Dark Man 1 $96 + shot $97, Dark Man 2 $91 + barrier $92, the $B3 shell dispatch),
  `k_mm5x` in `src/mm6_weak.c/.h`, "MM5 Endgame" in `WEAKNESS_CHART.md` (the nine 6.1 rows).
- **Shared edits ([D5a] tags):** `mm6_enemies.c` (include; stage/obj/room/kind lookups and KIND/FRAME/SPR/ANIM/TILE
  bases for en5x; `mm6_en5x_build` after en1x; the S5 "MM5 castle: enemy-free" skip removed; ready / failure lists;
  ai5 lookup appends `mm6_boss5w`), `mm6_crossover.c` (frame hook `mm6_boss5w_frame` for MM5 castle stages),
  CMakeLists.txt (one line: the three .c files). **No new game.toml hooks.** `mm6_en5x_build` runs `mm6x5_build()`
  itself when the layouts are not analysed yet (install_all builds the enemies first).
- **State:** object fields only. Shell: phase $D0-$D2, aux = the spawn code's xvel. DM1: phase 1 walk / 2 shoot /
  3 wait, timer = anim frames, aux = shot timer, vy = turn pause | last hp << 8 | aimed << 13, vx = xvel; $97 =
  phase $80. DM2: phase = 1 + anim frames, timer = stop timer, aux = speed index, vy = his x at frame start (MM5
  $0480, read by the pieces); $92 = phase $81 (timer = reversal 64). Death: phase $E0-$E3 on the controller, pieces
  phase $FE. Tables (thresholds 09:$A0E1, subs 09:$A0E7, offsets F:$EB62, piece velocities 1C:$83BC-$83EC, aim
  F:$ED2B / $ED4B / $F49E / $F4EE) read from the ROM at run time.
- **Dark Man 1:** shell drop when the player stands in the room, bar fill, walk 0.50 facing the player with 30-f turn
  pauses (sub $52), 60-f straight shot (3.00), every hit answered by an aimed 16-way shot (4.00) and from hp < 18 a
  1.50 walk (MM5's hp < 8 branch is the same store); no answer while a shot is out. Killed -> pieces, 255 f, victory
  jingle 255 f, teleport, Dark Man map -> DM2.
- **Dark Man 2:** shell, then two $92 pieces (x +-16, 0.50, reverse every 64 f, carried by his x delta) that bounce
  only buster / Rush; walk 1.00, 120-f stop (sub $41) at each turn; at hp <= 26/23/20/17/14 one speed step a frame
  (+0.25, subs $43/$43/$44/$44/$45). Killed -> the same death -> DM3.
- **Death:** MM6's fate 4 is never used (31:9A24 would run MM6's stage clear + password). 13 of MM5's 16 pieces
  (MM6's free slots), sound $1D; a kind needs `{0x03, B5W_PIECE_ANIM}` among its extra anims (else one MM6 explosion).
- **Routes:** `x-darkman1-fight` (hp poked to 4, buster bytes in the inbox, killed ~2880, Dark Man map -> 69),
  `x-darkman2-fight` (hp 4 at 3000: five speed steps, killed ~3280, map -> 70). QA: `MM6_B5W_TRACE=1`
  ([b5w] / [dm1] / [dm2]), `MM6X_DEBUG=1` ([enemies5x] per stage rooms / objects / kinds / tiles).
- **Verification:** traces against the disassembly (shell 0A:$A2B3 timings: fall 39 f, bar 110 f; DM1 shot timer 60,
  counter-shot 4 f after the hit (tick 4), aimed vectors from F470; DM2 steps, stops, piece reversal); screenshots
  (shell, morph, shots, pieces deflecting buster pellets, death pieces, map). Not compared frame by frame with the MM5
  recomp: reaching the boss rooms there needs a route through the stages (the port enters DM1's stage by holding
  `$26` = 8 while a Robot Master is chosen; the room itself was not reached). stock_regress 168/168 vs HEAD.
  crossover_regress vs HEAD: 207/223 identical; the 16 others are MM5 castle / scene5 routes that HEAD lacks (S5 / C5
  uncommitted). Against the current tree with en5x off (build-d5a/ref-src): the MM5 castle routes differ where the
  kinds appear: DM1 / DM2 (mine), DM3 / DM4 + Proto Man (D5b), Circring (W5a), and the items $B6 the framework now
  places on Wily 1 / 3 (energy pellets; E5 owns ordinary enemies).
- **Gaps:** no pixel / frame log comparison with the MM5 port; themed weapon rows not played weapon by weapon (only
  the buster byte); DM1's aimed shot uses the player's position at the frame it fires (MM5 the same frame); 3 of the
  16 death pieces dropped; MM5 lag frames not modelled.

## Done (2026-12-17, W5a): Big Pets, Circring Q9, the $AD death, Wily 1's ceiling and bricks
- **Files (new):** `src/mm6_boss5w_w5a.h` (file map, phases, private API), `src/mm6_boss5w_pets.c` (Big Pets $4F +
  blocks $7A, box $71, mini robots $7B; MM5 02:$A000-$A28E), `src/mm6_boss5w_circ.c` (Circring Q9 $7C + armour $B1,
  lifts $7D, bombs $7E, shots $7F; 02:$A291-$A5A3, 1D:$BB3B, 1D:$B472), `src/mm6_boss5w_ad.c` (MM5's shared death
  $AD 0A:$A053 + the $30 spawner 1C:$90BA; helpers `w5a_fade` (1C:$8420 with any 20-byte fade table),
  `w5a_freeze_ready` (1C:$84A6's test), the eye-anim step), `src/mm6_set5w.c` (registration `en5x_w5a_kind`,
  `b5w_w5a_ai`, `b5w_w5a_frame`; Wily 1's ceiling $0F (05:$A37C), its probe rule, crush, and the bricks).
  Every table is read from the MM5 ROM at run time (addresses in the comments; no hex arrays in source).
- **Shared edits ([W5a] tags):** CMakeLists.txt (one line: the four .c files); `mm6_boss5w.c/.h` (one helper,
  `b5w_victory(o)`: another death's end = the base's PH_WAIT with the wait done, so $AD ends with the base's
  fanfare / pose / teleport / `mm6_wily5_boss_down`); `mm6_enemies.c` en_offscreen (one line: Circring's kind on
  k 73 is never culled by the framework; its parts do MM5's fixed $DFC3 culling themselves: other x screen, below
  the screen, > 128 px above it; the bombs fly above the top and the left lift reaches x 0); `mm6_crossover.c` (two
  lines: MM5 stage $0C nibble-3 cells (Wily 1's bricks, 41 cells, screens $12-$15) convert as switch group 2, ids
  shared per picture in a 32-px band of a page as MM4 Dust's). Uses W5b's `mm6x5_bg_chr` (R1 $E8 for Big Pets,
  R0 $EA + CHR anim off for Circring). **No new hooks**; game.toml untouched.
- **State (no C statics):** Big Pets head (slot 8 from the freeze): phase 0 wait / 1 redraw / 2 fade+fill / 3 fight,
  timer = redraw count then MM5's t (210), aux = eye anim (bit 7 sub $C3, phase, tick), vx = last frame's bands
  ($78 | $79 << 8: MM5's head reads the blocks' previous-frame values), vy = intro count. A block: phase = state
  (idle/left/stop/right/jitter), timer = t, aux = its hit child's slot + 1; hit child phase $80; robot phase $82
  (|1 zig-zag, |4 moving right), timer = 22-f count, aux = target x. Circring core: phase 0-4 (+$40 = MM5's $A307
  next frame), timer = step count, aux = eye phase << 3 | tick, vx / vy = MM5 speeds; `en_stage_ram()` bytes 0-6 on
  k 73 (index, bomb timer, pause, dive leg, eye wait, dir, intro count). Children phase $80 armour (aux = offset),
  $84/$85 lift (aux = dir, timer = 130-f count), $88 bomb (aux = dir | $10 spawned on screen -1, vy = MM5 yvel),
  $8C shot. $AD: boss phase $C0-$C2 (timer = MM5 $0468), spawner $BE (aux = count), explosion $BF; then the base's
  $E1+. Ceiling: `en_stage_ram()` bytes 0-6 on k 72 (on, virtual y $0498, t, dir, pause, slot, redraw count).
- **Big Pets:** freeze when the player stands in page 27 (17-frame redraw), mode 7 (the layer = MM5 screen $1D; the
  top part at x 0, splits at lines 129 / 161 at x = $78 / $79), R1 $E8, 4-step fade + 112-f fill from 02:$A26F, then
  210-f robot timer (1 or 2 by `$E4+$E7`; x from 02:$A283, no repeat), eye open while a band is off home
  (shootable bits 02:$A28B), blocks: a player shot slides it left at 4.00 to $20, 30 f (jitter), home at 2.00, 6-f
  jitter; the blocks are invisible class-5 platforms carrying a rider, their hit child takes shots while idle (class 1;
  $D while moving, as MM5 lets shots through) and deals contact 5 with box $32; nothing while Gravity Hold is selected.
  $71 deflects everything. Killed -> $AD.
- **Circring Q9:** freeze in page 24, mode 5 (layer = screen $19 at x $80 - x, y $98 - y; split at line 192 to the
  floor), R0 $EA, fade+fill from 02:$A5A4; at the fill's last frame the lifts, the armour and the lap (64 steps of 4 f,
  directions 02:$A5B8 at speed set 8), a bomb every 60 f (thresholds 02:$A5F0), the dive (66-f pause + 4 legs of 66 f,
  shots 16-way after legs 1 / 3, then $A307's snap), eye waits 02:$A5FF, dive eye phase 02:$A603. Armour placed by the
  core after its move (MM5 runs it after the core); bombs and shots run their first step the frame they spawn (as
  MM5's higher slots); a bomb spawned above the top keeps MM5's screen -1 quirk (16 px lower, hidden). Lifts wait
  for a rider, 130 f out, 130 f back, carry the rider (x push only |dx| < 18). Killed -> $AD.
- **$AD:** 84BF (music stop, all other slots removed), CHR anim off, BG rows 1-3 black, bar emptied, the spawner (5
  explosions $2F sub $42, one per 16 f, MM5 sound $2C), backdrop strobe 0A:$A2B1 every 8 f for 128 f, 128 f wait,
  then (standing) sound $F1 and the base's victory tail. The boss keeps its IRQ layer through it.
- **Wily 1's ceiling and bricks:** $0F redraws screen $1C, then the virtual y cycles 48 up / 48 down / 30 still
  (126 f), the layer shows the stage pushed down by s = 240 - y above line 208 (screen $1C's bottom rows on top),
  the floor unshifted. Probe rule (F:$C705): y < 208 -> y - s (wrapping into the stage's bottom rows, solid); the
  floor raw. Crush: a solid shifted cell at the player's (x, y - 5) -> MM6's death (that point fits MM5's crush
  frame; MM5's own test was not traced). Bricks: a player shot (slots 1-3, types $09-$0F) on a group-2 cell
  switches its band group, MM5 sound $2B, an explosion ($01 sub $42) at the cell; the shot is used up. The page
  check (17-21) turns the ceiling off in other rooms.
- **Routes:** `x-bigpets-fight` (MM6_WILY5_PAGE=27@20, shoots the lower block, `MM6_W5A_KILL=2500`, $AD, clear ->
  stage 73), `x-circringq9-fight` (page 24, boss hp poked to 1, jump-shots hit the open eye in the dive at ~2924,
  $AD, clear -> 74), `x-circringq9-lift` (rides the left lift), `x-wily5-1-ceiling` (page 17, run right shooting:
  bricks break 18:113 .. 21:3, crush at 18:104 at s = 48; hp held, so no death). QA env: `MM6_W5A_TRACE=1`
  ([pets] / [circ] per frame, [w5a] $AD, [w1] ceiling / bricks / crush), `MM6_W5A_KILL=F` (the boss dies at frame F
  as from a hit).
- **Verification against the MM5 recomp** (frame logs; MM5 routes reach Wily 1 with `$6F` = $0F and the room by a
  screen jump, Wily 2 by holding `$26` = $0D from the stage select; build-w5a/qa/m5/*.txt):
  Big Pets: freeze -> setup 17 f, setup -> fight 120 f, fight -> first robots 211 f (all equal); the lower block's
  band ($79) frame by frame from the hit: 166 frames identical. Circring: freeze -> setup 17, fill 120, then the core's
  x, y, index, step, bomb timer, pause and dive leg compared every frame for 684 frames (lap, dive, back to the lap):
  0 differences; bombs: positions equal every frame but the spawn frame (MM6's trace shows it before its first step).
  Ceiling: cycle and crush frame (s = 48 at 18:104) as MM5. Not compared: the eye's random waits and robot targets
  (RNG differs from frame 0 of the fight), the $AD timing (taken from the code, not logged in MM5), palettes / pixels.
- **Regression** (reference = HEAD built in `build-w5a-ref/b`): stock_regress 168/168 identical. crossover_regress
  204/227 identical; the 23 others are MM5 castle / scene5 routes HEAD lacks (S5 / C5 / D5a / D5b / W5b uncommitted:
  "no screenshots", scene5 / wily5-flow from their first MM5 frame) and my 4 new routes. Against the current tree
  minus W5a (`build-w5a-ref/cur`, rebuilt from the same sources): the castle routes are identical but
  `x-wily5-1-start` and `x-wily5-2-start` (from 4500: they reach the boss rooms, where Big Pets / Circring now appear)
  and my `x-wily5-1-ceiling`.
- **Gaps:** Big Pets is killed by `MM6_W5A_KILL` in its route (a real eye hit needs the upper block, choreography not
  done); the bricks break per 32-px band group, MM5 per 16x16 cell; the crush test is fitted (y - 5), not MM5's
  routine; Wily 2's wheel mines ($9E/$9F, 1C:$99FE) are not done (an ordinary enemy: E5's per the coordinator) and the
  pipe room (pages 3-11, underwater) was not routed through (pages 3, 4, 6, 8, 10 load; S5's own start route also
  jumps to door A); MM5's IRQ line timing taken as "IRQ line + 1"; no listening check of sounds.

## Done (2026-12-17, D5b): Dark Man 3, Dark Man 4 + the Proto Man scene, Dark Man 4's crusher
- **Files (mine):** `src/mm6_boss5w_d5b.h` (shared helpers: MM5 dir/speed F:$F470 + $ED4B, aim16, EF87 overlap via
  F:$F0F1 / $F0B1, spawn offsets F:$EB62 / $EBBC), `src/mm6_boss5w_d5b.c` (registration: `en5x_d5b_kind`,
  `b5w_d5b_ai` for $B3 on k 70 (D5a's shell forwards it), $A2 and $49 on k 71, `b5w_d5b_frame`),
  `src/mm6_boss5w_dark3.c` (Dark Man 3), `src/mm6_boss5w_dark4.c` (the scene, Dark Man 4, the retry shell, the
  aftermath), `src/mm6_set5_crusher.c` (the ledge switch cells of Dark Man 4's room and the crusher).
- **Shared edits ([D5b] tags):** CMakeLists.txt (one line, the four .c files); `mm6_crossover.c` line ~1036 (inside
  W5a's MM5 switch expression: `s5 == 11 ? mm6x5_switch_kind(...)`); `mm6_crossover.h` (`SW_DM4_LEDGE 12` + the
  prototype); `mm6_layer4.c/.h` (three small extensions, inert unless registered: a probe rule may return
  `r >= 256` = look up on the page `r >> 8` pages right; `mm6x4_layer_cells(k, cell, ver)` = per-cell metatile
  override of an MM5 layer screen + a version number that invalidates the drawn-picture cache). **No game.toml
  hooks added.**
- **State:** object fields + `en_stage_ram()`. k 70: bytes 8-11 the player's saved sprite colours, 12 saved flag
  (paralysis). k 71: 0-3 = MM5 $05DC-$05DF (broken pillars), 4 $FA, 5 $FB, 6 the descent's sub, 7 crusher flags
  (1 on, 2 handed over, $80 QA no-crush); 8 scene flags (bit 0 seen: a retry skips it), 9 saved hp, 10 player
  script state ($11/$12/$13), 11 its step / record index. No savestate records of my own, no C statics with play
  state (the layer4 function pointers are configuration, set again every frame).
- **Dark Man 3** ($B3 shell -> $93, 09:$A0F4..): decide (RNG $E6 = dx + $E7 + 1), walk, bubbles $95 when |dx| <
  $40 (phase 8 tick 4: three at aim-1..+1, speed set $08), jump from 1C:$857E.. tables, apex volleys $94 (even
  phases 0-8, speed set $10, offsets $13/$14). Paralysis (MM5 $54 = $FF) as a helper object: the player parked on
  the idle loop for 255 frames, white sprite colours (MM5 $0612.. -> MM6 $0372/$0373/$0376/$0377), START masked,
  ended early by a hit (1B:$82F1), released before the death clears slots. Death = D5a's base -> boss down.
- **Dark Man 4's room** (stage $0B screen 3, page 3): the ledge records 1B:$8F7F are switch cells (`SW_DM4_LEDGE`,
  air when switched, picture of the row's cell x16 5), opened one by one by the scene (sfx $2B) and all at once on a
  retry. **The scene** ($A2 03:$A01C..$A22E): the fake whistles ($2F), player state $11 walks to $84 / $12 watches,
  the fake's shot sets hp 1 (sfx $1C), the real Proto Man ($A3/$A4, whistle $30) drops in, shoots the fake (reveal
  03:$A260/$A268), Dark Man 4 appears, the real one drops the refill item and leaves; state $13: the player hops up
  to the item (x <= $41), refills to the saved hp (+1 per 4 frames, sfx $26), the ledge opens (records 9..0), state 0.
  **Dark Man 4** ($98 09:$A3..): MM5 modes (stand / jump with xvel from |dx| / volley of $9A), barrier pieces $99
  (b5w_barrier_class: buster + Rush bounce), RNG $E5. **Retry** (scene seen): shell, fall, bar, hp 28, no scene.
  **Aftermath** (state $14): after the victory jingle the player walks to x $38, faces right, teleports;
  `mm6_wily5_boss_down` -> the Wily reveal -> stage 72.
- **The crusher** ($49 1D:$B876, screen 0): MM6 shows MM5's scrolled world (screens 0-2 at s = 240 $FB - $FA)
  with the layer (`mm6x4_layer`: top part + one split + the stage's own floor band from line 192), the probe rule
  maps lines < 192 to the right screen's page / y, broken pillars are air and drawn as 1D:$BA1B[j]. The buster
  (slots 1-3, MM6 types $09-$0F, $FA & $0F = 0, screen x $18-$F3) breaks records 1D:$B9BE (bit tables F:$F2B2),
  sfx $2B. LB96E / $B8E4 copied: 45-frame shake, then sub -= yvel, accel $40 (F:$E9E1, cap 7), exact stop at the
  target, next record. The player is crushed (MM6 death) when the world point (x, y - 5) is solid. After record $1C:
  hand-off to screen 2 = `mm6_wily5_warp(71, page 2)` (teleport reload), and the restart page stays 0 (MM5 has no
  checkpoint on stage $0B: a death anywhere restarts at the crusher; checked in the MM5 port).
- **Routes:** `x-darkman3-fight` (5900 f, MM6_WILY5_PAGE=29@1500, player hp held, boss hp poked 1 at 4300),
  `x-darkman4-fight` (6100 f, MM6_WILY5_PAGE=3@1500: the whole scene, the fight, boss hp poked 0 at 5100, aftermath,
  boss down), `x-darkman4-crusher` (2650 f: two pillars, two descents, crushed), `x-darkman4-handoff` (2450 f,
  MM6_DM4_CRUSHER=done). QA env: `MM6_B5W_TRACE=1` (events of all three), `MM6_DM4_CRUSHER=done` (hand over at
  once) / `=all` (every pillar broken at the start, no crush: MM5's whole descent).
- **Compared with MM5 frame by frame:** the crusher's $FA / $FB sequence (MM5 port, all bits poked and the natural
  two-pillar run): same values step by step (1,1,1,1,1,2,2,2,3,2 to $E0 ...), same 47 frames from the break to the
  first move, crush one frame after the 32-px arrival as MM5 (2391 -> 2392). MM5 lags (its logic runs every second
  frame during the long descent, NT uploads); MM6 does not, so the long descent is faster in frames. The hand-off
  picture (screen 2) matches MM5's. **Not compared:** Dark Man 3, the scene and Dark Man 4 (the MM5 port could not
  be brought to these rooms: $69 / hand-off pokes restart at screen 0 or kill the player); they follow the code
  read from 09 / 03 / 0A / 1C / 1B.
- **Gaps:** MM5 player poses $0D/$11/$1F of the scene are not shown (MM6 walk / stand); the hop is MM6 physics;
  explosions are MM6's small one; the crusher's 2-px shake jolt ($FC) is not drawn and a broken pillar shows no
  explosion ($01 sub $42); the crusher's descent waits while MM6 freezes objects (the READY landing: seen only with
  MM6_DM4_CRUSHER=all); the hand-off is a teleport reload (MM5 swaps the screen under the standing player); the fake's shot
  shape ($86) and the pause mask bit ($10) are guesses; Dark Man 3's walk branch was not seen in the test runs.
- **Regression:** stock_regress 168/168 identical vs HEAD (build-d5b-ref/head). crossover_regress vs HEAD: 207/235
  identical; the 28 others are the MM5 castle / scene5 routes HEAD lacks (S5 / C5 / D5a / W5a uncommitted). Against
  the current tree with D5b's entry points off (build-d5b-ref/cur: en5x_d5b_kind -1, b5w_d5b_ai NULL, b5w_d5b_frame
  and mm6x5_switch_kind 0) on those 30 routes: 24 identical; the 6 that differ are mine: x-darkman3-fight,
  x-darkman4-fight / -crusher / -handoff (new), x-dark5-3-start (Dark Man 3 now in his room, 4250) and
  x-dark5-4-start (2500: the route's buster breaks pillar 0 and the world comes down 16 px; before, the stage was
  blocked at x $98).

## Done (2026-12-17, W5b): Wily Press, Wily Machine 5, Wily Capsule, MM5's final scene
- **Files:** `src/mm6_boss5w_press.c` (the Wily Press $A0 on Wily 3, k 74: the head as layer BG with a moving split,
  the underside $A1, the slam $6D, the rising floor, the death $AC / $AD), `src/mm6_boss5w_wm5.c` (Wily Machine 5
  $A5 and the Wily Capsule $AA on Wily 4, k 75, one controller; registration and dispatch for W5b: `en5x_w5b_kind`,
  `en5x_w5b_types`, `b5w_w5b_ai`, `b5w_w5b_frame`; the shared helpers `w5b_boom` ($2F + its 9 pieces),
  `w5b_put_anims`, `w5b_beam_out`), `src/mm6_boss5w_scene.c` (the in-stage final scene: player states $1C-$23, Wily
  $BA, Dr. Light / the cage $B9, explosions, the collapse picture, the patches + debris, then
  `mm6_wily5_boss_down(75, 1)` -> C5's ending), `src/mm6_boss5w_w5b.h` (internal header).
- **Shared edits ([W5b] tags):** `mm6_crossover5.c/.h`: `mm6x5_bg_chr(k, r0, r1, chr_prog)` (BG CHR banks / CHR-anim
  program set by boss code; the banks become the stage's candidates; < 0 keeps; W5a uses it too) and
  `mm6x5_bg_anim(k, row, prog)` (a BG palette-animation program on a row: the scene's $9A on row 3).
  CMakeLists.txt: one line (the three .c files). **No new game.toml hooks**; everything dispatches from D5a's
  weak `en5x_w5b_*` / `b5w_w5b_*`.
- **State:** Obj fields + `en_stage_ram()` bytes 0-14 (byte 15 = EN5_RAM_FLIP untouched). Press: SR_* on Wily 3.
  WM5 / capsule: SR_* on Wily 4; the scene reuses bytes 2-14 (SC_*) and, while the capsule's tail still runs
  (state $1C), only bytes 3-7 and 14. No C statics hold play state; no savestate records needed.
- **Tables:** all read from the player's MM5 ROM (addresses in each file's header comment): Press 02:$A7BD palette,
  $A7D5 / $A7D9 patrol lengths, $A77C shapes, 0A:$A2B1 strobe; WM5 04:$A58E / $A5FE palettes, $A5AA-$A5DD attacks,
  $A612 / $A61A / $A61F capsule spots, $A629-$A639 orbs; scene 1B:$8FF3 palette, 1B:$9007 explosion spots,
  1B:$901F patches (stage-$0F metatiles $AD00-$B100), F:$EB62 / $EBBC offsets, F:$ECC4 / $ED4B / $F49E aim.
- **Wily Press:** freeze when the player is placed and standing, redraw 16 f, split on, fade 4 steps, bar, underside,
  RNG pick (MM5's $E4-$E7 via en_rng4_mix), patrol / turn / hold / slam / rise; the floor rises 64 px in drawing
  (layer split) and collision (`mm6x4_layer_probe`). Beatable without an hp hold: jump-shooting from x $20 during
  the slam window (sub $57; every shot bounces otherwise). Death: head black, pod flies off, 5 explosions + strobe,
  victory, teleport, Wily 4. The boss bar goes with the pod (as MM5).
- **Wily Machine 5 / Capsule:** redraw of screen $0C into the layer, R0 $EC / R1 $EE + CHR anim $86 (re-applied each
  frame: a palette-record restart in mm6_crossover5 put the room's $BC back and garbled the machine), fade, bar,
  the four attacks, the lunge on a core hit (jump needed: buster shots at standing height pass under the core),
  the death (explosions, darken, gone) -> the capsule (screen $0D, R0/R1 $BC/$BE, music $16), relocations, orbs,
  ground shots; its death hands over to the scene.
- **Scene:** a hidden $A5-kind director drives MM6's player with the virtual pad (input unlocked only while he
  walks; the lock parks him otherwise); the jump to the cage is MM5's (yvel $06.A4, xvel $02.6A, gravity $40) written
  to slot 0 at the frame end; the cage follows him down; lights out (rows 1 / 3 -$10 every 8 f); screen $0B in the
  layer, 12 explosions, the collapse with shake until Wily ($BA) has sneaked off, 12 patches (`en_put_cell`) +
  debris, the walk off, the picture down to $50, the ending.
- **Routes:** `x-wilypress-fight` (env MM6_WILY5_PAGE=4@100 MM6_PRESS_HP=3; killed ~3524, Wily 4 loads),
  `x-wilymachine5-fight` (MM6_WILY5_PAGE=7@100 MM6_WM5_HP=2; killed ~2676, capsule ~2868),
  `x-wilycapsule5-fight` (+ MM6_CAPSULE_HP=2; capsule killed ~3716, scene, ending ~6285, castle cleared).
  QA env: `MM6_B5W_TRACE=1` ([press] / [wm5] / [capsule] / [scene]), `MM6_PRESS_HP`, `MM6_WM5_HP`, `MM6_CAPSULE_HP`.
- **Verification vs the MM5 recomp (build-r5, poked into the rooms):** Press: frame logs of the intro (freeze ->
  split +17, fill +29, full +137 in both), slam / rise and the death compared by screenshots side by side (match;
  ours runs the same sequence). WM5: palette RAM identical after the fade (0F 30 1C 0B / 0F 30 36 1C / 0F 30 27 17,
  sprites 20 11 / 20 25 15); the machine's picture and position match; the death (darken, gone ~75 f after the
  kill) matches. Scene (kill at K): state timeline MM5 $1C K, $1D K+374, $1E K+1287, $1F K+1341, $20 K+1638, $21
  K+2230, $22 K+2319, $23 K+2436; ours $1D K+377, $1E K+1296, $1F K+1350, $20 K+1645, $21 K+2241, $22 K+2330,
  $23 K+2447, ending K+2569 (MM5 ~K+2574). The +9-11 frames come from MM6's walk speed in $1D. Screenshot grids
  of room switch, jump, lights out, collapse, patches match.
- **Regression:** stock_regress 168/168 vs HEAD. crossover_regress vs HEAD: 207/235 identical; the 28 others are MM5
  castle / scene5 / wily5 routes HEAD lacks (S5 / C5 / D5 / W5 / H5 uncommitted: 23 have no reference screenshots). Against the current tree
  without W5b (build-w5b-nowb): 230/235 identical; the 5 that differ are my
  three routes and x-wily5-4-start (the machine sits in its room from ~4500) and x-wily5-refights (H5's pad 9 lands
  in the Press room at 11250: the Press freezes and redraws; the player there beams in at x $80 over the spikes).
- **Gaps:** the player's MM5 poses in the scene (surprised $C4, jump sub 7) are MM6's standing / walking frames;
  the walk in $1C / $1D / $22 is MM6's speed (+9-11 frames); MM6's sprite multiplexing flickers Light / Wily in
  the busy collapse frames; the capsule's death in mm6_boss5w_wm5 uses a C hand-off (w5b_scene_begin) rather than
  a separate object; Needle Cannon / Yamato Spear (themed rows) on WM5 need a jump like the buster; themed weapons
  not played one by one (buster only); MM5 lag frames not modelled.

## Done (2026-12-17, E5): the MM5 castle stages' ordinary enemies
- **Files (new):** `src/mm6_enemies5x_e5.c` (registration `en5x_e5_kind`: on k 68-75 a type gets a kind when its AI
  exists; per type the anims its AI shows besides the spawn anim, as (anim-bank type, sub) MM5 ids, the same sets
  `gen_enemy_data.py mm5_data` gives the Robot Master stages: own + descendants + `mm5_extra_anims.json`; MM5 ids,
  not ROM bytes), `src/mm6_enemies5x_e5ai.c` (the two castle-only AIs: Wily 2's wheel mine $9E with its shots $9F
  and bubbles $BF, Dark Man 1's circler $5C; header comment = the MM5 behaviour with addresses),
  `src/mm6_enemies5x_e5.h`. Every table is read from the MM5 ROM at run time (no hex arrays in source).
- **Reused AIs:** every other ordinary castle type is an MM5 Robot Master stage type and runs its existing
  `src/mm6_enemies5_<stage>.c` AI (found by type through `mm6_enemies.c ai5_for`). Audited for castle use: the
  spawn-list readers in gravity / wave / stone used `o->stage - 24` (wrong bank on k 68-75) -> `mm6x_mm5_stage()`;
  star's catapult bob is `o->stage == STAR` only; napalm's BG layer, gyro's lifts and stone's Eddie / stage RAM are
  RM-stage-only types. Castle codes differ from the RM ones only for $3D (Wily 1 codes $3C-$3E / $7F: sub $05,
  velocity index 0 / 5) and $9C (code $1F = $1E's params).
- **Ownership table** (types on the castle spawn lists 1B:$9AD2[code], stage bank $AA00/$AB80; "AI" = where it runs):

  | stage | ordinary enemies (AI exists in RM files unless noted) | owned by others | commands (never claimed) |
  |---|---|---|---|
  | DM1 $08 (k 68) | $54 gyro patrol, $16 napalm hopper, $63 stone dropper, $3D wave crawler, $53 stone walker, $19 charge flier, $64 wave turret, $9C star crawl cannon, **$5C circler (new, E5)** | $B6 items (framework), $4C H5, $B3 D5a | - |
  | DM2 $09 (k 69) | $3D, $2B stone cannon, $66 gravity diver, $1D charge walker, $13 crystal bomber, $2A crystal shooter, $28 gravity pod, $54, $3B star capsule jumper, $1B napalm gunner, $16 | $B3 D5a | $C0 $C1 |
  | DM3 $0A (k 70) | $21 napalm gunship, $53, $63, $56 stone pod, $2B, $68 stone flier, $2E stone drop lift, $13, $1B, $3B, $66, $20 gravity jumper, $12 gyro diver | $4A / $4B H5, $B3 D5b | - |
  | DM4 $0B (k 71) | none | $49 crusher, $A2 D5b | - |
  | W1 $0C (k 72) | $3D (codes $2E $30 $3C $3D $3E $7F), $3E star catapult, $56, $60 gravity popgun, $66, $31 crystal triple, $1B, $5D gyro dispenser, $68, $2B | $0F / $4F / $7A / $71 W5a | $CC $C1 $81 |
  | W2 $0D (k 73) | $63, **$9E wheel mine + $9F / $BF (new, E5)**, $3D, $50 stone hard hat, $56, $17 stone roller, $5D, $20 | $7C W5a | $90 $C1 $CE $CA $CC |
  | W3 $0E (k 74) | $64 | $AF / $B3 H5, $A0 W5b | - |
  | W4 $0F (k 75) | $9C, $64 | $A5 / $B9 W5b | - |

- **Wheel mine $9E** (1C:$99FE): wait (anim $99 held, faces him; |dx| < $40 runs it, shape $C1 = shootable) ->
  jump 2.58 up -> rise (gravity $15 net, never leaves the water: a non-water probe cell while rising -> yvel FF.00)
  -> 3 shots $9F 12 f after the jump (angles 2/4/6 or 10/12/14 at F470 row $18; not while the last volley's middle
  shot lives) -> falling: on solid -> land (anim $98, 64 f closed, shape $91) else sink 12 f -> rejump (RNG bit) ...
  Bubbles $BF every 120 / 40 f, rising 1.00, deleted on solid / non-water. Water = `en4_coll` nibble 8.
  RAM: phase = state | anim index << 2 | anim phase << 4 | bubble toggle bit 6; timer = $0468 / $04B0; aux = bubble
  timer; vx = middle shot slot | anim tick << 8 | $1000 open; vy = yvel. Shots phase $80, bubbles $81.
  Closed: wiped5 + class5 (shots bounce); open: class $10 | contact, `en_take_hits`.
- **Circler $5C** (1C:$9C8A): homes at 2.00 px/f (16-way angle re-aimed every frame) to 32 px above him, snaps
  within 3 px, then circles: angle 12, every 6 f (first leg 3) angle - 1, carried by his move since the last frame;
  after 5 more passes at angle 12 it flies left for good. RAM: phase 0 init / 1 home / 2 circle / 3 away; timer =
  $0480; aux = angle | circles left << 4; vx / vy = his x / y last frame.
- **State:** objects' fields only; no `en_stage_ram` bytes, no statics changed during play.
- **Shared edits ([E5] tags):** CMakeLists.txt (one line: the two .c files); `src/mm6_boss5w.c` (`WEAK_AI(e5)` and
  one line in `mm6_boss5w()`: `b5w_e5_ai`); `src/mm6_boss5w.h` (one declaration line); `src/mm6_enemies5x.c` (D5a's:
  `MAXT` 2400 -> 4800: the castles' enemy rooms need 3122 tiles, 2400 was full); `src/mm6_enemies5_gravity.c`,
  `_stone.c`, `_wave.c` (`o->stage - 24` -> `mm6x_mm5_stage(o->stage)` + an include); `src/mm6_enemies5_wave.c`
  crawler $3D: spawn sub $05 (1B:$9BF2[code]) -> anim $05 instead of $06, and its speed from the spawn velocity
  index (1B:$9D12[code] & 7 -> $9DAA / $9DA2; 1D:$A1E6 copies xvel to yvel): codes $2E / $2F / $3C / $3E crawl at
  1.00 (was 0.50 for every code; MM5 port: DM1 code $2E 1.00 px/f), fast = speed + 1.00. This also changes the
  Gyro stage's codes $2E / $2F (MM5 stage 3 screen 5) to MM5's 1.00; no route saw it. **No new hooks**; game.toml
  untouched; banks 725-740 not used (the framework reads CHR-ROM directly).
- **Routes:** `x-dark5-1-enemies`, `x-dark5-2-enemies`, `x-dark5-3-enemies`, `x-wily5-1-enemies`,
  `x-wily5-2-enemies`, `x-wily5-3-enemies`, `x-wily5-4-enemies` (hp held; MM6_WILY5_PAGE reloads at each page with
  enemies every 300 stage frames, the last = the boss room; a `POKE 0486` 65 f after some reloads moves him off a
  pit / out of a wall; stands, shoots, jumps both ways). Every listed type spawns in them (MM6_ENEMY_TRACE).
- **QA env:** `MM6_E5_TRACE=1` ([e5] per mine / circler per frame), `MM6_ENEMY_TRACE=1` (spawns), `MM6X_DEBUG=1`
  (kinds / tiles per castle stage), `MM6_WILY5_PAGE=P@F,...`, `MM6_POS_LOG=1`.
- **Verification against the MM5 recomp** (frame logs; Dark Man 1 = holding `$26` = $08, Wily 2 = $0D, room by
  holding $F9 / $29; build-e5/qa/m5/*.txt): circler: from the snap, x / y relative to the snap point and the angle
  compared every frame for 63 frames: 58 equal, 5 single frames 1 px off in x (sub-pixels left from the different
  approach path); the snap point = (his x, his y - 32) in both. Wheel mine: trigger -> jump 23 f, jump yvel 2.95,
  gravity $15/f, rise 32 f to the apex, shots 12 f after the jump, sink 12 f, rejump, bubbles 1 px/f: all as MM5 (per
  state, not per frame: MM6's room and timing differ). Crawler speed: MM5 1.00 px/f for code $2E (DM1 screen 6).
  Not compared: the other reused types frame by frame (their AIs were verified on the RM stages by their authors),
  mine shot paths, RNG-dependent rejump choices, palettes / pixels.
- **Regression:** stock_regress 168/168 identical against HEAD (`build-e5/head/b`) and against the current tree
  minus E5 (`build-e5/noe5/b`, the same sources with my edits taken out). crossover_regress against minus-E5:
  223/244 identical; the 21 others are all MM5 castle routes (dark5-1/2/3, darkman3-fight, wily5-1/2/3/4 start /
  enemies / ceiling / snake / blocks, wily5-exit / flow, wilycapsule5-fight), which now show castle enemies.
  Against HEAD:
  207/244 identical; 32 are MM5 castle routes HEAD cannot run ("no screenshots": S5 / D5a / D5b / W5a / W5b / H5
  uncommitted, my 7 routes among them) and 5 are C5's uncommitted MM5 scenes (x-scene5-dmap / ending / reveal / wmap,
  x-wily5-flow from 1250); none outside MM5's endgame.
- **Gaps:** reused AIs keep their RM-stage behaviour (no castle-specific quirks were found in the spawn params but
  $3D / $9C); the mine's shot paths and RNG rejumps were not compared frame by frame; the routes stand and shoot
  rather than play through (some poked x positions); DM3 pages 21 / 26 and W2 page 8 drop him into pits from the
  page start, so the routes skip them (their enemies show from neighbouring pages).

## Done (2026-12-17, H5)

MM5 Wily 3's teleporter hub and refights (k 74, MM5 stage $0E) and the Dark Man set pieces: DM1's appearing blocks,
DM3's block snake. Uncommitted, built in `build-h5`, HEAD reference in `build-h5ref/b`.

- **Files:** new `src/mm6_wily5h.c/.h` (hub, pads, refights, return orb), `src/mm6_set5.c/.h` (DM1 / DM3 set
  pieces, `en5x_h5_kind`, `b5w_h5_ai`, `mm6_set5_probe`). **No new hooks** (game.toml untouched): everything is
  dispatched from S5's mm6_wily5.c, the boss-room on_beaten (mm6_bosses.c), mm6_crossover4.c's on_split, the teleport
  floor slot (mm6_crossover.c mm4_beam) and 3E:DA11 (mm6.x4.layer-probe, mm6_layer4.c).
- **Shared one-line edits, tagged [H5]:** mm6_wily5.c (include; leave / result / stage_begin / frame / enable /
  register call mine; S5's stand-in `w3_pad` disabled; header), mm6_wily5.h (the Press hand-off note), mm6_exit.c
  (include; code_now: a refight counts as Wily 3), mm6_bosses.c (include; F523 "not beaten" during a refight, as the
  rematch room), mm6_crossover4.c (include; on_split draws the pad lights / orb), mm6_crossover.c (include; mm4_beam
  takes mm6_wily5h_beam_y while a pad landing runs), mm6_layer4.c (include; on_probe asks mm6_set5_probe first),
  CMakeLists.txt (mm6_wily5h.c, mm6_set5.c).
- **Hub (mm6_wily5h.c):** pads read at run time: positions 03:$A47B (count from 03:$A456), destinations 1B:$8FBB,
  return points 1B:$8FE3/$8FE4, mask bits F:$F2B2. Pad touch = MM5's box (F:$EF87, shape 6), player free. Pad 0
  (screen 2) -> hub page 3 at (80,34); pads 1-8 -> the Robot Master's own stage (24-31) at its boss room (corridor
  + 1, as the rematch room), landing at the pad's arena x / y; pad 9 (exit, open only at mask $FF) -> page 4 (the
  Press room) at (20,B4). Won pads: their capsule is closed by MM5's 0B:$80AB packets (per bit, 0B:$8008 / $8010),
  the exit opened at $FF by 0B:$80E5 (BG only: MM5's row-1 collision change of the exit cells is not modelled).
  Pad lights: anim $AF sub $6A decoded from the MM5 ROM (CHR copied to sprite tiles $FD-$FF each frame).
  Refight: MM6's victory is stopped (coroutine slot $16 removed when slot 8 empties); the return orb ($B0 sub $74,
  MM5 death 0A:$A129: from the boss's position, yvel $FF.00, gravity, lands at y $B8, MM5's palette row 1
  restored); touching it (MM5 state $17, 1B:$8A5E): mask bit set + save, HP +1 every 4 frames up to 10 units
  (sound $26), then sound $35 and the beam to the hub at the pad's return point, the pad now closed. Death in an
  arena -> the hub; game over -> Wily 3 (CONTINUE); EXIT during a refight = Wily 3's energy rule (mm6_exit.c). The
  mask is S5's (save v16), kept through death / game over / EXIT. Landing: READY cut, x / y forced, the beam's floor
  test moved to the landing floor (mm6_wily5h_beam_y). A restart in the Press room (pad 9 set $0684 = 4) beams in at
  x $20 (MM6 would come down at $80 over the spikes; W5b's report), READY kept.
  $AF / $B0 / $B3 are not kinds on k 74 (en5x_h5_kind -1): pads and orb are drawn by mm6_wily5h.c itself.
- **DM3 block snake ($4A / $4B, 05:$A53D / $A5FE):** the head steps the path 05:$A77D (index 0 on screen $0F, $26
  else) every 16 frames and spawns a block child (phase $40) at its cell; the block draws metatile $9C of the
  screen's tile bank (`mm6x5_block_bank`, $AD00 / $B100) into the nametable every frame and is solid TERRAIN via
  mm6_set5_probe (3E:DA11: $11 = max(1), $13 = 0, probe returns), for 143 frames, then draws the stage's cell back.
  The tail does nothing (fixed lifetime = MM5's tail timing). A block written into the player lifts him onto its top
  (else MM6's snap kept him inside and its crush check killed him) [?: inferred, MM5's own reaction not traced].
  Class-5 objects were tried first: 1-px sink, the next block of a row acted as a wall, the pipe row caught his
  head. Note: `en_put_cell` writes a next-page cell into the other nametable, which MM6 does not show (it scrolls a
  room inside one nametable); mm6_set5.c has its own put_cell (column at x & 255 in $FA's nametable).
- **DM1 appearing blocks ($4C, 1D:$BA7D):** controller hidden; 60 frames after it runs, a 60-frame cycle of
  groups from 1D:$BAF6 (x, y, flag; start 1D:$BAE3 + screen), sound $39 per block; blocks (type $01's anim $B9,
  registered as an extra anim of $4C) are class 5, 16x16 (shape 0), 119 frames.
- **$5C (1C:$9C8A, DM1 screen $14)** is an enemy (homes in on the player and circles him), not a set piece: not
  done; E5 or whoever owns it should take it (coordinator: "stays H5's" - not done, see gaps).
- **Compared with the MM5 port (frame logs, `--frame-log`, RAM):** snake: MM5 head spawned f, block n written
  f + 17 + 16n, erased f + 160 + 16n (list $06C0, screen $0F); ours (enemy trace): head 2450, first block 2467,
  16 apart, first block removed 2610 = f + 160; positions follow the path (E8, D8, C8 up, then right ...), blocks'
  look matches MM5 (green tile $9C). DM1: MM5 controller spawned 2661, groups 60 apart, blocks live 119 (2842 ->
  2961), first group (38,98),(98,B8); ours: groups 60 apart, 2803 -> 2922 (119), same positions / order. Refight
  orb: MM5 orb (ar5k route, 0A:$A129) vs ours side by side: same 2-phase flashing ball on the floor. Pad positions /
  hub closed-capsule art vs MM5 (mask $55 / $FF screenshots). Not compared: the orb's fall frame by frame
  (gravity approximated), the refill's exact sound timing, the lift reaction.
- **Routes:** `x-wily5-refights` (hub via MM6_WILY5_PAGE=3; pads 1-8 by MM6_WILY5H_PADS, boss hp 1 by
  MM6_WILY5_REFIGHT_HP, orb by MM6_WILY5H_ORB; all eight won, mask $FF, pad 9 -> page 4 at x $20 by ~11250).
  `x-dark5-3-snake` (page 14 -> on the snake over pipes, the lifting column, the first mine, to 11:90 at 3360).
  `x-dark5-1-blocks` (page 16 ladder -> page 17 crossed on the blocks -> page 18 at 3400). Made with a closed-loop
  input generator (savestates every 4-24 frames): build-h5/qa5/ride.py / ride2.py.
- **QA env:** MM6_WILY5H_TRACE=1 (`[wily5h]`), MM6_WILY5H_PADS=i[,j..] (puts him on pads in turn), MM6_WILY5H_ORB=1
  (puts him on the landed orb), MM6_WILY5H_MASK=hex (refight mask at the first Wily 3 load), MM6_WILY5_REFIGHT_HP
  (boss hp in refights). Enemy trace shows the snake / block objects.
- **Regression vs HEAD 91c6134 (`build-h5ref/b`, built from `git archive HEAD`):** stock_regress.sh 168/168
  identical. crossover_regress.py 207/244 identical; 32 routes have no HEAD screenshots (HEAD lacks the MM5 castle
  stages: bigpets / circringq9 x3, dark5-* x9, darkman*-fight / crusher / handoff x6, wily5-1..4 start / enemies /
  ceiling, wily5-exit, wily5-refights, wilycapsule5 / wilymachine5 / wilypress); 5 differ: x-scene5-dmap / ending /
  reveal / wmap (from frame 2500) and x-wily5-flow (from 1250), which are C5 / S5's uncommitted MM5 scene / flow work
  that HEAD lacks (not traced to H5; no tree-minus-H5 build was made). Run in 12-route chunks, pngs deleted.
- **Gaps:** DM3 not walked past page 17's mine row (the C8 row runs under it; how MM5 means it to be passed is
  not worked out) and DM1 page 18 not crossed (inputs not found); E5's cannon $64 now blocks the corridor to pad 0
  (S5's x-wily5-3-start no longer reaches pad 0; my route starts at the hub); $5C not done; orb gravity
  approximated; MM6's teleport sound instead of MM5's on the pad beam; exit capsule row-1 collision not modelled;
  sprite tiles $FD-$FF used by the hub / orb could clash with another user of those ids on k 74 / 24-31.

## Done (2026-12-17, G1)

The Dark Man side of the MM5 gap list (BRIEF_MM5_GAPS.md "G1"), the MM5 port boss-room recipe, and the H5 follow-ups
the coordinator handed over. Uncommitted; built in `build-g1`, HEAD reference `build-g1/ref/b` (git archive HEAD).

- **Getting the MM5 port into a boss room (recipe):** (a) a checkpoint: `POKE 0069 <checkpoint screen>` plus a death
  (`POKE 0030 07`, `POKE 0468 10`, `POKE 0480 00`); (b) any room: at frame F `HOLD 00F9 <screen>`, `HOLD 0029 <room>`
  and the same death pokes, `UNHOLD` both ~200-300 frames later (examples: build-h5/qa5/dm3.txt, build-g1/qa/m5/dm1-3.txt,
  dm4a/b.txt: DM1 F9 $16 / 29 $09, DM2 $17 / $0C, DM3 $1D / $0D, DM4 screen-jump). Hold $006E FF / $00BF 02 for lives,
  `HOLD_MIN 00B0 9C` for hp. Frame logs (`--frame-log`, `--frame-log-frames a:b`) -> RAM per frame.
- **MM5 player poses (new `src/mm6_pose5.c/.h`, hook `mm6.pose5.draw` at 3F:E1E1, game.toml):** `mm6_pose5_set(anim)`
  / `_show` / `_anim` / `_phase` / `_timer` / `_behind`. Draws MM5's own player anim (bank $12/$13 descriptors
  $8600/$8700, records $8000-$8300, positions $8400/$8500, CHR from the MM5 ROM) over MM6's sprite at the object sprite
  pass, advancing as MM5's E08F; tiles go into MM6 sprite tiles $20-$43 (slots not shown in the displayed OAM),
  restored from the form gfxset when it ends. State: savestate record "mm6.pose5" (v1). QA: MM6_POSE5_TRACE=1.
  Used by the DM4 scene (anims 1 / $0D / $11 / $1F / 7) and by G2 (W4).
- **Dark Man 4 scene (dark4.c, [G1] lines):** frame-compared with the MM5 port (T0 = state $12): the shot hit (MM5
  +177; was +168), real Proto Man's fall (initial 0.25 down), land / shoot / reveal / DM4 / item / leave (each was 1
  late), the fake's 2nd shot (the $D4 stop test), the hop (MM5's 4.7E take-off from its 2nd frame; landing 1 frame
  late: MM6 runs objects before the player), the step back to $5C, the ledge fall mid-record, refill 120 frames,
  DM4's first jump speed all match. The fake's shot box: shape $0408 = 0 read in the MM5 port (16 x 20), not $86.
- **Shell (mm6_boss5w.c b5w_shell, dark4 retry shell):** MM5's $A317 falls into E968 the frame it triggers: y + 1,
  yvel 1.40, move then gravity: the drop now takes 35 frames as MM5 (4 frames shorter in every DM route).
- **Dark Man 1-3 AI vs MM5 (RAM frame logs, no input, rel. to the morph):** DM1 x / anim / shots identical to rel 465
  (then the player differs: MM6's knockback); DM2 boss and pieces identical to rel 235 (player-driven turn after);
  DM3 identical to rel 386 with MM5's RNG seeded (QA `MM6_B5W_SEED=E4E5E6E7` hex, written at "bar full"), then the
  player's x differs. Fixed for that: children run the frame they spawn (en_run_now: DM1 shot, DM3 shots / bubbles,
  DM2 pieces, whose carry by his x is now added after his move); MM5's DFC3 off-screen delete (no margin, after the
  move); a shot / bubble that left is kept hidden one more frame because MM6 runs slots downwards (the body's "wait
  while a $97 / $95 exists" saw it gone a frame early); DM3's apex -> fall in the same frame; DM3 landing keeps the
  y sub (MM5's floor snap). mm6_enemies.c en_offscreen: Dark Men ($B3) and the DM4 scene ($A2) cull themselves.
- **DM3 walk branch / pause:** route `x-darkman3-walk` (no input): the walk at ~2504, paralysis ~2711, START at 2730 does
  not pause (MM5 1E:9E8D: no pause while $54 is set; so bit $10 is right), START at 3020 after it does (3120 resumes).
- **Crusher (mm6_set5_crusher.c):** the shake's jolt ($FC = t & 2 before the decrement, 1D:$B8E4: the world band's x,
  the floor band not; measured 2 px in screenshots), the broken pillar's explosion (MM6's small one, a C_FX child),
  and the crusher now runs while MM6 holds objects for the READY (d5b_crusher_frame runs it when it did not run;
  stage RAM byte 12 = "ran this frame", cleared at the frame's end): with MM6_DM4_CRUSHER=all the descent ends at
  2254 (was 2290: 36 frozen frames) and the hand-off follows the next frame. x-darkman4-crusher unchanged in timing
  (2463 / 2518 / 2538 / 2593, crushed 2594).
- **Boss death:** all 16 pieces: 13 slots; pieces 11 / 13 / 15 share the slots of 10 / 12 / 14 on alternate frames;
  a piece's place = slot 8's (the controller, never moved) + (t + 1) x its velocity (1C:$83BC..), no new state.
- **H5 follow-ups:** en_put_cell (mm6_enemies.c) now finds the mirroring at run time: wrapping (MM6's stages) writes at
  (x & 255) of the camera's nametable while the cell is on screen (cam - 7 .. cam + 248: the left / right part cells
  share a column, the one not under the 8-px mask wins), side by side keeps the old next-page rule. mm6_set5.c's own
  put_cell removed. x-dark5-3-snake identical to build-h5's binary with it; x-cockroachtwin-fight, x-mothraya-fight,
  x-toad-boss, x-wily2-boss identical to build-h5's. Snake (traced in the MM5 port, screen $0F, player put under the
  head): the head is a solid object from 6 frames after it reaches a cell (05:$A5E6: anim phase 2 -> $0528 | $02) until
  it leaves and writes the BG block; a player standing under it rises onto it on the next frame, y = top - 12 + 9,
  + 4, + 0 (D4 -> CD -> C8 -> C4). Now: the block child is spawned at arrival + 6 (10 frames before its picture) and
  puts the player at those offsets (not terrain while he is in it). x-dark5-3-snake re-ridden with H5's rider.
- **Not done, why:** MM5's seamless swap to screen 2 (MM6 cannot replace the page under the player without the reload:
  the stage nametable / page tables would have to be rebuilt in one frame; still mm6_wily5_warp). MM5's lag frames
  in the long descent: they come from MM5's CPU time (NT uploads past vblank) and land on frames we cannot know
  without running MM5's timing; modelling them would mean a measured per-frame skip table: not clean, not done.
  Fake Proto Man's 2nd shot / real's shot (+684) not re-checked by frame log after the last fix. DM2 bar fill 110 vs
  111 and refill phase: $9D vs $F3 counter phase (inherent). The snake's head anim before its block (MM5 sprite) is
  still not drawn (the head stays hidden), and a block entered from below is only made non-solid while he is in it
  (MM5 not traced for that case). H5 item 1 (real start-to-boss walks for DM1 / DM3, DM3 page 17's mine row, DM1
  page 18, E5's DM3 pages 21 / 26): not done (no time left; the snake part of DM3 is ridden to 11:AB).
- **Shared edits ([G1]):** game.toml (hook mm6.pose5.draw, 1 of my 2), CMakeLists.txt (mm6_pose5.c), mm6_enemies.c
  (en_offscreen: Dark Men cull themselves; en_put_cell mirroring + include cyc_render.h), mm6_boss5w.c (shell fall, 16
  pieces, QA MM6_B5W_SEED), mm6_boss5w_d5b.h (d5b_offscreen: no margin). D5a / D5b / H5 files: dark.c, dark3.c,
  dark4.c, set5_crusher.c, set5.c.
- **Routes:** new `x-darkman3-walk`; `x-dark5-3-snake` re-ridden. QA tools in build-g1/qa (frame-log -> RAM: ram5.py /
  ram6.py, dump5.py, cmp1.py MM5-vs-MM6 boss / children compare, cmpbin.sh two-binary screenshot compare, h5/ the rider).
- **Regression:** stock_regress.sh 168/168 identical vs HEAD 91c6134 (build-g1/ref/b). crossover_regress.py vs HEAD:
  207/245 identical; 33 have no HEAD screenshots (MM5 castle routes) and 5 differ (x-scene5-dmap / ending / reveal /
  wmap from 2500, x-wily5-flow from 1250): the same five H5 found, from uncommitted C5 / S5 work. MM5 castle routes vs
  build-h5's binary (the tree before G1, 18:05): 21/40 identical; differing and mine: darkman1-4-fight, darkman3-walk,
  dark5-1/2/3-enemies and dark5-1/2/3-start (boss rooms: the shell drop, AI fixes), dark5-4-start / darkman4-crusher /
  darkman4-handoff (jolt, explosion, READY), dark5-3-snake (snake timing); all kills / boss-downs still happen
  (DM2 3280, DM3 5187, DM4 5122). Not mine (files changed by others after 18:05: pets.c, wily5h.c, scene.c):
  bigpets-fight (G2's real kill), wily5-1-start (Big Pets hit spark), wily5-refights, wilycapsule5-fight (scene
  scroll timing) - not traced further.

## Done (2026-12-17, G2): MM5 gaps, Wily side (W1 / W2 / W3 / W4 scene)

The G2 items of BRIEF_MM5_GAPS.md, plus H5's Wily 3 gaps (the coordinator handed them over). Built in `build-g2`.
References: `build-g2/ref/b` (HEAD 91c6134, from `git archive`) and `build-g2/mg/b` (this tree with G2's hunks taken
out, snapshot 19:1x).

- **Files edited (mine for these fixes):** `src/mm6_set5w.c` (crush), `src/mm6_boss5w_pets.c` (rider box),
  `src/mm6_boss5w_scene.c` (final scene + the order hook), `src/mm6_wily5h.c/.h` (Wily 3).
  **Shared one-line edits, tagged [G2]:** `src/mm6_crossover.c` (the switch-share line: MM5 Wily 1's bricks get one id
  per cell; `mm5_cell_type`: on Wily 2 a water cell over a ladder top is air), `src/mm6_layer4.c` (include; on_probe
  calls `mm6_wily5h_probe` after `mm6_set5_probe`). **One new hook** (game.toml, [G2]): `mm6.b5w.order` at 3F:E200
  (crc 0x4DCF30DE), registered in mm6_boss5w_scene.c. No new C statics hold play state (the order hook reads the
  scene's en_stage_ram; `mm6_wily5h.c`'s state stays in its savestate record).
- **Routes:** rewritten `x-bigpets-fight`, `x-wily5-1-ceiling`; new `x-wily5-2-pipes`.

**1. Big Pets, a real kill.** `x-bigpets-fight` drops MM6_W5A_KILL and the hp hold: walk left, shoot the lower block
(2523), ride it, shoot the upper block (2599), jump onto it (2608), jump off and shoot the open eye. The boss's hp is
poked to 1 at 2690 only to keep the route short. Hit at 2742, then $AD, strobe 2869, victory 2997, the Wily map,
stage 73. Fixed on the way: the blocks' hit child hurt a rider on the frame he landed (MM6's nearest hitbox). Its
box top is now 4 px lower, bottom unchanged. MM5 never hurts a rider: |dy| = 28 there, which is the threshold.

**2. Wily 1 bricks, one 16x16 cell per hit.** Each brick cell has its own $0340 id (MM5's $0680 bit per cell, F:$D8A2 /
$D8C7). W5a used a 32-px band. Cost: **Wily 1 now converts to 256/256 32x32 blocks** (120 16x16), so k 72 has no room
left. `x-wily5-1-ceiling` breaks 8 single cells of page 18 (2757-2871), then is crushed under the press at 18:136
(2883, s = 16).

**3. Ceiling crush.** MM5 has **no crush routine**. The head probe's snap (F:$EEDD) pushes the player down. Once his y
passes the screen bottom ($0390 != 0), the off-screen test (F:$DFC3 -> $E01F) kills him as a pit ($0468 = $2C, sound
$1D). MM6's physics stay, so the result is modelled: MM5's head-probe points (1F:$C807[1] -> the $C837 record, x - 7
and x + 7, read at run time) are tested at y - 5. Measured in the MM5 port (player standing at y $C4, same ceiling
cycle): crushed at 18:18 and 18:104 (s = 48), not at 18:26, 17:131, 17:107 or 17:105. The rule gives the same six
answers; W5a's single centre probe missed 18:18. Not traced frame by frame inside MM5's push-out. A route through the
press room without being crushed was not found: the press column (18:112-175) crushes at s >= 16 while row 10 there
is unbroken.

**4. Wily 2 pipe room (pages 3-11).** `x-wily5-2-pipes` reloads at page 3, goes down the shaft, hops page by page over
the valve wheels and ledges of pages 4-11 (hp held), climbs page 11's ladder into room 3 (page 12) and steps off at
its top. It was made with a closed-loop hop search: savestates plus `[pos]`, `build-g2/qs/hop2.py` / `chain.sh`.
- **Break found and fixed:** MM6 lets the player off a ladder only into air. At page 12's ladder top (MM5 screen 12,
  row 12, type 4) the cell above is water. He stuck at y $C6, climbing and standing in turn, and fell back down the
  shaft when UP was let go. On Wily 2 (MM5 stage $0D) a water cell directly over a ladder top now converts to air;
  he gets off at y $B4. This is limited to Wily 2. A rule for all MM5 stages showed no other difference in the
  checked routes, but that was not proven for every stage.
- Nothing else broke on the way: valves, wheel mines ($9E, E5's), bubbles and the hard hats run.
- **Not routed:** page 12's block and its ladder up to room 4. A hard hat's shots kept knocking him off the jump.

**5. W4 final scene (mm6_boss5w_scene.c).**
- **Poses:** set through G1's `mm6_pose5` (1B:$8B64-$8EFF). $1C uses anim 7 in the air, 4 while walking, 1 at x $2C.
  $1D uses 4, then 1 at screen $0A x $80. $1E uses 7 (the jump). $1F uses $1F when the wait ends. $20 uses $C4
  (surprised) with the shake. $21 -> $22 uses 4, and $22 uses 4 / 7. The pose is turned off at the end.
- **Walk:** the player moves at MM5's walk speed $01.4C (1.30 px/f, F:$E8DE / $E904) with the pad empty, instead of
  MM6's walk.
- **Timeline** from the capsule's death K (3717 in `x-wilycapsule5-fight`):

  | State | Here | MM5 |
  |---|---|---|
  | $1D | K+376 | K+374 |
  | $1E | K+1290 | K+1287 |
  | $1F | K+1345 | K+1341 |
  | $20 | K+1640 | K+1638 |
  | $21 | K+2236 | K+2230 |
  | $22 | K+2325 | K+2319 |
  | $23 | K+2443 | K+2436 |

  These were 3-11 frames late before. $22 -> $23 now takes 118 frames (MM5: 117); it took 1.
- **Flicker:** the hook at 3F:E200 puts Wily ($BA) and Dr. Light ($B9) at the front of MM6's slot order $07D9 while
  the scene runs. The collapse's explosions now drop out past 8 sprites a line instead of them. Before, Wily lost
  sprites every other frame in the collapse (e.g. 5220-5226); now he is whole. 49 of 900 frames change, all for
  this reason.

**6. Random choices and palettes vs MM5 (frame logs).**
- **RNG:** MM5's RNG is the LFSR $E4-$E7, stepped once a frame. MM6 mirrors it at 0x0670 / 0x0683 / 0x067E / 0x067F
  and steps it at 3F:E41C, before the objects; MM5 steps it in its idle thread after them, which is equivalent.
- **Seeding:** MM5's end-of-frame values from two frames before the aligned frame.
- **Results:** Big Pets' five robot waves (targets [96,32] [128,32] [128,32] [96,160] [160,96]) are identical.
  Circring's six eye waits (29, 120, 120, 60, 90, 120) are identical and fall on the matching frames.
- **Palette RAM:** Big Pets, 0 differences in 510 frames. Circring, 19 differences in 630 frames, all in the 19
  frames before the boss's setup (the room palette before the freeze, which is S5's area) and none after.

**Wily 3 (H5's gaps).**
1. **Cannon $64 at pad 0.** In this tree `x-wily5-3-start` reaches pad 0 (02:D0, ~3100) and the hub. In the MM5 port
   (route below) the turret at 02:B0 survives that fire too. The player walks into it, is hurt (state 6, $B0 - 2),
   is knocked back, and walks on to the pad. MM6 does the same. Nothing changed.
2. **Orb fall.** It now follows MM5's E7B7 order:
   - move by yvel, which starts at $FF.00 = 1 px down (F:$EA1E);
   - then gravity (F:$E9B7: $40 a frame, capped at 7);
   - then probe at y + $C838[$C807[$23]] (= 8, read at run time) and snap by (y & 15).

   The boss's sub-y is kept (F:$F2C4 leaves $0360). Steps are +1.00, +1.40, +1.80, +1.C0, +2.00, as MM5's 3600-3608
   (MM5 lags a frame between some steps).
3. **Pad beam sound.** At a pad touch MM5 queues only $F1 (03:$A450, "stop all"); $35 comes after the refill
   (1B:$8A95). Now $F1 goes to MM5's driver at the touch. MM6's own teleport-out sound ($DC = $3A, 3E:DFC1) is dropped
   while our beam runs. Checked: $3A is seen and cleared at E27A for pads and for the orb.
4. **Exit capsule collision.** MM5's hub load (0B:$808F) copies 0B:$812C into its override list $06BF: 8 records of
   [screen, block, cell, metatile], count from 0B:$8090. Its probe (F:$C74E) then takes those cells' collision from
   $B100[metatile] of bank $0E.
   - **Result:** the capsule's top row (y 16-31, x 112-143) turns solid, the two rows below turn foreground ($6,
     passable) and the floor row stays solid. `mm6_wily5h_probe` (3E:DA11) answers the solid cells at mask $FF.
   - **Checked:** a jump inside the open capsule now stops at y $2A; with mask $FE it reaches $1A.
   - **Not modelled:** the foreground rows' "player drawn behind the BG".
5. **Sprite tiles $FD-$FF.** Checked by OAM dumps over `x-wily5-refights` (all eight refights, the hub, pad 9),
   `x-wily5-3-start`, `-enemies`, `x-wilypress-fight` and `x-wily5-exit`. The only other user is MM6's water bubble
   (tile $FF) in Star Man's arena (stage 28), while the orb uses $FD / $FE. As a guard, a tile id that MM6's pass
   already put in OAM that frame is now skipped.

**MM5 port recipe** (MegaMan5NESRecomp/build-r5, `--input R --frame-log FIFO`, fl.py reader; my helpers are in
build-g2/qa: m5run.sh, dump5.py, oamfd.py):
- Lines from frame 1: `HOLD 006E FF`, `HOLD 00BF 02`, `HOLD_MIN 00B0 9C`. START at 300 / 600 / 900 / 1200.
- Castle stage: `POKE/HOLD 006F` = $0F gives Wily 1. For another stage and screen, from about 2500:
  - `POKE 006C <stage>`, `POKE 0026 <stage>`;
  - `HOLD 00F9 <screen>`, `HOLD 0029 <room>`;
  - `POKE 0030 07`, `POKE 0468 10`, `POKE 0480 00` (a death; he respawns there);
  - `UNHOLD` both about 300 frames later.
- Wily 3 from its start: `HOLD 006F 3F` at 1210, the lines above at 2600 with stage $0E, screen 0, room 0. The stage
  starts about 3100.
- For RNG alignment, seed MM6's mirrors with MM5's end-of-frame $E4-$E7 from two frames before the frame you align.

**QA env:** MM6_B5W_TRACE=1 (`[scene]` states), MM6_WILY5H_TRACE=1, MM6_MUSIC_DEBUG=1 (MM5 $F1 / $35), MM6_POS_LOG=1.

**Regression:**
- **Stock:** stock_regress.sh vs HEAD: 168/168 identical.
- **crossover_regress.py vs the tree without G2 (`build-g2/mg/b`):** 241/245 identical, then the MM5 subset rerun
  after the last two edits. Every difference is explained:
  - `x-bigpets-fight` (2750): the rider box (1).
  - `x-wily5-1-start` (4750): bricks per cell / the crush rule (2, 3).
  - `x-wily5-refights` (3750): the orb's fall (W3 2).
  - `x-wilycapsule5-fight` (4250): the scene's walk speed and poses (5).
  - `x-wily5-2-pipes` (5750): the ladder-top rule (4).
  - `x-dark5-4-start` / `x-darkman4-crusher` / `x-darkman4-handoff`: G1's `mm6_set5_crusher.c` edit at 19:31, after
    the reference snapshot. Not G2's: they stay different with my rule limited to Wily 2.

  `x-wily5-1-ceiling` shows no difference at its 250-frame samples: the bricks break and the crush happens between
  2750 and 3000. The full crossover run vs HEAD was not repeated, since HEAD has no MM5 castle stages.
- The long-hex-array grep of my files is empty.

**Gaps:** the 32x32 budget of Wily 1 (256/256); the crush is modelled, not traced; page 12 of Wily 2 onward not routed;
the capsule's foreground rows; the Circring room palette before the freeze (S5); no listening check of the sounds.

## Done (2026-12-17, G3): themed weapons vs the MM5 castle bosses, MM5 castle music by ear

Uncommitted; built in `build-g3`. No new hooks. Files: `src/mm6_wpn1_ice.c` (one [G3] line), `src/mm6_weak.c`
(Press row), `src/mm6_boss5w.c` (b5w_boss_music, one line), `src/mm6_music.c/.h` (new `mm6_music_mm5_track`;
the Wily 3 refight track rule), `tools/crossover/bosses/WEAKNESS_CHART.md` (MM5 Endgame notes).

**Weapons, played in each room** (`MM6_WPN_BEATEN=FFFFFFFFFFFF MM6_WPN_FULL=1 MM6_WPN_EQUIP=k`, `MM6_B5W_TRACE=1`;
expected = chart, measured = the `[b5w] ... dmg` lines). All damage is as the chart says, after the Ice fix.
| Boss | Weapon: expected / measured (hits in one run) | Reach |
|---|---|---|
| Dark Man 1 | Ice 2/2 (13), Bubble 2/2 (13), Gemini 2/2 (9), Rain 2/2 (9), Water 3/3 (10), Blizzard 2/2 (13), Beat 3/3 (7), Buster 1/1, Bomb 1/1, Knight 1/1, Flame 1/1 | all from the floor |
| Dark Man 2 | Metal 2/2 (13), Magnet 2/2 (6), Dive 2/2 (14), Beat 3/3 (8), Tomahawk 2/2 (5), Crystal/Napalm/Arrow 2/2; Buster and Rush Coil 0 hits (bounce off the class-$6x pieces, as MM5) | Hyper Bomb: 1 hit (2) only from the left wall; its 146-frame fuse rarely meets him. Left as the pick, flagged |
| Dark Man 3 | Cutter, Air, Shadow, Ring, Wind, Gyro, Arrow 2/2; Beat 3/3; Buster 1/1 | all reach |
| Dark Man 4 | Crash, Hard, Dust, Knight, Stone, Star, Bomb 2/2; Beat 3/3; Buster and Rush Coil 1/1 (only while the pieces are away; 16 bounces logged) | Hard Knuckle hits (7) only when he is not hit during its wind-up; Bomb standing |
| Big Pets | Thunder, Metal, Pharaoh, Gemini, Centaur 3/3; Crystal 4/4; Buster 1/1 | Thunder / Metal (UP+RIGHT) / Pharaoh (UP) from the floor; Gemini and Crystal only from the upper-block jump; Centaur while the eye is open (box $71 deflects below the eye) |
| Circring Q9 | Cutter, Air, Magnet, Ring, Tomahawk 3/3; Gyro 4/4; Buster 1/1 | Ring in the dive / when the eye dips; Gyro jump+UP |
| Wily Press | Thunder, Metal, Pharaoh, Tomahawk, **Magnet** 3/3; Star 4/4; Buster 1/1 | **Hard Knuckle 0 hits in ~250 timed tries** (wind-up + slow start always meet the deflecting underside, slot $15 class $66) |
| Wily Machine 5 | Cutter, Metal, Needle, Dive, Yamato 3/3; Arrow 4/4; Buster 1/1 | Needle and Yamato only jumping |
| Wily Capsule | Thunder, Metal, Magnet, Dive, Beat, Centaur 2/2; Buster 1/1 | jumping; Centaur while visible |

**Swap:** Wily Press MM3 pick Hard Knuckle -> **Magnet Missile** (mm6_weak.c k_mm5x[6], chart). Other MM3 weapons
that reach it: Shadow, Needle, Spark, Snake.

**Fixes:**
- [G3] `mm6_wpn1_ice.c` boss(): Ice Slasher froze the MM5 castle bosses and did 0; now `b5w_shot_dmg` rates it (DM1 2).
- [G3] Castle boss music: `b5w_boss_music` wrote MM6's one-byte `$DC` (SOUND $0C), which the player's landing sound
  overwrote the same frame on Dark Man 4: the fight was silent. Now `mm6_music_mm5_track($0A)` starts MM5's driver
  directly. Checked by log on DM1-4, Big Pets, Circring, Press, WM5 (`[music] ... MM5 track 0A (direct)`).
  **Same risk in the MM4 / MM3 castles** (`b4w_boss_music` uses SOUND too): not touched.
- [G3] Wily 3 refights: the arena played the Robot Master's own stage track for 24 frames before $0A. MM5 (port,
  Star Man's pad, RAM per frame): $F1 at the pad, then the arena load requests F:$D4D2[$26 = $0E] = **$09** (Wily
  3's track) 27 frames later, $0A 46 frames after. mm6_music.c now maps the stage-music request during a refight
  (`mm6_wily5h_refight() >= 0`) to Wily 3's track. After: $09 then $0A, chroma 0.993 / 0.926 against MM5.

**Audio by ear** (`--wav-out`, numpy chroma in `build-g3/venv`; controls with different tunes score 0.79-0.83):
DM map 0.994; DM stage $08 0.954; W stage $09 0.969; boss $0A 0.971 (DM1), 0.960 (Pets), 0.983 (Circring), 0.924
(Press); DM4 whistles $2F / $30 0.999 with MM5's order; DM4 bar fill 0.961 (MM6's tick $31 for MM5's $26: kept);
reveal saucer 0.953, Wily map 0.991 (the reveal text is silent in both: MM5 requests no music there); Capsule $16
0.953, escape/collapse $4A 0.998 / 0.988 / 0.972, Dr. Light's cage $15 0.996, final scene 0.988; ending desert
0.986, ending music $0C 0.994. Pad beam $35 is MM5's teleport-out id (1B:$8831 / $8A95); not compared by audio.

**QA tools** (`build-g3/qa`): `wpn.py` / `all.py boss ["weapons"] [pattern]` (per-boss weapon runs), `scan.py`
(timed shots), `defl.py` / `pos.py` (frame-log bounces), `a/m5.sh` / `a/m6.sh` (WAV runs), `a/chroma.py`,
`a/lag.py`, `a/rms.py`; MM5 port routes `a/rpad3.txt` (Wily 3 hub, Star Man's pad), `a/rcap2.txt` (W4 machine
room; $0308 poked to $A9 / $C0 for the capsule and the final scene), `a/rdm4.txt`, `a/rrev.txt`, `a/rend.txt`.

**Regression:** stock_regress.sh vs HEAD 91c6134 (`git archive`, built in build-g3/ref): 168/168 identical.
crossover_regress.py vs this tree with my hunks reverted (build-g3/mg, G4's later mm6_enemies.c edit synced in), run
in batches of 12 stages for disk: 246/246 routes identical (my changes are sound-only, plus Ice on the MM5 castle
bosses and the Press menu pick, which no route uses). The full run vs HEAD was stopped: it filled the disk (about
8 MB a route until it finishes) and HEAD has no MM5 castle. Both reference builds are deleted.

**Gaps:** DM2 Hyper Bomb is awkward (kept as the pick: user's call); the pad beam $35 is checked by id, not by
audio; the MM4 / MM3 castle boss music still goes through `$DC` (same overwrite risk); Ice Slasher against the
MM4 / MM3 castle bosses not checked.

## Done (2026-12-17, G4): Dark Man castle walks

**Routes** (tools/crossover/qa/routes; all hp held with `HOLD 03E5`, enemies on, no MM6_WILY5_PAGE unless said;
weapons env `MM6_WPN_BEATEN=FF000100` + `--weapon-cycle on`: the weapon cycle from M.BUSTER is L: S.ARROW, R.JET,
R.COIL; R: N.CANNON):
- `x-dark5-1-walk` (11540 frames): DM1 start to Dark Man 1's room (page 22, ~11380). Done.
- `x-dark5-4-walk` (3840): DM4 start, the crusher solved for real (all 29 records of 1D:$B9BE broken in order,
  never crushed, `MM6_B5W_TRACE=1`), hand-off ~3295, page 2 to the boss room (page 3, ~3770). Done.
- `x-dark5-2-walk` (11140): DM2 start to Dark Man 2's room (page 23, ~11040). Done (2026-12-18).
- `x-dark5-3-walk` (13410): DM3 start to Dark Man 3's room (page 29, ~13180), buster back at 13396. Done
  (2026-12-18). The `-part` routes and `x-dark5-3-mines` (its page 17-19 evidence) are replaced by these two.

**Fix, src/mm6_enemies.c (2 one-line [G4] edits):** MM5's 8-frame hit stun (O_FLAGS bits 2-3, set by take_hits)
was counted down only for k 24-31, so in the castles (k 68-75, `mm6x_is_mm5x`) the first hit left every enemy
unhurtable for good: found on DM2 page 1, whose corridor cannon ($2B, 1 hp, flags $4C) could not be shot, which
blocks the only way on (the ladder at 0x128). The countdown (and Gravity Hold's fall-up) now runs for the castles
too.

**Blockers:**
- DM1 page 18: crossed. Not an MM5 difference; it is timing: stand on the ladder top, then jump onto G (58,98) and
  E (78,68). The path is sub-pixel sensitive (one `RIGHT 1` tap before the wait).
- DM1, the same as the MM5 port: page 6's top-left ladder is out of jump reach (the MM5 port grabs at y $50, not
  $58; floor peak ~$74), so Rush Coil is needed. Page 9's 128 px spike pit needs Rush Jet. Page 13 exits by its
  left shaft. Page 19's pipe wall is slid under (24 px gap).
- DM2, the same as the MM5 port: page 2's step (top $80) is above a jump. In the MM5 port, from the same spot
  ($0330 = $78, y $C4), the peak is $8F and the player is stuck at x $78. So Rush Coil is needed (~3400-3700).
- DM2 pages 13-23 (2026-12-18): **no blocker**. The earlier "dead end" was wrong: the centre shaft at 0xDB0 is
  the way (the layout, `MM6X_LAYOUT=1`: 13 falls to 14, 14-17 scroll right). Page 15's step at 0xFB8 is a plain
  jump into pages 16-17. Page 17's ladder at 0x11D8 is grabbed from a jump, page 18's left ladder (0x1228) leads
  to page 19, page 20's ladders at 0x1468 / 0x14E8 (a tiger, $FE, sits at the top) lead to page 21's door.
- DM3: page 3's gunship ($21, 4 hp, re-spawns with its hp kept) knocks the player off the ladder at 0x3A8. It is
  shot down first. Page 6 is the drop lifts ($2E), as in MM5: the one at 0x6A0 carries left, the one at 0x660
  carries right under the ladder at 0x6B0. The grab needs y <= ~$24. Page 7 was done by Rush Jet; it was not
  checked whether its lifts alone do it. Page 12 to 13 is the ladder at 0xCC8.
- DM3 page 13 (2026-12-18): the ledge (0xD59,94) is below the pillar under the ladder at 0xD28 (peak of a jump
  ~$60, the pillar top ~$44). The MM5 port has the same geometry, so Rush Coil is used (summoned facing right,
  landing ~0xD27,44, then UP). Not a conversion difference.
- DM3 pages 14-17: the first snake and page 17's mine row, as H5's snake route. No fix needed.
- DM3 page 19 (and page 23): a pink robot mini-boss ($DC, 13 hp) stands on the floor. On page 19, shoot it, then
  drop through the floor's left gap into page 20 (layout: 18 falls to 19, 19 falls to 20). That gap was the
  missing way on. Page 22's ladder at 0x16D8 needs the two $F8 above it shot first. Page 23's left ladder
  (0x1728) goes up to page 24.
- DM3 pages 24-27 (space): the second snake ($4A body, solid, static blocks; the head moves ~1 px/f and the tail
  eats the path) is the floor. A helicopter ($12) dives on page 24's block edge at ~11932. It is shot from a
  jump at ~11880, then the player jumps onto the snake's tail (~0x196B) and keeps up with the head
  (search.py `--pit C8`).
  - Rush Jet alone does not reach page 27's door: its energy (partly used on page 7) runs out at ~0x1B79.
  - The snake dives at 0x1B68; jump off it to the door ledge.
  - Not a conversion difference.

**QA tools** (build-g4/qa):
- `st.py`: session stepping (`new / s / u / cut / rep / splice / route / shot`). `splice` re-plays another route's
  input span shifted.
- `search.py`: beam search over 16-frame macros.
  - Waypoints are hex `x,y,tolx,toly`.
  - Options: `--crusher` (D5b trace), `--hits` (score enemy hits / kills), `--pit`.
  - Death: a position jump, 6 still frames in pose 07, or $0095 >= $80. $0095 is $1E-ish while only hit, so do not
    test it for non-zero.
- Also `regen.sh`, `mkroute.py`, `verify.py`, `tryw.py`, `mk5.zsh` (G1's MM5 recipe).
- A savestate is refused by any other build ("save state of another program"). After a rebuild, sessions are
  re-played from their routes (`regen.sh`).

**Regression:** reference = this tree with the two [G4] lines reverted, built in build-g4. Results:
- stock_regress.sh: 168/168 identical.
- crossover_regress.py: 247/255 identical.
  - The 4 new G4 routes differ by design (they depend on the fix).
  - x-dark5-2-enemies (5500), x-wily5-1-enemies (3250), x-wily5-1-ceiling (3500) and x-wily5-3-enemies (3000) all
    differ because enemies that were stuck unhurtable now die (e.g. Wily 5-3's cannon is gone at 3000). The runs
    then diverge (other spawns, the player's path).
  - x-dark5-4-walk is identical.
- Rerun 2026-12-18 (same reference recipe, current tree incl. G3 / G5): stock 168/168 identical; crossover 246/254
  identical. Differ: x-dark5-1/2/3-walk (by design), x-wily5-1-walk (G5's, 11250: depends on the fix, as G5
  says), and the same four enemies routes as above. x-dark5-4-walk identical.

**Gaps:**
- The routes rely on MM3's Rush Jet (Needle Man in the env). MM5's own Rush Jet is not in the crossover; DM1 page
  9 and DM3 page 7 need a jet.
- Nothing was denied.

## Done (2026-12-17, G5): MM5 castle walks, Wily 1-4 start -> boss room by real walking

All four MM5 castle stages (k 72-75) are walked from the stage start to the boss room: enemies on, no page jumps,
hp / lives held by cheat only. **No source edits, no hooks, no game.toml change.** Every blocker was passable
with MM5's own moves (MM5's port compared where it mattered). Wily 1 depends on G4's castle hit-stun fix
(mm6_enemies.c [G4]): without it the page-20 enemies can't be killed and the press room can't be crossed.

**Routes** (tools/crossover/qa/routes/; each has a `[G5]` header describing the walk):
- `x-wily5-1-walk.route` (18623 frames; `--weapon-cycle on`; env `MM6_WPN_BEATEN=FF000100 MM6_W5A_TRACE=1`, the
  weapons as in G4's walks): start -> Big Pets' room (page 27, ~18250).
  - Pages 1-4: fall through the spike shafts, steering in the air.
  - Pages 7 / 11: jump-shots clear the shooters, then the ladder.
  - Page 12: the top ladder is out of jump reach (also in MM5's port), so Rush Coil.
  - Pages 14-16: the gap with the small blocks: Rush Jet, then down to page 17.
  - Pages 18-22 (descending ceiling): long stand-and-fire legs break each press column's bricks ("brick ... broken"
    in the trace) and kill the shielded spring enemies. Then chains of up to 5 slides pass under the columns while
    the ceiling is up. No "crushed" line on the route. Standing still under a column gets you crushed, the same as
    MM5 (MM5's port died under the press too, walking right without breaking bricks).
  - Pages 23-24: ladders up, spike pits jumped. Pages 25-27: walk right.
- `x-wily5-2-walk.route` (11789 frames; `--weapon-cycle on`; env `MM6_WPN_BEATEN=FF000100`): start -> Circring Q9's
  room (page 24, ~10806).
  - Page 12 (G2's unrouted block and ladder): a jump-shot onto the left block, then UP. **No code change needed.**
  - Page 16: a left / down / right detour.
  - Page 21: the ladder is out of jump reach (also in MM5's port) and a Power Muscler sits at its foot. Rush Jet
    up to the ladder (X1:L x2), then back to the buster.
- `x-wily5-3-walk.route` (14702 frames; env `MM6_WILY5_REFIGHT_HP=1 MM6_WILY5H_TRACE=1`): start -> the cannon (you
  take a hit and pass, as G2 found) -> pad 0 (~2830) -> hub -> the 8 refights, by pad 1, 3, 2, 4, 5, 6, 8, 7 ->
  exit pad (~14230) -> Wily Press's room (page 4, ~14260).
  - The lower hub pads are reached by dropping off the ladders.
  - G3's refight music ($09 then $0A) plays along it.
- `x-wily5-4-walk.route` (4910 frames; no env): start -> Wily Machine 5's room (page 7, ~4070).
  - Page 1's "lip" (checked 2026-12-18): no jump is needed. The floor ends at the cell edge $1D0 and walking right
    drops him at x $1DA (MM5: $1D8). Cells are 16 px, so the converter can't cause it: it is MM6's own player
    collision, the same on every stage. Nothing to fix.

**Findings for others:**
- W2 page 21 (E5's area): the Power Muscler is culled ("removed" in `MM6_ENEMY_TRACE`) when it jumps high off
  screen, then respawned, so it keeps landing on the ladder foot. MM5's own culling (DFC3) may differ. Not checked
  further.
- `--weapon-cycle on` savestates don't load in runs without it ("mod state 'mm6.controls' is incompatible").
- Two inputs on the same frame: the last line wins. A searcher that sorts by (frame, text) puts "-" before "RIGHT"
  and replays a different route than the one it searched. My first W1 export hit this. Keep the order as applied.

**QA tools** (build-g5/qa, outside the repo):
- `w.py`: route runner and candidate search on a savestate. Rejects pit / spike deaths and any line matching
  `$G5_BAD`.
- `g.py`: sessions with init / try / take / raw / undo / auto2 / verify / export.
- `fight.py` / `refight.py`: W3 hub pads and fights.
- `film.py`: screenshot grid.
- `w1t.py`: W1 brick / crush trace.
- `vr.py BIN ROUTE`: whole-route check (end position, pages by frame, frozen-in-air frames, crush and lost-life
  lines).
- `m5/m5.sh` + `m5/pos5.py`: MM5 port runs and positions, using the brief's recipe.

The savestates are deleted (about 240 MB): to extend a route, `g.py init` again from its export.

**Verification** (tree of 2026-12-18 00:20, with G3's and G4's work):
- `vr.py` on all four routes: each ends in its boss room, with no "crushed" line and no lost life. W1 / W2 / W4
  show no pit, spike or stuck-in-air death. W3's frozen-in-air frames are in the refight arenas (boss intros, orb
  pickups), and its trace shows no lost life.
- `g.py verify` (full replay vs every leg's savestate run): all legs match.
- stock_regress.sh: 168/168 identical (this tree vs my build of 2026-12-17 20:26).
- crossover_regress.py --only on the MM5 castle stages (wily5*, bigpets, circringq9, wilypress, wilymachine5), same
  two builds: 21/24 identical. x-wily5-1-ceiling, x-wily5-1-enemies and x-wily5-3-enemies differ from 3000-3500 on
  because of G4's mm6_enemies.c hit-stun fix (enemies now die; e.g. W3's cannon is gone). Not G5.
- The new W1 walk, run twice on the current build: 4/4 identical (deterministic).
- No HEAD reference was built: G5 changed no source, only the four routes.

**Gaps:**
- The W4 page-1 lip: not a gap (see the W4 walk above).
- W2's Power Muscler culling, not compared with MM5.
- The W1 walk needs G4's fix: on a build without it, it stops on page 20.

## Done (2026-12-14): water bubble / splash tiles, weapon-get body colours
- **Water effects** (`src/mm6_water.c`, hooks `mm6.water.pass` 3F:E1E1, `.obj` E2A9, `.done` E27A, `.full` E283):
  MM6's air bubble ($40) and splash ($72) draw tiles $B0-$BF from sprite bank $20, which only MM6's own water
  stages load (gfx set 8 = PRG bank 4 $8B00..). On crossover stages those tiles are enemy CHR, so they showed
  enemy pieces. Now each frame their OAM entries (noted per object at E2A9) get free tile ids in $A0-$FF (unused
  by other sprites this frame and the 2 before) loaded with MM6's tiles; ids go back after 3 frames unless a room
  upload rewrote them. Savestate record `mm6.water`. Checked: Bubble Man rings (page 12), splash (page 16,
  route = x-bubble-start's prefix + checkpoint 16 + RIGHT+A every 60 frames) matches stock Centaur Man's.
- **Weapon-get screen** (`src/mm6_weapons.c` apply_get_palette): after the flash the big Mega Man is BG tiles in
  BG palette 1, set by `$F7 + $0699` (sets $F8-$FF = 0F light dark darker). The crossover runs the screen with
  $0699 = 0 (set $F7 writes only sprite palette 3), so the body was black and only the face sprites showed. Now
  A = $F7 with W_GET set writes 0F + the crossover weapon's colours (dark - $10 as the darker). Checked on Bubble
  Lead; stock Blizzard Man's screen reached with `--mm2-checkpoint 2440:24` (no `--mm2-stage`) for comparison.
  All 49 weapons' resulting colours listed and non-black; screens played for Rolling Cutter (MM1; boss hp poked
  via `POKE 03E5+slot 01` on all slots, then the next hit kills), Bubble Lead, Needle Cannon, Flash Stopper, Gravity Hold.
  Crossover regression vs the old build: 196/207 identical, the 11 others are the water stages (Bubble, Dive, Star,
  Doc Bubble/Gemini, MM3 Wily 1, MM4 refights) where only the bubble / splash sprites changed; stock 168/168.

## Fixed (2026-12-13): widescreen jerk
- In widescreen the picture jumped sideways every few frames while scrolling (all stages; worst on crossover
  stages). Two causes in `src/mm6_world.c`: (1) drawing gave up whenever `$60` (MM6's pending column upload,
  set after every 8 px of scroll) was set, so those frames fell back to the centred 4:3 picture; drawing now
  ignores it (`mm6_world_geometry`, used by the wide spawn/cull hooks, still checks it). (2) stage data was read
  from the host's stock ROM copy, so crossover stages got slot 0's stock room bounds and no margin terrain; it now
  reads through new engine call `cyc_mod_prg_bank_read` (nesrecomp `cyc_mod.c/.h`: alias banks, read redirects,
  overrides). Checked: per-frame shift of presented 16:9 frames on Wood/Heat/Air/Flame; stock 168/168 identical.

## Done (2026-12-13, HUB): the boss rematch room
- **What**: crossover stage 67 (`MM6X_HUB`, banks 700-703), a four-floor, two-page-wide hall of 47 capsules
  (46 Robot Masters of all six games in a fixed shuffle, plus an exit), each in its own cubicle; reached from
  a 7th select page, BOSS REMATCH (between MM5 and MM6 in the page cycle). Design, decisions and QA:
  `tools/crossover/hub/BOSSROOM_DESIGN.md`.
- **Code**: `src/mm6_hub.c/.h` (layout from MM6's Wily 3 art, capsules, flow, record `mm6.hub`); converter
  `convert_hub` + hub branches (`mm6_crossover.c`: tsa bank, CHR window, list block, slot bytes, corridor page
  `s_corr`, `mm6_crossover_switch_id`); flow through `mm6_exit.c`'s CD84 / CDC3 hooks; `mm6_bosses.c` F523
  answers "not beaten" in a rematch; `mm6_select.c` page 7; `mm6_save.c` version 15 (bytes 33-39).
- **New hook**: `mm6.hub.boss-show` (3C:80C5). **Tested headless**: select page 7 -> hall; capsule -> Snake Man
  at page 24 -> fight -> win -> back, capsule dark; death -> back; all 8 MM6 stages load at their boss corridor;
  floor shafts up and down; the exit with all won -> select page 7.

## Done (2026-12-13, B1b): the Copy Robot (Wily 2) and the weapons' hostile owner
- **Files:**
  - New: `src/mm6_boss1w_copy.c` (the copy, its intro, buster pellet, proxy). `src/mm6_wpnfoe1.c/.h` is MM1's own Copy
    Robot mimics. `src/mm6_wpnfoe6.c/.h` holds C ports of MM6's native weapons, used only by a foe.
  - Hooks, one line each: `mm6_boss1w.h` (`b1w_copy_ai`, `b1w_copy_anims`), `mm6_boss1w.c` (lookup + anims), `CMakeLists.txt`
    (3 files).
  - `mm6_enemies1x.c` [B1b]: the copy kind also decodes MM1 types $33-$37, and its anim id list grows 16 -> 40.
  - Shared weapon code, all tagged `[B1b]`: `mm6_weapons.c/.h` and `mm6_weapons_ai.h`. Small guards in `mm6_wpn_heat.c`,
    `_crash.c`, `mm6_wpn3_magnet.c`, `_hard.c`, `_spark.c`, `mm6_wpn4_dive.c`, `_rain.c`, `mm6_wpn5_gravity.c`, `_beat.c`,
    `mm6_wpn1_ice.c` and `_thunder.c`.
  - No new hooks.
- **Hostile owner (the weapon framework, `mm6_weapons.h` "foe"):**
  - API: `mm6_weapons_foe_set(owner, proxy, dmg)`, `_foe_can(k)`, `_foe_fire(k, pad_new, pad_held)`, `_foe_shots(k)`,
    `_foe_energy(k)`.
  - A foe shot is an ordinary weapon shot (slots 1-7, the weapon's own fire()/shot()/draw()/art) run in a "foe call":
    - wpn_player_pos/_right give the owner's slot, and wpn_buttons_* the owner's pad.
    - The weapon-wide RAM $06F2-$06FF is swapped with a private bank.
    - wpn_count/wpn_find see only that side's shots (`wpn_mine`).
    - wpn_use spends nothing, and wpn_set_frozen does nothing.
    - The only target is Mega Man, as "slot 0".
  - A foe shot never hits enemies. When its live shot byte touches Mega Man, it arms the owner's proxy for 2 frames.
    The proxy is an enemy slot on him with class $D0|dmg, so MM6's own contact check hurts him.
  - A foe shot goes when it leaves the screen, when its owner is gone, or when the player selects another weapon.
- **The player's shot limits stay exactly as before:**
  - In the player's fire() (`on_fire`), foe shots are hidden, so his checks and slot choice see what they saw without the
    foe. A player shot that takes a hidden slot replaces the foe shot.
  - Player-side `wpn_spawn` (e.g. split shots) also takes foe slots as free.
  - When the player has an MM6 native weapon selected, every foe shot in slots 1-7 is removed, so MM6's own fire code
    never sees one.
  - The MM6 and MM1 mimics and the buster pellet live in enemy slots.
  - Checked with a temporary trace over ~1500 player B presses with Air (2), Quick (5), Needle (9), MM4 24, MM5 33/40 while
    the copy fired the same weapon: no press failed while foe shots were out and he had none of his own.
- **RAM:**
  - Savestate record `mm6.wpnfoe` (20 bytes).
  - en_stage_ram bytes 0-11 on Wily 2.
  - Children keep their state in their own object RAM.
  - Copy body uses the B1 layout of `mm6_boss1_shots.h`.
- **The copy:**
  - Elec Man's engine with MM1's player anims, MM1 hp/iframes, contact 4, and death via `b1w_boss_death`.
  - Intro as `copy_robot_intro`, ending with MM1's SP3 palette patch (7:$F069 -> $037D-$037F).
  - The silhouettes ($79) and risers ($77) were checked against MM1 screenshots and match. The old "scrambled" note was
    wrong: only Mega Man's spot differs, because it depends on the route.
  - MM1's gate: the Cutter and the Bomb fire one at a time, by `mm6_wpnfoe1_live`. The copy fires only when the player has
    energy for the weapon, and never spends it.
  - A hit reacts on the next frame (MM1 tests hits after the AI). `$06A1` (MM1's slot-1 freeze timer) is only set by
    MM1's global pauses (refill / teleport `short_frozen`). Ice Slasher skips bosses, so it never changes the fight;
    MM6's own pauses stop the AI anyway. Not ported.
- **What the copy does per selected weapon:**
  - **Buster** ($0699 0): MM1's buster mimic.
  - **MM1 Cutter 43, Ice 45, Bomb 46, Fire 47, Thunder 48:** MM1's own mimics, in `mm6_wpnfoe1.c`: types $33/$34/$35 (+ ring
    $28)/$36+$37, and records 7-$0B + $0E/$0F.
  - **MM6 Yamato, Wind, Blizzard, Flame, Plant, Knight, Tomahawk, Beat** ($0699 1-7, 9): `mm6_wpnfoe6.c`, C ports of MM6's
    shot code with MM6's art and limits. Every table is read from the ROM.
  - **Centaur** (8): a flash plus one hit.
  - **Generic foe path:** MM2 1-5, 7, 8; MM3 9-12, 14-16; MM4 24-30; MM5 33-37, 39, 40, 42; and Super Arrow 41 (the arrow
    flies and sticks, as the player's).
  - **Special moves:** Time / Flash Stopper (6, 23) freeze Mega Man for 64 frames. Top Spin / Charge Kick (13, 38) make the
    copy dash at him.
  - **Walk and jump only:** Super Arm 44 (no blocks in this room), Magnet Beam 49, Rush 17-19, items 20-22, Wire 31,
    Balloon 32.
- **QA routes:**
  - `x-copyrobot-fight`: buster; the copy is killed and Wily 3 starts.
  - `x-copyrobot-weapons`: R cycles every owned weapon.
  - `x-copyrobot-mm6`: all nine MM6 weapons owned; R every 300 frames.
  - `MM6_B1W_TRACE=1` prints `[copy] selected / fire`.
- **MM1 comparison:**
  - Setup, MM1 recomp: Wily 2 via `POKE 31 07`, the pit checkpoint, the ladder down.
  - Setup, MM6: `x-copyrobot-fight`'s run, `POKE 0486 28` before the lock, `MM6_COPY_SUB=2080` (MM1's leftover
    subpixels), `MM6_COPY_LOG=1` for the `[copylog]` lines, Mega Man's x poked to MM1's every frame.
  - Frame mapping: MM1 frame 3878 = MM6 frame 4669. Lag frames are skipped on both sides.
  - Over 2000 logic frames, the copy's seq/x/y/anim/$43/$3F are identical with the buster and all five MM1 weapons
    (Cutter included now).
  - The mimics' positions are frame-exact (per `mm6_wpnfoe1.c`'s check). The only exception is the Bomb's 12 ring shots:
    1-2 px in some frames, from MM1's stale slot subpixels.
  - Counter-jump and hit reaction: player B presses and hits, Mega Man's x/y poked to MM1's, and MM1's rng fed through
    `MM6_B1W_RNG_AT` at each leap. The copy is identical for 696 frames, with 6 leaps (counter-jumps) and 4 hit reactions. It then
    differs only because MM6's buster hit the copy one frame later than MM1's did.
- **Regression (re-run after these changes, vs build-ref4):** 165/206 crossover routes identical, every weapon / MM2-MM5 stage route
  included; differing as before: MM2 castle/Wily routes corner-only (rows 0-4 x cols 0-7, C1's scene1.mask), x-scene1-* and
  x-wily1-flow (C1's scenes / the MM1 select), 15 MM1-Wily / copy routes ref4 cannot run. stock_regress vs build-head:
  168/168 identical.
- **Known gaps:**
  - MM6's knockback pushes Mega Man much farther than MM1's (this is MM6's rule).
  - MM1's every-other-frame contact parity is not reproduced for the mimics.
  - The mimics' shield ball uses the copy kind's palette.
  - About 60 frames after a weapon is selected, the weapon-name display covers its tiles (player's and copy's shots alike).

## Done (2026-12-13, B1a): MM1 castle-boss base, Yellow Devil (Wily 1), CWU-01P (Wily 3)

- **Base** `src/mm6_boss1w.c/.h` (API in the header; B1b / B1c use it): MM1 damage per weapon (`b1w_shot_dmg` /
  `b1w_enemy_dmg`: F:$FDEE + mode*8 rows / the type tables, the themed picks of `k_mm1x` in `src/mm6_weak.c`),
  hit windows on `$0640` (MM1 iframes C994; `b1w_pin_window`), MM1 sound $1B, castle boss music (MM1 track $0B),
  the slot-8 bar (`b1w_start_bar` / `b1w_fill_bar`: +1 on MM1's even frames, sound $18 every 8; returns 1 the
  frame AFTER it is full, as MM1's boss_hp_fill loop: **B1b / B1c note**), input lock, the Wily BG palette flash
  (stage palette block $8CD0 +$20, 8 frames; the boss file decides when it starts), BG rows (`b1w_bg_row` via
  S1's new `mm6x1_bg_color`), CHR upload / NT cells into CIRAM, MM1's aim (`b1w_aim`), MM1's death
  (`b1w_boss_death`: 32-frame hold, spawn_death_orbs 12 ticks: 3 orbs + the 12-way ring, sounds $12 $FF $12,
  then `mm6_wily1_boss_down` so S1's 32+255 hold lands on MM1's tally frame; `B1W_DF_PALETTE` = Wily 1's grey
  body from F:$CB00; `B1W_DF_NOORBS` = CWU: $F0 = 1 at once). Dispatch: `mm6_boss1w()` in mm6_enemies.c's MM1
  lookup (before S1's stub), `mm6_boss1w_frame()` from mm6_crossover.c (Wily 1 stages), `mm6_boss1x_anims`.
- **Yellow Devil** `src/mm6_boss1w_devil.c` (MM1 devil_handler 7:$E6F4, pieces 05:$BCF4, columns 05:$BD83): eye
  = S1's $86 moved to slot 8; pieces $38 and body columns $39 (added as $86 children in mm6_enemies1x.c), the
  body as a 38-bit mask in stage RAM 0-4 drawn into CIRAM at frame end (chunk records 7:$E989, wide cells
  7:$EA21); MM1 CHR bank 3 $B000 -> BG $1800 over 64 frames; one hit per eye opening (the pin); eye shot $2D
  aimed 7.00 (S1's common AI). **Checked against the MM1 recomp** (boss room reached with `POKE 26 03`,
  `HOLD 0460 27` 1805-2035, `POKE 31 06`, walk right + one jump): from the bar-full frame (MM1 2855 = MM6
  3852), 2144 frames: MM1's seq / $44 / $3F identical every frame, every flying piece's x / y identical every
  frame, and with `MM6_B1W_RNG_AT` set to MM1's rng before each roll the eye's spot / y / anim identical (249
  frames shown). **Kill and flash checked against MM1** (MM1: `POKE 06C1 01` / `0A` at 3400, `POKE 46 04` at 3477,
  a right tap + jump + B at the peak from x $5B: the same jump hits roll 4's eye at y $6C): a hit's BG flash shown
  hit+2 .. +8 in both (screenshots); death: eye anim frozen 32 frames then stepping, orbs at kill+32/36/40
  (one anim cycle each) and the 12-way ring at kill+44, every orb's x / y identical for 322 frames (1133 orb
  frames), eye hidden and the grey body (F:$CB00) shown on kill+45 in both, stage end kill+299 (MM1's tally).
- **CWU-01P** `src/mm6_boss1w_cwu.c` (cwu_handler 7:$EC4F): invisible controller $88 in slot 8; bubbles $3A
  (child of $88) one at a time: rolls 1 of 3 starts ($F50A/$F50D), clockwise turns, shot every 32 frames
  below $60 (type-0 simple shot, anim $7C, 2.00 aimed), kill: bar -4, bubble colour $F50F[k] ($037A), next
  bubble 126 frames later; bar 0 -> stage clear at once. **Checked against the MM1 recomp** (w3f reference):
  spawn on bar-full+63 as MM1, the first bubble's x / y / anim_ctrl identical for 182 frames (down, the turn,
  across, up, two shots fired), the reference ends where MM1's player leaves the room.
- **Picks played** (each once, scratch routes: jump + fire, MM6_WPN_EQUIP / $0699 hold): Devil: Thunder 4
  (MM1), Crash 3, Hard 3, Dust 3, Stone 3, Knight ($0699 = 6) 3. CWU bubbles: Super Arm 20 (MM1: lift a
  block of the room's stack, throw it), Metal / Needle / Ring / Gyro / Yamato ($0699 = 1) 10. No swaps.
- Other edits: `mm6_wpn1_ice.c` (no Ice Slasher freeze in MM1 castle fights: MM1 freezes only outside them),
  `mm6_crossover1.c` (`mm6x1_bg_color`), `mm6_enemies1x.c` (4 child kinds), `mm6_enemies.c`, `mm6_crossover.c`,
  CMakeLists, `mm6_weak.c/.h` (`k_mm1x`), WEAKNESS_CHART.md (MM1 Wily Castle). Hooks: none added.
- RAM: stage RAM 0-4 the Devil's body mask, 12 the flash timer, 13 the death clock; `$0640` the window;
  object fields (header comments). No C statics hold play state (only a frame-local "moved to slot 8" mark).
- QA: routes `x-yellowdevil1-played` (beaten in play: Thunder fired from jumps, the player walked to the open
  side before each opening; a hit on all 7 openings in a row, kill 8232, Wily 2; without the walks the pieces
  push him to the far wall and about half the openings miss), `x-yellowdevil1-fight` (Thunder equipped, a
  Thunder byte into the eye's inbox every 8 frames: 7 openings, the kill at 8236, death, Wily 2), `x-cwu01p-fight` (buster played from where the player lands,
  7 bubbles, Wily 4 at 6325). `MM6_B1W_TRACE=1` ([b1w] / [devil] / [cwu] events, per-frame [devil-e] [devil-p]
  [cwu-b] lines in MM1's fields for diffing against an MM1 frame log), `MM6_B1W_RNG_AT=frame:hex,...`
  (MM1's rng before a roll), `MM6_B1W_RNG` (rng at bar full). stock_regress vs build-head/b: 168/168.
- Base death fixes from that check: the first orb on kill+32 (was +33), the 3 stationary orbs live one anim
  cycle (MM1 flags $08), orbs drawn on their spawn frame, the Devil's body columns removed at the kill so
  MM6's 14 slots hold the whole ring.
- Gaps: MM1's rng itself is not reproduced across frames (its input is MM1's temp_0D), so rolls only match
  when seeded.

## Done (2026-12-13, B1c): MM1 Wily Machine (Wily 4) and the MM1 refights (Wily 2, Wily 4)
- Files: `src/mm6_boss1w_machine.c` (modes 9 / $0A): the controller is in slot 8 (the bar), and the parts and shots are children of type $89 in slots $10+, each with a role in O_PHASE.
  - Intro, timed against the MM1 recomp: entry wait 184, then the CHR upload (56+16 chunks), BG black, 12 strings, the treads, the 128-frame flash and the bar fill.
  - Phase 1: the drive bounces at x $6C/$EC, and the scroll lock holds the machine at screen $AC. Then the 32-frame hold and orbs.
  - The 106-frame phase change: refill, strings, debris, cockpit.
  - Phase 2: the carrier plus the orbiter pair. The orbit uses 05:$A4FA/$A502/$A50A, read at run time.
  - Death: the orbs and the 12-way ring, then the dark room (128 frames), then Wily ($4A) falls and kneels.
  - Begging: MM1's tally length, less S1's clear hold and the 25 frames from the clear to the ending, so C1's ending opens on MM1's frame. Then `mm6_wily1_boss_down`.
  - The body is the stage's BG canvas (`b2w_canvas_*` + `mm6x4_layer_frame`), moved by scroll.
  - `src/mm6_boss1w_refight.c`: MM1's refight rules (music, hp 28, no weapon get, the 32-frame hold plus 12-tick orbs; exported `b1w_orbs_at` / `b1w_orb_run`, which the machine uses too).
    - Wily 2: Cut Man ($1C) and Elec Man ($20); after the win, the hidden floor gap opens.
    - Wily 4: arenas $1D-$20. The warp item $43 appears at (page*256+8, $B0) 44 frames after the kill, and touching it at x $10 starts MM6's teleport. Its end ($F0 = 1) is turned into S1's `mm6_wily1_warp` to the next page.
    - Landing: MM1's walk-out timing (shown at T+138, next trigger at T+150).
- Never use fate 4 here: MM6's 31:9A24 boss death leads to the stage clear and the password screen. The refights and the machine use their own orbs.
- Shared edits, all marked [B1c]:
  - `mm6_enemies1x.c`:
    - The sprite key index is now uint16 (`s_spr_ki`). The old uint8 `.chr` slot truncated it on stages with more than 256 keys (W2 has 272, W4 424), which garbled Guts in Wily 4.
    - MAXOFF 640.
    - Refight kinds get anim $5F.
    - The machine's type-path sprites are $48/$4A.
  - `mm6_layer4.c`: the stage gate excludes Wily 1.
  - `mm6_boss1_kit.h`: K_* stage RAM moved to bytes 8-11.
  - `mm6_boss1_shots.h`: contact indexed by mode.
  - `mm6_boss1_guts.c`: F836 indexed by MM1 stage.
  - `mm6_enemies.c`: refight stage remap in `en_boss_hits`.
  - Also `mm6_boss1x_stub.c`, `mm6_boss1w.c/.h` (dispatch) and `CMakeLists.txt`.
  - No new hooks.
- Routes:
  - `x-wily1-refights`: Wily 2's two refights, the chain through Wily 3, Wily 4's four, warps and landings.
  - `x-wilymachine1-fight`: both phases (bar poked to 0, then a real buster kill), the death, the begging and the ending.
- QA env:
  - `MM6_WM1_TRACE=1`: every controller frame.
  - `MM6_WM1_KILL=N`: kill each phase after N frames.
- Themed picks, checked by single runs with MM6_WPN_EQUIP: Fire Storm 4 (MM1's own row), Atomic Fire, Spark Shock, Pharaoh Shot and Power Stone 3 in phase 1 and 1 in phase 2. Metal Blade, Magnet Missile, Dive Missile and Gyro Attack: 1 in phase 1, 2 in phase 2.
- MM6's own weapons are selected by holding $0699 plus their energy byte $0688+v = $1C (bit 7 set means not owned): Flame Blast ($0699 4) does 3 in phase 1; Knight Crusher ($0699 6) does 1 in phase 1 and 2 in phase 2.
- Intro offsets fixed: the treads move once in their spawn frame (pin at +102, as MM1), and the flash starts in the pin frame. The fill's end can still be off by one frame against MM1: the fill steps on even frames, and our parity comes from MM6's $F3, not MM1's frame counter.
- HP: O_HP = MM1 hp - 1. MM6's framework kills at hp < 0 where MM1 kills at 0, so the bar's full value 27 is MM1's 28 and takes the same number of hits.
- A W4 refight death (scratch route: die in Fire's arena) goes back to page 9, the first refight ("Wily 4: back to the first refight", S1's reload). Bomb Man triggers again, and both bars are full.
- Refight kills never reach MM6's stage clear or password screen: the boss is deleted (fate 2, never fate 4), `won()` sets no $F0, and the teleport's $F0 = 1 is turned into S1's warp. Runs show no clear except the route's poked W2 / W3 chains.

## Done (2026-12-13, H1): MM1 Wily set pieces (Wily 3's push, Wily 1's Foot Holder pair)

- **Wily 3 wall breaker $2F / teleport service $30** (`src/mm6_set1.c/.h`, called from `mm6_gimmick1.c`
  `ai_lift_on` / `ai_lift_off` on the Wily stages; stage 5's sound-only branch unchanged). MM1 05:$BA6E /
  05:$BAD0. Breaker (record on page 5 = screen $1D): sound $30 on its first tick; one attribute byte $AA per
  tick (clock 0-$1F, even page then odd page) written into MM6's single wrapping nametable where that column
  is shown (column k belongs to page cam+1 once fine x > 32k), a frame after the tick as MM1's NMI; at clock
  $0A four splashes (anim $7B, its own kind: `mm6_enemies1x.c` decodes anim $7B for $2F) 16 px/f, gone
  past the screen; from clock $10 +1.80 px/f added to the player each frame (`en_push_player`, walls
  tested); never culled (kept on the camera screen, hidden). Clocks wait while the player teleports in.
  Gone after the player's first move in the boss room. Service ($30, page 22): BG palette 5-7 <- 05:$BAF6;
  with the restart page set ($0684) it becomes a pusher at clock $20 (standing push 1.5 px/f), unless a
  breaker is still live (MM1 stores the push, so a second one adds nothing); else it goes.
  Verified vs MM1 recomp (state at screen $1C, walk right): first tick, splashes, first pushed move within
  1 frame (MM1 3588/3597/3604), x within 1 px over the first 30 frames, repaint front side by side; the
  checkpoint case pushes 1.5 px/f from 16:80 into the boss room.
- **Wily 1 Foot Holder pair** (`mm6_set1_foot_pair`, called from B1c's `mm6_boss1w_refight.c` trigger and
  S1's `mm6_boss1x_stub.c`, whichever owns $3B): B5 6708 trigger_barriers: one $13 at the record (x $E4)
  facing right, one at x $4C facing left, velocity row $CC, clocks 0 (both turn and fire on the first tick).
- **>96 sprite tiles**: the three rooms (W2 room 3, W4 rooms 4-5) were over only because `close_children`
  added $3B's Foot Holder children ($13 + $2D, 16 tiles) to refight rooms; `$3B -> $13` now applies on
  Wily 1 only. No room is over 96 now (log line gone).
- Checked, no change needed: Wily 1 flame columns (page 6, three animate, generic `ai_pillar` + key list)
  and Guts blocks (page 5, Super Arm lifts / throws / breaks them).
- Hooks: none added (savestate record `mm6.set1` only). RAM: object fields; the arrival flag in `mm6.set1`.
- Routes: `x-wily1-push` (W3 page 4 walk + push into the boss room, then page 22 checkpoint push into it),
  `x-wily1-1-setpieces` (Foot Holder pair).
- **Boss-room arrival** (W3): MM6 deletes every object as the scroll into $2F starts, so the pusher's last
  frame is played from a flag (savestate record `mm6.set1`, 2 bytes, versioned; registered in
  `mm6_crossover.c`): set while a pusher pushes, cleared on a death / beam-in or when no pusher is left before
  the last screen; in the boss room, once MM6's scroll has stopped moving him (its boss-intro hold $0441 = $39,
  or one frame), x = $18.70 + 1.80 = $19.F0 as MM1. Walk-in (from $1D) and checkpoint cases both land at
  17:19.F0 (MM1 2F:19.F0); the $30 leaves when a breaker is live (no double push). The arrival timing is
  MM6's scroll (~66 frames vs MM1's ~34). The rest of the walk-in drifts from MM1, from MM6's player rules
  (kept by the crossover), not the push or the Pepe AI: MM6's walk is 1.30 px/f (MM1 1.375), and the Pepe
  ($07) hits every pass (~90 frames) where MM1 hits every other pass (~165). Traced in both: the Pepe flies
  the same (row $40, 1.125 px/f left in the world, back at camera + $F8 at once), one pass ~90-105 frames;
  MM1's invulnerability after a hit ($55 from $6F, ~111 frames) outlasts the next pass, MM6's does not.
- **Behind-BG zones** (`mm6_set1_sprites`, called at the end of MM6's object pass from `mm6_crossover4.c`
  `on_split` for MM1 stages): MM1 fixed_render zone_priority_override: Wily 2 screens $1B/$1C/$1F/$20 at
  y >= $B9 (the refight rooms' floor gaps: he sinks behind the floor) and Fire Man screens 8-9, y $4C-$68.
  Each object-pass sprite goes with the nearest drawn object (slot 0-$16) within 32 px; MM1 decides per
  entity, so a sprite of one object near another can be misassigned.
  Fire Man (verified against the MM1 recomp, both restarted at the screen-8 checkpoint, standing, frame
  logs with OAM): the Changkey fireballs crossing y $4C-$68 are drawn behind the BG in both (MM1 476 of 494
  nearby sprite entries behind, MM6 888 of 936); the rest are the band's edge frames (y $68 in both, y $4C
  in MM6 only: one frame between position and sprite). The flame pillars are behind in both by their own
  sprite attributes, not this rule.
- **$45 full refill** (MM1 $C8B0, called "Yashichi" here): HP and every owned weapon (MM6's nine and the
  crossover's) to full, sound $1A (`mm6_set1_full_refill`, from `mm6_boss1x_stub.c`).
- `mm6_enemies.c` `en_offscreen`: game-1 $2F / $30 are not culled (MM1 never culls them).

## Done (2026-12-13, C1): MM1's endgame cutscenes (WILY1_DESIGN.md work item 2)
- Files: `src/mm6_scene1.c` (MM1 machine model: RAM copy, PPU model with vertical mirroring + CHR RAM, NMI
  D4A8 incl. nt-buffer strips / attribute RMW / palette tick / VRAM buffer / shake / sound queue drained
  last-first; draw_entity D16E, draw_sprite_record B776, hide_sprites; scripts: select_start_pressed for
  stage 6 (drop-in, landing, pose + the saucer CHR stream, DR.WILY letter rows, name spell, hold) and
  wily_map_scene (saucer pick-up), select_exit; host on_map/on_wait/on_select; the select centre),
  `src/mm6_scene1_int.h`, `src/mm6_ending1.c` (stage $0B load: CHR list 05:$8D20, palette 05:$8CD0, aux
  05:$8E9F, draw_full_screen; ending_main $AB00 with run_frame_for_bank6 = move_left / wall probe /
  camera_update / scroll_draw_left / redraw_metatile / override_search / render_entities, teleport_descent,
  the cast list $AE4B, chr_stream_tile, text $AEBB, card $B0AB, START wait). `src/mm6_scene1.h` is S1's.
  Every asset is read from the MM1 ROM at run time (addresses in the sources).
- Shared edits: `mm6_scene2.c` (on_map/on_wait/active/enable ask scene1 after scene4), `mm6_ending2.c`
  (on_select), `mm6_crossover.c` (scene1 frame + enable with `mm6_crossover_has_mm1`), `mm6_music.c/.h`
  (`mm6_music_mm1_scene`: MM1 driver, like the MM4 one), CMakeLists.txt. S1's `mm6_wily1.c` / `mm6_select.c`
  call begin / centre_draw / centre_sprites.
- Hook added (1 of the MM1 budget): `mm6.scene1.mask` at 3E:C081 (game.toml), in MM6's NMI right after its
  PPUMASK store ($FD & $F9 clips the left 8 px). While a crossover scene runs (MM1's; `mm6_scene2_active`:
  MM2's castle intro / Wily map, MM2's ending, MM3's, MM4's) it writes PPUMASK = $FD (the mask the scene set;
  0 for MM1's screen-off frame after select_exit), so it holds from line 0 instead of ~5 lines down. No-op
  otherwise (always enabled). MM3 / MM4 scenes use $18 (left clip, as those games): unchanged.
  MM2: MM2 itself shows the left 8 px (its NMI ORs $1E into PPUMASK; MM2 recomp frame log: $F8 = $1E and
  non-backdrop pixels in columns 0-7 in every castle-intro frame). x-wily-unlock against the MM2 recomp (MM2
  route: `1 HOLD 9A FF`, START at 300/600/900/1200; offset 721): MM2 frames 901-2505 (castle intro + map)
  now all pixel-identical (before: 40 px corner in each, 136-480 px in the first 10). Changed frames vs
  build-ref4: x-wily-unlock 1627-3227, x-wily-ending 6208-6864 (corner only where the ending draws there;
  6863-6864 the full left column, which the old frame-wait write missed), and every MM2 Wily route's map
  screenshots (86 screenshots, all differing only in rows 0-4 / cols 0-7). The MM2 ending was not frame-
  compared to MM2 (no MM2 ending reference run); the MM2 code above shows the column on every frame.
  Pre-existing, unchanged: MM2's map ends one frame earlier than the scene's (MM2 2506 off, MM6 3227 shown).
- RAM: none in NES RAM; savestate record `mm6.scene1` (whole model, script fingerprint). Checked: a state
  saved mid-ending (frame 4000) and loaded gives identical screenshots at 4100-4600.
- Centre (MM1 page, six MM1 RMs beaten): the 4x4 face tiles inside MM1's Wily box (stage_select_main's box 6,
  pattern $BE3F, its attributes and select palette $BDAB/$BDDB, common CHR) fitted to the page palettes as
  C4's; open and cleared show the same face (MM1 has no cleared picture); closed returns 0 (MM1 shows nothing).
  MM6's centre face sprites hidden; MM6 page afterwards pixel-identical to a run that never opened the box.
- Centre tile ids (fix, also for C4's MM4 pictures): MM6's centre art uses ids $4C + $10*row + col except
  row 3 cols 1-2, which are tile $00, the blank of the empty cells; the pictures were drawn into $00, so the
  MM1 page's two empty cells showed picture bits (and MM4's face had one tile twice). `mm6_select_centre_ids`
  (mm6_scene1.c, used by mm6_scene1.c and mm6_scene4.c) moves any centre id used elsewhere on the screen to
  its art-block id ($7D / $7E, unused on the screen); mm6_select.c puts MM6's centre ids back from its saved
  nametable on the other pages. Checked: MM1 page closed / Wily box / cleared (x-wily1-flow end), paging
  MM1 -> 2 -> ... -> 6 -> 1 with MM1 + MM4 open and with all beaten, MM4 reveal face then all pages: empty
  cells black, faces complete, MM6's centre back. Against the previous merged build: only the MM1 middle
  column (cells) and 30 px of MM4's face differ; x-scene3 routes identical.
- QA: `MM6_SCENE1=intro|saucer|ending`, `MM6_SCENE1_AT` (2400), `MM6_SCENE1_FC` (MM1 frame_counter at START:
  spell length; default MM6's $92), `MM6_SCENE1_XSUB=a,b,c,d,e` (MM1's leftover x subpixels of slots 0-4 for
  the ending; default 0), `MM6_SCENE1_DEBUG`, `MM6_SCENE1_OFF`. Routes x-scene1-{box,intro,saucer,ending}.
- Verified against the MM1 recomp (frame logs; reference: select with $5D=$FE held, Wily box START at 450;
  ending = same + `POKE 31 0B` + `POKE BB FF` at 1450): intro+saucer MM1 451-1538 (incl. the two black
  screen-off frames), saucer alone 858-1538, ending 1548-7699 (to START): every frame pixel-identical. Needs
  FC=0x31 and XSUB=20,20,0,0,0 (what the reference had); other values give MM1's other, equally valid, spell
  lengths / 1-px camera steps. Sound ids reach the MM1 driver in MM1's order ($02/$1C, $21 ticks, $11, $FE/$FF).
- stock_regress 168/168 identical; crossover_regress vs build-ref4: differences only in the new x-scene1-* /
  S1's x-wily1-* routes and the MM2 scene corner above (x-wily-*, x-wily1..6-*: rows 0-4, cols 0-7 only).
- Gaps: the leftover subpixels after Wily 4 are not carried over from S1's stage (start at 0).

## Done (2026-12-13, S1): MM1's Wily stages + flow (WILY1_DESIGN.md work item 1)
- **Numbering** (`mm6_crossover.h`): k 63-66 = Wily 1-4 (MM1 stages 6-9), `MM6X_STAGES` 67; helpers `mm6x_is_wily1`,
  `mm6x_is_mm1` (32-37, 63-66), `mm6x_mm1_stage(k)` (-> 0-9), `mm6x_mm1_k(s)`; alias set `MM6X_SET_WILY1` 10; banks
  680-698 (TSA 680+2j, enemies 688+2j, lists 696, CHR 697-698; `MM6X_TOTAL_BANKS` 700). Names `wily1-1`..`wily1-4`.
  Every MM1 `k - 32` / `32-38` site now goes through the helpers (crossover, crossover1, enemies, gimmick1,
  enemies1_fire, wpn1_arm, wpn1_ice, music). MM2's `wily1` name is unchanged.
- **Converter** (`mm6_crossover1.c`, `NST` 10, all per-stage arrays by MM1 stage 0-9): Wily data from bank s-6
  (`BK(s)`): rooms 05:$93A0[s], first screen $C2EB[s] (MM6 page = screen - `s_sc0[s]`; overrides, checkpoints,
  Guts blocks, lifts convert), palette $8CD0, CHR list $8D20, overrides $8EA0; no boss palette. W1-W3: no MM6
  doors (door 3 = 0, `nodoor4` path); W4: its lone door (screen $22) is MM6 door A. Wily 4's warp rooms ($1C-$20)
  get no exit objects. Refight rooms (W2 $1C/$20, W4 $1D-$20): their solid record is switch group `SW_MM1_GONE`
  (11), opened by `mm6x1_refight_won(page)`. New API: `mm6x1_spawn_record`, `_screen0`, `_boss_page`,
  `_refight_record`, `_refight_won`. Music: MM1's 05:$9394[s] (`mm6_music.c`).
- **Enemies** (`mm6_enemies1x.c/.h`, built at install from the ROM): rooms = MM1 rooms split at CHR streams
  (pages: CHR list + column record from the 2nd room + streams; this reading reproduces the generated RM rooms
  tile for tile); objects from 06:$A452 + one boss object (pseudo type $86 YD, $87 Copy, $88 CWU, $89 Wily
  Machine) at x/y $80 in the boss room; kinds decoded from MM1's anim-$FF path (bosses: anim-id path, weak
  `mm6_boss1x_anims` adds anims); refights copy the generated RM kind ($80+mode). Bases K $700 / F $7000 /
  S $14000 / A $7000 / T $B000. Rooms > 96 tiles re-upload when drawn (`show_tiles1`).
- **Stand-ins** (`mm6_boss1x_stub.c`, last in `ai1_for`; `mm6_boss1x_refight` first): Wily bosses (first anim,
  MM1 hits, death -> `mm6_wily1_boss_down` -> clear after 32+255 frames); $3B (W1: two $13 Foot Holders; W2/W4:
  the refight RM as a stand-in, x $40 facing right on W2; won -> record opens, W4 drops a $43); $43 warp (touch ->
  `mm6_wily1_warp`: reload at the next page, no life lost); $45 Yashichi (HP full). $2F/$30 on Wily: inert.
- **Flow** (`mm6_wily1.c/.h`, record `mm6.wily1`, **no new hooks**: called from `mm6_exit.c`'s CD84 / CDC3
  hooks): MM1 page centre (C1's `mm6_scene1_centre_draw`, else text) opens with the 6 MM1 RMs; START -> stage
  reached; Wily 1 from its start plays C1's intro + saucer ($51 = $0C, put back at CDC3). Clears chain W1->W4
  at once ($F0 = 2: weapon energy carries, HP full); W4 -> castle cleared -> C1's ending -> MM1 page. Death in
  W4's refight chain restarts at $1D. EXIT STAGE keeps stage reached and energy (`kept()`). Save v14: byte 32 =
  stage reached (bits 0-1) | $80 cleared; v1-v13 load. QA: `MM6_WILY1_CLEAR`, `MM6_WILY1_PAGE=P[@F],...`,
  `MM6_WILY1_TRACE`.
- **Routes:** `x-wily1-{1..4}-start` (start, then page jump to the boss room), `x-wily1-flow` (centre -> intro
  -> W1..W4 -> ending -> MM1 page, 13600 f, save byte 32 = $80), `x-wily1-exit`.
- **Gaps:** all Wily bosses and refights are stand-ins (no boss bar, intro, music $0B, or MM1 refight rules);
  W3's wall breaker push / palette service, W1's Foot Holder pair placement [?], W4 hub warp lands at the next
  page's beam-in (not MM1's x $10 walk-out); Copy Robot / Wily Machine stub anims use the room's pages (wrong
  tiles until the boss workers load their CHR).

## Done (2026-12-12, E4): MM4's castle-only enemies ($13 $43 $78 $B5 $B9 $C7 $CA $CE)

- **File** `src/mm6_enemies4x_ai.c` (lookup `mm6_ai4x_enemies`, ahead of S4's stand-in in `ai4_for`): $13 spring
  walker (3A:$91DF/$921E), $43 Eddie + $44 item (3B:$A2CD/$A3D5; the item becomes MM6's large life / weapon,
  1-UP or E-tank when it lands or is touched), $78 crawler (3B:$AF35), $B5 blinking blocks (3B:$B977; solid,
  their touch hurts through a one-frame contact child), $B9 hatch + $BA critter + $80 puff (3B:$B7C5/$B860),
  $C7/$CA ladder jaws (3B:$BA92), $CE spawner + $BE flier (3B:$B8C4/$B94E). Header comment has the details.
  MM4's anim counters are emulated per object (fixed $DCB7) and the frame held, so the pose is MM4's. Tables
  read from the MM4 PRG at run time. Children are spawned as the parent's kind (phase `(p & $C3) == $C1`) and
  take damage with their own MM4 type's tables (`hits_as`). No C statics (only the QA trace flag), no new hooks.
- **Shared-file edits** (small, tagged [E4]): `mm6_enemies.c` ai4_for (+1 entry); `mm6_enemies4x.c` weak
  `e4x_anim_n` (decode more phases than the descriptor says: $13 sub $13 -> 24, $B5 sub $86 -> 9, MM4 reads
  the bytes after them); `mm6_boss4w_capsule.c` `mm6_boss4x_anim_id` falls back to weak `e4x_anim_id` ($BE's
  sub $1C clashes with $CE's own $1C: renamed $F0); `mm6_boss4x_stub.c` dispatcher + `b4w_e4_anims` (extra
  anims); CMakeLists.txt.
- **Checked against the MM4 recomp** (`--mm4-qa-entry` + `--frame-log`, per-frame x / y / sub / phase):
  $13 (C1 start), $C7/$CA (C2 screen 1: 600 frames incl. the 90/90/60/60 legs), $78 (C4 screen 4, 600
  frames from the spawn), $B5 (C2 screen 7, 4 blocks): identical. $B9/$BA (C2 3): the hatch's 180-frame
  cycle identical; the critter's fall / hop differ by a sub-pixel (MM4 never clears a new slot's y_sub, it
  keeps the last occupant's), walk and lifetime the same. $BE (C1 $0D): speeds, 30-frame legs, 13-frame anim
  identical; x / y sub-pixels start at 0 (MM4: leftovers). $43: MM4's qa-entry drops him in a pit, so only
  the idle (11 x 9 frames) is compared; rear / toss / wait 80 / fly checked against the code in ours.
- **Routes** `x-cossack4-1-enemies`, `-2-`, `-3-`, `-4-`, `x-wily4-2-enemies` (MM6_WILY4_PAGE reloads; where
  the reload drops the player into a pit a `POKE 0486 xx` after the teleport starts puts him on a ledge).
  `MM6_E4_TRACE=1` prints `[e4t] type slot x,y anim phase` per object per frame (the MM4 frame log's fields).
- **Follow-up (E4)**: scanned every placed type of the 8 castle lists against all MM4 lookups. Only $28
  (Drill Bomb block, C2 $0D / C4 2, 6, $0E, $15) and $93 (Cossack Catcher part, K4b's) still fell to S4's
  stand-in. $28 is now in `mm6_enemies4x_ai.c` (`dblock`): MM4 has no behaviour for it (3B:$8824 RTS), it is
  a solid block (flags $92) that only Drill Bomb (MM4 table 1; other games' weapons by their own damage)
  breaks; MM6 has no solid + shootable class, so a hidden contact-free class-1 child takes the hits and the
  block goes with it (S4's kind has hp $7F; the child hits with hp 0). Route `x-cossack4-2-drillblock`.
  $BD (C1 / C2 3) is not a stand-in: `mm6_enemies4_skull.c`'s generator runs it (same 3B:$B8C4 routine as
  $CE; its $BE fliers show on C2 3).
- **Eddie's items checked** against MM4's collect handlers (3B:$BBDE: handler $BC8C/$BC92 + sub, refill
  units $BC87 + sub): $1A = 10 units of health, $1C = 10 of weapon energy, $1E = 1-UP (lives, max 9), $1F =
  E-tank (max 9). Ours map them to MM6 $39 large life, $4A large weapon, $37 1-UP, $1D E-tank, the same as
  `mm6_enemies.c` mm6_item() (MM4 $C1 pickups) and `mm6_enemies4_ring.c`'s Eddie. No change needed.
- **Gaps**: sub-pixel leftovers above; on reload pages where the player falls forever, enemies stop (MM6's
  death handling, not these AIs); a 0-damage shot on the $28 block is taken in (MM4 tinks it).

## Done (2026-12-12, K4a): MM4 fortress-boss base, Mothraya (Cossack 1), Square Machine (Cossack 2)
- **Files:** `src/mm6_boss4w.c/.h` (the shared base: freeze, boss music, slot-8 move, bar fill, hits per
  weapon via `k_mm4x`, whiteout / sprite-row colours, BG fade, MM4's generic boss death -> fanfare -> teleport
  -> Cossack map; `MM6_B4W_SEED`), `src/mm6_boss4w_mothraya.c` ($87 + spike $88 / plate $89, orb $8A,
  debris $3B / $8F), `src/mm6_boss4w_square.c` ($95 core, lifts $96, shots $97, solids $99), `k_mm4x` in
  `src/mm6_weak.c/.h` + "MM4 Endgame" in `WEAKNESS_CHART.md` (all nine rows, MM4_ENDGAME_BOSSES.md 6.1).
  One-line hooks ([K4a] tags): `mm6_enemies.c` (ai4 lookup), `mm6_crossover.c` (frame hook),
  `mm6_boss4x_stub.c` (weak `b4w_k4a_anims`), CMakeLists.txt. **No new game.toml hooks.**
- **Base rule (from W4a's finding):** `b4w_to_slot8` moves the boss into slot 8, and MM6's descending loop
  runs it again there the same frame. Start an AI with `if (b4w_moved_now(o)) return;` to run once a frame,
  or count the extra run on purpose (Mothraya / Square set timer = $FF at the move: the slot-8 run is MM4's
  tick 0). `MM6_B4W_SEED` = MM4's $E4-$E7 at the end of the frame BEFORE its bar-full frame (MM6 steps the
  LFSR before the objects, MM4 after). MM4's whiteout table $DD5E is 0 for stages $08 $09 $0B $0C $0D (read from the ROM).
- **State:** object fields; Mothraya's floor-hole bitmap ($0696-$0699 in MM4) in the core's vx / vy bytes;
  Square: `en_stage_ram()` 0-15 (saved BG rows / SP colours for the whiteout), strip offset / page / laps in
  the core's vx / aux / vy. Only frame-local C statics (slot caches, the move frame).
- **Mothraya:** body = screen $12's BG in the split layer (y from the core), MM4's freeze (player standing,
  not READY), 16-frame redraw, BG fade every 16, bar, walk ($B218 incl. carries), crouch, slam (shake,
  drop, 5 debris, hole stamped into the floor nametable + collision), lift; target pick L_B4C4 / L_B588 with
  MM4's RNG; aimed orb; MM4's L_DDFB pole clip done as an OAM pass. Verified: with `MM6_B4W_SEED=723adeab`
  the MM6 trace equals MM4's frame log (x, y, leg, timers, angle, dir) for 712 frames (MM4 lag frames
  removed) through the first slam; screenshots of body / spike / holes / debris match MM4.
- **Square Machine:** three bands of the 512 px strip (top / bottom at o, middle at -o) as a ring canvas in
  the layer with 3 splits; MM4's 8 solid $99 boxes are the layer's probe rule (the box the player is pinned in
  is air: MM6 kills a player found inside a wall), push-out per L_BC41, contact damage only from the four small
  blocks; lifts $96 are MM6 platforms; at offset 256 with no laps left the core opens for 255 f (backdrop
  flash, aimed $97 shots), then the strip runs back. Verified: with `MM6_SQ_SEED=3b0b7d6b` (MM4's $E4-$E7 the
  frame before setup) every strip offset / dir / laps / window state equals MM4's log for 1022 deduped frames
  (freeze 2929, setup +18, fight +224, window, RNG equal at the window's start).
- **Routes:** `x-mothraya-fight` (buster pokes, killed 4750, Cossack map -> stage 56),
  `x-squaremachine-fight` (charged-shot pokes: tink outside windows, 3 a hit inside; killed 4650 in the 2nd
  window, Cossack map -> stage 57). QA: `MM6_B4W_TRACE=1` ([b4w] / [mothraya] / [square]).
- **Gaps:** MM4 lag frames (Mothraya's debris burst, Square's window) step MM4's RNG without the objects
  moving: MM6 runs full speed, so later RNG picks differ from a given MM4 run (inherent). Square's setup pick
  carry (1) and lift ride were checked by trace / screenshots only; themed weapon rows not route-tested.
  `build-ref3` has no MM4 castle stages, so routes x-cossack4-* / x-wily4-* have no reference there.

## Done (2026-12-12, H4): MM4 Wily 3's hub and refights, Cossack 1 / 3 and Wily 1 set pieces

- **Wily 3 hub** (`src/mm6_wily4h.c/.h`, model `mm6_wily3h.c`): pads (35:$A7E7: the hub's eight minus the beaten
  bits of S4's refight mask = MM4's `$AC`, bit = pad; the exit pad once `$FF`; the list's screen-5 pad; the return
  pad at ($20, $B4) after a win) touched as MM4's $B3 (grounded, shape $1C box) -> MM6 teleport out, CD84 reloads
  Wily 3 at the destination page (3C:$8B8D / $8BA3 / $8BB9 / $8BC7, hub arrival $8BD5 / $8BDD), HP kept, lands
  without READY. Arenas: pad -> boss 35:$A8D4, the Robot Master as a guest (`mm6_wily4h_guest()`:
  `mm6_enemies.c` stage_now / page_now / en4_coll, `mm6_crossover_mm2_tile`), **the $C0-$CF enemy bank aliases
  switched to the MM4 set while he is out** (`mm6_enemies_choose`; MM4X and the MM4 stages share them), MM6's
  intro object at the shell's x ($D8), MM4 music $11 on landing. Win: mask bit, large health, return pad. All
  eight: the alcove (3C:$8BE5 packets into CIRAM) and the bridge cells (fixed $D696; switch group 6 via
  `mm4_switch_kind` s 14) and the exit pad -> page 14 (W4b's machine room). Pad lights (sub $73: tiles $7D / $6F
  copied to sprite tiles $FE / $FF, 9 frames each) and the behind-BG points (3C:$8C28-$8C3E) at 3F:E27A.
  Palettes after a warp: the destination section's set (L_CEE1) — S4's W3 sections for screens $0D / $0E were
  not MM4's, so `mm6x4_frame` asks `mm6_wily4h_section()` for pages from the hub on. The mask is cleared by the
  W3 clear (MM4 too), kept on game over / EXIT. Record `mm6.wily4h`. QA: `MM6_WILY4_REFIGHT_HP=n`,
  `MM6_WILY4_TRACE=1`. Route `x-wily4-refights` (all eight, the exit pad, the machine room; ~21600 frames).
- **Set pieces** (`src/mm6_set4.c/.h`): Cossack 3 autoscroll (fixed L_C98F: 1 px every odd frame once the
  camera left the section start, push to cam+$10 / cam+$F0; through `mm6_jetski5.c`'s 38:8C09 / 8EF7 hooks,
  route `x-cossack4-autoscroll`); Cossack 1 snowfield (route `x-cossack4-wind`): `mm6_crossover.c` now maps
  C1's $C0 deep snow as air and $B0 mounds as solid (MM4's bit-4 rule; he stands at y $94 as in MM4), snow line
  $90 on screens 0-5 (sprites behind the BG), 0.5 px/f in deep snow (2 sliding), the mound momentum of 3C
  L_93DB / L_938F / L_946E (record `mm6.set4`); Wily 1 beam platforms $C3 (35:$B3FD script, beams = anim $11 of
  type $60 as an extra anim of the $C3 kind, 124 frames, class 5; route `x-wily4-beams`); Cossack 3 float
  platform $5D (35:$B383, route `x-cossack4-float`).
- Follow-up (H4, checked against the MM4 recomp):
  - **C1 "wind"** = MM4's names for the two things above: $C0 under him with the snow split on -> x speed 0.5
    px/f (L_92E7, 2 sliding) and the $B0 mound momentum ($A3-$A8). L_92CF's real pushes (outdoor wind, sewer
    currents) are stage $01 only; no lateral wind on Cossack 1. Mound trace vs MM4 (walk from rest: $A5/$A7 =
    2/$01, 9/$24, $0F/$69 at +1/+20/+40 frames; release from $1A/$14C: $15/$D4 after 20) identical; the cap and
    landing value are now MM4's walk speed $014C (was MM6's $0160).
  - **$5D float**: as MM4 (entry 10,9,2,2,2,0 + a poke onto a sleeping float): folded and held at anim phase 0
    while asleep (was looping), unfolds from phase 0 when he comes within $60 (34 frames to phase $0B), sinks
    0.5 px/f with him $15 above it. MM6 has no 32x20 box: 24x20 keeps the $15 standing height and loses 4 px of
    reach a side. Wily 1 beams: 16x18 (he stands $14 above, MM4's $74 over a beam at $88; was $13).
  - **Return pad**: MM4 warps at once — kill (type $77) at f, $B3 at f+1, transit at f+3, the large energy left
    on the floor. Ours now shows the pad 2 frames after the body is gone (S.wait, record version 2). With
    `MM6_WILY4_REFIGHT_HP=1` MM6's bar needs a second hit (0 is still alive), not a delay of ours.
  - **Teleport timing** (pad touch -> landing): to an arena MM4 ~85 frames, ours ~73; back to the hub MM4 ~97,
    ours ~76; landing -> fight ~290 (MM4) / ~270 (ours). The old "~300 slower" figure predates the rise
    shortcut and the READY-less landing; nothing left to cut.
  - **Breakable blocks / `$0680`**: readers are fixed L_D1C5 / L_D599 / L_D5E6 (stage $04 only), L_D5DA (stage
    $08: a solid $10 cell is passable when its bit is set). Writers: L_E4DD from `$0140`/`$0141`, set only by
    3A:L_884B when a shot meets a $90 cell; the tile bridges $20-$23 (bank $3D, placed only on stage $04);
    stage init / bank $39 clear it. Collision nibble 9 ($90) occurs only on stage $05 (Pharaoh); stages 8-15
    have none, so no endgame stage can set a bit and C1's L_D5DA override is inert. Nothing to port. (`$0680`
    is also MM4's attribute buffer; whether L_D5DA can ever see such bytes mid-frame is unchecked.)
- Not done: the castle enemies $13 $43 $78 $B5 $B9 $C7 $CA $CE (E4 is porting them).
- Hooks: none added. Shared edits: `mm6_wily4.c` (dispatch, mask comment), `mm6_crossover4.c` (on_split ->
  `mm6_set4_sprites` for 55-62; W3 palette sections), `mm6_crossover.c` (guest terrain, bridge cells, C1 types),
  `mm6_enemies.c` (guest, en4_coll, ai4_for), `mm6_jetski5.c` (camera hook dispatch), `mm6_boss4x_stub.c`
  (`b4w_h4_anims`), `CMakeLists.txt`.

## Done (2026-12-12, K4b): Cockroach Twin (Cossack 3), Cossack Catcher + the rescue scene (Cossack 4)
- **Files:** `src/mm6_boss4w_roach.c` ($9E / $A2 + shots $9F / $A0, fireballs $2E, all children of the $9E kind;
  the $45 collapsing floors), `src/mm6_boss4w_catcher.c` ($92 base in slot 8; claw $93 / body $01 / shots $94 /
  Proto Man $A4 / Kalinka $A3 / Wily $A5 / spawner $3C / multi-explosion $3B / debris $80 sub $62 are children
  of the $92 kind: the list's own $93 / $01 are removed on sight). Built on K4a's `mm6_boss4w` base. One-line
  hooks ([K4b] tags): lookups in `mm6_boss4w.c/.h` (`b4w_roach_ai/_frame`, `b4w_catcher_ai/_frame`), anim
  listers in `mm6_boss4x_stub.c`'s dispatcher, the two sources in CMakeLists.txt. **No new hooks.** Every
  table, palette, nametable record, text and screen is read from the MM4 ROM at run time.
- **State:** `en_stage_ram()` 0-15 on Cossack 3 / 4 while the boss lives (SR_* in each file), object fields;
  the text box lives in the layer nametable (CIRAM). No C statics.
- **Cockroach Twin:** walk-in (pad held right, x snapped to $40), MM4's gate, bar, hole rows into the wall
  every 4 entity_ticks (L_BC71 / L_BCDA via `en_put_cell`), march, $9E fight (fans, aimed shots), hp 0 (bar
  14) -> $49 -> $A2 (hp 14, the wall circuit, turns, attacks), $A2 down -> $4A (music stop, 16 fireballs,
  fanfare once the room is empty and the player stands) -> teleport -> Cossack map. $45: cracks when the
  player lands, stamps 35:$B480 into the nametable, falls (puff $80 sub $62). entity_tick checked against an
  MM4 frame log: first notch spawn+8, bar full gate+216 (MM4 +222 with its 2-frame walk-in: same relation).
- **Cossack Catcher:** freeze (player standing) -> screen $13's rows 0-17 (the machine) + screen $14's rows
  18-29 (the cable) into the layer; 17 frames later MM4's mode 6: the layer above line 144 at x $C0-X,
  y $2F-Y (descending: the cable rows wrap in above, a mod split at line d), the room's rows from 144; BG 2-3
  fade ($BA60, 4 x 16 ticks), bar, first hover 240 f, climb / patrol / dive / three $94 shots / the grab (player
  parked at 39:8003 and pinned under the claw, carried to $2F, 60 f, dropped: 6 damage on landing as a one-
  frame contact object). hp floor 2 (o->hp >= 1); at bar 2 with the player free: bar off, flee to ($C0,$2F),
  split off, player walks to x $2C (pad), 60 f, Proto Man drops in, Kalinka walks to $88, text box = mode 8
  (split at 184, layer rows 23-29 = MM4's B rows 0-6), 1 char a frame from 3C:$95F2/$95F5, $FD newline,
  $FE waits for A/B (blinking $2F), end actions 0-2 as MM4; the stage ends with $F0 = 1 at once (MM4's state
  $08 with transition timer 1) -> mm6_wily4.c's saucer scene -> Wily 1. MM4's whiteout on hits (stage $0B's
  $DD5E entry is 0). **Verified against MM4 frame logs** (MM4 entered at screen $12 via
  `--mm4-qa-entry 11,18,9,81,0,0`, walked through the door): freeze -> mode 6 17 f, bar on +65, bar full +224,
  first move +240, positions and $E4-$E7 identical for 326 frames from bar-full with `MM6_B4W_SEED=6F558B20`
  (MM4's behaviours see the RNG before the frame's LFSR step: `rnd()` undoes and redoes the framework's step;
  carries per site measured); scene: Proto Man lands +33, Kalinka +42, dialogue +165, with A at the same
  offsets: Cossack jumps +417, msg 1 +457, Wily +777, msg 2 +827, stage end +957 (all identical to MM4).
- **Routes:** `x-cockroachtwin-fight` (hp poked, buster kills $A2, Cossack map), `x-cossackcatcher-fight` (bar
  poked to 2, the scene with A presses, saucer). QA: `MM6_B4W_TRACE=1` ([roach] / [catcher] events).
- **Grab, follow-up:** MM4's player stands at y $A4 like MM6's (the room conversion is right); the miss was
  the dive's check, which keeps the base's own shape (bank $38 $829F[code of type $92] = $EC: extents h $2C /
  w $28; L_B83D forces shape 0 only in the patrol). The grabbed player stays parked in MM6's jump anim ($B6D9,
  = MM4 sub 7), pinned from the frame after the grab (sub-pixels kept), and after the claw opens falls by
  MM4's state $0C (entity_player_collide, probe 0 = y+$0C at x -7/0/+7, yvel 4.00 down, +$40/f): he lands
  on the step at y $84 on MM4's frame (rel 473), then MM6's own hurt (6 damage) knocks him off. Checked
  against MM4 for 590 frames from bar-full (seed 6F558B20): Catcher and $E4-$E7 identical, both grabs at
  MM4's frames; the player differs by 1 px during the fall (MM6's standing y sub-pixel) and MM6's knockback
  ends 2 px further left.
- **Fight end:** the player's meters are taken off the OAM page at frame end from the hp floor on (MM4
  $0130/$0131 = 0); mode 8 (the text box at 184) is kept 17 frames after $F0 = 1 (MM4's stage-end fade).
- **Themed rows, played** (jump + fire routes, weapon held with MM6_WPN_EQUIP / $0699): every pick hits.
  Cockroach (roach 1 / $A2): Thunder, Metal, Snake (roach 1 when fired facing left), Ring, Crystal,
  Tomahawk. Catcher: Thunder, Metal (with UP), Magnet, Dust (on a dive or a low hover only: its box is
  32 px half-height around y $2F-$5F), Stone, Knight. No swaps.
- **Gaps:** MM4's dialogue clear costs one frame_wait (the whole game pauses a frame): not emulated. The
  roach fight after the breach was checked by screenshots only.

## Done (2026-12-12, W4a): Metall Daddy (Wily 1) and Tako Trash (Wily 2)
- **Files:** `mm6_boss4w_metall.c` (`$A6` + the upper box `$67`; Mets `$AA`, launch dust, the quake freeze are
  children of the `$A6` kind), `mm6_boss4w_tako.c` (core `$AB`, boxes `$AC`, circuit platforms `$AF`; ram `$AE`,
  bomb `$AD`, burst `$3B` are children of `$AB`). Lookups in `mm6_boss4w.h/.c` ([W4a] lines; `b4w_tako_frame`
  = Wily 2's entity_tick), extra anims via `b4w_metall_anims` / `b4w_tako_anims` (weak, `mm6_boss4x_stub.c`'s
  dispatcher). No new hooks. Every table (rise stages, strips $A38C, fade $A41E / $A6EB, hop classes $A37B..,
  Met sets $A35F.., platform waypoints $A70F / $A717 and paths $A71F / $A759) is read from the ROM at run time.
- **Metall Daddy:** waits for the camera lock + a standing player, then MM4's freeze: screen $15 drawn into
  the layer nametable (CIRAM $400, `mm6_layer4.h`, screen -1), setup 18 f later (scroll_y 8, split $C0, bar),
  BG 1-2 fade (4 x 8 f), bar, the 5-stage rise (rows 25-29 rewritten per stage), random 60/120 f delay, the
  hop (layer x = $B8 - x, scroll_y = $D9 - y; upper box 38 px above), landing: split shake $BE/$C0 for 60 f,
  a standing player frozen 90 f (helper as `mm6_boss4_bright.c`), 4 Mets, sink, 180/240 f buried. Shootable
  only out of the ground (shape bit 6), else class 6 (bounces); upper box always class 6. MM4's BG + sprite
  whiteout on hit (stage $0C's $DD5E entry is 0). **Verified frame by frame** against an MM4 frame log
  (RNG seeded with `MM6_B4W_SEED` = MM4's $E4-$E7 of the frame before bar-full): 1323 frames from the setup
  identical (x, y, ent_hp, var5, var6, scroll_y, $69, split line), Mets checked by screenshots.
- **Tako Trash:** the machine is the room's own BG, faded in by BG 1-3 = $A6EB/$A6F7/$A703 (3 x 8 f from the
  freeze), then core + platforms + bar; an attack every 80 f (coin $E6 = $E4 + $E6): ram (148,108) 2 px/f, or
  bomb (172,36) yvel 4 up, x speed |dx|/58 (40 if the player is high), burst on the floor. Verified against
  MM4's log: fade end freeze+23, bar full +247, first ram +326, bomb +406, burst 58 f later at (128,192).
  Boxes $AC: contact 8, every weapon deflects but Drill (destroys a box, MM4's quirk).
- **Routes:** `x-metalldaddy-fight` (killed ~5300, Wily map, Wily 2 starts), `x-takotrash-fight` (killed ~5030,
  Wily map, Wily 3 starts). Both drop buster shots into the boss inbox. QA: `MM6_W4A_TRACE=1` (per-frame state).
- **Notes:** the MM4 reference via `--mm4-qa-entry ...,66,...` puts bank $28 visual set $42 in sprite CHR (that
  argument is `$47`, not a section): wrong sprite tiles/palettes there, so sprite looks were judged against the
  walk-in CHR chain (S4's, which MM6 shows: the helmet's cross is tile $F2 from 0x6320). The "10 W2 tiles":
  the core's bomb / ram / burst anims were never listed for the room; now listed (wily4-2 284 -> 312 tiles,
  0 sprites without a tile). Gaps: platform motion not compared frame by frame with MM4 (spawn timing differs);
  riding them only checked by eye; themed picks not route-tested.

## Done (2026-12-12, W4b): Wily Machine 4 (Wily 3), the Wily Capsule and the final scene (Wily 4)
- **Wily Machine 4** (`src/mm6_boss4w_wm4.c`, MM4 35:$AA52-$AFD3): the list's $BB base goes to slot 8 (the bar;
  class 6, contact 6), the $BC stays in its higher slot as controller / hit target ($BC -> $C0 -> $27 -> pod),
  thrusters $01 drawn by two $BC-kind children (the $01 kind is the RM stages' one, no sub $A0). The BG body:
  screen $0C in mm6_layer4.c's layer, top y = MM4 scroll_y ($AF - base y, -16 on borrow), x = $69, a split back to
  the stage nametable where the picture ends (MM4 wraps from $2800 into $2000) and one at line 192 (floor rows).
  Gate on MM6's standing loop 38:8055, 16-frame redraw, 320-frame descent, bar fill, bob + volleys ($AEDC), parts
  shown on upward legs; phase change: MM4's two strips ($AEDF) into the layer's CIRAM (layer screen -1 from then on),
  $3C/$3B/$80 explosion chains, freeze + refill, patrol (legs $AF8A via $E7 = $E4 + $E7 + C), straight / aimed
  shots; defeat: sink 0.2 px/f with spawners, pod + 16-way burst, fanfare, 255-frame pose, MM6 teleport -> Wily map.
  Whiteout on hits: BG rows 1-3 from the ROM's palette set, sprite rows 2-3 via b4w_spr_white (kept in slot 8's
  spare fields). Stage RAM bytes 0-13 on Wily 3 (header). Timings vs the MM4 recomp: redraw 17 f, descent 320 f,
  fill 216 f, sink 120 f, pod climb 136 f, pose 256 f: match (MM4 lags in the burst, MM6 does not).
- **Wily Capsule + final scene** (`src/mm6_boss4w_capsule.c`, 35:$B4EB-$B88F): capsule in slot 8; spots /
  formations / orbs / core shot from the ROM; hittable only while shown (the buster tinks: MM4's row). $CB: burst
  (double speed), Wily climbs off, the room empties, the pad walks him to x $3C, screen 7 shown in place (layer,
  whole screen), palette $B924 faded in 4 x 16 f, program $AD, Wily falls in with 5 beams, begs (jingle $46,
  512 f), kneels, leaves, the DANGER siren 150 f, MM6 teleport -> mm6_wily4.c -> the ending. Stage RAM 0-12 on W4.
- **Shared edits** (marked [W4b]): `mm6_boss4x_stub.c` the one strong `mm6_boss4x_anims` dispatching to
  per-file listers (W4a/K4b add lines there); `mm6_enemies4x.c` weak `mm6_boss4x_anim_id` (renames $2E's sub $19
  to $E9 in the capsule's kind, beside $CB's $19; decode_anim takes the id); `mm6_crossover4.c`
  `mm6x4_bg_col0 / _bg_palette / _bg_prog`; lookups in `mm6_boss4w.c/.h`; CMakeLists; `mm6_crossover.c`
  (`b4w_bar_register`); `game.toml` one hook (MM4 budget): `mm6.boss4w.bar` at MM6 3E:$CF66 (the boss bar's
  JSR $CFCA): MM6 draws the bar with sprite row 3 and its tiles use colour 1 for gaps / the empty part; these
  rooms' row 3 (MM4's section record) has colour 1 $20 (WM4) / $16 (capsule, used by its sprites), so the bar was a
  solid white / red block. MM4 draws its boss bar with row 2 (colour 1 $0F here): with slot 8 = $BB on Wily 3 or
  $C4 on Wily 4 and row 3 colour 1 != $0F, $04 (attr) = 2. Stateless.
- **Routes:** `x-wilymachine4-fight` (QA pokes the controller's hp at $03FA), `x-wilycapsule-fight`
  (`MM6_CAPSULE_KILL=N`: the capsule dies when shown from frame N on). Trace: `MM6_B4W_TRACE=1` ([wm4] / [capsule]).
- **Checked against the MM4 recomp** (capsule room via `--mm4-qa-entry 15,6,2,3,0,0`, frame logs): the capsule
  is tangible only while MM4's flag bit 2 ($0528) is clear: sub $16 for ~5 f, then sub $30 for ~54 f; sub $30 is one
  sprite, tile $6F, which is blank: invisible but hittable, as here. The buster does nothing in MM4: plain shots
  touching it are deflected (type 2 -> 3), hp stays 28 (its row: 0 for buster levels 0-3; only weapons 8 (1) and
  11 (2) hurt it). The crossover rule "MM1-MM3 RMs take 1 per plain shot" is for those RMs only (`k_buster_hits`),
  so it stays buster-proof; the chart's picks do 1 (28 hits). QA kills it with `MM6_CAPSULE_KILL`.
- **Savestates:** no C statics in either file (state in slot 8's spare fields and stage RAM); the scene palette
  and program $AD are in crossover4's `s_rt`, which is the `mm6.crossover4` savestate record. Verified: states
  taken at 3720 (fade), 3900 (program $AD, Wily falling), 4600 (siren) of `x-wilycapsule-fight` reload in a fresh
  process and every frame to 4700 is pixel-identical to the continuous run.
- **Open:** MM4's LFSR entry carries approximated (patrol legs, capsule spots); weapon picks not played one by one
  (chart note); MM6's HD HUD (`mm6_hud.c`) still reads the bar colours from row 3.

## Done (2026-12-12, C4): MM4's endgame cutscenes (WILY4_DESIGN.md work item 2)

MM4's scenes re-implemented in C against a model of MM4's RAM/PPU (`Q4`, like C3's `M`), played in MM6's
castle-map screen through C3's dispatch (no new hooks); all art, text, palettes and sound ids read from the
MM4 ROM at run time (offsets in comments). Entry points in `src/mm6_scene4.h` (S4's names + host ones).
- Files: `src/mm6_scene4.c` (engine: stage_init_visuals DA05, column streamer CFB1, NMI model, fades, entity
  render DB3A/DC67, sound ring -> `mm6_music_mm4_scene`; scripts: Cossack map first visit L_8107 and return
  L_833C, Wily map L_83E8 incl. the final-approach skull, saucer L_90C7 into the Wily 1 map; the select
  centre reveal and Cossack's face), `src/mm6_scene4_int.h`, `src/mm6_ending4.c/.h` (bank $1B $8003: launch,
  credits flight with the IRQ split at line $60, sunrise, boss recap, staff crawl, finale; exits on START from
  the finale or 600 frames after the fireworks start, then the MM4 select page).
- Shared edits: `mm6_scene2.c` (on_map/on_wait/active/enable ask scene4 after scene3), `mm6_ending2.c`
  (on_select), `mm6_crossover.c` (frame + enable), `mm6_music.c/.h` (`mm6_music_mm4_scene`, MM4 driver),
  `mm6_layer4.c/.h` (`mm6x4_layer_ext3`, a third outside split owner), `mm6_select.c` (weak
  `mm6_scene4_centre_sprites`; centre_draw(0) for the closed MM4 centre, (-1) on other pages), CMakeLists.txt.
- RAM: none in NES RAM; savestate record `mm6.scene4` (the whole model; script fingerprint checked).
- MM4's lost frames while it copies CHR with rendering off are modelled (`m4_visual_lag`, fitted).
- Select centre (MM4 page): MM4's pictures built from its select screen at run time (visual set $884E[2],
  the 32 streamed columns, palette $872E+64): the "Dr." emblem while closed and during the reveal's flash
  (its colour-0 pixels flash with the backdrop, $889F, 40 frames), then Cossack's face ($887D nametable patch
  + $88D7 sprites) 4 frames later; cleared state shows the face too (MM4 has no later picture). Drawn into
  MM6's centre tile ids, each 16x16 block fitted to one of the page's BG palettes (fitted to the 8 RMs, no
  yellow: the emblem's gold comes out orange/white), MM4 colour 0 kept as colour 0 (MM6's backdrop is $0F as
  MM4's). MM6's centre face sprites are hidden on the MM4 page; other pages get MM6's centre tiles (bank $11
  gfx) and attribute bytes back (select.c calls centre_draw(-1)).
- QA (`MM6_SCENE4=cmap1|cmap:N|saucer|wmap:N|ending`, `MM6_SCENE4_AT`, `MM6_SCENE4_DEBUG`, `MM6_SCENE4_OFF`);
  routes x-scene4-{reveal,cmap,saucer,wmap,ending}. Verified against the MM4 Rev 1 recomp, every frame:
  cmap1, cmap:1, wmap:0, wmap:3, saucer(+Wily map) pixel-identical from fade-in to the scene's end; ending
  identical except scanline 96 in the credits flight (MM4 writes fine X mid-line). Reveal: timing only (the
  pages differ). stock_regress 168/168 identical.
- Gaps: the saucer's rise parity depends on entity_tick left by Cossack 4 (fixed odd, as the reference run);
  music/sfx ids queued as MM4 but not listened to; face colours are a palette fit, not MM4's exact colours.

## Done (2026-12-12, S4): MM4's endgame stages + flow (WILY4_DESIGN.md work item 1)
- **Numbering** (`mm6_crossover.h`): k 55-58 Cossack 1-4, 59-62 Wily 1-4 (MM4 stages $08-$0F), `MM6X_STAGES` 63;
  helpers `mm6x_is_cossack4 / is_wily4 / is_mm4x`, `mm6x_mm4_stage(k)` (16-23 -> 0-7, 55-62 -> 8-15); alias set 9;
  banks 640-676 (TSA 640+2j, enemies 656+2j, lists 672, CHR 673+; `MM6X_TOTAL_BANKS` 680). Names `cossack1`..
  `cossack4`, `wily4-1`..`wily4-4` (`--mm2-stage`; MM2's `wily4` is unchanged).
- **Converter** (`mm6_crossover4.c`, castle only: the RM stages' paths are untouched): $00 ends the section walk;
  sections after it are placed by a warp (sect -> dest screen) or follow a placed one (C4's $15-$16 detour); the
  boss door pair rule as RM stages (C1-C4, W1, W2: MM6 doors A/B, door 3 = 0, the boss is a list object); W3 and
  W4 have no door (boss = the lone $10 section; W4 = the capsule room). Wily 3's page plan: approach 0-8, hub 9,
  arenas $0A / $0D / $0E-$0F, Wily Machine $0B last (parent table in `sections()`). Up to 16 CHR variants (heap).
  Checkpoints: MM4's (one per stage; W3's at the hub; none in W4). Music: ROM table $3E:$C85B (`mm6_music.c`).
- **Enemies** (`mm6_enemies4x.c`, built at run time from the ROM): MM4 spawn lists of the converted sections; a
  type placed on an RM stage reuses that generated kind (and its AI); others are decoded from MM4's anim data (hp,
  hitbox, contact, buster from MM4's tables; sub-type 0 draws nothing). Index bases KBASE $600 / FBASE $6000 /
  SBASE $10000 (so `Mm2Frame.spr` is 32-bit now) / ABASE $6000 / TBASE $A000. Stand-ins `mm6_boss4x_stub.c`
  (last in `ai4_for`): bosses + parts by MM4 type (list in its header), castle-only enemies, set pieces (inert;
  C3's $45 floors solid). A stage boss's death -> `mm6_wily4_boss_down` -> the clear 90 frames later.
- **Flow** (`mm6_wily4.c`, hooks `mm6.wily4.result` CD84 / `new-stage` CE58 / `loaded` CE29 = 3 new hooks,
  record `mm6.wily4`): MM4 page centre opens with the 8 MM4 RMs (reveal via `mm6_scene4_reveal_frame` once,
  `mm6_scene4_centre_draw`, else text DR.COSSACK CASTLE / CLEAR); START -> the stage reached via C4's Cossack /
  Wily map (`mm6_scene4_begin`); C1-C3 -> Cossack map -> next; C4 -> saucer -> W1; W1-W3 -> Wily map -> next;
  W4 -> castle cleared -> ending (C4) -> MM4 page. Without a scene the next stage loads at once ($F0 = 2).
  MM4's energy rule: every entry refills (nothing kept). EXIT STAGE / game over keep the stage reached and the
  refight mask. Save v13: bytes 29-31 = stages cleared ($AA bits), flags (stage reached 0-2, reveal 6, cleared 7),
  Wily 3 refights ($AC); v1-v12 load. QA: `MM6_WILY4_CLEAR=N` (clear N frames after the stage starts),
  `MM6_WILY4_PAGE=P[@F][,...]` (reload at page P at frame F; hub = Wily 3 page 9), `MM6_WILY4_TRACE=1`.
- **Routes:** `x-cossack4-{1..4}-start`, `x-wily4-{1..4}-start` (stage start, then a page jump into the boss
  room), `x-wily4-hub`, `x-wily4-flow` (centre -> C1 ... W4 -> ending -> MM4 page, 31500 frames), `x-wily4-exit`.
- **Gaps:** every castle boss/part is a stand-in (spawn anim, takes hits); Wily 3's pads/refights (H4); the
  castle-only enemies ($13 $43 $5D $78 $B5 $B9 $C7 $CA $CE) have no AI (generic shootable stand-in); C3's
  autoscroll, W1's $C3 beam platforms, C3's collapsing floors (solid, never fall); castle boss music (RM's $11).

## Done (2026-12-12, D3): the 8 Doc Robots ($68-$6F) on the four Doc stages
- Files: `src/mm6_boss3d.h/.c` (framework: the descending mini figure ($61) and morph, MM3 CHR uploaded
  to sprite tiles $A0-$FF + SP3 from bank $1D tables, bank-$15 anim emulation, MM3 face / homing / div,
  Flash's time stop = player parked at 39:8003 + 27 star sprites, Air's wind push, death, first-Doc exit),
  `src/mm6_boss3d_a.c` (Flash, Wood, Crash, Metal + children), `src/mm6_boss3d_b.c` (Heat, Bubble, Quick,
  Air + children). Written from MM3's bank $04 / $05 code; every table read from the MM3 ROM by address.
  Built on W3a's `mm6_boss3w` (damage rows, 28-frame window, bar, lock, RNG, probe movement, end fight).
- Flow: no boss intro before a Doc stage (MM3 shows none: hook at 3C:80C5). Death = W3a's MM3 boss death
  (`b3w_boss_death`, pieces $5B: decoded from bank $1A for the Doc kinds, tile $CD from the Doc's own
  CHR as in MM3). First Doc (camera screen < $18): the frame after the last piece the player is free and
  the stage music plays again; second: $38, 254 frames, the teleport, stage beaten ($F0 = 1, mm6_wily3.c).
  Shutters (`src/mm6_boss3d_door.c`, all MM3 shutters of the Doc stages: first Doc room in / out, the
  corridor and the second Doc room in; no MM6 doors there): the cells are solid switch cells (`SW_SHUT3`,
  ids shared per picture). At x >= $E5 (MM3 camera_room_transition_right; not out of the first Doc's room
  while a Doc is there) the game freezes (hooks `mm6.boss3d.door-freeze` 3F:E41C, `-anim` 3F:E221) for
  MM3's opening: bank $10 $8000's 4 metatiles (tables $80D3+Y, Y from $AA31/$AA39, tiles $BB00-$BE00 of
  the stage), one per 4 frames; then air, player x $F0, MM6's own scroll; on arrival x >= $18 (MM3's) and
  MM3's closing (bank $10 $8003, $82B0+Y, right tile column), kept drawn. MM6 sound $30 (MM3 $1D).
  Measured in the MM3 recomp (Doc Gemini 16 -> 17, $F8 = 0 before: with 2 load_room maps another bank and
  no event runs): writes at T, +4, +8, +12, scroll T+16..T+79, closing T+80..T+92, free T+97. MM6: the
  same 16 frames each side; its scroll is 128 frames (2 px/f), so free at T+162. Savestate record
  `mm6.boss3d.door`. `MM6_SHUT_TRACE=1`.
  The second Doc is a list object (S3 left him out); the last room has no MM6 door 3 / boss room.
- Buster: 1 a plain shot (HANDOFF "Crossover balance"; `b3w_shot_dmg`), charged as for RMs.
- Weapons deflect test (`mm6_weapons.c` mm2_deflect) asks `mm6_boss3w_routine(slot)` first: the live
  MM3 routine of an endgame boss (Docs: `mm6_boss3d_routine`). It used the kind's spawn routine ($61,
  the intro, Needle row 0), so Needle Cannon was deflected by the first Doc. W3a: add the castle
  bosses there if their live routine differs from the spawn routine.
- Shared edits: `mm6_boss3w.c/.h` (lookup, `mm6_boss3w_routine`, Doc buster), `mm6_boss3x_stub.c`,
  `mm6_enemies3x.c` (second Doc placed; Doc kinds decode bank-$15 anims with MM3's own tile ids + $5B),
  `mm6_enemies.c/.h` (`mm6_enemies_mm3_kind_type`; `en_offscreen` leaves Docs and children to MM3's
  culling), `mm6_weapons.c`, `mm6_crossover.c` (no MM6 doors on Doc stages, their shutters = `SW_SHUT3` cells, v[19]=0 for
  all 3x, frame / register / enable), `mm6_crossover.h` (`SW_SHUT3`), `game.toml` (two door hooks), `CMakeLists.txt`, `mm6_weak.c` k_mm3x rows 0-7, WEAKNESS_CHART.md "Doc Robots".
  Hooks: `mm6.boss3d.boss-show` (0x80C5), `mm6.boss3d.sprites` (0xE1E1).
- RAM: object RAM + stage RAM bytes 0-15 (D3_SR_*; 12-14 are W3a's death bytes once a Doc dies).
- QA: routes `x-doc-<name>-fight` (env `MM6_DOC3_HP=4`). `MM6_ENEMY_TRACE=1`: `[boss3d] ...`.
  Frame compare with the MM3 recomp: `MM6_B3W_TRACE=1 MM6_B3W_SEED=<MM3 $E4-$E7 at bar-full>` +
  `tools/crossover/mm3/m3cmp.py`. MM3 entry: from the stage select POKE $22 stage, $6F, $3C=1 (respawn),
  then $2B room, $2C/$2D 0, $2A $20, $29/$F9/$0380 screen before the Doc, $9E/$9F spawn index, walk
  right (Metal: also $0360=$20, $03C0=$94). Doc spawn index / screen: Flash 35/17, Bubble 61/30, Air 20/10,
  Crash 62/30, Metal 19/11, Quick 36/25, Wood 32/15, Heat 53/25 (stage $AB00 table).
  Result (player standing, invincible): all 8 bodies and all children identical in x, y, anim, state,
  timer, vars, hitbox, facing for 1087-1140 frames from bar-full. What made it so: the routine's entry
  carry (process_sprites' `cpy prg_bank`: `d3_entry_carry`, Quick/Air/Metal RNG), spawns keep the slot's
  old sub-pixels, MM3's renderer culling (x screen / y >= $F0; above the top: kept, Quick's boomerang
  ends after its y move), Heat's fire gone the frame its def 0 shows, Air's landing keeps its x sub.
- Known differences: the mini figure is drawn from the frame after the intro starts (MM6 runs a new
  object next frame; position the same); the bar's 4-frame tick phase is MM6's frame counter ($F3),
  not MM3's $95 (up to 3 frames between landing and the first tick). Wood's shield shows routine $3C
  one frame late in the trace only (MM6 runs it before the body; motion identical). Pieces: 13 of 16
  (W3a); the missing three ($1B/$1D/$1F) are short-lived, so the last-piece frame matches
  (checked by simulation against MM3's run: kill to free 159 frames MM3, 153 MM6 for its kill spot,
  both = last piece + 1). Shutters: MM6's room scroll (128 frames) instead of MM3's 64.

## Done (2026-12-12, W3b): Wily Machine 3 (Wily 5), Gamma (Wily 6) and the in-stage scenes after them
- Files: `src/mm6_boss3w_machine.c` (WM3: controller $82 in slot 8 = the bar, form-1 target $83, legs
  $85/$86/$88/$89, feet poles $84 (behind the BG), body part $87; children as $82 by O_PHASE role: ball $E4,
  bomb $E6, pellets, explosions, the turret's contact box (hitbox $18 at y+24), the scene's figure $EE). The
  512-px BG body (screen $1A of geometry bank $0D) is redrawn each frame into CIRAM $400 as a ring of the 33
  visible columns; layer = 3 bands (stage / line $5E: page row 58 at x = offset / line 174: stage row 22).
  Move handlers h0-h9, firing, form-1 NT patch (`wily_machine_b_nt_data`), refill, form 2, crouch, death
  (BG pals 1-3 black, explosions, colour-0 flash), then the 5.7 auto-walk (pad injection: $40/$42 and the
  derived $99/$9A, slot 8 runs before the player) with the figure, jump, `$F0 = 1` -> Wily map.
  `src/mm6_boss3w_gamma.c` (Gamma $7A in slot 8, one hp; parts $79/$7C/$7D, box $7B, floor objects
  $7E/$7F/$80): BG CHR $6C/$6E written into CHR-RAM $0000 while SR_CHR, the intro fade (bank $12 $AE81 /
  $AE8D), phase 1 (bomb $0C by |dx|, shot pairs $51), hp < 15 -> explosion ring (fixed $D7E9.. velocities,
  as many as MM6's slots hold), the 27-frame slide (top band = screen $04 of bank $11 at y = scroll_y),
  phase 2 (fist $50 at 4.00 every $B5, the $6A floor scroll, head sprite $6B; bands: layer top / line 83
  stage row 83 px / line 160 the hand + spike strip as a ring at x = $6A: each band shows page row = line, as
  MM3 measured line by line; the old 82/158 split drew row 156-157 twice = the stray line), kill zones = MM6 death
  (O_HP = $80, as the Dust press), platform $7F carries (en_push_player by the $6A step); death, Wily falls
  ($EF), the 5.8 debris scene ($7C debris x E0/30/B0/68 every $C0 f, the player parked + hidden under #3,
  fragments, $7D object, string 10 in a text window from line $D0 = layer page rows 26-29 with the font
  tiles of CHR $66/$72 put in tile numbers the stage rows do not use), `$F0 = 1` -> MM3's ending (C3).
- Shared edits (small): `mm6_boss3w.c/.h` (anim lists for $79-$89, `b3w_machine_ai` / `b3w_gamma_ai` in
  the lookup, the two frame calls), `mm6_layer4.c` (layer allowed on MM3 Wily stages), `CMakeLists.txt`
  (2 sources), `mm6_enemies3x.c/.h` + `mm6_enemies.c` (S3 gap 5: rooms over 96 sprite tiles share ids
  and `show_tiles3` writes a drawn frame's tiles again from the MM3 ROM, as MM4/MM5's show_tiles; only
  in such rooms: wily3-5 room 1 (101), wily3-6 room 2 (105)). No new hooks.
- RAM: object RAM; stage RAM 16 bytes on Wily 5 and on Wily 6 (SR_* in each file). Frame hooks run only
  in a frame whose boss AI ran (the stage RAM is the stage's then; a stale byte had put Gamma's CHR into
  Wily 6's first room after a Wily 5 clear).
- Deaths (check_weapon_hit_boss_death): music stop, pieces from the fixed bank's $D7E1/$D7F1/$D801/$D811
  (+ slot; outer ring 3.00, inner 1.50, x/y += speed, gone off 0-255) in MM3's slot priority (13 of 16 fit);
  WM3's entry 0 = the Wily figure $6D rising; Gamma: Wily $EF (4.A3 up, lands K+47 at x $AF). The waits
  (pieces gone -> victory music $38 / $37, 255 f -> scene) count MM3's virtual pieces from the kill point
  (`pieces_time`), not MM6's drawn ones (MM6 lags ~10 %). Gamma keeps the head band (drills) until then.
- Scene timings vs MM3 recomp (Megaman3NESRecomp/build-C3, routes in build-W3b/qa/m3, gdb s_no_flicker=0):
  WM3 kill -> music K+137 at the route's kill point (64,111: turret crouched, +$20) vs K+121 at MM3's
  ($80,$4F); origin = the hit turret's x/y in both (MM3 copies ent_x/ent_y of the boss slot). +16 frames:
  MM6 lag while 13-14 objects are up (MM3 recomp: 0 lag frames there); the waits count logic frames; +256 scene,
  walk, figure, 120 / 80 / 60, jump landing 41 f, 120 -> teleport: all equal. Gamma: music K+129 (MM3 K+129),
  blocks every 64 f after 255, #3 lands +37 (36), $7D +60, reveal +120, text 1 tile / f, launch, teleport: within
  3 f (MM6 lag). Walk length differs with the player's x at the kill.
- QA: `x-wily3-5-fight`, `x-wily3-6-fight` (checkpoint restart in the boss room, player hp held; boss hp
  poked down to shorten them: WM3 target 0 at 3300 + one shot, turret 2 at 4000, 0 at 4600 + jump-shots;
  Gamma 13 at 3600, then phase 2 is killed by real Top Spin contact (env MM6_WPN_BEATEN=1000
  MM6_WPN_EQUIP=13, player placed under the head at 4170: 7 contact hits of 2). Search Snake on the head:
  2 (MM3 row $E9) -- it was deflected before: `mm6_boss3w_routine` now also answers WM3 / Gamma hit boxes
  (b3w_machine_rt / b3w_gamma_rt) for the weapons' deflect test. stock_regress vs build-head/b: 168/168. Traces (`MM6_ENEMY_TRACE=1`): `[wm3]`, `[gamma]`.
- WM3 ring: with an even first column the 33rd column shares its 16-px attribute cell with the first visible
  one; the cell with more non-blank pixels keeps its palette (one free CIRAM page; MM3 has two).
- Gaps: flash phase (MM6 $F3 vs MM3 $95) can be opposite; kill SFX $17 plays on the MM3 driver (as W3a); MM6's own
  walk anim / jump arc / teleport-out are used for the scenes (x forced 1 px/f, landing time equal).

## Done (2026-12-12, W3a): MM3 castle-boss base + Wily 1-3 bosses
- Files: `src/mm6_boss3w.c/.h` (shared base, API published for W3b / D3: MM3 damage rows of bank $0A by
  routine, MM3 window rule, slot-8 bar + fill, input lock, `b3w_end_fight` = rings + MM6's boss-room ending
  3F:F95A, MM3 RNG $E4-$E7 stepped once a frame on 44-54, MM3 probe-config movement, MM3 anim-state helpers),
  `src/mm6_boss3w_kamegoro.c` (Wily 1: Maker $5E in slot 8, turtles / bombs / splashes as $5E children,
  current spawner + currents $5F), `src/mm6_boss3w_devil.c` (Wily 2: eye $81 in slot 8, flying / column
  pieces, eye shot, body contact child; the BG body = two 24-bit masks in stage RAM, one block write a frame
  = MM3's busy-buffer retry, redrawn into CIRAM at frame end by `b3w_devil_frame`), `src/mm6_boss3w_holograph.c`
  (Wily 3: real one $33 in slot 8 + 2 copies + shots). All tables read from the MM3 ROM by bank-$12 label
  address (`tools/crossover/mm3/labels.py` prints them from the disassembly, checks .byte lines vs the ROM).
  Themed rows: `mm6_weak.c` k_mm3x (rows 8-13; 0-7 = Docs, D3), WEAKNESS_CHART.md "MM3 Endgame".
- Shared edits: `CMakeLists.txt` (4 sources), `mm6_enemies.c` (`mm6_boss3w` first in ai3_for's lookup),
  `mm6_enemies3x.c` (`mm6_boss3w_anims`: the fortress kinds' anim ids, bank $15 flag), `mm6_crossover.c`
  (`mm6_boss3w_frame` at frame end on 44-54), `mm6_weak.c/.h`. No new hooks.
- RAM: object RAM only, plus stage RAM bytes 0-7 on Wily 1 / Wily 2 (Wily 2: 0-5 body masks, 6 busy, 7 the
  kind's MM6 type). Note: `init_obj` rewrites O_HP of a child on its first frame (kind hp), so a child's
  data set at spawn must not live in O_HP.
- QA: routes `x-wily3-1-fight` / `-2-fight` / `-3-fight` (boss room restart, hp held, buster bytes poked
  into inboxes; each ends with `[wily3] Wily N clear -> map` and the next Wily stage running).
  `MM6_ENEMY_TRACE=1` prints `[kamegoro] wave N cleared`, `[devil] block ...`, `[boss3w] ...` hits.
- Follow-up (W3a, frame by frame vs the MM3 recomp, build-C3 under gdb `s_no_flicker=0` AND `--widescreen off`:
  its default widescreen keeps entities alive in the margins, so pieces / shots outlive the NES screen):
  - Tools: `MM6_B3W_TRACE=1` (MM3-shaped entity lines + `[b3w] -- bar rng px py fr` frame ends),
    `MM6_B3W_SEED` (MM3's $E4-$E7 on the bar-full frame), `MM6_B3W_SPAWNER` (Wily 1's current spawner, placed
    before the bar from an RNG the seed misses), `tools/crossover/mm3/m3cmp.py MM3.flog MM6.txt --rt .. --keys ..`
    (aligns on the first bar-full frame; compares entity sets slot-free + the RNG).
  - Kamegoro (player held, hp held): routines F0-F4 x/y and the RNG identical for 1543 frames (all 5 waves).
    Fixed: the bar-full frame runs into state 1 (MM3 falls through); a leaping turtle ends its leap once falling
    below y $20 (was inverted); currents spawned into lower slots skip their first run (`b3w_spawned` /
    `b3w_new_child`); carries per §RNG (b3w_rng_adc).
  - Devil: eye / flying / column pieces identical for 1570 frames; shots: x identical, y +-1 (below). Fixed:
    bar-full fall-through, eye anim ticks only while drawn, the eye's timer counts down on a shot frame,
    a child's anim gets the tick MM3's spawn-frame draw gives, the shot aims with b3w_homing (bit-exact).
  - Holograph: figures and shots identical (x, y, shown; incl. warps, RNG) for 2050 frames from the bar.
    MM6 has 14 slots, MM3 16, and MM3's shots aimed above the top live on (y screen -1), so MM6 used to run
    out at 923 frames. Now the shots live in a model of MM3's slots $10-$1F (mm6_boss3w_holograph.c, record
    `mm6.boss3w.holo`, `b3w_holo_register()` from mm6_crossover.c): highest free slot for copies and shots,
    MM3's run order (drive(): each shot in its slot's turn, figures through en_run_now; a shot off the screen
    frees its slot after the frame), sub-pixels left in a slot reused. A shot on the screen is drawn / touched
    by a proxy MM6 object (phase $90, timer = MM3 slot - $10, routine $8F for the deflect test); above the
    top it has none. QA: `MM6_B3W_HOLOSUB` = MM3's $350-$35F + $3B0-$3BF at the restart (32 hex bytes; without
    it the shots start from other sub-pixels: +-1 px, then parts).
  - Deflect test (`mm6_boss3w_routine`): Kamegoro F0-F4, Devil E0/E1/E2/8F, Holograph F5/8F, from live state
    (`en_slot_kind()` in mm6_enemies.c). Checked on the aim routes with MM6_WPN_EQUIP=k, MM6_WPN_BEATEN=bit k-1
    (Needle 100 ... Shadow 8000) and `MM6_WPN_FULL=1` (new QA env, mm6_weapons.c: owned weapons kept full; without
    it Hard's 14 fists are gone at 4707, before the Devil's eye first opens at 5110, so it "never hits"):
    Devil: Hard 6x5 kills, Needle 28 kills, Shadow 10x3 kills, Magnet / Gemini 1 per hit, Top / Snake bounce;
    turtles: Hard 6, Snake 6, Shadow 3, Needle / Magnet / Gemini 1, Spark freezes; Holograph: Snake 4x7 kills,
    Hard 4, Needle / Gemini 1, Shadow 2. Top Spin is contact only (no hits on aim routes).
  - Death (all three, in the base: `b3w_boss_death(o, anim)` + `b3w_dying(o)`): MM3's pieces ($5B, Holograph
    $7A) from the fixed-bank velocity tables, music stop + SFX $17, victory music $38 the frame after the last
    piece is gone, 254 frames, teleport. Holograph killed at MM3's kill frame / position: death 2720, music 2868,
    teleport 3122 in both. W3b's bosses can use it (mm6_boss3w.h).
  - Left as is (explained): shot y +-1 = MM3's stale y_sub of a reused slot (init_child_entity keeps it);
    MM6 drops objects at screen x < 4 (en_offscreen), MM3 keeps them to 0; MM3 draws a lower-slot child in its
    spawn frame, MM6 from the next (the trace sees it at once, the screen one frame later).
  - Holograph hittability: MM3 DOES test visibility (check_sprite_weapon_collision $FB7B and the player
    contact test skip ent_flags bit 2), so hidden figures take no hits and do no contact damage: kept.
  - Spark Shock freezes turtles as MM3's routine $F1 row ($58): `mm6_boss3w_spark_freezes` (mm6_wpn3_spark.c).
  - Wily 1 screen 13: the appearing blocks (bank09 stage_clear_spawner zone 4): pseudo kind `MM6_EN3X_BLOCKS`
    ($D4, placed on page 13 by mm6_enemies3x.c), spawner + blocks in mm6_boss3w_kamegoro.c, tables from bank 9.
    The spawner ticks at frame end (`b3w_blocks_frame`; MM3 runs it in the beam-in, MM6 runs no AI then) and
    resets on READY / the beam (continuation 3B:8DE2-8E09): first group 59 frames after the first beam frame
    in both (MM6 3760 -> 3819, MM3 2527 -> 2586). MM6 spawns at frame end, so a block shows a frame later.
  - Routes `x-wily3-1-aim` / `-2-aim` / `-3-aim`: real buster shots (player position held, B every 8 frames).

## Done (2026-12-12, H3): Wily 4's hub and refights, Break Man's fight, Wily 3's conveyors

- **Wily 4 hub** (`src/mm6_wily3h.c/.h`, model: `mm6_wily2.c`'s Wily 5): MM3's pods ($8A) on pages 6 / 7 / 9
  and the hub's eight (bank $09 $8500 / $8508, skipping beaten bits of the refight mask = S3's save byte 28)
  are drawn as MM3's anim $67 light (sprites at 3F:E1E1) and touched as `teleporter_collision`; a touch
  teleports out (MM6 beam) and reloads Wily 4 at `warp_screen_table` $DE5E's page (`$F0 = 2` trick, HP kept,
  lands without READY). Arenas run the Robot Master as a guest (`mm6_wily3h_guest()`: `mm6_enemies.c`
  `stage_now` / `page_now`, his stage's ticks off; `mm6_crossover_mm2_tile` reads Wily 4's terrain), MM6's
  intro object $93 at his list x, MM3 music $0C. Win: mask bit, music off, large health ($39), the return pod
  at the arrival point -> back to the hub at that pod. Hub exit to page 9 held at x $E8 until all eight;
  dest 2 (page 9) is S3's Wily 4 clear; a death restarts at the hub. Record `mm6.wily3h`. QA:
  `MM6_WILY3_REFIGHT_HP=n`, `MM6_WILY3_TRACE=1`. Route `x-wily3-refights` (all eight, then the clear).
- **Break Man** ($53 variant of the Proto Man AI in `mm6_enemies3_magnet.c`, pseudo type `MM6_EN3X_BREAK`):
  24 hp, buster only (`break_guard`), his anims ($8A/$8C/$8F/$73, MM3's tya quirk kept: wall jump $86, shot
  $85), whistle from the beam (player stunned once standing), music $0C after it, defeat = rise off the top, then Mega Man beams out
  -> S3's Gamma flow. The centre cell now loads him straight from the select (`mm6_wily3_enter` returns 0;
  hook `mm6.wily3h.boss-show` skips 3C:80C5 for him); he starts at x $30. Route `x-break3-fight`
  (death at 2400 restarts the fight; the win -> Gamma -> Wily 1).
- **Wily 3 conveyors** (`src/mm6_set3.c/.h`): pushers $8B-$8D as invisible MM6 solid boxes moving 1 px/f
  (wrapping in their screen, kept on screen by `en_offscreen`), carrying the rider; the three BG strips as a
  second outside owner of `mm6_layer4.c` (`mm6x4_layer_ext2`, up to `MM6X4_EXT_SPLITS` 8; the terrain probe
  skips Blizzard's offset while such splits are armed), scrolled by the pushers' own travel. Route
  `x-wily3-conveyor` (rides a bottom-row platform into the spike wall, as in MM3).
- Hooks: `mm6.wily3h.sprites` (3F:E1E1), `mm6.wily3h.boss-show` (3C:80C5). Shared edits: `mm6_wily3.c`
  (calls into wily3h; Break Man's $51), `mm6_enemies.c` (guest, ticks, `mm6_set3_ai`, pusher off-screen
  rule), `mm6_crossover.c` (guest terrain), `mm6_layer4.c/.h`, `mm6_enemies3x.c` (Break Man anims),
  `CMakeLists.txt`, `game.toml`.
- **Doc Needle's Giant Met** ($57, routine $FC, 12:2136, `mm6_set3.c`): on MM3 screens $15 / $1A the
  object waits for its page, then 65 frames of MM3's progressive fill, then layout $1F of bank $08 is drawn
  into the CIRAM $400 canvas (`mm6_boss2w.h` b2w_canvas_*) and shown by `mm6x4_layer` (doc3 stages now
  accepted; `mm6x4_layer_frame` called from `mm6_set3_frame` for Doc Needle) as MM3's bands: canvas from
  line y - $21, the stage again from line $B0. AI per giant_met_init: up / down 0.5 px/f in y $48-$80,
  timers 240 / [$1E,$3C,$3C,$5A], RNG $E4-$E6 as MM3 (b3w_rng_adc), pellet spread ($6F, routine $0F) or
  three Mets ($1D, routine $6D: fall, bounce facing the player, walk), 30-frame stand. Shots hit only a
  shape-0 box at its x/y (a child object, routine $FC's damage row, hp 10); the body is contact $98
  (shots pass). Death: art gone, three explosions, giant_met_pal_table's 16 colours. State in object RAM
  and `en_stage_ram` 10-12 (no statics). `mm6_enemies3x.c` decodes anims $1D/$6F/$71 for $57. QA
  `MM6_GMET_HP=n`; route `x-docneedle-giantmet` (hp 1: hit at ~3846, death). Explosions play MM3's $71
  once.
- Follow-ups: Break Man shows no boss bar ($0642 stays 0, as MM3: he is no boss slot there); his whistle
  starts at the beam (MM3's cutscene_init runs while the player state is non-zero; MM6 runs no objects
  during the beam, so its 34 frames are counted): he appears 180 frames after Mega Man, as in the MM3
  recomp (was 34 late). Refight arenas now use Wily 4's room BG palette (`mm6_enemies.c` room load; was
  the Robot Master's own stage colours), matching the MM3 recomp shot. `mm6_set3.c`'s armed flag is
  `en_stage_ram()[9]` (saved), no C statics. The pushers' late spawn after a page-9 checkpoint start did
  not reproduce on the current tree (spawned first life, both with and without the off-screen rule); the
  route now plays the first life.
- Checked against the MM3 recomp (2nd pass): Wily 3 strips move 1 px/f each way as MM3's; riding a bottom
  pusher he stands at MM3's height (boxes raised 1 px for it) and reaches the spike wall at the same x;
  MM6's spike check kills 2 frames later (its own wall probe). Break Man: hit -> beam -> gone 40 frames as
  MM3. Mega Man's beam-out is MM6's teleport (38:923A), 10 frames shorter than MM3's warp, and at its end
  MM6 marks the player gone (hp $FF), so his bar shows empty for the ~5 frames before the fade (MM3 keeps
  it). Savestates taken mid-split (Wily 3 at 3330, Giant Met at 3500) reload to identical frames.

## Done (2026-12-12, C3): MM3's endgame cutscenes in MM6's castle-map screen

- Files: `src/mm6_scene3.c/.h` (model of MM3's machine: its RAM, sprite renderer, fades, metatile fill,
  bank $0E text streamer, sound queue, NMI; the Gamma cutscene and the Wily map scripts; the host),
  `src/mm6_scene3_int.h` (engine, protothread `M3_YIELD`), `src/mm6_ending3.c/.h` (the ending, bank $0C).
  Assets read from the MM3 ROM at run time (labels and addresses in the files). API for the castle flow:
  `mm6_scene3_begin(scene, arg)` (1 Gamma, which runs on into the map for Wily 1; 2 map, arg 0-5;
  3 ending, then MM6's select on the MM3 page) and MM6 `$F0 = 4`, as `mm6_ending2_begin`.
- No new hooks: `mm6_scene2.c`'s 3B:BB4C / 3E:C5F6 and `mm6_ending2.c`'s 3E:CDC0 ask scene3 first (enabled
  when MM3 is present). State: savestate record `mm6.scene3` (whole model, fingerprinted by build:
  savestates mid-scene restore and continue pixel-identically).
- MM3's IRQ splits: mode $11 text window = one composite BG pattern table (font tiles renumbered into free
  tile numbers below the line); results scroller ($0F) and wipe ($10) = new outside-owner chain in
  `mm6_layer4.c` (`mm6x4_layer_ext`, splits on MM6's handler $03 like [S]) plus the composite CHR.
- Shared edits: `mm6_music.c/.h` `mm6_music_mm3_scene(id)` (MM3 driver, ids as MM3's queue);
  `mm6_crossover.c` (enable, `mm6_scene3_frame` at frame_end); `CMakeLists.txt`; `nesrecomp`
  `runner/src/mod_savestate.c`: `NES_MOD_MAX_SAVESTATE_HOOKS` 32 -> 64 (the crossover registers 35+
  records: the ones past 32 were silently not saved, `mm6.scene3` among them).
- QA: `MM6_SCENE3=map:N|gamma|ending` (`MM6_SCENE3_AT`, default 2400), routes `x-scene3-map/-gamma/-ending`.
  Verified per frame against the MM3 recomp (`Megaman3NESRecomp/build-C3`, route pokes `$75`/`$74` from
  Needle's stage): maps 0, 3, 5, the whole Gamma cutscene and the ending (EPILOGUE to the last roll call)
  are pixel-identical from the scene's fade-in, except line 64 of the results scroller (MM3 writes its x
  mid-line; ours lands in hblank) and the staff roll's robot-master sprite (the MM3 recomp draws none; ours
  draws it per MM3's code; open). `MM6_SCENE3_OFF=1` disables the module (crossover_regress against the
  same binary with it set: only x-scene3-* and x-wily3-* differ, the scenes playing).
- Gaps: the scene starts from black (MM3 fades the last stage picture: here MM6 did); MM3's 180-frame hold
  before the ending is skipped; the ending ends with a fade where MM3 runs its password screen (bank $0F).
  Not done (5.7 / 5.8, in-stage): Wily 5's auto-walk (player state $14, Break Man slot $1F anims $6C-$6E)
  and the post-Gamma debris scene (state $15, debris $7C/$78/$7D, string 10 in a mode $11 text window):
  both are scripts in the stage arena, not castle-map scenes; the engine here (text, sprites, mode $11
  composite) can be reused for the text window.

## Done (2026-12-12, S3): MM3's endgame foundation (WILY3_DESIGN.md work item 1)
- **Numbering** (`mm6_crossover.h`): k 44-47 Doc Needle / Gemini / Spark / Shadow (MM3 stages $08-$0B), 48 Break
  Man (Hard Man's table bank $03 from room 13 = screen 24 only), 49-54 Wily 1-6 ($0C-$11); `MM6X_STAGES` 55;
  helpers `mm6x_is_doc3 / is_break3 / is_wily3 / is_mm3x`, `mm6x_mm3_stage(k)`, `mm6x_doc3_rm(k)`; alias sets 7
  (44-48) and 8 (49-54); banks 586-639 (TSA 586+2i, enemies 608+2i, lists 630, CHR 632+). Names `docneedle`,
  `docgemini`, `docspark`, `docshadow`, `break3`, `wily3-1`..`wily3-6` (`--mm2-stage`).
- **Converter:** `mm3_rooms()` stops at $FF or a later $00 and starts at `mm3_r0(k)` (Break Man 13); the
  vertical-room trim is for k 8-15 only. Table bank = MM3 stage, geometry bank from the fixed bank's table at
  PRG 0x3C8B9 (Wily 3 and 5 -> $0D). Mid-stage shutters: the last page's column 15 of an exit-$20 room with a
  door pattern is air. Doc Gemini's blocks (switch kind 2, shared like MM4's), Doc Gemini's door A under water,
  Doc Shadow's 3-cell door A. Music: ROM table at PRG 0x3CD0C (`mm6_music.c`). Checkpoints: MM3's $AAF8 list
  moves $0684 (`mm6_wily3_frame`).
- **Enemies** (`mm6_enemies3x.c`, built at run time from the ROM, like MM2 Wily): MM3's spawn lists with the
  existing MM3 AIs; anim/tile ids from `mm6_enemies3x_types.h` (`tools/crossover/mm3/gen_mm3x_types.py`, ids and
  names only). Stub AI `mm6_boss3x_stub.c` (loops its first anim, takes hits) for every endgame boss; a stage
  boss's death (Break Man, Wily 1-6 bosses) ends the stage via `mm6_wily3_boss_down`. Doc stages: the first Doc
  Robot is placed (stub, does not end the stage); the second is recorded (`mm6_en3x_stage_boss`) but not placed:
  MM6's stock boss (Blizzard Man) fights in his room.
- **Flow** (`mm6_wily3.c`, hooks `mm6.wily3.result` CD84 / `new-stage` CE58 / `loaded` CE29, record `mm6.wily3`):
  MM3 page tiers (`mm6_wily3_tier`): all 8 MM3 RMs -> Doc faces in the corners (CHR $74, palette bank $18
  $9D36, read at run time); 4 Docs -> centre BREAK MAN (via MM6's castle map); Break Man -> centre DR.WILY
  CASTLE. Break Man's win: bit 48, all ammo refilled, C3's Gamma scene, Wily 1. Wily clears chain through C3's
  Wily map (ammo kept, HP full); Wily 6 -> ending -> MM3 page. EXIT STAGE keeps the stage reached. Save v12
  (bytes 26-28: Docs + Break bits, Wily stage reached + cleared bit, refights); v1-v11 load. QA:
  `MM6_WILY3_CLEAR=N` forces the clear N frames after any MM3 endgame stage loads; `MM6_WILY3_TRACE=1`.
- **Routes:** `x-doc{needle,gemini,spark,shadow}-{start,boss}`, `x-break3`, `x-wily3-{1..6}-start`
  (gen_crossover_routes.py), `x-wily3-flow` (Docs -> Break Man -> Gamma -> Wily 1), `x-wily3-exit`.
- **Gaps:** every endgame boss is a stub (Docs $68-$6F, Break Man, Yellow Devil, Clone, Kamegoro, Holograph,
  Gamma $79-$89); Wily 4's teleporters ($8A) and refights; Wily 3's conveyors ($8B-$8D); no fortress-approach
  scene before Break Man and no Doc-tier switch scene; a Doc stage's intro is its Robot Master's.

## Done (2026-12-11): MM2's Wily Castle, EXIT STAGE, MM6 W-tank
- **Wily 1-6** converted at run time like the Robot Master stages (TSA 558+2w, map 559+2w, enemies 570+2w, BG
  CHR 582-584, lists 585; banks 586-639 free), MM2's checkpoints, music and enemies. Unlock: all eight MM2
  bosses beaten (PRG override at 3F:F233 opens the centre cell). Flow hooks at 3E:CD84 / CE58 / CE29: a clear
  goes to the Wily map ($F0 = 4 -> CDBD) then straight into the next stage; ammo carries over, refilled only on
  castle entry and on CONTINUE; CONTINUE resumes the stage reached (save byte 19).
- **Scenes:** castle intro and Wily map (pixel-identical to MM2), MM2's ending after Wily 6 (12302/12304 frames
  hash-identical to MM2), which returns to the MM2 select page with "DR. WILY CLEAR" (hook 3E:CDC0).
- **Bosses:** Mecha Dragon (drifting blocks, layer-drawn dragon), Picopico-kun, Guts-Dozer (palette cycling as
  MM2), Boobeam Trap (Crash Bomber; others do nothing), Wily Machine 2 (both forms, refill, shield rules, death
  scene with the fall into Wily 6), Alien (Bubble Lead; others and Time Stopper refill it) with the hologram
  reveal; Big Fish and Wily 6's drippers. **Themed picks** (user, 2026-12-11) on top: one weapon per other game,
  table in WEAKNESS_CHART.md "MM2 Wily Castle"; Boobeam turrets take 2 themed hits, the Alien 1 per themed hit.
  The intro/bar-fill input lock is one helper that parks Mega Man on 39:8000 (savestate record
  `mm6.boss2w.lock`).
- **Wily 5 hub:** 8 capsules with MM2's blinking lights (hook 3F:E1E1), the gate room and the Machine room.
  Wily 5 is 5 pages: 0 hub, 1 gate room ($28), 2 Machine room ($29), 3 ($2A, unused), 4 MM2's shared refight
  arena (screen $19, room $13; user, 2026-12-11). Refights as MM2 (`mm6_wily2.c`): capsule contact by MM2's
  ranges, no READY, the boss drops while he beams in (+15 frames vs MM2's +14), music $0B; the Robot Master is a
  "guest" (`mm6_wily2_guest()`: its kinds, AI and sprite CHR, terrain queries read the arena; Metal's belt off);
  BG colours 9-11 from MM2's palette_color_data (X=2 for Bubble: blue). Bubble's refight is water as MM2's
  player_ground_collision (boss_id 3): the arena's air reads as water during his fight only. Win: death rings,
  MM6's large life item (+10, 250 frames as MM2), the $7D return capsule; back to the won capsule in 10 frames
  (rows/CHR uploads applied at once: hooks `mm6.wily2.rows` / `flush` / `chr` / `beam-pose`). A Wily 1-5 clear
  without a teleport goes black at once (hook 3E:CA3D) as MM2. `x-wily-refights` fights all eight.
- **EXIT STAGE** (user, 2026-12-11): bottom-middle box of the pause menu in every stage, A then "EXIT? PUSH A"
  and A again. Leaves to that game's select page with no death / lives lost; save written. Keeps the Wily
  stage reached, the hub capsules (save v10 byte 20), MM6's own fortress stage (byte 21; MM6 used to skip the
  select while $51 bit 3 was set) and weapon energy (savestate snapshot). MM6's ending (3E:D1F3) clears byte 21:
  checked in a run by `x-mm6-ending` (Wily 4 via EXIT STAGE with $51 = $0F, Wily Machine 6 / Capsule killed by
  poking slot 8's HP $03ED to 1 once per form and shooting, the ending, RESET, CONTINUE -> Mr. X Fortress 1).
  MM6's Wily 3 refight capsules too (save v11 bytes 22-25): MM6 keeps them as map-change bits $0348-$034B
  (39:8F42 after a refight win, 4 bits per capsule; $034C = $FF opens the exit once all are set), which CE58
  clears on every new stage. Taken on leaving Wily 3, put back once when it loads again (also from the save);
  a death keeps MM6's own (CD4C), a game over clears them as in MM6; the ending / a new game forget them.
  `x-exit-mm6-caps` (Blizzard's refight, EXIT, Wily 3 again: his capsule stays closed).
- **MM6 W-tank:** Flame Man ($51 = 3), object 50, page 18, past the oil pit (`k_w_mm6` in `src/mm6_tanks.c`).
- Routes: `x-wily{1..6}-start`, `x-wily{1,2,3,4,6}-boss`, `x-wily4-themed`, `x-wily5-machine`, `x-wily-unlock`,
  `-chain`, `-continue`, `-hub`, `-hub-machine`, `-ending`, `-exit`, `x-exit-stage`, `x-exit-mm6`, `x-mm6-wtank`,
  `x-mm6-ending`, `x-exit-mm6-caps` (second line `# env: ...` sets env for a route; `{save}` in `# args:` is a fresh progress file
  per run, for routes that CONTINUE from the save).
- Checked against MM2's own run (B2, 2026-12-11): the Dragon's phases, bob, aim and breath stream match frame
  by frame (`MM6_B2W_TRACE=1`); Guts-Dozer's Mets use MM2's Wily 3 branch of the $34 AI (`b2w_guts_met`);
  Picopico's erased wall cells stay solid in MM2 too (collision is read from the ROM map).
  The breaths live in a pool outside MM6's slots (state record `mm6.boss2w.dragon`, hooks
  `mm6.boss2w.dragon` / `-full` at 3F:E27A / E283, one hidden $68 proxy object for MM6's contact test), up
  to MM2's 16 slots less the room's other entities (10 in MM2's run, was 7); MM2's lag in the stream is
  modelled from its cycle counts (`overran()`, MM2_WILY.md §3.1) and copied as a frame where nothing
  runs (hook `mm6.boss2w.dragon-lag` skips the object loop 3F:E41C, `-anim` holds the draw pass's anim
  timers at E221; that frame's presses stay new; not while the player is down), so the stream builds one breath every 3 frames as in MM2 and the
  refills land +194 / +313 / +431 frames after the first breath (MM2: +195..198 / +312..315 / +431..432). The dragon and Picopico's robots aim at
  the player's y after his move (`b2w_player_y_now`: MM2 moves him before its enemies). The bar fill is
  frame-counter phased in both games (MM2: 110-113 frames by its phase; MM6: by $F3).
- Wily Machine 2's death scene matches MM2 frame by frame (M2, 2026-12-11): 16-slot explosion pool with MM2's
  RNG and sprite cycling (hooks `mm6.boss2w.machine` / `-full` at E27A / E283), no lag, contact damage and input
  off after the kill as MM2's boss_defeated_sequence, saucer drawn from the kill frame (`en_run_now`). Also fixed:
  the Machine's art (CHR to tile $5C, attributes $27D3+8r: MM2's NMI copiers add $20 / 8 to the address).
- Remaining known differences: the Dragon's lag frames follow MM2's cycle budget but not its sound
  driver's per-note cost (that knife edge is taken every other time); Bubble's refight boss lands at ~+18 (intro floor check under water).

## Done (2026-12-10): known gaps closed, MM5 child damage tables
- Fixed 2026-12-10: MM5 bosses have no contact damage while stunned (`src/mm6_enemies.c` after the AI:
  class 1 -> A, 6 -> 0 while `$0640`; checked on Gravity Man: overlap 5 hp unstunned, 0 stunned).
- Fixed 2026-12-10: ladders while flipped (`src/mm6_gravity5.c`, hooks ladder-in/-no/-y, ltop/-off/-pose).
  This was a progression blocker: Gravity's screen 17 -> 18 shaft is an upside-down ladder (top cell
  under it) that MM5 climbs flipped; also screen 3. Checked with `MM6_GRAV5_QA=1 --mm2-checkpoint
  2440:17`, RIGHT then UP: climbs into screen 18, gets off on its ceiling. Full route with the stage's
  own zones: `tools/crossover/qa/routes/gravity-17-19.route` (expected frames in its header; zone flip on
  17, ladder, spike notch on 18, spike shaft and the $07 unflip on 19, reaches screen 20 at 3918).
- Kept (MM5 does the same): no standing on objects or Rush while flipped.
- Fixed 2026-12-10 (found by the crossover suite): Pharaoh Man never came when entered through the boss
  door. MM6 walks the player in (3F:FA2E, no jumping) until x >= $40 before the intro; Pharaoh's room has a
  step at x $40, so he stopped at $38 forever. New PRG slot 38 (3F:FA3A, `boss_walk_x` in
  `src/mm6_crossover.c`) lowers the stop to the first wall above the floor when the door is at floor level
  (only Pharaoh: $37; Quick Man's room has a step too but its high door drops him over it). Their boss
  routes walk in from the page before, which also tests this.
- Fixed 2026-12-10: a respawn could beam the player into a block. The teleport's floor-test Y (slot 33,
  3F:E092: no floor test at x $80 above it) followed the restart page $0684, but on a reload MM6 may set
  $0684 to another page (respawning on a boss page: the door page) while he beams in on his own; Spark's
  and Pharaoh's x $80 pillars were then passed through, and MM6's crush check (38:8836) killed him (the
  death routine 38:8E62 waits 240 frames, then HP $FF). `mm4_beam` now follows the player's x page $046F,
  and MM3 stages get it too (`mm3_beam_start_y(s, page)`; before, page 0's value on every page).
- Fixed 2026-12-28, the same death at two more places: Cossack 2 starts under a pillar 16 px over the floor (he died unless he
  walked as he landed: now x $98, `mm6x4_start_x`), and MM5 Wily 1's restart before the boss (page 26, set by the boss door) landed
  him in a pocket of the rock over the corridor, life after life (`beam_fits`: the next floor he fits on). Checked with nobody
  touching the controls: every stage's start and a forced restart on every page the games restart on (168); `MM6_STATS_TRACE=1`
  prints each death.
- Fixed 2026-12-10: Wave Man's pipe ride showed a black screen for the 120-frame scroll from page 3 to 4.
  The ride skips MM6's player routine, which holds the camera follow, so a trigger touched at x $79 left the
  camera at $F9 on page 2; MM6's down transition (3E:D7AF) then drew page 4 into the nametable that was mostly
  off screen (x scroll $F9, vertical mirroring). `mm6_ski5_pipe` (`src/mm6_jetski5.c`) now finishes the
  follow as MM6's clamp (3E:DCFE) would when the camera is within $10 of the entrance's page. The rest of
  the ride (second scroll to page 5, exit on the elbow) was right; `x-wave-start` stops there because its
  run-right input can't climb on.
- Checked 2026-12-10 (the Dec 7 fixes, by route): Charge Man's train drops (`x-charge-train10` / `-25`:
  off the car at x $F0, fade, reappears on the next page) and Wave Man's jet-ski run (`x-wave-jetski`:
  both wrapping rooms, the mid-boss, the jump-off, boss room page $1F by ~10600). Expected frames are in
  each route's header; the crossover suite runs them too.
- Fixed 2026-12-10, a progression blocker: Wave Man's bubble lifts (pages 8 -> 9 -> 10, MM5 screens 8-10) could
  not be ridden up, so the stage could not be finished from its start (the suite's routes started past it).
  MM5 scrolls up when the player is above y 8 on a platform ($37: either bubble kind; fixed $CD57) and keeps
  the ridden platform through the scroll ($CE97 / $CEE0); MM6 scrolls up only on a ladder (3E:D5CD / D60E:
  $94 = 4, y < $0B) and deletes every object. `src/mm6_jetski5.c` (hooks `mm6.ski5.up-left` / `-right` and
  `-end`) shows $94 = 4 for that test while he stands on a rising bubble above y 8, and after the scroll
  puts a bubble of the same kind (kind B keeps its pop countdown) under him at the old x
  (`mm6_wave_bubble_ridden` / `_lift` in `src/mm6_enemies5_wave.c`, stage RAM bytes 8-10). The page-9 and
  page-10 spikes make it a hopping climb, as in MM5: `routes/x-wave-bubbles.route` (header lists the hops)
  goes from page 8 to page $12. With `x-wave-shaft` (start -> pipe -> page 5's shaft -> page 8) and
  `x-wave-jetski` (page 13 on) the whole stage is now covered by routes.
- **Up-exit audit (2026-12-10):** every scroll object's climb exit (MM6 kinds 2 / 4) checked against a ladder
  in the page's top row (temporary `MM6X_UPAUDIT` print, not kept). Kind 4 is a climb *back* to a page the
  player fell from, so only kind 2 can block progress; the kind 2 exits with no ladder are all in MM5:
  Gravity pages 3, 5, 18 (falling up in reversed gravity: `x-gravity-climbs` covers 1-6, `gravity-17-19`
  covers 18), Wave 8-9 (bubbles, fixed above) and Gyro 19-20 (lift B). Gyro needed no code change, but is
  tight: on screen 20 he must step out from under the low platform, hop left onto the spiked platform's
  top beside it and walk to MM5's centre gap (x 112-143); holding the right edge dies on row 3's spikes.
  `routes/x-gyro-lift.route` goes page 18 -> 21. All other stages' climbs have ladders.
- **Starting abilities (checked 2026-12-10, no change needed):** in one stage per game (Cut, Heat, Needle,
  Pharaoh, Gravity) Mega Man has Rush Coil at full energy on entry (`owned_by` k 17), slides (Down+A, pose
  $03) and fires MM6's charged shot ($0B after a 100-frame hold); Rush Jet / Marine and the MM2 items stay
  tied to their bosses, as in their games (MM5's Rush Jet comes with Gyro Man).
- MM5 Stone Man's M-tank is on a screen the converter drops (user said leave it).
- **MM5 child damage tables** (`src/mm6_enemies5_shots.h`): play-checked 2026-12-10 (hit_probe sweep of all
  MM5 pages, buster and Napalm Bomb; `hits5` now logs "hit5" lines under `MM6_ENEMY_TRACE`). 12 of 16 child
  types were hit and match their own MM5 rows (e.g. Napalm bubble $25 hurt though spawner $24 is all 0;
  rider $11 takes 3 from Napalm, its carrier's row says 2). The other four were checked 2026-12-10 with
  targeted routes: $39 meteor (`x-star-meteor`), $1A bomb (`x-charge-bomb`), $14 bomb (`x-crystal-bomb`), each
  killed by one buster shot as their MM5 hp says; $65 turret shot by `x-wave-jetski`'s trace.

## Weapons and the stages of other games (issue 8, 2026-12-27)
The user's list; Flame Man's oil and Magma Man's lava were left out by choice.
- **Hard Knuckle's walls.** MM3's castle has eight ($5D: Wily 1 pages 8 and 9, Wily 3 pages 1 and 11); they were missing. Now objects
  (`wall3` in `src/mm6_set3.c`: solid, every shot bounces off). Hard Knuckle breaks them and MM2's Crash Bomber walls
  (`mm6_crossover_fist_blast`), every explosive weapon breaks both (`mm6_crossover_crash_blast`). MM3's code compares the shot's anim
  with $AC and $AF: both are the fist (the disassembly's comment calls $AF Shadow Blade, whose anim is $9E). None stands on the way
  through (walked in Wily 1; in Wily 3 a recorded playthrough passes them all by): the rooms go on by their ladders, and the gap on
  page 8 takes a slide (Bass: his dash).
- **Ice** (terrain $0D, `src/mm6_cells.c`; Blizzard Man pages 3 and 9, Wily 2 pages 4 and 18, no other): Atomic Fire, Pharaoh Shot, Napalm Bomb's blast, Fire Storm, Magma Bazooka and Solar Blaze melt
  it as Flame Blast does; their shots go on, so one can melt a whole row.
- **Boxes** (terrain $0B, and the tall $1B in Mr. X 1): Super Arm lifts and throws them. The picture is made from the box's own tiles for the
  sprites, in the sprite palette nearest to its colours, so some change colour in the hand. A box with 16 different tiles has two alike
  made one (the weapon has 15). While a box is out the menu and L / R stay shut, as MM1 has it for a Guts block.
- **MM1's Guts blocks** break under Power Mega Man's punch too (asked for after 0.98.2; all 46: Cut, Elec and Guts Man, Wily 1, 3 and 4).
  MM6's rules for its boxes: only the fully charged punch (shot byte $14), where its middle is, each frame it is out (hook
  `mm6.wpn.punch` at 38:8D4F, `wpn1_guts_punch` in `src/mm6_wpn1_arm.c`); it becomes the explosion $7A, with MM1's sound $17. The block is
  gone until the stage is entered again, as when Super Arm lifts it. The Magnet Beam in Elec Man's stage can so be reached without
  Super Arm, as with the Thunder Beam.
- **Fire Man's pillars** freeze for Concrete Shot, Chill Spike and Blizzard Attack too (`cold_weapon` in `src/mm6_gimmick1.c`).
- QA: `MM6_CRASH_TRACE=1` (walls), `MM6_CELL_TRACE=1` (ice, boxes).

## Save states (F7) and the cartridge image

The engine refuses a state whose cartridge image is another ("save state of another program"), and stages, colour rows and patches are part of that image. So a
change to stage data makes every older F7 state useless, in all stages: it happened between 0.98.1 and 0.98.2, and again with issue 17 (after 0.98.5). Saved
games (`saves`, the CONTINUE slots) are not touched. Say so in the release notes.

## Belts (issue 15, 2026-12-27)
- A stage's belts work only with MM6's tile remap row 2 (slot byte 34, `install_all` in `mm6_crossover.c`). The stages were listed by hand, and Enker's,
  Ballade's, MM5's Dark Man 2, Wily 1 and Wily 2 were not in the list: no belt moved him, and on a left belt (raw type 9, MM6's foreground in row 0) he was
  drawn behind the BG. `has_belts` now finds them in the map. MM5's run at 0.5 px/f, MM2's and MM10's at 1.
- A belt is solid for everybody else in every stage (`mm6_crossover_mm2_tile`), not only in Wily 2 (MM10) and Endless: Enker's Sniper Joe stood in his belt.
  Solar Man's vent flames end at the belts too (the map marks them solid).
- QA: `--mm2-checkpoint FRAME:PAGE` takes effect at the next death (`POKE 03E5 80` some frames later).

## Issues 40 to 46 and the cut rooms (2026-12-29)
- **No room is left out any more** (user). Two were, for MM6's 32 pages: Pharaoh Man's way to the Balloon (screens 7-10) and Stone Man's two side rooms
  (screens 16 and 27). Both stages now have two map parts (`L->split[0]`, `MM6X_PARTS45`; the cartridge is 4 banks longer). `MM6X_LAYOUT=1` prints
  "dropped 0" for every stage. The Balloon lies at the end of its way (`MM6_TANK_BALLOON`; Pharaoh Man still gives it too), Stone Man's screen 16 holds a
  seventh M-tank. Who takes the Balloon is sent back (issue 77). The way there is one-way again, as in MM4 (issue 84, last section). Saved tank numbers stay valid (`late_page`, keys $70 and up).
- `mm6_endnes_data.h`: the pages of Pharaoh Man's and Stone Man's Endless pieces were shifted by hand. New traces are needed before `endless_cut.py` is run again.
- **40** Jewel Man's spiders stuck. **42** a ladder that starts in the top row let him go (Stone Man). **43** Stone Man's walls break under buster shots (`mm6x5_wall`).
- **41** Bass's bounced shot had MM6's picture: a shot that bounced has class 0 (`mm6_bass_shot_tile`).
- **44** Galaxy Man's catcher only carries, as in MM9. (The first fix was not enough: its touch, damage 0, still played MM6's hurt pose and threw him
  back, and it took his jump. Since the second fix, same day, `mm6_en9x_no_hurt` in `on_hurt` leaves the touch out, and only walking, turning, sliding and
  ladders are blocked, MM9's `$800B63C4` with 1, 2, 4, 8.)
- **45** L / R turn the pages of the options and of the stage select (`mm6_host_page_turn`). The pause menu had them already.
- **46** The missiles of Ring Man's hippo cleared their inbox before they looked at it. Standing on Spark Man's junk blocks hurt: MM6 stands him 1 px into a
  solid object, so MM3's contact height 28 has to be 27. The elephant pulled him along a ladder; MM9 moves a climber up and down only (state 6, $800AD920).
  Concrete Man's last pit (pages 19-21): the blocks' speed is MM9's, but the jump to the last one was harder than there. MM9 lands him on a moving solid
  whenever his feet were over it a frame ago (`$800B8794`), by however little of its edge; MM6 pushes him off sideways when he is less over it than he has
  fallen into it. `on_platform` + `mm6_en9x_lands`: from the middle of the rising block he now has frames 3500-3521 of the ride for his jump, before
  3506-3515. MM9 also has no top edge: his way above the picture is counted (`s_sky`, hook 38:8EF7 `mm6.mm9.sky`, both players, in save states).
  Not changed: Blade Man's seesaw (as in the original). Not reproduced: Air Man's garbled "imp" after a charged shot
  (Petit Goblin and Kaminari Goro tried, 4:3, 16:9, no flicker, Proto Man).

## Issues 47 to 49 (2026-12-29)
- **47** A ladder of two cells (Slash Man's page 5, the only one he climbs from below) let him go: his chest was in its top cell while his feet hung under
  its end, and MM6 takes any "top" for his feet's. `on_ladder_short` (`mm6_crossover9.c`, hook 38:8391): a top at his chest is a ladder. Every added stage.
- **48** MM7's tall rooms scroll up and down: "Tall rooms" below. Before that only Shade Man's page 8 was changed (it goes up from under the ladder, x 184 on).
- **49** The letter plates R, U, S, H (user): one object (`T_CM_PLATE7`, `mm6_e7_shared.h`) where the demake has them: Burst page 24, Cloud 20, Junk 9, Freeze 13.
  Each once a save, shared by all characters, not in an Endless; `mm6_weapons_mm7_plates`, save version 35 (file byte 414). The pause menu's items side shows them
  on its last row (`rush_plates`, `mm6_weapons.c`; BG tiles $94-$97). All four give the Super Adapter, a fourth figure in the menu's top row: `mm7/SUPER_ADAPTER.md`. QA: `MM6_WPN_PLATES=F` (bits R U S H).

## Issue 69: Proto Man and Bass on Wave Man's jet ski (2026-12-29)
- MM5 has one picture of it, with Mega Man. For the two others `mm6_ski5_picture` (`mm6_jetski5.c`) puts one together for each of MM5's frames: the ski's own sprites
  (row 3 of the player's MM5 file), the head of the character's standing picture (Proto Man's sheet with its scarf moving, MM10's Bass), and a new body from
  the letter maps `k_proto` and `k_bass`. The maps were made with PixelLab (its picture of each on the ski, MM5's frame and the character as references), then by
  hand. Only the maps are in the source.
- `mm6_view_ride` hands the picture to `mm6_view.c` (`Mm6ProtoBody.who` = `MM6_BODY_RIDE`); the OAM keeps MM5's sprites, so play and online play are as before.
  His colours are his body's: weapon, charge and fades follow. The ski's are the console's row 3.
- With it: ski and rider were gone while the screen scrolled into a water room (about 120 frames, Mega Man too). The bit that hides MM6's sprite is cleared by his update,
  which stands in a scroll, and was then taken for MM6's blink (`s_drawn`).
- In split view Mega Man's ski was missing: issue 74, below.

## Issues 67, 68, 70, 74, 75: Mega Man 5 (2026-12-29)
- **67** Star Man's stage is made of MM6's water cells for MM5's low gravity only (`mm5_cell_type`). MM6's bubble (38:$89DC) and splash (38:$89BA) are not made
  there (`mm6.water.bubble`, `mm6.water.splash`, two new hooks); every other water stage keeps them.
- **68** In the pipe Proto Man and Bass show their own jump: `RIDE_PIPE` in `mm6_ski5_picture`, behind the background, turned as he is. The OAM keeps MM5's sprites.
- **70** During the intro slot 8 holds MM6's object $93, so the boss's own AI, which puts a frame's tiles in where frames share places (`show_tiles`), does not run
  yet. `intro_tiles` does it in the NMI (3E:$C02E), with the sprites: in the sprite pass before it, each change of pose had one garbled frame. All of MM5's
  Robot Masters but Star Man were garbled; MM4's share no places.
- **74** `panel_scene` drew the objects' list only. It now also draws the sprites that are nobody's (owner 255: the ski, the pipe) and no meter, in the console's order.
- **75** Room changes in every MM5 stage, as MM4's (issue 55): the next room's record before the scroll ($F32D), the list's colour commands after it, as the
  spawn engine that runs them (1B:$988A) is called in play only (1E:$DED1). With it: at the next change of Wave Man's stage the sky turned into green pipes.
- Known, as before: in a fight, `show_tiles` runs a frame before the sprites are sent, so in the plain 4:3 picture as Mega Man a change of pose can show one garbled
  frame where frames share places (Wave Man). The mod's own drawing (widescreen, no flicker, the other characters) keeps the tiles of the picture's start.

## Issues 54, 55, 64: Mega Man 4 (2026-12-29)
- **54** The Wire lies in its room again (Dive Man's page 25, under the pit past the second Moby, page 18): `MM6_TANK_WIRE`, as the Balloon; Dive Man still
  gives it too. Its saved number is $70 (`late_one` in `mm6_crossover.c`), so the numbers of the stage's other tanks stay valid. As in MM4 there is no way
  back up ($B540 has the drop only): the Wire sends him back to page 14 (issue 77). The Wire's hook catches on spikes as MM4's does (they have its
  solid bit) and pulls him in (`wpn_spike`, `mm6_wpn4_wire.c`); this holds in every stage.
- **55** Room changes in every MM4 stage: the next section's colours and tiles come before the scroll (MM4's L_CEE1), its list's colour commands after it
  (`mm6x4_frame`, `scroll` / `next`). MM6's page is the next one from the start of a scroll up or down, sideways only at the end. A Moby lies in its room's
  map, unseen in the water's colour until it appears; the drop into the water ran page 14's flashing colours on the girders above.
- **64** Toad Man's small birds enter at the edge of the wide picture (`en_sides`), behind the big one, which wakes there too; from the left at 4 px, or
  `en_offscreen` takes them away at once. The waterfall's pull leaves him alone once he stands: MM6 stops him on the floor (38:$8108), waits a frame and only
  then looks whether his y speed is 0 (38:$8146). Anything that adds to his y speed every frame has to mind that.
- Tests: holding his energy (`HOLD 03E5`) without bit 7 draws a black bar at x 24 and keeps the pause menu black. Not a fault of the game.

## Tall rooms: MM7's rooms that are higher than the picture (issue 48, 2026-12-29)
They scroll up and down as in Rockman 7 FC, with its rule for the picture ($459094; `mm6_tall.c`, `step`). The table is `k_room` (15 rooms besides Burst Man's shaft).
- **The window.** While the camera is in such a room, MM6's page is a window on it, 16 rows of cells from any row on. When the picture passes a cell, every object's y moves by 16
  the other way (and its page), so MM6's code, weapons and enemies go on as they are. The last 0-15 px are only the picture's: the objects stand higher while the sprites are made
  (3E:D1D4 to D1F2). At the room's top and bottom the window is a page's own rows, and the ways out are MM6's as ever. `mm6_tall.h` says which coordinates are whose.
- **What has to translate**: whatever compares an object's page and y with a place of the stage (`mm6_tall_at`, `mm6_tall_from`), what remembers a height (`mm6_tall_keep`, `mm6_tall_kept`),
  and what draws beside the sprites (`mm6_tall_low`, `mm6_tall_look`, `mm6_tall_show`). New code for MM7's stages has to do the same.
- **The picture** is drawn from the stage's data (`mm6_world_tall`), in 4:3 too; the nametable stays behind. A cell drawn over the map goes through `mm6_tall_put`.
  Room changes into and out of such a room are drawn the same way (`mm6_world_turn`), each room with its own tiles.
- **Two players**: the rooms stay pages there, as before (two people can be further apart than the picture is high).
- **Save states**: record `mm6.tall`, only while such a room is on. Wily 2's list of things grew by one, so older states of that stage do not fit.
- **Endless**: a teleporter in a tall room (Burst page 13, Turbo 23, Shade 9) is touched and drawn at its place in the room (`him`, `gate_x` in `mm6_endnes.c`).
- **QA**: `MM6_TALL_TRACE=1` prints page, row and pixels each frame.

## Issue 39: the stage select froze after choosing a boss

The slide button (V, B on a controller) is Down + A in one frame, on the select too. 3F:F13E looks at the directions first and never sees an A pressed with one, but the look's choosing effect had begun and then waited for MM6's fade for ever (`C_OUT` in `mm6_sellook.c`). `select_input` (`mm6_select.c`) now drops the direction when a playable cell is confirmed. A direction that turns the page still wins over the A.

## Issues 35 to 37 (2026-12-28)
- Widescreen shows up to 85 px of the next room at each side, but MM1's enemy tiles were loaded only when the camera's own room changed: Guts Man's Bunbys
  came in garbled. `edge_rooms` (`mm6_enemies.c`) loads the edge rooms' tiles early, only where the current room has none of its own in that place.
- Guts Man's lifts were hidden from x $F8 of the 256 px picture on; now from the wide picture's edge (`mm6_gimmick1.c`).
- MM6's boss intro (3C:80C5) is skipped for every MM1 castle stage (`on_boss_show`, `mm6_wily1.c`). $51 is 0 there, which is Blizzard Man. The old test of
  $0684 failed when a restart page was left over from the stage before.
- The magenta Sniper Joe was never reproduced. `mm6x1_frame` only sets a room's sprite colours again when something else changed them; `MM6X1_TRACE=1`
  prints "sprite colours set anew" when it does. On the six Robot Masters' routes it never fires.

## Done (2026-12-09)
- **Elec Man's floor (e189045).** The floor's ladder cells (MM1 override record 18, type 1) are switch group
  `SW_ELEC_FLOOR` (8) in `src/mm6_crossover.c`: ladder for the climb-in, solid once `elec_room`
  (`src/mm6_crossover1.c`) has drawn the last door entry, back to ladder off the boss page. MM6's boss intro object
  `$93` waits in `on_object` (`src/mm6_enemies.c`) until `mm6x1_elec_floor_closed()`, with the pad cleared meanwhile
  (MM1's world freeze), so Elec Man drops in after the floor closes. The restart page after dying to Elec Man is
  checkpoint 2 (page 20), not the open ladder shaft (that softlocked). Test: `tools/crossover/qa/routes/elec-floor.route`.
- **Small MM1 gaps (076db60).** Ice Slasher's freeze also writes MM1's shot hit (`src/mm6_wpn1_ice.c`); Super Arm's
  `in_front` (`src/mm6_wpn1_arm.c`) also probes at x +-12 for MM6's wider body. Gabyoall passing a standing
  same-floor shot is MM1's own behaviour (checked against the MM1 oracle). Checked working: Sniper Joe's shield clank,
  Crazy Razy from the left.
- **MM1 polish pass, MM5 child damage tables, Gyro Man's blades behind the BG** (e189045): see the commit message.
- **macOS app** (4e0aadf and later): see "Build, run, test".

## Issues 50, 56, 60, 65, 72 (2026-12-29)
- **56** Mega Man 2's eight stages, its Wily 1 to 4 and Mega Man 3's eight had no restart pages. They use the games' own lists (MM2 `$BB06`, landing heights `$BB00`; MM3 `$AAF8`).
- **50, 72 shields** MM6 compares the side a shot comes from with `$03CE`; the other games' enemies keep another value there. Hook `mm6.enemy.shield` (38:90BC) compares with the
  way they face. **60** MM2's objects that hurt but can't be shot have class `$D` (`en_unshootable`): shots pass them. `MM6_ENEMY_TRACE=1` prints every shield decision.
- **72, Mega Man's own size** MM6's pass of Mega Man over the objects (38:8EB9) leaves X at the class of the one he touched (8ED1), and 3F:ECF5 reads his size from `$059A,X`: for
  the rest of the pass he is as large as the object in that slot. Seen only while he blinks: a solid thing he was not near pushed him into the floor. Hook `mm6.enemy.own-box`
  (38:8EDF) in the imported stages; MM6's own keep it. (`$05C8.$05B1` of slot 0 is his speed up and down, not his running speed; that is `$14C`.)
- **65 Belts** The belt of a treadmill is in Sheep Man's map, of solid blocks; the object is only its picture, hidden while it stands (16 sprites). A belt carries him at `$14C`, not
  MM10's `$160`. That he runs on a little after he stops is MM10's own (`$80108AFC`).
- **65 Cells at the edge** With a nametable that wraps, a 16 px cell can be half the next page's: `en_cell_parts` says what of it is there. MM6 sends the colours in `$0300` with every
  new column, so a changed cell has to be put there too (`en_cell_colours`).
- **65 Wide picture** Items the mod puts into the OAM itself (screws, Balloon, Wire, tank letters) only have 8 bits of x: `mm6_shop_aside` / `mm6_tanks_aside` give those beside the
  console's 256 px to `mm6_sprites_capture`.
- `k_type` in `mm6_enemies9x.c` (`cy`, `free`, sizes) is part of the cartridge image: a change there makes older F7 states useless, as stage data does.
- Open: where another block stands right above one that vanished, MM10 shows the wall in shadow (`$130`), we don't (105 places in Sheep Man's stage, 126 in Wily 1).

## Issues 44, 46, 51, 53, 57, 58 (2026-12-29)
- **53 One black frame** when a full charge was let go in Air, Dive and Ring Man's stages (any sky that is not black). MM6's colour packets for the buster write black to `$0370`,
  and `$3F10` is the backdrop's mirror and is sent last. `on_frame` puts that right, but the packet comes after it. Hook `mm6.enemy.backdrop` (end of the packet loader, 3E:CA32) sets
  `$0370` = `$0360` in the other games' stages; `mm6_enemies_backdrop()` gives the colour to the code in `mm6_host.c` that sends player colours itself (two players, jet ski).
- **57 Quick Man's beams** were 8 px thick, MM2's are 16: its NMI writes a second row of tiles below the first. In widescreen they began in mid-air at the console's edge:
  `beamed()` in `mm6_world.c` draws them on to the edge of the picture once both outer columns are beam.
- **51 Pictures cut off below** MM9 / MM10 bosses are cut into sprites from a canvas of 80 rows with only 8 below the origin. What hung lower was lost: Galaxy Man's open hole, Blade
  Man's legs, the dragon's jaw, the stone head's chin, Tornado Man's tornadoes and others. `make_master` and `make_concrete` now move such a picture up on the canvas and its sprites down
  again. `MM6X_DEBUG=1` prints "rows below the canvas". The offsets are in the cartridge image: **F7 states of 0.99.3 and older do not load any more.**
- **58 Select pages** `SelPic.arrow_y` puts the page arrows on the title's line (page 10); page 9 has MEGA MAN 9 at the top, and MM9's bar keeps STAGE [shop] SELECT.
- **44 Galaxy Man's catcher** MM9 (`$8004B274`) shuts off walking, turning, sliding and ladders while it carries him, not jumping or shooting. Its touch had class 1 with damage 0: MM6
  then shows him hurt, over and over, and he can't be hurt meanwhile, so the spikes at the end of the ride killed only once it let go. Now they kill at once and a jump clears them (page 10).
  Fixed on both machines at once; merged: class 1 stays, so that Top Spin still hits it (it skips class `$A`), and `mm6_en9x_no_hurt` in `on_hurt` leaves the touch out.
  Class 1 with damage 0 is still used by Blade Man's fort, the balls of Wily 1, Commando Man's parachutes and Nitro Man's lamp (nobody has reported those).
- **46 Concrete Man's rising blocks** move as in MM9 (`$800CBCB8`: `$180`, + `$20` a frame, at most `$5C0`, gone 8 px outside the view), and one overtakes a jump made low down there too.
  The landing on the last one was harder than in MM9: see "Issues 40 to 46" (`mm6_en9x_lands`, `s_sky`).

## Issue 77: Dive Man's stage (2026-12-29)
- **Hit by nothing** (widescreen) The touch test (3F:F726) looks at the low byte of the x distance, and equal to both half widths together is a touch. `far_apart` (`mm6_wide.c`) kept
  things a screen away from that, but not one exactly at the limit (274 px: a fish after the second Moby). In x it is `>` now, in y it stays `>=`. `MM6_ENEMY_TRACE=1` prints what hurts him.
- **Colours, spikes not drawn** They were built anew after the pause menu and a restart, page by page: Dive Man's 21-25 are the Wire's side room (screens 25-29), and its set was carried to
  26 and 27. The menu now gives back the colours he had; a restart leaves side rooms out and runs the list's colour commands of the way there. In nearly every MM4 stage a pause could change colours.
- **A way right to a page that is not the next one** (Dive Man 20 to 26, Cossack 4's 17 to 12, Wily 4's 5 to 7) MM6 scrolls there with the camera on the page *before the new one*, where
  he is not. `mm6x4_passage` gives the page he leaves. Colours go by it, and so does the wide picture, which showed the side room beside him (`s_from`, `s_skip` in `mm6_world.c`: while it
  draws, the pages go on from the one he leaves). Anything else that takes `$57` for "the page he is on" has to mind that.
- An exit record in 39:82EB's lists is 3 bytes, or 4 with a page (bit 7 set). `room_at` skips the fourth and takes a way right as "joined" only if it leads to the next page.
- **Sky over the moving water** (widescreen) Its lines come from a second screen ($1E); the sides took the stage's rows at that height (`mm6x4_layer_repeats`, `sky`).
- **Balloon and Wire send him back** as in MM4 (3B:BC66, 3C:8775): jingle $3A, 255 frames, beam-out, restart at page 18 / 14 with no life lost (`send_back`, `mm6_tanks.c`; `en_stage_ram`
  11-13, so in the F7 states). `$F0` = 2 with `$0684` set is that restart. They lie there again on every visit, as in MM4: MM6's mark for a taken item ($0650) is cleared.
- Tests in 4:3 and wide, Proto Man, Bass, two players, on the MacBook only.

## Issues 83 and 84: Pharaoh Man's stage (2026-12-29)
- **83, slide without end:** quicksand is a solid cell, and at a slide's end MM6 looks for a ceiling over his head (38:8312, 38:8329): sunk in deep enough he
  had one, and slid until he died. `on_room` (`mm6_enemies4_pharaoh.c`) takes sand out of that probe. MM10's Commando Man had the same (`cm_room`; not read
  from MM10's code). Works for Proto Man, Bass and two players.
- **83, doubled blocks beside the picture (widescreen) and 84, the odd way to the Balloon:** 0.99.1 joined the Balloon's way (pages 7-10) to the first room
  so that he could walk back. A page with flags 3 in the middle of a room makes `bounds()` (`mm6_world.c`) fail, and the sides repeated the middle picture. Now
  MM4's own one-way screen change (exit kind 5 on page 6); the Balloon sends him back. `mm6_side_cam` is for Stone Man only.
- **84, the Balloon as a platform:** he stood 7 px above it. Its frames are drawn 6 px under the object (was 13; `DY` in `gen_weapon_data.py` **and** in
  `mm6_wpn4_balloon.c`), so his feet are on it as in MM4 while he rides.
- **Endless:** the Balloon and Dive Man's Wire ended the run (their restart counted as a death); now they take him on to the next piece
  (`mm6_endnes_go_on`). And the camera stood still in every piece that begins in the middle of a room, when it was a run's first: MM6 sets $71
  (1 right, 2 left) at a room's first and last page only. `mm6_endnes_stage_begin` sets it to 1; the room's own objects still set theirs.
  21 such pieces in the Robot Master stages of MM1, MM4 and MM5 alone, all run in old and new.
- F7 states of 0.99.4 do not load (the cartridge image changed).
- `gen_weapon_data.py` needs `mm7fc-files` beside the repository's folder.

## Issue 52: Mega Man 1's stages (2026-12-29)
- **He hung above Bomb Man's arena:** hit on the ladder just before he fell in, his state is 4 (hurt), and `intro_waits` (`mm6_enemies.c`) knew only the
  ladder (3) and the air (7): the boss's intro began and held him where he was. Hurt counts as "not landed" now.
- **Bass, and Mega Man without his helmet, ran on the spot while an energy item filled a bar:** the item's object holds the whole loop, but their pictures
  have clocks of their own (`S.tick`, `H.tick` in `mm6_bass.c`). They stop when an item (types $38, $39, $49, $4A) has the loop and the player's code did not run.
- **The Big Eye of Guts Man's shaft turned from green to blue:** a new room's sprite colours were written, not sent (`$46`), so they came with the next
  upload, whatever asked for it. Sent at once now (`mm6x1_frame`); its colour is blue from the start, as MM1's record says. For all of MM1's stages.
- **As in MM1, left alone:** the Sniper Joe that leaps after him into a gap (05:$B054), the title without music.
- **Not reproduced:** the large pellet's doubled sound (one blip every 8 frames, as 05:$947F), states that do not load in Bomb Man's fight, a state's late picture.

## Issues 78, 79, 81, 82: Mega Man 2's stages (2026-12-29)
Measured in the original (fceux) first; the two reports about jumping and shooting are right only in part.
- **78, Atomic Chicken:** in MM2 it reads the tiles, hops, moves, and gravity comes last. Ours had gravity first: a hop of 46 px instead of 50, down 2 frames
  early, and MM6's touch box is wider than MM2's (now its own, `mm2_out_of_reach`). A player who walks and stops for it is cleared if he stops within
  a window of 16 frames, as in MM2 (was 7). One who stands still from before it appears is hit in MM2 as well: left alone.
- **79, Fly Boys:** lava and spikes are solid for MM2's enemies (`stops` in `en_move_terrain`, every MM2 stage): they land on the lava and take off again.
- **79, Springer:** the buster does 0 to it, and MM2 reflects such a shot. `on_meets` (hook `mm6.enemy.meets`, 38:8FE9) shows MM6 a shield for shots of
  class $11-$13. MM2's own 0-damage weapons bounced already (`mm2_deflect`).
- **79, appearing blocks:** no more push to the side. His feet in the cell while he falls: he lands on top. Only his body in it: he stays there and it is not
  solid for him until he is out (`block_meets`; `O_AUX` holds a bit for each player, read in `on_platform`). In MM2 he can only walk out; here he can jump out too.
- **81, Anko:** its body is background, so the wide sides showed it before its eye, lantern and colours were there; those three kinds now come with it
  (`side_kind`). Its body (kind $10) is a shield for every weapon; the lantern ($0F) takes damage as before.
- **82, Bubble Man:** MM2 asks "is he level with me?" after his move, ours asked before it: a burst of four at every start. Now only when Mega Man is about
  137 px or more away, as in MM2. **The one shot just before he lands is MM2's own**: 2 frames before the floor, every time Mega Man stands on it.
- `MM6_ENEMY_TRACE=2` logs every object in every frame (place, speed, phase, timer).
- F7 states made since issues 83 and 84 load; those of 0.99.4 do not (see there).

## Issues 86, 90 and 91: Mega Man 3's Met, junk block and Shadow Blade (2026-12-29)
- **91, the junk block shut him in** (`junk_contact` in `mm6_enemies.c`, called from the existing hook `mm6.enemy.oneway`, 38:8F96): MM6's handler for solid things pushes
  him down when the block's centre is above him, into the floor, and there he stayed. MM3 lifts him through it, 8 px a frame (`check_platform_vertical`,
  `platform_push_y_up`), or puts him aside by 8 px at most. Not as in MM3: on the second block of a stack his head would be in the chute, where MM6 lets him neither walk
  nor live through a jump; without room above he goes aside. Spark Man pages 16 and 17, Doc Spark pages 21 to 23.
- **90, nothing hurt the junk block from close by** (same function): the shots' pass comes before the player's, and his contact wrote $20 / $40 over the shot's byte in the
  inbox (`$056C`). For every weapon, not only the Shadow Blade, and for the other thing that is solid and can be shot (class 9): the Surprise Box. The byte stays now.
- **90, the Shadow Blade flies on:** its guard (`no_pierce`) held in all of some 280 hits on targets with hp 0 (MM2's enemies and MM6's own), with all three characters, widescreen
  and two players. What it did fly through: the blasts of Potton's bomb (Copipi) and Komasaburo's tops (fate 6: class 1 with hp $FF, and `hp + 1` wraps to 0). In MM3 they
  are routine $00, damage 0 in every table: shots bounce off. Class 6 now, for every weapon.
- **86, the Met's bullets stopped his shots:** MM3's flags $8B hurt him and let shots pass; ours was shootable. `en_unshootable` now. All other parts MM3's enemies throw were compared
  with `ent_hitbox` in the disassembly: right already.

## Issue 85: Napalm Man's stage (2026-12-29)
Six points; the garbled Napalm Man (issue 70) and the demo's bombs flying up (issue 61) were fixed in v0.99.4 already and are right in this build too. The other four:
- **Yudon ($59)** The cave's first room (screens 16-18) needs 119 sprite tiles, 96 fit, and only a kind placed once in a room shared ids frame by frame.
  `gen_enemy_data.py` now does that for kinds whose places are 288 px or more apart too (`apart`): 69 at once. Only Napalm Man's data changed. In a wide picture both
  Yudons show together, with other tiles under the same ids: the sprite list takes each part's tile from the ROM where CHR-RAM holds another one
  (`mm6_enemies_tile`, called in `mm6_sprites_part` and the second player's `parts`), and one beside the console's picture no longer writes to CHR-RAM. This also puts
  the garbled train enemies in Charge Man's stage (screens 20-25, 144 tiles) right.
- **Ground colour** MM5 runs the list's colour commands on the way back too (1B:$988A: the camera's left edge, from the list's end); ours ran them forward only
  (`commands_back`). In a wide picture the first screen's ground went dark with the last screen's colours, and the water at its right was magenta after a restart: pages beside
  the camera's now have the colours they have in the console's picture (`mm6x5_colours`, `beside5`; also in a fade, after his death, and in the two players' halves:
  `mm6_world_color`). Wave Man's water (screen 6) is light again on the way back for the same reason; that one follows from MM5's code, it was not watched in fceux.
- **Jet Bombs ($5A)** and the Yudon's missiles took their frame from a counter that only Star Man's and Charge Man's stages advance. Now their own / MM6's `$F3`.
- **Spike drop (screen 23)** Measured in fceux: from the lower ledge, holding left always gets through in both games. After a jump MM5 can miss too, but MM6 did far more often:
  it looks for walls before floors, found the edge of the pipe in front of his feet and pushed him out. MM5 lands him first, at the x he had before the step.
  `on_step` (hook `mm6.enemy.step`, 38:8737) does that in MM5's stages. Of 18 jumps of 6 frames with left held, 11 ended in the floor's spikes before,
  2 do now. (MM5: 2 of 12 jumps of 4 frames miss the same way; longer ones hit the ceiling's spikes, which ours clear.) From the upper ledge holding left kills him on the ceiling's spikes in MM5; here it does not always.
- Tests, old build against new: 19 rooms of MM4 and MM5 and 8 boss fights move alike in every frame, and their pictures differ only where said above.
- NO FLICKER off keeps the console's limit of 64 sprites and 8 to a line: Yudons lose parts there, as on the console.
- F7 states: see issues 83 and 84; the cartridge changed again, so states made between those and this do not load either.

## Issues 88, 92 and 93: Mega Man 3's Spark Man, Gemini Man and Hard Man (2026-12-29)
Measured in the original (its headless port on the gaming PC) first; every fault below was seen in the old
build and is gone in the new one, except the next room's colours after the barrier: there only the new build was compared, with MM3.
- **88 and 92, the colours stood still** (`mm3_pal_anim` in `mm6_enemies.c`): after a room's 16 colours MM3 has four animation slots (`palette_anim_update`, bank 9: offsets $A600, headers
  $A60E, colour sets $A58E). One counter for all four (`s_pal3`, in the save states as `enemies.mm3-colours`). Gemini Man, Spark Man and their Doc Robot stages. Top, Snake and Shadow
  Man have theirs in their own ticks. **Spark Man's lights change every 3 frames, as in MM3**; there is no slower option.
- **92, the stars** (`mm6_gemini3_sky`): MM3's game mode 2 shows only screen 0's sky, every 256 px, at a quarter of the camera's speed, above line $A0, on screens 0-8. It is a layer of
  `mm6_layer4.c` now (4:3 and widescreen, Doc Gemini too), and the map has the same stars there (`mm3_pic`). The planet on screen 1 is never seen in MM3: gone
  (back since 2027-01-01, see the next point).
- **The ringed planet** (`mm6x_gemini_sky` in `mm6_crossover.c`; the user wanted it back, MM3 itself never shows it): once in the sky of screens 0-8, at its place on MM3's map (336 px
  from the sky's start), going along with the stars; Doc Gemini's stage too. 4:3: its columns are put into the layer's nametable only while they are in the picture (`mm6x_gemini_planet`),
  so it does not come round every 256 px. Widescreen: the whole sky is drawn by `sky_line` in `mm6_world.c` from the wide picture's own place (by the console's camera it slid to the right at
  the start of the stage); two-player halves: each from its own place. The stage's data is as it was, so F7 states go on loading (one of 0.99.15 tried). Its colours stand still: the
  pulse of the caves below (`mm3_colours`, two sets of three) is left out on screens 0-8, where nothing else has them. The pause menu's fades: no object asks for the sky then, `sky_fades`
  in `mm6_layer4.c` keeps it on while the stage is still to be seen. Seen: start, page to page, pause, death, room's end and the drop, 4:3, 16:9, 32:9, two halves, both stages.
- **92, the barrier** (page 9): it has its own tiles (CHR $42, `gemini_tiles`). Proto Man ($78, `proto_scene`) whistles, comes down, stands for 255 frames and goes; then the six blocks go
  (switch group 1). $74 is the lights on top. Until the scroll down is over the room keeps the colours of $AABE (blue ice). The orange strip at the top in the last frames of that scroll is MM3's.
- **92, eggs of the next page stayed on the screen:** the nametable wraps, and they were looked for in the other one (`wrapped`).
- **92, a dead Penpen Maker came back without a hitbox:** its body is background, only blackened by its palette when it dies, and the second maker lit that palette again. Its cells are a switch
  group now (3, as Big Snakey's head) and go with it.
- **92, Nitron's fire:** gone 75 frames after it lands (was 80), and its touch box is MM3's shape $13, 28 px up (was 46): `mm3_out_of_reach`.
- **92, Rush Marine rode through the air:** the last line of `update()` (`mm6_wpn3_coil.c`) made him a support again after `mm6_rush_marine_ride` had said no. For every stage with water.
- **93, the Monking:** its picture follows each step (`move_right_collide` / `move_left_collide`), not only at the start.
- **F7 states: the cartridge image changed (stage data of Gemini Man and Doc Gemini), so older ones do not load, in any stage.**
- Tried as Mega Man; the barrier also as Proto Man, as Bass in widescreen, and with two players. Magnet Man's Proto Man fight (same code) runs exactly as before.

## Issues 87, 89 and 95: the weapons' own poses (2026-12-29)
MM6 has one picture for every weapon, the buster arm. `src/mm6_wpose.c` has the others' poses, drawn over his sprite as the no-helmet look is (`who` 6, `MM6_BODY_POSE`). No new hook, no
ROM bytes in the repo, nothing in the cartridge changed: older F7 states load (tried with one of v0.99.5).
- **89, throws (an open hand)**, from each game's fire code: MM1 Rolling Cutter, Super Arm, Hyper Bomb; MM2 Metal Blade, Time Stopper, Items 1-3; MM3 Shadow Blade; MM4 Rain Flush, Pharaoh Shot,
  Balloon; MM10 Rebound Striker, Screw Crusher, Ballade Cracker. The others only shoot there too (MM9: none throws; MM5: none by its notes, its code was not read for this). The pictures of MM2-MM4 are dot for dot frames 12-14 of MM9's
  set `$140`, so they are read from there, with its running ones (15-17; MM1-4 show the standing one on his run). No helmet: the same frames of `$141`; Bass: of `$143`; Proto Man: his sheet's.
- **95, Hard Knuckle:** the 16 frames he hangs in the air had his y speed at 0, which is "standing" for MM6 (`$94` went 7 -> 2 -> 0). It is held at 1/256 now, and he stays in the air. His punch is
  MM3's (anims `$AA` `$AB` `$AD`), from the player's MM3. The fist's ladder picture never showed: the test was for the slide's state.
- **87, Top Spin:** MM3's anim `$A3`, with its lines.
- **The punch and the spin exist for Mega Man with his helmet only.** The other three punch with their open hand, and spin mirrored as before, with MM3's lines around them.
- Whose pose it is: `mm6_wpose_fired` (from `on_fire`), by seat, in the save states as `mm6.wpose`. It ends with `$98`, or when `$97` goes up without it (MM6's own shot, the X button's buster).
- Seen (the old build beside it for Mega Man's Metal Blade, Shadow Blade, Hard Knuckle and Top Spin): in the air, standing, running and on a ladder as Mega Man, no helmet, Proto Man and Bass; every other weapon above as
  Mega Man (the Super Arm with a block of Elec Man's room); two players; Gravity Man's reversed gravity; widescreen; the weapon-get demos of Metal Blade and Hard Knuckle (Top Spin's shows him standing, as before: it only presses B on the ground); save states in the middle of a pose. **Not tried:** the X button's
  buster right after a throw (headless runs cannot press it; MM6's own shot right after one was, by changing the weapon).
- MM1's carrying pose while the Super Arm holds a block: done on 2026-12-31 (issue 129, at the end of this file). Not done: Rockman 7 FC's poses for Wild Coil, Junk Shield, Scorch Wheel and Slash Claw.

## Issues 94 and 97: Air Man's stage, every game's colours, the CONTINUE screen's song (2026-12-29)
- **94, Lightning Lords out of step in widescreen** (`mm6_enemies_air.c`): they come into play up to 85 px early there and set off at once. `kaminari_waits`: a cloud stands where it
  starts until it is where 4:3 lets it in. Same frames as 4:3 now (3211, 3434, 3484, 3668 in the test run).
- **94, their clouds are one-way** (`en_oneway`): from below he goes through and lands on them. (MM2 lets him land from above only.)
- **94, 115, the clouds hide him, as in MM2.** They did by the user's wish of 2026-12-15; from 2026-12-29 (0.99.7) he stood in front, because this note said MM2 draws him so. **It does not:** bank $0F's `render_priority_fix`
  sets the behind-BG bit on every sprite of stage 1 but the energy bars. Since 2026-12-30 all sprites of the object pass go behind (`mm6x2_air_sprites`, `mm6x2_air_behind`, `air_cloud_at` in `mm6_crossover.c`), his shots and the
  items too; the weapon's name after L / R stays in front (`mm6_wname_letter`). The floors of screens 7-11 that are drawn as cloud count as cloud.
- **94, the arena went black for the boss's intro** (`intro_sky` in `mm6_enemies.c`): MM6 fades the room (3E:DE59) and its flash ends on $0F. In MM1-MM5 rooms whose backdrop is not
  black the 16 BG colours stay as they are. Also seen in Bubble Man's and Dive Man's rooms; the other 44 boss rooms of the regress routes are the same as before (Gyro Man's fans turn 2 frames apart).
- **94, a Petit Goblin dies in one shot, as in MM2** (the user's decision): it is out of `k_buster_hits`; the other kinds there stay.
- **94, greenish yellow and skin: put right for every game** (the user's decision). The numbers were right, the engine's palette was not (`nesrecomp/runner/cyc/hw_palette.c`: **a change in the
  engine**, so the submodule moves). Its hues were off NESdev's 2C02G colours by 14.5 degrees (root mean square); turned back by 3 + 5 * row degrees (the 2C02's differential phase distortion)
  it is 5.6. MM1-MM5: 1052 pictures of the 48 regress routes are the old ones with other colours, nothing else.
- **MM9 and MM10 fitted anew** (`mm6_select_mm9_color`): their files' colours were moved to neighbours to make up for the old palette. The table `shown` is by CIEDE2000 over the 295 colour groups
  that meet in the two games (7.45 before, 7.3 now), six by eye. `fake_blue` (Fake Man, Pump Man) is gone. Magma Man's stage takes 205 tiles instead of 189; all other layouts are the same.
- **The select pages of MM9 and MM10: the user chose from a picture (2026-12-29).** (MM10's page has its own colours since 2027-01-01, the user's choice again, from a picture of both: "New colors".) MM9's has the corrected colours; after k-means its three palettes are bettered colour by colour (`fit` in
  `mm6_sellook9.c`). Galaxy Man is grey there: approved. MM10's portraits look as in 0.99.5: the page is made with the old numbers (`mm6_select_mm10_look`), `now` gives the PPU today's
  nearest ones, and `mm6_sellook10_paint` paints the eight portraits in their old colours over the picture (not during the fade; not in `--screenshot`, only in `--present-out`). Field and
  stripes are the corrected ones. All eight are pixel for pixel the old ones.
- The overlay with MM9's own colours (`portrait_on` in `mm6_select.c`) has not shown since that page has its own look: it looks for MM6's tile numbers. Not touched.
- **97, an NES game's CONTINUE song went on in the stage select** (`sel_wii_start` in `mm6_music.c`): the pages of MM7, MM9 and MM10 start their theme on another player and did not stop it.
- **F7 states of 0.99.5 do not load any more** ("save state of another program"): MM9's and MM10's colours are stage data. Boss intro tried as Mega Man, Proto Man, Bass and with two players; the clouds and 97 as Mega Man.

## Issues 80, 96, 98, 99 and 100: Rush Jet, Concrete Man, Charge Man, Metal Blade, Wave Man (2026-12-29)
- **F7 states: the cartridge image changed (items and gates of MM9's and MM10's stages), so older ones do not load, in any stage.** The release notes must say so.
- **80, Rush Jet rides as in Mega Man 4 and later, everywhere** (the user's decision; MM3's free flight is gone). Numbers and addresses: head of `mm6_wpn3_jet.c`. Seen: Mega Man, Proto Man, widescreen, two
  players; a wall; nobody on him for 300 frames; off him by an enemy's hit. Bass has Treble Boost instead. Empty on the way: he beams out, Mega Man drops. **Not tried:** a ladder from him.
- **99, Metal Blade (and MM2's other throws) on the ground:** he stands still while the pose lasts, as MM2's weapon_fire_dir 3 does (`STOPS` in `mm6_wpose.c`, `stand_still` in `mm6_weapons.c`). The blade's colours are MM2's
  own numbers; since the corrected palette (issue 94) that green is olive. Not touched.
- **98, Charge Man:** black layers beside the arena, his range (28-192), the fall and the steps of his entrance, the next room's train. Upside-down in his entrance: only seen with Gravity Man's flag left over;
  `en5_flipped` asks for his stage now (by reasoning, the report was not reproduced).
- **100, Wave Man:** the mace's one mirrored frame (`ARM_SWUNG`), the buoy faces him, mountains and black strips beside the bubble room and the ski run (`mm6x5_tile`, `mm6x5_colours`), the Octoper in widescreen, retry after it,
  the light blue of the hallway, the page behind the gate, the letter E. The water's colour was right already (since `7d67179`). **Not reproduced:** the death at the pipe (new, before, 0.99.3).
- **96, Concrete Man** (facts and addresses: `mm9/MM9_STAGES.md`, "Concrete Man's stage: issue 96"):
  - birds came at the start in widescreen, their place woke too early; the pit robot's shot sound; elephants stand at the room's edge as he comes in (gates 7-10; `$71` stays 0 after the elephant, or the camera
    runs on into the next room); no pull on the ladder's top; the grass keeps its colours beside the trunk (`ele_spare`);
  - **every item of MM9 and MM10 stands on its floor** (`item_floor`): 118 of MM9's and 116 of MM10's moved, most by 2-4 px, a dozen out of the floor they were in;
  - **refilling energy plays SE_GAGE in MM9's and MM10's stages** (was the rings of a weapon won);
  - wet concrete holds whom it hurts (`mm6_en9x_hurt`, from `on_hurt`): what fell on him from above hurt and never held. In it he has MM9's own picture and grey, whoever he is (`mm6_wpose_stone`).
- Eleven other MM5 stages in widescreen are pixel for pixel as before in five pictures each; Gyro Man's differs by one step of a propeller.

## Issues 102 and 103: Splash Woman's bubbles, the Laser Trident and shields (2026-12-30)
- **102, the large bubble flickered under him and he moved unevenly** (`en_carry` in `mm6_enemies.c`, used by every platform of ours that carries): MM6 tests whole pixels only (38:8F96 leaves him one pixel deep in the
  platform). He was moved by the platform's exact change and kept his own fraction, so at half a pixel a frame the distance went 21, 22, 21: at 22 he is not on it, is not carried, and the bubble shows its round picture.
  Now he moves by its whole pixels and takes its fraction. The second player likewise (`carry_end` in `mm6_coop.c`). Seen: 217 frames without a change (102 changes before); two players, 122 frames (46 were off before);
  Wave Man's large bubble (MM5), 165 frames. The other platforms use the same lines and were not run one by one.
- **103, the Laser Trident goes through shields and does its 2 damage.** MM9 (DOL): shields are boxes of their own and the routine that tests them ($8009AAF4) skips attacks with flag $80 (Trident, Black Hole Bomb, Tornado
  Blow); the Trident has no "turned away" flight at all. A body that guards itself (mask $FFFFFF5F: a Met with its helmet down) does turn it away, so Mets and full armour stay as they were.
  - MM6's class 3 (shield in front): `trident_strike` in `mm6_wpn9.c` puts the shot in the inbox itself (`wpn_hit` turns every weapon away there).
  - Shields that are class 6 or the AI's own test: `mm6_enemies_pierce` marks the slot (in the save states as `enemies.pierce`), the AI asks `en_pierce(o)` before it looks at its inbox. **A new enemy that holds a shield as
    class 6 needs that line**: MM1's, MM2's and MM10's shield soldiers, Hammer Joe, MM9's police robot, MM10's shield attacker, pusher and Sheep Man's flier have it.
  - Seen, with 0.99.3 beside it: MM1's and MM2's Sniper Joe, Hammer Joe, the police robot, MM9's soldier, MM10's shield attacker, and enemies of MM6's own stages with class $34 held on them; closed Mets (MM3) still turn it
    away. **Not run:** MM10's shield soldier and pusher, Sheep Man's flier, MM4's, MM5's and MM7's shield enemies (class 3, the same lines).
  - Left alone: MM9's ninja behind its cloak. By reading, `wpn_hit` turns the other crossover weapons away from class 3 from behind too; MM6's own shots hurt there.

## Issues 104 and 105: faults in stages of Mega Man 4, 5, 7 and 10 (2026-12-30)
- **F7 states: the stage data of Gyro Man, Drill Man and Dust Man changed, so older ones do not load.** The release notes must say so.
- **More block ids by a second map part** (`L->split[0]` in `build_stage`; `split_of`, `mm9_part_bank` and `MM6X_PARTS45` in `mm6_crossover.c`): Gyro Man from screen 15, Drill Man from 11, Dust Man from 12. A switched
  cell is a bit per 16 x 16 id (`$0340`), so blocks that must change one by one need an id each. `MM6X_LAYOUT=1` prints what the parts use, `MM6X_DEBUG=1` a failed conversion.
- **Junk Man (MM7), the Freeze Cracker and the Thunder Bolt went through lava and dynamos** (`mm6_wpn_shot_in` in `mm6_weapons.c`): it took a shot whose class byte is 0 for one that is over. MM7's weapons and MM1's Ice Slasher
  do their own hit test and have 0 always. It had only been run with `MM6_E7_HIT`, which does not ask for the weapon: **test such things with the weapon itself** (`MM6_WPN_MM7=1 MM6_WPN_EQUIP=71`; 73 the bolt). The
  Concrete Shot stops at the lava's edge, so its box is 8 px larger. Seen: both falls (screens 8, 9), both dynamos (18, 24), widescreen, Proto Man, Bass; Ice Slasher, Concrete Shot, Chill Spike; Spark Shock, Thunder
  Beam, Thunder Wool (its cloud counts, not its lightning). Not run: the level pools, two players, the walk on to the letter.
- **Strike Man's balls** (MM10, `ai_wave10`): a shot starts them, not his touch; falling they hurt him on the head. **Pump Man** (`pump_water`): the falls no longer hold him in the air on the floor, nor push him off a ladder's top.
- **A ladder's top under water** (Pump Man, Star Man; `on_ladder_short` in `mm6_crossover9.c`): the water at his chest counted for more than the ladder at his feet, and he was let go below the top.
- **Gyro Man** (MM5): the falling blocks of screens 16-18 (`fall_block`, type $0C sub $69, 42 frames, an object of the flier's kind) were missing. The second elevator scrolls as in the original: screens 19-21 are a tall
  room of `mm6_tall.c` with pages of 240 px (`SHAFT`); with two players it is as before. Gyro Man is behind the background from his entrance on. Not run: the letter on screen 17, walking back, Proto Man, Bass,
  two players, a save state in the shaft.
- **Drill Man** (MM4): a switch shows the hidden blocks of its own screen only (`mm6_crossover_switch_page`). MM4's fade ($8E) is not played: it is on the row the next screens' hidden blocks wait in. Not run: the switches of
  screens 18 and 19, a restart after one.
- **Dust Man** (MM4): one block a shot under the presses (an id each). The robots out of the gaps can be shot: they used the row of their dropper, which nothing hurts (`en4_take_hits_as`: **a child that is spawned as its
  parent's kind needs it**). Not run: widescreen, the walls of screens 14-16.
- **Ring Man's and Dive Man's energy bar was black** (`mm6_boss4w_bar_row`): sprite row 3 is black throughout in those two rooms; now the first row of 3, 2, 1 that can be seen. No other stage has such a room.
- **Not reproduced:** Sheep Man's belt that stops after three uses (ten runs); Ring Man's bridges "that do not move past the checkpoint" (screens 7, 14, 15, 16, 19, from the checkpoint too: as MM4 itself, which does not carry him
  either). Ask for the version and the place.
- MM7's shaft (screens 18-22) is pixel for pixel as in 0.99.6 after the changes to the tall rooms (46 pictures, with scrolling).

## Issue 53 again, and the save screen's boss count (2026-12-30)
- **53, the sky went black for a frame when L / R changed the weapon** (`equip` in `mm6_host.c`): it writes the buster's and the weapon's colour packets itself, so `mm6.enemy.backdrop` (the end of MM6's own packet
  loader) never saw them, and sprite colour 0 came out black. Now the stage's backdrop goes in, as in `mm6_controls_restore_palette`. It was every change to the Mega Buster or one of MM6's own weapons; the crossover weapons put
  it right themselves (`apply_palette`). **Whoever writes a whole packet to `$0360` during play has to ask `mm6_enemies_backdrop()`.**
  Seen, with the build before beside it: Air, Dive and Ring Man, Proto Man, Bass, player 1 of two. Not run: the weapon wheel (the same `equip`).
- **The save screen counts every game's bosses** (`slot_line` in `mm6_save.c`; issue 104, a suggestion): it said "of 46" and left out MM7, MM9 and MM10. The same rule as the rematch room (`mm6_hub_total`): 70 with all
  files, 54 with MM7's alone, and Fake Man, Enker, Punk and Ballade are added once beaten. The save file is unchanged. MM7's and MM10's wins are every character's, as on the select's pages.

## Bug reports go to the maker's server (2026-12-30)
- User: "can we have the bug report command upload the report to my server automatically". F9's box has a tick, "Send it to the developer", on by default. `src/mm6_bug_post.c` (address, curl or Java), engine
  `cyc_bug_upload.cpp` (thread, another try at the next start) and `cyc_bug_pack.cpp` (ZIP without the player's name), recomp-ui `launcher_cover_send_curl`. The server's own source is not in this repository.
- **A recording's header holds full paths** (`SESSION`, `OPTION`), and so does `config.ini`: Windows account names are often real names. Whoever adds a path to a report has to look at `clean()` in `cyc_bug_pack.cpp`.
- A report replays only with the mods the window had: a test that gives the window an empty `--mods-root` makes states the replay tool refuses ("mod state 'mm6.controls' is incompatible"). No fault of the report.

## Issues 106, 107, 114, 115 and 119 (2026-12-30)
- **119, cleared controls came back at the next start** (engine, `cyc_ui_launcher.c`): in the launcher's action rows (L..Z and the shortcuts) 0 means "never set" and gets the default, and 0 is what Backspace writes. The host hands a cleared
  one over as -1 now and takes it back as 0. `config.ini` is as before. The test is in `ui_launcher_test.c`. The issue also names `e9` and `e10` (the stick clicks): the launcher does not have them, and `none` stays `none` in the file; not reproduced.
- **114, the charged shot was made of a won weapon's pieces** (`on_stage_begin` in `mm6_weapons.c`): the weapon-get scene leaves the new weapon in `$0699`. 3E:CDC3 loads the buster's tiles, and CE32 clears `$0699` only later: `poke_tiles`
  put the weapon's tiles over the fresh ones in between. The weapon goes before the tiles now. Seen with the Super Arm; it was no matter of MM1's weapons alone.
- **107, L + R is the Mega Buster** (`mm6_host.c`, `LR`): also when the first of the two has changed the weapon already, and as soon as it can be while X is held or a weapon is busy. Online L and R are sent, so it should work there; not run. `docs/TECHNICAL.md` said both cancel.
- **106, big screws**: as often as a large life energy from the same source. Enemies: 3 of the 24 in 256 kills that leave a screw (the small ones are 21 now), which about doubles what a kill is worth (from 48 to 102 in 256). MM3's Surprise Box: 3 in 13.
  MM5's Eddie: 1 in 5; it falls before him, MM5 has no picture of one in the air. The numbers: `DROP_BIG` in `mm6_shop.c`, `mm6_shop_gift_roll`'s callers. QA: `MM6_SCREW_DROP=2` makes them all big. MM4's and MM7's Eddies give none.
- Checked against the build before: the MM6 stages 168 of 168 pictures, the crossover routes 253 of 254; the other is one picture of Air Man's fight, a tornado of his behind the cloud (115). `cyc_input_test` and its two sisters fail in this
  checkout without the disk-system files (`fds_hle`), with or without these changes.

## Issues 108, 110-113, 115-118, 120, 122: Mega Man 1's stages and weapons (2026-12-30, branch `crossover/issues-106-119`)
**The cartridge image changes** (door columns, pickups): older F7 states and players' F9 recordings do not load in this build.
- **108, 110, 112, 117, the black column before a boss door:** MM1's shutter is two cells wide, MM6's one. The other cell shows the room's backdrop now (`mm6x1_cell`, `s_door_wide`). Seen in all six stages and Wily 4.
- **108, 111, 112, a boss door that is not there:** MM6 draws the shut door anew after a restart or the menu, in whatever page the camera is on. `on_door_redrawn` (3E:DCBA) lets it only where `s_doors` has one.
- **112, lifts and Foot Holders:** one-way, and he stands 12 px above their middle as in MM1 (`on_platform`). Guts Man's boulders probe walls with their top and bottom row (they hung on ledges). Small pickups lie on the floor.
- **112, Guts Man's quake:** he sits, from the player's ROM (`MM6_WPOSE_SIT`); a charge goes on while B is held, and is lost with its glow if it is let go. Not in co-op (`mm6_coop_stun` clears the buttons itself).
- **110, 112, 115, enemies that appeared inside the wide picture:** Killer Bullets, Flying Shells, Pepes, Pipis come in at its edge (`en_edge_x`: x 248 -> 333 at 16:9). The Bunby Helis' shaft is one screen wide with walls drawn beside it, which
  `mm6_wide_sides` does not count; for them alone `mm6_wide_margins` does (`kind_sides`), so they fly in over the rock.
- **112, 120, weapons:** Hyper Bomb's flames pass what cannot be hit just then. The weapon's name keeps its letters at a gate (`poke_tiles` waits for `mm6_wname_up`) and goes when the menu opens. Thunder Beam has its lower bolt under water (the air
  bubble always takes slot 6) and flies to the wide picture's edges. The Super Arm holds the stage's own block, with his arms up. The Magnet Beam is drawn after him (`late`; co-op's second player too): over 8 sprites a line its halves take turns.
- **122, 117, a Robot Master's entrance:** the mod held the last picture of MM1's entrance anim. MM1 goes on to the anim before it, his stance, while the bar fills (7:DB8C, phases 3 and 4): `pose_fr` in `build_stage`, for all six.
- **122, ice where there is none:** MM6 keeps the last floor's kind (`$A7`) while he stands on an object. MM1 slides only on snow (`$96`). `$A7` 5 -> 1 on Foot Holders and other MM1 platforms (`on_platform`) and on the Magnet Beam (`mm6_wpn1_magnet_under`).
- **122, Crazy Razys in the wide picture:** `$14` was not in `side_kind`'s list. Its entry turns into legs and body, which `mm6_wide_left` took for leaving, so he came twice: left out there. x 254 -> 340 at 16:9.
- **122, penguins that take two hits:** so in 0.99.7; one again since `e530af7` (original HP), which is in this branch. About 80 shot: one each.
- **122, the Ice Slasher was silent on other games' enemies:** MM1's hit sound now (`mm6_wpn1_ice.c`).
- **113, MM2's Wily logo garbled:** the select page has it in the tiles the Super Arm and Thunder Beam draw with. They are left alone while `mm6_sellook_up()`.
- **116, Fire Man's "hole":** MM1's map has a 16th row under the picture, and there it is solid: one stands in it. The only such place in the ten stages. `mm6x1_low_floor` (3E:DA11), 3 px higher than MM1's, because MM6 scrolls down from y $E3 on.
- **117, Elec Man:** an appearing block no longer kills (`block_meets`, `on_crush` 38:8E62; also F9 report `20261230-184716-1bc0d3`); enemies' reach is MM1's (`mm1_out_of_reach`: his beams 17 px up and down); on a ladder he turns to the side he shoots to;
  no brown tiles after a restart; the poses in Elec Man's and Ice Man's intro.
- **Not reproduced:** 118, Wily 3's third screen kills when he falls (24 drops, walking, sliding, all four screens in one go, 4:3 and wide: none died); 117, the jitter at a ladder's top (35 grabs). MM1 has no pickup on Elec Man's third screen.
  **Left as in MM1:** the Rolling Cutter's sound goes on when it is caught; the corridor's colours change as Elec Man's room scrolls in.
- Hooks: `mm6.mm1.block-crush`, `mm6.crossover.door-redrawn`, `mm6.crossover.ladder-turn` (in `game.toml`).
- Checked against the build before: MM6's stages 168 of 168; MM1's routes 10 of 17, the others differ by the new intro poses or by a hit that lands 1 to 3 frames apart. All other games' routes: identical but for MM1's kinds in Wily castles
  and one weapon name that is whole now. Issue 122's changes against the build just before them: 252 of 254, the two others by the stance while the bar fills.

## Issues 109 and 121: the after-stage screen, and Ring Man's yellow bridges again (2026-12-30)
- **MM5's look (109)**: its box has three rows inside, for one line; CONTINUE and SAVE AND QUIT stood on the pipes. `mm5_box` (`mm6_post.c`) moves the top a row up and the bottom a row down. The GAME OVER after
  SAVE AND QUIT has one line and keeps MM5's own box.
- **MM3's look (121)**: row 26 had been given the letters' palette, and row 27, the box's lower edge, is in the same attribute cells: its blue turned black for 128 px. The attributes stay now; the letters'
  colour 3 (black in their palette, blue in the edge's) is made 0, black in both.
- Seen: all nine looks against the build before (only these two differ, and only there), widescreen and 4:3, the cursor on each row, SAVE AND QUIT with MM3's, MM4's and MM5's GAME OVER, and MM3's and MM5's after a won boss.
- **Ring Man's yellow bridges (104): no fault found, nothing changed.** Compared with MM4's own port, which reaches the checkpoint with `POKE 001F 01`, `0133 02`, `0134 00`, `0030 07` in the stage: they stand
  still there too, vanish from the far end as he lands and come back. From landing to falling on the lower one of screen 14 (x 122 / 160 / 198): MM4 52 / 35 / 15 frames; here 17 at x 198 (an enemy pushed him in
  the other two). Tried: all eight past the checkpoint at three places each, both pictures, on foot from the checkpoint, after a death, Proto Man and Bass. Not run: two players, the whole stage from its start.

## Issues 115 and 118: what Mega Man 3's castle lacked, and how far MM2's and MM3's enemies reach (2026-12-30, branch `crossover/issues-115-118`)
F7 states of 0.99.8 do not load in this build (nor did 0.99.7's in 0.99.8: a state belongs to one program). Normal saves are untouched.
- **118, enemies that were not there:** 13 of MM3's types had no AI, so the maker of the Doc Robot and castle stages (`mm6_enemies3x.c`, list `EXTRA` in `mm3/gen_mm3x_types.py`) left them out. Now in `src/mm6_enemies3x_ai.c`: the moles
  (`$0C`, `$14`), the Junk Golem with its block (`$11`), the robot fish (`$2C`), the helicopter Mets (`$3C`), Doc Spark's belts (`$58` / `$59`: they push while he is 17-21 px above and at most 16 to the side), the trap platforms (`$5A`).
  Others only needed their stage's own AI let in: Needle Press `$22`, Gemini's larvae `$0E` (kind `BLOCK_BUG` 0xA1, unplaced, for the rooms of screens $0B-$0E), `$15`, the Hologran `$39` with its lights out and stars in Wily 3 (`DARK_WILY`).
  From the disassembly; seen in 13 places and played with, not laid beside the original.
- **115 (and 118's Wily Machine), MM2's reach:** `mm2_out_of_reach` was the chicken's alone, now every MM2 kind's: half its size + 6 to the side, + 8 up and down (MM6: + 8, + 12). Air Man's tornadoes hit from 19 x 16 px, now 13 x 12
  (MM2: under 14 x 16); the Machine's balls from 24 x 13, now 21 x 11.
- **118, the Yellow Devil's pieces:** MM3's ranges for them too (`b3w_devil_shape`). Sliding under the row 12 px above him: 30 hits in 30 before; now they pass, but for the frame he stands up in.
- **118, Gamma's second half:** the hand (`$7F`) and the front of it (`$7E`) carry him, the two blocks beside the head are solid (flags bit 1, shape $0F at y $48). The spikes behind the hand and its front from the side kill, with MM3's
  ranges, which are wider than those we had: `x-wily3-6-fight` waits at x $28 now.
- **118, the rematches' backgrounds:** MM3's table of room colours ends at room 15 and the arenas go to 24: four of the eight had colours read from past its end (Hard Man's was black). MM3's teleporter loads none, the hub's stay
  (`mm6x_mm3_bg_palette`, page > 9 of Wily 4).
- **A hang, found on the way (in 0.99.8 too):** a teleport out is written into slot 0 at the end of a picture. If the game's turn was not over by then (a slow frame, as when a boss bursts and he stands on the way back already), his
  own code wrote over it: he stayed in the arena for good. `mm6_beam_keep` puts it back until he is gone: MM2's, MM3's, MM4's, MM5's and MM7's rematches and the rematch room. `x-wily3-refights` stopped after six wins, now it runs through.
- **118, Hornet Man's platforms:** the coil of those that go right was not mirrored (`ai_drawer`; MM9 `$800D07DC`). The rest of it was still back to front: issue 141, below.
- **Not reproduced:** 118's death in MM1's Wily 3, third screen (13 more falls, the screens before and after it too, 4:3 and 16:9, this build and 0.99.8). To ask: what killed him, or an F9 report.
- Checked: every point above once, before and after; the rematch routes of MM2-MM5 and the rematch room end as in 0.99.8; `x-wily3-2-*`, `x-wily3-6-fight`. Not run: the whole regression set, two players.

## Eight F9 reports: Enker, Nitro Man, Pharaoh Man, Spring Man, Star Man, Air Man (2026-12-30, branch `crossover/f9-reports`)
The players' own recordings were played again in the old and the new program (`BUG_REPORT.md`; put the `mods` folder beside a test program, or it refuses the states as `mm6.controls` / `mm6.wide` incompatible).
- **`204039-add1a4`, Enker:** he stuck in the hatch above the boss room and burst. The hatch's lower row (blocks `$1C-$1F` of page 29) was no switch cell (`shutter10`).
- **`235527-166736`, Nitro Man's weapon-get screen:** the stage's traffic drove through it and took its tiles (`$57` holds a page with a gimmick there). No MM7/MM9/MM10 stage code runs on the weapon-get and after-stage screens now
  (`mm6_en9x_tick`, `mm6_post_open`).
- **`223723-f8e27e`, the Flash Stopper on a boss:** the time in which he takes no second hit stood still with him, so a whole stop cost him one point. It runs on now and he does not blink, as in MM4 (`$DCA5`, `$DCFB`): 27 -> 17 with the
  player's own buttons, 27 -> 25 before.
- **`222337-da2ef4`, Tom Daddy (Spring Man):** he turned on the spot and rose 4 px a round. His place comes from the picture shown last, the next one only after that. The one on the ceiling uses the same code, not looked at.
- **`224128-504809`, Star Man's part that rises and sinks (screens 17-19):** the lines that open at the top showed the stage's floor and spikes a second time. MM5 has its empty nametable there (`$FA` with `$FD` = 2, seen in its own port): black
  now, beside the picture too (`bob_ctrl`, `mm6x4_layer_repeats`). To compare a later screen in MM5's port, hold `$EA` / `$EB` = `90` / `F8`: the stage's tile banks change on screen 4, and a jump leaves that out.
- **`235052-b90350`, Air Man's clouds:** he began to fall while he walked on one that went down: two different y fractions, as with Splash Woman's bubbles (issue 102). `en_carry_y` does it for every platform that had its own copy of the
  code: Snake Man's clouds, Spark Man's lifts, Crash Man's rail lift, Top Man's tops, Bright Man's hoppers, Pharaoh Man's sand blocks. Each ridden once, old and new.
- **No fault found:** `230017-c506d1` (Spring Man, screen 23, "the scroll is broke"): the recording ends pixel for pixel on the player's picture, and the picture moves as Rockman 7 FC's rule says. What he saw is most likely that rule: it goes up 35 px
  with one jump there, and down 21 px in 3 frames when he comes down on the springs.
- **`224703-e0f3cc`, "using a Metal Blade slows down the action"** (looked at again 2026-12-31, branch `crossover/f9-throw-step`): no slow frame in the recording (8 in 6880: a stage's start, the pause menu), but each throw on the run cost him 22 frames, in MM2 16. MM2 keeps him in his run
  with no speed (issue 99's stop is right); here he stood, and MM6 begins every walk with a step of 6 frames in one place (38:8069). `stand_still` in `mm6_weapons.c` takes it off for who ran into the throw or held the direction through it. Time Stopper and Items 1-3 too.
  Measured beside MM2's own port; Proto Man, Bass, 16:9, two players, turning round, out of a jump, two throws in a row, a save state in a throw; nine routes as before. Not tried: online play, Windows, Android.
- Not run: the whole regression set, two players, Enker's room with the other characters.

## Issue 111, the rest: menu clicks, quick states, the wheel's switch, a lost clink (2026-12-30, branch `crossover/issue-111`, engine `mod/issue-111`)
- **Save state buttons that needed several clicks:** SDL turns a mouse motion's place into picture pixels (logical size). ImGui asks for the real place itself, but not while a button is down, so a hand that moved
  2 px during a click put the pointer elsewhere. `cyc_ui_process_event` gives it the window's place for every motion (before: a finger's only). Clicks with a moving hand: 0 of 6 before, 6 of 6 now, in two
  builds that differ in this alone, with SDL2 and with SDL2 on SDL3.
- **The states' names:** `mega-man-nes-remix.slotNN.cycstate` instead of the ROM's (`state_name` in `CycHostExtras`). Older files are renamed at the start (`adopt`), never over one with the new name.
- **Quick save / quick load:** F5 / F6, BACK + RB / BACK + LB, one state of its own (slot 0, "Quick state" in the browser). The chord's buttons do not reach the game. The engine keeps F1-F6 for its dev builds
  (`input_test.c`), so the keys are in the remix's profile (`shortcut_key`). An older config.ini that has these keys or buttons for something else keeps them.
- **OPTIONS -> SHORTCUTS** (new page, read only) lists the shortcuts with their keys and buttons; the reporter did not know of fast forward on RT.
- **OPTIONS -> WEAPON WHEEL -> RIGHT STICK:** see WEAPON_WHEEL.md.
- **No sound from a charged shot at Cut Man's closed shooters:** the clink was asked for, but the charged shot's own sound had its triangle, most of it. See STAGE_SOUNDS.md. Its three loud frames
  against the same run without the hit: 1.7 to 1.9 times as loud, before 1.1 to 1.5 (a plain shot 1.3 to 1.5). Plain shots sound as before.
- **The large pellet: no fault, nothing changed.** Laid beside MM1 itself (`POKE 006A 08`, `00AD 0A` in a stage): the same two tones, a blip every 8 frames, and in MM1 too the last one starts again after 4 frames, the hiccup in the
  reporter's video. The same for a small one, one that fills him up on the way, and over the lifts' noise.
- **A state from PLAYER SELECT** loads into the title menu. So it did before, from a slot too; left as it is.
- `input_test` stops at the FDS settings in this engine, before these changes too (its disk part is a stub). With `CHECK` going on, old and new fail the same five and the new checks pass. Not tried: a real controller, Windows,
  macOS, Android, online play.

## Issue 124: the title screen (2026-12-30, branch `crossover/title-logo`)
- **The VI before NES REMIX:** the strip and the menu went in with the title loop's first frame, 16 frames after the fade in had begun. They go in at the fade's second step now, still black (`mm6.title.fade`, 3E:C5F6 with `$48` = `$40`).
  It showed wherever MM6's title came without the remix's intro, as after SAVE AND QUIT. The marker of the menu and the (R) are sprites, MM6 turns them on after the fade.
- **No (C)CAPCOM 1993 on it** (user, 2026-12-30; `no_copyright`). The other games' titles had none. The boot's own copyright screen is as it was.
- **Found on the way: SAVE AND QUIT left the stage running.** After Nitro Man the title had his stage's moving colours, and his traffic drove through the menu. `mm6_title_return` chooses no stage now (`mm6_crossover_choose(-1)`).
- Checked: with and without a save, back from OPTIONS and the jukebox, SAVE AND QUIT from Nitro Man (then a new game), Star Man, Heat Man and Blade Man; after the fade the pictures are the same as before but for the copyright row.
  Not checked: widescreen, the windowed program.

## Issue 125 and two F9 reports: infinite health and ammo, exits lost after a fall (2026-12-30, branch `crossover/f9-cheats`)
- **OPTIONS -> CHEATS: INFINITE HEALTH, INFINITE AMMO** (`src/mm6_cheats.c`; `cheat-health 1`, `cheat-ammo 1` in `<progress>.settings`, every slot; off online, where the row now says so). Both players in co-op.
  - A hit still costs its health, never the last of it, for one frame, and his meter does not show it. Holds and stuns (Metall Daddy, Dark Man 3, Concrete Man, Commando Man, Ballade, co-op's locks) end when his health is lower than
    a frame before, so it must go down. A new check of that kind works with the cheat as it is; one that compares with an older value does not.
  - What writes `$80` into `$03E5`, and pits and spikes, still kill. A new weapon has to pay through `wpn_use`, or the ammo cheat does not know of it.
  - QA: `MM6_CHEATS=6` (2 health, 4 ammo). An F9 report's `report.txt` has a `Cheats:` line; replay such a report with the same value.
  - Endless Attack counts its best run with the cheats on as well.
- **`030215-d1b1f4`, Slash Man, screen 26: he fell off the ladder and the ladder and the way right were dead** (0.99.9 too). In the last frame of a change up or down he moves again, but `$71` still said what the old room allowed. A step past the
  middle of the picture turned `$70` round, and the new room's scroll object, which stands on the other side, was never loaded. `on_room_change` (3E:D7AF, D7EC, D829, D86E) clears `$71` until the new object sets it. Every game's
  stages use these changes. The player's fall with RIGHT held: 5 of 5 stuck before, 0 of 5 now, and the way right leads on.
- **`031516-7eb83a`, Elec Man, a big pellet gone after a quick load: no fault, nothing changed.** It lies on screen 1 (x D8, y 58); screen 2 looks almost the same and has none, before the load as after it, and none in MM1 (`06:A754`).
- Checked: with the cheats off MM6's 168 pictures and the 254 routes are the same as main's (5b2100a). With them on: 17 hits in a row in Hard Man's stage (dead after 10 without), all 76 weapons and MM6's nine fired and none paid, the
  fights of Concrete Man, Commando Man, Ballade and Dark Man 3, two players in two stages, switched on from the pause menu with an empty weapon in hand, the setting after a restart. Not tried: online play, a real window or controller,
  Windows, macOS, Android, Metall Daddy's quake, the room change with two players.

## Mega Man 1's castle: issues 129 (its castle part), 127 (the teleporter) and an F9 report (2026-12-31, branch `crossover/mm1-castle`)
Where nothing else is said, "as in the original" was checked beside MM1 itself.
- **Stage to stage:** what one Wily stage had opened (blocks, walls, doors, taken items) was still open in the next one. `mm6_wily1_result` clears it as MM6 does for a new stage (`mm6_endnes_new_stage`).
- **Wily 4's rematches:** stuck after the second one (F9 `124727-427444`, issue 127), energy and weapon lost at each teleporter, orbs that stayed, READY over an empty arena, Guts Man's boulder in the wrong pictures.
  `MAXT` is 2048 now: the last room's tiles did not fit. A full table is said in the log.
- **Doors:** castle arenas are shut behind him (`mm6x1_castle_shut`), and he and the boss wait for it. MM6's own two doors have a "do not shut" bit, slot bytes 42 and 43 (`SLOT_BYTES` 44).
- **Wily Machine:** phase 2 never shot (its ball's carrier lost what the maker had written in its energy byte). After the last hit phase 1's cannon stood in the air: that carrier has its picture and was not hidden while everything is held.
  It shows only when the machine falls while a ball is flying: `MM6_WM1_KILL` misses it, shoot instead.
- **Yellow Devil:** a slide fits under the row above the lowest; nothing moves on under the pause menu.
- **Copy Mega Man:** weapons with no copy (Super Arm, Magnet Beam, Rush ...) make him use the buster, before he did nothing. His running did not stand still any more after 255 frames. No block in the middle of the room for one frame.
  A direction held as a fight starts no longer walks him backwards (`lock_end`, every boss with that lock).
- **Fanfare** at the end of Wily 1 to 3, 383 frames as MM1's; not in Endless. After the Wily Machine the ending comes 647 frames sooner: MM1 counts points there, and nothing of that is shown here.
- **Ladders that end in the air:** he could jump off nothing for a few frames; he falls at once now (`on_ladder_short`, every game's stages).
- **Behind a lifted Guts Block** it was black at the picture's edge when it came back into view. MM6 scrolls sideways inside one nametable: `$FA` bit 0 does not name the page. Use `en_nt_wraps`, `en_cell_parts` and `en_put_cell`.
- **After the ending** MM6's select flashed up for a frame in the ending's colours; it is black now. Only MM1's was looked at; the other games' endings go to the select the same way (`mm6_ending2.c`, `mm6_scene3.c` to `5.c`, `9.c`, `10.c`).
- **Not changed.** As in the original: the recess at the right of CWU-01P's room, the Yellow Devil's orbs. Not found: missing rungs in Wily 1 and 2 (the map has them exactly so).
  Still open: the deadly fall in Wily 3 (issue 118), never seen here; the rest of 127 (Mega Man 4's castle) and of 129 (the six stages, weapons, sounds).
- Checked, one run each: every point above, a death and then the win, a Megalopolis win, two players through a teleporter, the copy's room in widescreen. F7 and F9 states of the same cartridge still load. Not tried: the castle played through
  by hand, Windows, macOS, Android, online play, all of MM6's 168 pictures and the routes.
- QA: `MM6_WILY1_PAGE` reloads without counting a win afterwards (so before this too); use `--mm2-checkpoint` and a death.

## Mega Man 1's six stages: the rest of issue 129 and three F9 reports (2026-12-31, branch `crossover/mm1-stages`)
Compared with MM1 itself where nothing else is said. The castle's part is the section above.
- **MM6's drawing loop, every game's stages:** an object drawn first whose parts are all out of the picture at its top leaves X at 0, and `3F:E266` takes that for "table full": nobody was drawn and no animation went on, every other frame.
  Mega Man walked at half speed in Fire Man's second screen; Snake Man's stage lost 5 frames in 500 the same way. `on_actor_draw` / `on_actor_drawn` (3F:E263 / E266). A hook must also be in `mm6_enemies_enable`'s list, or it never runs.
- **Fire Man's second screen:** the Screw Bomber at y 4 is MM1's own slip in the map. One that rises out of the picture is taken away; here it could be hit and it hurt.
- **Elec Man's ladder (F9 `032952-911007`):** he stood in the arena with the ladder's code still running, left and right did nothing (`off_ladder`). UP held is let go while he climbs in.
- **Elec Man's beams:** two pieces without end when a throw found too few free slots. A throw needs five, or it waits.
- **Hit puffs of the bosses:** missing on many hits (Bomb, Fire, Elec, Guts); one that finds no slot takes the oldest puff or splinter (`b1_hits`, `k_spark`).
- **Ice Man's sea:** a jump goes 52 px (it was about 40, uneven): `ice_zone` put the sideways speed back in place of the upward one. The crab pushes him left there, that is no current.
- **Ice Man's snow:** a tap slides 1 px, not 36 (`snow_step`), and he does not slide into the fight. A longer walk slides on for about 24 px, MM1's for 65: MM6's own ice, not changed.
- **Magnet Beam:** there again for one who has it, fills the meter each time, sound $1A.
- **Sounds:** `STAGE_SOUNDS.md`. Mega Man's own when a hit killed him, a boss's death heard, no sound on lifting a block (F9 `032349-cb2541`), Dr. Wily's choice once.
- **Select music silent after the shop (F9 `033146-dc1523`):** the pages of MM1, 3, 4 and 5. A cursor sound had taken the song's number (`$FE`).
- **Boss panel:** the six Robot Masters move as on MM1's own select (`gen_mm1_panel.py`; `MM1_INTRO.md` said there was none). A frame list's length is a signed byte in MM6: 63 frames at most.
- **Not changed.** The user's balance: 1 damage a buster shot, rare W-tanks. MM6's way in every game: placed items do not come back, the walk over gaps of one tile, the invisible ceiling, the last pixel of a ladder, the warp to the middle before weapon-get.
  As in the original: CLEAR POINTS 200000 on Dr. Wily's panel. Not found: wrong colours of the 1-UP icon in Ice Man's room (four tries).
- Checked, one run each: every point above, the last hit on Elec, Cut and Ice Man, Mega Man's death by a hit and by a fall, Elec Man's arena and the snow with two players, five other stages beside 0.99.10 (the same pictures but for Snake Man's lost
  frames), the remix's intro (its card of the six moves too now), the Windows compile check. Not tried: the second player's jumps in the sea (`ice_zone` knows only the first), Copy Mega Man's and CWU-01P's puffs, MM2's boss death sound, MM6's 168 pictures
  and the routes, macOS, Android, a real window.

## The shortcuts' keys, changed in the game (2026-12-31, branch `crossover/shortcut-keys`)
User: "lets make the bug report key configurable", then "Yes, all of them". The launcher's Controls page and `config.ini` could do it already; now every row of OPTIONS > SHORTCUTS can too, from the title and over the pause menu.
- A listens for a key, or for controller buttons held together; Escape or ten seconds leave it. On SETTINGS Escape is taken as the key: it is that row's default, and nobody could give it back otherwise.
- Engine: `cyc_mod_input_capture_shortcut` (`cyc_mod.h`), the chord is read in `shortcut_pick` (`cyc_sdl.c`). **What is in use is refused** ("ALREADY IN USE", `cyc_shortcut_free`), nothing swaps: a shortcut takes its key from the game, so X there would
  end the shooting. A chord inside another shortcut's chord counts as in use. Two shortcuts change places by way of a third key. The defaults: only in the launcher.
- **Backspace while it listens** (user: "Can we clear a button config with backspace") takes the row's key and button away, on CONTROLS, WEAPON WHEEL and SHORTCUTS, as the launcher's Backspace does. Player 1's A stays ("A IS NEEDED HERE"). So Backspace
  itself can only be given to something by hand, in `config.ini`. A cleared one is saved as `None` / `none` and stays cleared.
- The settings menu's "Save states", "Rewind" and "Report a bug" name the keys they have (they said F7, F8, F9 whatever was set).
- Not changed: CONTROLS can still give a player's button a key that a shortcut has; the shortcut wins then, as it always did.
- Checked in real windows on Linux (`t/win_sc1.py`, `win_sc2.py`, `win_sc3.py`, `win_clr1.py` to `win_clr5.py` for Backspace, and `win_bugkey.py`, `bugkey.txt` for the first version, in the work copy): all nine on new keys, each used once, the old ones dead; a taken key, a taken chord, a chord for the
  screenshot, Escape on two rows, a restart, over the pause menu, Backspace on the three pages and after a restart; the changed files compile for Windows. Not tried: a real controller, Windows, macOS and Android running. The engine's `input_test.c` stops at its FDS line with and without this change; the
  new checks come before it and pass.

## The W-tank in the pause menu, Dr. Wily's direction (2026-12-31, branch `crossover/wtank-wily`)
Issue 132 and a point of issue 129 that 0.99.10 had named as fixed.
- **W-tank (issue 132):** A on it only made the error sound. It filled the cell the cursor had passed last on its way down to the tanks, so the bottom one of the column: mostly full, or not owned at all ($80). Now A takes the cursor up to the weapons
  ("CHOOSE A WEAPON" in the bottom line), A fills the one chosen, and the cursor is back on the tanks, ready for another. It starts on the weapon in use if that needs energy (on the items side too: Item 2), else on the first that does. A full one, the
  buster and the shop's things are refused with the error sound; B, START or leaving the weapons uses nothing; with nothing to fill the tank itself refuses. `mm6_weapons_fill_begin`, `on_menu_grid` (38:9468, a new hook: MM6 does not look at B in that
  loop), `mm6_tanks_fill`. The Use-tank button in play fills the weapon in use, as before.
- A new hook needs its site in `game.toml` (`crc32` of the 8 bytes there), or the program stops at its start.
- **Dr. Wily in the Wily Machine's phase 2** looked away from Mega Man still. He is not the cockpit (the controller, which 05b478c turned) but part 1, which came in as a tread with the flag for right. MM1 clears that object's flags at the phase change
  (`$0431`); so does `P_BREAK` now.
- Checked, one run each: two tanks one after the other, a full weapon, B, START, Item 2, nothing to fill, the M-tank, 16:9, two players, the Wily fight to its end, the Windows compile check. Phase 2 beside MM1 itself. Not tried: online play, a real
  controller, Windows, macOS, Android.

## Three F9 reports: Splash Woman, Turbo Man, Ring Man (2026-12-31, branch `crossover/f9-three`)
- **`20261231-121021-f8a68c`, Bass gone after a weapon capsule (Splash Woman, screen 18):** with the buster out and the Energy Balancer, 3B:949C looks for the emptiest of MM6's own nine weapons. The shop sells the balancer to anybody: with none of the
  nine it took what was left in `$01` for the weapon, and `$11` there is `$0699` itself. The capsule counted that up to 10, 38:856A jumped into nowhere, and he became an object that takes itself away. No death, so no restart. Now `on_balance`
  (`mm6_weapons.c`, a new hook in `game.toml`): **the balancer counts every game's weapons**; with nothing to fill the capsule is just gone. Before, it never filled a crossover weapon.
- **`20261231-043825-cff298`, Proto Man walks backwards (Turbo Man, screen 3):** while the first truck comes in the stage turned him to the left, but only his picture (`$03B7`), not MM6's own word for it (`$03CE`), which it compares with the side that is
  held. RIGHT was "already right", so he walked right looking left until LEFT was pressed. Everybody, not only Proto Man. `face7` (`mm6_e7.h`) sets both, and leaves a slide alone. The machine in MM7's Wily 4 had the same fault; Forte's defeat (Wily 2)
  uses it too. MM2's to MM5's scenes are right already: `b2w_lock_input` puts it straight as it lets him go.
- **`20261231-165346-6fc561`, the light bridges (Ring Man, screen 2; issue 104 too):** the light's end was drawn over the end blocks. MM4 has these objects behind the background (flags `$B8`). It was also mirrored on every bridge that runs to the right:
  the ragged side went ahead, with a gap behind it. Both as in MM4 now. **That some stand still is MM4's way:** a bridge moves only while he is on it, and not on every end block. Screens 0, 1 and 2 were filmed beside MM4's own port, all three bridges of screen 2.
- Checked, one run each, the build before beside it: the capsule with `$01` = `$11` (he vanished, now he stands) and with Atomic Fire at 5 (filled to 15), the truck (picture and direction apart in 785 frames, now 0), Wily 4's machine (796, now 0), the bridges.
  The Windows compile check passes. Not tried: Forte's defeat, two players, Bass himself with the capsule, Windows, macOS and Android running.

## Places where players could not go on (2026-12-31, branch `crossover/dead-ends`, issues 127, 128, 130, F9 `164542-2165e5`)
- **MM10's Wily 1, second archive room (130):** after the fight the camera was let go to the right (`$71` 3), but the way on is down. A step to the right took the picture off the page, he fell to death, the fight began again (2 of 5 runs). `mm6_c10_archive.h`: that room's
  camera stays. No boss music in the first two rooms is MM10's own way.
- **MM5's Dark Man 3 (128):** a hit while he was paralysed let him go for the knock back, and the stopper parked him again, now with the parking loop itself as the saved address: no control and no menu for good. `stopper()` parks once (`h->aux`).
- **MM4's Wily 1, page 12 (127):** the ladder out of the water. The converter turns a ladder's last cell into air when no way goes on below it (MM6's ladders end over the floor); water counted as "no way". Now it stays over water. 16 ladders are one cell longer (Dive, Doc
  Gemini, Star, Pump, wily9-2, wily10-3, Endless 5 and 18).
- **MM4's Wily Capsule (127):** the orbs that show where it comes back flew six screens to the right of the room: MM4's screen number was taken as an offset. `teleport()`.
- **The Mega Buster button with B (127):** held together, the weapon's shot became a charged buster shot, and the charge went on when the button was let go. The weapon in hand goes first now, and letting go ends the charge (`mm6_host.c`). The Capsule needs the Pharaoh Shot's ball.
- **Nitro Man's traffic (F9):** it drove on over the select screen, the shop and the pause menu, whose letters it broke, and left its boxes there (all 14 objects full after 11 seconds of menu on a truck road: no hit boxes for the next car, no slot for Rush).
  `mm6_en9x_tick` runs only in play and with the menu shut, for all of MM7, MM9 and MM10; Sheep Man's blocks had been in his menu too.
- Not reproduced: MM7's double ladder in Wily 2 (130); the lasting lock after a pause in Nitro Man's stage (here the boxes went a second after the menu); 70/71 bosses after a forced end (128, the save file would tell). Seen, not changed: the beams of MM9's Wily 4, page 2, stand in
  the pause menu.
- A test's memory: `--mem-out` prints one and the same area each frame; read a save state (RAM from byte 91).
- Checked, one run each: every point above beside 0.99.9 or 0.99.10, the report's own recording, six of the longer ladders, the pause in 16 stages of MM7, MM9 and MM10, MM6's 168 pictures and eight routes (366 of 366 as 0.99.11), the Windows compile check. Not tried: two players,
  online, macOS, Android, a real window, Dark Man with Proto Man and Bass, the ladders of Pump Man, wily10-3 and Endless.

## Update now (2026-12-31, branch `crossover/self-update`)
- The launcher's line about a new version has a button that downloads it, checks it and puts it in place (user, 2026-12-30). How it works, file by file: `docs/TECHNICAL.md`, "Update now". The code: `src/mm6_selfupdate.c`; the button: `recomp-ui`,
  `docs/UPDATE_CHECK.md` there.
- **Every release from now on:** `tools/crossover/sign_release.sh VERSION DIR` over the five finished files, and `SHA256SUMS.txt.sig` goes up with them. Without it players only get the link. The private key is on the maker's computer alone, never in git.
- **Before a release goes out,** `tools/crossover/qa/selfupdate_test.py` with the version players have and the new, signed files, on Linux and in Wine (own `WINEPREFIX`, with a `curl.exe`), and `qa/update_server.py` for the Mac and Android. A broken updater
  cannot repair itself. The first release with the button is still downloaded by hand.
- Found while testing: on Linux and Mac the check itself wrote its answer into the game's folder, so nobody with a read-only folder ever saw the line; it is in the temporary folder now. On Windows, single files were not removed after an update (the next one
  would have been refused), and a program that `Play.bat` had brought back after a cut could not be put right while it ran.
- Checked, packed 0.99.11.1 to 0.99.11.2: Linux, the button, every refusal (forged, unsigned, damaged, cut line, stopped, closed, own build, read-only, a program that does not start), and an end, a failure and a cut at each step; Windows in Wine, the same without
  the last two refusals and with the cuts alone; macOS 27.4 by ssh and with a quarantine mark; Android on the emulator, with "no" first. The download itself also from GitHub. Not tried: a real Windows PC, a real phone, the Mac app in /Applications.

## Mega Man 7's Wily 4: black screen at the pause menu after a rematch (2026-12-31, branch `crossover/mm7-rematch-energy`, F9 `20261231-193402-678216`)
- **Every rematch won there left him with 127 energy** (0.99.9 and 0.99.11), and the next START froze the game: the pause menu draws a bar of that length over MM6's memory (`$0000` and up get its tile `$0B`). The report says "MR. X 4" because `$51`, which names the stage, was `$0B` by then too; its "stage" field has the right one, `wily7-4`.
- **Why:** `mm6_wily7h_risen` runs when the beam is gone. His object is taken away by then and its energy is `$FF`; `warp()` read that and kept `$7F`. MM7's is the only castle that reads it after the beam; all others do before it. `take_energy` reads it before he beams away now.
  `mm6_coop_warp` gives at most 27 with one player too, as it did with two.
- **Two players:** the first one came back with the other one's energy (9 for 5). Right now, by the same change.
- Replaying it: the player's cartridge image has another hash than ours (other ROM or DLC files), so the tool refuses the states. The hash (bytes 12-15) of copies set to ours: all 12 segments matched frame by frame. `replay_diagnostic.py` also refuses the game buttons above L and R
  ("unsupported game input bits"); a private copy with X and Y in its two lists was enough.
- Checked, one run each, 0.99.11 beside it where it says so: the player's own inputs from the win to START (0.99.11: black, now the menu), Burst Man then START (0.99.11 too), Spring and Turbo Man, the eighth win (page 12), 16:9, Proto Man, Bass, two players (0.99.11 too), energy 5 kept each time; MM9's
  teleporter and the routes chill and special10-1 as in 0.99.11; both files compile for Windows. Not tried: the other rematches, Megalopolis, online play, Windows, Android, a real window.

## The rest of issues 128 and 130: MM5's castle, MM9's Wily 2 (2026-12-31, branch `crossover/castle-rest`)
- **The Met train's shots (128):** he could not slide under them (Charge Man, Dark Man 2). MM6 measures from his middle and with its own box; MM5 has a reach of its own. `mm5_out_of_reach` (`mm6_enemies.c`, called at 38:8F80 beside MM1's to MM3's) for all MM5 kinds but
  the stage's boss: 10 x 14 for the shots' box, half the kind's box + 5 / 10 for bodies (castle kinds as before), 7 less in height and 2 px lower in a slide.
- **Dark Man 2's and 4's barrier (128):** MM5 asks for the boss's hit before the pieces', so a shot that touches both hurts him. MM6 took the piece first. `dark_behind` lets the shot go on when it is over the boss as well.
  Dark Man 2, 16 moments: full charge MM5 8, before 1, now 7; plain MM5 8, before 1, now 8. Dark Man 4: no difference at 48 moments, and MM5's own lets 1 shot of 16 through; his pieces go in and out beside him and are met first.
- **MM9's Wily 2, the flower's room (130):** the clock hand went from right to 63 degrees and back. Its count is byte 0 of the stage RAM (`PR_LO`), which is also `SM_ON` of the shark at the stage's end: at $5A (`SM_MAGIC`) `shark_tick` took it for a fight left over and put
  it to 0, every 90 frames. Hornet Man has no shark. `shark_tick` leaves page 9 alone now, `shark_on` asks for the shark's pages.
- **Not reproduced:** Dark Man 2's red shield (128): MM5 and the remix have the same colours and the same pictures, with menu, charge, a death, plain, no-flicker and wide. Dark Man 4 is red in his room, from Proto Man's colours, in MM5 too. 70/71 bosses (128): no route
  and no weapon clears a bit of `$0692-$0695`; the save file would tell. The Hornet Chaser and the 1-up after the dragon (130): fetched from 11 of 12 places, after the fight as well and in Hero Mode; from the left edge, looking left, it leaves the picture first.
  In the dragon's room the 1-up is one page away and is not there yet. In Superhero Mode MM9 has weapon energy in its place.
- MM7's double ladder (130) was looked at on the MacBook and not reproduced either; 127 has a section of its own.
- Checked, beside aed3d59: the train (4 slides each), the barriers, the hand's full turn, the shark's room as before; 65 MM5 routes: 50 the same, 15 part at a hit that comes 1 to 4 frames later or not at all, from MM5's own reach; the 8 MM6 routes and MM9's two the same
  (232 of 232 pictures); all 171 routes and 79 weapons keep `$0692-$0695`; the Windows compile check passes (325 files). Not tried: the train in Dark Man 2's stage, two players, Proto Man and Bass, a real window, macOS, Android.

## The rest of Mega Man 4's castles (2026-12-31, branch `crossover/castle-rest-mm4`, issue 127)
- **Machines gone after the pause menu (Cossack Catcher, Wily Machine 4 in phase 2, Metall Daddy):** the menu clears both nametables and MM6 draws only the stage's again. A layer its owner draws once (`screen` -1) stayed empty: only the sprites were left. `mm6_layer4.c` keeps
  `$400` of the CIRAM when the layer goes off, and puts it back when the menu closes (record `mm6.layer4n`, only written while a menu is near). **Any new boss with a layer of its own has this for free.** The report said "after 2 or 3 hits": not seen without the menu, with 76 weapons.
- **Rain Flush, "the final shot" at Bright Man:** MM4 fires while anything is left on the bar, and the last shot empties it (3C:$8E95, 3F:$FD75). `wpn4_can_pay` asked for the whole cost, on a bar that counts one lower: 6 shots for 7, and Bright Man's 28 hp are 7 x 4. All ten MM4 weapons
  use it; it matters for those that cost 2 or more. In his own stage too.
- **Cockroach Twin:** 18 more anims, room for 16 (`mm6_enemies4x.c`): the small and the large shot were left out and showed the boss's first frame. Room for 32 now, and a line on stderr when a kind reaches it.
- **Spike blocks ($B5):** MM6 stands him 19 px above a block's middle, MM4 20: the one pixel put him in reach of spikes that point sideways. The box is 8 px lower in a slide ($F95D) here and for the Square Machine's lower blocks, which he now slides under.
- **Floating platforms ($5D):** hold him up to 23 px off the middle as MM4 does (18 before), `on_platform`. A sleeping one is not drawn. **That they come only when he is within `$60` px is MM4's own way**, unchanged.
- **F7 states: the cartridge image changed (the roach's pictures), so older ones do not load.** The release notes must say so.
- Checked, one run each, the build before beside it: every point; MM4's own port for the blocks, the platforms and the roach; the Catcher's menu in 16:9, with two players and as Bass, and an F7 state made inside the menu; the platforms in 16:9, with two players and as Bass; the slide as Proto Man and
  Bass. Not tried: online play, the Catcher's menu during its last dialogue, the other bosses that draw their own layer (MM2's, MM3's, MM5's), Windows, macOS in a window and Android running.
- **Open: "F9 closes the game" (127, Windows).** Not reproduced, nothing changed. Reports from several other Windows PCs arrive. His 19 MB are a whole report, so it was written before that. The key can be changed (above), and the settings menu's System page has "Report a bug" without any key.
- Seen, not changed: weapon 45 holds the Catcher still for as long as it is fired, and does no damage; Cossack 1 has 29 sprites without a tile (`MM6X_DEBUG`).

## Mega Man 10's Wily 1: the picture ahead of him after the first Archive (2026-12-31, issue 130, F9 `20261231-193919-bc4e47`)
- After the fight the first room's camera was let go (`$71` 3). Page 4 is a room of its own, where MM6 keeps `$71` 0 (measured as the player walked in): the camera went along for 112 px, then the door scrolled its 256 from there. It ended at `05:78` with him at `05:12`: stuck, and every page after it wrong.
  The change for the second room (above, "Places where players could not go on") had left this one as it was. Both keep `$71` 0 now (`mm6_c10_archive.h`).
- Checked: the player's own recording, 0.99.12 beside it: stuck there, now the camera stops at `05:00` and he walks on to page 6. The Windows compile check passes. Not tried: two players, widescreen, Superhero Mode.
- Not in 0.99.12 (its notes name the fault), released with 0.99.13. A short scene for it: page 4, the balls' energy set to 0, then RIGHT through the door; 0.99.12 is 154 px off behind it every time.
- `qa/selfupdate_test.py` needs `xvfb-run -a -s "-screen 0 1280x960x24"` (Linux also 1280x720): on the 640x480 that xvfb-run takes by itself the button is elsewhere, and cases that expect a refusal pass without a click. Wine keeps the first screen size it saw: use a fresh prefix.

## The AppImage (2026-12-31, branch `crossover/appimage`)
- A second Linux download, one file with everything it needs (user, 2026-12-31). How it works: `docs/TECHNICAL.md`, "The AppImage". The scripts: `tools/appimage/`.
- **Every release from now on has five files.** After `package_release.sh linux`, in the container of `tools/appimage/Dockerfile` (`docker build -t mmremix-appimage tools/appimage`: the Linux build's packages and three more):
  `docker run --rm --user $(id -u):$(id -g) -e HOME=/tmp -v $PWD:/w mmremix-appimage /w/src/tools/appimage/build.sh /w/out/MegaManNESRemix-VERSION-linux-x64 /w/appimage /w/out`. About 25 seconds the first time, then 3. `sign_release.sh` stops without the file, and the
  upload has to name it. Keep the folder `appimage` for the next release: SDL and AppImage's runtime are in it.
- **Before a release goes out,** `xvfb-run -a tools/appimage/test.py OLD.AppImage NEW_DIR WORK`, under half a minute. OLD is the AppImage players have.
- **0.99.13's AppImage is a release of its own** (user, 2026-12-31): tag `v0.99.13-appimage`, not "Latest", so the launchers still see `v0.99.13`. Its program is 0.99.13 with this section's changes. From the next version on it belongs in the normal release, or its players get no "Update now".
  **Online identity:** players match by a hash of all sources (`nesrecomp_net_source_identity`), so this build, with its changed updater, could not have played with 0.99.13. It was built with 0.99.13's identity (`net_source_id.cmake` run over that source); 6 of 6 matches with the released
  `.tar.gz` ended in the same state, and with its own identity it was refused. Only right because nothing of the game changed. In a normal release all files come from one commit and this is not needed.
- Players of the `.tar.gz` stay with it: "Update now" takes the kind of file that runs. The start script deletes nothing in the player's folder, so a data file that a later version no longer has stays there. When a mod's package is taken out or gets a new version, look at that.
- Found while testing: the update starts the new version once from one of SDL's threads, and those hold signals back. An AppImage inherits that and could never end its folder: two programs and two folders in `/tmp` were left after every update. `spawn` gives a new program no blocked signals now (Mac and
  the `.tar.gz` too). Debian's `patchelf` does only one of two changes in one call.
  Two first starts at the same moment broke each other's copy of the data files: the start script has a lock for that now (`.appimage-lock`).
- Checked, 0.99.12.1 to 0.99.12.2 with a key of its own: the button, every refusal, a failure, no power, a read-only folder, unpacked, without FUSE, five first starts at once (15 cases); the `.tar.gz` updater (31 of 31); 6000 frames of the route chill, the same state and picture as the `.tar.gz`; a real window beside the `.tar.gz`, a bug
  report kept in the right folder (the `.tar.gz` still keeps its own beside the game, 0.99.12 beside it); settings, `saves` and `mods/state.toml` moved over from a `.tar.gz` as the README says; that it starts on Ubuntu 24.04, Fedora, Arch and Debian 12, with our FreeType and HarfBuzz where there are none; the Windows and Mac compile check of the changed files. Not tried: a Steam Deck, Ubuntu 22.04 itself, a controller, a whole game by hand in it, a real `.progress` file moved over. "Update now" on a Mac with the changed `spawn` works.
- For the next test with F9: a press by `xdotool` in Xvfb is lost about every second time, in 0.99.12 too. Look for "bug report open" in the log and press again. A report that could not be sent goes out at the next start of that copy: rename its `not-sent` file.

## The rest of the Mega Man 1 list (2026-12-31, branch `crossover/issue-129-rest`, issue 129)
- **Yashichi (Wily 4):** it was there again after a look away. Taken, it now sets its bit in `$0650` as MM6's own items do (`mm6_boss1x_stub.c`).
- **Copy of Guts Man, the wrong head in a jump:** the arena needed 107 sprite tiles of the 96 there are, so ids were shared, and two that show together had the same one. The frames of the first game's kind that none of his anims shows any more take no tiles now (`mm6_enemies1x.c`).
  Wily 2's room 10 (copy of Mega Man) still has 124; nobody has reported anything there.
- **A Robot Master after your death:** MM1 runs `boss_fight_controller` only while `$2F` is 0 (7:C219), so all six stop where they are, Guts Man in mid-leap too, and shots fly on. Here Guts Man went on hopping, and faster, as the quake he waits for ended at once. `mm6_boss1_over`
  (`mm6_boss1_guts.c`): nobody alive, no turn. With two players: when both are gone. Compared with MM1 in fceux for Cut Man and Guts Man; the other four by MM1's code.
- **Super Arm:** MM1's own pictures with a hand up at the block: stand, step, run, jump (`MM6_WPOSE_CARRY`, `mm6_wpose.c`), read from the player's ROM. Only Mega Man with his helmet; Proto Man, Bass and Mega Man without it keep the throwing pose, there are no pictures for them.
- **Sliding on a Magnet Beam or an Item:** he fell through the beam and the Item cut the slide short, as his feet were counted 3 px too low in the slide (box 3 is lower by as much as it is flatter). `feet_down` in `mm6_weapons.c`, for every platform of a weapon. A slide works there now as on the ground.
- **Left as it is, being the original's:** the lift of Wily 4 has no engine sound: `$23` is asked for in one place only (05:$BA6E), in Guts Man's stage. Read in the code, not heard: the lift never came into view in the fceux runs. Rush's tail was here too; he wags it since (next section).
- **F7 states: the cartridge image changed (the copy's frames), so older ones do not load** (tried: "save state of another program"). The release notes must say so.
- Checked, one run each, the build before beside it: every changed point; all six Robot Masters, a fight and a death; the block as Proto Man and Bass; Guts Man's copy with two players. Not tried: the carrying pose in widescreen (he was hit before he got the block), Rush and the balloons under a slide,
  Windows and Android.

## Rush wags his tail (2026-12-31, branch `crossover/rush-tail`, issue 129; user: "Let's make rush wag his tail")
- **Rush Coil, while he waits:** tail up, tail back, 4 frames each, as MM9 and MM10 do it (`obj_dat.bin`, set `$109`, motion 0). MM3 and MM4 hold him still, so this is a choice, not a fault of the remix.
- The picture is MM3's own: the sprung Rush has his tail to the back, in two tiles (`$7D`, `$7F`) which, without the coil's edge, take the place of the waiting picture's (`$73`, `$76`). `tiles` in `mm6_wpn3_coil.c` does it each frame in CHR-RAM: no new picture in the source, nothing in the
  cartridge image, and older F7 states are not touched by it.
- In his last 136 frames he blinks, 4 on and 4 off. There the tail goes at half the speed, or only one of its two places would be seen.
- Not for the Jet (MM9's has a flame, and a still tail), the Marine, the sprung Rush, or Bass's Treble.
- Checked, one run each: the wait to its end, a bounce, looking left, 16:9, two players, Proto Man, Bass. Not tried: Windows and Android.

## Infinite lives and screws, and Mega Man 2's Difficult (2026-12-31, branch `crossover/issues-131-133`, issues 133 and 131)
- **OPTIONS -> CHEATS: INFINITE LIVES, INFINITE SCREWS** (`cheat-lives 1`, `cheat-screws 1`; QA: `MM6_CHEATS` 8 and 16). An F9 report's `Cheats:` line has both.
  - Lives: a hook at 38:8E8A, MM6's `DEC $A9` of a death, adds one first. Megalopolis counts the death all the same (`mm6_megal_spared`), an Expert run goes on after it, and EXIT STAGE costs nothing there. An Endless run still ends with a death. Such runs set records, as with the other cheats.
  - Screws: the shop shows 999 and takes none. The player's own count is kept, saved, and back when the cheat is off.
- **Mega Man 2: NORMAL or DIFFICULT** (user: a popup when one of its Robot Masters is picked, with an icon beside each version completed; not an option). `menu2_draw` in `mm6_select.c`; gold cup or its outline from `mm6_sellook.c` (`mark_tiles`). Every character gets it and has cups of his own.
  The castle does not ask and is Normal's. Endless, Megalopolis and the rematch room are always Normal (`mm6_crossover_mm2_difficult`).
  - In MM2 all enemies have 20 hp; the damage tables are Difficult's and Normal doubles them (`0F:apply_difficulty_modifier`). The same for its bosses (`0B:A929`; user, after the first build had them alike: "Make bosses take double damage on normal"): `mm6_crossover_mm2_boss` doubles every hit, whatever the weapon, in `boss_hits`, `b2w_hits` and the Alien's `hits`. A plain shot takes 2, on Difficult 1 as before: 14 or 28 shots. All that is always Normal has it too: the castle with its rematches, the rematch room, Endless and Megalopolis. Time Stopper's drain is not doubled, as in MM2; Picopico-kun and the Boobeams count as enemies and had it already. The remix counts an enemy's hp in plain shots: `full2`, `hits2` and `free2` in `mm6_enemies.c` give MM2's number of hits
    for each weapon in both versions. Normal's arithmetic is as it was.
  - Not taken over: Difficult's own table of what enemies leave behind. MM2's enemies leave what MM6's do here, in both versions.
  - QA: `MM6_MM2_MODE=0` or `1` sets the version and skips the popup. **Routes and F9 recordings from before this that pick a Mega Man 2 Robot Master need `MM6_MM2_MODE=0`,** or the popup takes their next button. A report says which version was on.
- **Save version 36** (416 bytes; file bytes 415-420: what the one who plays has completed on Normal and Difficult, then the other two). In older saves what is beaten counts as Normal. 0.99.14 and older do not read it.
- F7 states of 0.99.14 load (tried: the select, Air Man's stage). The select's own had no cups' tiles, so the popup puts them in itself when it opens.
- Checked: with Normal and the cheats off, the 254 routes are as 0.99.14's (`x-exit-stage` picks Heat Man from Mega Man 2's page and has `MM6_MM2_MODE=0` now), and MM6's eight stages frame by frame. 910 hits with the buster and all seven of MM2's weapons that hurt, 33 pairs of enemy and weapon: every one as MM2's own tables ask for.
  Air Man won on each version, by Mega Man and by Proto Man, and each one's cups after a restart; a save of 0.99.14; an F7 state made in the popup and on Difficult; Endless and the rematch room the same with either version; Japanese, 16:9, without the games' own select screens; MM9's popup as before.
  Lives: five deaths from the last life, two players, an Expert run with two deaths to its end. Screws: one thing bought, the own count in the save. Not tried: online play, a real window or controller, Windows, Linux, Android, the cheats switched on in the pause menu, EXIT STAGE in Megalopolis with the lives cheat.
- Checked for the bosses: 287 hits on the eight Robot Masters, plain, charged and with six of MM2's weapons, on both versions, each as the tables ask for (Metal Man dies of one Metal Blade on Normal, two on Difficult); the Dragon and Guts-Dozer 14 shots (0.99.14: 28), the Alien 2 a hit; the rematch room and a castle rematch
  take Normal's damage with Difficult chosen; six stages of other games as 0.99.14's. Not tried: a whole fight by hand, the weakness chart's picks from other games one by one, Endless and Megalopolis. `x-air-boss`, `x-metal-boss`, and the other routes in which one of MM2's bosses is hit, differ from older builds now.
- **Roadmap (user, 2026-12-31): a Normal and a Difficult version of each stage, in the games that have nothing like it yet.** That is all but MM2 and MM9 (Normal, Hero, Superhero). MM10 has an Easy and a Hard of its own (difficulty byte 0, 1, 3; the numbers are in `mm10/BOSS_*.md`), but the remix plays only its Normal. Not started.

## Spanish (2026-12-31)

- User: "lets work on spanish translation"; both kinds, Latin America's and Spain's, as two choices under LANGUAGE; the weapons keep their English names.
- `MM6_LANG_SPANISH_LA` (2 in the settings file) and `MM6_LANG_SPANISH_ES` (3). `told()` looks in Spain's short list first, then in the shared one. Spanish needs no Japanese games, so LANGUAGE is never grey; only its Japanese is refused without them.
- Accents, Ñ, ¿ and ¡ come from MM9's `font_pal.bin`; all other letters are the screen's own tiles. A Spanish letter's number is below 256, as a tile's is: where both can stand (`Mm6Letter`), `mm6_words_read` adds 0xF000 to it. Forgetting that lost the accents in the widescreen jukebox.
- An overlay letter shows only where the cell holds the line's blank tile. So a line that is longer than the English one is cut where other tiles begin (MM6's newspaper, MM1's ending, MM3's and MM4's weapon-get screens): shorten the text.
- MM9's story and ending: Capcom's `m_demo01_sp`, `dm00_txt_sp` and `dm04_txt_sp` (Spain's) from the player's files, 30 story pages in place of 28. Latin America has its own words for nine of them (`MM9 SAY n`, `MM9 PAGE n`). MM10 has none: `MM10 PAGE n`, `MM10 SAY n` (a long one goes on under `n+`), `MM10 DAYS n`.
- Still English, as in Japanese: the launcher, staff rolls, online matches, letters in pictures (PLAYER SELECT, OK, BACK, STAGE SELECT on MM9's page).
- QA: `MM6_LANG=4` Latin America, `5` Spain, `6` Rockman with Latin America's.
- Checked on Linux: almost every kind of screen by eye; English and Japanese the same as before in 45 scenes each; states saved before load. Not tried: Windows, Mac, Android, a real window beyond the launcher. Nobody who speaks Spanish has read it: the release notes must say that it is a machine translation.

## The weapon poses sat a pixel off (2026-12-31, branch `crossover/issue-135`, issue 135)
- With his helmet on, Mega Man is MM6's own sprite, and only a weapon's pose is a picture of MM9's or MM3's (`mm6_wpose.c`). He stands a dot lower in MM6, so each throw and each Hard Knuckle lifted him by one, on the ground, running and on a ladder; the
  running throw also put him two dots back, and the wet concrete picture was one too high. All are moved where they are loaded (`move`, in `load`). In the air they were right.
- Measured against MM6's shooting pose at the same frame, whose body is the same: every outline dot fits at no shift, standing, running both ways and in the air; on a ladder by eye too (its black rungs are counted with him). Seen as well: Gravity Man's reversed gravity, widescreen.
- **Left as it is:** without his helmet, and as Bass, a throw in the air (not a buster shot) is one dot lower than the jump. That is so in MM9's and MM10's own sets (frame 13), where all of his pictures are from. Proto Man's are his sheet's and were not touched.
- Only pictures changed: F7 states of the build before load. Not tried: two players (the same drawing).

## Exits to the side that fired a screen early (2026-12-31, branch `crossover/f9-wily10-limbo`, F9 `20270101-040040-1ea5a8`)
- The player: "Going from screen to screen... the game left me stuck in this limbo in MM10 Willy Stage 1". Page 10 there is a fork, entered from above: right to page 19, or left over pages 9 and 8 and down. **The left way never worked:** at `9:FF` the exit to
  the right fired, the camera scrolled its 256 px from `9:D6` and ended at `19:D6`. Pages 19 and 20 loaded at once, page 20's scroll object took page 19's place, and one more step put the picture on a page he was not on.
- Why: MM6's exits to the side (`3E:D441` boss door, `D64F` right, `D6AF` left) look at the low byte of his x only (`>= $F0`, `<= $10`). In MM6 he is always on the room's own page there. Here the exit can stand on the last page of a row that scrolls; while its scroll
  object is still in the picture, the last 16 px of the page before count as the exit as well. `mm6_crossover_exit_beside` asks for the page too: in `on_side` (`mm6_jetski5.c`, the hooks that were there) and for the partner in `room_candidate` (`mm6_coop.c`).
  Crossover stages only: MM6's own stages take the old path (read in the code, not run), Wave Man's jet ski is as before (its route). The exits up and down ask for his height and are not part of this.
- Checked, old program beside new: all 143 rooms of all games with such an exit or door, and 20 more in rooms of one page. A screen early: the old one fired in most of them (in every game), the new one in none. At the edge itself: the same in all. Turbo Man's two
  exits to the left; two players in four rooms; the left way in Wily 1 down to page 11 and the right way to page 19; 12 recorded routes, 398 pictures, all the same. Not tried: online play, Windows, Linux, Android.
- QA trap: a route that holds him in the air (`HOLD 04CB`) gets him hit or stuck in a wall after a while, and he is back at the restart point: look at the first 60 frames, not at the end.

## Energy 0 is the last bar, not death; a guard for off the picture (2026-12-31, branch `crossover/f9-wily`)
- **`20270101-043052-0187f4`, MM9 Wily 4: stuck after the rematch with Concrete Man.** Energy 0 is his last bar: MM6 kills him when it goes below that (38:8EE5, `BPL`). Our code asked for more than 0 in some 30 places, so on the last bar a won rematch did not count and nothing came after it.
  The same slip shut teleporters (MM2, MM3, MM4, MM5, MM7, MM9, MM10 castles, rematch room, Endless), MM3's shutters and the beam out after a win, and switched off much of MM7's, MM9's and MM10's stages (`pl_alive`: lifts, currents, belts of their own, holds and quakes).
  All say `!(energy & 0x80)` now. **Never test the player's energy for 0.** `mm6_coop_warp` takes the last bar along; before, it filled him up.
  - Checked: the report's own frozen game goes on: the win counts, back to the teleporters, the next rematch begins, all on the last bar. **The other places have the same change but were not tried on the last bar.**
  - Tried since, the program before this fix (`65d3fb8`) beside the new one, with one bar (branch `crossover/f9-last-bar`): rematches and teleporters of MM2, MM3 (all eight each), MM4, MM5, MM7, MM9, MM10 and the rematch room, two of MM3's shutters, the end of MM7's Wily 2, Endless of MM3 and MM9. The old one stands
    still in every one of them, the new one goes on. His energy through a teleporter with 16 bars and with one; two players (one bar stays one bar, a fallen partner comes back full); three real deaths; 18 recorded fights with normal energy, the same log line for line. Not tried: MM10's Endless, online.
  - Three of MM7's attacks write his energy themselves and killed him one bar early: Guts Man's machine at the ceiling, Turbo Man's car at the wall, Shade Man's drain. Now only below 0, each tried one bar above, at and below. The F9 report's "energy n of 28" counted one too few.
  - His other complaint, the quakes and the concrete again and again, is as our notes have MM9's numbers (70 frames' stun on landing, not in the air; 40 presses out of the concrete). In his 4:3 picture the quake's frames are clean. Nothing changed there. Guts Man's (MM1) looked at since, with the player's options: off by exactly MM1's 8 px or still. While it is up the lowest 8 lines are black: known, see `shake()` in `mm6_boss1_guts.c`.
- **`20270101-040040-1ea5a8`, MM10 Wily 1:** its cause is the exit that fired a screen early, found and fixed in the section above. This branch had looked only at screens 19 and 20 and not at the way left from page 10.
  - From before that was known there is a guard in `on_cam_end` (`mm6_jetski5.c`), kept as a net: camera at rest on a page and he on another: back to the edge he went over. 38:8F2A corrects only the low byte of his x and would leave him in the page before for good.
    It writes `[crossover] off the picture at ...` to the log. If that line ever comes, something else has put him there: look for it.
  - Checked: a step put in by hand over either edge; the report's frozen game (he comes back inside screen 20's wall, loses a life and starts again at the checkpoint). Silent in 10 wins of MM9 / MM10 stages and 18 of the crossover routes.
- Not tried: two players, Windows, Mac, Android. F7 states keep loading (code only).
- QA trap: most crossover routes from before the select had its many pages stand in the select now, and a comparison of two programs says "same". They need `MM6_SELECT_PAGE=6`, `MM6_WPN_BEATEN=FFFFFFFF`, and `1530 LEFT`, `1600 A` in place of `1600 START`. Look at the pages he was on, not only at "same".

## Item 2's garbled picture and the Air Tikis (2026-12-31, branch `crossover/issue-134`, issue 134, F9 `20270101-015542-8373a4`)
- **A weapon fired while its name is up was drawn with the letters** for 2-3 frames (every weapon, MM6's own too; the report was Item 2's). The name borrows `$71-$78`, the weapon's own tiles, and gave them back two frames after the shot. They go back in the NMI now, right after the first sprite
  list without the letters is sent (`on_sent` at 3E:C02E, `mm6_wname.c`; `mm6_weapons_retile` puts the weapon's tiles in at once).
- **Air Tikis in widescreen:** two or more of them share a BG palette, and MM2 hides it (`$42`, `$43`) just before the next one comes into its 256 px. A wide picture showed that one before, in the last one's colours; then it went out, and faded in once more. Each one keeps for itself now
  whether it has faded in (`s_tikis`, `mm6_enemies_air.c`, in the save state; cleared at a restart). Outside the console's picture it is drawn by that (`tikis` in `mm6_world.c`), and one that has faded in keeps its colours on the way back too, where MM2 leaves an invisible head with horns. 4:3 is as MM2 has it.
- **Shots bounce off a Tiki's face** with the clink, as in MM2 (class `$A0` swallowed them; `CLS_DEFLECT` now).
- **Not changed:** the Fan Fiends' 5 hits are Mega Man 2's Difficult (issue 131).
- Checked, the build before beside it: the report's own recording; seven of the other games' weapons and six of MM6's own, a quick double switch, the pause menu with the name up, two players; the flight over the first six Tikis and back in 16:9, a death between them, three shots at a face with the sound; the same flight in 4:3, 202 pictures, all the same.
  Air Man's room: the fight in 16:9 and 32:9, and the way in through its door. Save states made before load. Not tried: 21:9 and 32:9, the split picture of two players over the Tikis, online play, Windows and Android.

## Scenery right of every boss room (2026-12-31 to 2027-01-01, same branch `crossover/issue-134`): the Robot Masters
User: "i'd like to extend the R side of each boss room like this. lets go boss by boss so i can approve the design" (after Air Man's clouds).

**State, 2027-01-01**
- Committed and merged into main with issue 134's fixes 2027-01-01 (user: "Merge and push"). Not released.
  The merged build (`new29.exe`) against the one before (`new28.exe`): 40 rooms, the flight over the Air Tikis, Air Man's fight and seven weapons' names the same, but for Mega Man's own pictures, which sit a pixel lower since issue 135 (throws, the punch, in Concrete Man's concrete). Every file compiles for Windows too.
- **Done, approved and in the table:** the Robot Masters of MM1 to MM7, MM9 and MM10, with Enker, Punk, Ballade and Fake Man, 74 in all. MM6's second boss rooms (Yamato, Tomahawk, Knight, Centaur) have the same as their first.
- **MM10's eight, Enker, Punk, Ballade and Fake Man went in 2027-01-01** ("Your picks"): Blade A, Pump A, Chill A, Commando B, Sheep B, Strike A, Nitro A, Solar A, Enker B, Punk A, Ballade A, Fake Man A. Lines: `~/play910/sides/mm10/*.inc`, made by `mm10/make.py`; cards `/mnt/nvme/sides/cards/mm10-*.png` (`cards10.py`); build `new28.exe`.
  Checked with the table built in: all twelve the same as the approved pictures at 16:9 and 32:9, the 28 rooms of earlier games in `b27` unchanged; every picture of the way in (`wayf.py`) and of seven seconds of each fight, no flashes; Enker's drop (`drop63.py`); colours against the real stages (`ref7.py`).
- **The castles' boss rooms:** see "The castles' boss rooms in a wide picture" and, for the 23 with a wall at the right, "Scenery behind the castles' walls".
  Rooms whose stage goes on to the right, and bosses pulled to one side, stay as they are. MM8 gets the same when its stages come.
- Not tried with the scenery: Windows, Android, online play, two players and the split picture, 21:9.
- For the release notes: the MM6 fault below was in every release up to v0.99.14.
- **Flashes of one picture, fixed 2027-01-01:** where a room's own colours move (Solar Man's lava, Splash and Plug Man's rooms), the scenery had the room's colours for one picture at each step: `fade5` compared the moving rows, which the console gets a picture later. They are left out now (`mm6x9_moving`; `moving7` for MM7). `once.py TAG/RM` finds such flashes in films with every picture (`EVERY=1`).
  Against the approved pictures only Galaxy Man's sky differs by it, some 60 dots: stars that are dark and twinkle in his stage stood still in his room's colours before. (`same.py` also says False for Gemini C and Toad A: their `v` pictures are older than their real colours; the build before, `new25.exe`, draws the same as now.)
- **Enker's room** is no `arena` (he comes in through a hatch), so it was never asked for scenery: `ends` takes a room with lines too. Without lines its right side is the wall before the fight and black in it, as before.

**How a round goes.** The user wants a choice: two or three versions per boss, one picture each (16:9 and 32:9) with letters, all bosses of a game at once, and your own pick named. The answer is a list ("2B 7A your picks otherwise"). Only then do lines go into the table.
The user mostly takes calm, open scenes that go with the room, and some playful ones (Gemini Man's big penguin, Snake Man's giant snake). In 16:9 about five blocks right of the wall show, in 32:9 nearly nineteen; the boss's meter stands at block 4, rows 1-5: keep that place dark or plain.

Tools in `~/play910/sides`, pictures in `/mnt/nvme/sides`; `B=` the build to use, `GOVP=1`; zsh does not split `$LIST` into words. RM is the boss's number in the rematch room: MM2 0-7, MM3 8-15, MM4 16-23, MM5 24-31, MM1 32-37, MM6 38-45, MM9 46-53, Fake Man 54, MM10 55-62, Enker, Punk, Ballade 63-65, MM7 66-73.
1. `state.py RM..`: a save state in each fight (`st/RM`). Cloud Man needs `cloud7.py`: the route from the rematch room drops him into the pit.
2. `map2.py ALL.inc RM..`: the stage's pages (`map/RM.png`), and the room's page; ALL.inc has a line for every page of the stages asked about. MM10's rooms: Blade 23, Pump 34, Chill 23, Commando 36, Sheep 28, Strike 25, Nitro 31, Solar 25, Enker 30, Punk 27, Ballade 24 (stages `special10-1` to `-3`), Fake Man 28 (`special9`); ALL.inc is `mm10/all.inc`; Pump and Commando Man have pages past 31 (`SUF=b MM6_STAGE_MAP_FROM=32`).
3. Versions in a `mmN/make.py` (copy `mm9/make.py`: `W(page, first column, how many, where)`), which writes `mmN/RM+LETTER.inc`; `many.py mmN 46A 46B ..` films them, `two.py OUT 46A ..` puts them on one sheet. Look at every one: a version can be empty at 16:9.
4. `long7.py mmN 46A ..`: eight seconds of the fight (bosses who change the room's colours). `way7.py FILE TAG magma:21 ..`: in through the door, from the page before the room. `ref7.py magma:1 ..`: the real stage, to compare colours.
5. `cards9.py`: the pictures for the user (`choices.py` makes one).
6. After the answer: `put.py mmN "Magma Man=46A,.."`, build, `try.py builtin TAG RM..`, `same.py TAG 46A ..`: every one must say True, some of the earlier games' too.

**How it works**
- **The right side of a boss room** (black until now where the stage ends) can be scenery, line by line in `src/mm6_beyond.inc` (`Beyond`, `beyond`, `beyond_color` in `mm6_world.c`): each line fills columns (16 px, counted from the wall) and rows with blocks of any page of the same stage, over and over; later lines lie over earlier ones. Both sides fade in the fight, as the left one does elsewhere, so that the meters stand out (the user's choice, 2026-12-31). The user approves each boss's design; a room without lines stays black there. It comes into view with the room through a door, up a ladder or in a drop (`black`/`open` in the drawing of a vertical move); MM7's tall rooms (`mm6_world_tall`) do not draw it, but its eight robot masters' rooms are not tall and show it.
  To design one without building: `MM6_BEYOND=FILE` uses the lines of FILE in place of the table and prints the room's stage and page (`[beyond] ...`); `MM6_STAGE_MAP=FILE` writes the stage's 32 pages in the boss room's tiles and colours, once the fight is on (`MM6_STAGE_MAP_FROM=32` starts at a later page).
  The scenery has the boss room's colours, except in MM5, MM7, MM9 and MM10, where each part of a stage has its own (in MM7 its own tiles too, without a line for it): there every page is drawn in the colours it has when he is on it, its moving water too, as dark as the room is in a fade (`page_color`, from `mm6x5_colours` and `mm6x9_colours`). The longer stages of MM9 and MM10 have their maps in parts, of which only the boss's is there in his room: their blocks come from the stage's own data (`block_tile`, `mm6x9_cell`). A line with c1 -3 gives such a page the room's colours instead, whatever they are at the moment (Cloud Man's sky, which goes dark with his storm). In the other games a line with c0 -1 gives a page its own colours where the boss's room has others (the format is in `mm6_world.c`; steps make them move). `MM6_COLOURS=1` prints the background's colours each time they change; `cols.py` compares a room's with those of the pages its scenery is from.
  MM6 changes tiles and colours along its own stages, so a page there needs both lines: c1 -2 (its tiles: the stage's first with up to three of MM6's tile sets over them, and three more in turn for what moves) and its four rows of colours. Which page has which: the scroll objects (type $80 in the list at 3A:80BF, their exits and routines at 39:82EB) say it. Four of its stages have a second boss room, which needs the same lines.
- **MM6's own stages started midway had the stage's first tiles and colours** (in every release up to v0.99.14): in the rematch room Yamato Man's walls were the wrong tiles, Tomahawk Man's floor was in pieces, Blizzard, Wind, Plant and Flame Man's rooms had wrong colours; some of Endless's parts too. MM6 keeps the last tile set and palette set at a restart page (`$0685`, `$0686`); who starts a stage anywhere else has to say them: `mm6_crossover_own_sets` (`mm6_crossover.c`; used by `mm6_hub.c`, `mm6_endnes.c` and `--mm2-checkpoint`). Yamato Man's pages 16-18 need two palette sets, the second is written in `mm6_endnes.c`. Checked against the recorded whole runs: every part and arena of MM6's Endless and the eight rematches.
- **A Robot Master's shake** (Guts Man's landing) now moves both sides with the room (`jolt`); before, only the room moved. Castle rooms keep their sides still: there a scroll moves a boss drawn in the background.
- Checked: the picks of MM2 to MM7, MM9 and MM10 from the table against the approved pictures, all the same (Air Man and MM1's six: no such comparison on record); the ways into the rooms of all these games; MM7's and MM9's fights for eight seconds or more, Cloud Man's storm among them; MM9's colours against its real stages.
- Seen, older than this and left alone: Tornado Man's clouds and Plug Man's screen change colour the moment he is in the room (Solar Man's lava, green until then, too; the room behind the door is drawn in the corridor's colours; MM5 and MM7 have `s_beside` for that, set in `picture_new`; MM9 and MM10 do not).

## The window SELECT opens, and all tanks at once (2027-01-01, branch `crossover/issue-138`, issue 138)
- User: "How about select button brings up the retry menu"; "the select menu should pause action"; "in coop, press select is beam, hold is menu"; "a tooltip first time select is pressed in coop outside menu that says hold for retry menu", 5 seconds;
  "remove exit stage from the start menu, and use the space to show all 3 tank types at once". What it does: PAUSE_MENU.md.
- `mm6_retry.c` is the window, `mm6_exit.c` the leaving. `mm6.exit.left` (3E:CD84) is registered before all the castles' hooks there, so that they see what it decides: nothing pending, or for RETRY `$F0` = 3, with which each castle picks the stage to start
  again. At 3F:F2B4 a RETRY goes on to CD49 instead of MM6's screen. The statistics look at `$F0` when the play loop ends, where it is 2: no game over.
- Save version and savestate records are as before (`mm6_exit.c`'s has the same size; `sel` is now how he leaves). The window's own state is in `MM6_KEEP` records.
- The engine has a new function, `cyc_input_tap_pad`, with its tests in `input_test.c`.
- QA: routes `x-exit-stage` (the window's buttons), `x-retry-stage`, `x-retry-castle`, `x-retry-coop`, `x-pause-tanks`; the exit routes use the window. They press A on the select (`1600 A`).
- Checked against the build before it: 245 crossover routes, MM6's eight stages and the rematch room pixel for pixel the same (the routes with `1600 A` and `MM6_WPN_BEATEN=FFFFFFFF` put in, see the QA trap above); the 13 routes that press SELECT differ. RETRY in twelve castle stages, the rematch room and behind
  a checkpoint (lives kept); every way out of Endless, Super Endless and the three Megalopolis runs; SAVE AND QUIT and CONTINUE with a real save; a state saved inside the window; a state of the build before; 4:3, 16:9, 21:9, split view, Spanish, Japanese, a custom colour. Online: two copies on one
  Mac, split and shared, up to 49 forced corrections, the same state at the end.
- Not tried: a real controller (the Back button's wait is only in `input_test.c`), a real window, Windows, Linux, Android.
- `x-mm6-ending` wins its last fight by a fixed rhythm of shots: another frame in the select and the boss may live (5 of 7 timings won). Its last part (from 26300) chooses NEW GAME since the title has CONTINUE first.
- Merged with main (issue 134) 2027-01-01 (user: "merge and push"). Not released. The merged build against the one before it: 60 routes the same; the window over a weapon's name, in Air Man's room with its scenery (RETRY from there), with two players; the tanks in 32:9.

## A random boss on the stage select (2027-01-01, branch `crossover/issue-136`, issue 136)
- X (the Mega Buster's button, C on the keyboard, BUSTER on a touch screen) puts the cursor on a random Robot Master who is not beaten yet, in any of the games; A plays him, X again picks another. How, and who counts: `select/SELECT.md`, last section.
- The cursor only goes there, the stage does not start by itself: the player sees who it is, and Mega Man 2 and 9 still ask for the version.
- Nothing new in the saves or savestates.
- Online (2027-01-01): the engine's input rows carry X beside L and R (`NES_NETPLAY_GAME_MASK`, a spare bit of the same two bytes; not in the rows of several local players, which are full). The list is the same for both: they play on the host's save, and the optional
  files are compared before the match. Either player may press it, offline with two as well. With X sent, **the Mega Buster's button works in online stages too**; before, only L + R did. The slide, the tank button and the wheel stay offline.
- Online checked with two copies on one Mac, no desync and the same state at the end in each: both players pressing (six picks, the same on both sides), a wrong guess of X itself every 45 frames (`NES_RB_INJECT_BITS=1024`: the guest's cursor went elsewhere and came back), two bosses left,
  different saves (the host's counts, the guest's file untouched), on into the stage shared and split with random buttons for 30 seconds, the Mega Buster with another weapon in hand for both players, and the C key itself in two hidden windows. Not tried: two computers, two systems, the launcher's lobby.
- Checked on the Mac, headless: 42 presses with nobody beaten, with two, one and none left, and with everybody beaten; from the special stages', the Endless and the Megalopolis page; each frame of two page turns; with the version menu and the shop open (X does nothing);
  A and X in the same frame (A wins); two players; 16:9. Not tried: a real controller, a touch screen, Windows, Linux, Android, Bass and Proto Man.
- Seen on the way, older than this: in widescreen the sides of Mega Man 3's page are garbled for the one frame a page turn waits (L / R too, the same picture in the build before): `mm6_sides.c` builds them from the new page's tiles.

## The castles' boss rooms in a wide picture (2027-01-01, branch `crossover/castle-sides`)
User: "Let's look into widening castle boss rooms where needed, as with the robot master rooms"; of three groups, "Yes, both" to the first two; then "can we make the boss not disappear on the right side of the screen? but still not allow mega man to go to the side"; for Mega Man 3's Gamma "lets draw in a wall on the right side of the screen", "actually just mirror the left side".

- **The floor goes on** in 22 rooms where only the floor ended at the console's edge: lines at the end of `src/mm6_beyond.inc`. Where such a floor is the room's own page over and over (`s_floor`) it moves with the room's scroll (`slid`: MM6's tank and skull machine shake or slide the whole picture).
  MM7's Wily Machine is drawn in its room's own page, so the floor is taken from the stage without it (`s_plain`).
- **Some 50 rooms one drops into** keep their wall at the right, which fades in the fight as the left side does (`reach`).
- **Gamma's room:** a line with w -1 mirrors the room's left side, dot by dot and before the fade. What of him waits past the wall (the hand, its spikes) is behind it (`mm6_edge_walled`, `mm6_sprites.c`).
- **Bosses whole past the console's right edge** (`src/mm6_edge.h`, `beside` in `mm6_world.c`): Guts Tank, MM1's and MM3's Wily Machines, the Square Machine, MM7's Wily Machine and capsule hand over the columns of their picture past the edge; MM6's walker stands in the other nametable whole and is read from there. Drawing only: Mega Man's limits, contact and the bosses' ways are as before (with RIGHT held for 240 pictures in seven rooms he stands where he stood).
  - The console's picture can be up to two frames older than the last one made: four are kept, a line takes the one that had its scroll. MM7's is made of dots and is known again by comparing it with the console's (`dots_shown`, 0 dots off).
  - Parts that are sprites and hidden past the edge (the jaw of Guts Tank, legs and turret of MM3's machine, the Square Machine's lifts): `mm6_edge_sprite`, asked for in every frame, drawn by `mm6_sprites_capture` without a change in play.
  - Who all at once stands there (on a TV he waits out of sight) comes up out of the dark in 24 pictures (`mm6_edge_light`).
  - MM6's other machines (tank, ball, skull) have one nametable: past the edge they would be seen twice, so they stay as they are.
- Left alone: Gamma's shoulders and Tako Trash's back have no more art; the Square Machine's middle still comes out from behind the wall at the left; a boss at the far right is under his energy bar.
- Checked: 28 castle rooms and all 49 Robot Master rooms against the builds before (only the meant rooms differ), 4:3 the same in 28 of 28, every picture of the seven bosses at the edge, the way into Gamma's room, a Windows compile. Not tried: two players, 21:9 and 32:9 for the bosses past the edge.
- Tools in `~/play910/sides`: `castle.py BUILD TAG NAME..` (`FROM=`, `UNTIL=`, `EVERY=`), `film.py` (as `try.py`, but only into new folders), `filmr.py` (RIGHT held), `castles/edge.py` and `move.py` (does the part beside jump, does it move with the rest), `castles/pick.py` (a sheet). `castles/names.txt` has the rooms.
- The 23 castle boss rooms with a wall at the right came later the same day: see "Scenery behind the castles' walls".

## Nine F9 reports from Strike Man's stage (2027-01-01, branch `crossover/f9-strike`)
One player, 426 x 240, v0.99.14; each fault seen in the player's own recording first. User: "Strike Man reports".

- `061321` **Garbled walls beside the boss way's shutter:** a switch cell in row 15 (below the picture) was drawn as well, into the colours behind the nametable's 15 rows. `mm6_crossover.c` leaves row 15 out, in every game.
- `061321` **The springer died of the buster:** MM10's mask for it ($FFFFFE9F) lets through Chill Spike and Commando Bomb's blast only. Everything else bounces and sets it springing. By the same rule the other games' ice and explosives get through (`shell10`).
- `061438` **The goal's ball went through the fists:** they are walls for it now (`fist_at`).
- `061550` **Enemies late in a wide picture:** they came in at the sides only from the same "sprite room", and MM10's are often one page long. MM9's, MM10's and MM7's tiles are loaded as they are needed and the picture has each enemy's own colours, so their next room counts too (`mm6_enemies_side`). MM1 to MM6 as before: their rooms share tiles.
- `061612` **The springer stood 2 px too low:** in MM10 its lowest row is Mega Man's. Other MM10 floor enemies were not reported and stay (the resting rocket balls are 2 px low by the same measure).
- `061700` **Rocket balls bounced off his head without hurting him:** they rose before MM6's smaller box had counted the touch. Now only after the hit, or while he blinks. A ball over him could also press him 2 px into the floor; not any more (`mm6_en9x_over`).
- `061743` **Lockers stayed empty after a death:** closed again at a start, as MM10 loads its map again.
- `061932` **Ball stand cut off at the left edge:** the NES hides the left 8 px of its sprites; the wide picture no longer does.
- `062016` **Garbled READY:** a small screw or balloon in view borrowed the five tiles READY's letters are in. Small items show once he is there.
- `062158` **He trembled between two balls:** MM6 measures every object he touches from where he was before the first one moved him, so the second lifted him again. `on_platform` measures the next one from where he is, in all added stages.
- Checked: each recording in the build before and after; random play in the ball room (pressed into the floor once in 8,684 pictures before, never after), at the goal (4 balls through a fist before, 0 after); the springer against the buster, Metal Blade, Crash Bomber, Drill Bomb, Blizzard Attack and Chill Spike; recordings from Turbo Man, Spring Man, Splash Woman and MM10's Wily 1 in a wide picture.
- Not tried: two players, a Commando Bomb that hits the springer (the same list as the other explosives), Windows, Mac, Android.

## Flashing rematch rooms, the Archives' songs, the ninth teleporter (2027-01-01, branch `crossover/issue-137`, issue 137)
- **MM7 Wily 4** (F9 `20270101-060438-bd1551`): the walls of Slash Man's, Cloud Man's and Turbo Man's rematch rooms flashed through three colours. The lamps' colour cycle runs in the teleporters' room alone, and backwards: `mm7/STAGE_wily4.md`, "The moving background".
- **MM10 Wily 1** (F9 `20270101-072015-91099d`): the boss song plays at each of the three Archives, and the stage's second song starts when one of the first two is beaten, not only after a death. The notes said otherwise: `mm10/MM10_SOUND.md`.
  `mm10_song_for` asks `mm6_c10_archives` (those beaten since the last restart), so dying before the first restart gives the first song again, as in MM10.
- **MM9 Wily 4's ninth teleporter** (F9 `20270101-070446-576b5d`, "invisible but usable"): MM9 shows only a blinking light there, as we did. It now has a tube like the other eight (user: "Add a tube"), which MM9 has not: `mm9/MM9_STAGES.md`, `mm9/DIFFERENCES.md`.
  Checked: seven and eight won, the eighth win in three rooms, a death in the last fight, falling in from above, into the tube from both sides of the platform, 16:9 and 21:9, the recording (an old savestate, with him in the tube's place too), ten pages of the stage the same as before.
- The fourth fault of the issue, MM10's bomb that does not go off, was fixed in 0.99.15 (`pl_alive`).
- Checked on Linux, headless, against 0.99.15: both recordings; how much of the picture changes in ten frames in the teleporters' room and all eight rooms (Slash 27 %, Cloud 47 %, Turbo 43 % before, 0 now; the others the same as before);
  each Archive won, a death right behind the first. Not tried: listened to by ear, without Mega Man 10's music file, two players.
- Merged with main (Strike Man's nine reports) 2027-01-01 (user: "Merge and push"). Not released. The merged build: the nine recordings of Strike Man's stage the same as in that branch's build (184 pictures), this issue's checks again.

## Hornet Man's rolling platforms and cactus, Gyro Man's shielded cannon (2027-01-01, branch `crossover/issues-139-141`, issues 139 and 141)
- **141, the platforms** (`ai_horn`, was `ai_drawer`): MM9's object is a party horn (`BLOW_BACK_FOOTING`, `$800D07B0`). Ours was the wrong way round: the coil stood at the near end of its three cells, a shot from the front set it off,
  and touching it threw him back (class 1 with no damage). Now it stands at the far end, a shot from behind blows it out away from him, and it is solid and harmless all the time. Rolling in, it goes 32 px past its place and takes the floor with it,
  waits 90 frames and comes out again. Speeds, times and the numbers of cells are MM9's; the comment over `ai_horn` has them.
  The first three cells are the stage's, so they are switch cells now (`M9_SW_HORN`, `build_stage`); the coil's box is 4 px behind its picture's middle (`make_kind` moves the picture).
  Its class is 5, which takes no hits, so `horn_shot` looks for the shots itself: every player object with damage, and Ice Slasher and MM7's weapons, which have none there.
- **141, the cactus:** it is placed inside its platform. MM9 pushes an enemy placed in a floor up out of it (`$800A36F8`); `settle` looked from the enemy's feet, already below that floor, and dropped it to the next one.
  Only for a floor with room over it: an ice breaker of MM10's Hard Mode is placed inside thick rock, and the full rule sent it to the top of the screen. Compared cell by cell for every floor enemy of both games in
  all modes, two placements change: the cactus, and a shield soldier in MM10's Hard Mode (stage b, (3935, 328)) that fell through its platform too. The DLC stages' own maps were not compared; the soldier was not looked at in the game.
- **139, the cannon $2B** (Gyro Man's, Stone Man's): it holds a shield in front of itself and lifts it only to fire. Our notes had the armour on its back (1C:99D6 read the wrong way round), so it took every shot from the front and none from behind. Class 3 while it waits and in the last phase, class 1 while the shield is up.
  Not done: after a shot has met the shield, MM5 lets shots from behind bounce too until the next firing.
- Checked on Linux, headless, against the build before: both directions of the platform, a full cycle, a shot from the front, standing on the coil, five of the eight in 16:9, the buster, Metal Blade, Ice Slasher, Danger Wrap, Wild Coil, Freeze Cracker, Concrete Shot and Triple Blade;
  the cactus's room; the cannon shot from the front waiting and firing, and from behind. Not tried: two players, Windows, Mac, Android, Stone Man's stage.

## The weapon stays in hand through the boss rush teleporters (2027-01-01, branch `crossover/issue-137`, issues 137 and 140)
- A teleporter of ours loads the stage anew, and MM6 takes the weapon off as it does (3E:CE32). Only MM1's Wily 4 put it back. Now MM2's, MM3's, MM4's, MM5's, MM7's, MM9's and MM10's do as well, and the rematch room: into a room and back.
  MM6's own teleporters load nothing and always kept it. Megalopolis runs the same castle code (not played for this).
- `mm6_controls_rearm` (`mm6_host.c`): OUT notes what each player has in hand (`mm6_coop_warp` calls it, so every teleporter that keeps the energy does), IN is said by the load that is its other end, NONE by every stage load before that.
  It goes back on in the first frame he stands, before the boss's entrance. A new castle with teleporters needs `mm6_coop_warp` at the way out and IN at the load.
- After a death, after a rematch lost and in the next stage he has the buster, as before.
- **Two players:** each gets his own back, in `initialize` of `mm6_coop.c`, where the energy and ammo go back too. In MM1's Wily 4 player 2 came out with player 1's weapon since 0.99.10: it was put on before the two were told apart.
  - `$3E` is several weapons and which one is not in RAM: `in_hand(seat)` asks for the player's own. `mm6_coop_kept` took the leader's for the other player's in an object's turn.
  - A rematch won in the rematch room is noted in `global_scene`: `mm6_hub_result` comes after the two are made one.
  - `"in_hand":[a,b]` in `--mm6-controls-log` is new, for tests.
- In savestates (`host.rearm`), so online play can step back over a teleporter.
- Left as it was: a Rush adapter comes off; Endless starts each room with the buster.
- Checked on the Mac, headless, against main before it: a weapon into a room and back out in MM1 (on to the next two rooms), MM2, MM4, MM5, MM7, MM9, MM10 and the rematch room, in MM3 through seven teleports in a row, and the pod that ends the stage; a rematch lost in MM9 and in the rematch room;
  L / R switching off; savestates from four moments of a teleport; two players with two different `$3E` weapons into a room in MM1-MM5, MM7, MM9 and MM10, in the rematch room there and back (a weapon and the buster); MM6's own teleporters. All 258 crossover routes the same pixel for pixel (6333 pictures; they teleport with the buster).
  Not tried: two copies online, a real window, Windows, Linux, Android, Bass and Proto Man.
- Merged with main (issues 139 and 141) 2027-01-01 (user: "Merge and push"). Not released. The merged build: the teleporter checks again, and 110 routes (the castles, Gyro Man's and Stone Man's stages among them) the same as in the build before the merge.

## Mega Man 2's colours: stages already beaten, and the rooms behind a door (2027-01-01, branch `crossover/issue-140-colours`, issue 140)
- **A beaten stage came back in Blizzard Man's colours** (F9 `20270101-171022-57dcce`, `171133-8b3fb4`, `172517-6455ee`; all eight of MM2's Robot Masters). MM6 shows its own stages in other colours once their boss is beaten:
  the stage load asks (3E:CDFA, 3F:F52F), sets `$06A0`, and the palette loader (3E:C9EF) reads bank $28 in place of $37. Our colours are in bank $37 only. `on_beaten` (`mm6_bosses.c`) says "not beaten" there for every stage of ours;
  the boss room's own question (3F:F523) is as before. MM1's and MM3's to MM5's stages asked the same way, but put their colours in themselves. MM6's own stages keep their second colours.
  `MM6_WPN_BEATEN` changes the select page only, so a test with it shows nothing of this.
- **Bubble Man's net** (F9 `172256-9116c4`): blue on blue, or red and white after an Anko left alive. MM2 puts some colours in as the picture goes to the next screen sideways (0E:transition_load_palette, tables $9148 / $9156 / $9164 / $9172);
  that was missing. `mm2_door_colours` (`mm6_enemies.c`) does it from the player's ROM, for every stage that has an entry:
  - Bubble Man: the net is light and dark blue; the space under the corridor is black. Not from screen 4, as in MM2.
  - Crash Man: the blue blocks in the corridor and the boss room are black, the walls' lines too.
  - Wily 3: the last room's floor has its colours from the start, not only when the boss comes. Wily 6: no stars in the last room until the alien's fight, and the shutter goes dark as he walks through.
  - Air Man: colours that no cell in those rooms shows.
  A start behind the first door (Endless, the rematch room) gets them in `load_room`.
- Checked on Linux, headless, 4:3, against 0.99.15: the three recordings; from the second one's file (all bosses beaten) the other six stages, wrong before and right now, Mega Man 3 and 4's upper middle stage the same in all pictures;
  the net's recording, through the pause menu too; the doors of Bubble, Air and Crash Man, Wily 3 and 6, the alien's whole entrance.
  Not tried: widescreen, two players, a rematch in the rematch room, Endless, Windows, Mac, Android. The colours behind the doors follow MM2's code; MM2 itself was not run beside them.
- Not looked at: MM6 keeps its list of things gone for good over a death, so an Anko beaten once stays away after one. Whether MM2 brings it back was not compared.
- Merged into main 2027-01-01 (user: "Merge and push"), nothing else had come in since 0.99.16. Not released.

## The rest of the long Mega Man 2 list (2027-01-01, branch `crossover/issue-140-rest`, issue 140)
The claims about MM2 were read in its code, and most of them played in the original too (fceux on the gaming PC, `~/play910/i140/fc/o.sh`). What was right is fixed:
- **Everywhere:** enemies wait, unseen, until he has landed; aimed shots use MM2's own division (`en2_aim`, `en2_div16`); the height he beams in at; the closed boss door is a wall for the Robot Master and for shots (`mm2_shut`: Crash Man
  walked in the sky); breath bubbles end at the picture's edge (`breath_edge`); he stays behind Air Man's clouds while the picture scrolls down.
- **Weapons:** each of MM2's shots bounces off in its own way (`bounce_start` / `bounce_run`), what a shot does after a kill, no damage where MM2's table has 0, bosses healed by the wrong weapon, Quick Man reels from a shot that does nothing.
  Time Stopper: goes on through a screen change, items can be picked up, Quick Man loses energy in the refight too; what stands still and is left behind is gone (`stands_still`; it came in again at the other side, with MM4's Flash Stopper too).
  "AND ITEM-1" / "-2" / "-3" on the GET EQUIPPED page.
- **Stages:** Crash Man's pipe lifts hold from above only; Goro's clouds turn; Scworm's pipes stop at a ceiling; Presses come back up in Wily 2; the Springer leaves the screen; Crash Man's blasts open the right cells.
- **Castle bosses:** no hit timer where MM2 has none, MM2's flash at the end. Dragon: chin, wings, tail, 1x1 blocks, carried while he jumps, its fire gone in the pause menu. Picopico: two or three hits, no wrong frame, the dark circuit tile
  where a half came out (`erase`), no items. Guts-Dozer: fist, narrower deck, spit falls. Boobeam: **all five turrets fire** with the five barriers up. MM6 has 14 slots, MM2 16: two shots live in `en_stage_ram` (`beam_*`), the boss's invisible
  object hurts for the nearer one, `on_sprites` draws them (two new hooks in `game.toml`, `mm6.boss2w.beams` and `-full`). Wily Machine and the copy rooms without the wrong colour cycle; each refight's entrance once; the Alien's room.
- **Wily 3, 4, 6:** the shutters; Crash Barriers can be seen, shots bounce off, no slide through, one bomb one block; Big Fish bounces shots; the red drops' sounds.
- **Endings:** no junk before it, no MM6 flash after it.
- **F7 states: the cartridge image changed (doors, wall cells and kinds of Wily 3, 4, 6, Crash Man's row), so older ones do not load, in any stage** (tried in six: "save state of another program"). The release notes must say so. Saved games are not touched.
- Not changed, because MM2 does the same: music goes on at the Dragon's and Guts-Dozer's defeat; an Anko beaten once stays away after a death; the words at the top in the ending; the water in the copy of Bubble Man's room.
  Crash Man's sky after a death: the original shows it blue at once, ours stays black; left.
- Not done: a few pixels of Guts-Dozer at the left edge as it rolls in; the capsule that fills him up when there are too many sprites (an MM2 bug); what the reporter calls MM6's own (walk to the middle after a win, Rush in a pit, half steps on
  moving platforms, top of a ladder, Atomic Fire's mouth, Metal Man's long jump). Our shots bounce off a Crash Barrier about 9 px sooner than MM2's (its box there is narrower than the picture).
- Checked on the MacBook, headless, old build beside new, one short run each. Against the original: Crash Man at the left wall, the barriers with Crash Bomber, Air Shooter, Leaf Shield and Quick Boomerang, Boobeam, Picopico's wall, the Dragon, Guts-Dozer, the refight room, the drops, the Time Stopper.
  Two players: Boobeam and a pipe lift. Proto Man: Crash Man. Bass: a pipe lift. 16:9: Picopico, Air Man's clouds. An F7 state made in the middle of Boobeam's volley comes back with all five shots.
  Other games: MM1, MM3, MM4, MM6 stages, 440 pictures each, the same as before; only the Flash Stopper's differ (above).
- Not tried: online play, Windows, Linux, Android; the Japanese "AND", and ITEM-2 / -3 (only ITEM-1 was seen); how long the black picture before the ending lasts in MM2; the tornado's new box measured; the edges of Guts-Dozer's deck; the sounds of the door and the blasts by ear; the other Robot Masters at their closed doors; MM3's Spark Shock.
- Merged into main 2027-01-01 (user: "Merge and push"), nothing else had come in since the colours. Not released.

## Sixteen F9 reports (2027-01-01, branch `crossover/f9-sixteen`)
All times below are the reports' (`20270101-…`).
- **Metal Man, page 19** (`185250`): a slide took him into the hole under a ledge, and nobody gets out of it. MM2 has no slide, so nobody gets in there. The hole's cell is a wall now (`mm2_cell_type`).
  It is the only such hole in the stages of the games without a slide. **The built cartridge changes by it: save states (F7) of 0.99.16 and before do not load in the next version** (saved games do). Say it in the release notes.
- **Square Machine, two players** (`094606`): its blocks pushed and carried the nearer player only; the other went through them (`scroll`, `mm6_boss4w_square.c`).
- **Gravity Man's ladder with the 1-up** (`184112`): upside down he let go at the last cell, fell and took hold again. Off by one pixel in `on_ltop` (`mm6_gravity5.c`). The 1-up can be taken.
- **Bass upside down** (`184641`, `184802`): UP and DOWN and his shots went as if he stood on the floor. Over his head is DOWN there now, his shots leave from the turned gun (`TURNED`, `mm6_bass.c`).
- **Plug Man's shadow** (`185856`): it took three frames to land, ran on in its jumping pose and forgot the wall. Now: 32 frames at a wall, then it paces 30 px and jumps about half the time, as in MM9 (`ai_shadow`).
- **Plug Man's dark shafts** (`190105`): MM9's colour handlers get the view's top left corner, not its middle (`$8009E06C`), so every zone was half a room out. Plug Man's lights, Splash Woman's water (`k_depth`) and Wily 1's sky (`k_zone`) are moved.
  Wily 1's page 9 is black now and lights up for 6 frames: the bolts drawn in that room show only then. The thunder MM9 plays with it (sound `$3A`) is still missing.
- **Enker's stage, two Mets in the air** (`192323`, `192330`): MM10 moves one that hangs up to the ceiling over it (`$800A55C0`). Also in Pump Man's stage, Wily 4 and Hard Mode, where only the sums were checked.
- **Junk Man: feet in front of the scrap, and he himself 16 px too low** (`172333`, `172813`): `mm7/STAGE_junk.md`.
- **Slash Man: trees on the pause menu, trees in stripes** (`171828`): `mm7/STAGE_slash.md`.
- **Hornet Chaser** (`173206`): three hornets for one enemy, and two flew past it. MM9's rule (`$800BD4D4`, `prey` in `mm6_wpn9.c`): what it is after already; the nearest no other is after; one that another is after; an item only without any enemy.
  An enemy whose middle has left the picture is taken away by MM6 until it is back, so for that time a hornet has no target.
- **The select song in Bass's shop** (`190815`): MM9's went on under his own (`mm6_music_shop`).
- **Choppy MM7 intros in widescreen** (`160018`): each dot beside the picture looked three sheets up by name, 89 ms a frame, on the select page too after one of MM7's stages (`mm6_intro7_ready`, `mm6_intro9_beside7`).
- **Wish: MM10's weapon-get screen, and a choice which one comes** (`102235`): `wget/WGET_MM10.md`, `wget/WGET.md` ("The option"). OPTIONS, GAMEPLAY, WEAPON GET. Online it stays random and without MM10's.
- Checked on Linux, headless, against main before it: the recordings or a fresh start for every report; burnt trees walked past both ways, in 4:3 and 16:9; the shadow at a wall for 700 frames; Junk Man in his stage, in Wily 4 and in the rematch room;
  the shop opened and closed from three select pages; every room whose front tiles changed. stock_regress 168/168 the same, crossover_regress 258/258 (6333 pictures).
- Not tried: a real window, Windows, Mac, Android, two copies online; the Square Machine's lifts, and winning it with two players; Bass upside down on a ladder, with Treble, or with two players; Junk Man in Endless.
- The recording of `185250` starts with him in the hole, so he is crushed there in a build that has the wall: start on page 18 and slide at the ledge.
- Merged into main 2027-01-01 (user: "Merge and push") after the rest of issue 140; the merged build against that main: stock_regress 168/168 and crossover_regress 258/258 the same.

## The player's GitHub username in a bug report (2027-01-01, branch `crossover/f9-github`, engine `mod/bug-github`)
- User: "Let's give users the option to input their GitHub username in the f9 window. Make it save once entered". A field under the text, optional. "@name" and the address of the player's page are cut to the name (`cyc_settings_github_name`).
- Kept as `BugReportGitHub` under `[Rewind]` in `config.ini`, written when the box closes, after Cancel too. In `report.txt` it is the line `GitHub:`, after `Game:`: **the server takes only a report whose text goes on with `Game: ` right after `----`**,
  so nothing may come between those two.
- The settings in the ZIP do not have it (`clean()` in `cyc_bug_pack.cpp`): `config.ini` and the recordings' copies of it can still hold a name the player has just taken out. The report folder on the player's disk keeps them as they are.
- Checked on Linux in a real window (Xvfb, xdotool; a stand-in for `curl` ran the server's own `check()`, nothing was sent): typed, sent, kept after the game was killed, an address, cancelled, emptied; 640x480, 1280x960, 1600x720 and the phone's layout of the box.
  The changed files compile for Windows. Not tried: Windows, macOS and Android running; the phone's own keyboard in the new field.
- The `ui` picture of the TCP server is shifted in a window wider than 4:3, in this box at least; the window itself is right (`import -window root`).
- Merged into main 2027-01-01 (user: "Merge and push"), nothing else had come in since 0.99.17. Not released.

## Two F9 reports from Cossack 3: the Hornet Chaser and the restart (2027-01-01, branch `crossover/f9-hornets`)
Both by one player, most likely with v0.99.16.
- **Hornet Chaser** (`20270101-213456-68eb9e`, "doesn't chase enemies or objects"). The recording shows him standing still with nothing in the picture, so it was looked for in the stage: on pages 2 to 5 nearly every hornet went for
  the small spiked crawlers (MM4 `$78`), which nothing hurts, and burst on them; since 0.99.17 (an item only without any enemy) they also kept hornets from fetching. MM9 leaves out of the search what a hornet has no business with:
  bit 4 of +$0C, read only there in the whole program (`$800BDDCC`), set on shots, loose parts, the elephant's ball and pieces of bosses. The other games have no such mark, so `mm6_enemies_proof` (`mm6_enemies.c`; MM9, MM10 and MM7:
  `mm6_en9x_proof`) lists what turns shots away and has no open pose at all. `prey` takes those last, after the items.
  - The record of a kind (hp $7F, no buster damage) does not tell: Pharaoh Man's sand creature has its spawner's record and opens all the same, the skater has no buster damage and is hurt by other weapons, MM9's and MM7's Gabyoalls
    turn the buster away and die of other weapons. A first version went by the record and made hornets burst on the sand creature too early. A new enemy that never opens has to be put in the list by hand.
  - Checked against 0.99.17 (`hsweep.py`, `hbad.py`, `hpos.py` in `~/play910/f9`): Cossack 3 pages 2-5, hornet frames after a crawler with a better target in reach 179 before, 0 now. Page 14's item fetched from every place as before, but not
    from the left edge looking out. The Cockroach Twins: 12 of 12, the same. 31 pages of other stages: 27 the same (some had nothing for a hornet);
    Dive 3 and 6 (the smasher), Hard 5 (Wanaan) and Fire 4 (a flame pillar: MM1's kinds that no weapon hurts) differ: the hornets pass over those for an item or an enemy they can hurt. The cartridge is the same: save states still load.
  - Not tried: the elephant's ball, MM7's coffins, presses and glove blocks, the needle presses, MM5's crystals, thrown things, online play, a real window, Windows, Mac, Android. Pieces of bosses are not in the list.
- **Restart after a death in the boss's corridor** (`20270101-213608-7a3249`, "sent to the start of the scrolling section"). True, and MM4's own rule: Cossack 3 has one checkpoint, screen 8 (`$C88B` for stage `$0A`: `08 FF`), and MM4 itself restarts
  there too, with his screen set to $0F and $10. None of Cossack 1 to 3 or Wily 1 and 2 of MM4 has one at the boss; MM5's Wily 1 and 2, the Dark Men and MM9's Wily 1 do. Not changed: MM4's rule stays (user, 2027-01-01).
- Merged into main 2027-01-01 (user: "Merge and push") after the GitHub username; the merged build against that main: stock_regress 168/168 and crossover_regress 258/258 the same. Not released.

## Scenery behind the castles' walls (2027-01-01, branch `crossover/boss-walls`)
In main since 2027-01-01 (user: "Merge and push"), not released yet.
User: "Let's complete the boss rooms in widescreen"; then, of three versions for each of the 23 rooms, "your picks for all rooms". Each has something of its own stage behind the wall, lines at the end of `src/mm6_beyond.inc`:
MM1 Yellow Devil the grass outside, CWU-01P the pipe; MM2 Boobeam Trap the blue hall, Alien the stars (they move with the room's own, `s_floor`); MM3's Doc Robots the city at night (Needle), the blue columns outside (Gemini), the green machines (Spark), the dark pipes with lava (Shadow), Kamegoro Maker Wily's gate, Yellow Devil II the dark hall with windows, the holograms more of their machines; MM4 Cockroach Twins the roof in the clouds;
MM5's Dark Men 1 to 4 the castle in the evening, the hall with the big columns, the castle at night, the purple wall; MM6 Mr. X 1 the city and the moon, Mr. X 2 the windows to space, Wily 1 the hills; MM7 Wily 1 the blue hall with windows, Wily 2 the storm; MM9 Wily 1 the evening sky; MM10 Wily 1 the rain.

- **New in `mm6_world.c`:** a line with c1 -2 works in the other games' stages too: that page has the tiles its stage starts with. The Yellow Devil's own are loaded over the grass. He and the Cockroach Twins also change one row of colours: lines with c0 -1.
- **A save state made in a room by a checkpoint can have other tiles than the room has when he walks in** (MM6's Mr. X 1 and Wily 1: the designs looked right in such states and were garbled through the door). MM6's three rooms have both kinds of lines now (tiles and colours of their first page), so Wily 1's hills are a stronger purple and its ground orange, as in the stage, and not as on the card the user chose from. Always film the way in.
- Checked: the 23 rooms from the table the same as the chosen pictures at 16:9 and 32:9 (before MM6's lines; these three were looked at again), every way in, 240 pictures in a row of 16 fights without a flash (`walled/flash.py`), 22 other boss rooms the same as in v0.99.17 (`walled/others.py`), `mm6_world.c` compiles for Windows.
  Not tried: two players, online, 21:9, the whole fight to its end, Windows, macOS and Android running.
- Tools in `~/play910/sides/walled`: `st.py` and `cst17.py` (states), `make.py` (all 69 versions), `put.py ROOM=LETTER..` (into the table), `chk.py` (table against the chosen pictures), `way.py` and `way6.py` (the ways in; `strip.py` lays them out), `sheet.py` (the cards, `/mnt/nvme/sides/walled/cards`).

## The Nintendo Switch version (2027-01-01, branch `crossover/switch`)
- Homebrew, a `.zip` for the SD card (user, 2027-01-01: "Let's create a Nintendo switch release"). How to play, build and how it fits together: `docs/SWITCH.md`. The code: `src/mm6_switch.c`, `src/mm6_switch_pads.c`, `tools/switch/`, `__SWITCH__` elsewhere.
- **It is a release of its own**, `v0.99.18-switch`, not "Latest" (user: "Publish it now"): 0.99.18 and this section's changes. It is not one of the five files; its launcher says when there is a newer version, but can't put it in place.
- **Tested in an emulator only** (Ryujinx, TV and handheld), never on a console. After a test on one, change that line in `README.md`, `docs/SWITCH.md` and the release's text.
- **Online identity:** the engine's sources changed for every system, so a build from here can't play online with 0.99.18. The next release has to be made for all systems from one commit, as always.
- **The engine is about twice as fast**, for the console's 1 GHz Cortex-A57 (the slowest scene found takes 14 of 16.6 ms there, `tools/switch/sim`). What changed: `hw_rom_substitute` and its marks per page (`hw_machine.c`), eight background pixels at a time (`hw_ppu_native.inc`), spans of the
  live sound unit (`hw_apu.c`). **Whoever changes the PRG redirects or the read overrides has to call `hw_rom_reads_refresh`**, as `cyc_mod.c` does: it marks their pages. The same results as before on all 258 `x-*` routes, and `test_native_intervals.py` passes.
- New texts that name a button: on the Switch it is PLUS and MINUS, not START and SELECT (`START_TEXT` in `mm6_jukebox.c`, `N_START` in `mm6_options.c`), and no keys. A new menu over the stage has to be named in `in_menu()` (`mm6_host.c`), or A and B do there what they do in a stage.
- **Not tried:** a console, two players, switching between TV and handheld while it runs, sending a bug report, the Spanish and Japanese texts there.

## Cheats: one-hit enemies, one-hit bosses, moon jump (2027-01-01, branch `crossover/one-hit`)
Issue 143 ("Make Enemies one hit kills and/or make bosses one hit kills"); then the user: "also add moon jump to the cheats menu", "a jump that keeps going up as long as you hold. the jump button". Three switches on OPTIONS -> CHEATS,
off by default, for every slot, off online: `cheat-enemies`, `cheat-bosses`, `cheat-moon-jump` in the settings file; QA: `MM6_CHEATS` 32, 64, 128. The `Cheats:` line of an F9 report has them. All in `src/mm6_cheats.c`.
- **One hit:** `mm6_cheats_dmg(dmg)` is what a hit takes. 0 stays 0 (shields, weapons it is proof against), else $80: enough for any energy, and what is left is below 0. **Every new place that takes energy from an enemy or a boss has to go through it.**
  MM6's own code: 13 hooks at the instruction after the subtraction (`on_taken`); the 8 bytes of a hook's key tie it to its bank, so no bank check is needed.
  - Which switch: a boss's energy bar is up (`$0642`) or not. What fights beside a boss is the boss's. MM3's Break Man has no bar and is counted as a boss by his stage.
  - One hit takes one energy: a Wily Machine goes form by form, the Cockroach Twins, the Square Machine and MM10's weapon machines part by part. A part whose loss costs the one bar a fixed amount (Picopico-kun, Boobeam Trap, CWU-01P, Kamegoro Maker, MM9's totems) ends the fight.
  - Gemini Man's double could not die before it split off (15 of 28); with the cheat it can: a killing hit on either takes both.
  - MM10's Wily Capsule was open to hits while its energy still filled. A hit that took all of it there left the intro waiting for ever. Nothing hurts it before the bar is full now, with or without the cheat.
- **Moon jump:** `on_move`, 38:86D5 (before gravity), in the air state only, while A is held: at least $2.F4 up a frame. The low byte leaves $..0C after gravity, the mark by which MM6 cuts a jump short when A is let go (38:811F). From y 40 up he slows down and stays in the picture.
  Not with Treble Boost, on Wave Man's jet ski, while Beat carries him, or in a pit he is already in.
- The page has eight rows now, so its help has three lines, not four.
- **Checked** (headless, one short run each): every boss of the rematch room, every castle's and fortress's bosses and Break Man die of one hit per energy bar; the enemies at two places of 62 stages and in MM6's own eight
  (kinds of MM4 stay at energy 0 until their explosion is over: dead, not survivors). MM4's Wily Capsule needs a weapon that hurts it (Pharaoh Shot), as always. Moon jump in stages of all eight games, as Proto Man and Bass,
  for player 2 on his own button, upside down in Gravity Man's stage, in MM7's tall rooms (the view goes up with him). The page in English, Spanish and Japanese; the switches are kept after a restart.
  With all of them off, 16 regression routes give the same pictures as v0.99.18.
- **Not tried:** a real window, Windows, Mac, Android; the enemies of the castle stages one by one.

## The update offer inside the game (2027-01-01, branch `crossover/start-update`)
User: "can we have the auto-update feature happen on the game's start and not through the launcher?", then "can the updater be part of the game code, like in the game's font and all that". Until now only the launcher asked, so who skipped it never heard of a new version.
- **`mm6_upscreen.c`**, the screen: offer, download bar, failure, "THIS IS NOW VERSION"; built like the jukebox's screen (title's tiles, names and palettes kept and put back). `mm6_title.c` lets it go first at 3E:CEB3, `mm6_save.c` gives it the buttons at 3E:CEB9, and
  `mm6_options_open()` is true while it is open, so everything that leaves OPTIONS alone leaves it alone. A page cannot be drawn by anything of ours while the title is dark: `mm6_title_dark()`.
- `mm6_update.c` starts the check from `find_rom` (the settings are read by then, the launcher comes after it). The launcher keeps its line only while a game is missing.
- Engine: `CycHostExtras.straight_in` (nesrecomp, branch `mod/start-update`), no launcher when the new version has just been started; the file `again` in `update` says so, because macOS starts it with `open`, which passes no environment. recomp-ui (`mod/start-update`): `enabled_note`, the tooltip of the box.
- **A new message in `mm6_selfupdate.c` needs its text in capitals in the three language lists**, at most four lines of 28 cells.
- State: record `mm6.update`, only while the screen is open. Older states load.
- Checked on Linux, packed 0.99.18.1 to 0.99.18.2 with a test key, in a window of a virtual display with the games: with and without the launcher, a forged signature, B during the download, skip and start again, a folder that cannot be written, no network, a server that never answers (90 frames), switched off. Headless: without an offer 820 frames of picture and sound
  the same as 0.99.18 for the titles of MM1 to 4; after NOT NOW all nine titles the same as without the screen; buttons mashed and held through the logos; states with the screen open, with and without an offer; the offer after SAVE AND QUIT; English, Japanese, both Spanish, 4:3 and 16:9. `qa/selfupdate_test.py` ok, unsigned, stop, closed.
- Windows in Wine, 0.99.18.2 to 0.99.18.3: the same update, in the window, with the games. Mac: compiles, not run. Android: the changed files compile, not run. A pad and a real Windows PC: not tried. Nothing was compared online, where the screen never opens.
- **Two test versions must both be built.** The number changed inside a finished program does not do: the compiler has worked out part of the comparison, and no offer comes.
- Tests: `/mnt/nvme/upscr`: `cap.py` (pages), `keys.py`, `after.py`, `state.py`, `back.py`, `hang.py` headless; `win/tw.py CASE..` in a window (`WIN=1`: Wine); `rel/` builds, packs and signs. With `MM6_UPDATE_TEST` the log says what the check found (`[update]`).

## The version on the title (2027-01-01, same branch)
User: "lets add version number to the title screen bottom corner". `V0.99.18` in the menu font, grey, bottom left: that corner is black in all nine titles, and Mega Man 2's tower fills the right one. In widescreen it stands at the picture's own edge.
- `src/mm6_title.c`, `[VER]`: `mm6_title_menu()` comes from `mm6_save.c` each frame the title's own menu has the buttons, so not in an intro, OPTIONS, the jukebox, the slots, PLAYER SELECT or the update offer. `mm6_view.c` paints it last (overlay bit 1024). It waits for the picture (MM4's title is dark for 52 frames, MM6's comes out of a white flash): only on a black corner, with something lit above it. A new title with a picture in that corner would never show it.
- Checked: every frame of all nine titles in 4:3, and of MM2, 6 and 10 in 16:9, with and without it: only its 62 x 6 dots change, the sound is the same, no gaps; OPTIONS, jukebox, slots, PLAYER SELECT, the offer, a started game; a window on Linux. Not run: Windows, Mac, Android, online.
- Tests: `/mnt/nvme/upscr`: `titles.py TAG [WIDE]` (sheet), `vercheck.py GAME[:WIDE]..`, `vwin.py GAME[:WIDE]..` (window).
- Merged into main 2027-01-01 (user: "Merge and push"), together with the update screen, after the Switch version and the one-hit cheats; the merged build against that main: stock_regress 168/168 and crossover_regress 258/258 (6333 pictures) the same. All of `src/` compiles for Windows, the Switch version builds; neither was run. Not released.
  On the Switch the offer has DOWNLOAD PAGE, which opens nothing there and then names the GitHub page.
- **The PC restarted during this** (21:28, three sessions testing at once). Part of the suite ran on Unraid: container `mm6-regress`, `/mnt/cache/appdata/mm6-regress/up0101/run.py`, 113 routes with both programs in two minutes. It compares the picture files without Pillow; the program needs its libraries beside it, `libSDL3.so.0` too.

## Twenty-nine F9 reports and the Charge Keeper (2027-01-01, branch `crossover/f9-twenty`, engine branch of the same name)
User: "Start on them", then "Yes, add it" (the Charge Keeper), then "Merge and push when the helpers finish". All reports are from v0.99.18; the last six digits of a report's id name it here.
- **Release notes must say:** save states (F7) of 0.99.18 and older do not load in the next version. The jumping spider's pictures sit 4 px lower, which is in the built program. Saved games load.
- **Strike Man (MM10)** (`e9ac3c 478434 a8e5b9 41d848 faa60e 60cea4 89b3fd d8c548`): widescreen held his sliders back while fewer than five slots were free; what makes no objects of its own (`mm6_en9x_alone`) needs two. The Roomba's shots from the wrong side were the same late arrival.
  His mini-boss door opens once and stays open. Lockers arrive shut and wait for their turn. `shot_box` instead of `box` + `en_take_hits` for MM10's common bullet: weapons pass through it. Sheep Man's shots (`ab2cd5`) too.
- **A placed item has weight** (`items_fall`, `bd2b51`): a W-tank on Sheep Man's vanishing blocks stayed in the air. Mark 2 in the placement (`par2`) = it stands on a floor.
- **The jumping spider (MM10)** (`9128ce 3f34fc`): a ceiling stops it (it went up through the block), a wall only holds it, it stands on its feet.
- **Long stages in widescreen** (`a6f05b`, Pump Man): the picture reaches up to 85 px into the page after the next, which can be in another part of the map (`M4Layout.split`). `mm6_crossover_part_lend` puts that part on for the read and says what to put back. Same speed.
- **Wily 4 (MM10), balls in the right wall** (`177625`): MM10 pushes them out first (`$80097880`, up to 16 cells); ours went in deeper. `suji_out`.
- **Wily 3 (MM10), the two lift shafts** (`a20923`): pages 3-9 and 22-29 are rooms of `mm6_tall.c` too (`LIFT10`), but the picture goes with the lift, not with him: MM10's stage routine `$800EF6C4` gives the camera the lift to follow (script `$80306788`, view `$80306700`, kind 3 = `$8003F108`), so its middle stays
  at y 208 of 224 lines, our 224 (`mm6_lift10_ride`). With two players the rooms change as before. The shutter at the top waits until the window is a page's own rows (`mini_tick`). Still different from MM10: the lift waits at x 128, there at x 48 under the door. Older versions refuse a save state made in a shaft.
  Seen on the way, not changed: `en_offscreen` tests `game == 7`, but MM7's kinds have game 9, so its shots can go up to 15 px early in high rooms.
- **Checked on the merged build:** stock_regress 168/168, crossover_regress 258/258 (without the MM7, MM9 and MM10 files, so they say nothing about those), all 29 recordings run through, 47 stages rewound with two players (`rbc.py`), both shafts ridden to the top, every source file compiles for Windows. Merged into main 2027-01-01 (user: "merge and push"), not released.
- **Also seen, not changed:** with two players on one rope platform only one player's jump lets go of it; MM10's select page flashes grey once more at the end of its fade (MM9's too).
- **Not tried for the whole lot:** online play, a real window, Windows (all files compile), Mac, Android, the Switch.
- **Galaxy Man's saucers hum** (`561cfa`): effect `$48` (SE_EM_UFO), started again whenever it has ended (`$80054758`), stopped when one is shot. It was the only enemy effect of MM9's program that we never played (every call of `$800D5234` was compared with ours).
- **Boss bars of MM9 and MM10** (`e5f198`, Sheep Man): each boss's setup names two colours for his bar (MM9 `$8000F134`, MM10 `$80023444`), the light one in the middle. Ours took a row of his sprites. `mm6_en9x_bar` has the pairs of 26 bosses;
  also in the rematch room, Megalopolis, Endless and with two players. MM9's Wily Machine is not in it (a pair for each of its two forms). Tools: `~/play910/f9/bar9.py`, `bar10.py`.
- **White in the shots of MM9 and MM10** (`276e63`, Thunder Wool): their tiles use colours 5-7 too, the black, white and skin of his face; the converter folded them onto the weapon's own 1-3. The picture has them now (`mm6_weapons_hues`, by what is
  in the tile, so no state): Water Shield, Chill Spike, Commando Bomb, Thunder Wool, Rebound Striker, Solar Blaze, Laser Trident. On the weapon-get screens too. The tiles in the cartridge are the same. The icons in the menus are as they were.
- **Keys pressed in play stood in the F9 box** (`18ff65`): `cyc_ui_render` empties ImGui's queue while nothing is open. Engine commit eca0529.
- **Tornado Man's rope platforms** (`0b0c2d 18ff65`): everybody turns as himself (`src/mm6_turn.c`, body kind 7): MM9's own pictures for Mega Man without his helmet and Proto Man (his are in download 01), the others put together at run time from their standing and ladder pictures. With two players each
  turns on his own platform.
- **MM10's select page** (`db7c9e`): portraits and centre painted dot by dot in the file's own colours (`mm6_sellook10_paint`). It replaces the look of 0.99.5 the user had kept on 2026-12-29 (user, 2027-01-01: "New colors"). **Before a stage** (`8c391d`): a boss's colours 4, 8 and 12 take a free place (`places`, `mm6_intro9.c`): Strike Man's orange, Chill Man's and Splash Woman's light blue.
- **MM10's fire birds** (`b74206`): the second is purple (`T_FIRE10P`), in Solar Man's stage and Wily 2. In a save state made with the birds already there both stay orange.
- **The shop** (`4f3469`): skin and fair hair on the faces, the green tank the same on both sides. **Screws** (`bd2b51`): in the colours of who plays, the head white and skin (`mm6_shop_screw`).
- **Spring Man's big room** (`18ff65`): the camera stops at a row's first page (`sp_cam7`), and the part of the map is chosen with the pages under the picture in mind (`mm6x7_part`). **The pause menu in the Wily Machine's fight**: machines drawn into the background wait while the menu has the screen
  (also MM7's turtle, MM9's shark and Twin Devil, MM10's machine and capsule).
- **MM7's and MM10's beaten Robot Masters are each character's own** (`18ff65`), the weapons shared as before. **Save version 37**: six bytes at 421-426. An older save does not say who beat them: they count for Mega Man and for everybody who has cleared something or died in it.
- **MM7's weapon poses** (`18ff65`, `src/mm6_wpose7.c`, body kind 8): Slash Claw, Wild Coil, Scorch Wheel, Junk Shield, all characters. **Super Adapter** (`d743d0`): B held until the arm is back charges, without a shot.
- **MM7's castle before each Wily stage** (`c71852`, `src/mm6_scene7.c`, `mm7/CASTLE.md`): Rockman 7 FC's scene, castle and song, then the road by night; START goes on (ours). Not after a death, not in Megalopolis. **Five more of its files are needed now** (`wily_castle1.bmp`, `wily_castle2.bmp`, `wily_mark.bmp`,
  `wily_castle.pc`, `wily_root.wav`): they are in the game as it is downloaded, but a folder that lacks one counts as incomplete. QA: `MM6_SCENE7=0..3`, `MM6_SCENE7_SKIP=N`.
- **For a player to notice:** with those four MM7 weapons he stands still on the ground for the 18 to 24 frames of the pose, as in Rockman 7 FC. Bass and Proto Man still show MM7 as beaten in an old save in which they have cleared something or died.
- **MM7 was too quiet** (`4a153b`): measured by ear (A-weighted), its stages were at 590 where the NES games' are at 1,000; `GAIN` 0.33 to 0.53. Wild Coil's charge is now as loud as the buster's. `mm7/MM7_SOUND.md`, tool `~/play910/f9/loud/loud.py`.
- **Not faults, MM10's own:** Enker, Punk and Ballade shrug off charged shots (`18ff65`; masks `$FFFD3FFD`, `$FFFF7FFD`, `$FFFEFFFD`). The Wily Machine's attacks (`367bb5`) have MM10's speeds for Normal, read again in `mm10/CASTLE_machine.md`; the recording ran at 58 frames a second.
- **The Charge Keeper** (`657c98`, a wish): 400 screws, `PAUSE_MENU.md` has how it works. In use the hit's own frame puts the charge and its glow back, so nothing new is in the save states. Checked: full, half and tiny charges, B let go in the hit and after it, Proto Man, the Power adapter (by setting $9B), with the
  Power Shield, in MM2's, MM6's and MM9's stages, the hum, buying it, putting it away, the save file, the three languages; with two players it does nothing. Not tried: the Super Adapter by hand.

## Six F9 reports (2027-01-02, branch `crossover/f9-six`)
User: "start 6 of them". All from v0.99.18; the last six digits of a report's id name it here. Each was replayed first, in 0.99.18 and 0.99.19.
- **Spring Man's big room** (`b5dadf 4f23ae 04d98d`): the fault 0.99.19 fixed (`sp_cam7`, `mm6x7_part`). With the same keys the floor of springs is there and nobody dies.
- **Slash Man's stegosaur took no damage** (`1ef427`): its head, all that can be hurt, is an unseen object 27 px before the body. The picture's edge took it away by itself when he walked back, the body (48 px margin) stayed. It goes only with its owner now (`owned7`, `mm6_en9x_owned`). The same
  object stands in MM7's Wily 3. Other parts with an owner sit on it or within 8 px, so they go together.
- **The flower on the wheel (MM9)** (`cfc5d1`, Hornet Man and Wily 2): its petals stopped shots and had the flower's 15 hp. MM9's record for them (`$80262148`) has class `$FF` and the mask `$FFFFFFFF`: in the hit test (`$8009A2E4`) such a shot is neither used up nor turned away. Class `$D` now.
- **Not a fault: Hammer Joe's boomerang turns buster shots away** (`13f04f`). MM3 does that too: routine `$2D` has 0 in the buster's table, and the same hammer put into MM3's own port knocked the shot back. Seen on the way, not changed: in MM3 every weapon but the buster, Needle Cannon and Spark Shock
  breaks the hammer, ours turns them all away; and MM3's shots bounce up at 4 px a frame, ours fly back nearly level (MM6's way).
- **Checked:** the stegosaur left behind and met again, then killed (24 hits), in 4:3 and with two players; left and met again in the player's own widescreen recording. Petals: no shot stops at one (4 did in the same run before), they still take 3 bars, the flower takes hits and its death still blows the wheel up.
  26 starts in MM7's, MM9's and MM10's stages (walk, hop, shoot, 2,400 frames) have the same pictures as 0.99.19. **Not tried:** walking away from Wily 3's stegosaur (same code), Wily 2's flower, a whole fight with the flower by hand, the MM1 to MM6 picture comparison (`crossover_regress.py`; their code is
  untouched), Windows, Mac, Android, the Switch.
- Nothing new is in the save states or the built cartridge: the cartridge's hash is 0.99.19's (`b923cbc0`), so its F7 states should load (not tried by hand).


## The F9 reports of 2027-01-02 (branch `crossover/f9-hundred`, from bf2a4c8; main has Zero since)
User: "F9 reports". 97 open ones, most from two players in 0.99.19. The last six digits of a report's time name it here. Each was replayed before and after.
- **The slide button** (`073233 080941 082903`, `mm6_host.c`): on top of a ladder he slides instead of climbing down (hook `mm6.controls.slide-ladder`, 38:8839: RTS in the frames whose Down and A are the button's), Bass slides while he fires, and in the air it does nothing (its A was a second jump, or the
  Super Adapter's). `Controls.slide` is 2 in such a frame; no new size in the save states.
- **MM6's select page after MM7's ending** (`085839`): MM7's lent tiles are forgotten at the end of a stage (`mm6x7_lend_over`).
- **Guts-Dozer's shells** (`064814`) were drawn with an empty tile: `k_children2` has his Mets and shells now.
- **Bass's names and shots** (`075251 101047`): B.BUSTER in the menu and on the HUD (`MM6_BASS_BUSTER`; F.BUSTER with Rockman names), and his round shot with the Flash Stopper too.
- **Proto Man's charged shots** (`090033`, `mm6_proto.c`): MM9's own, sprite set `$100` in his colours (set `$5C`): the ball for half a charge; full, its tail red, white, red, four frames each. Painted; not with two players and not without MM9's files (MM6's then). Small record `proto.shots`.
- **The weapon-get screens' demo** (`074027`, `mm6_wget.c`): over another game's look he really stands at the look's place. Before, only his picture was moved and his shots ended at MM6's screen edge, in the middle; the last one stood still there. The demo also waits for the last shot, 110 frames at most.
- **The Magnet Beam** (`092602`; user: "M beam should be on items menu"): first of the tools on the items side. MM5's Beat went to MM5's weapons for it, so the wheel's favorite tool can be the beam and no longer that Beat.

**Mega Man 4** (Dive, Drill, Toad, Bright, Dust)
- **The boss's energy bar** is in sprite palette 2, for every boss and in the castles: MM4's table at 3F:DF59 (`071504`).
- **Colours at the sides in widescreen** (`064738 072255 072944 074607 071220`): MM4 changes its colours by commands at places in the stage, which take effect as the 256 px reach them. `mm6x4_zone` gives each 16 px column its own, `zone_color` in `mm6_world.c` draws with them, as dark as the picture is. New hook `mm6.x4.stage-load` at $CDC3.
- **Shots fly to the edge of the wide picture** (`064615 065457 062650`), in every game: `wpn_on_screen_x`.
- **Killed enemies came back in the middle of a wide picture** (`071915 071940 074304 074512`): `dead` in `run_slot`; one its own code took away dead is not put back.
- **Wire** (`064330 065609 065650 065719`): its poses, and he shoots while he hangs, not on the way up, as MM4. A byte of record "M6X2" can be 3 now: an older build refuses such a state.
- Drill Man's hidden blocks fade in and his bomb starts at his hand; Toad Man's snail, rain (tile 00:9BF0, orange and light blue) and colours; Bright Man's lights through the door, lifts that carry on when he is hit; the blast of Dust Man's blocks (`101529`; MM4 has no sound there); the rest of Dive Man's stage (`064145 064417 063525 063611 064036 064231 065326 065533`).
- **Anything put on the screen by hand must use y - $F9**: half of these were the 8 px.

**Mega Man 10 and 9:** `062651 062652 062653 062647 062649 062654 062657 093636 075921 063210`, issue 144's ice block, MM9's select portraits painted (`062817`, `mm6_sellook9_paint`; `mm6_sellook9_face` is gone, and `face_of` in `mm6_sellook9.c` needs Zero's). Sheep Man's poles and the like show in the whole wide picture.

**Mega Man 7**
- **Ice and fire** (`073649 081209`, `mm6_b7_freeze.h`): Turbo Man's wheel, the turtle's fires and the capsule's red balls set him on fire ($4A81C7, $4B9B20, $4C2934). Bass and Proto Man show their hurt pose in ice or fire colours: the bit `MM6_SEIZED` in the palette tells `mm6_view.c`, `mm6_en7x_seized()` the rest.
- **Boss doors** (`074746`): the far half of a shutter opens with the near one ($4CD4D6); `mm6x7_far_shut`, `mm6x7_far_open`.
- **The Wily Machine and the capsule** (`085128`): their tiles go out right after the NMI, all with one pose, and no longer more than the room has. Each leg stands 1 px further in, which the demake does not do. The machine uses `WMV_`+9.
- The crab's missiles (`074326`, `E7_MATES`: a kind that is not loaded cannot be spawned; the trace says so now), the cage and Bass (`081551`), Cloud Man's floor (`075716`), the frogs on Wily 2's belt (`083900`), a dash in Burst Man's water (`074620`), one sound a volley (`080231`), Shade Man's light (`082209`), Spring Man's stars and dials (`095016 095345 095428`).
- **Bass's outline** lights up in the first step of a charge (`082619`, `bass_color`): every game's weapons.

**Save states**
- `mm6_wget.c` has a fixed layout number now (401; 400 is 0.99.19's and loads). It was its `__LINE__`, and one new line above refused every state saved on such a screen. `mm6_post.c`, `mm6_title2.c`, `mm6_title13.c` and `mm6_wget2.c` still go by lines: add none above their mark.
- The cartridge's hash is `eeb03ce2` (0.99.19: `b923cbc0`), from MM7's stages.

**Not faults, as in the original:** `095912` Knight Man's bumper (38:8926), `063439 071002 071252 094333 072505 073857 074407` (MM4), `075007` Cloud Man's cloud, `084938` standing on Junk Man's cube (MM7). `062655` was not reproduced. In `062650` the ball's centre flashes already.

**The user's word on the rest (2027-01-02):** yes to the faces on the select pages (in since 0.99.20), Wire for beating Dive Man (it was so already) and the wishes below; Bass's pose while orbs circle him (`073914`) and screws in the player's colour (`074031`) later; Start, L and R taking Items 1 to 3 away (`062656`; MM2 refuses) later too; two repeated columns at the sides (`063927`, Dive Man's stage only) maybe.

**Checked:** every fixed report replayed in the merged build; where it differs from its helper's own build the other parts explain it (above all the slide button: Bass dashes where the key was ignored). All 74 weapons in the demo; the slide with two players; half and full charges to both sides. Pictures against bf2a4c8: Mega Man 6's stages 168 of 168; crossover 6,458 of 6,591, and what differs is meant: MM4's boss bars (castles too), Toad Man's rain, Drill Man's bomb, a shot off the saw in Dive Man's stage, Guts-Dozer's shell, `copyrobot-weapons` (the weapons' order). Those routes have no MM7, MM9 or MM10 stage. Two players in widescreen through 22 starts of MM4, MM7 and MM10 (`~/play910/f9/coopm.py`, 1,166 pictures): the same, or the fix. The shop's faces have skin and fair hair on every page now. **Not tried:** online play, Windows, Android, the Switch; most MM4 fixes with two players; MM7's pause menu in the machine's fight and in a door.
- **Running it on the MacBook:** `~/play910/f9/macb.sh`, `macr.sh`, `regm.py` (its folder `~/mm-build/f20`): same pictures as here, 179 of 179.
- **Together with 0.99.20 (Zero):** the slide button in the air is his dash, so "nothing in the air" leaves him out (`mm6_host.c`); he has the hurt pose in MM7's ice and fire, hangs on the Wire in his jump's picture, and a dash ends in Burst Man's water. MM9's centre is painted by `mm6_sellook9_paint`, with Zero's icon and MM10's Bass; `mm6_sellook9_face` is gone. The merged build has the same 6,759 pictures as the branch had, and the same 1,166 with two players. Every page's centre was looked at with all four characters (`~/play910/f9/zt.py`).
- **Freeze Man stands still at first** until somebody moves or fires: Rockman 7 FC's own ($4A5500), no fault.

## Wishes from the F9 reports, and seven new ones (2027-01-02, branch `crossover/wishes`, from ce74ca8)

- **Thunder Wool** (`063816`): the picture's top is a ceiling to the cloud; it waits there and strikes (`wool_shot`). It left the screen and was gone.
- **Bright Man's first jump** (`073203`): MM4 lands from x $340-$346, MM6's jump only from $343: in the last frame he was 5 px below the ledge and its side pushed him back. `first_ledge` (`mm6_enemies4_bright.c`) keeps him from sinking past the top for those frames while he steers to it: $340-$346 now. Measured with `~/play910/f9/jmp.sh`. Only this ledge.
- **Dust Man's blocks** (`101529`): MM4's enemy explosion $27 for each (MM4 itself is silent).
- **Break Man** (`144917`): B pressed shortly leaves 1-8 in $9E, and his whistle took any count for a held button: Mega Man charged by himself and fired when it ended. `mm6_stun_charge` (from Guts Man's quake, issue 112) is now used by both. Tornado Man's turning platform had the same (`roll_charge`).
- **Jewel Man's rocks** (`152729`, `152749`): the page's extra top row repeated the rocks' upper half; black now.
- **M.BEAM** (`151235`): done in the 97. **Hammer Joe's ball** (`143630`) deflects in MM3 too (damage 0). **Enemies that appear in Centaur Man's room** (`152227`): MM6's own code; not compared with the cartridge in that room.
- **Later (user):** MM6's mortar turtle ($2B, Centaur Man's stage, `152057`) is immune to plain shots (3F:EAB3, table 0), so Bass's buster does nothing to it; his other weapons and a way round it do.
- **MM10's sandstorm** (`093513`): the whole opaque curtain behind the sprites, as in MM10 (`mm6x_storm10_paint`, `mm6_e10_commando.h`; called from `mm6_view.c`, overlay bit 4096); the gusts are gone. Push, sounds and timers as before. Notes: `mm10/ENEMIES_commando.md`.
- **Mega Man is Bass's rival** (`083224`): who plays Bass fights Mega Man in MM7's Wily 1 and Super Mega Man (with Rush) in Wily 2; pictures only (`rival7`, `mm6_e7_castle.h`). The bar is red in Wily 2, and Rush takes Wily away at the end of Wily 4 in Treble's place (user). Notes: `mm7/STAGE_wily1.md`, `STAGE_wily2.md`.
- **MM7's ending** (`085810`): `mm6_ending7.c`, notes in `mm7/STAGE_wily4.md`. `RM7_CYCROWS` is 64 now, so the pictures of MM7's opening fade by their whole table.
- Nine + three more of Rockman 7 FC's files are required. Save states from before do not load (other sprites in the cartridge).
- **METER POSITION** (OPTIONS, VIDEO; user 2027-01-02): REMIX (default: his bars left, the boss's right, now in 4:3 too) or ORIGINAL (all three at the left, in widescreen too). `mm6_hud_edge` and `mm6_hud_remix` in `mm6_hud.c`; in the settings file `meters-original 1`; QA: `MM6_METERS=original` / `remix`. In 4:3 with every view option off `native_meters` (`mm6_view.c`) moves them in the console's own picture (overlay bit 8192, always on with REMIX). Two players have their own bars, the boss's at the right, whatever is set.

## Fake Man after one clear, and turbo fire (2027-01-02, branch `crossover/fake-turbo`, engine branch `mod/turbo`, issues 145 and 147)

- **Fake Man** (user): open once MM9's eight bosses and its castle are done in one version, whichever (`fake_open`, `mm6_select.c`). The texts on the SPECIAL page and in its box say so, in all languages.
- **Turbo fire** (user: no button by default, on the button config screen): TURBO FIRE on OPTIONS, CONTROLS; a sixteenth game button (`e11` in config.ini, `E11` in input routes). While it is held, B is down for two frames and up for two.
  The engine does it (`cyc_input_turbo`; `turbo` and `turbo_pad` in the input profile) before the input is recorded or sent, so the game sees only B. In a menu it is one press of B (`turbo` in `mm6_host.c`), or holding it
  on the stage select would open and shut the shop. Bass's buster fires by itself while B is down, so for him it is held: with B let go in between he would walk and climb as he aims.
- `CYC_MOD_INPUT_ACTIONS` (`cyc_mod.h`) is the number of bindings a game's page can change: one more for every game button, or the page says NOT CHANGED.
- The engine's input tests failed since the disk system moved to fdsrecomp (ee9b8fc): they looked for its settings, which are not there without it. They ask first now.
- Checked on Linux: the three input tests; Fake Man with no clear, Normal alone and Hero alone; the texts in English, Spanish and Japanese; turbo with Mega Man, Zero and Bass; a controller button chosen on the page, saved, and used in
  Elec Man's stage. Not tried: two players, online, a keyboard key, Windows, Mac, Android (no button on the screen for it), Switch.

## The second list of issue 140, and the M-tank in Bass's shop (2027-01-02, branch `crossover/issue-140-150`, from 216ee4d)
User: "Fix 140 and 150". Seven points of JCollins2048's list and issue 150. The list's other points: Guts-Dozer's shells were done before (above); nothing is to change about the Time Stopper with endless ammo, or about the cups.
- **On a ladder the first shot after a turn went the old way**, with every weapon and item but MM7's: `on_fire` (`mm6_weapons.c`) turns him before the shot for all of them now. Quick Boomerang and Needle Cannon go on while B is held, Atomic Fire, Pharaoh Shot and the
  Magma Bazooka go when it is let go, so for those five it looks in other frames too.
- **Air Shooter's puff** when it bounces off: `weapons/MM2_WEAPONS.md`. The generator needs `MM7_DIR`, or MM7's weapons are missing in its output.
- **Frozen enemies** (Ice Slasher; the Time Stopper's too): a hit waited until they thawed, and of several only the last one counted. `mm6_weapons_freezes` lets an enemy have its turn in the frame a shot has hit it, as the Flash Stopper did. It moves on by that one frame.
  MM5's 8 frames after a hit count down while frozen (`stun5`; the Flash Stopper's shots were lost there too), and a Robot Master's with any freeze. Explosions go on in every freeze (`explosion`). MM3's Spark Shock is as it was: in MM3 nothing hits what it holds.
- **Wily 2's Presses** came to rest 1 px inside the cell above them, at y 7 and $67. MM2 puts them out of it: 8 and $68. MM2's own first place is 4 px lower than that ($0C, $6C), and they do not go back there in MM2 either (log of the original: `~/play910/i140/fc/o/press`).
- **No shutter behind him in Wily 3 and 6**: in the castle MM2 shuts only Wily 4's (0E:`transition_right_col_loop`); the two rooms are open at the left. Bit 0 of MM6's door cell ($9A96, `v[42]`), as in MM1's castle. In widescreen Wily 3's was red and blue rubbish.
- **MM6's boss intro**: MM2 places its bosses' sprites from the feet, so they stood 12 or 16 px too high in the window. `down` in `mm6_intro.c` puts the middle of the pose they hold in the window's middle; the other games' are as they were.
- **SAVE AND QUIT from the SELECT window**: Mega Man and his meter stayed in the picture, in the tiles of the game over's. `quit_begin` (`mm6_post.c`) takes him out of play. In 16:9 the stage's map stood beside the screen in wrong tiles; gone with it.
- **Issue 150:** the M-tank in Bass's shop, 50 screws, third in the row, which has seven now and scrolls.
- QA: `MM6_WPN_EQUIP=45,2950:4` changes to weapon 4 at frame 2950.
- The built cartridge changes (MM2's intros, the puff, two doors): F7 states from before do not load; the wishes' did not either.
- Checked on Linux, headless, the program before beside it, one short run each: three weapons on Crash Man's ladder; the puff at a Press, in 16:9 too; a Springer, a turret of Gravity Man's stage and MM6's walrus shot while frozen; two Presses, three drops; both castle doors, Wily 3's in 16:9 too;
  all eight intros, Needle Man's the same as before; the game over in MM2's look in 4:3 and MM3's in 16:9; an M-tank bought.
- Not tried: a real window, Windows, Mac, Android, online; two players (the puff's last picture with two Air Shooters); the whole Alien fight (the door's cells are gone from the map before it); each of the 76 weapons on a ladder.

## Four more F9 reports (2027-01-02, branch `crossover/f9-four`, from 05acc9b)

- **Charge Man's drop into the train** (`153609`): MM5's pose was written into OAM as Mega Man for everybody. `own_picture` (`mm6_train5.c`) hands those sprites to the view (`mm6_view_ride`, as on the water bike), which draws the player's own jump there: Bass, Proto Man, Zero, no helmet, two players.
  `MM6_BODY_ASIDE` (a bit of `native_palette`) marks a body whose sprites are not in the sprite list; with no-flicker or widescreen it is drawn beside the list. The view's state check has to know every such bit, or states saved in that second do not load.
- **MM5's weapon-get screen with the Gemini Laser** (`155306`): Gemini Man's stars scrolled on over it, since $57 is still a page of his stage. `on_frame` (`mm6_enemies.c`) leaves a stage's gimmicks alone while a weapon-get screen is up, for all stages and looks.
- **MM6's weapon-get screen** (`165626`) cut names at 8 letters (H.KNUCKL). `whole` (`mm6_wget.c`) has the 14 that were cut; there is room for 12. The menus keep the short ones.
- **TOP SPIN** (`171351`): the Rockman names had TAP SPIN (from issue 76's list). Rockman 3's own cartridge writes TOP SPIN, and so do we now (user 2027-01-02). The Japanese name is as it was (タップスピン).
- Checked on Linux, headless: the drop with all four characters, Bass in 16:9 with no-flicker, two players; states saved during it and on the water bike, loaded and played on; the water bike with Bass as before; both weapon-get screens from the boss's end, in MM3's, MM5's and MM6's look, English, Japanese and Spanish.
- R.BOOMERANG (11 letters, the longest) was put in the Hard Knuckle's place for a test: it ends 7 px before him.
- Not tried: the drop on page 25, no helmet, online, Windows, Mac, Android; the other 13 names in their own demos.

## OPTIONS, PRESENTATION (2027-01-02, branch `crossover/presentation`, from f44b604)

- STYLE: REMIX (as it was), one game's screens, or CUSTOM with a row each for the intro, the title, the weapon-get, save and game over screens (user). `src/mm6_style.c`; `title/STYLE.md` has everything.
- WEAPON GET moved there from GAMEPLAY. An old settings file with one named becomes CUSTOM.
- A new hook in `game.toml` (`mm6.title.load`, 3E:D0A6).
- MM1's title plays MM1's ending theme, again and again (user; it was silent, and MM1's data has no unused song): `title/TITLE_MM1.md`, "Music".

## Sounds in Commando Man's sandstorm (2027-01-02, branch `crossover/storm-sound`, from f44b604)

- **F9 report `182624-bef19e`** (v0.99.21, Bass, "No sound effect while the sandstorm is present"): the storm's own sound was there; his shots were not. MM10's rule refuses what has a lower priority than the sound playing, and the storm's
  goes on for 3 seconds and more (the Wii does the same, by its code). Shots, landings, hits and explosions play over the storm now: `noise` and `over_noise` in `src/mm6_music9.c`, notes in `mm10/MM10_SOUND.md`.
- The built cartridge, the save and the states are as before: states of 0.99.21 load.
- Checked on Linux, headless: the report's last parts replayed in both builds (every shot there, level 1.00 against the archive's own wave, the storm unchanged under it); shots and jumps through two storms; a walk with a death in one; the pause menu in one;
  84 pictures the same; the sound of Blade, Pump, Sheep, Nitro, Jewel and Heat Man's stages byte for byte as before. Tools: `~/play910/f9` (`st3.sh`, `st_diff.py`, `streg.sh`).
- Not tried: two players, online, Windows, Mac, Android, Switch.
- **The pause menu** (user, the same day): the storm was heard in it. MM10's own menu sound ends it there; our menu's is MM6's. Its sound stands still with the storm now (`render_step`, `src/mm6_music9.c`) and goes on where it was.
- **Found with it:** after SAVE AND QUIT in a storm its sound went on over the game over and the title (0.99.21 has that). `mm6_music10_stop` ends it with the stage's song.
  Checked for both (Linux, headless): the menu opened in a storm, at its end and between two; RETRY STAGE, STAGE SELECT and SAVE AND QUIT in one; pictures the same, and the sound differs only where the storm is gone (`st_loop.py`, `st_has.py`).
- **Two more of them** (user, the same day): $A0 (Pump Man's wave, Superhero Mode only; priority 2) and $A4 (the belt sensor's beam in Wily 2; 3) loop too and refused shots (4):
  none of 3 and none of 8 was heard. `noise` has them now, so they are silent in the pause menu too. Checked on Linux, headless, old and new build: every shot there (fit and level
  1.00), pictures the same; the storm's eight runs, the six stages above and the Archive's sound as before. $75 (the Archive's leaves) is a 4 like the shots: they are heard, and end it, as on the Wii.
  The single sounds with a smaller number than 4 (the clink $20, hits, Pump Man's drops $40) hold shots back while they last, as on the Wii: left. Tools: `lp.sh`, `lx.sh`, `lw.sh`, `lpc.py`.
