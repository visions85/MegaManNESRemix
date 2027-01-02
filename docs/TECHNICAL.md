# Technical notes: the Mega Man 6 base

These notes describe the project the remix is built on: the Mega Man 6 recompilation and its co-op, widescreen, Proto Man and
online play. They were the README until December 2026. In the remix some of this works differently: all six games are required, and
Proto Man is chosen on the PLAYER SELECT screen instead of with Select, and in co-op a short press of Select beams a player out or back in,
because holding it opens the retry menu. The remix's own notes are in
[tools/crossover](../tools/crossover/HANDOFF.md). For an introduction, see the [README](../README.md).


NESRecomp cycle-backend project for the original USA cartridge. Supply your own ROM; cartridge data is excluded from source and releases.

Development takes place on the feature branch. Native gameplay is the baseline for the character, co-op, controls and adaptive widescreen implementation.

```text
cmake -S . -B build -DNESRECOMP_ROM="/path/to/Mega Man 6 (USA).nes"
cmake --build build --config Release --parallel 2
```

Use `NESRECOMP_ROOT` and `NESRECOMP_RECOMP_UI` to select existing engine and launcher checkouts. Runtime tests use isolated configuration and explicit ROM paths.

Version 0.99.19 provides optional Proto Man, local and online co-op, and adaptive widescreen while retaining native slide, charge and Rush adapters. Fresh profiles enable Fit to screen, No sprite flicker, Reduce slowdown, quick weapon switching and VSync; saved choices remain in effect.

## Where the games come from

The remix needs Mega Man 1 to 6, Mega Man 9 and 10 with their downloads, and the fan game Rockman 7 FC for its Mega Man 7 stages. The launcher's Games card has a row for each, with a Browse button: a file for the NES games, a folder for the other three. In a window each game is looked up in this order (`src/mm6_files.c`):

1. The file the command line names: the image itself for Mega Man 6, `--mm1-rom` to `--mm5-rom` for the others. If that file is another game, the row is marked; nothing else is tried.
2. The file or folder picked in the launcher, kept in `config.ini` under `[Game]` as `MegaMan1` to `MegaMan6`, `MegaMan7` (Rockman 7 FC), `MegaMan9` and `MegaMan10`. A pick that is gone or has changed stays there, and the next step looks for the game.
3. The folders of `--mm-rom-dir`, `--mm7-dir`, `--mm9-dir` and `--mm10-dir`; without those, `roms`, `mm7`, `mm9` and `mm10` beside the program.

Files are known by their contents (`src/mm6_versions.c`), never by their names:

- **NES games:** only the program and picture data count. The header may be any (iNES, NES 2.0, with junk in it) or missing, and more data may follow. The USA versions of the Virtual Console and the Legacy Collection differ in 2 to 35 bytes; they are put back to the USA bytes as they are read. The European and Japanese versions are recognized by name and refused.
- **Mega Man 9 and 10:** the folder is searched up to six folders deep, for the files on their own and inside U8 archives (the `.app` files of an unpacked `.wad`). The files of Europe and Japan are nearly all the same as the USA ones; the seven that are not are put back to the USA bytes too. `.wad` files are not read: that needs the Wii's common key.
- **Rockman 7 FC** (`src/mm6_rm7fc.c`): the folder is searched in the same way, for the files on their own and inside a `.zip`. All 406 that the remix reads have to be there, each with the size and checksum in `src/mm6_rm7fc.inc` (`tools/crossover/mm7/files.py` writes it), which only version final2 has. They are kept in memory. Eight pictures that Rockman 7 FC does not have as files are put together from its own (`made()`).
- **Mega Man 6** goes to the engine as a file. When it is not the plain USA image, a plain copy (`Mega Man 6 (USA).nes`) is written in the `saves` folder and used instead.

So nothing else in the program knows about other versions, and in an online match both computers have the same data whatever files the players have. The differences are in `src/mm6_versions.inc`, written by `tools/crossover/versions/versions.py` (1.4 KB, no whole piece of a game).

A pick is checked at once and refused with a reason when it is another game or version, a changed file, still packed or encrypted, or a folder without all the game's files and downloads. The four downloads of each game that the remix uses are checked one by one, every file of each, and the missing ones are named: Hero Mode, Superhero Mode, Endless Attack and Fake Man's stage for 9 (packages 2 to 5); Endless Attack and the stages of Enker, Punk and Ballade for 10 (packages 2 to 5). Package 1, Proto Man's or Bass's mode, is not used, so it isn't asked for. A folder with everything shows "+ DLC" beside it. PLAY and NETPLAY wait until all nine are there, and the launcher opens even when it is set to be skipped. With `NESRECOMP_NO_LAUNCHER=1` a message lists what is missing and the program ends with status 2. After the game has started, its files can only be changed by starting the program again.

A headless run uses what the command line names, looks for Mega Man 6 in the folders when no image is named, and does not ask for Rockman 7 FC and Mega Man 9 and 10. Without `--mm7-dir` it has no Mega Man 7 stages; for older test scripts the environment variable `MM6_MM7_DIR` names the folder too.

## Update check

When the program starts in a window, before the launcher, a thread asks `api.github.com` for the latest release, once a run (`src/mm6_update.c`). Only the release's name is read, and only when it is all numbers; the page that is opened is a fixed address. On Windows, macOS and Linux the system's own `curl` makes the request (the launcher's `launcher_cover_fetch_curl`), on Android `GameActivity.fetch()`. Without a network, without `curl` (Windows before 10 version 1803, some Linux systems) or with an unexpected answer the game says nothing. Headless runs ask nothing.

The answer is shown by the game (`src/mm6_upscreen.c`): a screen in its own font on the first frame of the title's loop, before the intro and the title. If the answer isn't there by then, the title waits up to 90 frames; a later one is shown after SAVE AND QUIT. A button counts only when all were up for 20 frames, so the presses that skip the logos choose nothing. It never shows online. The launcher has its line only while one of the games is missing: the game can't start then, and a new version may know the file.

`config.ini` keeps two values under `[Game]`: `UpdateCheck = off`, the box on the Settings page and in the menu during the game, and `UpdateSkip`, the version the player skipped. A build whose version isn't a number (`NESRECOMP_GAME_VERSION`) never asks. To see the screen, build with an older one: `-DNESRECOMP_GAME_VERSION=0.99.5`, or set `MM6_UPSCREEN` to `offer`, `page`, `busy`, `failed` or `now` for one of its pages with made-up words.

The version also stands in the bottom left corner of every title, as long as its menu is there (`src/mm6_title.c`, `[VER]`). It is painted over the finished picture, so it is no part of the console's state. Headless runs leave it out unless `MM6_TITLE_VERSION` is set: to `1`, or to another text to show instead.

## Update now

UPDATE NOW (`src/mm6_selfupdate.c`) downloads the release's own file for this system, checks it, and puts it in place. It shows only when the release has a signature, the game is a packed release and its folder can be written; otherwise DOWNLOAD PAGE is there instead.

**What is trusted.** `SHA256SUMS.txt` names each file of the release with its hash. `SHA256SUMS.txt.sig` is its Ed25519 signature (`src/mm6_ed25519.c`), made with a private key that isn't on GitHub; the public half is in `src/mm6_update_key.inc`. The file names hold the version, so an old release can't pass for a new one. Nothing is unpacked before both are right.

**Windows and Linux.** The game's folder also holds the player's saves, settings and games. A packed release therefore has `program-files.txt`, the list of its own files with their hashes, and only those are touched. A file of ours that the player changed (`play.sh`, a CRT filter) is kept beside the new one with `.old` at the end. Everything happens in the folder `update` beside the game:

| In `update` | What it is |
| --- | --- |
| `new/` | The new version, unpacked. Each file is compared with its list, and the new program is started once to see that it runs here |
| `journal` | What is about to be done, one line a file: `R` replace, `N` new, `D` no longer there. The program comes last |
| `old/` | What was replaced |
| `done` | The journal, once everything is in place. The next start says which version this is and removes the folder |

A program that finds a `journal` when it starts was cut off in between, and puts the old version back. Then the new version starts with the same options. The old one leaves the file `again` in `update`, so that this start goes straight into the game when the launcher isn't skipped.

**Linux, as an AppImage.** The player's files are elsewhere (below), so the new file is downloaded into `.mega-man-nes-remix-update` beside the old one, started once, and renamed over it in one step. It keeps the old one's name and permissions. The start script names the file in `MM6_APPIMAGE`; an unpacked AppImage has none and only gets the link.

**Mac.** Saves are outside the app, so the new app is copied beside the old one, its signature is checked, and the two change places in one step. macOS doesn't ask again: only files from a browser get the mark that makes it ask.

**Android.** The app hands the `.apk` to Android's installer, which asks the player and refuses another signing key.

**For a release.** `tools/crossover/sign_release.sh VERSION DIR` writes `SHA256SUMS.txt` and `SHA256SUMS.txt.sig`; both go up with the five files. Without the `.sig`, players only get the download page. A new version is tried with `tools/crossover/qa/selfupdate_test.py`: it presses the launcher's button in a packed release without games, with a server of its own in GitHub's place, and ends or fails the update at every step. `tools/appimage/test.py` does the same for the AppImage. `qa/update_server.py` is the same server for trying by hand (`MM6_UPDATE_TEST=http://127.0.0.1:PORT`, also accepted by a normal build; the signature is checked as ever).

## The AppImage

`tools/appimage/build.sh PACKED_DIR WORK_DIR OUT_DIR` makes it out of the packed Linux release, so both downloads hold the same program. It runs in the container of `tools/appimage/Dockerfile`, on Debian 12, and downloads two files with fixed hashes: SDL's source and AppImage's runtime.

- **SDL** is built there, the release that the Android app has too. It looks for X11, Wayland, PulseAudio and the like when it starts. Debian's own needs about 35 libraries to be there at once.
- **FreeType and HarfBuzz** are the system's. Copies from Debian are used only when the program doesn't start without them.
- **OpenGL, libstdc++ and glibc** are always the system's. The script stops when something inside needs a glibc newer than 2.35 (Ubuntu 22.04).

An AppImage is read-only, so its start script (`tools/appimage/AppRun`) uses `~/.local/share/mega-man-nes-remix`, or the same folder below `XDG_DATA_HOME`. It copies `assets`, `mods` and `licenses` there when `appimage-files.txt`, their list with hashes, is another one. It deletes nothing. `MM6_BASE_DIR` leads the game there (`src/mm6_macos.c`), and `APPIMAGE` the engine, which keeps `config.ini`, `saves`, `mods` and `diagnostics` beside the file that variable names. Games are looked for there in `roms`, `mm7`, `mm9` and `mm10`, and when one of these is empty, in the folder of that name beside the AppImage.

## Launcher selections and online sessions

The launcher exposes Proto Man, co-op, adaptive widescreen and slowdown reduction alongside weapon switching and complete sprite presentation. Fit to screen, weapon switching, complete sprites and slowdown reduction are enabled in a fresh catalog. Proto Man and co-op are optional. Both characters retain native charge, slide and Rush adapter restrictions.

The online session profile adopts the host's roster, character behavior, native abilities, weapon controls, sprite policy, CPU budget and camera class before gameplay starts. It also verifies the cartridge and embedded character artwork, including the adapter-head policy. Shared online play uses a fixed common logical canvas; the physical windows can have different sizes. Independent views retain native 256-pixel grids and allow local Split, Player one and Player two choices within that camera class. Runtime changes cannot switch the agreed camera class. Leaving a match restores the prior runtime settings, catalog preferences, command-line precedence and video geometry.

Netplay is built by default for compatible two-player profiles. A match always plays in co-op, whether the Co-op mod is on or off; with the mod on, its options count. Peers agree on a fixed gameplay profile before the match; leaving restores offline preferences. Delayed-input checks cover native/interpreter execution, shared and independent views, rollback, restoration and moving carriers.

A 5,220-frame route through stage selection, teleport, movement, camera scrolling, enemies and the inventory matches the interpreter at every frame. This is representative baseline evidence, not complete stage or enhancement acceptance.

```text
python tools/qa_route.py tests/routes/boot-play.route --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/baseline
```

The route helper is adapted from MegaMan2NESRecomp under the included license and additional permissions. No game cartridge bytes or extracted donor assets are included.

### Online in the remix

An online match needs a direct link between the two computers (ICE, `NESRECOMP_NET_ICE`), which the remix's `CMakeLists.txt` switches on. Releases up to 0.98 were built without it, so their online matches never started. Each player uses their own first controls, whichever seat they have.

Both players play on the host's save: its three slots and the pause menu's order are sent before the first frame, what the match wins is written to the host's file, and the guest's own files are neither read nor written. Online matches are not counted in the statistics, and OPTIONS stays closed.

Both computers need the same Mega Man 9 and Mega Man 10 files. All of them are required to play, downloads included, so they normally do; if they differ, the match does not start and the guest is told why. The six NES ROMs must match as well.

How it works and how to test it: `tools/crossover/COOP.md`.

## Adaptive widescreen

`--wide on --aspect fit` extends horizontal terrain from the native layout, block, metatile and palette tables. Authored director records bound connected horizontal rooms; while the picture scrolls up or down into the next room, each of the two rooms goes on beside its own lines (`rises` in `src/mm6_world.c`), and a stage without its player (READY, a death) is drawn wide too. The word READY stands in the middle of the wide picture, in front of everything (`ready_word` in `src/mm6_view.c`). The original viewport remains intact, with its clipped left edge filled when that edge moves inside the wider picture. The energy meters stand at the edges of the wide picture: life, then weapon, on the left, the boss on the right; the Endless count stands at the right edge too. The view is placed for the camera the console's picture was made with (`pictured` in `src/mm6_world.c`), not the one in memory, which is a step further: placed by that one, the picture shook wherever the view stands still and the camera moves. In a room narrower than the picture, such as a boss room, the picture shows the rooms that a door or an open side joins to it (from the stage data), and repeats the outermost column of blocks where there is none; between two rooms it draws one boss door, the first until it has opened and then the second, where the stage's data has it (the game has a column of blocks for each, and a TV shows one at a time); this is drawing only.

A boss is fought in the middle of the wide picture. A boss room (`arena`: a Robot Master's, or the end of a way through a boss door) stands in the middle from the moment the view glides in through its door; in any other room the view glides there when the boss's meter starts to fill, and back when it is gone (`centered`). While the meter is shown, what is beside the room is dimmed towards the picture's edges (`dimmed`, `shade`): the way in at the left, and at the right the next room where the stage goes on (four of MM3's Doc Robots, MM10's first weapon archive). Where the stage ends with the boss room, the right side is black. Three bosses that a 4:3 picture cuts at its edge keep the view to their side, with no dimming: MM9's shark, MM10's crab and MM10's Wily machine (`mm6_en9x_boss_side` in `src/mm6_enemies9x.c`). All of this is drawing only, and 4:3 is unchanged.

No screen is 256 pixels wide with black bars: titles, stories, the select, the shop, a boss's introduction, the weapon screens, game over and the endings go on to the edges too (`src/mm6_sides.c`). Only their background does, never a figure or words. A line that scrolls goes on from the nametables; a page repeats the pattern at its edge; a scene goes on from its other edge where the two fit, or else mirrored. Figures cut by the edge of a picture on black (MM9's and MM10's stories) fade out in 24 pixels. The machine of a boss's introduction ends at the edges, so it stands whole in the dark between rows of its own columns.

```text
MegaManNESRemix.exe "/path/to/Mega Man 6 (USA).nes" --wide on --aspect fit --no-flicker on
```

Ordinary authored enemies in the added horizontal area use their original constructor, AI, projectiles and collision routines. The stage director stays on its native camera. Signed world positions place complete sprite packets without byte-wrapped duplicates in the original viewport. A killed authored enemy stays absent until its spawn position leaves the complete view, including when the native camera later reaches that position. Failed native allocations remain eligible for retry. The original touch test (3F:F726) takes only the low byte of the distance to an object on the right, so one exactly 256 pixels away counts as touching; `far_apart` in `src/mm6_wide.c` answers no there while the picture is wide or two views are open (issue 16). Going into another room (3E:D6F1) takes every object away, so the list of placed enemies is cleared there as well: before, an enemy left behind in a ladder shaft never came back (issue 31).

Fit has targeted checks at 256, 426, 568 and 854 pixels, with native/interpreter agreement and current-build moving-scene continuation. Terrain conformance retains the original game's edge differences separately: each such pixel must be reproduced from live native CIRAM. An assisted combat route activates six authored actors, damages and kills two margin enemies through original shots, and retains their identities without immediate respawn. The 740-frame cold continuation reproduces the first picture and PCM; the sprite-limit option changes presentation while hardware execution and audio stay identical. Stock width matches the disabled extension. Fresh packaged profiles use adaptive Fit, and saved aspect and mod choices remain in effect.

A picture looks up each stage tile once (`picture_tile` in `src/mm6_world.c`): the eight reads of a tile go through the mods' redirects, and asking again on every line took 5 to 15 ms a picture.

## Quick weapon switching

The default-on optional package maps L/R (LB/RB) to the previous/next acquired weapon or Beat in normal form. It wraps, skips locked equipment and includes empty weapons. Held presses change once; L and R together return to the Mega Buster. The native inventory chooses Jet and Power adapters, whose native weapon restrictions are retained. Native graphics, palettes and personal shot cleanup come from the supplied cartridge's own tables.

Presses during recoil are discarded. A new press after recovery works normally, including at the native life meter's last unit.

```text
python tools/qa_controls.py --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/controls
```

The regression checks compare native/interpreter execution, ordinary gameplay with the feature idle or disabled, acquired/locked/empty equipment, native inventory graphics and palettes, player/menu input isolation, and held-input state continuation. This controls slice does not establish full adapter, character, co-op or stage acceptance.

## Proto Man

Enable Proto Man in Mods or with the command line:

```text
MegaManNESRemix.exe "/path/to/Mega Man 6 (USA).nes" --protoman on --proto-mode protoman
```

Select swaps characters using a 32-frame teleport. Proto Man retains the native charge and slide mechanisms, limits ordinary Buster shots to two, takes double native contact damage with normal recoil, and reflects the native small pellets (types 14/1A) while airborne and facing them without firing. `--proto-mode megaman` retains Mega Man's traits with Proto Man's artwork. `--proto-start megaman` starts as Mega Man.

Airborne firing shares the open-jump helmet and boot baseline. The native Buster starts at the matching cannon height in both directions, with ground and ladder origins retained.

Native actor ownership identifies the body OAM parts; the compositor replaces those parts with the credited immutable sprite atlas. Native entry/effect animations retain their original artwork. Jet and Power adapters keep the original animated armor, wings, punches and exhaust, with Proto Man's credited helmet, visor and scarf replacing the native head. Fuel, attacks, movement and adapter restrictions continue through the original game routines. Native inventory portraits distinguish Normal, Jet and Power forms.

The initial gallery matches native/interpreter execution for 4,800 frames in both modes. Mid-swap and mid-recoil loads reproduce memory and presentation; actual contact deals 6 damage with Proto Man traits and 3 in reskin mode with the same recoil. A real native pellet reflects into a native Buster shot, which damages an enemy while a special weapon is selected. Rear, grounded, firing and reskin cases retain native damage. Mid-reflection continuation matches the uninterrupted picture, memory and PCM. These are targeted checks, not complete game acceptance.

```text
python tools/qa_route.py tests/routes/proto-gallery.route --frames 4800 --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/proto --extra=--protoman --extra=on
python tools/qa_route.py tests/routes/proto-reflected-target.route --frames 4040 --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/reflection --extra=--protoman --extra=on
```

## Co-op

```text
MegaManNESRemix.exe "/path/to/Mega Man 6 (USA).nes" --coop on --weapon-cycle on
```

`--coop-roster protoman-megaman` reverses the two characters. Co-op enables the Proto Man dependency; `--proto-mode megaman` keeps both characters' native Mega Man traits. Each personal actor pool runs its original coroutine on the real game clock, while level actors run once. The partner uses the native animation and sprite emitter with personal weapon patterns and palettes. Controls, charge, slide, ordinary Buster limits, contact damage and airborne reflection belong to each seat.

Either player can lead a native room transition. The room director and cartridge camera keep one owner, and the partner follows the original body continuation with personal HP, weapon and ammo retained. Vertical arrivals keep the native entry column. Native attacks retain their seat identity so a Robot Master finisher can own the original victory script. Weapon-get, password and selection screens then use global input, and the next native stage intro restores both player controllers.

The optional **Room transitions** setting waits for both players at shutters and vertical exits. The first player's body waits at its native contact point while the partner and shared world keep running. The original scroll starts when the partner approaches the same exit. A lone survivor can continue. Choose the policy in the Co-op package or the runtime Gameplay menu; `--coop-wait either|both` provides the command-line equivalent. Online matches adopt the host's policy before gameplay and keep it fixed for the match.

Targeted checks cover both leaders through Tomahawk Man's horizontal and vertical rooms, P2 opening both boss shutters, and a real P2 charged lethal hit through the native clear, password, stage selection and a fresh intro. Native/interpreter execution and cold loads during the vertical scroll and boss outro reproduce state, pictures and PCM. Both players can ride rising platforms and the native platforms made with charged shots, jump off and land again. Opening the native inventory pauses these platforms with the world.

Personal ammo also survives the global clear and selection screens. Actual native weapon grants and refills update both inventories; the weapon demonstration keeps its original single native body without replacing the other player's retained ammo. A native new-game reset discards the retained bank. Distinct-ammo, native-refill and new-weapon cases cover these boundaries, including a cold load while the personal inventories are pending in the password screen.

Independent partner movement uses a personal 256-pixel viewport for the original controller's bounds and helper checks. It leaves the shared source camera, NMI and native coroutine clock intact. A targeted route crosses a screen boundary with the other player stationary, then opens the guest's native inventory, changes equipment and closes it. Each pane presents its own native inventory; only the initiating player resumes the common world. Actual distant source loading and room handoffs preserve both players' resources and match the nearby native terrain. Native/interpreter execution and cold loads during movement, inventory and source loading reproduce state, pixels and PCM.

Either controller can open and operate its own native inventory while the world pauses. The menu page, cursor, equipment and ammo belong to that player; E-tanks and stage progress remain shared. Native base/form and weapon graphics packets keep different equipped weapons from sharing the wrong patterns.

An individual death retains the native cue and particles while the partner keeps playing with stage music. The last death uses one shared life and the native retry, restoring both players to full HP and their own ammo with the native Buster selection. Both death orders, a load during the partner's actual in-flight death routine, and native/interpreter execution have targeted coverage. These assisted routes set health, inventory and projectile/position prerequisites; they leave deaths, the life decrement and retry to the native game.

Either controller can navigate the boot screens and accept Game Over. After selecting another stage, both players revive with native full HP, Buster selected and their own retained ammo. A living player's personal inventory continues to accept only its owner's controls. Native/interpreter execution and cold loads cover the Game Over menu and subsequent stage intro.

In co-op, hold Select for 90 gameplay updates to withdraw while the other player is alive. Release Select and press it again to return beside the survivor on safe ground. Departure and arrival each take 32 gameplay updates and pause with the native inventory. Returning preserves personal health, equipment, ammo and Jet fuel. Advancing a native checkpoint recovers a fallen partner with full health and Buster while preserving personal ammo; recovery waits for a safe landing. A withdrawn partner does not prevent the survivor's native death/retry from spending one shared life. Turning co-op off resumes solo play with the active survivor at the next native actor boundary.

New partners use verified nearby ground or share the original native entry position, keeping narrow checkpoint ledges safe.

Charge flashes belong to each character. Pausing freezes both effects; releasing a shot or changing equipment clears only that player's effect. A charged survivor retains the charge and its artwork after the partner dies. The small palette sequence reads the native cartridge's own packets; Buster movement, damage and allocation remain native.

Both players have health and equipment meters in MM2's stacked co-op layout, with Proto Man's health tint and a separate boss meter. The native meter routine supplies the original glyphs and amounts; completed packets latch with the displayed frame and survive current-build loads. Native personal menus keep their original picture. Jet fuel also receives its original passive recharge for the non-anchor player, with actual flight/recovery matching the original player's fuel trajectory. The adapter visuals work for either seat, in solo play and with either sprite-limit setting. Native hardware state, sprite packets and audio remain unchanged; picture differences are confined to the helmet and scarf. Targeted checks cover real inventory selection, flight, Power attacks, both directions and the first picture/audio after a current-build load.

The optional, default-on **No sprite flicker** display package captures complete native sprite packets in the game's original priority. It draws parts beyond the hardware scanline and 64-part OAM limits without changing the native OAM, gameplay or audio. This keeps a surviving player visible during dense death effects. `--no-flicker off` restores the original hardware limits. The native inventory and other global screens retain their original rendering, but for the figures of Mega Man 9's and 10's boss intros and Mega Man 9's weapon-get screen, which have more than eight parts in a line, and some more than 64: the console shows them in turns, the picture all of them in every frame (`mm6_view_screen`). The packets come from a pass of their own, so they hold only what the console does not: positions, priority, the tiles that exist in the list alone (MM6's air bubble and splash on the other games' stages, `mm6_water_tile`; MM9 tiles not placed yet) and, with two players, their colors. Every other part takes its colors from the PPU when it is drawn and its tile as the picture started with it (`mm6_view_chr`: the mod writes a boss's next pose while the old one is still on the screen). What a stage or a boss does to the OAM after that pass goes through one rule for both (`mm6x_sprite_rule` in `src/mm6_crossover4.c`: behind the scenery, or hidden), so a new one belongs there; a place of the OAM that something else has taken since is drawn from the OAM (`taken` in `src/mm6_view.c`). MM6's pass ends when the OAM is full and never reaches the last objects, so the list draws an anim that has not started yet (pair -2) with its first picture. The meters stay whole where a full OAM costs the console some of their pieces. `--sprite-audit FILE` checks each picture against the console's: every object sprite in the OAM must be in the list as the console shows it, nothing may be drawn twice, and the 4:3 picture must equal the console's whenever that has all its sprites. Rows that are no fault: `extra` at the 4:3 picture's sides (the console hides an object whose middle has left the screen) and for a bubble that found no free tile, and frames where a test route holds a position. `--world-audit FILE` does the same for the terrain.

A targeted death-effect scene captures 109 native parts, including all nine survivor parts omitted by the full hardware OAM. On/off gameplay and PCM match; native/interpreter runs and a cold load reproduce the complete packets and first picture. A fresh packaged catalog enables the option, and a simple gameplay scene matches the original native pixels exactly. These checks do not establish complete stage coverage.

`--coop-view split|player1|player2` provides independent 256-pixel horizontal views; split uses two adjacent panes. The in-game Display menu can switch views, including between the two individual views while paused. Logical view widths remain stable through Fit/aspect and window changes; returning to Shared restores the selected aspect policy. Each pane has its own native health/equipment meters. Connected horizontal terrain comes from the native tables, while vertical and scripted scenes retain their native camera.

Ordinary actors activate across the union of the two views, excluding the empty gap. Their native identities retire when they leave that union and can respawn after returning. The distant partner retains real movement, shots and native collisions. Enemies target the nearest living player through their original actor routines, with one shared update and each player's own body, health and inventory. Both target seats, a partner's native death, shared and independent layouts, sprite flicker removal on/off and current-build backend/cold continuation have targeted coverage. Native room scripts retain their leader and source-camera handling. When the anchor dies in a recognized horizontal room, the survivor takes ownership of the original player and camera without a shared retry or life loss. Both death orders, native/interpreter execution, current-build cold loads, terrain pixels and actor reentry have targeted coverage. Unprotected native enemy hits continue to damage the survivor normally.

```text
python tools/qa_views.py --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/views
```

Split and individual views provide native personal inventories while the original pauser holds the common world clock. Each player can select equipment independently; only the pauser resumes play. Shared E-tanks are consumed in a deterministic order, with the pauser first when both request the last tank. A guest's native refill completes before play resumes. The pauser's own menu retains the original pixels, and Proto Man has matching header portraits for Normal, Jet and Power. Different weapon and adapter choices, both pausers, native/interpreter execution and current-build cold picture/state/audio continuation have targeted coverage.

Checkpoint recovery restores personal health and the Buster while retaining ammunition. A team wipe spends a shared life. Hold Select for 90 gameplay updates to withdraw; release and press it again to return beside a safely grounded partner. Shared and independent online policies keep their agreed gameplay profile for the match.

```text
python tools/qa_route.py tests/routes/coop-controls.route --frames 4700 --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/coop-controls --extra=--coop --extra=on
python tools/qa_route.py tests/routes/coop-traits.route --frames 4400 --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/coop-traits --extra=--coop --extra=on
python tools/qa_route.py tests/routes/coop-weapons.route --frames 4850 --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/coop-weapons --extra=--coop --extra=on --extra=--weapon-cycle --extra=on
python tools/qa_route.py tests/routes/coop-life.route --frames 5400 --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/coop-life --extra=--coop --extra=on
python tools/qa_route.py tests/routes/coop-life-reverse.route --frames 5600 --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/coop-life-reverse --extra=--coop --extra=on
python tools/qa_route.py tests/routes/coop-charge.route --frames 4600 --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/coop-charge --extra=--coop --extra=on
python tools/qa_route.py tests/routes/coop-charge-handoff.route --frames 4700 --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/sprite-overflow --extra=--coop --extra=on --extra=--coop-roster --extra=protoman-megaman --extra=--no-flicker --extra=on
python tools/qa_route.py tests/routes/coop-gameover.route --frames 7400 --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/game-over --extra=--coop --extra=on
```

The adapter routes grant the native acquisition prerequisites, select each form through the original inventory, and exercise native movement and attacks:

```text
python tools/qa_route.py tests/routes/proto-adapter-jet.route --frames 5600 --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/adapter-jet --extra=--protoman --extra=on --extra=--no-flicker --extra=off
python tools/qa_route.py tests/routes/proto-adapter-power.route --frames 5600 --exe build/Release/MegaManNESRemix.exe --rom "/path/to/Mega Man 6 (USA).nes" --out qa/adapter-power --extra=--protoman --extra=on --extra=--no-flicker --extra=off
```
