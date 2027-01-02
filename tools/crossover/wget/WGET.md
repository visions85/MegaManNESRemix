# Weapon-get screens in every game's look

User's rules:
- Each time a weapon is won, one game's weapon-get screen is picked at random: MM2 to MM7, MM9 or MM10 (with their files). MM1 has no such screen, so it is left out.
- Or the player picks one, or the stage's own game: OPTIONS, PRESENTATION, WEAPON GET (a player's wish, F9 `20270101-102235-e97112`; "The option" below).
- Any weapon of any game can show on any look: its full name and its colours.
- Each look plays its own game's weapon-get song: MM2 $17, MM3 $35, MM4 $14, MM5 $14, MM6 $16, MM7 `weapon`, MM9 `M9_GETWEAPON`, MM10 `M10_GETWEAPON`.
- Every look ends with a firing demo, even MM2-MM5, whose own screens have none.
- There is no START skip.
- If Proto Man is playing, the big picture shows his colours until the weapon flash.
- If Bass is playing, he stands in Mega Man's place, from the player's MM10 files (`src/mm6_wget_bass.c`, `../mm10/BASS.md`).
- A second thing won with the same boss gets its own line: "AND RUSH JET", "AND ITEM-1", MM6's adaptors and Beat parts.

The research on each game is in `WGET_MM1.md` .. `WGET_MM10.md`.

## The option

`weapon-get N` in `<progress>.settings`, for every slot: 0 random, 13 the stage's own game, else the game (`mm6_style.c`; `pick` in `mm6_wget.c` asks `mm6_style_game`). It counts with STYLE CUSTOM;
a STYLE of one game gives that game's look, and MM1's is MM2's (`../title/STYLE.md`).
`MM6_WGET_GAME` goes before it. A look that cannot be played (no file) falls back on a random one.

Online the two copies have to show the same: the choice is not asked there, the pick is random as before, and MM10's never comes, because a player with another
region's `w_get.bin` would not have it.

## How it works (`src/mm6_wget.c`)

MM6's own screen (3B:BD1B) always runs. When another game's look is picked, MM6's screen stays hidden and silent underneath, and the look is drawn over it. This is the same approach as the post-stage screen (`mm6_post.c`).

1. **Arm.** `mm6_bosses.c` (3F:F6FB, the weapon is granted) calls `mm6_wget_arm(weapon, extra)`.
   - MM6's own bosses use `WGET_MM6 + $0699`. Their extras are Jet (Plant), Power (Knight) and Beat parts (`$06A5` = 4).
   - The look is picked here. `MM6_WGET_GAME=n` forces one.
2. **Song.** `mm6_music.c` turns MM6's request $16 into the look's song, and mutes MM6's sound effects while a look is running.
3. **Begin.** MM6's palette load from BD58 (`C9EF`, return BD5B) starts the look. MM6's PPU shadows (FB/FC/FA/F7/F9/F8/F4/069C/069D/FD) are saved first.
4. **Look frames.** At each frame's end (`mm6_wget_frame_end`, from `mm6_host.c`) the look runs one frame of its game. It presents its own OAM, palette, scroll and CHR/nametables.
5. **Hold.** MM6 reaches its 90-frame wait at BE08 (`C5F6`, return BE0B). MM6's thread is held there (`$25+thread` = 2 each frame) until the look's own sequence is over.
6. **Demo.**
   - The shadows are restored and `FD` is set to $1E. `FD` must be set because the fade-in that MM6 skipped would have set it.
   - The look hands over its backdrop: its BG CHR (4 KB), one nametable, its BG colours, and dx/dy.
   - Each frame the backdrop is put back under MM6's own sprites:
     - its CHR goes into the BG half (by PPUCTRL bit 3);
     - its nametable goes into the page MM6 shows;
     - its BG colours go into `$0360-$036F`. `$46` is raised only when a colour changes: MM6's NMI sends no graphics in a frame with a palette upload.
   - MM6's sprites are moved by dx/dy. They are hidden until Mega Man is placed (the wait from BE5D) and his colours begin to fade in: MM6 leaves him black for 30 frames, which shows on MM5's green and MM9's blue.
   - A sprite is moved only once (`S.put`). MM6 makes no sprite pass while it waits (about 80 frames after the last shot) or in a slow frame. Moved again each time, he and his shot flew off to the upper left (issue 61).
   - A moved sprite stays its owner's (`mm6_view_part_moved`), or Proto Man and Bass are not drawn in his place (issue 66). They also stay for the last picture, when MM6 has taken him off its list (`mm6_wget_held`), on MM6's own screen too.
   - The weapons see no walls, and a floor where he stands (`wpn_solid` while `$0698` is set), not the stage left behind (issue 52: the Hyper Bomb lay in the box below MM2's picture; Water Wave did not fire at all).
   - MM6's demo loop and its fade (CA3D, `$48`) then run as normal, and the fade darkens the backdrop.
7. **Done.** The password/next screen (F2B4, `mm6_save.c`) calls `mm6_wget_done()`.

Savestates: the framework's record is "mm6.wget". Each look keeps its own state in its scene model's record, under the scene's script fingerprint.

## Looks

| game | file | host | own sequence, then MM6's demo |
|---|---|---|---|
| MM2 | `mm6_wget2.c` | MM2 scene model | to the end of the typing and colour flash. The PASSWORD / STAGE SELECT menu is replaced by a hold |
| MM3 | `mm6_wget3.c` | Q3 | beam-in, pose, slide, "YOU GOT", flash |
| MM4 | `mm6_wget4.c` | Q4 (`mm6_scene4_wget_*`) | bank 39 L_8CBC: spin, slide, "YOU GOT", 60-frame flash, 60 + 60 frames |
| MM5 | `mm6_wget5.c` | Q5 | rails, stars, spin-in, typing, flashes |
| MM7 | `mm6_wget7.c` | its own | `WGET_MM7.md`: frame and big Mega Man slide in, flash, YOU GET, he fades |
| MM9 | `mm6_wget9.c` | MM9 scene / intro9 | "YOU GOT A NEW WEAPON!", flash, name. MM6's demo replaces MM9's own |
| MM10 | `mm6_wget10.c` | its own | `WGET_MM10.md`: big picture, white, grid, strips that open |
| MM6 | — | — | MM6's own screen, untouched |

MM4 notes:
- The name uses MM4's font: letter tiles at $80 + n, space $9A.
- '-' and the digits 1-3 are drawn into tiles $9C-$9F (the digits come from MM4's title font).
- The weapon's colour block follows MM4's pattern: palette 0 = `0F L M D`, palette 2 = `0F 20 M 27`, palette 3 = `0F L M 16`.
- The extra line goes on rows 14 and 16.
- The demo Mega Man stands where the bust stopped (x $48).

## Testing

`--mm2-stage concrete --mm2-checkpoint 2410:22`, walk right, `MM6_BOSS_HP=1`, fire: the fight is won at once (burst: page 29, air: 20). (`wg.sh` of the older checks is gone.)
- The weapon get starts at frame 4090; a look begins at 4106. (With `run.sh`'s keys of 2027-01-01: won at 4560, a look begins at 4588.)
- Two players: the checkpoint's poke must reach both, `--coop on --mm6-coop-poke 2450:0:03E5:80 --mm6-coop-poke 2450:1:03E5:80`.
- `MM6_WGET_DEBUG=2` traces the demo hand-off.
- Savestates: use `--save-state F:FILE`, then `--load-state FILE`. Screenshots after loading must match the uninterrupted run. MM4 was checked this way mid-look (4300) and mid-demo (4800).

## Known differences from each game's own screen

- **MM2.** No PASSWORD / STAGE SELECT menu: the finished picture is held for 60 frames instead. Dr. Light's message on the item path is left out.
  - Names over 14 letters split at the last space, as MM2 splits Quick Boomerang.
  - An extra that doesn't fit on one line gets MM2's second "GET EQUIPPED WITH" page.
  - The demo Mega Man stands in the window, where the big picture stood.
- **MM3.** MM3's 16-frame fade-out of the stage is left out: MM6 has already faded its own stage out. After that, the timing matches MM3 frame for frame.
  - The demo Mega Man stands where the pose stood (x $C0), so his shots have about 64 px before leaving the screen.
- **MM5.** The shutter really is split (scene5's split mode 6, $29C0). The demo backdrop is a single nametable, though:
  - the lower rail sits 6 px higher and the text 2 px lower than under the split, so the picture jumps slightly when the demo starts;
  - the stars are sprites, so they are gone during the demo.
- **MM9.**
  - The star speeds are `mm6_intro9.c`'s made-up ones: the real table is in the DOL, which isn't among the `--mm9-dir` files.
  - The beam-in timing is a guess.
  - The stars freeze during the demo (they are part of the backdrop).
  - MM6's demo replaces MM9's own demo, which starts at MM9 frame 419.
  - The boss intro shares its picture code (`mm6_intro9_picture/cut`). It was checked pixel-identical to main over Concrete Man's intro.

Proto Man: `w->proto` is `mm6_char_proto()` (main's Proto Man, merged here). Every look shows his colours on the big picture until the flash, checked with `proto.route` (SELECT on the centre icon at 1470). The demo draws him or Bass too, on every look and on MM6's own screen.
