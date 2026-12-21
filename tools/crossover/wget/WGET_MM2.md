# Mega Man 2: the weapon-get screen ("GET EQUIPPED WITH ...") (research for the NES Remix)

Research only (2026-12-20). Goal: show any newly won weapon (MM1-MM6, MM9) on MM2's weapon-get screen when the
random pick lands on MM2.

Sources: disassembly `/home/david/code/mega-mega-man/mm2` (bank $0D `bank0D_menus.asm`, fixed bank $0F, bank $09,
bank $0C), the user's ROM `Mega Man 2 (USA).nes`, and headless runs of the native recomp
`MegaMan2NESRecomp/build-linux-prod/MegaMan2Recomp` (`--interp-only`, screenshots every frame, `--mem-out`, `--wav-out`).
**Verified** = seen in a ROM read or a recomp run. **Inferred** = read from the disassembly only.
Addresses come from a `ca65 -g` / `ld65 -Ln` link of the disassembly (PRG byte-identical to the user's ROM; only
header byte 6 differs). ROM file offset = `0x10 + bank*0x4000 + (addr - $8000)`. For bank $0D that is
`0x34010 + (addr - $8000)`. For the fixed bank $0F at $C000 it is `0x3C010 + (addr - $C000)`.

**How the screen was reached (scratch `/home/david/mm9-select-test/wget/mm2/`).**
1. Run the stock route (`route.txt` up to frame 2490) into Heat Man's stage.
2. At frame 2500, with the main thread parked in `wait_for_vblank`, use cheat POKEs from the input file:
   - `$01FE/$01FF = $0E $C2`: the return address becomes `boss_defeated_finish` $C20F.
   - `$B1` (boss_phase) = `$FF`.
   - `$2A` (current_stage) = 0-7.
3. The game then runs its real post-boss path: it records the beaten bit, calls bank $0D `$8012`, then goes to the
   stage select. It runs in stage-time MMC1 mirroring (vertical).

Results: `g0..g7.txt` and `r0..r7/` (every 4th frame), and `p3/` (every frame, Bubble Lead, including the menu and the
password page). A first try from the title screen had horizontal mirroring, so the text overlapped the wall. Ignore
`s1/` and `m1.png`.

**Disassembly label warnings.**
- In bank $0D the banners say "Stage Intro" for what is the weapon-get screen ($BB1A-$BC5E).
- DATA_REFERENCE.md "Boss Get Screen → wily_map_screen_init" is wrong. The screen is `weapon_get_screen_init` $BAE0.
- DATA_REFERENCE.md says `weapon_get_name_blink` blinks the **text**. It does not: it flips **Mega Man's sprite
  colours** (sprite palettes 0 and 2). The text never changes colour.

---------------------------------------------------------------------------------------------------------
## 1. Entry and exit

### Entry (Verified)
- The caller is `boss_defeated_finish` (0F:C20F, ROM 0x3C21F), after the boss's death animation (`boss_phase` = $FF).
- Stages 0-7 only (Heat, Air, Wood, Bubble, Quick, Flash, Metal, Crash). Wily stages never show it.
- Before the call it does three things:
  - PPUCTRL `$10` (NMI off; BG pattern table at $1000, sprites at $0000, 8x8) and PPUMASK `$06` (rendering off).
  - Stack reset.
  - `beaten_bosses |= boss_beaten_mask_lo[stage]` ($C279) and `beaten_bosses_hi |= boss_beaten_mask_hi[stage]` ($C281).
- It then calls bank $0D `JSR $8012` → `JMP weapon_get_screen_init` ($BAE0, ROM 0x37AF0).

### Exit (Verified)
- Only through the menu: START with the cursor on STAGE SELECT → `weapon_get_exit` $BC5E →
  `disable_nmi_and_rendering` → RTS.
- There is no fade-out and no timeout. The screen stays until the player picks STAGE SELECT.
- The caller then runs `banked_0E_init_stage` (the stage select). After the 8th boss it goes to the Wily path.

---------------------------------------------------------------------------------------------------------
## 2. Phases and timing

All "8-frame" waits are `weapon_get_wait_frame` $BD34: wait for vblank until `frame_counter & 7 == 0`. The typing is
therefore locked to a global 8-frame grid. Frame numbers are from the Bubble Lead run (`p3/`, every frame).

| # | phase | code | frames (Bubble run) | status |
|---|---|---|---|---|
| 0 | build with rendering off: CHR groups 3 + 6, two screens of layout, music $17 queued, palette, OAM cleared | $BAE0-$BB19 | 2501-2511 (11 frames black) | Verified |
| 1 | sprite palettes set to $0F, Mega Man drawn (sprite block 6) | $BB1A `weapon_get_clear_pal` | - | Verified |
| 2 | fade-in of sprite colours $3F10-$3F1B only (the BG is already at full colour): 5 steps, one each time `frame_counter & 7 == 0`, each +$10 towards `password_target_palette`+$30.. | $BB2C `weapon_get_fade_loop` | 2512-~2550 | Verified (Mega Man brightens at 2518 / 2526 / 2534) |
| 3 | marker `-X-`: '-' ($94), the weapon letter, '-', one per 8 frames | $BB45 `weapon_get_draw_name` | 2558, 2566, 2574 | Verified |
| 4 | record $08 "  GET EQUIPPED", 14 cells, 8 frames each (spaces too) | `weapon_get_text_upload` $BD3E | 2582-2686 | Verified |
| 5 | record $09 "  WITH        " | same | 2694-2798 | Verified |
| 6 | record = stage (the name) | same | 2806-2910 | Verified |
| 6b | Quick Man only (`cmp #$04`): record $13 "  -BOOMERANG  " on the next line | $BB7F | +112 frames | Verified (picture) |
| 7 | colour flip: `general_counter` = $9C (156) frames. Even counter = default colours (index 0: $2C / $11), odd = the weapon's colours. **Changes every frame.** It ends on odd (counter 1), so Mega Man **stays in the weapon's colours**. | $BB84 `weapon_get_name_blink` | 2911-3066 | Verified (frame-by-frame alternation 2912-3066; afterwards weapon colours) |
| 8 | Item stages only (mask_hi != 0: Heat → Item-1, Air → Item-2, Flash → Item-3): the Dr. Light sequence, section 7 | $BC62 `weapon_get_init` | ~+1550 frames | Verified (pictures) |
| 9 | menu text records 8/9 into the lower box, one frame each | $BBB9 | 3067-3068 | Verified |
| 10 | menu loop (no time limit) | $BBC9 `weapon_get_menu_init` | from 3069 | Verified |

- **Totals:** from entry to the end of the flip, about **566 frames (9.4 s)** for a one-line name. A two-line name adds
  112 frames. Each 14-cell text record costs exactly **112 frames** whatever its content (the routine always writes 14
  cells, `general_counter` = $0E).
- **Menu (Verified):**
  - Lines: "PASSWORD" at $26CA (screen-1 row 22, column 10) and "STAGE SELECT" at $270A (row 24, column 10), from
    `password_ppu_layout_data` $AF39 via `ppu_column_table_index` $AFBD entries 8 / 9.
  - Cursor: sprite tile $22, attribute 3, X $40, Y $B0 / $C0 (`weapon_get_cursor_oam` $BF70, `_y` $BF6E). It blinks
    8 frames on, 8 off. Sprite palette 3 colour 2 is set to $30 for it.
  - UP / DOWN / SELECT toggle the cursor, with sound $2F. START on PASSWORD fades out and scrolls right to the
    password page (screen 0: grid, dots, "PRESS A-BUTTON"), then comes back to the menu. START on STAGE SELECT exits.

---------------------------------------------------------------------------------------------------------
## 3. Backdrop: nametable, CHR, palette

### Layout (Verified by rebuilding both nametables from the ROM: 0 differing tiles except the typed text cells)
- The data is MM2's stage format with `current_stage` forced to 5, i.e. **bank $05** (Flash Man / Wily 6):
  - 64 bytes, column-major, of 32x32 metatile ids.
  - Each id m gives four 16x16 ids at `$8000 + 4m` (TL, BL, TR, BR). A 16x16 id t gives tiles 4t, 4t+1 (below),
    4t+2 (right), 4t+3.
  - Attribute byte at `$8400 + m`.
  - This is exactly `draw_mm2()` in `src/mm6_post.c`, which uses layout $8E40 of the same bank.
- `$8F40` (ROM 0x14F50) = **the weapon-get screen**, in nametable $2400. `nametable_select` = 1, scroll 0, so this is
  the screen shown. It holds:
  - the blue tile wall;
  - the upper black window, with pink frame at columns 4-5 / 26-27 and rows 4-5 / 16-17, interior columns 6-25 by
    rows 6-15, attribute palette 1;
  - the lower menu box, interior rows 22-25.
- `$8F80` (ROM 0x14F90, identical to $8E80) = the password page (grid window), in nametable $2000. It is only seen if
  PASSWORD is chosen.

### CHR (CHR-RAM, filled by `chr_ram_bank_load` 0F:C644; Verified against the `--mem-out` CHR dump)
Group 3, then group 6. Group 6 rewrites $0000-$0FFF.

| PPU | source (bank:addr, ROM offset) | content |
|---|---|---|
| $1000-$13FF | 08:$8000 (0x20010) | BG tiles $00-$3F: window, wall and frame tiles |
| $1400-$15FF | 09:$AC00 (0x26C10) | **font tiles $40-$5F** |
| $1600-$19FF | 08:$8400 (0x20410) | tiles $60-$9F: katakana and marks (**'-' = $94**) |
| $1A00-$1FFF | 09:$9F00 (0x25F10) | tiles $A0-$FF: **digits $A0-$A9**, password grid and dots |
| $0000-$07FF | 00:$9800 (0x01810) | sprites: common (cursor $22 etc.) |
| $0800-$08FF | 06:$B200 (0x1B210) | sprite tiles $80-$8F (**big Mega Man**) |
| $0900-$0BFF | 07:$9D00, 07:$9F00, 07:$AE00 (0x1DD10, 0x1DF10, 0x1EE10) | sprite tiles $90-$BF (big Mega Man) |
| $0C00-$0DFF | 02:$9600, 02:$9400 (0x09610, 0x09410) | sprite tiles $C0-$DF (Dr. Light, item path) |
| $0E00-$0FFF | 09:$AC00 (0x26C10) | sprite font |

### Palette (Verified)
- `init_scroll_and_palette` ($A9B2) copies `init_scroll_palette_data` $AEF7: 2 bytes, then 32 bytes =
  **`password_target_palette` $AEF9 (ROM 0x36F09)**. This is the same table the post-stage MM2 look already uses
  (`A2_PAL`).
  - BG: `0F 35 21 11 | 0F 30 3C 21 | 0F 27 17 07 | 0F 30 11 0C`
    - palette 0 = wall and frame;
    - palette 1 = window interior and text (text colour 1 = $30 white);
    - palette 3 = menu box.
  - Sprites: set to $0F, then faded to the table's sprite half:
    - pal 0 `20 2C 11` (body; colour 1 $20 = whites);
    - pal 1 `20 26 36` (face);
    - pal 2 `00 2C 11` (shadow and feet);
    - pal 3 black (later the cursor).

---------------------------------------------------------------------------------------------------------
## 4. Mega Man's sprite and his colour change

- **Drawing (Verified).** `ending_player_render` (0F:D624) with `ent_type` = 6 → bank $09 `ending_draw_sprites` $860C.
  It copies a pre-built OAM block to $0200.
  - Block 6 = **bank 9 $89EE (ROM 0x249FE)**: count 35, then 35 raw OAM entries (Y, tile, attr, X).
  - Tiles $80-$BF; attributes 0 (body), 1 (face), 2 (feet and shadow).
  - X $37-$57, Y $34-$73. A standing, double-size (32x64) Mega Man, facing right, in the left part of the window.
  - He does not move. There is no jump, no flash-in and no weapon demo.
- **Colours (Verified).** Each flip frame writes two colours to `palette_sprite+2/+3` ($3F12/$3F13) **and**
  `+$0A/+$0B` ($3F1A/$3F1B):
  - from `weapon_get_pal_lo/hi` $BF5A (ROM 0x37F6A), pairs at index 2·(stage+1);
  - pair 0 = default `2C 11`.

  | idx | weapon | colours | | idx | weapon | colours |
  |---|---|---|---|---|---|---|
  | 0 | default | 2C 11 | | 5 | Quick Boomerang | 34 25 |
  | 1 | Atomic Fire | 28 15 | | 6 | Time Stopper | 34 14 |
  | 2 | Air Shooter | 20 11 | | 7 | Metal Blade | 37 18 |
  | 3 | Leaf Shield | 20 19 | | 8 | Crash Bomber | 20 26 |
  | 4 | Bubble Lead | 20 00 | | 9 | Items (item path) | 20 16 |

  Colour 1 of sprite palette 0 ($20) and the face palette are never changed. The colours stay after the flip and
  through the menu.

---------------------------------------------------------------------------------------------------------
## 5. Text, font and layout

### Text table (Verified, ROM read)
- `weapon_name_data` $BE12 (ROM 0x37E22): 8 marker letters `H A W B Q F M C` (by stage).
- Then 16-byte records at **$BE1A (ROM 0x37E2A)**. Each record is the PPU address (hi, lo), then **14 tile bytes**.
- `weapon_get_text_upload` $BD3E takes record n at `$BE1A + 16n`; the carry from n·16 selects the next page.
- If the source index low byte is $F7 (only possible in record $0F, the 6th cell), it writes `ent_flags` (the item
  digit) instead.

  | rec | PPU | text |
  |---|---|---|
  | 00-07 | $258B | `  ATOMIC FIRE `, `  AIR SHOOTER `, `  LEAF SHIELD `, `  BUBBLE-LEAD `, `  QUICK       `, `  TIME-STOPPER`, `  METAL-BLADE `, `  CRASH BOMBER` |
  | 08 | $250B | `  GET EQUIPPED` |
  | 09 | $254B | `  WITH        ` |
  | 0A / 0B | $252B / $256B | ` MESSAGE FROM ` / ` DR.LIGHT.    ` |
  | 0C / 0D / 0E | $252B / $256B / $25AB | `COMPLETED!    ` / `GET YOUR      ` / `WEAPONS READY!` |
  | 0F | $24EB | `ITEM-` + digit (via $F7) |
  | 10-12 | $258B | `  ITEM-1      `, `  ITEM-2`, `  ITEM-3` |
  | 13 | $25CB | `  -BOOMERANG  ` (Quick's second line) |

### Screen positions (nametable $2400; Verified in the nametable dump)
- Row 6, columns 13-15: marker `-X-`.
- Row 8, from column 11: GET EQUIPPED.
- Row 10: WITH.
- Row 12: the name.
- Row 14: an optional second line.

Every record begins at column 11 with two spaces, so visible text starts at **column 13**. The window interior is
columns 6-25. Mega Man's sprites end at x = $58 (88), i.e. column 11.

### Font (Verified, CHR dump; BG pattern table $1000)
- `$40` = space.
- **`$41-$5A` = A-Z** (the tile number is ASCII).
- Punctuation:
  - `$5C` '.'
  - `$5D` ','
  - `$5E` apostrophe
  - `$5F` '!'
  - `$5B` a small "r." ligature
  - `$94` '-' (a long bar, katakana prolonged-sound mark)
- **Digits `$A0-$A9` (0-9)** are drawn as **colour 1 on a colour-2 box**. With palette 1 as loaded, that is white on a
  $3C cyan box. The item path first sets BG palette 1 colours 2/3 (`palette_ram+6/+7`) to $0F, so "ITEM-2" shows
  plain white on black (verified picture).
- No other punctuation: no '/', '&', '?', ':' or lowercase. The rest of $60-$9F is katakana.
- Glyphs are 7 px wide in colour 1. Text palette = BG palette 1.

### Longest name
- The ROM's longest are 12 letters: `TIME-STOPPER`, `CRASH BOMBER` (columns 13-24).
- One line from column 13 fits **13 letters** (column 25 is the last interior column). Starting at column 12 gives 14
  without touching Mega Man (column 11 touches his right edge).
- Two lines (rows 12 and 14) are proven by Quick Man.

---------------------------------------------------------------------------------------------------------
## 6. Sound

- **Music $17 "Weapon Get"** (bank $0C `music_weapon_get` $BAED, ROM 0x33AFD, 51 bytes) is queued at $BB0A (`LDA #$17`) with
  rendering still off.
  - Verified: the audio departs from a control run from the entry frame.
  - Its level pattern repeats every ~80 frames unchanged through the typing, the flip, the menu and the password page.
    It is a short **loop that never ends** by itself; the next screen replaces it.
- **No sound effects** during typing, the marker or the flip (Inferred: the only other `sound_queue_push` is $2F,
  the cursor move, in the menu. The recorded audio shows only the loop's period).
- The item path pushes nothing either (Inferred).

---------------------------------------------------------------------------------------------------------
## 7. Item screens (Heat, Air, Flash; probably out of scope)

`weapon_get_init` $BC62 runs after the flip when `boss_beaten_mask_hi[stage]` ($C281: `01 02 00 00 00 04 00 00`)
is non-zero.

1. BG palette 1 colours 2/3 are set to $0F. Sprite palette 3 is set to `20 10 36` ($BF74). OAM and the text are
   cleared.
2. **Backdrop flash**: 125 frames. $3F10 (= the universal backdrop) alternates $0F / $15 every 8 frames, so the whole
   window and wall background blinks black / red (verified).
3. **Dr. Light**: sprite block 7 (bank 9 $8A7B, 19 sprites, palette 3). "MESSAGE FROM / DR.LIGHT." is typed, then a
   125-frame hold, then a clear.
4. "ITEM-n / COMPLETED! / GET YOUR / WEAPONS READY!" is typed (n = $A1-$A3), then a 125-frame hold and a clear.
5. Mega Man again, with marker `-n-`, then "GET EQUIPPED / WITH / ITEM-n".
6. A 125-frame flip between the item colours `20 16` (odd frames) and the stage weapon's colours. It ends in the item
   colours.
7. The menu, as for any other stage.

Item 1 / 2 / 3 verified to "ITEM-n COMPLETED! GET YOUR" in the pictures; the rest is Inferred.

---------------------------------------------------------------------------------------------------------
## 8. Showing a foreign weapon on this screen

The screen is simple, static and data-driven, so a C re-implementation in the `mm6_post.c` / `mm6_title2.c` style
fits well. Reading the player's MM2 ROM:

1. **Backdrop.**
   - Draw layout **bank $05 $8F40** with `draw_mm2()`'s algorithm into the nametable MM6 shows.
   - Load CHR group 3, then group 6 (`mm2_chr_group(3)`, `mm2_chr_group(6)`). Group 6 overwrites the sprite half, so
     MM6's sprite CHR must be restored afterwards (or reloaded by MM6's next screen).
   - Palette: the 32 bytes at $0D:$AEF9, with the sprite half faded in from black (5 steps, 8 frames apart).
   - PPUCTRL: BG $1000, sprites $0000.
   - Leave the menu box empty, or erase it: it is part of the layout. Leave out the menu text and the cursor.
2. **Mega Man.**
   - Copy the 35 OAM entries of bank 9 $89EE as they are; that is 35 sprites, at most 4 on a line.
   - **Colours from the weapon:** `k_wpn[k-1].pal[1]` (light) and `.pal[2]` (dark) go to $3F12 / $3F13 **and**
     $3F1A / $3F1B. Use the ROM colours for MM5 (`pal_off`), and MM6's sets $B0-$B7 for MM6's own weapons (e.g.
     Yamato `20 24`).
   - Flip them each frame with `2C 11` for 156 frames, ending on the weapon's colours.
   - The crossover's MM2 entries already match the ROM table (`30` vs `20` is the same white).
3. **Text.**
   - Marker: '-', letter, '-' at row 6, columns 13-15. The letter is any A-Z: use the weapon's initial or its menu
     letter. A digit works too, if BG palette 1 colours 2/3 are $0F.
   - "GET EQUIPPED" at row 8 and "WITH" at row 10, both from column 13.
   - Name at row 12, and row 14 if needed. **At most 13 characters per line** at column 13 (14 at column 12).
   - Type at one cell per 8 frames, on the `frame & 7 == 0` grid. MM2 also spends 8 frames on each blank cell up to
     14 per line; copying that keeps its rhythm.
   - Map the characters: A-Z → ASCII, space $40, '.' $5C, ',' $5D, apostrophe $5E, '!' $5F, '-' $94, digit d → $A0+d.
     For digits, set $3F06 / $3F07 = $0F (as the item path does), or they show in a cyan box.
4. **Music:** MM2 $17, a loop. The crossover must end it itself (stop or fade) when it leaves.
5. **Length:** about 566 frames with one name line (11 build + ~40 fade + 24 marker + 3×112 text + 156 flip). That is
   one record more for a second line. Then an exit the crossover must supply: MM2 has none. MM2 simply goes to black
   (rendering off) when the player picks STAGE SELECT. A short hold, then a fade or a cut, is the natural choice.

### What does not carry over or needs care
- **Names.** The crossover only has 8-character menu names (`k_wpn.name`, e.g. "M.MISSIL"). This screen wants full
  names (MM2's own read "AIR SHOOTER"), so a full-name table is needed:
  - names over 13 characters split over two lines, Quick-style (e.g. "MAGNET / MISSILE", "BLACK HOLE / BOMB");
  - MM2's own eight names can be read from records 0-7 and $13;
  - characters outside the font (lowercase, '/', '&', '?', ':') must be avoided or replaced.
- **No weapon demo.** MM2 shows none. If MM6's screen is replaced, its grant (3B:BE34) must still happen. It may be
  simplest to keep MM6's screen running unseen underneath, as the post-stage screen does.
- **Items 1-3**: the Dr. Light sequence is MM2-only, about 1550 frames, and needs the MM2 "Item-n" semantics. Leave it
  out. For a crossover item (ITEM 1-3, Rush parts), show the plain screen with the item's name.
- **The colour flip** changes every frame (a 30 Hz strobe). This is faithful, but it is the only flicker on the screen.
- **Palette slot clash.** MM2 also recolours sprite palette 2 (the feet and shadow). If MM6's OAM shares those palettes
  while the screen runs, they change too.

### Open questions
- Should the remix keep MM2's 8-frames-per-blank pacing, or skip blanks to shorten the ~9.4 s screen?
- Is the marker letter the weapon's initial, or a fixed per-game letter? MM2's letters equal the pause-menu letters.
- How should the exit look (hold length, fade or cut) when there is no menu?
