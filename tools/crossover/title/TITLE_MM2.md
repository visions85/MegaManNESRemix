# Mega Man 2: intro, title screen and password screen (research for the NES Remix)

Research only (2026-12-20). Covers what MM2 plays from power-on to its title, the title itself, the
"MEGA MAN NES REMIX" logo plan, the title font and menu, the password screens (added to the scope: the remix's
post-stage screen in MM2's look), and how much of the existing MM2 scene model (`src/mm6_scene2.c`,
`src/mm6_ending2.c`) can host it.

Sources: disassembly `/home/david/code/mega-mega-man/mm2` (bank $0D `bank0D_menus.asm`, fixed bank $0F), the
user's ROM `Mega Man 2 (USA).nes`, and headless runs of the native recomp
`/home/david/code/mega-mega-man/MegaMan2NESRecomp/build-linux-prod/MegaMan2Recomp` (with `--mem-out` dumps of
RAM, CIRAM, CHR RAM, palette and OAM). **Verified** means checked in a ROM read or a recomp run. **Inferred**
means read from the disassembly only. Addresses are from a `ca65 -g` / `ld65 -Ln` link of the disassembly
(byte-identical to the user's ROM in PRG). ROM file offset = `0x10 + bank*0x4000 + (addr - $8000)`
(bank $0D: `0x34010 + (addr - $8000)`; fixed bank $0F at $C000: `0x3C010 + (addr - $C000)`).

**Correction to the brief.** MM2's title does **not** show START / PASS WORD. The title shows **NORMAL /
DIFFICULT** (the US difficulty choice) and **PRESS START**. START / PASSWORD is a separate screen *after* the
title (the password screen family, section 7). The remix menu replaces NORMAL / DIFFICULT on the title.

**Disassembly label warnings (bank $0D).**
- Many title routines carry "Ending" / "Credits" names in their banner comments. They are the title. The
  `title_*` / `prologue_*` labels are right.
- `sprite_8x16_flag` (`$AE`) is **not** a sprite size. The NMI ORs it into PPUCTRL (0F:CFF0 path), so `$02` =
  PPUCTRL bit 1 = **nametable $2800**. `mm6_scene2.c` already treats it so (`S.flag` → `$FA`).
- `title_update_birds` / `title_render_birds` draw no birds. Type-1 "birds" are the building's lit **windows**
  (12 sprites, tiles $30-$35, palette 2). Type-2 is the building's left **ledge** (4 sprites, tiles $36-$38,
  palette 3). They are sprites so they can move with the pan.
- `prologue_text_data` ($AD6F) is mid-text. The story starts at **$AD46** (the routine's base operand).
- `wily_castle_attr_data` ($B2F1) is the **title nametable block**: 64 attribute bytes (read backwards), then
  30 nametable rows stored bottom-up.

---------------------------------------------------------------------------------------------------------
## 1. Power-on to title, screen by screen

Flow: RESET → bank $0E `game_init` → `show_title_screen` (0F) → bank $0D `$8009` → `JMP title_screen_init`
($9EE7). The whole intro + title is one routine. It returns only after START (or the idle timeout) and the
password menu.

| # | screen | code | content | kept? |
|---|---|---|---|---|
| A | copyright | `title_screen_init` $9EE7 → `title_fade_outer` $9F60 | "©1988 CAPCOM CO.LTD / TM AND ©1989 CAPCOM U.S.A.,INC. / LICENSED BY / NINTENDO OF AMERICA. INC." | **boot logo: left out** |
| B | story | `title_skyline_col_loop` $9F9D → `title_rooftop_fade_speed` $A049 → `prologue_crawl_init` $A078 | city skyline + building, 5 pages of 2 text lines | **intro: kept** |
| C | pan up | `prologue_crawl_check` $A0D7 → `title_pan_accel` $A0E5 → `title_pan_decel_init` $A10D → `title_rooftop_init` $A13A | scroll up the building to Mega Man on the roof | **intro: kept** |
| D | title | `title_ground_columns` $A17C → `title_menu_init` $A1E0 | MEGA MAN II logo, NORMAL / DIFFICULT / PRESS START, Mega Man on the roof | **title: kept** |

### A. Copyright (boot, left out)
- Setup:
  - PPUCTRL $10, PPUMASK $06.
  - MMC1 control **$0F** (horizontal mirroring).
  - CHR group 2 (`chr_ram_bank_load` 0F:C644).
  - Nametables cleared, palette all $0F.
- Text: four records at `title_copyright_text` $AE95 (count, PPU hi, lo, tiles): `$2147`, `$2181`, `$21CB`,
  `$2204`. Sounds $FE, $FF (stop).
- Fade: `palette_ram+1` steps through `title_fade_brightness` $AE54, indexed $1F down to 0, 10 frames a step.
  That is 32 steps = **320 frames** (in 30, hold 260, out 30).
- **START (new press, `& $08`) at any frame → `title_skip_to_rooftop`** ($A7B0, the title at once).

### B. Story (intro, kept)
1. **Rendering off.** Copy two screens of metatile layout from **bank $07** (`current_stage` = 7, Crash Man's
   metatile set: `$8000` + m·4 = four 16x16 ids TL BL TR BR, attribute `$8400` + m):
   - layout **$8A00** → CIRAM $000 (NT $2000): the story screen.
   - layout **$8A40** → CIRAM $400 (NT $2800): the sky above.
   Verified: a renderer of that format matches the dump at frame 500 tile for tile, except the 44 text cells.
2. Palette $0F, OAM cleared, rendering on. Entities: Mega Man state, windows (type 1, Y $47 / $6F) and ledge
   (type 2, Y $27 / $47).
3. **City fade-in** `title_rooftop_fade_speed`: 3 palettes x 32 bytes from `title_rooftop_pal_frames` $AA4F,
   one every 8 frames.
4. `prologue_crawl_init`: **music $0E**.
5. Five pages, each of 2 lines of 27 tiles:
   - `prologue_text_column_load` $A553 reads from `$AD46` + 27·n into the column buffer.
   - The lines go to **$2303 / $2343** (rows 24 and 26, column 3).
   - Text colour = `palette_ram+5` (BG palette 1 colour 1), stepped by `title_fade_brightness`, 10 frames a
     step. That is **320 frames a page**.
   - The loop ends when `general_counter` = $0E (after page 5).

   | page | line 1 (row 24) | line 2 (row 26) |
   |---|---|---|
   | 1 | `   IN THE YEAR OF 200X,    ` | `A SUPER ROBOT NAMED MEGAMAN` |
   | 2 | `       WAS CREATED.        ` | ` DR.LIGHT CREATED MEGAMAN  ` |
   | 3 | ` TO STOP THE EVIL DESIRES  ` | `        OF DR.WILY.        ` |
   | 4 | ` HOWEVER,AFTER HIS DEFEAT, ` | `   DR.WILY CREATED EIGHT   ` |
   | 5 | `    OF HIS OWN ROBOTS      ` | `   TO COUNTER MEGAMAN.     ` |

   Story font: $C0 + n for A-Z, digits $A0-$A9 (`200` = A2 A0 A0), `.` = $DC, `,` = $DD, space $00.

### C. The pan
1. **Accelerating part** `title_pan_accel`:
   - `sprite_8x16_flag` = 2 (NT $2800 base), `scroll_y` = $F0, then −0.5 px a frame (`scroll_y_page` −$80).
     This runs until the borrow (480 frames).
   - While `scroll_y` < $40, `title_building_column` ($A57C) writes one item a frame into **NT $2000**, which is
     off-screen above. Odd `scroll_y` values write an attribute pair. Even ones write a 32-tile row: NT row
     `y/2` comes from `$B2F1 + ((y/2) ^ $1F)·32`.
   - So the title's nametable is built row by row during the pan.
   - Window and ledge sprites fall with the pan (`title_update_birds`: gravity, respawn at Y $48).
2. **Decelerating part** `title_pan_decel_init`: flag 0 (NT $2000), `scroll_y` $F0 → $C0 at −0.5 a frame.
3. **Rooftop** `title_rooftop_init`:
   - BG palette ← `title_black_palette` $AAAF (black, so the logo stays hidden).
   - Mega Man appears (frame defs `title_megaman_def_ptr_lo` $AB23).
   - `scroll_y` −2 a frame to 0.
4. **Title CHR** `title_ground_columns`: **80 frames** of `ppu_column_fill` (0F:C747). Each frame copies 32
   bytes from **bank $09 $B000 + 32·i** to **PPU $1000 + 32·i**: BG tiles $00-$9F, the MEGA MAN logo. This is
   CHR upload with rendering on, through the NMI column path.
5. 32 more frames, then `ending_ground_palette` $AABF → BG palette. **The title appears in one frame, with no
   fade.**

**Skip.** Every wait in A-C tests **START new press** (`p1_new_presses & $08`) → `title_skip_to_rooftop` $A7B0.
That routine:
1. Turns rendering off.
2. Copies the same 80 CHR rows.
3. Writes the title NT from $B6D1 backwards (30 rows) plus attributes (`wily_castle_attr_data` read $3F → 0)
   to $2000.
4. Loads palettes `title_rooftop_palette` $AA8F then `ending_ground_palette`.
5. Places windows (Y $CC), ledge (Y $A4) and Mega Man (Y $77).
6. Turns rendering on and `JMP title_menu_init`.

Verified: START at frame 500 → black 501-504, **title at 505**. A, B and Select do nothing in the intro.

### Idle title → attract loop (verified)
- `title_menu_init`: **music $0D**, timer `ending_timer` = **$0B00 = 2816 frames**, `difficulty` = 0.
- Any cursor move resets the timer.
- On timeout: `inc ending_state`, then the same exit as START (teleport out, fly away, 62 frames).
  `title_fly_done` RTSes because `ending_state` ≠ 0, and bank $0E `game_init` calls `show_title_screen` again.
- So **the whole thing restarts from the copyright screen** (A). There is no demo.
- In the remix, replay from B (the copyright is a boot screen).

### Music (MM2 sound ids, `DATA_REFERENCE.md`; ids from the code)
- Copyright: $FE (SFX off), $FF (music off).
- Intro: **$0E "Opening"**, from `prologue_crawl_init` (after the city fade-in) through the pan.
- Title: **$0D "Title"**, from `title_menu_init`. It also starts on the skip path.
- Cursor: **$2F**. START on title: $FF (stop), then **$3A** (teleport out).
- Password screens: **$10**. Game over: **$0F** (jingle).
- `mm6_music_mm2()` passes $00-$1A as tracks and other ids (SFX, $FE/$FF) as is. Nothing new is needed.

### 6. Reference frames (native recomp, USA, headless from power-on, `--shot-every` 1-4)
Input lines are `FRAME BUTTONS`. `-` releases (the brief's `NONE` was not used).

Idle (no input):

| frames | phase |
|---|---|
| 0-12 | power-on, black |
| 12-40 fade in; **40-296** full; 296-320 fade out | A copyright (boot) |
| 320-344 | black (rendering off: skyline layouts drawn) |
| 344-368 | city fades in (3 steps, 8 frames apart). Music $0E starts at the end |
| **400-656** | page 1 fully lit (fade in from ~368, out to ~716) |
| **720-976 / 1040-1296 / 1360-1616 / 1680-1936** | pages 2-5 |
| **1960** | pan starts (accelerating, NT $2800 base) |
| ~2440-2536 | decelerating part |
| ~2536-2628 | rooftop scroll, building goes black-palette |
| 2628-2736 | Mega Man on the roof over black, logo CHR uploading |
| **2740** | **title**, instant, music $0D. Hair animation (5-frame toggle), cursor blink (8 frames) |
| 5556 | timeout: teleport (sound $3A), fly away, 62-frame hold |
| 5684 | black. **5700**: the copyright again (5700-5980), story fade at 6028: the loop is ~5660 frames |

With START:
- `500 START` / `504 -`: black 501, title **505**.
- `2800 START` on the title:
  - Teleport frames 2802-2868 (animation every other frame from `title_teleport_anim_table` $AE7B, 26
    entries; $3A at entry 4).
  - Flies off, 62-frame hold, black 2930.
  - **START/PASSWORD screen at 2938.** It is instant: `init_scroll_and_palette` loads the palette with no fade.
- `3100 DOWN`, `3150 START`: fade 3158-3174, scroll right 3174-~3270, grid screen fades in by ~3282.

---------------------------------------------------------------------------------------------------------
## 2. Title screen (verified by the `--mem-out` dump at frame 2800)

**CHR** (BG pattern table **$1000**, sprites **$0000**, PPUCTRL $10|$80; 8x8 sprites):
- Group 2:
  - Sprites: bank $06 $9000 x8 pages → $0000, bank $00 $9800 x8 → $0800.
  - BG: bank $09 $A000 x16 → $1000.
- Overlay: bank $09 **$B000-$B9FF** → **$1000-$19FF** (BG tiles $00-$9F: the logo and II).
- Font, building and digits ($A0-$FF) stay from group 2.

**Nametable** $2000 (CIRAM $000). Scroll 0, no split, no IRQ, horizontal mirroring:
- MEGA MAN logo: rows 5-11, tiles $01-$7E (row 5 columns 10-21, widening to row 11 columns 4-27).
- **II**: rows 13-16, columns 13-18: `AC AD AE AF` (row 13, columns 14-17), `B0-B3` (row 14), `B4-B9`
  (row 15), `BA BB BB BB BB BC` (row 16).
- "NORMAL": row 19, column 8 (`CE CF D2 CD C1 CC`).
- "DIFFICULT": row 21, column 8 (`C4 C9 C6 C6 C9 C3 D5 CC D4`).
- "PRESS START": row 24, column 6 (`D0 D2 C5 D3 D3 00 D3 D4 C1 D2 D4`).
- Building: columns 20-31 from row 13 down (roof $F0-$F7, pillar $EE/$EF at row 17, walls $E0-$ED).
- Attributes (`$23C0`, 64 bytes): `55x8 | 55 55 A1 A0 A0 A4 55 55 | 55 A9 AA AA AA AA A6 55 | 55 55 55 55 01 04 55 F5
  | 55 55 55 50 50 F7 FF FF | 55 55 55 55 55 FF FF FF | 55 55 55 55 55 FF FF FF | 55 55 55 55 55 FF FF FF`.
  - Columns 0-19 of rows 18-29 are palette 1 (white text).
  - The building is palette 3.

**Palette** at the title:
- BG (`ending_ground_palette` $AABF): `0F 15 20 06 | 0F 30 2C 15 | 0F 21 20 0B | 0F 00 10 30`.
- Sprites (from `title_rooftop_palette` $AA8F): `0F 0F 2C 11 | 0F 0F 30 38 | 0F 30 2C 11 | 0F 00 10 30`.
- No palette animation on the title.

**Sprites** (all drawn every frame by `title_render_birds` $A6F7 + `title_render_megaman` $A75F, OAM rebuilt from
$F8 each frame):
- Windows: 12 sprites, type 1, Y $CC, tiles $30-$35, palette 2, X $C0/$C8/$E0/$E8 (`title_bird_*` tables at
  $AAE3).
- Ledge: 4 sprites, type 2, Y $A4, tiles $36-$38, palette 3, X $98.
- Mega Man: 11 sprites at Y $77, X $C8-$D8. Frames 0/1 alternate every 5 frames (`title_advance_megaman_anim`
  $A5F5: hair in the wind).
- Cursor: OAM +$80..$83 from `title_cursor_oam_data` $A2C1 = tile **$A2**, attribute **$01**, X **$30**
  (column 6). Y from `title_cursor_y_table` $A2C4 = **$98 / $A8** (rows 19 / 21).
  - It blinks: Y = $F8 while `frame_counter & 8` = 0.

**Menu loop** `title_menu_loop` $A1EF:
- **START** (new press, `& $08`) confirms, whichever row is chosen.
- A new press of **Up, Down or Select** (`& $34`) toggles NORMAL ↔ DIFFICULT, plays **$2F**, and resets the
  2816-frame timer.
- A and B do nothing. The comment "D-pad or A/B" is wrong: $34 = Up|Down|Select.

**On START** (`title_start_pressed` $A245):
1. Music off ($FF).
2. Mega Man teleports: 26 frames of `title_teleport_anim_table` at 2-frame steps, sound **$3A**.
3. He flies up 8 px a frame.
4. 62 frames hold (nothing moves), then rendering off.
5. MMC1 control $0E (vertical mirroring), then **`password_screen_init`**: the START / PASSWORD screen.

**Remix menu in MM2's style (recommendation).** Keep column 8, the cursor at X $30, and the 2-row spacing.
- Without a save: "NEW GAME" on row 19, "OPTIONS" on row 21 (exactly NORMAL / DIFFICULT's places), cursor Y
  $98 / $A8. PRESS START stays on row 24.
- With a save: "CONTINUE" row 18, "NEW GAME" row 20, "OPTIONS" row 22 (cursor Y $90 / $A0 / $B0). PRESS START
  stays on row 24.
  - Row 18, columns 8-15 is already palette 1: attribute byte $23E2 (columns 8-11) is `55`, and $23E3
    (columns 12-15) is `50` (rows 16-17 palette 0, rows 18-19 palette 1). Nothing to change.
  - Alternative: rows 19/21/23 and PRESS START moved to row 25.
- Clear the old words with $00 (NORMAL 6, DIFFICULT 9 tiles).
- Sounds: $2F to move, START confirms. Add A as confirm and real Up/Down if wanted. MM2 itself toggles on
  Select/Up/Down.
- MM2's teleport-out on START is a natural transition into MM6's slot / options screens.

---------------------------------------------------------------------------------------------------------
## 3. The logo: "II" → "NES REMIX"

- The II is BG tiles **$AC-$BC** (17 tiles), rows 13-16, columns 13-18, centred on x = 128. It sits under the
  MEGA MAN logo, which ends at row 11 and spans columns 4-27 (centre x = 128).
- **Colours (verified pixels):** fill $15 (215,22,87), white edge, dark-red shadow $06. **BG palette 0 =
  `0F 15 20 06`**: colour 1 = fill, 2 = white edge, 3 = dark shadow. These are exactly `gen_title_logo.py`'s
  roles (1 fill, 2 edge, 3 shadow). **The MM6 strip draws unchanged on palette 0**, in MM2's red instead of
  MM6's orange.
- **Free tiles:** 79 tile numbers are not on the title nametable.
  - **$7F-$AB** (45 contiguous): $7F-$9F from the logo overlay, $A0-$AB the story's digits and spare.
  - $BD-$BF, $C0, $C2, $C7, $C8, $CA, $CB, $D1, $D6-$DF (letters not on screen), $E1/$E3/.../$EB, $F8-$FF.
  - The II's own $AC-$BC (17) are free once it is cleared.
  - Recommended: **`FIRST_TILE $80`, `LAST_TILE $AB`** (44 slots, 28 needed). Write them **after** the logo
    overlay upload (the 80-row copy writes $1000-$19FF = tiles $00-$9F), i.e. when the BG palette goes in.
  - Do not use $C1-$DA: they are the letters the menu needs.
- **Placement:** **rows 13-14, column 8, X_OFF 4** (pixels 68-182, columns 8-22), the II's top row.
  - Row 12 stays blank between logo and strip.
  - The building's roof starts at column 24 on row 14, and the pillar at column 20 on row 17, so the strip is
    clear of both.
  - Rows 12-13 (MM6's own placement) also fit. Row 12 touches the logo's bottom row.
- **Clear the II:** rows 13-16, columns 13-18 → $00.
- **Attributes:** rows 13-14 straddle attribute row 3. Set **$23DA-$23DD** (columns 8-23, rows 12-15) to `00`
  (palette 0). They are now `55 55 01 04`. Column 24+ ($23DE `55`, the building) is untouched. Rows 14-15
  columns 8-23 hold nothing else.
- A generator variant needs `FIRST_TILE`/`LAST_TILE`, `ROW = 13` and the output names changed.

---------------------------------------------------------------------------------------------------------
## 4. Fonts

**Title / story font** (BG, group 2, verified CHR dump):
- **A-Z at $C1-$DA** (letter = $C0 + n). `.` $DC, `,` $DD, digits **0-9 at $A0-$A9**, space $00 ($C0 also blank).
- **No letters are missing:** N E W G A M C O T I U P S are all there.
- NEW GAME = `CE C5 D7 00 C7 C1 CD C5`, CONTINUE = `C3 CF CE D4 C9 CE D5 C5`, OPTIONS = `CF D0 D4 C9 CF CE D3`.

**Password / game-over font** (BG, group 3): **ASCII**, A-Z at **$41-$5A**, space $40. Full alphabet, verified.

---------------------------------------------------------------------------------------------------------
## 7. Password screens (for the remix's post-stage screen)

All use **CHR group 3**:
- Sprites $0000: bank $00 $9800 x14 + bank $09 $AC00 x2.
- BG $1000: bank $08 $8000 x4, $09 $AC00 x2, $08 $8400 x4, $09 $9F00 x6.

They also share:
- Metatile layouts from **bank $05** (`current_stage` = 5, Flash Man's metatile set: the same format
  `mm6_ending2.c`'s `render_layout` already draws).
- **Vertical mirroring** (MMC1 control $0E).
- BG $1000.
- The palette from `init_scroll_and_palette` $A9B2: `init_scroll_palette_data` $AEF7 → `palette_anim_target`, the
  targets being **`password_target_palette` $AEF9**. Verified at the START/PASSWORD screen:
  `0F 35 21 11 | 0F 30 3C 21 | 0F 27 17 07 | 0F 30 11 0C || 0F 0F 30 16 | 0F 0F 30 0F | 0F 30 30 30 | 0F 0F 0F 0F`.

Look:
- Blue brick backdrop, palette 0: tiles `04 06 / 05 07` repeating.
- Boxes with a pink frame ($35), black interior (tiles `00 02 / 01 03`), palette 1 (white text $30).

Text records (`ppu_column_data_upload` $A98B: record X → `ppu_column_table_index` $AFBD → `password_ppu_layout_data`
$AF39: PPU hi, lo, count, tiles; sent through the NMI column buffer, one record a frame):

| # | PPU | row, column | text | used by |
|---|---|---|---|---|
| 0 | $258C | 12, 12 | ` START   ` | START/PASSWORD menu |
| 1 | $25CC | 14, 12 | ` PASSWORD ` | START/PASSWORD menu |
| 2 | $258C | 12, 12 | `PASSWORD ` | invalid password |
| 3 | $25CC | 14, 12 | `ERROR -   ` | invalid password |
| 4 | $258B | 12, 11 | `CONTINUE` | game over menu |
| 5 | $25CB | 14, 11 | `STAGE SELECT` | game over menu |
| 6 | $260B | 16, 11 | `PASSWORD ` | game over menu |
| 7 | $2266 | 19, 6 | `PRESS A-BUTTON` | password display (NT $2000) |
| 8 | $26CA | 22, 10 | `PASSWORD ` | weapon-get screen menu |
| 9 | $270A | 24, 10 | `STAGE SELECT` | weapon-get screen menu |

### 7a. From the title: START / PASSWORD, then entry (`password_screen_init` $A2C6)
- **Drawing:**
  - Layouts `$8D40` → NT **$2400** (the menu box, rows 10-17, columns 10-23).
  - Layouts `$8D80` → NT **$2000** (the 5x5 grid box rows 4-21, columns 4-21, labels 1-5 / A-E, and a dots-left
    box rows 18-25, columns 22-29). Verified: the renderer matches CIRAM tile for tile.
  - Records 0 and 1 are written straight (the loop to X = $19).
  - Music **$10**.
  - `init_scroll_and_palette(1)`: shows NT $2400, instant, no fade.
- **Menu** `password_grid_init` $A311:
  - Cursor OAM 0 from `password_cursor_oam` $AFC7 = Y $F8 → **$60 / $70**, tile **$22** (▶), attribute 0,
    X **$58**.
  - It blinks (`frame_counter & 8`).
  - Up/Down/Select/Start (`& $3C`): non-START toggles, sound **$2F**.
  - START: row 0 → `password_exit` (game start, stage select). Row 1 → `password_enter_mode` $A357.
- **Entry** `password_enter_mode`:
  1. Fade out.
  2. `scroll_right_until_wrap` $A9CC: scroll X +8 every 3 frames until NT $2000 shows.
  3. Grid OAM from `password_grid_oam_data` $AFCB.
  4. 25 dot sprites.
  5. Fade in.
  6. Cursor with auto-repeat (24 frames, then every 8), A places (sound $42), B removes, 9 dots then decode.
  - The grid labels and dots-left counter are sprites ($25-$29, $E1-$E5, the counter $24 + dots left).
- **In the remix this whole screen is replaced** by the title menu and MM6's slot screen. It is described only
  for completeness.

### 7b. Game over (`game_over_screen_init` $B101): the screen to use for the remix
1. Group 3, `current_stage` 5.
   - Layouts `$8E00` → NT $2000: the "GAME OVER" box, rows 12-17, columns 10-23.
   - Layouts `$8E40` → NT $2400: the **menu box**, rows 10-19, columns 8-25.
2. "GAME OVER" `game_over_text_data` $B1E0 (`47 41 4D 45 40 4F 56 45 52`) → **$21CC** (row 14, column 12).
3. Music **$0F**, `init_scroll_and_palette(0)`: NT $2000 shown.
4. During the next **125 frames** records 4, 5, 6 go to NT $2400 one a frame.
5. Fade out, `scroll_right_until_wrap`: NT $2400. Then `metatile_full_screen_render` $A9EA of layout `$8E80`
   into NT $2000, one column a frame (64 frames, black): the password display screen.
6. Music **$10**, fade in (`palette_fade_in` $A8D4: 4 steps, every 4th frame).
7. **Menu** `game_over_menu_start` $B175:
   - Cursor OAM 0 from `game_over_cursor_oam` $B1E9 = tile **$22**, attribute 0, X **$48** (column 9).
     Y from `game_over_cursor_y_table` $B1ED = **$60 / $70 / $80** (rows 12/14/16). Blinks on `frame_counter & 8`.
   - Down/Select (`& $24`) move down, Up moves up, wrapping over 3 items. Sound $2F.
   - START: CONTINUE (0) / STAGE SELECT (1) → `game_over_exit` (lives = 3, RTS). PASSWORD (2) →
     `password_show_grid` $B224 (scroll to the grid, dots shown, A to return) → back to this menu.

Rendered from the ROM (same renderer as above): the menu box reads `▶ CONTINUE / STAGE SELECT / PASSWORD`. The box
interior is rows 12-17, columns 10-23 (14 tiles wide). Its attributes are palette 1: bytes $27DA-$27DD = `44 55 55
55`, $27E2-$27E5 = `04 05 05 05`.

**This menu box is the password-screen look without the grid.** It is MM2's own screen with no grid on it
(the grid is on the other nametable, only shown for PASSWORD). For the remix:
- **Draw:** group 3 CHR, layout `$8E40` into the shown nametable (NT $2400 with vertical mirroring, or render it
  into $2000 and show that; the remix's mirroring is free).
- **Palette:** `password_target_palette` (fade in as `palette_fade_in`).
- **Text:** two lines in the 14-wide interior, ASCII font:
  - **"SAVE"** (`53 41 56 45`) on row 12, column 11. This is the remix's STAGE SELECT action, on top like MM6's
    menu.
  - **"RETRY STAGE"** (`52 45 54 52 59 40 53 54 41 47 45`) on row 14, column 11.
  - Or keep MM2's own words in MM2's order: CONTINUE row 12, STAGE SELECT row 14, with record 6 left out.
  - The PASSWORD row is not drawn; the interior stays black.
- **Cursor:** tile $22, attribute 0, X $48, Y $60 / $70, blink 8 frames, move sound $2F.
- **Music: $10** (MM2's password theme). Before it, for a game over only, the "GAME OVER" box, jingle $0F and
  125 frames, if the remix wants the full MM2 sequence.
- **Letters:** S T A G E L C O N I U R Y V all exist ($41-$5A).
- The grid area to leave out is NT $2000's layout `$8D80`/`$8E80` (rows 4-21, columns 4-21, plus the counter box
  and the OAM grid). Simply never draw that nametable.

After a boss MM2 itself shows the menu on the **weapon-get screen** (`weapon_get_menu_init` $BBC9):
- Records 8/9 "PASSWORD / STAGE SELECT" at rows 22/24, column 10.
- Cursor from `weapon_get_cursor_oam` $BF70, Y table `weapon_get_cursor_y` $BF6E.
- PASSWORD shows the grid on the same blue screen.
- The game-over box above is the better template: it is the password family's own screen.

---------------------------------------------------------------------------------------------------------
## 5. Model fit (`mm6_scene2.c`, `mm6_ending2.c`)

The MM2 model is not a full machine copy. It is a **phase machine** (`step()` = MM2's work up to its next
`wait_for_vblank_0D`) over a `Scene` struct holding the MM2 variables it needs. `present()` turns MM2's NMI work
into MM6's buffers:
- OAM $0200, palette $0360.
- Column buffer → MM6's VRAM queue $0780.
- Scroll $F9 / $F7, nametable bits $F8 / $FA, PPUCTRL $FC = $90, mirroring $FB, mask $FD.

Whole screens go straight into CIRAM / CHR (`cyc_mod_ciram_upload`, `cyc_mod_chr_poke`) with rendering off.
It is hosted in MM6's castle-map routine through hooks at 3B:BB4C and 3E:C5F6.

**Already there (reuse):**
- `present()`:
  - `mm6_scene2.c`'s version has **horizontal mirroring** and `S.flag` → `$FA` (NT $2800). That is the pan.
  - `mm6_ending2.c`'s version has **vertical mirroring** + `$F8` nametable bit, **and the column-buffer path**
    (rows of up to 32 tiles + palette through `$0780`). That path is needed for the story lines, the building
    rows, the attribute pairs and the menu text records.
  - Merge the two (mirroring and the NT bits as state).
- `chr_group(n)` (ending2): groups 2 and 3, from the code's own operands.
- `render_layout(addr)` (ending2): MM2's 64-byte metatile layout, verified here for bank $05. **Make the bank a
  parameter**: the story screens use bank $07 ($8A00 / $8A40), with the same `$8000` / `$8400` table addresses
  (verified match).
- `palette_inc_range` (ending2: `palette_fade_in`'s step with `password_target_palette`), `clear_oam`, sound
  queue + `flush_sounds`, the save/restore of MM6 bytes, the savestate record pattern.
- `apply_gravity` / `stars` in scene2 are the Wily-map pan. The title pan is its own small loop.

**Missing:**
1. **The intro script** as phases:
   - Copyright skipped. Start at the skyline (2 layouts, bank $07).
   - City fade (3 palettes).
   - 5 text pages (27-tile rows into the column buffer, 320-frame fade per page).
   - Pan in three parts with `title_building_column` (rows from $B2F1 / attribute pairs).
   - Window / ledge / Mega Man sprites (`title_update_birds` gravity and respawn, `title_render_birds`,
     `title_render_megaman` with the frame-definition tables).
   - Rooftop scroll, 80-frame CHR upload.
   - Palette switch.
   About 14 phases.
2. **CHR upload with rendering on** (80 x 32 bytes to $1000+): `cyc_mod_chr_poke` at the frame it happens (MM6
   draws from the same CHR, so a direct poke per frame is equivalent). Or do all 80 at the rooftop start, since
   the BG palette is black then.
3. **START skip** (`title_skip_to_rooftop`): new press, from any intro phase. `Q.pad`-style new presses are
   enough (MM2 tests new presses, not held).
4. **The title:** the menu patch (rows 18-22, cursor sprite $A2, blink), the logo swap (section 3), the idle
   timer 2816 → replay from the story, and the teleport-out exit on confirm.
5. **The password look** (section 7b): group 3, layout `$8E40`, palette, two text lines, cursor $22, music $10.
   Optionally the GAME OVER box first.
6. **Horizontal scroll** (`scroll_right_until_wrap`) only if the MM2 game-over sequence is played in full.
   Ending2's `present` writes `$F7` = 0. A scroll-X byte is needed then.

**Size estimate:**
- Intro: ~250 lines (script phases ~170, sprite routines ~60, building column ~20).
- Title + menu + logo + teleport exit: ~120 lines.
- Password look: ~70 lines (~110 with the GAME OVER box and the scroll).
- Shared present / layout parameterising: ~30 lines.
- Total ≈ **450-520 lines** in a new `mm6_title2.c` on the scene2/ending2 pattern.
- Hosting is the coordinator's design: game.toml has 4 hook slots left. The castle-map host
  (3B:BB4C / 3E:C5F6) is the pattern every scene uses.

**Open points:**
- Replay after idle from the story or a new random game.
- The remix may keep MM2's 2816-frame title timer, or MM6's own.
- Keep MM2's START-only confirm, or add A.

---------------------------------------------------------------------------------------------------------
## Built (2026-12-20): `src/mm6_title2.c`

- One MM2 frame per MM6 title-loop frame (hooked from `mm6_title.c` at 3E:CEB3), as a protothread over MM2's own
  routines: story, pan, roof, logo CHR, title, idle teleport, and the START skip. The NMI's PPU writes are queued
  and applied at the frame's end; writes made with rendering off go straight to CIRAM / CHR.
- New presses come from MM6's held byte $40, because `mm6_save.c` clears $42 while the story holds the menu back.
- MM6's NMI clips the left 8 px. `mm6_scene1.c`'s mask hook writes MM2's mask, which shows them, while the title runs.
- Checked against the MM2 recomp (offset 122 frames):
  - Story, pan and roof: frame-identical (2,418 frames).
  - Skip: START at MM2 500 gives black 501-504 and the title at 505, as in MM2. MM2's own frame 500 is half-drawn:
    rendering goes off mid-picture.
  - The title differs only in tile rows 13-16 (logo) and 19/21 (menu).
  - The idle teleport plays and the story replays.
- Savestates load mid-pan and match an unbroken run. `mm6_save.c`'s record now carries the title menu, as 8 bytes.
- Menu sounds: cursor $2F; the choice $3A, MM2's teleport sound on START.
- Not done: the post-stage screen in MM2's look (section 7b).
