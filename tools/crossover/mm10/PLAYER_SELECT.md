# Choosing who plays: Mega Man 10's PLAYER SELECT

User, 2026-12-23: the choice works as in MM10. User, 2027-01-02: a stage select's centre shows the character who plays, on every page, until
that game's castle is open; then it is the castle's mark as in the game (before, 2026-12-23 to 2027-01-02, each page had its game's own
centre). `src/mm6_select.c`: `whose_page`, `centre_page`, `centre_px`. Mega Man keeps the face each game has for him. It comes for NEW GAME and for CONTINUE; Proto Man and Bass are
still bought in the shop, once for all three save slots.

## MM10's screen (decoded; screen object $800F5708, input $800F59C0, picture $800F5B2C)

`game_lv_en.bin` (26328 bytes, FNV-1a 867EB6D9): fonts, screens, colours. Screens: 0 the frame with OK / BACK, 1-3 the panels of
Mega Man, Proto Man, Bass (at cell row 2, "PLAYER SELECT" is in them), 4 the difficulty's.

| | |
|---|---|
| Rows | 0 the name, 1 OK, 2 BACK; starts on 0 |
| A / START | on 0: to OK; on OK / BACK: leaves (sound $3B each) |
| B | to BACK ($2E) |
| Up / Down | 0 and OK change places; from BACK to 0 ($2E) |
| Left / Right | on 0 the character, round and round; else OK <-> BACK ($2E) |
| Fade | 16 frames in, 16 out (2 of 32 a frame) |
| Cursor | set $59: motion 3 at (120, 144) round the name, motion 2 at (128, 180) / (208, 180) round OK / BACK |
| Arrows | set $59 motion 0 at (184, 140), mirrored at (72, 140); on row 0 they blink 16 / 16 frames |
| Name | set $5A motion 3-5 at (128, 144); 0-2 are ROCKMAN, BLUES, FORTE |
| Help line | set $AD, motions 4 * message + piece, 128 px each from x = 40, y = 200; waits 60 frames, then 8 px left every 21; messages 0 / $0C / $0D by row (4 / 3 / 3 pieces); starts again when the row changes |

Not decoded, not here: the system message MM10 shows after OK with Proto Man or Bass (kind 2, message $2E).

## In the remix

| What | Where |
|---|---|
| The screen, painted through mm6_scene9.c; savestate record `mm6.psel` | `src/mm6_psel.c` |
| Slot screen -> PLAYER SELECT -> the game; BACK -> the slot screen | `src/mm6_save.c` `on_title_input`, `show_players` |
| Who can be chosen: bought or played in any slot; kept as `players N` (bits) in `<progress>.settings`, so a slot begun anew takes nobody away | `src/mm6_save.c` `players_open`, `src/mm6_char.c` `mm6_char_played` |
| The choice takes hold as the stage select begins (3E:CD41); who is unlocked is "YOURS" in that slot's shop too | `src/mm6_save.c` `on_select` |
| Without MM10's files: a list on the slot screen's page (Mega Man, Proto Man); not asked when only Mega Man is there | `src/mm6_options.c` `mm6_options_show_players` |

- CONTINUE starts on the save's character, NEW GAME on Mega Man. Characters not bought are passed over; alone, no arrows.
- Without MM9's files (no shop) everyone is free.
- With Rockman's names it shows motions 0-2 of set $5A; in Japanese the panels are `game_lv.bin`'s and the help line is the remix's own text.
- Not asked in co-op (its own PLAYER 1 option) or a net game. Headless runs skip it, as the slot screen: `MM6_SLOT_SCREEN=1` shows
  both. `MM6_PROTO=1` / `MM6_BASS=1` still start a new game as him.
- SELECT on a stage select's centre turns the page, as on the other cells.

## Zero's panel (user, 2027-01-02)

A fourth panel. He is played as the others are, once he is bought (`../zero/ZERO.md`). Mega Man's panel with its rows cleared and its
stripes turned green, then the pictures of `tools/crossover/zero` (`make_art.py` makes `src/mm6_zero_art.h`) and "ZERO" in MM9's
letters. `src/mm6_psel.c`, `zero_panel`.

## The cheat (user, 2026-12-27: "a cheat menu with option to unlock both. In options menu"; issue 2)

OPTIONS' last page but one, CHEATS (two pages to the left of GAMEPLAY since CREDITS came, 2026-12-29; also from the pause menu): ALL CHARACTERS offers Proto Man, Bass and Zero on PLAYER
SELECT in every slot, without the shop. `cheat-players 1` in `<progress>.settings`; `mm6_save_cheat(MM6_CHEAT_PLAYERS, ..)` in `src/mm6_save.c`.

- It buys nothing: `players_earned` (bought or played) is what is kept and what the shop is told, `players_open` adds the cheat's. While it
  is on the shop shows all three as YOURS, so no screws are wasted.
- Off again: they are locked again, except a character who has played in a save meanwhile (as before: nobody loses a save).
- A change counts from the next NEW GAME or CONTINUE. Co-op never asks who plays. Online it is ignored (the shop must be the same on both
  computers).

## The centres

| Page | Centre |
|---|---|
| 1 | an MM1 box with who plays standing in it, on its floor as the bosses, no name under it (user, 2026-12-23): MM1's own Mega Man, Proto Man's stage picture, MM10's Bass (`mm6_select.c` `standing`) |
| 2-6 | the game's own, whoever plays |
| 9 | Mega Man's faces; Proto Man's (set 3 motion $15, $1F the glint on his visor after a move); MM9 has no Bass: Mega Man's |
| 10 | as MM9's, and Bass's nine (set $38 motions $20-$28, colour row 6) |

With the shop's hairstyle pages 9 and 10 show Mega Man without his helmet (motions $16-$1E), as those games do. These faces need more
colours than the NES picture has left, so they are painted over it (`mm6_sellook9_face`): `--present-out` shows them, `--screenshot` not.

## Checked (2026-12-23)

The screen beside MM10 captures; every row, wrap, OK, BACK; over each game's title; no flash of the title on the way (every frame);
CONTINUE and NEW GAME with saves where the others are bought, only played, or nobody is; without MM10's and without both games' files;
savestates in it and in its black end; every select page with each character; pages 1-5, 9 and 10 with every
boss beaten (an open castle keeps its own centre, whoever plays; page 10 has none open there); as Mega Man pages 1-6, 9 and 10 are the same frame for
frame as e689012 (cursor, choosing a stage). Not checked: a window. Co-op and net games skip it. Tests: `~/psel-test/`.
