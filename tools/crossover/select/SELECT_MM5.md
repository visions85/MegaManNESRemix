# MM5's stage select, for the MM5 page of the remix's select

Research only (2026-12-20). How Mega Man 5 draws and runs its stage select, and how to draw that look over
MM6's select on the remix's MM5 page.

**The main finding:** MM5's select has the same geometry as MM6's:
- the same 3x3 grid of 6x6-tile frames;
- portraits at the same rows and columns;
- the names on the same rows;
- the title on row 2;
- no PPU split, no palette cycling, and at most 6 sprites on a line.

So the look can be a straight swap of MM6's whole screen for MM5's:
- the whole nametable and attributes;
- the 4 KB BG table;
- the sprite tiles $80-$FF;
- the 32 colours;
- the OAM.

MM6's logic keeps running underneath. Nothing needs MM5 code at run time: the screen is static apart from a
blinking cursor.

Sources:
- The user's ROM `Mega Man 5 (USA).nes`.
- `da65` listings of PRG bank **$17** and the fixed banks: `/home/david/mm9-select-test/wget/mm5/b17.s`,
  `fix.s`. The lsmmega disassembly leaves bank $17 as `.bin`, but names the screen data:
  `screen/title_password_stage_select_boss_show_scene_mapset.asm` / `_tsa.asm`.
- Headless runs of `MegaMan5NESRecomp/build-r5/MegaMan5Recomp` with `--input`, `--shot-every` and `--mem-out`.

**Verified** means seen in a recomp run or a memory dump. **Read** means taken from the code only.

File offsets:
- PRG bank b, address a → `0x10 + b*0x2000 + (a & 0x1FFF)`. Bank $17 at $8000 → `0x2E010 + (a-$8000)`.
- CHR 1 KB bank k → `0x40010 + k*0x400`.
- `F:` = fixed banks $1E/$1F at $C000.

Button bits in `$14` (new presses): A $80, B $40, Select $20, START $10, Up $08, Down $04, Left $02, Right $01.

---------------------------------------------------------------------------------------------------------
## 1. Layout

### Code flow (bank $17)

| addr (file) | what |
|---|---|
| `L80D2` (0x2E0E2) | title: START on GAME START → `L80E1` |
| **`L80E1`** (0x2E0F1) | **the stage select.** Steps 1-7 below. |
| `L8140` (0x2E150) | the loop (section 3) |
| `L81CD` (0x2E1DD) | a choice (section 6) |
| `L89FC` (0x2EA0C) | set loader: Y = record offset in `$8B74`. CHR R0-R5 → `$EA-$EF`, then 32 colours → `$0620` (fade target) |
| `L8A29` (0x2EA39) | OAM loader: `$8C96+Y` → `$0200`, A bytes |
| `L8A94` (0x2EAA4) | beaten cells blanked (section 5) |
| `L8AF1` (0x2EB01) | all 8 beaten: flash, then Dark Man's face (section 5) |
| `L8B2E` (0x2EB3E) | after a choice: the palette-0 portraits blanked (section 6) |

`L80E1` steps:
1. Fade out (`C3F1`), clear entities, OAM and scroll (`C39D`, `C38F`, `C3B8`: `$99` = 0, so **no IRQ**). Rendering off.
2. `DAFC` with `$26` = $10, `$27` = $0F:
   - **screen 2** → NT $2000 (`$10` = 0): the select;
   - screen 4 → NT $2800 (`$10` = 8): the boss-show bottom rail, prepared for later and never visible on the select.
3. `L89FC` Y = **$26**: the record at **17:$8B9A** (0x2EBAA).
4. `L8A29` Y = $10, A = $E4: **57 sprites** from **17:$8CA6** (0x2ECB6) → OAM $0200-$02E3.
5. `L8A94` (beaten cells), rendering on, fade in (`C3EB`), music **$0D**.
6. `L8AF1` (all-beaten flash; returns at once otherwise).
7. Cursor `$10` (row) = 1, `$11` (column) = 1, `$9D` (blink) = 0, then the loop.

### The screen as it appears (Verified: `--mem-out` at frame 1160, `ref/mm5/m1160.txt`)

Scroll 0, NT $2000 only, mirroring horizontal (inherited from the title; it does not matter: one screen).
PPUCTRL $88 (BG $0000, sprites $1000, 8x8). PPUMASK `$FE` = **$18**, so the left 8 pixels are hidden (a black
stripe on the left edge).

| rows | content |
|---|---|
| 0-1, 27-29 | tile $01 (solid colour 3 = blue $11): the backdrop is a tile, not colour 0 |
| 2 | **"PRESS  START"** at cols 10-21 (ASCII tiles, two $01 blanks between the words) |
| 3-8 / 11-16 / 19-24 | the three frame rows (below) |
| 9-10 / 17-18 / 25-26 | names. Word 1 starts at col 3 / 13 / 23. "MAN" sits at cols 6-8 / 16-18 / 26-28. The centre column is blank. |

**Frames:** 6x6 tiles at cols 3-8 / 13-18 / 23-28.
- Top and bottom edges: `02 03 04 04 02 03` (the bolt pairs are `02 03`).
- Sides, rows 1-4 of the frame: `05`, `06`, `0A`, `05`.
- **Portrait interiors: 4x4 tiles at rows 4 / 12 / 20, cols 4 / 14 / 24**, exactly MM6's cells.
- **Rails** fill rows 4-7 (+8n) outside the frames with tiles `07 / 08 / 09 / 07`: the light-blue striped bars
  behind each row of frames.

**Portrait tiles** (NT $2000; 16 consecutive ids per cell, +$10 per row):

| cell | boss | ids |
|---|---|---|
| 0 | Stone | $C0-$C3 |
| 1 | Gravity | $C4-$C7 |
| 2 | Crystal | $C8-$CB |
| 3 | Charge | $80-$83 |
| 4 | Mega Man | `0C 0D 0E 0F / 1C 1D 1E 1F / 18 19 1A 1B / 28 00 00 2B` |
| 5 | Napalm | $CC-$CF, one tile is $00 in the data |
| 6 | Wave | $84-$87 |
| 7 | Star | $88-$8B |
| 8 | Gyro | $8C-$8F |

**Font (BG):** ASCII.
- `0`-`9` = $30-$39, `A`-`Z` = $41-$5A.
- A space is **$01** (the blue fill). $00 is black.
- I found no `.` glyph, so "DR.WILY" cannot be written (**uncertain**: the $2x/$3A-$3F tiles are art).

**Attributes** (per 32x32 block; each portrait is one aligned 32x32 area):
- Palette 0: frames, rails, text, and the Wave, Napalm and Mega Man portraits.
- Palette 1: Crystal, Gyro.
- Palette 2: Stone, Star.
- Palette 3: Gravity, Charge.
- The middle column's portraits straddle two attribute bytes, as on MM6.

### Where the picture comes from

The pseudo-stage screen decoder `DAFC`: `mm6_scene5.c` `m5_draw_screen`, and `mm6_post.c` `draw_meta` does the
same stateless.
- Screen index: bank **$10** `$A900[2]` = 2 (file 0x20910).
- **Layout:** bank **$0F** `$B600 + 2*64` = **$B680** (file 0x1F690). 64 bytes, 8x8 blocks of 32x32 px. This is
  lsmmega's `title_password_stage_select_boss_show_scene_mapset_02`.
- Blocks → 4 metatiles: bank $0F `$B200 + id*4`. The quadrant order is `F:D78B`.
- Metatiles: 4 tile tables at $AD00/$AE00/$AF00/$B000, plus the attribute at $B100 (bank $0F, file 0x1ED10-0x1F20F).
- The whole 960-byte picture and 64 attribute bytes come out of this, names and "PRESS START" included.
  Nothing is patched afterwards, except beaten cells and Dark Man.

### CHR (CHR ROM, MMC3; record 17:$8B9A: **C8 CA 00 00 08 09**)

| reg | PPU | 1 KB banks | file | used for |
|---|---|---|---|---|
| R0 | $0000-$07FF | $C8, $C9 | 0x72010 | BG $00-$7F: frames, rails, font, Mega Man's and Dark Man's centre tiles |
| R1 | $0800-$0FFF | $CA, $CB | 0x72810 | BG $80-$FF: the 8 portraits |
| R2/R3 | $1000-$17FF | $00, $00 | 0x40010 | sprite $00-$7F: **unused on this screen** |
| R4 | $1800-$1BFF | $08 | 0x42010 | sprite $80-$BF |
| R5 | $1C00-$1FFF | $09 | 0x42410 | sprite $C0-$FF |

Sprite tiles the screen uses:
- $8D: the cursor;
- $91-$97: Mega Man's face;
- $AD-$D8: the portrait overlays;
- $D3, $D4, $D9-$DD: Dark Man.

Free on this screen: $80-$8C, $8E-$90, $98-$AC, $DE-$FF. Sheets: `ref/mm5/chr_bg.png`, `ref/mm5/chr_spr.png`.

### Palettes (record 17:$8B9A + 6 = **17:$8BA0**, file 0x2EBB0; loaded to `$0620`, then faded in)

| | colours | used by |
|---|---|---|
| BG 0 | `0F 20 21 11` | frames, rails, text, Wave, Napalm and Mega Man portraits. **Identical to MM6's BG 0 (set $25).** |
| BG 1 | `0F 20 2A 1A` | green: Crystal, Gyro |
| BG 2 | `0F 20 27 17` | orange/brown: Stone, Star |
| BG 3 | `0F 20 26 16` | red: Gravity, Charge |
| SPR 0 | `0F 0F 36 26` | Mega Man's face |
| SPR 1 | `0F 0F 20 36` | the cursor (black, white, pale pink) |
| SPR 2 | `0F 26 2C 11` | overlays |
| SPR 3 | `0F 27 36 26` | overlays (skin) |

- The backdrop is $0F.
- **No palette cycling or animation in the loop.** The loop only reads the pad, places the cursor and counts
  `$9D`.
- The only palette effects:
  - the fade-in;
  - the all-beaten flash (section 5);
  - the choice flash (section 6).
- Fades (`F:C3EB` / `C3F1`) subtract $30, $20, $10, $00 from every colour (below $00 → $0F), 4 frames a step:
  16 frames in, 16 frames out.

### OAM (17:$8CA6, 57 sprites)

| OAM | sprites | what |
|---|---|---|
| 0-7 ($0200) | 8 | cursor, tile $8D, attribute 1 (rewritten every frame) |
| 8-15 ($0220) | 8 | Mega Man's face (tiles $91-$97, attribute 0) over the centre's BG tiles |
| 16-56 ($0240-$02E3) | 41 | portrait overlays. No flips, palettes 2-3. |

Overlay sprites per boss: the OAM offset and count from the table at 17:$8E7F, which `L8A94` uses to hide them.
- Stone: $40, 3
- Gravity: $4C, 6
- Crystal: $64, 7
- Charge: $80, 3
- Napalm: $8C, 6
- Star: $C0, 5
- Wave: $A4, 7
- Gyro: $D4, 4

`tools/crossover/portraits/mm5.json` already holds every portrait's BG tiles and sprite overlay.

---------------------------------------------------------------------------------------------------------
## 2. Boss order

The table `17:$8DA4` (file 0x2EDB4) maps cursor index row*3+col to an MM5 stage:
`02 00 07 05 08 06 01 04 03`. The MM5 stage numbers are: 0 Gravity, 1 Wave, 2 Stone, 3 Gyro, 4 Star,
5 Charge, 6 Napalm, 7 Crystal, 8 centre.

```
Stone    Gravity  Crystal
Charge   (centre) Napalm
Wave     Star     Gyro
```

This is **exactly the remix's MM5 page** (`mm6_select.c` `k_mm5_stage = {26, 24, 31, 29, -1, 30, 25, 28, 27}`,
crossover stage = 24 + MM5 stage). It is a true 3x3 grid on the same cells as MM6's, so no remapping is needed.

---------------------------------------------------------------------------------------------------------
## 3. The cursor

The cursor is **8 sprites of tile $8D, palette 1** (pale pink with white and black: lit bolts). They sit over
the frame's four bolt pairs (`02 03`) at the frame's corners. It is a lit-up frame, not an arrow (Verified:
`ref/mm5/ref_select.png`, the centre cell).
- Row `$10` → Y base from `17:$8D8A` = **$17, $57, $97**.
- Column `$11` → X base from `17:$8D8D` = **$18, $68, $B8**.
- Offsets per sprite:
  - Y: `17:$8D94` = 0, 0, 0, 0, $28, $28, $28, $28;
  - X: `17:$8D9C` = 0, 7, $20, $27, 0, 7, $20, $27.

So each cell's cursor is four bolts on top (OAM Y = base) and four at the bottom (base + $28). They are in
pairs 7 px apart: left at x+0 / x+7, right at x+$20 / x+$27.

**Blink:**
- `$9D` is set to 0 on entry and goes up by 1 each frame.
- The cursor is hidden (Y = $F8) while `$9D & 8`: **8 frames on, 8 off**, starting on.
- `$9D` is not reset by a move (Read).

**Moves:** each new press moves one step (no auto-repeat).
- Left/Right: column ±1 (`17:$8D90` = FF, 01). Out of range it wraps (`17:$8D92` = 03, FD):
  - Right from column 2 → column 0;
  - Left from column 0 → column 2.
- Up/Down move the row the same way and wrap too.
- Diagonal presses move both.
- Any direction press plays **sound $27** (MM5's "select"), even when it wraps.

In the remix, Left/Right at the edge columns change the page instead (MM6's logic stays). Up/Down wrap as in
both games.

---------------------------------------------------------------------------------------------------------
## 4. The centre picture

Mega Man's face:
- BG tiles `0C-0F / 1C-1F / 18-1B / 28 00 00 2B`, palette 0, at rows 12-15, cols 14-17;
- plus 8 sprites (OAM 8-15, tiles $91-$97, palette 0) for the eyes and skin.

The face is **static**. Nothing in the loop touches OAM 8-15: there is no looking toward the cursor (Read, and
seen in runs). The centre has no name.

---------------------------------------------------------------------------------------------------------
## 5. Beaten bosses

`$6E` = beaten bit mask, bit n = MM5 stage n. The bits come from `F:F2B2`.

**`L8A94`, while rendering is off, for each set bit:**
- The cell's 4x4 interior becomes tile **$00** (black, colour 0). The 4 write-buffer records are 17:$8E52.
  The cell addresses, by stage, are at 17:$8E6F:
  - Gravity $208E, Wave $2284, Stone $2084, Gyro $2298;
  - Star $228E, Charge $2184, Napalm $2198, Crystal $2098.
- That boss's overlay sprites are hidden (Y = $F8).

The frame, the bolts and **the name stay**. Beaten cells stay selectable: a choice replays the stage, and
`L81CD` then skips the boss show.

Verified with a patched copy where `L80D2` sets `$6E` = $A5: `ref/mm5/ref_some_beaten.png`.

**All 8 beaten (`$6E` = $FF), `L8AF1`, run after the fade-in and the music start, every time the screen opens:**
1. The backdrop (`$0610`, which lands on $3F00) is xored with $3F **16 times, 2 frames each** (32 frames). Every
   colour-0 pixel flashes white/black: outlines, the black beaten cells, the left stripe. No sound.
2. Then Dark Man's face. The nametable patch at **17:$8E8F** (0x2EE9F) holds:
   - 4 rows of 4 tiles at $218E/$21AE/$21CE/$21EE, using BG tiles in $10-$3C and $5C-$5F;
   - attributes $23DB = $CC and $23DC = $33, so the centre uses palette 3 (red).
3. 8 sprite entries at **17:$8EB1** (0x2EEC1) replace OAM 8-15: tiles $D3, $D4, $D9-$DD, palettes 0/2, and the
   eighth entry hidden.

Input is not read during the flash. The centre then becomes selectable: `L81CD` stage 8 → sound $28 → `L9272`,
the Dark Man castle map, with **no** flash sequence. Before all 8 are beaten, a press on the centre is ignored
silently.

Verified: `ref/mm5/all_strip.png` (frames 1000-1136) and `ref/mm5/ref_all_beaten.png`.

---------------------------------------------------------------------------------------------------------
## 6. Entering the screen and choosing a stage

**Entering:**
- 16-frame fade out of the previous screen.
- Black while drawing.
- 16-frame fade in (4 steps × 4 frames). The cursor and all sprites are already placed, with the cursor on the centre.
- Music $0D starts after the fade.
- Then the all-beaten flash, if all 8 are beaten.

**Choosing (A or START, `$14 & $90`; `L81CD`-`L8264`), for any non-centre cell, Verified in
`ref/mm5/choose/strip.png`:**
1. **Sound $28** (MM5's "confirm").
2. **Flash, 64 frames:** the backdrop is xored with $3F 8 times, **8 frames each** (white, black, ×4). The loop
   has stopped, so OAM stays as it was, and the cursor stays in whichever blink phase it was in.
3. BG palettes 1-3 → $0F (the portraits that use them vanish), and the fade target's sprite colours are set from
   17:$8C42.
4. OAM cleared (`C38F`).
5. `L8B2E` blanks the three palette-0 portraits (Napalm $2198, Wave $2284, centre $218E; addresses at 17:$8ED1)
   with tile $00. Now every cell is black, but the frames, rails and names remain.
6. **The rails dissolve, 6 steps × 8 frames = 48 frames**, from `x` = 5 down to 0:
   - BG CHR R0 (`$EA`, tiles $00-$7F) = `17:$8C8A[x]`: **$C8** (normal), **$74**, **$76**, **$78**, $78, $78
     (files 0x5D010, 0x5D810, 0x5E010). These banks hold broken-up copies of the frame, rail and font tiles, so
     the frames crumble into scattered pixels.
   - BG palette 0 = target − `17:$8C90[x]`: 0, 0, $10, $20, $30, $40 (borrow → $0F). It sinks to dark blue,
     then black.
7. All 32 colours $0F.
8. Then the boss show (or straight to the stage when it is already beaten): handled elsewhere in the remix.

Total from the press to black: about 112 frames.

---------------------------------------------------------------------------------------------------------
## 7. Music

- Select theme **$0D** (`17:$812C`: `LDA #$0D / JSR EC5B`).
- Sounds: cursor **$27**, choice **$28**.
- `tools/crossover/mm5/MM5_MUSIC.md` has the full list.
- The remix already plays $0D on the MM5 page: `mm6_music.c` `[SEL]`, `k_sel_track[5]` = $0D.
- `mm6_music_mm5_sfx(id)` can play $27 and $28 through the mod's MM5 driver.

---------------------------------------------------------------------------------------------------------
## 8. Existing remix code

- **`src/mm6_select.c`** draws every page over MM6's screen:
  - `draw_page`: fitted portraits in MM6's tiles $80-$FF and MM6's frame;
  - `inject_sprites`: overlays, page arrows at tiles **$CE/$CF** (rewritten every frame by `arrow_tile`), and
    MM6's small-face beaten marks (tiles $97/$98);
  - `title()`: "MEGA MAN n" in MM6's font, row 2, cols 8-23;
  - `centre_on_screen()`, which checks **MM6's own centre tile ids** before painting the Proto Man / shop icon;
  - hooks `on_ready` (3F:F100), `on_fade_wait` (3E:C5F6 in the fade-in, `snapshot()` + `draw_page`),
    `on_input` (3F:F13A, after MM6 has built OAM for the frame) and `on_choose` (3F:F18A).
- **`src/mm6_scene5.c` (Q5)** has the MM5 page's centre today:
  - `build_pics` draws screen 2 with the Q5 decoder (`m5_draw_screen`), loads record $8B9A's CHR and colours,
    applies the $8E8F patch and the $8CA6 / $8EB1 sprites, and flattens Mega Man's and Dark Man's faces into
    32x32 pictures;
  - `pic_draw` fits those pictures into **MM6's** 16 centre tiles;
  - `mm6_scene5_flash_frame(t)` plays `L8AF1`'s 32-frame flash on MM6's $0360/$0370, then Dark Man;
  - `mm6_scene5_centre_sprites` hides MM6's face sprites;
  - `centre_restore` puts MM6's centre tiles back on other pages.
  - It also has the ROM accessors `m5_b`, `m5_rd` and `m5_chr`.
- **`src/mm6_wily5.c`** `mm6_wily5_flash_step`: the remix plays the all-beaten flash **once** (flag 0x40, saved).
  MM5 plays it on every visit.
- **`src/mm6_post.c` `draw_mm5`**: a **stateless** drawer of an MM5 pseudo-stage-$10 screen. It loads the
  record's 6 CHR banks into CHR RAM, runs `draw_meta` on the layout, and sets the colours. It draws screen 1 with
  record $8BE6 (the password look). **The select look is this with screen 2 and record $8B9A.**
- `src/mm6_shop.c` saves and restores all 8 KB of CHR, the nametable, the palette and OAM when the shop opens and
  closes, so it is look-agnostic. The Proto Man / shop icon is painted at presentation level by
  `mm6_select_paint`, with no tiles.
- `tools/crossover/portraits/mm5.json`, `render_portraits.py`.

**Which model:** none needs to *run*. The select is static, and its per-frame work (cursor placement and blink)
is a few lines.

Recommendation:
- A stateless drawer in the style of `mm6_post.c draw_mm5` (or in `mm6_scene5.c` next to `build_pics`, reusing
  `m5_b` / `m5_chr` / `draw_meta`).
- Per-frame OAM written in `on_input`.
- The Q5 machine is not needed, except to reuse `mm6_scene5_flash_frame`'s timing.

---------------------------------------------------------------------------------------------------------
## 9. Problems with drawing it over MM6's select, and solutions

1. **PPU split: none.** MM5's select runs with the IRQ off (`$99` = 0), scroll 0, one nametable. The split
   (`$9B` = $CE, `$99` = 6) belongs to the boss show that follows.
2. **Mirroring: no issue.** Only NT $2000 (CIRAM page 0) is shown. MM5's second screen (NT $2800) is boss-show
   preparation and is not needed.
3. **Sprites per line: no issue.**
   - MM5's 57 sprites plus the cursor peak at **6 on a line**, for every cursor position (computed from the OAM
     dump). With Dark Man's face instead of Mega Man's it stays at 6 or fewer.
   - The remix's page arrows are on lines 16-23 (y = 16), where MM5 has no sprites.
   - The Proto Man / shop icon is painted, so it costs no sprites.
4. **BG CHR: swap the whole table.** MM5's screen uses all 256 BG tiles (font, frames, centre, portraits):
   - write banks $C8-$CB (4 KB) into CHR $0000-$0FFF on the MM5 page;
   - no fitting is needed, and the portraits come out pixel-exact in their own colours (4 BG palettes, all of
     MM5's);
   - MM6's BG 0 = MM5's BG 0, so nothing else on the screen changes colour.
5. **Sprite CHR: swap $1800-$1FFF only** (MM5 banks $08/$09 = tiles $80-$FF). MM5 uses no sprite tiles below $80
   on this screen, so MM6's $00-$7F stay: MM6's cursor, face and gfxset $79 at $63-$6D. Collisions to handle:
   - **Page arrows $CE/$CF** are Wave Man's overlay tiles. On the MM5 page, put the arrows in free MM5 tiles,
     e.g. **$FE/$FF** (free: $DE-$FF, $98-$AC), with **attribute 1** (MM5's SPR 1 = `0F 20 ..`). That gives the
     same black-shadow, white look as MM6's palette 2.
   - **MM6's beaten face $97/$98**: MM5's $97 is Mega Man's face. The MM5 look does not use MM6's beaten face
     (MM5 blanks the cell), so skip that mark on this page.
   - MM6's own portrait overlay objects are already off on foreign pages (`$03AF-$03B6` = 0). MM6's face is
     hidden by `mm6_scene5_centre_sprites`.
   - **MM6's cursor** (object slot 0: tiles $3F, $07, $08) would show in MM5's colours. Hide it.
   - Simplest: on the MM5 page, `on_input` **owns all 64 OAM entries**: MM5's 57 (cursor placed, blinking and
     beaten overlays hidden), then the two arrows, the rest $F8.
6. **Restore on leaving the page.** The other pages assume MM6's BG $0000-$07FF (font, frame), MM6's
   nametable/attributes and MM6's sprite $97/$98.
   - Snapshot all 8 KB of CHR in `snapshot()` (taken before any `draw_page`, while MM6's tiles are pristine).
   - When the page changes away from 5, put back the CHR and `S.nametable`, as page 6 already does for the
     nametable.
   - Then `mm6_scene5_centre_draw(-1)` is harmless.
7. **The centre.**
   - Bypass `pic_draw` on the look. It writes into the tile ids found in the centre (MM5's $0C-$2B and $00).
     Through `mm6_select_centre_ids` it may also move ids, which would corrupt MM5's own tiles.
   - Draw natively instead:
     - closed: MM5's BG + OAM 8-15 from $8CC6;
     - castle open (state 1 after the flash, state 2): the $8E8F patch (+ $23DB/$23DC) and the 7 sprites from
       $8EB1.
   - `mm6_scene5_flash_frame(t)` can keep its timing (32 frames, xor every 2 on $0360/$0370). Only its
     `pic_draw(0/1)` calls change.
   - Behaviour differences, for the coordinator: MM5 flashes on every visit, the remix flashes once. MM5's
     centre has no caption; the remix's fallback "DARK MAN / CASTLE" needs `.`-free text only.
8. **`centre_on_screen()`** checks MM6's centre ids ($4C...) before painting the Proto Man / shop icon. On the
   MM5 page it must accept MM5's centre ids (`0C 0D 0E 0F 1C 1D 1E 1F 18 19 1A 1B 28 00 00 2B`), or the icon will
   never paint there.
9. **Title.**
   - MM5's row 2 says "PRESS  START". The remix's pages put "MEGA MAN n" there.
   - Write "MEGA MAN 5" in **MM5's ASCII font**: letters $41-$5A, '5' = $35, blank = $01 (not MM6's $10, which
     in MM5's table is a Dark Man face tile).
   - Centre it on col 16 (cols 11-20, between the arrows at x 64 / 184).
   - `nt_text` / `font()` need an MM5 variant on this page.
10. **Beaten cells.**
    - For each beaten cell: 4x4 tiles $00 at the cell's interior (`k_cell` rows 4/12/20, cols 4/14/24, the same
      addresses as MM5's table).
    - Leave the attributes and the name.
    - Drop that boss's overlay sprites (the OAM ranges in section 1).
    - No MM6 face mark.
11. **Cursor.**
    - Place the 8 $8D sprites from `$04` (column) / `$05` (row) with section 3's tables.
    - Blink with a page-local counter: on while `(t & 8) == 0`, reset when the select opens.
    - MM6 plays $32 on a move. For MM5's sound, replace it with `mm6_music_mm5_sfx(0x27)` on the MM5 page
      (**uncertain** how best to mute MM6's $32 there: clearing `$DC` after F13A's move code, or a sound-request
      filter).
12. **Choosing** (optional, for full fidelity).
    - MM6 goes straight to its fade.
    - To show MM5's 112-frame sequence (section 6), `on_input` on the MM5 page can catch A/START on a playable
      non-centre cell, then for 112 frames:
      - keep `$42` = 0;
      - play $28 at the start;
      - xor the backdrop every 8 frames for 64 frames;
      - then BG 1-3 black, OAM cleared, the three palette-0 cells blanked;
      - then 6 steps of 8 frames: CHR $0000-$07FF from banks ($C8/$C9), ($74/$75), ($76/$77), ($78/$79)×3, and
        BG 0 minus 0/0/$10/$20/$30/$40.
    - Then give back `$42` = $10, so MM6's F16D/F18A run on the same `$04`/`$05`. MM6's own fade (CA3D) then
      fades an already black screen. MM6's choice sounds ($38/$33) would need muting, as in point 11.
    - The centre (castle) has no sequence in MM5: sound $28 only.
    - The MM9 version menu and the shop are not on this page's path. B / Select / page change must be ignored
      while the sequence runs.
13. **Fades.** MM6's fade ($48, taken off every colour of $0360-$037F by its NMI) works unchanged on MM5's
    colours. The step timing differs slightly from MM5's 4×4 frames, which is not worth matching.
14. **Left column.** MM5 hides the left 8 px (`$18`). If MM6's mask shows it, MM5's rails and tile $01 simply
    continue to the edge, which is harmless. The coordinator decides; it is **uncertain** what mask MM6's
    select uses.
15. **Page flips.** The look goes in at once, by direct CHR, CIRAM and palette writes, as `draw_page` does today.
    That is 4 KB + 2 KB of CHR and 1 KB of nametable on the flip frame. MM5 has no transition for this.

---------------------------------------------------------------------------------------------------------
## 10. Reference screenshots (`/home/david/mm9-select-test/sel/ref/mm5/`)

Runs used the unpatched ROM, input `in.txt` (`800 START`, `1000 START`). The select is fully in by frame ~1060.

- `ref_select.png`: the select (3x), cursor visible on the centre (frame 1160). `big_s_01180.png` shows the
  cursor off.
- `ref_some_beaten.png`, `ref_all_beaten.png`: from patched ROM copies (`L80D2` → `LDA #$A5 / #$FF`,
  `STA $6E`, `JMP L80E1`, with the PRG hash and CRC forged as in `wget/mm5/forge*.py`; the script is not kept).
  `all_strip.png` shows the all-beaten flash, then Dark Man.
- `ref_three.png`: normal, some beaten, all beaten, side by side.
- `choose/strip.png`: LEFT at 1100, START at 1200 (Charge Man), every 8 frames from 1196. It shows the 8-frame
  white flashes, the black cells, the crumbling rails and the fade to the boss show.
- `m1160.txt`: RAM, CIRAM, OAM and palette dump at frame 1160.
- `chr_bg.png` (banks C8-CB), `chr_spr.png` (banks 08-09).
