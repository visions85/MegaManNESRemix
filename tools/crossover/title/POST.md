# [POST] The CONTINUE / RETRY STAGE / SAVE AND QUIT screen in a random game's look (built 2026-12-20)

After a boss and after a game over, MM6 shows its password screen as the remix's SAVE / RETRY STAGE menu
(3F:F2B4, `mm6_save.c`). Each time it opens, `src/mm6_post.c` picks one game (`mm6_post_pick`) and the screen
takes that game's look and that game's password-screen song (`mm6_music.c` [CONT] asks the same pick):

| Game | Look (no password grid) | Song | Research |
|---|---|---|---|
| MM1 | its game-over screen: GAME OVER (after a game over only), SAVE, RETRY STAGE in MM1's font, its arrow | game over $03 | TITLE_MM1.md section 7 |
| MM2 | the game-over menu box (layout $8E40 bank $05), CHR group 3, palette $0D:$AEF9; blinking cursor | password $10 | TITLE_MM2.md section 7 |
| MM3 | the "MEGA MAN III" wallpaper and the text box | password $0E | TITLE_MM3.md section 7 |
| MM4 | visual set $17, pseudo-stage $11 screen 1 with the grid and END button cleared, palette 39:$9509 | password $0D | TITLE_MM4.md section 7 |
| MM5 | screen 1 of $26 = $10 / $27 = $0F, the record at 17:$8BE6 (CHR banks + palette); the grid, ball and END boxes cleared | password $13 | TITLE_MM5.md section 7 |
| MM6 | MM6's own screen (no change) | $15 | |
| MM9 | (its files installed) the save screen's window, `sav_en.bin` (`mm6_scene9.c` paints it over MM6's) | $07 | TITLE_MM9.md section 6, mm9/DIFFERENCES.md |

How it runs:
- Picked at 3F:F2B4 (`mm6_save.c` on_password_shown -> `mm6_post_arm`); for another game's look MM6's colours are
  kept black from there, so its grid never shows. Begins at 3F:F473 (`mm6_save.c` on_password_grid). MM6 keeps
  running its own screen underneath: its menu, its cursor row ($05B1, valid once its cursor Y $04CB is $BA / $CA) and the choice stay MM6's.
- At each frame's end (`mm6_host.c` end -> `mm6_post_frame_end`) the screen is presented over MM6's shadows: OAM
  (one cursor sprite), the palette ($0360, $46 = 1), scroll, PPUCTRL / mask; MM6's buffered nametable uploads ($47)
  are dropped. MM6's fade ($48, taken off every colour by its NMI) darkens the picture on the way out.
- Ends at 3E:CD41 (SAVE: the stage select) or 3E:CD49 (RETRY: the stage again), hooks `mm6.post.select` /
  `mm6.post.again`, putting MM6's shadows back. (Hooks at F2B4's return addresses, CD8D / CDAC, never fire:
  a return is not dispatched.)
- The pick hashes the frame number (no game RAM): 1 in 6, or 1 in 7 with MM9. QA: `MM6_POST_GAME=1..6|9` (or
  `MM6_CONT_MUSIC`), `MM6_POST_DEBUG=1`.
- State: savestate record `mm6.post` (and `mm6.scene9` for MM9's); no NES RAM is claimed.

Checked: every look after a game over (route: new game, Blizzard Man, $A9 = 0 and Mega Man's hp 0 at 2500,
DOWN / START on the menu), RETRY and SAVE outcomes, the after-a-boss path (MM5's look after the weapon get),
each game's song request, savestates mid-screen (MM2 599 frames, MM9 199 frames identical).

## Three rows: CONTINUE / RETRY STAGE / SAVE AND QUIT (user, 2026-12-20)

- SAVE became **CONTINUE** (MM6's STAGE SELECT), RETRY STAGE stays (MM6's CONTINUE), and a third row **SAVE AND QUIT**.
  MM9's look says TITLE for the third row (its label screens have no D or Q).
- MM6's lines (`mm6_save.c` on_menu_text) move up a row (22 / 24) and the third goes to row 26; the text rewrite is
  armed for 900 frames now (after a real game over MM6 shows GAME OVER in its box for ~300 frames first: the old
  120-frame window missed it and the menu read STAGE SELECT / CONTINUE). Other looks: MM3 rows 22-26 from column 9
  (row 26 keeps the palette of the box's edge, which it shares attribute cells with: the letters' colour 3 becomes 0,
  black in both; issue 121), MM4 / MM5 rows 21-25 (MM5's box grows by a row at the top and one at the bottom,
  `mm5_box`; issue 109), MM2 row 16 from column 10, MM1 row 20.
- The row is `mm6_post.c`'s: hook `mm6.post.menu` at 3C:8079 (bank $3C's menu at $801D, where MM6 has just placed
  its cursor: menu opened or UP / DOWN), cursor Y $B2 / $C2 / $D2, `$05B1` = 0 for CONTINUE, 1 otherwise.
  START / A is seen at the frame's end.
- SAVE AND QUIT (the save was already written at F2B4) reaches 3E:CD49 like RETRY; there MM6's main thread is sent
  into its frame wait 3E:C5F6 (A = 255) with a return to 3E:CCEB (the title, past MM6's intro): two return addresses
  pushed, the hook "returns". One game's game over screen plays meanwhile (`MM6_OVER_GAME` forces it): its look with
  GAME OVER where that game shows it, no menu, and its game over tune (`mm6_music_game_over`: MM1 $03, MM2 $0F,
  MM3 $0E (MM3 has no jingle: its GAME OVER shows over the password theme), MM4 $0E, MM5 $12, MM6 its own $14, MM9 $08).
  MM6's is its own box with GAME OVER. At random it is picked only after MM6's own look (others draw over its picture); named in OPTIONS, PRESENTATION
  (`STYLE.md`) it always comes, and MM6's thread loads it first (3F:F2AB, `loaded`). 300 frames
  (START / A after 60), fade out, then `$25` = 1 wakes the thread and the title's game is picked again
  (`mm6_title_return`; another game's title plays its intro first, as at power-on).
- Checked: all seven game overs (pictures, sound present, not the menu's song), CONTINUE / RETRY STAGE / UP-wrap to
  SAVE AND QUIT, the title after it (MM6's, and MM4's with its intro). Not checked: after a boss, savestates mid-game-over.
- game.toml: nesrecomp's limit of 256 hooks with an id was reached; raised to 1024 (`GAME_CFG_MAX_MOD_HOOK_KEYS`,
  runner `NES_MOD_MAX_FUNCTION_HOOKS`) in the nesrecomp submodule.
