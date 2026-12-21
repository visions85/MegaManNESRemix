# MM3's stage select, as a look for the remix's MM3 page

Sources: `mm3/src/bank18_stage_select.asm` (bank $18; its labels and comments are partly wrong, see
"Label corrections" at the end), `mm3/src/bank03_stage_hard.asm`, `mm3/src/fixed/irq.asm`, the USA ROM
(`Mega Man 3 (USA).nes`), and headless runs of `Megaman3NESRecomp/build/MegaMan3Recomp` (screenshots and
RAM / CIRAM / OAM / palette dumps). Section 10 lists the reference files.

Addresses: `18:9C75` = bank $18 (8 KB), CPU address. Bank $18's select code and tables run with the bank at
$8000-$9FFF; the bank-$03 tables are at $A000-$BFFF. PRG file offset = $10 + bank * $2000 + (addr & $1FFF), so
bank $18 starts at $30010, bank $13 at $26010 and bank $03 at $6010.
CHR ROM file offset = $40010 + n * $400 for 1 KB bank n. On this screen $E8/$E9 are 2 KB BG banks, at
PPU $0000 / $0800, using n and n+1. $EA-$ED are 1 KB sprite banks at $1000/$1400/$1800/$1C00.
PPUCTRL: BG at $0000, sprites at $1000, 8x8. PPUMASK: the left 8 px are clipped, as in
mm6_post.c's MM3 page (S.mask $18).

Verified: a Python render from the dumped nametable, CHR banks, OAM and palette matches the frame-6140
screenshot. The only differences are the emulator's RGB table and the cursor's blink phase.

## 1. Layout

### The screen (nametable as dumped at rest, NT $2000; rows / columns in tiles)

```
row 0      all $25 (blue)
rows 1-2   wallpaper; row 2 cols 10-21 "PUSH    START" (12 tiles from $204A: 19 1E 1C 11 25 25 25 1C 1D 0A 1B 1D)
rows 3-8   frames, cols 2-9 / 12-19 / 22-29: top row 45 46 47 48 48 49 4A 4B, sides $50/$60/$60/$70 (col 3)
           and $51/$61/$61/$71 (col 8), bottom row 55 56 57 58 58 59 5A 5B.
           The frame is cols 3-8; the corner bolts reach into cols 2 and 9 on its top and bottom rows.
rows 4-7   portrait interiors 4x4 at cols 4-7 / 14-17 / 24-27
rows 9-10  names: line 1 at col 3/13/23 (6 tiles, padded with $25), "MAN" at cols 6-8 / 16-18 / 26-28
rows 11-16 middle frames, interiors rows 12-15
rows 17-18 names (the centre column has none)
rows 19-24 bottom frames, interiors rows 20-23
rows 25-26 names; rows 27-29 wallpaper
```

These are the same cells as MM6's select: interiors at rows 4/12/20, cols 4/14/24; names on rows 9-10 /
17-18 / 25-26, with "MAN" ending at col 8/18/28. Only MM3's frame is 2 tiles wider, because of its corner
bolts. So the remix's cell geometry (`row = 4 + cell/3*8, col = 4 + cell%3*10`) carries over unchanged.

Portrait BG tile ids, as layout 1 places them (16 tiles each, +$10 per row):

| cell | boss | NT top-left | tiles | attribute | BG pal |
|---|---|---|---|---|---|
| 0 | Spark | $2084 | $CC-$CF | $23C9 = $AA | 2 |
| 1 | Snake | $208E | $C0-$C3 | $23CB = $44, $23CC = $11 (halves) | 1 |
| 2 | Needle | $2098 | $88-$8B | $23CE = $00 | 0 |
| 3 | Hard | $2184 | $8C-$8F | $23D9 = $00 | 0 |
| 4 | Mega Man | $218E | $4C-$4F, $5C-$5F, $6C-$6F, $7C $24 $24 $7F | $23DB/$23DC = $00 | 0 |
| 5 | Top | $2198 | $C8-$CB | $23DE = $AA | 2 |
| 6 | Gemini | $2284 | $80-$83 | $23E9 = $FF | 3 |
| 7 | Magnet | $228E | $C4-$C7 | $23EB = $88, $23EC = $22 | 2 |
| 8 | Shadow | $2298 | $84-$87 | $23EE = $00 | 0 |

All other attribute bytes are $00 (palette 0).

Font (BG, CHR $7C/$7D): digits '0'-'9' = $00-$09, 'A'-'Z' = $0A-$23, $24 = solid black, $25 = blue
(the space and the plain background), $26 = '.'. There is no '-'; mm6_wget3.c draws one into tile $3F.
Wallpaper: a 5-column / 4-row repeat of tiles $62-$65, $72-$75, $52/$53 and $25. It is a large faint
"MEGA MAN" with a "III" under it, in colour 2 ($21) on colour 3 ($11).
mm6_post.c's `wall[4][5]` is this pattern.

### Where the picture comes from

The whole nametable comes from bank $13 "layouts", the format mm6_post.c / mm6_title13.c already decode.
Layout id n holds 64 metatile ids at `13:AF00 + n*64`, one per 32x32 block, in row-major order (block
c → NT $2000 + (c>>3)*$80 + (c&7)*4; the last row is half height). A metatile is 4 sub-tiles at
`13:B700 + id*4`. Each sub-tile gives a 2x2 of tiles from `13:BB00/BC00/BD00/BE00 + sub`, and its palette
from `13:BF00 + sub`. Routines: `metatile_screen_ptr_by_id` (fixed $E8B4) and `fill_nametable_progressive`
(fixed $EF8C, 4 tile rows a call, one call a frame, $70 = progress). mm6_scene3.c models them as
m3_metatile_ptr / m3_fill_nt.

- **Layout 1** = the grid as shown: frames, wallpaper, the portrait tile ids above and their attributes.
  It has no text.
- **Layout 4** = the same grid with all interiors $24 (black) and no text. It is used during the entry wipe.
- Layout 0 = the title, layout 2 = the password / "return from stage" screen, layout 3 = the boss-intro band.

Text comes from PPU lists in bank $03. Pointer `lo 03:A56D+X`, `hi 03:A580+X`. Each record is
`[hi][lo][count-1][tiles]`, ending with a byte that has bit 7 set. The loader is 18:939E,
`write_ppu_data_from_table`: hi |= $10 (the nametable select).

- **03:#3 ($A36A)**: "PUSH START" ($204A), and the top-row names (Spark $2123, Snake $212D,
  Needle $2137) with their "MAN" lines ($2143 / $214D / $2157).
- **03:#4 ($A3B0)**: the middle and bottom rows. HARD $2223, TOP $2237, the "MAN" lines $2243 / $2257;
  GEMINI $2323, MAGNET $232D, SHADOW $2337, the "MAN" lines $2343 / $234D / $2357.
- **03:#E ($A4BA)**: "BREAK " $222D and "   MAN" $224D. Under the centre, for the Break Man tier.

### CHR

At rest: `$E8-$ED = 7C 7E 38 39 36 34` (RAM dump).

| PPU | 1 KB banks | file offset | contents |
|---|---|---|---|
| BG $0000-$07FF (tiles $00-$7F) | $7C, $7D | $5F010 | font, frames, wallpaper, Mega Man's face $4C-$7F |
| BG $0800-$0FFF (tiles $80-$FF) | $7E, $7F | $5F810 | the 8 boss faces |
| SPR $1000-$13FF | $38 | $4E010 | (not used here) |
| SPR $1400-$17FF | $39 | $4E410 | tile $6F (one of Mega Man's eye-row sprites) |
| SPR $1800-$1BFF | $36 | $4D810 | eye tiles $80/$81 (looking down); $82-$8A Break Man's sprites |
| SPR $1C00-$1FFF | $34 | $4D010 | the overlays $C0-$FF: boss details, eyes $E6-$FF, bolts $E4/$E5 |

Banks for the other states:
- $E9 = **$76** ($5D810) while the grid wipes in, and from the moment a stage is chosen. Its tiles $80-$FF
  give no faces; the interiors are $24 anyway.
- $E9 = **$74** ($5D010) in the Doc Robot and Break Man tiers. The Doc face is at $C8-$CB / $D8-$DB /
  $E8-$EB / $F8-$FB, and Break Man's face at $CC-$CF / $DC-$DF / $EC-$EF / $FC-$FF.

What loads the banks:
- `stage_select_init` (18:90D0) sets $EC=$36, $ED=$34. $E8=$7C, $E9=$76, $EA/$EB=$38/$39 are left over
  from the title (table 18:9BF7 `7C 76 38 39 36 25`).
- After the wipe, `scroll_transition_start` sets `$E9 = $7E` (update_CHR_banks), right after it
  fills the offscreen nametable.
- The Doc tier sets $E9 = $74 (18:9581 path / 18:99FA).

### Palettes (no cycling)

BG `18:9C33` (fresh start): `0F 20 21 11 | 0F 20 37 29 | 0F 20 26 16 | 0F 20 10 21`.
SPR `18:9C23`: `0F 30 15 11 | 0F 37 21 10 | 0F 37 26 15 | 0F 37 26 0F`.

- BG0 is the frames, wallpaper, text and Mega Man's helmet. BG1-3 are the faces.
- SP0 is the cursor bolts. SP1 and SP2 are the boss overlay details. SP3 is Mega Man's skin and eyes.
- **BG0 is byte-for-byte MM6's BG0 (set $25), and every MM3 BG palette has colour 1 = $20, as MM6's do.**
  So MM3's four BG palettes can be loaded as they are.

Other sets:
- Doc / Break Man tiers: BG `18:9D36` = `0F 20 21 11 | 0F 37 17 15 | 0F 20 15 05 | 0F 20 10 21`.
- Break Man tier: SPR `18:9E1A` = `0F 30 15 11 | 0F 0F 27 17 | 0F 10 27 17 | 0F 37 3C 0F`.
- BG `18:9C53` = the boss-intro band, loaded on choosing.

Palette animation: none. The only animated colour is the cursor bolts' tile swap (section 3). Over 100+
frames at rest the palette did not change.

## 2. Boss order

MM3's own grid (cursor index = row*3 + col; table `18:9CE1`, values = MM3 stage numbers):

```
Spark ($06)   Snake ($05)   Needle ($00)
Hard ($03)    Mega Man      Top ($04)
Gemini ($02)  Magnet ($01)  Shadow ($07)
```

This is exactly the remix's `k_mm3_stage = {14, 13, 8, 11, -1, 12, 10, 9, 15}` (spark, snake, needle, hard,
-, top, gemini, magnet, shadow). No remapping is needed: MM6's $04/$05 index MM3's tables directly as
`$05*3 + $04`.

Beaten bits (`$61` bosses_beaten, table `18:9DED` per cell):
`40 20 01 08 00 10 04 02 80`, which is Needle bit 0, Magnet 1, Gemini 2, Hard 3, Top 4, Snake 5, Spark 6,
Shadow 7.

## 3. The cursor

- **Graphic:** 4 sprites, one on each corner bolt of the selected frame, in OAM $BC/$C0/$C4/$C8
  (sprites 47-50). The attribute is never written, so it is $00 (SP0, no flip).
- **Position:** Y = `18:9CF3[i]` (18 18 18 58 58 58 98 98 98) + `18:9D05[k]` (00 00 26 26).
  X = `18:9CFC[i]` (17 67 B7 x3) + `18:9D09[k]` (00 2A 00 2A). These are OAM Y values, so the screen Y is +1.
  Example: Snake's bolts are at (103,25), (145,25), (103,63), (145,63).
- **Blink:** tile = $E4 + (($95 >> 3) & 1). $E4 is filled with colour 2 ($15 magenta), $E5 with colour 3
  ($11, the frame bolts' own blue); both have a white ($30) highlight. So the bolts show magenta for
  8 frames, then blend into the frame for 8 (a 16-frame period). $95 counts up once per select frame, and a
  move does not reset it.
- **Moves** (`horizontal_input_check` / `vertical_input_check` in the select loop at 18:9258; d-pad delta
  table `18:9D0D`):
  - The column changes by ±1 and the row by ±3, both in the same frame (diagonals work).
  - Out of range is **ignored (clamped, no wrap)**.
  - Each axis that moved queues **SFX $1B** (MM3 driver). A diagonal queues it twice in the same frame.
- Cursor and eyes are rewritten every frame from the grid index, with no tween.

## 4. The centre picture: Mega Man looking at the cursor

- **BG:** tiles $4C-$4F / $5C-$5F / $6C-$6F / $7C $24 $24 $7F at rows 12-15, cols 14-17, palette 0. This is
  the helmet and outline.
- **Sprites:** 9 SP3 sprites (skin $37, $26, black) in a 3x3 at OAM $98-$B8. They are at screen X 116 / 124 /
  132 and screen Y 104 / 112 / 120; the OAM Y values are 103 / 111 / 119.
  - Row 3 (the mouth) is fixed: $E9 $EA $EB, attribute $03.
  - Rows 1-2 (brow and eyes, 6 sprites) are rewritten every frame from `18:9C75 + i*12`: 6 x (tile, attr)
    pairs, where i = the cursor cell.

```
i=0 up-left:    F0 F1 F2 / F3 F4 F5          i=1 up:    F6 F7 F6h / F8 F9 F8h     i=2 up-right: F2h F1h F0h / F5h F4h F3h
i=3 left:       E6 6F E6h / FA FB FC         i=4 ahead: E6 6F E6h / E7 E8 E7h     i=5 right:    E6 6F E6h / FCh FBh FAh
i=6 down-left:  E6 6F E6h / FD FE FF         i=7 down:  E6 6F E6h / 80 81 80h     i=8 down-right: E6 6F E6h / FFh FEh FDh
```

  ("h" = attribute $43, H-flipped. All others are $03.) Every cell has its own gaze (screenshots
  `m_eyes.png`). There is no animation between gazes: the eyes switch the frame the cursor moves.

## 5. Beaten bosses (and later tiers)

- **Robot Master beaten:**
  - The 4x4 interior is filled with $24 (black). This is `draw_defeated_portraits` 18:995C, using the face
    PPU addresses `18:9DC9` (hi) / `18:9DD2` (lo).
  - That cell's overlay sprites are hidden (Y=$F8). They are at OAM start `18:9DDB[i]` with count-1
    `18:9DE4[i]` (load_stage_select_oam 18:99FA).
  - The name stays. The cell refuses A/Start silently, with no sound.
- **Overlay sprite sets** (OAM image `03:A231`, 51 entries copied verbatim to $0200-$02CB, Y/tile/attr/X):

  | cell | OAM | sprites |
  |---|---|---|
  | Shadow | $00 | 4 |
  | Needle | $10 | 2 |
  | Gemini | $18 | 4 |
  | Hard | $28 | 6 |
  | Top | $40 | 5 |
  | Snake | $54 | 4 |
  | Magnet | $64 | 5 |
  | Spark | $78 | 8 |
  | eyes | $98 | 9 |
  | bolts | $BC | 4 |

  They use SP2, except Magnet and part of Spark, which use SP1.
- **All 8 beaten:**
  - MM3 enters the **Doc Robot select** (`doc_robot_select_setup` 18:958A). It builds the normal screen
    with all 8 faces black and waits **240 frames**. Then it sets $61=$3A and $60=$09, $E9=$74, and
    BG palette `18:9D36`.
  - The 4 edge cells (1,3,5,7) get a new frame from `18:9D5E`, with a black interior: one cell every
    25 frames (`write_portrait_frames` 18:970B, Y from 1). The frame tiles are E0-E4 / D5 D6 / E5 E6 /
    F0-F4 F5 F6 from CHR $74.
  - The 4 corners (0,2,6,8) get the Doc Robot face, $C8-$FB, attribute byte $55 at `$23C0 + 18:9DA9[i]`
    ($23C9 $23CE $23E9 $23EE): one cell every 25 frames (`write_portrait_faces` 18:9762).
  - Names stay as the Robot Masters'. The cursor goes to the centre.
  - Selectable corners (`18:9CE1 + $09`): Spark→stage $0A, Needle→$08, Gemini→$09, Shadow→$0B.
  - Reconstruction: `render_doc.png`. This was rendered from the dumped screen plus these writes, **not**
    captured from the game.
- **All Doc Robots beaten** ($60=$12; reconstruction `render_breakman.png`, **uncertain**):
  - The corners get the new frames too, and every face is black.
  - The centre gets Break Man: BG tiles $CC-$FF, attributes $23DB/$23DC = $88/$22 (palette 2), and the
    name 03:#E "BREAK MAN".
  - The eye sprites are replaced by 9 sprites from `18:9DF6` at OAM $DC (tiles $82-$8A), with sprite
    palette `18:9E1A`.
  - A/Start on the centre goes to the Wily gate (`18:9ABC`).

The remix's tiers (`mm6_wily3_tier()`: 0 Robot Masters, 1 Doc, 2 Break Man, 3 castle) map onto these.
MM3 has no own picture for tier 3: keep Break Man's centre, with the remix's caption in MM3's font.
The remix's `fit_doc` already reads the Doc face from CHR $74 and the palette from $9D36.

## 6. Entering and choosing

Fresh entry from the title (`stage_select_init` 18:90D0, then `scroll_transition_start` 18:9155).
Frames are as captured after START on the title at frame 6000.

1. The title fades out.
2. Music $10 is requested immediately. Layout 4 is filled into NT $2400 (4 rows a frame). Rendering goes
   off, NT $2000 is filled with $24 (black), and rendering comes back on: the screen is black.
3. **Wipe, 64 frames at 4 px/frame** (6020→6084). game_mode = $07, IRQ at line $58. The MMC3 IRQ handlers
   `irq_transition_first_split` / `_second_split` (fixed $C297 / $C2D2) make 3 strips:
   - lines 0-87 and 152-239 scroll **left** (the grid enters from the right);
   - lines 88-151 show the other nametable with X **negated** (it enters from the left).
   - At rest (X=0) the splits still fire but show the same picture. `m_enter.png` shows the wipe.
4. Layout 1 is filled into the offscreen NT (~16 frames). Then come `draw_defeated_portraits`, 03:#3,
   a frame, 03:#4. The displayed NT is swapped, $E9 = $7E, palette `9C33`, the OAM image is loaded and the
   cursor goes to the centre. **The faces, names, sprites and cursor all appear on one frame** (~6100). The
   grid itself is never faded: the wipe is the reveal.
5. The Doc tier entry instead uses `fade_palette_in` (4 steps, $30/$20/$10/0 off, 4 frames a step;
   mm6_title13.c models it), then its 240-frame wait and the cell-by-cell reveal (section 5).

The return from a stage goes first through MM3's password/"STAGE SELECT" page (layout 2,
`normal_return_setup` 18:968C). That page is already a remix look (mm6_post.c). Then it goes back into the
same wipe.

**Choosing** (A or Start, `$90`; 18:9300):
- The centre is refused unless $60=$12. Beaten cells are refused. No sound for refusals.
- On a valid cell: OAM is cleared and $E9 = $76, so **the faces and every sprite vanish on the press
  frame**. Then the boss-intro band (layout 3, palette `9C53`) is filled into the other nametable, and
  bank $03 `stage_transition_entry` plays **music $33** (the boss-intro song).
- The same 3-strip wipe then slides the grid away (`m_choose.png`, `c_06426.png`). There is no flash and
  no confirm SFX. The intro after this is already handled elsewhere.

## 7. Music

Select song **$10** (`MUSIC_STAGE_SELECT`; `18:9BFD[0]`; `18:9BFD[1]` = $0E is used on the "return" path).
mm6_music.c's `k_sel_track[3] = 0x10` already plays it on the MM3 page.
Cursor SFX $1B. Choosing gives music $33.

## 8. Existing remix code to build on

- `src/mm6_scene3.c` (Q3) is the MM3 machine model to run the look on. It provides:
  - m3_metatile_ptr / m3_fill_nt (layouts), m3_fade_step, the NMI model and `chr1k()`;
  - the MM3 sound path (`mm6_music_mm3_scene`, for $1B);
  - ext splits through `mm6x4_layer_ext*` (`Mm6x4ExtSplit {line, nt, y, x}`), which can do the wipe's
    two splits: line 88 with nt inverted and x = -X; line 152 with nt and x = X, y = 152.
  - mm6_wget3.c shows how a look is hosted on it (`mm6_scene3_wget_*`: one MM3 frame per MM6 frame,
    backdrop handoff).
- `src/mm6_post.c` `draw_mm3()`: a full layout decode (bank $13, $AF00 / $B700 / $BB00-$BF00), the CHR
  upload per $E8-$ED, the palette target, mask $18. That is the select's draw with layout 1 instead of 2.
  It also has the "present at frame end" model: OAM, palette, scroll and mask shadows written over MM6's,
  then put back.
- `src/mm6_title13.c`: bank $18 / $13 addresses, `fade_palette_in` timing, MM3's font mapping.
- `src/mm6_wget3.c`: the 03:#n PPU-list reader (`A_PPU_LO $A56D / A_PPU_HI $A580`) and MM3's text ids.
- `src/mm6_select.c`:
  - `fit_doc()` (CHR $74 + `9D36`);
  - the tier hooks (`mm6_wily3_cell_stage`, `mm6_wily3_tier`);
  - `draw_page()` / `inject_sprites()` / `title()` / `nt_text()` (MM6 font) / `beaten()`;
  - `centre_on_screen()` and the Proto / shop compositor `mm6_select_paint()`;
  - the existing MM3 page = MM3's faces fitted into MM6's frame (`tools/crossover/portraits/mm3.json`).

Suggested shape: an `mm6_sel3.c`, hosted like wget3, that owns the MM3 page.
- **On a page draw:** upload the whole BG table ($7C-$7F), then sprite tiles $C0-$FF (bank $34),
  $80/$81 (and $82-$8A for Break Man; bank $36) and $6F (bank $39). Write layout 1, 03:#3 and #4, the
  beaten blanks, the tier changes, and MM3's 32 palette bytes into MM6's $0360 buffer, so MM6's fades
  ($48) still work.
- **Each frame (at frame end):** hide MM6's cursor object (slot 0, anim $99) and face sprites. Write the
  MM3 OAM image minus beaten cells, the eyes for `$05*3+$04`, and the bolts with the $95-style 8-frame
  blink (from MM6's frame counter or the look's own).
- **On cursor moves:** MM3 SFX $1B instead of MM6's $32.

## 9. Problems drawing it over MM6's select, and fixes

1. **The whole BG pattern table is replaced** (MM3's font, frames and faces), and so is the whole nametable.
   - Restoring only `s_mm6_tiles` ($0800-$0FFF) on leaving the page is not enough. Reload all 256 BG tiles
     (MM6 gfxset $8A = MM6 file $22010) and MM6's saved nametable / palette.
   - The remix's `nt_text()` / `title()` use MM6's font ids. On this page, write text in MM3's ids
     ($0A + letter, $00 digits, $25 space, $26 '.').
2. **The sprite tile collision is only at the page arrows.**
   - MM3 uses sprite tiles $C0-$FF, $80/$81, $6F (and $82-$8A).
   - MM6's select sprites are $00-$3F (cursor $3F/$07/$08, face $00-$06), $63-$6D (set $79), $97/$98 and
     the remix overlays $A0-$CD. MM3's tiles do not touch MM6's cursor, face or Proto tiles.
   - They do overwrite the **arrows at $CE/$CF**. Put the arrows in free ids on this page, e.g. $A0/$A1.
   - The arrows' palette changes too: MM3's SP2 is 37 26 15. Use SP0 (colour 1 = $30 white, colour 3 =
     $11 as the shadow), or redraw the arrow pattern for it.
   - Re-upload MM6's tiles at $C0-$CF when leaving the page; other pages re-upload their overlays anyway.
3. **8 sprites per line is already reached.** MM3's own OAM peaks at exactly 8 on 8-9 lines for every
   cursor cell (eyes 3 + Hard 3 + Top 2 on the middle row, and the bolts on their lines).
   - Nothing can be added there. MM6's cursor and face sprites must be hidden, not just covered.
   - The arrows (y 16-23) share lines with nothing of MM3's, so they are safe.
   - Any extra marker, such as a beaten-cell sprite, would drop MM3 sprites. Use BG or the compositor.
4. **The Proto Man / shop icon:**
   - `centre_on_screen()` checks MM6's centre ids, and row 15 has $00 $00 there. MM3 has $24 $24 at
     cols 15-16, so it needs an MM3 variant (or "either").
   - The compositor's 32x32 box at (112,96) covers all 9 eye sprites (x 116-139, y 104-127), so painting
     works as is. Hiding the eye sprites while the icon shows would also be clean.
5. **The cursor rules differ.** MM6 wraps vertically, and MM3 clamps. MM6's horizontal wrap is already
   replaced by the page flips (RIGHT at col 2, LEFT at col 0).
   - Keep MM6's logic (the brief).
   - If MM3's feel is wanted, a hook at MM6's input step (3F:F13A) could drop UP on row 0 and DOWN on
     row 2 on this page. That is optional.
   - MM6's move sound $32 must be swapped for MM3's $1B. The remix also pokes $DC=$32 itself in
     mm6_select.c (lines ~968-1111).
6. **PPU split and mirroring, for the entry wipe only.**
   - The steady screen needs one nametable and no split.
   - The wipe needs both nametables (MM3 sets vertical mirroring, `$A000=0` in `reset_stage_state`
     18:9936) and splits at lines 88 and 152. Use the ext splits (as mm6_scene3 does).
   - MM6's own mirroring on its select is **not verified here**. Check $A000 before relying on NT $2400,
     or skip the wipe and cut straight to the finished grid (simplest; the look stays exact at rest).
7. **Choosing:** MM3 blanks the faces and sprites on the press frame. MM6 instead plays $38 and fades.
   - Matching MM3 means $E9-style blanking: restore $24 interiors or MM6's ids, OAM off. Do it on MM6's
     A/Start handling (3F:F16D/F18A) before MM6's fade.
   - Music $33 comes from the existing intro path.
8. **Fixed MM3 detail lost to the remix:**
   - MM3 refuses beaten cells; the remix allows re-fights. Draw the cell black as MM3 does, but keep it
     selectable.
   - MM3 keeps the Robot Master names in the Doc tier, while the remix writes "DOC" over them. That is
     a design choice.
   - The title row: MM3 says "PUSH START". A remix "MEGA MAN 3" title fits in cols 10-21 of row 2, in
     MM3's font, with the wallpaper ($72-$75 / $25) restored around it.

## 10. Reference screenshots

All are under `~/mm9-select-test/sel/ref/mm3/` (standalone port, headless).

Runs:
- `MegaMan3Recomp "<rom>" --input tour.route --frames N --screenshot t.png --shot-every 4 [--mem-frame F --mem-out m.txt]`.
- Route: START at 6000 enters the select from the title. Moves every 50 frames from 6100.
- `select.route` chooses Snake at frame 6400.

Files:
- `select_centre.png` (frame 6100: cursor on the centre, bolts magenta), `select_snake.png` (6140).
- `t_06188/240/288/340/388/440/488.png` = Spark, Hard, Gemini, Magnet, Shadow, Top and Needle selected.
- `m_eyes.png`: the centre face, 4x, for every cursor cell.
- `m_enter.png`, `m_enter2.png`: the entry wipe (frames 6000-6184 every 4). `t_06020/52/92/96.png`.
- `m_choose.png`, `c_06402/426/450.png`: choosing (faces gone on the press frame, then the band wipe).
- `mem_6090.txt` (mid-entry), `mem_6140.txt`, `mem_6188.txt`: RAM, CIRAM (both NTs), OAM, palette.
- `render_6140.png`: a Python render of mem_6140, matching the screenshot.
- `render_doc.png`, `render_breakman.png`: **reconstructions** of the Doc and Break Man tiers. They were
  not captured: reaching them headless needs the 8 bosses beaten or a password.

## Label corrections (bank18_stage_select.asm)

- The "6 cursor selector sprites" at 18:921C-9233 / `$9C75` are **Mega Man's eye sprites**. The cursor
  is only the 4 bolts.
- In `stage_select_init`, `$ED=$34` is a **sprite** bank ($1C00), not a BG bank.
- "Wily skull" (`load_wily_center_face`, `$9DF6`) is drawn in the Break Man tier with the name
  "BREAK MAN" (03:#E). It is most likely Break Man's face. **Uncertain**: it was not captured.
- Mode $07 is the transition split (`irq_transition_*`), not `irq_stagesel_*` ($05/$06). The select runs
  in mode $07 at rest.
- `$9DE4` holds sprite **count - 1** per cell, not the count.
