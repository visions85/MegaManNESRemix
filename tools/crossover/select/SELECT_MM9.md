# Mega Man 9: its stage select, and how to draw it on the MM9 page of the remix's select

Research for "each stage-select page looks like its own game" (page 9 of `src/mm6_select.c`). MM9 is WiiWare: everything
below comes from the player's files (`mm9-files/game/02_0000000d/st_sel00.bin`, `obj_dat.bin`, `obj_fnt.bin`) and the DOL
(`mm9-files/mm9-game.dol`; addresses are run addresses). Nothing of MM9's data is copied here.

Sources:
- The decomp `mm9decomp`: C for the scene (`src/game/unit_80091208.c`, `unit_80091224.c` init, `unit_80091530.c` run), the
  object maker (`unit_800D61C8.c`), the object init (`unit_800D6254.c`) and the cursor (`unit_800D6360.c`).
- The DOL disassembled for the two objects that have no C: the portraits (800D649C) and the centre picture (800D65CC).
- `sound.h` for the sound names, and `MegaMan9Recomp/native/mm9_compositor.cpp` (scene `0x0202` = stage selection; the
  backdrop colour).
- Renders made here from the files with the sprite-set format of `src/mm6_shop.c` (`frame_sprites`, `motion_frame`).

**Verified** means read in the code or data (an address or offset is given). **Inferred** means it follows from what was read
but was not watched in a running MM9. No Dolphin or native MM9 build is on this machine, so the reference pictures (section 10)
are renders from the files, not captures. They match the screenshot in `MegaMan9Recomp/docs/images/mega-man-9-running.png`
(a real frame of the game), pixel for pixel by eye: frames, names, portraits, the face, and the bottom bar.

MM9's picture is 256x224. "MM9 y" below is in that picture; "NES y" is in the remix's 240-line screen.

---

## 0. In one paragraph

MM9's stage select is scene 2 (`80091208`). Its background is **one static BG map** from `st_sel00.bin`: a blue field with
light-blue horizontal stripes, nine 48x48 frames with round bolts at the corners, the Robot Masters' names in white letters
with a black outline, and a bottom bar that reads `STAGE [>>shop] SELECT`. With Proto Man the bar reads `STAGE SELECT` and
has no shop box. The BG uses **4 colours plus the backdrop** (blue, light blue, white, black). Everything else is a
**sprite** from set 3 of `obj_dat.bin` / `obj_fnt.bin`:
- the eight 32x32 portraits;
- Mega Man's face in the centre, **looking toward the cursor** (9 directions);
- the animated shop icon in the bottom box;
- the cursor: **four white dots over the selected frame's corner bolts**, 8 frames on and 8 off.

A beaten Robot Master's portrait is hidden, so his frame is empty and black. His name stays. When all eight are beaten, the
backdrop flashes white 4 times, and then the centre shows the **Dr. Wily "W" emblem**.

Choosing a stage does the following:
1. Stops the song and plays SE_SELECT.
2. Flashes the backdrop white 3 times in 48 frames. Because the backdrop is behind the frame outlines and the bottom bars, it
   is those that flash.
3. Fades out over 16 frames.

The song is `BGM_STAGESELECT` (id 0). It starts after the 16-frame fade-in. There is no palette animation and no scrolling.

**The best news for the remix.** Drawn **16 lines lower** (not 8, as the boss intro is drawn), MM9's 3x3 lands **exactly on
MM6's select grid**:
- the portrait interiors are MM6's cells: rows 4/12/20, columns 4/14/24;
- the name rows are the remix's name rows 9/17/25;
- the cursor centres are MM6's cursor object positions (`F21C`/`F21F`);
- every portrait lies on 16-pixel attribute blocks.

So the existing MM9 portrait fit (`fit_mm9`, `s_fit_mm9`) and its colour repaint (`mm6_select_paint`) can stay as they are,
and the look is mostly a new background plus new sprites.

---

## 1. Layout (Verified)

### 1.1 The scene

| What | Address | Notes |
|---|---|---|
| Scene table (11 handlers); entry 2 = stage select | 80273618 (+8) | entry 3 = castle map 800841DC, 4 = boss intro 8008B12C, 5 = 80091A70 (Inferred: the shop) |
| Scene 2 dispatcher | 80091208 | `lbl_80273E78[state]` = {80091224, 80091224, 80091530} |
| Init (states 0 and 1) | 80091224 | loads the file, layer `$38`, map 0 or 1, palette, objects |
| Run (state 2) | 80091530 | 5 steps (section 6) |
| File name by language | 80273F18 | → `st_sel00.bin`, `_en`, `_fr`, `_ge`, `_it`, `_sp` (80273EB8...). `st_sel00.bin` is byte-identical to `_en`: 6172 bytes, FNV-1a `$73370089` |
| Object maker | 800D61C8 | object type `$10` in pool 804EE948. `obj+0x14` = kind (0 cursor, 1 portrait ×9, 2 centre, 3 mode banner); `obj+0x15` = index |
| Object init | 800D6254 | state = `804ED310[kind]` = kind; sprite set **3** (kind 3: set **$52**) |
| Object states | 802806F0 | 800D6360 cursor, 800D649C portrait, 800D65CC centre, 800D6780 banner |
| Positions (16.16 px, 12 entries) | 80280700 | cells 0-8 = (48,32) (128,32) (208,32) / (48,96) (128,96) (208,96) / (48,160) (128,160) (208,160); 9-11 = (128,208) (the shop box) |
| Cell → stage (portrait index i) | 80280770 | i = 0..7: stage 8 5 2 4 7 3 1 6 (1 = Magma ... 8 = Concrete) |
| Portrait index → position | 802807B0 | 0 1 2 3 5 6 7 8 9 (i = 8 is the shop icon at position 9) |
| Portrait index → motion | 80280760 | 01 02 03 04 05 06 07 08 13 |
| Cell → stage (the run's table) | 80273E90 | 8 5 2 4 -1 7 3 1 6 (by cell 0-8; -1 = centre) |
| Motion → palette row (set 3) | 80280790 | indexed by `obj+0x7C`: rows 1 3 1 2 1 3 4 5 for motions 1-8, 5 for the faces, 0 for motion $15 |
| Centre face by cursor (12 entries) | 802807C0 | `0A 0B 0C 0D 12 0E 0F 10 11 10 10 10` |
| Centre face by cursor, other look | 802807CC | `16 17 18 19 1E 1A 1B 1C 1D 1C 1C 1C` (no helmet) |
| Mode banner motion by language | 802807D8 | row 0 (HERO) `00 02 04 06 08 0A`, row 1 (SUPERHERO) `01 03 05 07 09 0B` |

`obj` of the scene is the work area `803140C0` (the scene word at +0 is `0x0202` while it runs). Its fields:

| Field | Meaning |
|---|---|
| +4 | brightness 0-32 (written to the fader `unk184[0x2500]` each frame) |
| +6 | the cursor, 0-11 |
| +8 | the flash counter |
| +A | "the castle is open" |
| +0x2220 | beaten bits: bit s = stage s, 1-8 |
| +0x227C | the character. 1 = Proto Man: Inferred from map 1 having no shop, the centre showing frame 1 (Proto Man's face), and Proto Man having no shop in MM9 |
| +0x227D | the mode: 0 normal, 1 Hero, 2 Superhero (Inferred from the banner it picks) |
| +0x2247 bit `$20` | the helmetless faces. Inferred: the shop's Book of Hairstyles |

### 1.2 The picture: `st_sel00.bin`

The container is the same as `st_start.bin`'s: a u32 count, then the offsets `>> 1`. It has **2 parts**:
- **Part 0, the maps** (at 0x10): a u32 table of 2 map offsets, then two maps. Each map is u16 x, y, w, h, then cells
  `tile << 6 | $20 vflip | $10 hflip | palette`. Both maps are 32x28 at (0, 0), use palette 0 and have no flips.
  - **Map 0**, at 0x18: the normal screen with the shop box. It uses 77 different tiles.
  - **Map 1**, at 0x720: the bottom rows 24-27 differ. The bar is one piece, `STAGE SELECT`, with no box. It uses 60 tiles.
  - Init 80091224 draws map 1 when `+0x227C == 1` and map 0 otherwise: `fn_8000ECB8(0x38, maps, 0 or 1, 0, 0)`.
- **Part 1, the font** (at 0xE28). Its header is `00000014 0138 0000 9114 0081 000009C8 0020 0400`:
  - 0x138 × 8 bytes = **78 4bpp tiles** at 0xE3C (the low nibble is the left pixel, as in all MM9 tiles);
  - then **one palette of 16 colours** at 0x17FC, loaded by `fn_800BAF48(font + 0xC, 0)` as BG row 0.

BG colours (RGB5551, as `rgb()` in `mm6_scene9.c`):

| Index | RGB5551 | Colour | Used for |
|---|---|---|---|
| 0 | (transparent) | the backdrop, black (`8038B2F8+0x26BC` = 0) | frame outlines, letter outlines, the STAGE/SELECT bar fill |
| 1 | `21FA` | blue (33,57,238) | the field |
| 2 | `3DFE` | light blue (57,189,255) | stripes, frame tubes, bolts |
| 3 | `0000` | black, opaque | the 32x32 frame interiors, the box interior |
| 4 | `FFFE` | white | letters, highlights |

Colours 5-15 are unused (0). Pixels are counted on map 0: 1 → 27669, 3 → 9620, 2 → 8628, 0 → 6516, 4 → 4911.

**No 8x8 tile of the map has more than 4 values, counting 0.** The exceptions are 16 tiles of the shop box (`0,1,2,3,4` and
`0,2,3,4`). Every 16x16 block outside the box uses at most `{0,1,2,4}`. The interiors are pure colour 3 and lie on 16-pixel
blocks.

Where things are, in MM9 tile rows and columns (map 0):

| Rows | What |
|---|---|
| 0 | plain blue |
| 1-6, 9-14, 17-22 | the three rows of frames. A frame is 6 rows × 7 columns, columns 2-8 / 12-18 / 22-28; bolts at its corners. The interior is rows 2-5 / 10-13 / 18-21, columns 4-7 / 14-17 / 24-27 |
| 3-4, 11-12, 19-20 | light-blue bands across the screen, behind the frames |
| 7-8, 15-16, 23-24 | the names, two lines: `CONCRETE` / `MAN` right-aligned (cols 2-9, then 6-8), etc. The centre column has no name. `SPLASH` / `WOMAN` is in the map |
| 25-26 | the bottom bar. `STAGE` (cols 3-7) on a black bar, the shop box (cols 12-19: a small frame with bolts and a black interior), `SELECT` (cols 23-28). Map 1: `STAGE SELECT`, centred, one bar |
| 27 | stripes |

### 1.3 CHR / sprite sets (Verified)

The BG tiles are loaded to layer `$38` by `fn_800E83A4(font, fn_8000EF20(0x38))`. The sprites come from **set 3** (frames
below) and **set $52** (mode banners), in `obj_dat.bin` (layouts, motions) and `obj_fnt.bin` (4bpp tiles, palettes). Set 3
has 253 tiles and **6 palettes of 16 colours** (192 bytes after the tiles). Its motions:

| Motion | Frame(s) | What | Palette row |
|---|---|---|---|
| 0 | 0 | the cursor on a cell: 4 pieces, tile 248 flipped, at (-24,-24) (16,-24) (-24,16) (16,16) from the cell centre. A white dot (colour 1 = `FFFE`) | 5 |
| 1-8 | 2-9 | portraits: Concrete, Jewel, Hornet, Tornado, Plug, Galaxy, Magma, Splash. 32x32 at (-16,-16). Magma (17 pieces) and Splash (18) stick out 8 px above the frame | 1 3 1 2 1 3 4 5 |
| 9 | 10 | the Dr. Wily **W** emblem (all eight beaten) | 5 |
| $0A-$12 | 11-19 | Mega Man's face: looking up-left, up, up-right, left, right, down-left, down, down-right, front (`$12`). 18 pieces each (overlapping) | 5 |
| $13 | 22, 23, 20, 21, 9 ticks each, looping | the shop icon: a little house with 1-3 arrows `>` that grow (6-7 pieces, MM9 y -8..+8) | 5 |
| $14 | 24 | the cursor on the shop box: 4 dots at (-32,-10) (24,-10) (-32,2) (24,2) | 5 |
| $15 | 1 | Proto Man's face | 0 |
| $16-$1E | 25-33 | Mega Man without the helmet, the same 9 directions | 5 |
| $1F | 34, 35, 36 (2 ticks each), then 1 | Proto Man's face, a glint on his visor | 5 |

Set $52 has 12 frames of a 96x8 white strip with black text: `HERO MODE` / `SUPERHERO MODE` in 6 languages (12 pieces each).

Colour counts:
- portraits: 6-10 colours each;
- Mega Man's face: 6 colours (white, light blue `3DFE`, blue `21FA`, black, skin `FEEA` / `FCCE`). The blue, light blue and
  white are exactly the BG's;
- the W emblem: 4 colours (white, light blue, blue, black);
- the shop icon: 3 colours (white, light blue, blue).

### 1.4 Palette animation

**None.** The run routine changes no colours. The only colour change is the **backdrop** (`8038B2F8+0x26BC`, the colour behind
all layers in `mm9_compositor.cpp` line 225): `0x7FFF` white or 0 black, in the flashes (section 6).

---

## 2. Boss order (Verified)

MM9's screen is a true 3x3. The cell order is the same as the remix's `k_mm9_stage` (`{7,4,1,3,-1,6,2,0,5}`, slot 0 = Magma):

| | Column 0 | Column 1 | Column 2 |
|---|---|---|---|
| Row 0 | Concrete (st08) | Jewel (st05) | Hornet (st02) |
| Row 1 | Tornado (st04) | Mega Man / W (castle) | Plug (st07) |
| Row 2 | Galaxy (st03) | Magma (st01) | Splash Woman (st06) |

MM9 has a fourth row: the shop box, cursor values 9-11, all at (128,208). It exists only with map 0. It is reached by DOWN
from row 2 or UP from row 0. The remix's 3x3 (`$04`/`$05`) has no such row. B already opens the shop, so the box is shown
**as decoration**: its animated icon tells that B opens the shop. It can also be used for the shop state of the centre icon
(section 9).

---

## 3. The cursor (Verified: 800D6360, and 80091530 step 2)

- **Graphic.** Four 8x8 sprites of one white dot (set 3 tile 248, flipped), over the four corner bolts of the frame (motion 0).
  On the shop box it is motion $14, with the dots at the box's bolts.
  - The decomp's C for 800D6360 has the test reversed. The code (`addc`/`subfe` at 800D6410) gives motion **0 for cursor < 9**
    and **$14 for cursor ≥ 9**.
- **Blinking.** `obj+0x16 = (obj+0x16 + 1) % 16`: shown while it is < 8, hidden 8 frames, a period of 16 frames. The counter
  is not reset on a move.
- **Moving.** Input `80319DA0+0x860` (new presses): 1 up, 2 down, 4 left, 8 right; `0x50` chooses (Inferred: A and +, by the
  title's note that `$40` is +).
  - LEFT/RIGHT wrap inside the row.
  - UP/DOWN wrap through 3 rows (Proto Man) or 4 rows (with the shop row).
  - In the shop row LEFT/RIGHT do nothing, UP goes to 7 (Magma) and DOWN to 1 (Jewel).
  - The cursor jumps; there is no slide. It starts on the centre (4).
- **Sound.** `SE_CURSOR` (sound id 0, `fn_800D5234(0)`), only when the cursor really moved.

---

## 4. The centre picture (Verified: 800D65CC)

The centre is drawn at (128,96). Its motion is chosen every frame:
- **All eight beaten** (`+A` set): motion 9, the **W** emblem.
- **Proto Man** (`+0x227C == 1`): motion $15 (his face). When the cursor changes he plays motion $1F (a 6-frame visor glint)
  once.
- **Mega Man**: `802807C0[cursor]`, or `802807CC[cursor]` with `+0x2247 & $20` (helmetless). He **looks toward the cursor**:
  - up-left for Concrete, up for Jewel, up-right for Hornet;
  - left, front (on himself), right;
  - down-left, down, down-right;
  - and down for the shop box.

The motion is only set again when it changes; each is a single frame, so the face switches instantly.

---

## 5. Beaten bosses (Verified: 800D649C, 80091530)

- **A beaten portrait is hidden**: `obj+0xA` bit 0 is cleared when beaten bit `80280770[i]` is set. The frame shows its black
  interior; the name stays. Beaten stages can still be chosen. They get no flash, only the fade, and go to scene 0 state 7
  (`0x700`) rather than the boss intro (scene 4). Inferred: straight into the stage again.
- **All eight beaten**:
  - On entry (init state 0) the run's step 1 flashes the backdrop for 64 frames before the song starts: black for 8 frames,
    white for 8, 4 white pulses (`(counter >> 3) & 1`, the counter going 63 → 1). No sound.
  - Then `+A = 1`: the centre becomes the **W**, and the centre can be chosen (scene 3, the castle map).
  - Entered by init state 1 with all beaten, `+A` is set at once: the W shows, with no flash. Inferred: coming back from the
    shop or the map.
  - Before all eight are beaten, choosing the centre does nothing (no sound).

---

## 6. Entering and choosing (Verified: 80091530; frame counts from the counters)

| Step | What |
|---|---|
| 0 | fade in: brightness +2 a frame to 32, **16 frames** |
| 1 | all beaten and not yet shown: the 64-frame flash (section 5). Then **`fn_800D5564(0)`: the song starts** |
| 2 | input (section 3). On a choice: `fn_800D56A4(0)` stops the song, then **SE_SELECT** (id 1). A boss not beaten: counter = 64, step 3. Beaten boss, centre or shop: counter = 0, step 4 |
| 3 | counter 64 → 16 (**48 frames**), flashing the backdrop every 8 frames: black 8, white 8, black, white, black, white (7). That is 3 white pulses |
| 4 | fade out: brightness -2 a frame, **16 frames**. The flash goes on while the counter lasts (one more black-white). At the end the backdrop goes back to black and the next scene starts |

What the flash looks like: only colour-0 pixels show the backdrop:
- the black outlines of the frames and letters;
- the STAGE/SELECT bars, so the bar letters (white on white) vanish for a moment.

The interiors (colour 3) and the portraits stay black and as they are. `select_flash.png` (section 10) shows it.

---

## 7. Music

`BGM_STAGESELECT` = song **0** (`include/game/sound.h`; brsar label in `rockman9.brsar`). It is started after the fade-in
(and after the all-beaten flash) and stopped on a choice. The remix already plays it on page 9 (`M9_STAGESELECT`,
`mm6_music.c` `mm6_music_select_page`). The sounds are `SE_CURSOR` (0) on a move and `SE_SELECT` (1) on a choice. They are
`SE9_CURSOR` / `SE9_SELECT` in `src/mm6_music9.h`, already played instead of MM6's `$32` / `$38` by `mm6_title.c:173`.

---

## 8. Existing remix code

| Part | Where | What it gives the look |
|---|---|---|
| Portraits | `mm6_select.c` `fit_mm9`, `k_mm9_boss`, `compose9`, `s_fit_mm9` | set 3 motions 1-8 (tiles `16(n+1)..`), palettes by `80280790`, fitted into BG1-3 at MM6's cell tiles (`k_cell_tile`, ids $80-$FF) plus overlay sprites ($A0-$CD) |
| True colours, in MM9's look | `mm6_sellook9_paint` (`mm6_sellook9.c`, called by `mm6_select_paint`) | since 2027-01-02, as MM10's page: the eight portraits, the centre's face and the W, every dot in the file's own colour, painted over the fitted tiles; they fade with the page; black dots stay the console's |
| True colours, looks off | `mm6_select_paint` (called by `mm6_view.c`) | repaints each portrait in MM9's RGB where exactly its fitted tiles are on screen, at MM6's fade level |
| Sprite-set reading | `mm6_enemies9x.c` `mm6_en9x_part`; `mm6_shop.c` `frame_sprites` / `motion_frame` (`mm6_shop_frame_sprites`, `mm6_shop_motion_frame`) | the cursor dots, the faces, the W, the shop icon, the banners |
| Picture → NES tiles | `mm6_intro9.c` `cut()` (exported `mm6_intro9_cut`), `map_dot` | dot picture → ≤256 deduplicated tiles + nametable + attributes; the same container format (maps `tile<<6`, 4bpp, palette after the tiles: `s_tiles + be16(s_tiles-16)*8`) |
| MM9 letters | `mm6_scene9.c` `mm6_s9_glyph` (`font_pal.bin`), as used by `mm6_wget9.c` | remix text (castle caption, the version menu) in MM9's own font |
| Colours | `mm6_select.h` `mm6_select_mm9_color` | RGB5551 → nearest NES colour |
| Song / sounds | `mm6_music.c`, `mm6_music9.c` | `M9_STAGESELECT`, `SE9_CURSOR`, `SE9_SELECT` |

A loader, `mm6_select9_load(dir)`, would read `st_sel00.bin` (6172 bytes, FNV `$73370089`) beside `st_start.bin`, as
`mm6_intro9_load` does.

**Which model to run on.** This is the select page itself, not a scene, so the look belongs in `mm6_select.c`'s
`draw_page` / `inject_sprites` path. It should build its picture the way **`mm6_intro9.c` does (NES tiles)**, not the way
`mm6_scene9.c` does: scene9 paints a 256x224 picture over the presented frame with MM6's screen off, and here MM6's
sprites, menu and fade must keep working.

---

## 9. Drawing it over MM6's select: problems and solutions

### 9.1 Vertical place: 16 lines lower, not 8

`mm6_intro9.c` puts MM9's 224 lines 8 lower. Here use **TOP = 16**. Then:
- the interiors are at NES rows 4-7 / 12-15 / 20-23 and columns 4-7 / 14-17 / 24-27. These are exactly MM6's cells, which
  `portrait_on`, `set_block_palette`, `draw_page` and the fit all assume;
- they lie on 16-pixel attribute blocks (with TOP = 8 every portrait would straddle three attribute rows);
- the names are on NES rows 9-10 / 17-18 / 25-26, which are `name_row`;
- the cursor centres are NES (48|128|208, 48|112|176), which are MM6's cursor object `$0486/$04CB` values from
  `F21C`/`F21F` + 1 (the NES sprite y offset);
- the bottom bar is on NES rows 27-28, and MM9 row 27 (stripes) on 29 (lines 232-239).

NES rows 0-1 have nothing of MM9: fill them with MM9 row 0 (plain blue). The remix's page arrows at y 16 then sit on plain
blue. MM9 has no title at the top (its title is `STAGE SELECT` in the bar); the remix's `MEGA MAN 9` stands there between the
arrows, as on every other page (issue 58; it was left out at first). Checked in `nes_top16_grid.png`: MM6's cells (red) and cursor positions (yellow) are drawn over the TOP=16
render.

### 9.2 BG colours and tiles

- **BG palette 0** = `$0F | blue | light blue | white`, from `mm6_select_mm9_color(0x21FA, 0x3DFE, 0xFFFE)`. The exact NES
  numbers were not computed here; uncertain: about `$12`/`$11`, `$21`/`$2C`, `$30`/`$20`. MM9 colours 0 and 3 both become
  the NES colour 0 (black), since every map tile but the box's has at most `{0,1,2,4}` or `{3}`. MM9's map then needs only BG0.
- **The shop box** (16 tiles with 4 colours + 0): its colours 0 and 3 are both black outside a flash, so map both to NES 0.
  Nothing is lost except during the flash.
- **Portraits**: keep `s_fit_mm9` at the cell tiles $80-$FF with their block palettes BG1-3, and `mm6_select_paint` for the
  true colours. Nothing changes there, thanks to 9.1.
- **Mega Man's face / Proto Man / the W at the centre** (rows 12-15, columns 14-17, ids today MM6's $4C-$7F):
  - Its blue, light blue, white and black are BG0's own colours, so the BG part fits BG0.
  - The skin (2 colours, `FEEA`/`FCCE`) goes on an **overlay sprite in one sprite palette** (black, skin, skin shadow). This
    is what MM6 does for its own face (object `$4E`, sprite palette 1 = skin).
  - On each cursor move, rewrite the 16 centre tiles (`cyc_mod_chr_poke`, as `draw_page` does for portraits) and the overlay.
  - The W needs no overlay. Proto Man's face (7 colours: yellow, red, grey) needs the same fit as a portrait, or BG0 plus a
    sprite overlay.
  - Extend `mm6_select_paint` to repaint the centre in true colours too. `centre_on_screen()` compares MM6's own centre ids,
    so it must learn the new ones.
- **The tile budget.**
  - MM9's map is 77 tiles (with the box). The portraits are 128 (fixed at $80-$FF). The centre is 16.
  - Rendered here: map 0 with all portraits, the face and the shop icon makes **229** unique 8x8 tiles in 256x240 (RGB
    patterns, so the NES count can only be lower). The Hero banner raises this to 251; Proto Man's map gives 206; all
    beaten gives 99.
  - With the portraits at $80-$FF, the map plus the face needs about 93 of the 128 ids $00-$7F. That does **not** leave room
    for MM6's font ($10, $20-$44 = 38 tiles).
  - So, on this page:
    1. Cut MM9's map (and the centre) into $00-$7F with `mm6_intro9_cut`-style deduplication: a tile-0 fallback over 128,
       the picture's tiles placed after the reserved ones.
    2. Write the remix's own text (the castle caption under the centre, rows 17-18; the version menu) in **MM9's letters**
       from `font_pal.bin` (`mm6_s9_glyph`) into the picture before the cut. This is what `mm6_wget9.c` does.
  - The version menu covers the middle row (`MENU_ROW` 11-19), so 3 portraits and the face (64 tiles) go away while it is
    open, which leaves room for its text.
- **CHR restore.** The cut overwrites BG CHR $000-$7FF. `draw_page` restores only $800-$FFF (`s_mm6_tiles`) when going to
  MM6's page. Keep a copy of $000-$7FF too (MM6's font and frame), taken when the select opens, as `S.nametable` is.

### 9.3 Sprites (8 per line, CHR)

| Sprite | Count | Per line | Palette | Place (NES) |
|---|---|---|---|---|
| Cursor dots | 4 × 1 tile (one CHR tile, flipped) | 2 | one: white (any palette with `$30`/`$20`) | cell centre ±, y + 16 - 1 |
| Shop icon (map 0 only) | 6-7 | ≤ 4 | one: white, light blue, blue (= BG0's) | (128, 224); frames 22, 23, 20, 21, 9 frames each |
| Face skin overlay | ≤ 16 tiles (fewer: only the skin) | ≤ 4 | one: black, skin, skin shadow | centre |
| Magma's flame / Splash's fin above the frame (left out today: tiles 244, 252) | 2-4 | 2 | the fit's sprite palette or its own | over the frame's top edge |
| Fit overlays (`s_fit_mm9.sprite`) | as today | budgeted by `CURSOR_PER_LINE` | as today | as today |
| Page arrows | 2 | 2 | 2 | y 16 |

The worst line is the middle row: 2 dots + 4 skin + the fit's overlays. That is within 8 if `CURSOR_PER_LINE` stays 2 and
the face overlay is counted as the MM6 face's was (`k_sel_face_lines`). Proto's face, if it needs more, can take turns as
`mm6_intro9.c boss()` does (it rotates the first OAM entry each frame).

**MM6's own cursor must go.** It is object slot 0, anim `$99`: 6 sprites, tiles `$3F` and `$07`/`$08`. Its position
(`$0486`/`$04CB`) is still the right place, so read it and draw the 4 dots there, blinking 8/8 with MM6's frame counter
`$F3` or a counter of our own. Two ways:
1. Hook MM6's sprite drawing and write OAM ourselves, as `mm6_intro9.c` does at 3F:E1E1.
2. Clear the cursor's OAM entries in `inject_sprites` before adding ours.

Either way, MM6's face object (`$4E`, slot `$0E`) is replaced by ours. Uncertain: whether 3F:E1E1 is the select's sprite
routine as it is the intro loop's. Check it.

**Sprite CHR**: the fit uses $A0-$CD and the arrows $CE-$CF. The look needs about 25 more tiles (1 dot, about 6 shop, about
16 skin, about 4 overhang). MM6's select sprite tiles in use on this page are the cursor ($3F, $07, $08) and the face
($00-$06). Those are not needed while this page shows, but are needed on the other pages. So use $00-$1F for the look and
restore MM6's sprite CHR there when leaving the page. Uncertain: which of $D0-$FF MM6 leaves free on the select was not
checked; it would be the cleaner place.

### 9.4 The flashes (backdrop)

MM9 flashes only colour-0 pixels. On the NES the backdrop `$3F00` is shared by all four BG palettes and the portraits' black,
so writing white there (MM6's palette buffer `$0360` + `$46`, as MM6's own all-beaten flash writes `$0370`) also whitens:
- the interiors;
- beaten cells;
- the portraits' dark parts;
- the face's outline.

Solutions:
1. Accept this on the NES picture.
2. Better: have `mm6_select_paint` repaint the interiors black (and the portraits and face in their colours) during the
   flash. The presented picture then matches MM9's, and the paint is already there for the portraits.
3. Alternative for the NES picture only: draw MM9's colour 3 (the interiors) with a non-zero index in a palette that has
   black. This costs a colour in BG1-3, which the portraits need. Not recommended.

**Timing in the remix.** MM6 chooses at F16D: sound `$38`, `STA $51`, sound `$33`, fade CA3D (about 4 steps). MM9 needs 48
frames of flash before its 16-frame fade.
- For the choice: hold the select loop for 48 frames, flashing every 8, before MM6's fade starts. Either push a return
  address as `mm6_intro9.c` does at 3C:80C5, or delay where `mm6_select.c` already handles the choice
  (`on_input`/`playable`). Then let MM6's fade run, and keep flashing through it while the counter lasts.
- No flash for a beaten boss, the castle or Endless: MM9 flashes only for a boss not yet beaten.
- The all-beaten entry flash (64 frames, 4 white pulses, before the song) goes on the page's first frames when
  `mm6_bosses_beaten9() == 0xFF`, once per opening of the select. MM9 skips it when coming back from the shop or map.
- After it the centre shows the W (`mm6_wily9_unlocked()`).

### 9.5 Other points

- **No PPU split, no scroll, no mirroring problem.** MM9's picture is static and one screen. The select uses one nametable
  (`$2000`), as `cut()`'s single 32x30 screen assumes.
- **Map 0 or map 1.** Map 1 (`STAGE SELECT`, no box) goes with Proto Man (`mm6_char_proto()`), as MM9 does, and also when
  MM9's shop is not there (`!mm6_shop_ready()`). Otherwise use map 0 with the animated icon.
- **The centre-icon cycle** (SELECT on the centre: Mega → Proto → shop). Show MM9's own Proto Man face (motion $15, glint $1F
  on moves) instead of the PixelLab `k_icon_proto_face`. A suggestion for the shop state: Mega Man's face with the cursor
  dots blinking on the **shop box** (motion $14 at (128,224)) instead of the centre. That is MM9's own way of saying "the
  shop is chosen". These are choices for the user.
- **Hero / Superhero.** MM9 shows the banner (set $52 frame `802807D8[mode-1][language]`) at (128,128), under the centre, for
  the mode being played. It is 12 sprites on one line, too many for sprites. Put it into the BG picture instead, 4 px lower
  so it sits on NES row 18 (its MM9 y 124-131 is not tile-aligned). It is white with black text: BG0. Show it for
  `mm6_crossover_mm9_mode()` 1/2, or leave it out, since the remix asks the version in its menu. That is the user's choice.
- **The castle cell.** MM9 shows only the W, with no caption. The remix writes `DR.WILY` / `CASTLE` / `CLEAR` on rows 17-18;
  if kept, write it in MM9's letters (9.2).
- **Beaten cells.** As MM9: an empty black interior, with no small Mega Man face (today's `$98`/`$97` sprites in
  `inject_sprites`).
- **Language.** Use `st_sel00.bin` (English). The other languages differ only in the letters.
- **PAL.** Not checked. No `VIGetTvFormat` call was seen in 80091224/80091530.

---

## 10. Reference pictures (renders from the files, not captures)

`~/mm9-select-test/sel/ref/mm9/`, made with the scratch scripts `bg.py`, `spr.py` and `compose.py` (not kept in the repo):
- `select_centre.png`: the cursor on the centre, the face to the front.
- `select_jewel.png`: the cursor on Jewel Man, the face looking up.
- `select_galaxy_beaten2.png`: Magma Man and Galaxy Man beaten (empty frames), with the cursor on Galaxy Man.
- `select_shopbox.png`: the cursor on the shop box.
- `select_proto.png`: map 1 and Proto Man's face.
- `select_allbeaten.png`: the W emblem.
- `select_hero.png`: the HERO MODE banner.
- `select_hair.png`: the helmetless face.
- `select_flash.png`: a white backdrop frame of the choice flash.
- `nes_top16_grid.png`: the picture 16 lines lower, with MM6's cells (red) and cursor positions (yellow).

`select_centre.png` and `select_jewel.png` match the real frame in `MegaMan9Recomp/docs/images/mega-man-9-running.png`.

---

## 11. Open questions

1. What `+0x227C` (1 = Proto Man?) and `+0x2247 & $20` (helmetless?) really are: inferred from the pictures they choose.
2. What init state 1 is used for, which skips the all-beaten flash.
3. Whether scene 5 is the shop, and what scene 0 state 7 does for a beaten boss: likely the stage without its intro.
4. The exact NES colours for `21FA`/`3DFE`/`FFFE`, through `mm6_select_mm9_color`.
5. Which sprite tiles MM6 leaves free on the select, and whether 3F:E1E1 is the select's sprite routine.
6. Nothing was watched in a running MM9: the frame counts come from the counters.

---

## 12. The look as built (`src/mm6_sellook9.c`, 2026-12-21)

The page is a look of the select-look host (`src/mm6_sellook.h`), not a change to `mm6_select.c`'s fit: the look owns the
whole pattern memory while it is up, so none of section 9.2's "$80-$FF stay MM6's fit" applies.

- **Files.** `st_sel00.bin` is read by `mm6_scene9_load` (beside its other files, but on its own: without it only this page
  keeps MM6's frame) and handed out by `mm6_scene9_select_file`. Set 3 and the letters as in section 8. Nothing of MM9 is in
  the repository: the look keeps only the indices (which motion, which colour row, which cell), as `mm6_select.c`'s
  `k_mm9_boss` does.
- **Placement.** TOP = 16 (9.1). NES lines 0-15 repeat MM9's row 0 (plain blue); the page arrows sit there.
- **BG.** Palette 0 = MM9's colours 1, 2, 4 (blue, light blue, white) through `mm6_select_mm9_color`; MM9's colours 0 and 3
  are both the backdrop. Pattern ids: 0 black (also the version menu's `black` / `blank`), 1-16 the centre (rewritten with
  `cyc_mod_chr_poke` when it changes), then the picture deduplicated (223 tiles with the shop box, 203 without), then
  font_pal.bin's letters white on black for the version menu (the menu's own letters first: all of them fit, 33 with the
  shop box).
- **Portraits** (fitted once, `fit()`): the eight motions drawn from their pieces (first piece on top) in NES colours; BG
  palettes 1-3 by k-means over the 32 16x16 blocks (seeded by the worst-drawn block); sprite palette 0 is BG 0's three
  (cursor, shop icon, arrows), 1 the face's skin plus one free colour, 2-3 free; each the one that gains most. Overlay sprites
  by gain within 8 a line (the dots, the face's skin and the shop icon counted) and 60 in all: 34 overlays. What sticks out of
  the frames (Magma's and Splash's tops) is 3 sprites.
- **Centre.** Mega Man's 9 faces (motion $0A + direction; front on the centre) in BG palette 0 with the skin as up to 12
  sprites in sprite palette 1; the W (motion 9) once the centre is open (after the 64-frame entry flash); nothing while the
  remix paints the Proto Man / shop icon (`icon_x/y` = 112, 96).
- **Title.** `MEGA MAN 9` at the top, on line 16 between the page arrows, in font_pal.bin's letters (issue 58). The bar keeps
  MM9's own `STAGE [shop box] SELECT` (it read `MEGA MAN [shop box] 9` before). 248 of 256 BG tiles are used with Proto Man's map.
- **Cursor.** Motion 0's four dots on MM6's cursor cell, 8 on / 8 off from the page's frame count. `SE9_CURSOR` on a move is
  played by the look itself (its id is 0, which `SelLook.move_sfx` reads as "none").
- **Choosing.** `SE9_SELECT`, `mm6_music9_stop()`; a boss not beaten: backdrop white at frames 8-15, 24-31, 40-47; then 16
  frames of fade (4 NES steps of $10) with the flash going on (white at 56-63); beaten bosses and the castle: the fade only.
  Then MM6's own choice and fade.
- **Differences from MM9.** The NES backdrop is shared, so the flashes whiten the black frame insides and the portraits' black
  too (MM9 flashes only the outlines and bars). The portraits are NES colours (3 BG palettes for 8 portraits, plus overlays):
  Magma Man's red and the oranges come out browner/yellower than MM9's. `21FA` becomes NES $12, which this emulator shows a
  little violet (its $11 would look nearer). No HERO / SUPERHERO banner (the remix asks the version in its menu). Proto Man's
  centre is the remix's painted icon (the user's rule), not MM9's own face.
- **QA.** `MM6_SELLOOK9_BEATEN=<cell mask, hex>` shows those cells beaten (the look only); `MM6_WILY9_OPEN=1` opens the
  centre; `MM6_SELLOOK_DEBUG=1` prints the fit and the tile counts.
