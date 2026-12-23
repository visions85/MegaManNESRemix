# MM1's stage select, for the remix's MM1 page

Sources: the `mm1-lsmmega` disassembly (`engine/stage_select.asm`, `data/stage_select/*.asm`,
`home/init_stage_select.asm`, `home/screen.asm`) and `mm1-plasticsmoke` (`src/bank06.asm`; its listing was
rebuilt with ca65 to get the label addresses), the USA ROM `Mega Man (USA).nes`, and headless runs of
`MegaMan1NESRecomp` (screenshots and an OAM/palette dump).

**Addresses.** MM1 is UNROM: 8 x 16 KB PRG banks, CHR RAM, vertical mirroring. Bank 6 is mapped at
`$8000`; the fixed bank 7 is mapped at `$C000`.
File offset = `0x10 + bank*0x4000 + (addr & 0x3FFF)`. For example, bank 6 `$B547` is at `0x1B557`, and
bank 7 `$D81E` is at `0x1D82E`. Several of these offsets were checked byte for byte against the ROM.

Reference screenshots are in `~/mm9-select-test/sel/ref/mm1/`:

| file | what it shows |
|---|---|
| `fresh.png` | new game, frame 400; the blink is in its "off" phase |
| `moved_right.png` | RIGHT pressed once; the cursor is on Guts Man in its "on" phase |
| `some_beaten.png` | Cut, Guts and Bomb beaten (`$5D` = `$2A`) |
| `all_beaten.png` | all six beaten (`$5D` = `$7E`): the Wily box |

They were made with `MegaManRecomp <rom> --frames N --input route.txt --screenshot x.png`, with the route
`0 -` / `180 START` / `181 -` and optionally `100 POKE 005D xx`. Use `SDL_VIDEODRIVER=dummy` and
`NESRECOMP_NO_LAUNCHER=1`. `--mem-out f --mem-frame N` dumps the RAM, OAM, palette, CIRAM and CHR as text.

## 1. Layout

### The screen

The whole picture is on nametable 0 (`$2000`). There is no scroll, no split and no title row. The
background is tile `$20`, which is solid colour 3 of BG palette 0 (`$11`, blue). The backdrop (colour 0) is
`$0F`, black.

There are six 6x6-tile boxes arranged as a hexagon. The 7th position, the centre, holds the Wily box once
all six bosses are beaten. Each box's name sits on the row under the box, starting at the box's left column.
Names are 7 characters (padded with tile `$20`), so a name runs one column past the box.

| box (`current_stage`) | NT addr | cols | rows | pixel x,y (top-left) | name at (row, col) | name text | attr base (`$BE95`) |
|---|---|---|---|---|---|---|---|
| 0 Cut Man | `$2069` | 9-14 | 3-8 | 72,24 | 9, 9 | `CUTMAN ` | `$C2` |
| 5 Guts Man | `$2071` | 17-22 | 3-8 | 136,24 | 9, 17 | `GUTSMAN` | `$C4` |
| 4 Elec Man | `$2165` | 5-10 | 11-16 | 40,88 | 17, 5 | `ELECMAN` | `$D1` |
| 6 Wily (centre) | `$216D` | 13-18 | 11-16 | 104,88 | 17, 13 | `D`,`$1B`,`WILY ` ("Dr.WILY") | `$D3` |
| 1 Ice Man | `$2175` | 21-26 | 11-16 | 168,88 | 17, 21 | `ICEMAN ` | `$D5` |
| 3 Fire Man | `$2269` | 9-14 | 19-24 | 72,152 | 25, 9 | `FIREMAN` | `$E2` |
| 2 Bomb Man | `$2271` | 17-22 | 19-24 | 136,152 | 25, 17 | `BOMBMAN` | `$E4` |

The rows are the same as MM6's 3x3: rows 3-8, 11-16 and 19-24. Only the columns differ:

- The top and bottom rows have two boxes, at cols 9 and 17. MM6's three columns are 3, 13 and 23.
- The middle row has three boxes, at cols 5, 13 and 21.

While Wily is not open, the centre shows text in place of the Wily box. This text is `$BFAC`-area strings
with their own PPU addresses:

| text | row | cols |
|---|---|---|
| `SELECT` | 12 | 13-18 |
| `STAGE ` | 13 | 13-18 |
| `PRESS ` | 15 | 13-18 |
| `START ` | 16 | 13-18 |

When all six are beaten, the text is not drawn and the Wily box is drawn instead.

### How the picture is built

There is no compressed layout. `stage_select_main` (bank 6, `$B547`) writes everything with rendering off:

1. It fills both nametables with tile `$20` and both attribute tables with `$00`.
2. It writes `$27D0`: 8 x `$50`, 8 x `$55`, 8 x `$05`. This is the band for the boss intro on NT 1. It is not
   part of the select picture.
3. For each box 0-5 (and 6 when all are beaten), it writes 6 rows of 6 tiles from a 36-byte pattern:
   - `$BE1B`: the ordinary box. The frame is `$22 $24.. $26` / `$23 .. $27` / `$28 $25.. $29`; the interior is
     tile `$21`, a solid colour 1.
   - `$BE3F`: the Guts Man box. Its interior is tiles `$30-$3F`, laid out `$30 $32 $34 $36` / `$31 $33 $35 $37` /
     `$38 $3A $3C $3E` / `$39 $3B $3D $3F`. This is his body in BG.
   - `$BE63`: the Wily box. Its interior is `$21`x4 / `$41 $43 $45 $47` / `$21 $4A $4C $4E` / `$49 $4B $4D $4F`.

   If the box's boss is beaten (`weapons_owned` `$5D` & `$BFCC[box]`), every `$21` is written as `$00`
   (black). The Guts and Wily BG tiles are never blanked.
4. It writes the name (7 bytes from `$BF6F`, A-Z = `$01-$1A`, `.` = `$1C`, space = `$20`) at the box address
   + 6 rows.
5. It writes two attribute bytes per box at `$2300 | (base+8)`, `base+9`: `$88` and `$22`. This puts the box
   interior (4x4 tiles = 2x2 quadrants, which straddle two attribute bytes) in BG palette 2.
6. It writes `$23CC = $CC` and `$23CD = $33`. This puts Guts Man's interior in **palette 3**.
7. If all six are not beaten, it writes the centre text.

The box borders keep attribute 0 (palette 0). All the boxes sit at the same position modulo 4 tiles, so one
mask set serves them all.

### CHR (CHR RAM; PPUCTRL `$90` = BG `$1000`, sprites `$0000`, 8x8, NMI on)

The select loads no CHR of its own. Everything comes from `load_common_chr` (fixed `$D846`), which runs once
at boot. It copies 10 chunks, listed as (bank, pages) at `$D81E` with sources at `$D832`, to CHR `$0000`
upward:

| chunk | source | file offset | CHR |
|---|---|---|---|
| 0 | bank 0 `$9800`, 2 pages | `0x01810` | `$0000-$01FF` |
| 1 | bank 0 `$A800`, 2 | `0x02810` | `$0200-$03FF` |
| 2 | bank 0 `$A000`, 2 | `0x02010` | `$0400-$05FF` |
| 3 | bank 0 `$A400`, 1 | `0x02410` | `$0600-$06FF` |
| 4 | bank 0 `$A700`, 1 | `0x02710` | `$0700-$07FF` |
| 5 | bank 0 `$AC00`, 3 | `0x02C10` | `$0800-$0AFF` |
| 6 | bank 0 `$9C00`, 3 | `0x01C10` | `$0B00-$0DFF` |
| 7 | bank 2 `$BA00`, 1 | `0x0BA10` | `$0E00-$0EFF` |
| 8 | bank 2 `$9700`, 1 | `0x09710` | `$0F00-$0FFF` |
| 9 | bank 0 `$B800`, 8 | `0x03810` | `$1000-$17FF` = **all of the select's BG tiles `$00-$7F`** |

The last chunk holds the font (`$01-$1F`, digits `$50-$59`), `$20` blue, `$21` fill, the frame `$22-$29`, Guts
`$30-$3F` and Wily `$41-$4F`. So BG tile t is at file `0x3810 + 16*t`. This matches the remix's
`mm6_select_data.h`: Guts at `0x3B10..`, and the fill at `0x17C0`. BG `$80-$FF` (`$1800-$1FFF`) holds
whatever the title left there, and the select does not use it.

The select's sprite tiles (from the dump) are `$00-$08`, `$15`, `$20-$28`, `$38`, `$40-$48`, `$4F`, `$60-$6D`,
`$80-$88`, `$97` and `$C0-$CE`. Tiles `$D0-$FF` are unused on this screen. `mm6_scene1.c select_screen()`
already performs this exact load (the title's list, then the common list).

### Palettes

The select palette is `$BDAB` (32 bytes), written once. There is no fade in.

| | colours | use |
|---|---|---|
| BG0 | `0F 3C 21 11` | frames (light `$3C`, mid `$21`, black shadow), blue background, names and text (`$3C`) |
| BG1 | `0F 30 35 11` | **the cursor**: a frame and name in this palette show white/pink |
| BG2 | `0F 28 0F 0F` | box interiors: `$28` yellow-green fill. The Wily face uses colours 2/3 |
| BG3 | `0F 28 15 27` | Guts Man's interior (his BG body) |
| SP0 | `0F 20 21 0F` | Ice Man |
| SP1 | `0F 20 38 0F` | skin and details |
| SP2 | `0F 20 15 0F` | Cut and Fire |
| SP3 | `0F 27 15 0F` | Bomb, Elec and Guts |

The boss sprites' palette-2 attributes are replaced per boss from `$BF17`.

If Guts Man is beaten (`$5D & 8`), the BG half is overwritten from `$BDDB`:

- BG2 becomes `0F 28 30 37`. This gives the Wily face its white coat and skin; Guts is always beaten when the
  Wily box shows.
- BG3 becomes `0F 0F 15 27`. Guts' interior turns black.

There is no palette cycling. The only animation is the cursor blink (section 3), done with attributes.

## 2. Boss order and mapping onto the remix's 3x3

MM1's `current_stage` order is 0 Cut, 1 Ice, 2 Bomb, 3 Fire, 4 Elec, 5 Guts, 6 Wily. The remix's MM1 page
already uses MM1's own geometry. `mm6_select_data.h` and `k_mm1_stage` place the bosses on remix cells as
follows:

```
 remix cell:   0 Cut     1 (none)   2 Guts          MM1:     Cut   Guts
               3 Elec    4 centre   5 Ice                 Elec  (Wily)  Ice
               6 Fire    7 (none)   8 Bomb                   Fire  Bomb
```

So the data can stay. Only the drawing changes: each cell maps to its MM1 box position from the table in
section 1. Cells 1 and 7 have no box in MM1; they lie between the two boxes of the top and bottom rows.

## 3. The cursor

**Graphic.** The cursor is BG attributes, not sprites. The selected box's border quadrants and its name row
are switched to BG palette 1:

- the frame changes from light blue to white/pink (`$30`/`$35`);
- the name changes from `$3C` to white `$30`.

The routine is `select_cursor_attr` (`$BB02`). For each of 6 attribute bytes (base `$BE95[box]` + offsets
`$00 $01 $08 $09 $10 $11` from `$BEAA`), it does a read-modify-write in NMI (`home/screen.asm`): `new = (old &
mask) | (~mask & value)`. The masks are 6 entries of `$BE9C` (`$0F $0F $CC $33 $F0 $F0`); they keep the
interior and outside quadrants. `value` is `$55` (palette 1) or `$00`.

While Wily is not open, the same call also writes 4 more bytes, `$23DB $23DC $23E3 $23E4` (`$BEA6`;
`$E3`/`$E4` top half only). These are the centre text's. **So SELECT STAGE / PRESS START blinks together with
the cursor**, whichever box is selected. With Wily open, only the 6 box bytes are written. The screenshot
dump confirms this: in "on" phase both the text and Guts' name are `$30`.

**Blink.** The blink runs from `select_cursor_blink` (`$B75E`), driven by `frame_counter` (`$23`):

- Every 16 frames (`& $0F == 0`), `& $10` picks on (palette 1) or off (palette 0).
- The cycle is 32 frames: 16 on, 16 off.
- A move sets `frame_counter = $FF`, so the new box is lit on the very next frame.

**Movement.** The input loop is `select_input_loop` at `$B721`. Only **LEFT, RIGHT and START** are read, as new
presses (`$18`). UP, DOWN, A, B and SELECT do nothing. A move goes through the table at `$BEB0`: (right, left)
per box, then a second 14-byte set used once Wily is open.

- RIGHT walks the hexagon **clockwise**: Cut → Guts → Ice → Bomb → Fire → Elec → Cut.
- LEFT walks it counter-clockwise.
- With Wily open, Wily sits between Elec and Cut: Elec → Wily → Cut on RIGHT.

On a move:

1. The old box is unlit (value 0).
2. Sound **`$1F`** plays (`track_select`, `queue_sound $C477`).
3. The new box lights on the next frame.

The cursor starts on Cut Man every time the screen opens (`current_stage = 0`).

**How this fits the remix's 3x3 cursor.** MM6 keeps `$04`/`$05`, the page flip (RIGHT at col 2, LEFT at col 0,
SELECT), Proto Man's SELECT on the centre, B for the shop, and A/START.

MM1's own ring cannot be kept as is. RIGHT on Guts or Ice (col 2) must flip the page, where MM1 would move to
Ice or Bomb. The ring also never visits the centre, which the remix needs for the Proto Man swap.

Recommended:

- Keep MM6's spatial cursor and show it MM1's way: light the MM1 box of cell `$05*3+$04` with the attribute
  blink above. Show no sprite cursor.
- **Skip cells 1 and 7.** In `on_input` (3F:F13A, before MM6 moves the cursor), on the MM1 page only:
  - On row 0 or 2, a RIGHT press at col 0 sets `$04 = 1` first, so MM6's +1 lands on col 2 (Cut → Guts,
    Fire → Bomb).
  - On row 0 or 2, a LEFT press at col 2 sets `$04 = 1` first, so MM6's −1 lands on col 0.
  - UP or DOWN from the centre (col 1) would land on cell 1 or 7. Set `$04` to 0 or 2 first so that MM6 lands
    on a box. Which side to use is a design choice: the side the cursor last came from feels best; the left
    side (Cut/Fire) is simplest.
  - MM6's vertical wrap (row 0 ↔ row 2) and diagonals are harmless.
- Page flips stay as they are. LEFT from Cut, Elec or Fire and RIGHT from Guts, Ice or Bomb flip the page,
  which is the remix's rule.
- Restart the blink "on" at every cursor move and page flip. Use the page's own 32-frame counter, reset to
  `$FF` on a move as MM1 does.
- Sound: MM1's move sound is `$1F`, played through `mm6_music_mm1_sfx(0x1F)`. MM6's own `$32` is requested
  by its move code after the hook, so it must be suppressed or mapped on this page (see section 9).

## 4. The centre picture

MM1 has no face and no centre picture before Wily opens; it shows the blinking SELECT STAGE / PRESS START
text there. The Wily box is all BG: its pattern is `$BE63`, its interior is palette 2 with Guts' alternate
BG2, and its caption is "Dr.WILY" at row 17. It has no sprite and no animation. The Wily object `$9A` is not
drawn on the select; the portrait loop stops before box 6.

The remix needs the centre for Proto Man's SELECT swap and the shop icon. MM6's centre cell (cols 14-17,
rows 12-15) lies inside MM1's text block (cols 13-18, rows 12-16). The Proto/shop icon is painted by the
host (`mm6_select_paint`), and only when `centre_on_screen()` sees MM6's own centre tile ids. On an MM1
nametable it would not paint.

Options:

1. **(Recommended)** While the icon shows Mega Man, use MM1's text as is. The cursor resting on the centre
   then shows only the text blink, because no box blinks. When the icon is Proto Man or the shop, draw an MM1
   box at the Wily position (`$216D`, the `$BE1B` frame pattern with a `$21`/black interior) and paint the icon
   inside it, with the text hidden.
2. Always draw an MM1 box at the centre with a Mega Man / Proto / shop picture in it. This is less faithful,
   because MM1 shows that box only for Wily.

**This needs a decision from the user.**

## 5. Beaten bosses

A beaten boss's box interior is black: tiles `$21` → `$00`, and palette 2 colour 0 is `$0F`. **The boss sprite
stays.** Guts Man's BG body stays too, and only his background goes black, through the `$BDDB` BG3 swap. The
name stays and the box stays selectable. See `some_beaten.png`.

When all six are beaten:

- the centre text is not drawn;
- the Wily box and "Dr.WILY" are drawn at `$216D` / `$222D`;
- the cursor ring gains Wily.

MM1 has no "castle cleared" look, so after clearing it shows the same box.

For the remix, the beaten state is `beaten(page, cell)`, per cell. On a beaten cell, do not draw MM6's small
Mega Man face. For Guts, set BG3 colour 1 to `$0F` only when Guts is beaten, and BG2 colours 2/3 to
`$30`/`$37` whenever the Wily box is shown.

## 6. Entering and choosing

**Entering.** There is no fade. MM1 builds the screen with rendering off and turns NMI and rendering on with
the full palette. The music is queued just before (`$01`). MM6 fades its select in (CA89). On the MM1 page,
either accept MM6's fade or write the target palette at once, as `mm6_post.c` does for MM1 ("at once").

**START** (`select_start_pressed`, `$B775`):

- sound **`$1C`** (`track_press_start`), then track `$02` (boss intro);
- `INC` screen, which switches the display to NT 1 (the intro band) on the next frame;
- the intro's palette flash.

The select picture is not flashed or faded; it is cut away. Everything after START is the boss intro, which
is handled elsewhere. MM1 ignores A, while the remix accepts A/START (MM6 `$90`). Keep the remix's behaviour.

## 7. Music

The select song is **`$01`** (`track_stage_select`). It is already `k_sel_track[1]` in `mm6_music.c`.

| sound | id |
|---|---|
| cursor move | `$1F` |
| START | `$1C` |
| boss intro track | `$02` |

## 8. Existing remix code

- **`src/mm6_select.c`.** Draws the MM1 page as MM6's frame with 16 BG tiles per cell (the `$21` fill and
  Guts' `$30-$3F`), plus sprite overlays fitted to MM6's palettes (`k_sel_sprites`, MM1 sprite tiles from file
  `0x1810..`). Cells 1 and 7 are empty, and cell 4 calls `mm6_scene1_centre_draw`. `k_mm1_stage` gives the cell
  → crossover stage mapping.
- **`src/mm6_scene1.c` (C1).**
  - `select_screen()` already loads MM1's whole CHR (the title list `bank 4 $8D20`, then `load_common_chr`),
    clears both nametables, writes the band attributes and palettes `$BDAB`/`$BDDB`, and draws box 6.
  - `build_pic`/`pic_draw` recolour box 6's interior into MM6's centre cell; `centre_restore` undoes it.
  - `m1_draw_entity` / `draw_sprite_record` can produce the boss mini-sprites.
  - **This is the scene model a full MM1 look would run on.** One new function would draw the whole page into
    CIRAM/CHR from the ROM, as `select_screen()` does, plus a per-frame blink and OAM.
- **Possible bug, verify:** `A_BOX_WILY = 0xBE3F` in `mm6_scene1.c` is the **Guts Man** box pattern (`$30-$3F`).
  The Wily box is **`$BE63`** (`$41-$4F`). The lsmmega data order is regular, gutsman, dr_wily, and the ROM
  bytes confirm it. The plasticsmoke comment "`$BE3F` Wily face, `$BE63` boss face" has the two swapped. If
  `build_pic` draws through it, the MM1 centre shows Guts' body, not Wily.
- **`src/mm6_post.c` `draw_mm1()`.** The pattern for drawing an MM1 screen over MM6's:
  - load CHR with `cyc_mod_chr_poke`;
  - write the nametable with `cyc_mod_ciram_upload`;
  - the palette goes to `$0360` + `$46`;
  - `$FC` (MM6's PPUCTRL shadow) = `$90`, `$FB` = 0 (vertical), scroll shadows 0, `$47` = 0 (drop MM6's VRAM
    uploads);
  - OAM is rewritten in `present()`.
- **`src/mm6_music.c`.** `k_sel_track[1] = $01`; `mm6_music_mm1_sfx` exists for `$1F`/`$1C`.

## 9. Problems with drawing it over MM6's select

1. **CHR layout is swapped.** MM1 uses BG at `$1000` and sprites at `$0000`, with 6 KB in use; MM6's select
   uses BG at `$0000` and sprites at `$1000`.
   - Simplest: while the MM1 page is up, load MM1's CHR whole (as `select_screen()` does) and set `$FC` to
     `$90` each frame (as `mm6_post.c`). Restore MM6's `$FC` and **all 8 KB** of MM6's select CHR when leaving
     the page.
   - Today only `$0800-$0FFF` is saved (`s_mm6_tiles`). There is no CHR read API, so rebuild MM6's CHR from
     the MM6 ROM gfxsets `$8A`/`$1D`/`$79`/`$7A` (`MM6_SELECT_NOTES.md` §1) or keep a copy taken as they are
     loaded.
   - A page flip writes 6-8 KB of CHR plus 1 KB of CIRAM. Do it at frame_end, as the notes recommend, to
     avoid a torn frame.
2. **MM6 sprites that would read MM1 tiles.**
   - The page arrows `$CE`/`$CF` collide with Guts' `$CE`. Move them to MM1-unused sprite tiles, e.g.
     `$FE`/`$FF`.
   - MM6's cursor object (slot 0: tiles `$3F`/`$07`/`$08`; `$07`/`$08` are Cut Man's) must be removed from OAM
     on this page.
   - The beaten face (`$97`/`$98`; `$97` is Elec's) is not used on the MM1 look.
   - The Proto/shop icon and the shop are painted by the host, so there is no CHR conflict. See section 4 for
     where the icon goes.
3. **OAM is full.**
   - MM1's portraits use **62 of 64 OAM entries** (entries 2-63; entries 0 and 1 are hidden). That leaves
     exactly 2 entries for the two page arrows.
   - **Guts Man is cut off by MM1 itself.** His frame record has 16 sprites, but the OAM end stops the copy at
     9 (tiles `$C0-$CE`; the dump shows 62 visible). Reproduce MM1's OAM (the dump), not the full records.
   - **8 sprites per line** are reached at y ≈ 110-114 (Elec + Ice). Nothing else may put a sprite on those
     lines: not MM6's cursor (3 per line), and not any MM6 object.
   - Write the OAM at F13A after MM6's E1DD, as `inject_sprites` does, hiding everything of MM6's first.
   - The sprites are static: no flicker and no animation.
4. **The cursor blink is attribute writes.** Every 16 frames, rewrite 6 (or 10) attribute bytes with
   `cyc_mod_ciram_upload`, computed as in section 3. An equivalent that is cheaper:
   - keep the selected box, its name and the centre text in attribute palette 1;
   - make BG1 = BG0 (`3C 21`) in the off phase and `30 35` in the on phase, writing `$0360`+5..7 and `$46`.

   This gives identical pixels, because palette 1 is used by nothing else. Unlight the old box (attributes
   back to 0) on a move.
5. **MM6's move sound `$32`** is requested by MM6's move code after the F13A hook. Either let `mm6_music` map
   MM6 `$32` → MM1 `$1F` while the MM1 page is up, or clear the request before the driver reads it. The
   timing of the latter is uncertain.
6. **MM6's NMI and fade.** Keep `$47 = 0` so MM6's VRAM queue does not write into the picture. `$48` (MM6's
   fade) darkens the MM1 palette in `$0360` correctly. The blue background is tile colour 3, not the backdrop,
   so it fades like everything else.
7. **Mirroring and splits.** There are none. The select uses only NT 0 at scroll 0; MM1's NT 1 band matters
   only for the intro. Set `$FB` to vertical (0) as `mm6_post.c` does. There is no IRQ.
8. **Title and arrows.** MM1 has no title. Row 2 is free (the top boxes start at row 3), so "MEGA MAN 1" can
   stay in MM1's font (`$01-$1A`, digits `$50-$59`, space `$20`) with the arrows at y = 16. Rows 0-1 and 27-29
   are also free.
9. **Beaten state and Wily come from the mod, not from `$5D`.** Build the nametable per redraw from
   `beaten(1, cell)` and `mm6_wily1_unlocked()`. Box index → cell: Cut 0, Ice 5, Bomb 8, Fire 6, Elec 3,
   Guts 2, Wily 4.

## 10. Screenshot

See `~/mm9-select-test/sel/ref/mm1/`, listed at the top. In `fresh.png` the blink is in its off phase, and in
`moved_right.png` it is on (Guts' frame and name are white/pink, and the centre text is white).

## 11. The look as built (`src/mm6_sellook1.c`, 2026-12-21)

- **Picture.** `mm6_scene1_select_look()` (`src/mm6_scene1.c`) runs stage_select_main on the scene model: the
  common CHR, the six boxes (`$BE1B`, Guts `$BE3F`), names `$BF6F`, attributes, SELECT STAGE / PRESS START
  (`$BFAC`), palette `$BDAB` (+ `$BDDB` when Guts is beaten), and the portraits through draw_sprite_record from
  X = 4: MM1's own 62 sprites, Guts Man cut off as in MM1. PPUCTRL bits `$10` (BG `$1000`).
- **Title.** "MEGA MAN 1" on row 2 in the select's letters `$01-$1A`; the "1" is the score digit BG `$51`
  (digits `$50-$59` are in the same CHR chunk). Arrows: sprite tiles `$FE/$FF` (unused here), white with a black
  shadow. Row 2 shares attribute quadrants with the top boxes' frames, so the part of the title over a lit top
  box turns from `$3C` to white with the blink.
- **Cursor.** Remix cell → MM1 box: 0 Cut, 2 Guts, 3 Elec, 4 centre, 5 Ice, 6 Fire, 8 Bomb; `SelLook.empty` =
  cells 1 and 7. The chosen box's frame and name stay in palette 1; the blink
  is palette 1 = palette 0's colours in the dark half (same pixels as MM1's attribute rewrites). The nametable
  changes only on a move: re-uploading it mid-blink landed in MM6's own nametable when Proto Man's SELECT made
  MM6 redraw the select.
- **Centre** (user, 2026-12-21; 2026-12-23: who plays, like the bosses' boxes, no name, his feet on the floor). Closed: an MM1 box
  (`$BE1B`, green inside) in the Wily box's place, MM1's SELECT STAGE / PRESS START dropped, with MM1's
  own standing Mega Man painted in it (`mm6_scene1_megaman`, drawn by `mm6_select_paint` at the look's icon spot,
  MM6's fade applied as $10 a step): anim 0 (list `$A066`, blinking as MM1 does), frame records / layouts in
  bank 6, tiles bank 0 `$9000`, sprite palettes 0-1 of the stage block bank 0 `$8CB0` (`0F 2C 11 0F`,
  `0F 20 38 0F`). Not in the NES picture: OAM is full (62 portraits + 2 arrows), and in BG tiles he needs
  `2C 11 20 38` + black in every 16x16 block around his face, more than one BG palette holds (the best
  attribute / nearest-colour fit lost his face entirely). So plain screenshots show the box empty; the presented
  picture (and `--present-out`) shows him. Proto Man and Bass stand there likewise (`mm6_select.c` `standing`). Open (and cleared: MM1 has no
  picture for that): the Wily box (`$BE63`) and "Dr.WILY". The cursor on the centre lights that box's frame.
- **Beaten.** Box interior black, portrait kept (as MM1).
- **Choosing.** Sound `$1C`; MM1 has no effect on the select (it cuts to the boss intro), so the picture stays with
  the box lit and MM6's fade follows. Move sound `$1F`.
- **`A_BOX_WILY` (section 8).** Confirmed against the ROM: `$BE3F` is Guts Man's box (`$30-$3F`), the Wily box is
  `$BE63`. `build_pic` (the centre picture in MM6's frame, used when the look is off) still reads `$BE3F`; the
  look does not use it, so it is left as is.
