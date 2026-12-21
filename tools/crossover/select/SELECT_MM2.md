# MM2's stage select, for the MM2 page of the remix's select

Sources: the MM2 disassembly (`mm2/src/bank0D_menus.asm`, `bank0F_fixed.asm`; addresses below come from a ca65
listing of bank $0D, so they are real CPU addresses), the USA ROM (`Mega Man 2 (USA).nes`, MMC1, CHR-RAM,
vertical mirroring), and headless runs of `MegaMan2NESRecomp/build-linux-prod/MegaMan2Recomp` (RAM / CIRAM / OAM /
palette dump at frame 950, screenshots).

Bank $0D code addresses are given as `0D:$xxxx`. File offset = $10 + bank*$4000 + (addr-$8000) for banks $00-$0E,
and $10 + $3C000 + (addr-$C000) for the fixed bank $0F.

Corrections to the disassembly:
- `stage_select_cursor_x` (0D:$861D) holds the cursor's **Y** values, and `stage_select_cursor_y` (0D:$8626) holds the **X** values. The first one is added to OAM byte 0.
- The comment on `controller_1` / `p1_new_presses` in `include/zeropage.inc` gives the bits in the wrong order. The code uses A=$01, B=$02, Select=$04, Start=$08, Up=$10, Down=$20, Left=$40, Right=$80. A test run confirms this: UP on the centre moves the cursor to Air Man.
- `tools/crossover/portraits/mm2.json` calls the cart "UxROM". MM2 USA is MMC1 with 8 KB of CHR-RAM, but its offsets are right.

Reference images are in `~/mm9-select-test/sel/ref/mm2/`:
- `select_850_x3.png`: the screen with the cursor in its hidden phase.
- `select_cursor_air_x3.png`: the cursor on Air Man.
- `choose_flash_x3.png`: the flash after START.
- `bg_chr.png` and `spr_chr.png`: the two pattern tables.
- `mem950.txt`: a full dump of RAM, CIRAM, OAM and the palette.
- `run2/`: every 2nd frame, from frame 0 to frame 1200.
- The route, in `select.route` and `run2/route`, is START at 300, 500 and 700 to reach the select at about frame 750, then UP at 900 and START at 1000.

## 1. Layout

### Code flow (bank $0D)

| addr | what |
|---|---|
| 0D:$8015 `stage_select_init` | PPUCTRL $10 (BG $1000, sprites $0000, 8x8, NMI off), PPUMASK $06, `reset_scroll_state` ($847E; scroll 0, nametable 0, palette animation off) |
| 0D:$843C `load_stage_nametable` | `chr_ram_bank_load` group 0 (0F:$C644), then `ppu_fill_from_ptr` (0F:$C628) A=$0B, ptr $AE00: **1024 bytes -> PPU $2000-$23FF** (whole nametable + attributes); then fills NT $2400 with the boss-intro band (`nametable_fill_table` 0D:$863F, rows 10-17) — not needed for the look |
| 0D:$8026.. | beaten loop: for each stage id 0-7 whose bit is set in `beaten_bosses` ($9A), write tile $00 to its 4x4 portrait (addresses below) |
| | `load_scroll_palette` X=$1F (0D:$829E): 32 bytes from `stage_palette_data` 0D:$8499 into `palette_ram` $0356 |
| 0D:$8078 | the overlay sprites of every unbeaten boss into `oam_buffer` from OAM index 0 (section 3) |
| | `enable_nmi_and_rendering` (mask \|= $18 -> $1E, NMI on), music $0C, `current_stage` ($2A) = 0 (the centre), wait one frame |
| 0D:$80AB `stage_select_loop` | START (`$27 & $08`) -> $80C8; any D-pad (`& $F0`) -> sound $2F + `stage_select_move_cursor` ($82AB); `stage_select_draw_cursor` ($8312); wait for vblank |

There is no fade in. The screen appears complete in a single frame.

### Nametable (bank $0B $AE00-$B1FF, file 0x2EE10; attributes at $B1C0, file 0x2F1D0)
A full 32x30 nametable with no compression. The frame-950 CIRAM matches the ROM bytes exactly. Rows and columns are in tiles.

- Rows 0-1, 27 and 29 are solid $20 (blue). Row 28 is the stripe tile $21 across the whole width.
- **Title, row 2:**
  - stripe $21 at cols 0-8 and 23-31; $20 at cols 9 and 22;
  - "PRESS" at cols 10-14 and "START" at cols 17-21.
- **Frames:** 6x6 tiles at rows 3-8, 11-16 and 19-24, and cols 5-10, 13-18 and 21-26.
  - Top row: $22, then $23 x4, then $24.
  - Left side: $25, $26, $27, $25. Right side: $2B.
  - Bottom row: $28, then $29 x4, then $2A.
- **Portrait interiors: 4x4 tiles at rows 4 / 12 / 20 and cols 6 / 14 / 22** (x 48 / 112 / 176, y 32 / 96 / 160).
  - The tiles are sequential, +4 per row: TL $30, TM $40, TR $50, ML $60, **centre $70 (Dr. Wily's "W" emblem)**, MR $80, BL $90, BM $A0, BR $B0.
  - So the screen uses BG tiles $30-$BF, 9 x 16 = 144 tiles. Tiles $C0-$FF are loaded but unused.
- **Bands:** rows 5/13/21 are $2C and rows 6/14/22 are $2D, between and outside the frames (cols 0-4, 11-12, 19-20, 27-31). These are the light horizontal stripes behind each row of frames.
- **Names:** two lines under each frame. The 2nd line is "MAN", ending at col 10 / 18 / 26.
  - Row 9: BUBBLE at cols 5-10, AIR at 14-16, QUICK at 21-25. Row 10: MAN at 8-10, 16-18 and 24-26.
  - Row 17: HEAT at 5-8, "D" + "r." at 14-15 ($04 $1B), WOOD at 21-24. Row 18: MAN at 8-10, WILY at 15-18, MAN at 24-26.
  - Row 25: METAL at 5-9, FLASH at 13-17, CRASH at 21-25. Row 26: MAN at 8-10, 16-18 and 24-26.
- **Font** (BG): 'A'-'Z' are $01-$1A (ASCII - $40), "r." is $1B, then $1C ',', $1D ''', $1E '!' (uncertain for $1C-$1F).
  - Space is $20, a blue tile (colour 2). Letters are colour 1 (white) on colour 2 (blue).
  - **There are no digits in this CHR.**
- Tile $00 is all colour 0 (black backdrop). It is used for beaten portraits.
- **Attributes** (each portrait cell is 16x16-aligned):

  | Cell | BG palette |
  |---|---|
  | Bubble | 1 |
  | Air, Dr. Wily, Flash, frames, text | 0 |
  | Wood | 2 |
  | Heat, Quick | 3 |
  | Metal | 3, except cols 8-9 rows 20-21, which are 0 |
  | Crash | cols 22-23 are 0, cols 24-25 are 3 |

  Attribute bytes $23C9-$23EE are non-zero: 44 11 / CC 33 / CC 33 / 88 22 / CC 30 / 33. It is simplest to copy all 64 bytes.

### CHR (CHR-RAM; group 0 of `chr_ram_bank_load`, tables in 0F at `chr_group_count_tbl` and the tables after it)

| PPU | source | file |
|---|---|---|
| $0000-$0FFF (**sprites**) | bank $05 $9000-$9FFF (16 pages) | 0x15010 |
| $1000-$1FFF (**BG**) | bank $08 $8800-$97FF (16 pages) | 0x20810 |

The sprite tiles used on the screen are $00-$2E (the portrait overlays, 47 tiles) and $2F (the cursor). `mm6_post.c` (`mm2_chr_group`) and `mm6_wget2.c` already read these tables through the operands of `chr_ram_bank_load`.

### Palettes (`stage_palette_data` 0D:$8499, file 0x344A9; 64 bytes = normal set + flash set)
- Normal set (X=$1F, $8499-$84B8):
  - BG: `0F 20 11 2C | 0F 20 29 19 | 0F 19 37 17 | 0F 28 15 05`
  - SPR: `0F 30 36 26 | 0F 0F 28 05 | 0F 30 38 26 | 0F 0F 36 26`
- What each palette is used for:
  - BG0: frames, text, the blue field and the stripes, plus the Air, Wily and Flash portraits.
  - BG1 is Bubble's greens, BG2 is Wood's, and BG3 is the reds.
  - The overlays use sprite palettes 0-2. **Sprite palette 3 is unused on this screen.**
- Flash set (X=$3F, $84B9-$84D8): `20 30 10 20 | 0F 30 20 10 | 0F 10 20 10 | 0F 30 20 10 | 20 30 20 10 | 0F 30 20 10 | 20 30 20 10 | 0F 30 20 10`.
  - On screen it is only two colours: grey $10 for the blue field, and white for the backdrop, letters and frames (see `choose_flash_x3.png`).
- **No palette cycling or animation** while the select runs: `reset_scroll_state` clears `palette_anim_target` and the counter. The only palette change is the choose flash (section 6).

## 2. Boss order

MM2's screen is a true 3x3 grid, in the same arrangement as the remix's page (`k_mm2_stage = {3,1,4,0,-1,2,6,5,7}`):

```
Bubble(3)  Air(1)   Quick(4)
Heat(0)    Dr.Wily  Wood(2)
Metal(6)   Flash(5) Crash(7)
```
MM2's cursor variable `current_stage` ($2A) is not row-major. It is a position number, read clockwise from the top-left:

| position | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|---|
| cell | centre | TL | TM | TR | MR | BR | BM | BL | ML |

`stage_select_index_table` (0D:$865F, `08 03 01 04 02 07 05 06 00`) gives the stage for each position. The remix's cell maps to MM2's position as {0:1, 1:2, 2:3, 3:8, 4:0, 5:4, 6:7, 7:6, 8:5}. A look only needs this to reproduce MM2's tables. The remix's cell is `$05*3+$04`.

Stage ids 0-7 are Heat, Air, Wood, Bubble, Quick, Flash, Metal and Crash. They index:
- `boss_oam_offset_table` 0D:$85FD (`3C 0C 4C 00 20 84 74 A4`);
- `boss_oam_size_table` 0D:$8605 (bytes: `10 14 28 0C 1C 20 10 18`, i.e. 4, 5, 10, 3, 7, 8, 4 and 6 sprites);
- `portrait_clear_addr_hi` and `portrait_clear_addr_lo`, at 0D:$8531 and $8539.

## 3. The cursor
- **Graphic:** four 8x8 sprites of sprite tile $2F, attribute $00 (sprite palette 0). The tile is a 4x4 square of colour 1 ($30, white) at pixels 2-5, so the cursor is four white dots on the outer corners of the frame.
  - The template is `stage_select_cursor_oam` 0D:$860D, as (dy, tile, attr, dx) × 4: (-8, -7), (-8, +$1F), (+$1E, -7), (+$1E, +$1F).
  - It is added to the base: base Y = 0D:$861D[pos] (`60 20 20 20 60 A0 A0 A0 60`) and base X = 0D:$8626[pos] (`70 30 70 B0 B0 B0 70 30 30`).
  - **For the remix's ($04 col, $05 row):** base X = $30 + $40·col and base Y = $20 + $40·row.
  - The OAM is therefore Y ∈ {base-8, base+$1E} and X ∈ {base-7, base+$1F}. The screen line is OAM Y + 1.
- It is written to OAM $02E0-$02EF (sprites 56-59), after the overlays, so it has the lowest priority.
- **Blink:** `frame_counter ($1C) & 8`: shown for 8 frames, hidden for 8, a 16-frame period. The counter runs free and is not restarted on a move, unlike MM6's cursor animation.
- **Movement:** `stage_select_move_table` 0D:$82CA is 9 rows × 8, indexed by `pos*8 + (press>>4) - 1`.
  - Up, Down, Left and Right go to the neighbour. **There is no wrap:** an edge press stays put.
  - A diagonal or opposite pair keeps the position.
  - Sound $2F ("menu cursor") plays on **any** new D-pad press, even when the cursor does not move.
  - In the remix, MM6's movement (with wrap and page flips) stays in charge. The look only draws the cursor from $04/$05.

## 4. The centre picture
Dr. Wily's "W" emblem (BG tiles $70-$7F, palette 0) with "Dr. / WILY" under it. It is part of the static nametable and is **always shown**, whether the castle is open or not. Nothing in the centre is animated: no face and no sprites. It occupies exactly the same tiles as MM6's centre interior (cols 14-17, rows 12-15, x 112-143, y 96-127). So the remix's Proto Man / shop icon painter (`mm6_select_paint`, x0 = 112, y0 = 96) lines up, but its `centre_on_screen()` test checks MM6's ids, so it needs an MM2 variant that checks for ids $70-$7F.

## 5. Beaten bosses
- `stage_select_init` writes tile $00 over the 4x4 interior of each beaten boss and **omits its overlay sprites**. The result is a black square inside the intact frame, with the name still under it.
  - The interior's top-left NT address, by stage id, comes from 0D:$8531/$8539: Heat $2186, Air $208E, Wood $2196, Bubble $2086, Quick $2096, Flash $228E, Metal $2286, Crash $2296.
- MM2 refuses START on a beaten boss (`stage_select_confirm` $80D9: `beaten_bosses & boss_bitmask_table[stage]` -> back to the loop). The remix lets beaten bosses be fought again; I assume that rule stays, so only the black cell is copied.
- **When all are beaten:** nothing changes on screen. START on the centre is accepted only when `beaten_bosses == $FF`; it sets `current_stage` = 8 and leaves at once (`boss_intro_cleanup`, with no flash and no sound) for the Wily map. Otherwise START on the centre does nothing.

## 6. Entering and choosing
- **Entering:** no fade. Rendering is switched on with the screen complete, the music starts and the cursor is on the centre.
- **Choosing** (0D:$80D9 onward):
  - Sound $3A plays (the teleport sound, used as the confirm).
  - `boss_intro_blink_loop` ($811D) runs for 48 frames (`general_counter` $30 down to 1). It loads the flash palette when `counter & 4`, else the normal one: 4 frames normal, 4 frames flash, six flashes in all. The screenshots confirm this: frames 1010-1013 and 1018-1021 are grey, 1014-1017 are normal.
  - Meanwhile it streams the boss intro's CHR into $0A00-$0FFF; that work is not needed here.
  - The cursor is not redrawn during the flash; OAM keeps whatever phase it was in.
  - After the flash it cuts straight to the boss intro on NT $2400 (music $0A), which the remix already handles elsewhere. There is no fade out.

## 7. Music
Track **$0C** (Stage Select), pushed at 0D:$80A4 (`lda #$0C / jsr sound_queue_push`). `mm6_music.c` [SEL] already plays it on the MM2 page (`k_sel_track[2] = 0x0C`). The SFX are $2F for a move and $3A for a choice. Today the remix plays MM6's $32 / $38 / $33. Playing MM2's would mean routing them through the MM2 sound driver; I did not check whether mm6_music exposes SFX.

## 8. Existing remix code
- **`src/mm6_select.c` (page 2):**
  - It draws MM2's portraits in MM6's frame. `fit_page(2)` fits `k_sel_bosses` (from `mm2.json`) into BG palettes 1-3, sprite palette 3, and sprite tiles $A0-$CD.
  - `draw_page` writes the cells, names and title; when `mm6_wily2_unlocked()` it also writes "DR.WILY / CASTLE|CLEAR" at rows 17-18.
  - `inject_sprites` places the overlays and the page arrows ($CE/$CF, sprite palette 2, y 16, x 64 / 184).
  - `CENTRE_OFF` lets START on the centre through when Wily 2 is open.
- **ROM access:** `mm6_crossover_mm2()` (256 KB PRG). `mm6_post.c` `mm2_chr_group()` / `mm6_wget2.c` read CHR groups by `chr_ram_bank_load`'s operands; the same helper with group 0 gives both pattern tables.
- **Which model to follow:** the screen is static apart from the cursor blink, so `mm6_post.c`'s pattern fits best: draw once from ROM (CHR, NT, attributes, palette), then present each frame (OAM: overlays + cursor; palette).
  - `mm6_scene2.c` and `mm6_title2.c` / `mm6_wget2.c` step a re-implemented MM2 script frame by frame, which is more than needed here (except for the 48-frame choose flash).
  - The closest existing precedents on the select are `mm6_scene4/5_centre_draw` and `mm6_scene5_centre_sprites` (hides MM6's centre face sprites), which already draw another game's picture into the select.

## 9. Problems drawing it over MM6's select, and solutions
1. **Cell geometry differs from MM6's.**
   - MM2's interiors are at cols 6 / 14 / 22; MM6's are at cols 4 / 14 / 24. Rows are the same, 4 / 12 / 20.
   - MM2's frames are 6x6 at cols 5 / 13 / 21; MM6's are at cols 3 / 13 / 23.
   - So the look must replace the **whole nametable** (copy the 1024 ROM bytes into CIRAM $000), not just patch cells.
   - Code that assumes MM6's positions:
     - `set_block_palette`, `nt_text` for names, `portrait_on`, `centre_on_screen` and the beaten-face sprites must be skipped on the MM2 look.
     - Leaving the page must re-upload MM6's saved nametable (`S.nametable`) whole, not only the cells, because other pages draw over MM6's frame.
2. **BG CHR.**
   - Keep MM6's PPUCTRL ($88: BG $0000, sprites $1000) and upload MM2's BG table (bank $08 $8800, 4 KB) to **$0000-$0FFF**. The tile ids then map 1:1, with no remapping of the nametable.
   - This overwrites all of MM6's BG tiles, including its font and frames at $0000-$07FF, which `s_mm6_tiles` does not save. Leaving the MM2 page for any page must restore $0000-$0FFF: reload MM6's gfxset $8A (file 0x22010, 4 KB) or save it once.
3. **Sprite CHR collision.**
   - MM2's overlay and cursor tiles $00-$2F (48 tiles) cannot go at their own ids in $1000 without hitting MM6's select tiles: the cursor $3F/$07/$08, the face $00-$06, sets $79 at $63-$6D and $7A at $97-$98.
   - The remix's free block $A0-$CD is only 46 tiles.
   - **Proposal:** put MM2 tile t at sprite tile **$D0 + t** ($D0-$FF, which MM6's select does not load). Add $D0 to the tile byte of every OAM record taken from 0D:$8541 and the template at 0D:$860D.
   - $D0-$FF being free was checked against MM6's select gfxsets and mm6_select.c only (uncertain for other mods). `mm6_shop.c` saves and restores all of CHR, so the shop is safe.
4. **Sprites.**
   - Hide MM6's cursor object (slot 0, 6 sprites) and its centre face (slot $0E) each frame, as `mm6_scene5_centre_sprites` does. MM6's 8 portrait overlay objects are already turned off for non-MM6 pages.
   - Then put the overlays of every unbeaten boss into OAM, using the records at 0D:$8541 + offset[stage] and size[stage]. They are already absolute screen positions (Y, tile, attr, X).
   - Add the 4 cursor sprites when `counter & 8` is clear.
   - Budget: 47 overlays + 4 cursor + 2 arrows = 53 of 64.
   - Per line, MM2's overlays alone peak at **8 on lines 47-48** (the top row: Bubble/Air/Quick details). That is the limit, but the cursor never shares those lines: with the cursor on its lines, the most is 3 / 5 / 4 for rows 0 / 1 / 2. The arrows (lines 16-23) meet no overlays.
   - MM6's own objects must really be gone from those lines, or the 8-sprite limit drops overlay details on lines 47-48.
5. **Palettes.**
   - MM2 uses all 4 BG palettes, and sprite palettes 0-2, with different values from MM6's. The look writes all 32 bytes into `$0360-$037F` and bumps `$46`, so MM6's fades (`$48`) still apply.
   - The page arrows use sprite palette 2. Under MM2's values that palette would show them yellow and white, so move them to the **unused sprite palette 3** and set it to `0F 0F 30 xx` (shadow black, arrow white). Hiding the arrows is the other option.
6. **Title text.**
   - MM2's title is "PRESS START", and its select CHR has no digits, so "MEGA MAN 2" cannot be written with this font as is.
   - Option A (most faithful, my preference): keep "PRESS START"; the look itself says which game it is.
   - Option B: copy a '2' glyph from MM2's CHR group 3 (the weapon-get font has digits) into a free BG tile ($C0-$FF are unused by this screen) and write "MEGA MAN 2" at row 2, cols 11-20. The text fits between the stripes at cols 9-22.
7. **Centre status.**
   - MM2 always shows "Dr. WILY". The remix's "DR.WILY / CASTLE / CLEAR" caption has no place in MM2's look.
   - Keep the ROM's text. If cleared state must show, write "CLEAR" in MM2's font in the centre name rows. This is a design choice for the user.
   - The Proto Man / shop icon painter must test MM2's centre ids, $70-$7F (see section 4). It paints over the "W", which only happens when the centre is not open, so this is consistent with the other pages.
8. **Choose flash.**
   - MM6's choice does sound $38, then $33, then fade-out CA3D. MM2 flashes for 48 frames, then cuts.
   - To reproduce it, at 3F:F18A on the MM2 look, hold MM6 for 48 frames: hook its frame wait (3E:C5F6) as `mm6_scene2.c` / `mm6_post.c` do. On each frame, write the normal or the flash palette into $0360 by `t & 4`, then let MM6 fade out (or set $48 for an immediate cut).
   - A simpler alternative: alternate the palette during MM6's own fade-out frames. That gives fewer flashes and is uncertain in timing; I have not measured how long CA3D takes.
9. **Entering.** MM6 fades in and MM2 does not. It is harmless to let MM6's fade darken MM2's colours, or the look can set `$48 = 0` at once.
10. **Mirroring, splits and scroll:** none. MM2's select uses only NT $2000 with scroll 0 and no split, which is the same as MM6's select. The NT $2400 band is for the boss intro only.

## 10. Reference screenshots
Made with the standalone port (`MegaMan2Recomp ROM --headless --frames N --input route --screenshot f.png --shot-every N --mem-frame N --mem-out f`), in `~/mm9-select-test/sel/ref/mm2/`. Mesen-style colours. The screen matches the decoded nametable and OAM exactly.

## 11. The look as built (`src/mm6_sellook2.c`, 2026-12-21)

- **Picture:** CHR group 0 whole (8 KB: sprites $0000, BG $1000) with MM2's own PPUCTRL $10, so no tile is remapped;
  the ROM nametable + attributes (bank $0B $AE00) as is; the normal colours $8499. MM6's graphics come back through
  the host (`mm6_sellook.c`) when another page is drawn.
- **Title:** "MEGA MAN 2" (row 2, centred on col 16) in MM2's select letters ($01-$1A); the "2" is CHR group 3's
  BG tile $A2 (the weapon-get / password font, same colour-1-on-colour-2 style), copied into BG tile $C0 (unused
  here). The stripe tile at cols 8 and 23 is cleared to $20 so the remix's page arrows (x 64 / 184, white, sprite
  palette 3 = $30, unused by MM2's screen; sprite tiles $FE / $FF) sit on plain blue.
- **Grid:** `k_mm2_stage` = MM2's own (stage_select_index_table $865F gives the same stage per cell). Remix cell ->
  MM2 position {1,2,3,8,0,4,7,6,5}; cursor = template $860D at bases $861D (Y) / $8626 (X); shown while
  `t & 8` is clear (the host's frame count, not MM2's free-running one).
- **Overlays:** $8541 + offset / size per stage, in MM2's stage-id order, then the cursor (47 + 4 + 2 arrows = 53).
- **Beaten:** the 4x4 interior tile $00, no overlay. **Centre:** the W emblem always (locked / open / cleared all
  look the same in MM2); the Proto Man / shop icon is painted at (112, 96) over it.
- **Choosing a boss:** MM2 sound $3A (played from `choose` at t 0, so the centre can stay silent), 48 frames of
  the flash set $84B9 while `(47 - t) & 4`, overlays and the cursor frozen in their phase; then MM6's fade.
  **Choosing the centre (castle open):** as MM2, no flash and no sound; MM6's fade, then the remix's Wily 2 map.
- **Moves:** sound $2F through `mm6_music_mm2`.

Differences from the real screen: the left 8 px are black (MM6's PPUMASK clips them; MM2 shows them), the page
arrows and the two cleared stripe tiles beside the title, MM6's fade-out after the flash (MM2 cuts), beaten bosses can be
chosen (the remix's rule), and MM6 fades in where MM2 appears at once.
