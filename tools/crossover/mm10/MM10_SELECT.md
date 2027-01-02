# Mega Man 10's stage select, and its page in the remix

User request (2026-12-21): "Commit then select page"; then "Go ahead and bring all the portraits in". Page 10 of the remix's
select is MM10's own stage select, drawn from the player's MM10 files at run time (nothing of them is in the repository).
Addresses are MM10 (USA, WiiWare) DOL run addresses (`mm10-files/mm10-game.dol`).

## MM10's select (read from the DOL and the files)

MM10's select is MM9's (`../select/SELECT_MM9.md`) with new files and tables:

| What | Where | Notes |
|---|---|---|
| File | `st_sel_00.bin` (4028 bytes, FNV-1a `$CF7AD3C0`), names at $80313C18 (one for every language) | `st_sel00_*.bin` in the same folder are MM9's, left over (byte-identical to MM9's `st_sel00.bin`) |
| File layout | 3 parts: font (tile header, 66 tiles, 16 colours), map list (one 32x28 map, MM9's entry format), colour cycles | MM9's has 2 parts (maps, font) and two maps (with / without the shop box) |
| Picture | blue field, light-blue stripes, nine frames, the names, a **title bar at the top** with a black inside (lines 12-19) | the 3x3 is 16 lines lower than MM9's: on the NES grid as it is |
| Scene objects | made at $80135BEC with $800D650C (x, y, kind, index); kinds' inits $802F9638 | kind 0 cursor, 1 portrait, 2 centre, 3 shop / menu prompt, 4-5 the title bar's text |
| Cell -> index | $80313C60 (`0 8 5 2 4 3 7 6 1`) through $80313C54 (index 8 = the centre) | cells: Blade, Solar, Sheep / Chill, -, Commando / Nitro, Strike, Pump |
| Index -> stage | $80313C30 (1 2 3 4 - 5 6 7 8): st01 Blade, st02 Pump, st03 Chill, st04 Commando, st05 Sheep, st06 Strike, st07 Nitro, st08 Solar | a portrait is made only while its stage's bit in the beaten mask is clear |
| Portraits | set **$38**, motion index + 1 ($802F96A4), colour row $802F96B0 (`2 3 3 4 1 4 1 2`) | set $38 is laid out as MM9's set 3: motion n+1 is frame n+2, tiles 16(n+1); W = motion 9; faces $0A-$12 (row 5); shop icon $13. Set 3 of MM10's files is MM9's set, left over |
| Cursor | set **$37** motion 6: a white box filling the frame's inner ring (four 32x8 / 8x32 pieces) | blinks 12 frames on, 12 off; shown again (count reset) when it moves ($800D6864) |
| Title | set $37 motion 1: STAGE SELECT (sprite, at 128, 16); motions 2-5 EASY / NORMAL / HARD / EXPERT MODE | set $37 also has `-> SHOP`, `-> MENU` with the Wii button pictures, and small character faces |

Not read: the colour-cycle part of `st_sel_00.bin`, the choosing effect (taken as MM9's: same engine, not checked against a
running MM10). Sounds and select song: MM10's own from `rockman10.brsar` (MM10_SOUND.md).

## The page (`src/mm6_sellook10.c` = `src/mm6_sellook9.c` built with `SL10 1`)

- Page 10 (`PAGE_MM10` in `src/mm6_select.c`), after MM9's and before the rematch room; there with any MM10 stage converted
  (`--mm10-dir`). Cells -> crossover stages 131-138 by `k_mm10_stage`; the centre leads nowhere yet (no castle).
- **All eight portraits** show (user 2026-12-21), converted or not; only converted stages can be picked (A on the others
  does nothing, as an empty cell). Beaten: the boss's bit in `mm6_weapons_mm10()` (set by mm6_bosses.c, weapon or not).
- Map drawn at line 0, lines 224-239 repeat its last 8; BG palette 0 MM10's own blue / light blue / white ($12 shown as $11).
- Title: `MEGA MAN 10` in the top bar in font_pal.bin's letters (MM10's own file, read from its folder), where MM10 writes
  STAGE SELECT. The page arrows sit in the bar.
- The centre is the face of who plays (2026-12-23, `PLAYER_SELECT.md`): Proto Man's and Bass's are painted.
- Portraits, Mega Man's centre face (looking toward the cursor), W, overlays: MM9's fit, on set $38 (`MM6_EN9X_SET10 | set` reads MM10's sets
  through `mm6_en9x_part`). That is the console's picture. Three palettes for 32 blocks of 16x16 left Chill Man a white face, Solar Man one
  orange and edges where blocks meet (reported 2027-01-02), so the player sees MM10's own pictures painted over it, each dot in the file's
  own colour (`mm6_sellook10_paint`): the eight, the centre faces of all three characters and the W. They follow the page's fades by the
  white it shows; black dots stay the console's, for the white flashes. Before that (0.99.5 to 0.99.18) the portraits were the fit's, in
  the old palette's colours. Not in `--screenshot`.
- Cursor: MM10's box from set $37, 12 / 12, reset on a move. Choosing: MM9's flash and fade. Sounds: MM10's
  cursor ($2E, when the cursor changes cell, $80136398) and choose ($2F, $801361E8); its select song (211) on the page,
  swapped with MM9's on a flip and with the other pages' as theirs are. Without MM10's archive, MM9's sounds stand in.
- With the looks off (`MM6_SELLOOK_OFF=1`) the page is MM6's frame with the eight portraits fitted (`fit_mm10`), names under them.

Differences from MM10: the title text; the arrows; no `-> SHOP` / `-> MENU` prompts (START opens the shop on every page);
the choosing effect as MM9's (MM10 stops its song before $2F: MM6's own fade does it here); the version line (EASY / NORMAL ...) is not shown;
the left 8 pixels clipped (as every look).

Checked (2026-12-21): the page, the cursor on several cells and its blink, the face following it, choosing Blade Man (flash, fade,
stage), A on Solar Man's cell (nothing), flipping MM9 -> MM10 -> room -> MM10, the looks-off page. Pages 1-6 and 9 (cursor route,
choosing Concrete Man) are pixel-identical to 559c0f4. Tests: `~/mm10-remix-test/sel/` (run.sh NAME PAGE FRAMES EVERY ROUTE).
