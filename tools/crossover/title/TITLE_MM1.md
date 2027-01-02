# Mega Man 1: title screen and a "password screen" in MM1's style (research for the NES Remix)

Research only (2026-12-20). Covers what MM1 plays from power-on to its title (nothing: the title comes first),
the title itself, where "NES REMIX" goes on a logo that has no number, the title font and menu, the post-stage
screen the remix needs in MM1's look (MM1 has no password screen: its game-over screen is the model), and how
much of the existing MM1 scene model (`src/mm6_scene1.c`, `src/mm6_scene1_int.h`, `src/mm6_ending1.c`) can
host it.

Sources: disassemblies `/home/david/code/mega-mega-man/mm1-plasticsmoke` (labels and addresses used by
`mm6_scene1`; `src/fixed/fixed_tail.asm`, `src/bank05.asm`) and `/home/david/code/mega-mega-man/mm1-lsmmega`
(`home/title_game_over_screen.asm`, `screen/title.asm`, `screen/game_over.asm`, `engine/init.asm`,
`engine/game_over.asm`), the user's ROM `Mega Man (USA).nes`, and headless runs of the native recomp
`/home/david/code/mega-mega-man/MegaMan1NESRecomp/build/MegaManRecomp` (built for this note, Release, from the
same ROM) with `--mem-out` dumps of RAM, CIRAM, CHR RAM, palette and OAM. **Verified** means checked in a ROM
dump or a recomp run. **Inferred** means read from the disassembly only.

MM1 is UNROM: 16 KB PRG banks at $8000 (bank 0-6) and the fixed bank 7 at $C000, CHR RAM.
ROM file offset = `0x10 + bank*0x4000 + (addr & 0x3FFF)` (fixed bank: bank 7).
"Stage $0A" below is MM1's pseudo-stage for the title / game-over resources: `stage_bank_switch` maps bank
`$0A - 6 = 4`, and stage ≥ 6 picks the "Wily" half of each stage table, so all title data sit in **bank 4**.

---------------------------------------------------------------------------------------------------------
## 1. Power-on to title, screen by screen

Flow (plasticsmoke names): RESET → `boot` (bank 5 `$9000`: two warm-up vblanks, RAM clear, `ppuctrl_shadow`
= $10, `ppumask_shadow` = $06) **falls through** into `title_return` (`$9038`). There `lives` is 0 (cleared
RAM), so `title_score_screen` (fixed `$F956`) draws the **title**; it would draw the game-over screen if
`lives` were negative. The same routine is reached from `megaman_death` when lives underflow (the game over).

| # | screen | code | content | kept? |
|---|---|---|---|---|
| A | title | `5:$9038 title_return` → `7:$F956 title_score_screen` | MEGA MAN logo, TM, PRESS START, the © / licence lines | **title: kept** (the legal lines: see section 2) |

- **There is no boot logo and no intro.** The legal text ("TM AND ©1987 CAPCOM U.S.A.,INC. / LICENSED BY /
  NINTENDO OF AMERICA INC.") is printed on the title screen itself (verified).
- **There is no story after the title either**: START goes to the stage select.
- **The title is silent.** Nothing is queued on the title (verified: the WAV of the run is flat from frame 1
  until the stage select's music).
- **Idle:** the title waits for START forever. No timer, no demo, no attract loop (verified: one picture hash
  from frame 8 to frame 1200).
- **START:** the wait loop `score_wait_start` (`$FA0D`) compares `controller_1` (held buttons, `$14`) with
  exactly `BTN_START` ($10). START with any other button held does nothing; A, B and Select do nothing. Then:
  - `hit_flash_palette` (`$C74F`): BG palette queue 1 → `$03F0` (the alternate palette, palette 3 black),
    queue 2 → `$03D0`.
  - `palette_timer` ($37) = **$78**. The NMI's `palette_tick` (`$D60A`) switches the BG palette between the two
    queues every 8 frames: **PRESS START blinks** (it is the only text in palette 3) for 120 frames.
  - `seq_frames` ($3C) = **$80**: 128 frames, then `screen_off` (`$D495`) and back to bank 5 →
    `title_clear_score` (score 0, `lives` = 2) → `stage_entry` → the stage select.
  - **No sound** on START.

### Reference frames (native recomp, headless from power-on)
Frame N = `--screenshot` index (`s_0NNNN.png`). Input lines are `FRAME BUTTONS`, and `-` releases.

Idle (no input):

| frames | phase |
|---|---|
| 0-5 | power-on grey |
| 6-7 | partial / black |
| **8** | **title**, complete, no fade (drawn with rendering off, then NMI on). Static to the end of the run (1200) |

With START (`300 START` / `304 -`):

| frames | phase |
|---|---|
| 304-424 | PRESS START blinks: 8-frame period (palette 3 ↔ black) |
| 428 | black (`screen_off`) |
| **436** | stage select picture; its music from ~440 |

Game over (`100 START`, `400 RIGHT`, `420 START` = Guts Man; `1000 POKE 00A6 00` = lives 0, `1000 POKE 006A 01`
= HP 1, `1100 RIGHT` held): the death at ~1136, explosion to ~1270, black, **game-over screen at 1374-1376**
(instant, no fade), **jingle $03 from ~1378 to ~1525**, then silence. Cursor on CONTINUE.

---------------------------------------------------------------------------------------------------------
## 2. Title screen (verified by the `--mem-out` dump at frame 200)

Drawing, in order (`title_return` then `title_score_screen`; all with rendering off, written straight to the
PPU; lsmmega `home/title_game_over_screen.asm`):

1. **CHR** `load_stage_chr` (`$C75B`) with stage $0A: bank 4's second list at **`$8D20`** (ROM 0x10D30), 6
   records (ref, pages). Ref → source `$8000 | (ref & $FC) << 6` in bank `ref & 3`:

   | ref, pages | source | CHR RAM | contents |
   |---|---|---|---|
   | $40, 13 | bank 0 $9000 | $0000-$0CFF | sprite tiles $00-$CF (Mega Man etc.) |
   | $E2, 1 | bank 2 $B800 | $0D00-$0DFF | sprite tiles $D0-$DF (digits, the **$DA arrow**) |
   | $D8, 1 | bank 0 $B600 | $0E00-$0EFF | sprite tiles $E0-$EF |
   | $5E, 1 | bank 2 $9700 | $0F00-$0FFF | sprite tiles $F0-$FF |
   | $A3, 8 | bank 3 $A800 (ROM 0xE810) | $1000-$17FF | **BG $00-$7F: the logo** |
   | $E0, 8 | bank 0 $B800 (ROM 0x3810) | $1800-$1FFF | **BG $80-$FF: font, ©1987, misc art** |

   `mm6_scene1.c select_screen()` already does exactly this (`load_chr_list(4, 0x8D20)`).
   The dumped CHR RAM $1000-$1FFF equals these ROM bytes (verified).
2. **Palette** `load_stage_palette_aux` (`$C483`): the Wily-half block at bank 4 **`$8CD0`** (ROM 0x10CE0)
   - 32 bytes → $3F00. 48 bytes → shadow `$03D0` (BG, sprites, then the 16-byte alternate BG at `$03F0`).

   | | colours |
   |---|---|
   | BG | `0F 21 20 0B` / `0F 15 20 06` / `0F 20 0F 0F` / `0F 20 0F 0F` |
   | sprites | `0F 2C 11 0F` / `0F 20 38 0F` / `0F 30 26 0F` / `0F 30 15 0F` |
   | alternate BG (START blink) | `0F 21 20 0B` / `0F 15 20 06` / `0F 20 0F 0F` / `0F 0F 0F 0F` |

3. **Nametable** `$2000`:
   - Fill: 960 x tile **$7F** (blank, colour 0).
   - Attributes from **`$8EC7`** (ROM 0x10ED7), read backwards (X = 7..0, 8 bytes per attribute row): rows
     0-7 of attributes = `00 / 55 / 00 / 00 / AF / AA / AA / AA` (one value per row).
   - The logo: 7 runs of **incrementing tiles** (counting on from Y = 0) at hi `$8ECF` / lo `$8ED6` /
     length `$8EDD`, X = 6..0:

     | row | columns | tiles |
     |---|---|---|
     | 7 | 10-21 | $00-$0B |
     | 8 | 9-22 | $0C-$19 |
     | 9 | 8-23 | $1A-$29 |
     | 10 | 7-24 | $2A-$3B |
     | 11 | 6-25 | $3C-$4F |
     | 12 | 5-26 | $50-$65 |
     | 13 | 4-27 | $66-$7D |

     That is a trapezoid, 126 tiles $00-$7D, centred on x = 128.
   - `$23DE` = **$A0** (rows 14-15, columns 24-27 → palette 2) and `$21D9` = **$94 $8D** "TM" (row 14,
     columns 25-26).
   - 4 strings from **`$8EE4`** (ROM 0x10EF4), each: address hi/lo, length, tiles:
     - `$222B` "PRESS START" (row 17, columns 11-21)
     - `$22C1` "TM AND ©1987 CAPCOM U.S.A.,INC." (row 22, columns 1-31)
     - `$230B` "LICENSED BY" (row 24, columns 11-21)
     - `$2344` "NINTENDO OF AMERICA INC." (row 26, columns 4-27)
4. `score_menu_common` (`$F9F7`): `$BC` = 0, `hide_sprites` (all 64), NMI on (`ppuctrl_shadow` | $80 = **$90**:
   BG $1000, sprites $0000, 8x8). Scroll 0, nametable 0, no IRQ (UNROM has none), no palette animation, **no
   sprites at all**.

**Colour layout:**
- Logo row 7: attribute palette 1 (`15 20 06`: the red top of "MEGA").
- Logo rows 8-13: palette 0 (`21 20 0B`: blue / white / dark green).
- TM: palette 2.
- Rows 16-17 (PRESS START): palette 3. This is the row that blinks.
- Rows 18-29 (the legal lines): palette 2. Both palettes 2 and 3 have white as colour 1, so the text looks the
  same until the blink.

### The menu in MM1's style (recommendation)
MM1's title has no cursor and one line of text. Use its PRESS START line and the cursor of MM1's own two-choice
menu (the game-over screen, section 7):
- **Text:** column 11 (where PRESS START starts).
  - With a save: CONTINUE row 17, NEW GAME row 19, OPTIONS row 21.
  - Without one: NEW GAME row 17, OPTIONS row 19.
  - Clear PRESS START (11 wide) first.
- **Cursor:** sprite tile **$DA** (a right arrow: colour 1 body, colour 3 shadow), attribute **1** (sprite
  palette 1 = `20 38 0F`: white arrow, black shadow; the same on the title and the game-over screen), X **$48**
  (two columns left of the text, as the game-over cursor sits at $50 for text at column 12), Y = row × 8
  (MM1's own convention: $80 for row 16).
  - So Y **$88 / $98 / $A8** for rows 17 / 19 / 21.
- **Colours:** row 17 is palette 3, rows 18+ palette 2. Both draw the letters white on black, so **no attribute
  change is needed**.
  - To make the chosen line blink on confirm like PRESS START, set that row's attribute quadrants to palette 3
    and run `hit_flash_palette` + 120 frames. Optional.
- **Input:** MM1 has no title menu input, so pick from its own menus:
  - The game-over menu moves with **Select** and confirms with **START**.
  - The stage select / pause menu play cursor sound **$1F** (plasticsmoke `bank06.asm`: `menu_move_done`,
    the select's input loop). The stage select's START plays **$1C** (`select_start_pressed`).
  - Suggestion: Up/Down/Select move with $1F. START confirms, silent as MM1's title, or with $1C.
- **The legal lines** (rows 22, 24, 26) are MM1's copyright / licence text, i.e. the "legal screen" the remix
  leaves out for other games. Recommendation: **clear them** (fill $7F). They do not collide with the menu in
  any case (the menu ends at row 21). Keeping them is also possible if the coordinator prefers the authentic
  picture.
- **Music:** MM1's title has none. The remix plays MM1's ending theme ($0E) there (user, 2027-01-02; `mm6_title13_frame`). It ends after 5576 frames and comes
  again every 5640. There is no unused song to take instead: of the 17 songs of bank 4's table ($9A60) $06 is $07's data once more, and every byte from $9AC6 to
  $B897 belongs to a song the game plays, but for end marks and instrument tables (USA version).

---------------------------------------------------------------------------------------------------------
## 3. The logo: where "NES REMIX" goes (MM1 has no number)

**Free space:**
- The logo ends at row 13, and "TM" sits at row 14, columns 25-26.
- PRESS START is at row 17. Rows 14-16 are free apart from the TM.
- The logo is centred on x = 128 (columns 4-27).

**Palette:** BG palette 1 is `0F 15 20 06`: 1 = $15 red fill, 2 = $20 white edge, 3 = $06 dark-red shadow.
These are exactly the roles `gen_title_logo.py` draws (MM6's VI: 1 orange fill, 2 white edge, 3 dark-red
shadow). It is also the colour of the top of "MEGA". **The MM6 strip can be reused unchanged**, in MM1's red
($15 instead of MM6's $26).

**Recommended placement:** directly under the logo, **rows 14-15** (one attribute half-row, so the
attributes stay clean), **column 8, X_OFF 7**.
- Pixels 71-184: centred on 128 like the logo. 16 columns (8-23), **32 distinct tiles**.
- X_OFF 4 gives 15 columns and 28 tiles, 3 px left of centre.
- The TM (columns 25-26) stays where it is, just right of the strip. A mock-up was checked by eye: it reads as
  "MEGA MAN / NES REMIX ™" with one blank pixel row between the logo and the strip.
- Alternative: rows 15-16 (a one-row gap). These rows straddle two attribute half-rows, and the quadrants of
  rows 16-17 would turn row 17 red, so the menu would have to start at row 19.

**Tile numbers:**
- The title nametable uses only BG tiles $00-$7D, $7F, $81-$9D (letters, . ,), $A0, $AA-$AD (©1987 digits)
  and $C8 (©). The menu adds letters only.
- **$DA-$FF (38 tiles) are unused by the title and by the game-over screen**: those use $D0-$D9 for the
  score digits.
- Recommend `FIRST_TILE $DA, LAST_TILE $FF`. $A1-$A9 and $AE-$C7 are also free.
- The CHR source is bank 0 `$B800` (BG tile t ≥ $80 at ROM `0x3810 + (t-$80)*16`). The remix overwrites its
  copy in `Q1.chr` ($1000 + t*16), not MM1's ROM.

**Attributes for rows 14-15, columns 8-23:**
- Bytes **$23DA-$23DD** (attribute row 3, quadrant columns 8-23) from `00` to **`50`**: top halves (rows
  12-13, logo) stay palette 0, bottom halves (rows 14-15) become palette 1.
- `$23DE` (= $A0, the TM) is untouched.
- A generator variant needs `FIRST_TILE/LAST_TILE = $DA/$FF`, `ROW/COL/X_OFF = 14/8/7` and its own output file.
  The script writes `src/mm6_title_logo.h` today, so do not run it unchanged.

---------------------------------------------------------------------------------------------------------
## 4. Fonts

**Title / game-over BG font** (CHR $1800-$1FFF from bank 0 $B800; verified CHR dump):
- **A-Z at $81-$9A** (letter = $80 + n, A = 1).
- Space **$A0**: solid colour 3, which is black on the title and blue on the game-over screen. $80 is a
  colour-0 blank.
- `.` $9C, `,` $9D, `'` $9E, `!` $9F. Digits **0-9 at $D0-$D9**. © $C8, "1987" $AA-$AD.
- Letters are colour 1 on a colour-3 ground (lsmmega charmap `constants/charmap/upperbits.asm`).

**No letters are missing.** All of N E W G A M C O T I U P S, and S T A G E L C V R Y, are there:

| text | tiles |
|---|---|
| NEW GAME | `8E 85 97 A0 87 81 8D 85` |
| CONTINUE | `83 8F 8E 94 89 8E 95 85` |
| OPTIONS | `8F 90 94 89 8F 8E 93` |
| STAGE SELECT | `93 94 81 87 85 A0 93 85 8C 85 83 94` |
| SAVE | `93 81 96 85` |
| RETRY | `92 85 94 92 99` |

---------------------------------------------------------------------------------------------------------
## 7. The remix's post-stage screen in MM1's style (MM1 has no password screen)

MM1 has no passwords. The user's decision: draw one in MM1's style with MM1's font and MM1's **game-over
music**. MM1's own **game-over screen already is a two-choice "CONTINUE / STAGE SELECT" screen** in that font,
so it is the natural model. The remix's choices (STAGE SELECT / CONTINUE) are its own two lines, and there is no
password grid to leave out.

### How MM1 draws it (verified: screenshot and `--mem-out` at frame 1800 of the game-over run)
Same entry as the title (`title_return` with `lives` < 0 → `title_score_screen` → `gameover_draw` `$FA5C`):

1. **CHR and palette:** stage $0A, i.e. the title's CHR and palette (section 2).
2. **Fill:** 960 x **$A0**, then 64 x **$AA** (every attribute = palette 2).
3. **Palette:** `$03DB` (BG palette 2, colour 3) = **$11** (blue), queued and written at once
   (`queue_bg_palette` `$C73F` + `palette_tick` `$D60A`). Palette 2 = `0F 20 0F 11`: **the whole screen is
   blue $11 with white ($20) letters.** Final palette (dump):
   `0F 21 20 0B | 0F 15 20 06 | 0F 20 0F 11 | 0F 20 0F 0F || 0F 2C 11 0F | 0F 20 38 0F | 0F 30 26 0F | 0F 30 15 0F`.
4. **Text** from bank 4 **`$8EA1`** (ROM 0x10EB1), `$26` bytes of (hi, lo, length, tiles) records:
   - `$212C` "GAME OVER" (row 9, columns 12-20)
   - `$220C` "CONTINUE" (row 16, columns 12-19)
   - `$224C` "STAGE SELECT" (row 18, columns 12-23)
5. **Score:** `$216D` (row 11, columns 13-19), 7 digits `score,X | $D0`.
6. **Music:** `queue_sound #$03` (**track $03 = `track_game_over`**), then `score_menu_common`. Camera is
   reset (`camera_x`, `camera_screen` = 0). Hide all sprites, NMI on.
7. **Menu** `gameover_menu` (`$FA2E`):
   - The 4-byte sprite record at **`$FA58`** (ROM 0x1FA68) goes to OAM **$0204** (sprite 1): Y **$80**, tile
     **$DA**, attribute **$01**, X **$50**. The 5 bytes `90 80 DA 01 50` at `$FA57` double as the Y table:
     $90 / $80.
   - Default choice `$BC` = 1 = **CONTINUE** (the cursor at Y $80, row 16).
   - **Select** (new press, `p1_new_presses` $18) toggles `$BC` and moves the cursor between $80 and $90.
   - **START** confirms (`$BC`: 1 CONTINUE, 0 STAGE SELECT) → `screen_off`.
   - No sounds, no blink.
8. The screen appears **instantly** (rendering off while drawing, no fade), as the title does.

### Music: track $03, a jingle that does not loop
- `audio/music/game_over.asm` ends each channel with `music_end`.
- Measured in the recomp: it plays from ~frame 1378 to ~1525, i.e. **≈150 frames (2.5 s)**, then the screen
  is silent while the player chooses.
- In the remix:
  - Queue it with `m1_snd(0x03)` on the model. `m1_nmi` drains MM1's queue (`$0580`) into `Q1.snd`, and the
    host's `flush_sounds()` hands each id to **`mm6_music_mm1_scene(id)`** (`mm6_music.c`). That queues it in
    the mod's MM1 driver (MM1's own sound code, called at `$C8C1` with its shadow RAM). Ids are MM1's native
    ones (the remix already plays $0B and $00 this way).
  - Stop with `$FF` (mute music) when leaving, as `mm6_scene1.c` does.
  - The silence after the jingle is authentic. If the coordinator wants music under the choice, nothing in MM1
    plays there.

### Recommendation for the remix's screen
- Keep MM1's look exactly: blue $11 field ($A0 + palette 2), white MM1 font, the $DA arrow cursor at X $50.
- **Choices:** CONTINUE (row 16) and STAGE SELECT (row 18), MM1's own strings and order. Default CONTINUE.
  Select / Up / Down move. START confirms.
  - If the remix wants SAVE / RETRY wording, all the letters exist (section 4).
  - Cursor sound: none in MM1's game-over menu ($1F if one is wanted).
- **Header row 9:**
  - "GAME OVER" after a game over, as MM1 shows it.
  - After a cleared stage there is no MM1 text: leave the row blank, or write a word in MM1's font (e.g. "STAGE
    CLEAR", all letters present).
- **The score line (row 11):** leave it out. MM6's engine has no score. If wanted, `$D0-$D9` digits.
- **Music:** track $03 once when the screen appears.
- **No password grid exists**, so nothing to erase. The only MM1 art on this screen is the field and text. MM1
  has no other password-like backdrop worth reusing. The title's logo tiles are in the same CHR, if a logo on
  the blue field is wanted.

---------------------------------------------------------------------------------------------------------
## 5. Model fit (`mm6_scene1.c`, `mm6_scene1_int.h`, `mm6_ending1.c`)

**Already there (reuse as is):**
- The **Q1** model: MM1 RAM (`Q1.ram`, MM1 addresses), nametables `Q1.ciram` (vertical mirroring), the full 8
  KB CHR RAM `Q1.chr`, palette, OAM.
- `m1_ppu_write` / `m1_ppu_read`: rendering-off writes, which is how MM1 draws both screens.
- **`m1_nmi`**: the full NMI `D4A8`, with **`palette_tick`**. That gives the START blink and the immediate
  game-over palette for free.
- `m1_hide_sprites`, `m1_snd`, the protothread `M1_YIELD`, `frame_end` / `present` / `flush_sounds`, and
  `Q1.dark` (screen off).
- **`load_chr_list(4, 0x8D20)`** loads the title CHR (`select_screen` already uses it for the boot path).
- `write_palette_block` and `PALSH` ($03D0) give the palette load.
- `mm6_title_dark()` hook in `on_nmi_mask`.

**Missing (all small):**
1. **`title_draw`**, transcribed from `title_score_screen`'s title branch:
   - The fill, the reversed attribute rows, the 7 incrementing runs, `$23DE` / TM, the 4 strings.
   - `load_stage_palette_aux` for stage $0A (copy 48 bytes from bank 4 `$8CD0` to `$03D0`, write 32 to the
     palette).
   - About 40 lines. All data read from bank 4 / fixed as above.
2. **The remix menu:** clear PRESS START (and the legal rows), write the menu strings, the $DA cursor sprite in
   OAM, input (Up/Down/Select, START), optional blink (`hit_flash_palette`: queue 1 → `$03F0`, `palette_timer`
   $78), and the "NES REMIX" strip (CHR tiles into `Q1.chr` $1DA0+, nametable rows 14-15, attributes
   $23DA-$23DD = $50). About 60 lines.
3. **`gameover_draw` in MM1's style** for the post-stage screen: fill $A0 / $AA, `$03DB` = $11, strings
   (header optional), cursor record, `m1_snd(3)`, the Select/START loop. About 50 lines.
4. **Pad:** the menus need new presses (`Q1.pad` is MM6's new presses; enough). MM1's title compares *held*
   buttons with START; a held byte is only needed to copy that quirk exactly.

**No IRQ, no CHR banking, no scrolling, no sprites beyond one cursor.** MM1's title is the simplest of the six.

**Size estimate:** ≈ **150-180 lines** in a new `mm6_title1.c` on the Q1 model (title ~100 with menu and logo,
post-stage screen ~60), plus the logo header from a generator variant. No new hooks if it is hosted like the
other scene titles; the hand-over to MM6's slot / options screens is the coordinator's design.

**Open points:**
- Keep or clear the legal lines on the title (recommend clear).
- Title music: MM1 has none; the remix plays its ending theme (above).
- The header text on the post-stage screen after a clear (blank, or "STAGE CLEAR").

---------------------------------------------------------------------------------------------------------
## Built (2026-12-20): `src/mm6_title13.c` (shared with MM3)

- The title is drawn once, with rendering off, straight from bank 4: the CHR list, the palette, the $7F fill, the
  attribute rows, the logo runs and the TM. The 4 strings at $8EE4 are left out, so PRESS START and the
  copyright / licence lines are gone.
- NES REMIX sits on rows 14-15, in tiles $DA-$F5, palette 1 (attributes $23DA-$23DD = $50).
- The menu is at column 11, rows 17/19/21, with the $DA arrow at X $48.
- The title is silent. The cursor plays $1F; the choice is silent.
- Checked against the MM1 recomp: only rows 14-15 (strip), 17/19 (menu) and 22/24/26 (the cleared lines) differ.
- The menu route works (cursor, OPTIONS, NEW GAME).
- Not done: the post-stage screen (section 7).
