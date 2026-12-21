# Mega Man 3: title screen and password screen (research for the NES Remix)

Research only (2026-12-20). Covers what MM3 plays from power-on to its title, the title itself, the
"MEGA MAN NES REMIX" logo plan, the title font and menu, the password screen (added to the scope: the remix's
post-stage screen in MM3's look), and how much of the existing MM3 scene model (`src/mm6_scene3.c`,
`src/mm6_scene3_int.h`, `src/mm6_ending3.c`) can host it.

Sources: disassembly `/home/david/code/mega-mega-man/mm3`:
- `src/bank18_stage_select.asm`: title, stage select, game-over / password screen.
- `src/fixed/game_loop.asm`: `main_game_entry`, `game_over`.
- `src/fixed/collision.asm`, `camera.asm`: metatile routines.
- `src/fixed/irq.asm`.

Also the user's ROM `Mega Man 3 (USA).nes`, and headless runs of the native recomp
`/home/david/code/mega-mega-man/Megaman3NESRecomp/build/MegaMan3Recomp` (built for this note, Release) with
`--mem-out` dumps of RAM, CIRAM, palette and OAM. (CHR is ROM: the dump has no CHR, so CHR was read from the ROM
at the bank numbers the dump shows in `$E8-$ED`.) **Verified** means checked in a ROM dump or a recomp run.
**Inferred** means read from the disassembly only.

**Address conventions:**
- MM3 is MMC3 with 8 KB PRG banks.
- Bank $18's title / stage-select code runs with the bank at **$8000** (`$9xxx` addresses). Its data tables
  are also read at `$9xxx`.
- Bank $03's text tables are read with bank $03 at **$A000**. Bank $13 (title / password backdrops, metatiles)
  is at $A000.
- ROM file offset = `0x10 + bank*0x2000 + (addr & 0x1FFF)`. CHR ROM starts at 0x40010, 1 KB page n at
  `0x40010 + n*0x400`.

**Disassembly label warnings:**
- `bank18_stage_select.asm` names the game-over screen `password_screen_entry` / `password_screen_init`
  ($985D). It is what `game_over` (fixed) calls through `stage_select_password` = `$9003`.
- Its comments say cursor Y `$B7` = "Game Start" and `$C7` = "Stage Select". **The text it draws puts STAGE
  SELECT on row 23 (Y $B7) and CONTINUE on row 25 (Y $C7)** (verified screenshot + nametable dump). The code
  agrees with the text: $C7 sets lives = 2 and returns to `stage_reinit` (retry), $B7 goes to the stage
  select.
- `proto_man_sprite_control` ($93FE) is the cursor update. `proto_man_anim_loop` ($98F2) is the menu loop's
  own top.
- The bank-$03 entry labels (`bank03_stage_select_entry` etc.) are addresses in bank $03 at $A000: $A593,
  $A879, and **$A8DD** = `bank03_portrait_setup_routine`, which draws the password dots.

---------------------------------------------------------------------------------------------------------
## 1. Power-on to title, screen by screen

Flow: RESET → task 0 `main_game_entry` (fixed): `irq_enable` = 1, **`submit_sound_ID_D9 #$00` (title music
starts at power-on)**, gravity, bank $18 → `$8000`, `JSR $9009` (title / stage select).

| # | screen | code | content | kept? |
|---|---|---|---|---|
| A | copyright | `18:$9009`: CHR `$9BF7`, `fill_nametable $2000` with $24, palette `$9C03`, text tables **$10** and **$11** (bank $03), `fade_palette_in`, **`task_yield_x $B4` (180 frames)**, `fade_palette_out` | "©1990 CAPCOM CO.LTD / TM AND ©1990 CAPCOM U.S.A.,INC. / LICENSED BY / NINTENDO OF AMERICA. INC." | **boot logo: left out** |
| B | title | same routine, second phase: CHR again, bank $13, **64 frames of `queue_metatile_update`** (layout 0), palette, cursor OAM `$9C69`, `fade_palette_in` → wait loop `$90B4` | MEGA MAN logo, "III", GAME START / PASS WORD, ▶ cursor | **title: kept** |

- **There is no intro** and no story after the title (GAME START goes straight to the stage select).
- The title music ($00) already plays under the copyright screen. With the copyright left out, start $00 when
  the title's drawing starts.
- **The copyright cannot be skipped:** `task_yield_x` reads no pad.
- **Idle:** the title waits forever. No timer, no demo, no return to the copyright (verified: one picture hash
  from frame 316 to 4000, music looping).
- **Title input** (`title_wait_start_loop` `$90B4`, new presses `joy1_press`):
  - **START** → `stage_select_init` (`$90D0`). A does nothing.
  - **Up / Down** set the cursor Y absolutely from `$9BFF`: [0] = $A7 (Down: PASS WORD), [1] = $97 (Up: GAME
    START).
  - No sounds in the loop.
- **On START:**
  - `stage_select_init` picks "fresh" when sprite 0's Y is still the $97 sentinel. PASS WORD (Y $A7) takes the
    "return" path, which scrolls left into the password-entry screen.
  - Stage-select music **$10** (`$9BFD[0]`).
  - The cursor is hidden (Y $F8). The title then scrolls away horizontally into the stage select (mode $07
    split). There is no fade and no confirm sound.

### Music (MM3 sound ids, verified in RAM `$D9` = last `submit_sound_ID_D9`)
- Title: **$00** (from power-on). Stage select: $10.
- Game-over / password screen: **$0E** (verified `$D9` = $0E on that screen; audio non-silent from ~1870 in
  the game-over run).
- Stage-select cursor SFX **$1B** (`SFX_CURSOR`, bank $18 `horizontal_input_check`). Code-verified, not
  checked by ear. Some MM3 sound labels are known to be wrong (boss intro is $33, weapon get $35), so check it
  by ear.

### 6. Reference frames (native recomp, headless from power-on)
Frame N = `--screenshot` index. Input lines are `FRAME BUTTONS`, and `-` releases.

Idle (no input):

| frames | phase |
|---|---|
| 0-7 | power-on grey; black from 8 |
| ~32-40 | copyright fades in (music $00 already playing) |
| **40-220** | A copyright (boot) |
| 224-232 | fade out |
| 232-~304 | black: CHR, 64 metatile columns (one per frame), palette |
| ~304-316 | fade in |
| **316** | **title**, static (one hash to frame 4000), music $00 looping |

With START (`600 START` / `604 -`):

| frames | phase |
|---|---|
| 602 | cursor hidden |
| 602-617 | picture otherwise unchanged (stage select set-up) |
| 618-~700 | horizontal scroll into the stage select (music $10) |

PASS WORD (`600 DOWN`, `604 -`, `620 START`, `624 -`): the cursor is on PASS WORD from 602. The password-entry
screen scrolls in ~640-700 (grid, END, "STAGE SELECT / PASS WORD" box, blinking grid cursor).

Game over:
- Input: `600 START`, `800 UP`, `830 START` = Snake Man; `1500 POKE 00AE 00` = lives 0; `1500 POKE 00A2 81` =
  HP 1; `1510 RIGHT` held.
- 1856-1868: the stage fades out. **Music $0E from ~1870.**
- Black, then the password screen fades in 1892-1904.
- **"GAME OVER" in the text box 1904-2027.**
- **"STAGE SELECT / CONTINUE" + cursor from 2028** (120 frames after the fade).
- The dot sprites flicker while the screen waits.

---------------------------------------------------------------------------------------------------------
## 2. Title screen (verified by the `--mem-out` dump at frame 500)

- **CHR** (`$9BF7`, ROM 0x31C07, → `$E8-$ED`): **`7C 76 38 39 36 25`**. MMC3 mode 0:
  - BG $0000 = 2 KB $7C ($7C/$7D) and $0800 = 2 KB $76 ($76/$77).
  - Sprites $1000-$1FFF = 1 KB $38, $39, $36, **$25** (the cursor tile $ED is in the last).
- **PPUCTRL** $88 (BG $0000, sprites $1000, 8x8), mask $18. Scroll 0, nametable $2000.
- **No IRQ split** (`$78` = 0, game mode 0), no palette animation, one sprite.
- **Palette** `18:$9C03` (ROM 0x31C13), 32 bytes → `$0620` (fade target):
  `0F 20 21 0F | 0F 21 20 09 | 0F 16 20 06 | 0F 20 37 0F || 0F 30 3C 11 | 0F 16 26 27 | 0F 01 2C 11 | 0F 30 37 26`.
- **Nametable:** `fill_nametable($20, $24)` while the copyright is drawn. The title then overwrites the whole
  $2000 page with **layout 0 of bank $13** (`$AF00`, ROM 0x26F10):
  - 64 metatiles of 32x32 px.
  - `queue_metatile_update` (`$EEAB`) with `$28` = 0..63 and Y = 0 (layout id).
  - One per frame: `drain_ppu_buffer` (`$C4F8`) while rendering is off, then `task_yield`.
  - The result (verified dump):
    - **MEGA MAN logo:** rows 3-9, columns 4-27 (a trapezoid like MM1's), tiles $80-$FF (except $A0 and
      $AF).
    - **"III":** rows 11-14 (section 3).
    - **"GAME START":** row 19, columns 7-16 (`$2267`). Tiles `10 0A 16 0E 24 1C 1D 0A 1B 1D`.
    - **"PASS WORD":** row 21, columns 7-15 (`$22A7`). Tiles `19 0A 1C 1C 24 20 18 1B 0D`.
    - Everything else $24 (colour 0 blank).
- **Attributes** (`$23C0`): `00 00 80 A0 A0 20 00 00 | 00 40 55 55 55 55 10 00 | 00 05 05 85 25 05 05 00 |
  00 00 00 AA AA 00 00 00 | 00 x32`.
  - The top of "MEGA" is palette 2. The rest of the logo is palette 1 (`21 20 09`).
  - The III is palette 2.
  - The menu (rows 19-23) is palette 0 (colour 1 = $20 white).
- **Cursor:** OAM sprite 0 from `$9C69` (ROM 0x31C79): `97 ED 01 28` = Y $97, tile **$ED**, attribute 1
  (sprite palette 1 `16 26 27`: an orange-red ▶), X $28 (column 5). The Y $97 doubles as the "fresh start"
  sentinel. It does not blink.

**Remix menu in MM3's style (recommendation).** Keep the column and the cursor:
- **Text:** with a save, CONTINUE row 19, NEW GAME row 21, OPTIONS row 23. Without one, NEW GAME row 19 and
  OPTIONS row 21.
- All at column 7. Clear GAME START (10 wide) and PASS WORD first. Space between words: $24.
- **Cursor:** X $28, Y **$97 / $A7 / $B7**.
- **Colours:** rows 19-23 are all attribute palette 0, so **no attribute change is needed**.
- **Input:**
  - MM3's title has START only (Up/Down jump to fixed rows, no sound).
  - Suggested: Up/Down step through the rows, with $1B as MM3's stage select uses. START (and A, if wanted)
    confirms.
  - MM3 has no confirm sound on the title.
- **Music:** $00 from the start of the title's drawing (`m3_snd_d9(0x00)`).
- **Fade:** MM3's title fades in (16 frames, `fade_palette_in`); keep it.

---------------------------------------------------------------------------------------------------------
## 3. The logo: "III" → "NES REMIX"

The III (BG palette 2 throughout) uses these tiles:
```
row 11  cols 14-17: 67 68 69 6A
row 12  cols 14-17: 77 78 79 7A
row 13  cols 13-18: A0 6B 3D 3E 3F 66
row 14  cols 13-18: AF 7B 7B 7B 7B 76
```
- That is 17 distinct tiles: $3D-$3F, $66-$6B, $76-$7B, $A0, $AF.
- The free area is rows 10-18 (72 px) between the MEGA MAN logo (ends at row 9) and the menu (row 19), full
  width. The logo is centred on x = 128 (columns 4-27). So is the III (columns 13-18).

**The III's palette matches MM6's VI roles:** BG palette 2 = `0F 16 20 06` (1 $16 red fill, 2 $20 white edge,
3 $06 dark-red shadow). These are exactly the roles `gen_title_logo.py` draws. **The MM6 strip can be reused
unchanged**, in MM3's red ($16 instead of $26).

**Recommended placement:**
- **Rows 12-13** (one attribute half-row; vertically the middle of the III's rows 11-14), **column 8, X_OFF 7**.
- Pixels 71-184, centred like the logo. 16 columns, **32 tiles**. X_OFF 4 gives 15 columns and 28 tiles.
- A mock-up was checked by eye: a 16-px gap under the logo, the menu well below.
- Rows 11-12 would sit closer to the logo but straddle two attribute half-rows, so both would need palette 2
  in columns 8-23.

**Tile numbers:**
- The title nametable uses only $00-$23 (letters / digits), $24, $3D-$3F, $66-$6B, $76-$7B and $80-$FF.
- **$40-$65 (38 tiles) are unused on the title.** They hold password-grid / stage-select pieces in CHR $7C.
- Recommend `FIRST_TILE $40, LAST_TILE $65`. The III's own 17 tiles also become free once it is cleared.
- The remix's model rebuilds its BG pattern table from MM3's CHR banks (`build_picture` in `mm6_scene3.c`)
  whenever CHR is dirty. **The strip's tiles must be written after that rebuild**, into the copy that goes to
  MM6's CHR RAM. They are not in MM3's ROM.

**Edits:**
- Clear the III: rows 11-14, columns 13-18 → $24.
- **Attributes:** the strip spills into columns 8-11 and 20-23, which are palette 0.
  - `$23DA` and `$23DD` (attribute row 3, quadrants for columns 8-11 / 20-23) from `00` to **`0A`** (top
    halves, rows 12-13, → palette 2).
  - `$23DB` / `$23DC` are already `AA`.
- Generator variant: `FIRST_TILE/LAST_TILE = $40/$65`, `ROW/COL/X_OFF = 12/8/7`, its own output file. The
  script writes `src/mm6_title_logo.h` today, so do not run it unchanged.

---------------------------------------------------------------------------------------------------------
## 4. Fonts

**Title BG font** (CHR 1 KB $7C, tiles $00-$3F; verified against the title nametable and MM3's text tables):
- Digits **0-9 at $00-$09**. **A-Z at $0A-$23** (letter = $0A + n).
- Blanks: **$24** is colour 0, used on the title. **$25** is solid colour 3, the space in bank $03's text
  tables.
- `.` $26, `,` $27, `!` $29, © $3C. $34 is the E of the password screen's "END".

**No letters are missing.** Every one of N E W G A M C O T I U P S, and S T A G E L V R Y, is there:

| text | tiles |
|---|---|
| NEW GAME | `17 0E 20 24 10 0A 16 0E` |
| CONTINUE | `0C 18 17 1D 12 17 1E 0E` |
| OPTIONS | `18 19 1D 12 18 17 1C` |
| STAGE SELECT | `1C 1D 0A 10 0E 25 25 1C 0E 15 0E 0C 1D` (MM3's own spacing) |
| SAVE | `1C 0A 1F 0E` |
| RETRY | `1B 0E 1D 1B 22` |

The password screen uses the same BG banks ($7C / $76), so the same font.

---------------------------------------------------------------------------------------------------------
## 7. Password screen (for the remix's post-stage screen)

MM3 shows its password **only after a game over** (`game_over` → `$9003` → `$985D`). There is no password
screen after a boss: MM3 goes from the weapon get back to the stage select. Its menu is **STAGE SELECT /
CONTINUE**, which is the remix's choice. The title's PASS WORD leads to the password *entry* screen (the same
backdrop, menu "STAGE SELECT / PASS WORD", grid cursor), which is not needed here.

### Code (bank $18 at $8000, `$985D`)
1. `fade_palette_out` (16 frames). `oam_ptr` = 4, `prepare_oam_buffer`, yield.
2. **Music $0E** (`submit_sound_ID_D9`).
3. `reset_stage_state` (`$9936`): **vertical mirroring** ($A000 = 0), scroll / weapon state cleared.
4. `camera_x_hi` = 1 (shows nametable 1), `scroll_y` = 0.
5. `metatile_screen_ptr_by_id(2)`: **layout 2 of bank $13** (`$AF80`). `fill_nametable_progressive` with
   `$10` = 4 (**$2400**), one call per frame until `$70` wraps: 16 frames of 4 tile rows, then the attribute
   frame.
6. **CHR** `$E8` = **$7C**, `$E9` = **$76**, `$EC` = **$36**, `$ED` = **$34**. `$EA/$EB` are left from
   before (verified dump: `7C 76 00 01 36 34`). Then `update_CHR_banks`.
7. **Palettes:**
   - BG `$9C43` (ROM 0x31C53) → `$0620`: `0F 20 21 11 | 0F 20 37 11 | 0F 20 10 0F | 0F 20 37 0F`.
   - Sprites `$9C23` (ROM 0x31C33) → `$0630`: `0F 30 15 11 | 0F 37 21 10 | 0F 37 26 15 | 0F 37 26 0F`.
   - Yield.
8. Text table **$01** (bank $03 `$A325`, ROM 0x6335, `$10` = 4): `$270A` "GAME   OVER" (row 24, column 10)
   and `$25D7` "END" (row 14, columns 23-25).
9. `$5E` = $58, game mode (`$F8`, copied to `$78` by the NMI) = **$07** (`irq_transition_first_split`: the
   stage-transition middle strip).
10. Bank $03 `$A8DD`: **the password dots** (sprites, tile $E4, sprite palette 0 = red $15). Yield.
11. `fade_palette_in` (16 frames). Wait **120 frames**.
12. Text table **$02** (`$A33A`, ROM 0x634A):
    - `$26EA` "STAGE  SELECT" (row 23, columns 10-22)
    - `$270A` 11 x $25 (clears GAME OVER)
    - `$272A` "CONTINUE" (row 25, columns 10-17)
    - the END again
13. `password_cursor_init` (`$93E9`): OAM sprite 0 = Y **$B7**, tile **$ED**, attribute **0** (sprite palette 0:
    `30 15 11`, a white ▶ with CHR $34 in the $1C00 slot), X **$40** (column 8).
14. **Loop** (`$98F2`):
    - `$93FE`: new press Up → Y $B7, Down → Y $C7. Absolute, no wrap, no sound.
    - START (new press) confirms. A does nothing.
    - Then every weapon slot with bit 7 clear is refilled.
    - Y **$C7 = CONTINUE**: lives = 2 → RTS → `stage_reinit` (the stage again), or `wily_gate_entry` if
      `stage_select_page` = $12.
    - Y **$B7 = STAGE SELECT**: the stage select (`$9212`), or bank $03 `$A879` on Wily stages.
    - Default: STAGE SELECT.

### The picture (verified: nametable 1, palette, OAM at frame 2700 of the game-over run)
- **Backdrop:** the blue "MEGA MAN III" wallpaper, a 4-row x 5-column tile pattern on palette 0 ($25 = blue
  $11, letters $20 / $21). With r = row mod 4 and c = column mod 5:
  - r = 0: `25 25 25 25 25`
  - r = 1: `63 64 65 25 62`
  - r = 2: `73 74 75 25 72`
  - r = 3: `52 53 25 25 25`
- **Password grid** (frame + 6x6 cells, labels 1-6 on row 3, A-F in column 5): **rows 3-17, columns 5-18.**
  - Frame tiles $2C-$2F, $30-$33, $37-$39, $40-$43. Cells $24 / $38.
- **Right boxes:**
  - The empty box: rows 6-10, columns 21-27.
  - The **END** box: rows 11-17, columns 22-26 ($34 $17 $0D at row 14, columns 23-25).
- **Text box: rows 21-27, columns 4-27.**
  - Frame $30/$31/$33 (top), $37/$39 (sides), $2C/$2D/$2F (bottom). Interior $24.
  - The text rows (22-25) are attribute palette 3 (`20 37 0F`: white letters, black $25 spaces).
- **Attributes** (`$27C0`): all 0 except:
  - `$27D5` = $0C, `$27D6` = $03 (the empty box)
  - `$27DE` = $33 (the END box)
  - `$27E9-$27EE` = `C0 F0 F0 F0 F0 30`, `$27F1-$27F6` = `0C 0F 0F 0F 0F 03` (the text box rows)
- **IRQ:** mode $07 at line $58 is armed. With scroll 0 it changes nothing visible: the whole screen shows
  nametable 1 (verified screenshot). The model can ignore it: `mm6_scene3.c`'s `split_count()` already returns
  0 for mode 7.

### To leave the password out
1. **Do not call `$A8DD`.** No dot sprites; then the flicker the native screen shows is gone too.
2. **Overwrite the grid** (rows 3-17, columns 5-18) and **both right boxes** (rows 6-17, columns 21-27) with
   the wallpaper pattern above. Set `$27D5`, `$27D6`, `$27DE` to 0.
   - Simpler alternative: fill the whole page from the formula and draw only the text box.
   - No other bank-$13 layout has the wallpaper without the grid. Layout 4 is the stage select's.
3. **The text box stays where it is** (rows 21-27). Optionally move it up or centre it; it is one rectangle of
   frame tiles + palette-3 attribute quadrants.
4. **Text:**
   - The remix's two choices are MM3's own text table $02: STAGE SELECT row 23, CONTINUE row 25, column 10;
     cursor X $40, Y $B7 / $C7.
   - The "GAME OVER" phase (table $01 for 120 frames) fits the remix's post-game-over case. After a cleared
     stage, go straight to table $02.
   - SAVE / RETRY wording is possible: all the letters exist.
5. **Music $0E** from the start of the screen (it loops).

---------------------------------------------------------------------------------------------------------
## 5. Model fit (`mm6_scene3.c`, `mm6_scene3_int.h`, `mm6_ending3.c`)

**Already there (reuse as is):**
- The **M** model: MM3 RAM, CIRAM with MM3's mirroring (`M.mir`), MMC3 CHR banks (`M.chr[6]` from
  `$E8-$ED`), `m3_nmi` (OAM, palette `$18`, PPU queue `$19` / `$1A`, CHR `$1B`, scroll), and `build_picture`
  (MMC3 mode-0 banks → one 8 KB BG/sprite image).
- `M3_YIELD`, **`M3_FADE_IN` / `M3_FADE_OUT`** (MM3's 16-frame fades), `m3_snd_d9`, `m3_prepare_oam`,
  `m3_fill_nametable(hi, tile, attr)`.
- **`m3_metatile_ptr` / `m3_metatile_to_chr` / `m3_fill_nt`** = `metatile_screen_ptr_by_id` /
  `metatile_to_chr_tiles` / `fill_nametable_progressive`.
  - `geo_bank()` keeps bank **$13** when `$F5` = $13, which is how both screens set it.
  - **The password page (layout 2, $2400) needs nothing new.**
- Sound routes to `mm6_music_mm3_scene` (`flush_sounds`). The ids are MM3's native ones ($00, $0E, $10,
  $1B, $F0).
- The castle-map host (`mm6_scene3_on_map` / `_on_wait`) shows how a scene takes over MM6's screen. The title
  host is the coordinator's design.

**Missing:**
1. **`queue_metatile_update` (`$EEAB`)** for the title: one 32x32 metatile per frame at `$28` = 0..63 (4 rows of
   4 tiles + 1 attribute byte into `$0780`). About 25 lines next to `m3_fill_nt`, using `m3_metatile_to_chr`.
   - Or draw the title with `m3_fill_nt` on $2000: the same picture in 17 frames instead of 64. The fade-in
     hides it either way, but the frame timing differs.
2. **`write_ppu_data_from_table` (`$939E`)**: bank $03 pointer tables `$A56D` (lo) / `$A580` (hi), records
   (hi | `$10`, lo, count-1, tiles), `$FF` end → `$0780`, `$19` = $FF. About 15 lines.
   - The model's `m3_load_ppu_buffer` is bank $0C's, a different format.
3. **The title script** (`$9009` second phase + `$90B4`):
   - CHR `$9BF7`, `$F5` = $13, 64 metatile frames, palette `$9C03` → `$0620`, rendering on, OAM `$9C69`,
     fade in, music $00.
   - Then the remix menu (text rows, cursor), the logo swap (section 3: III cleared, strip tiles laid into
     the built CHR image, two attribute bytes).
   - About 90 lines.
4. **The password look** (`$985D` without the dots): about 70 lines.
   - Fade out, music $0E, mirroring 0, `camera_x_hi` 1, layout 2 fill, CHR `7C 76 · · 36 34`, palettes
     `$9C43` / `$9C23`, grid erase.
   - Optional table $01 + 120 frames, table $02, cursor $B7 / $C7, input.
5. **Pad:** new presses only (MM3 reads `joy1_press` on both screens). The model's MM6 new-press byte is enough.

**Not needed:** no IRQ split on the title. The password screen's mode $07 is a visual no-op (above). No
palette animation, no entities (one cursor sprite written straight to OAM), no text streamer.

**Size estimate:** ≈ **200-250 lines** in a new `mm6_title3.c` on the M model:
- Helpers ~40.
- Title + menu + logo ~100.
- Password look ~70.

The logo header comes from a generator variant. No new hooks if it is hosted like the castle scenes.

**Open points:**
- Whether the remix shows the "GAME OVER" phase (120 frames) only after a game over.
- Wording: MM3's own "STAGE SELECT / CONTINUE", or SAVE / RETRY.
- Default cursor: MM3 defaults to STAGE SELECT.

---------------------------------------------------------------------------------------------------------
## Built (2026-12-20): `src/mm6_title13.c` (shared with MM1)

- Music $00 starts with the title. Drawn with rendering off:
  - the CHR banks $9BF7;
  - bank $13 layout 0, all 64 metatiles at once (MM3 takes 64 frames; the remix waits the same 65 frames, dark);
  - the III cleared and the strip on rows 12-13 in tiles $40-$5B (attributes $23DA / $23DD top halves = palette 2).
- Then fade_palette_in ($30/$20/$10/0, 4 frames each).
- The menu is at column 7, rows 19/21/23, with the $ED cursor. The cursor plays $1B (not checked by ear); the
  choice is silent.
- Checked against the MM3 recomp:
  - With rows 11-14 and 19-23 masked, the black frames and the three fade steps hash identically to MM3's.
  - The menu route works.
  - A savestate taken mid-fade matches an unbroken run.
- Not done: the post-stage screen (section 7).
