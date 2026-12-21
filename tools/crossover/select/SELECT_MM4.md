# MM4's stage-select screen: notes for the MM4 page look

Research for the remix's "each select page looks like its own game" (branch `crossover/select-look`).
Game: Mega Man 4 (USA), the player's ROM is Rev 1. All addresses are MM4 CPU addresses in **bank $39**
(runs at $8000) unless another bank is named. ROM file offset of bank $39 address A is
`0x10 + 0x39*0x2000 + (A & 0x1FFF)` (= `0x72010 + (A - $8000)`). Every table I quote below was checked
against the Rev 1 ROM and matches the disassembly (`mm4/src/bank39.asm`).

Reference screenshots (standalone MM4 port, `MegaMan4NESRecomp/build/MegaMan4Recomp`, headless) are in
`~/mm9-select-test/sel/ref/mm4/`:

| file | what |
|---|---|
| `select.png`, `select_3x.png` | the screen on a new game (nothing beaten); 3x copy |
| `select_cursor_skull.png` | cursor on Skull Man (top right), visible phase |
| `cursor_blink_crops.png` | 24 consecutive frames, centre cell then Skull cell: the 8-on / 8-off blink |
| `beaten_flash.png`, `beaten_flash_big.png` | all 8 beaten: a white frame of the backdrop flash, emblem still up |
| `beaten_all.png` | all 8 beaten after the flash: empty cells, Dr. Cossack's face in the centre |
| `beaten_entry_contact.png` | every 4th frame from fade-in through the flash to the face |
| `chr_set10.png`, `chr_rowF.png` | the screen's CHR (visual set $10), BG left / sprites right |
| `route_in.txt` | the `--input` file (START at 300/600/900, RIGHT 1100, UP 1110) |

How: `NESRECOMP_NO_LAUNCHER=1 SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy ./MegaMan4Recomp ROM --no-save
--input route_in.txt --frames 1200 --shot-every 25 --screenshot out/s.png`. The select is fully up at
about frame 966. For "all beaten" I saved a state at frame 880 (`--save-state 880:a.cycstate`), set CPU RAM
`$A9` (bosses_beaten) to `$FF` in the state file (the 2 KB RAM block is stored raw; no checksum over it),
and replayed with `--load-state`.

---

## 1. Layout

### The screen as it appears

One nametable ($2000), no scroll, no split, BG pattern table $0000, sprites $1000 (8x8). PPUMASK
clips the left 8 px (the column shows the backdrop: black, white during the flash).

- **Background**: blue (BG palette 0 colour 3 = `$11`, tile `$10` = solid colour 3) over the whole
  screen, with three horizontal grey/white **stripe bands** across the screen, each 4 tiles high, at rows
  4-7, 12-15 and 20-23 (tiles `$03`, `$13`, `$04`, `$14`, one per row, all palette 0), passing *behind*
  the frames (the bands are only drawn in the gaps between frames, cols 0-2, 9-12, 19-22, 29-31).
- **Title** "PRESS  START": row 2, cols 10-21 (`$8F 91 84 92 92 10 10 92 93 80 91 93`, two blank tiles
  between the words). Static, no blinking.
- **Frames**: 3x3 grey metal frames, 6x6 tiles each, at rows 3-8 / 11-16 / 19-24, cols 3-8 / 13-18 /
  23-28, palette 0. Frame tiles: top `05 06 D2 D3 D4 07`, left `15 DA DA D9`, right `D7 DA DA D8`, bottom
  `16 D5 D2 D3 D6 17`.
- **Cell interiors** (the portrait): 4x4 tiles at rows 4 / 12 / 20, cols 4 / 14 / 24. **This is exactly
  MM6's select geometry** (MM6_SELECT_NOTES.md: frames rows 3-8/11-16/19-24, cols 3-8/13-18/23-28,
  interiors at the same places). MM6's screen descends from MM4's.
- **Names**: two lines under each frame, rows 9-10 / 17-18 / 25-26; "MAN" on the second line at cols
  6-8 / 16-18 / 26-28; first line left-ish (RING cols 3-6, PHARAOH cols 2-8, BRIGHT cols 23-28 ...).
  The centre cell has no name (rows 17-18 cols 11-20 blank).
- Rows 0-1 and 27-29 are plain blue.

Font (BG): `A`-`Z` = `$80`-`$99`; blank = `$10` (the blue fill, so letters sit on blue: glyph background
is colour 3). Digits are at `$F0`.. followed by a `.` (row F of `chr_set10.png`; I read them as `1`-`9`
at `$F0`-`$F8` and `.` at `$F9`, **uncertain** whether `$F0` is a narrow `0`). Letters are colour 1
(white `$30`) on colour 3.

Cell table (cell = row-major 3x3 index, same as the remix's):

| cell | boss (MM4 stage) | interior NT | interior tile ids (rows top..bottom) | BG pal | mugshot sprites (list, count) |
|---|---|---|---|---|---|
| 0 | Ring (4) | $2084 | `08-0B 18-1B 28-2B 38-3B` | 3 | $8BEB, 7 |
| 1 | Dive (6) | $208E | `A4-A7 B4-B7 A8-AB B8-BB` | 0 | $8C11, 7 |
| 2 | Skull (7) | $2098 | `68-6B 78-7B 6C-6F 7C-7F` | 0 | $8C2E, 4 |
| 3 | Pharaoh (3) | $2184 | `20-23 30-33 40-43 70-73` | 1 | $8BE2, 2 |
| 4 | centre: "Dr." emblem | $218E | `DC-DF E0-E3 E4-E7 E8-EB` | 3 | none |
| 5 | Bright (0) | $2198 | `0C 0D 0E 00 / 1C-1F / 2C-2F / 3C-3F` | 3 | $8B63, 11 |
| 6 | Toad (1) | $2284 | `A0-A3 B0-B3 9B 65 66 67 / 9C 75 76 77` | 2 | $8B90, 10 |
| 7 | Drill (2) | $228E | `00 00 00 00 / C1 9D 9E 9F / AC-AF / BC-BF` | 3 | $8BB9, 10 |
| 8 | Dust (5) | $2298 | `24 00 00 27 / 34-37 / 44-47 / 74 00 25 26` | 0 | $8C08, 2 |

Attributes (palette per 16x16 block; everything not listed is palette 0): Ring 3, Pharaoh 1, centre 3,
Bright 3, Toad 2, Drill 3 (each a whole 2x2-block cell interior). Dive, Skull and Dust use palette 0 plus
sprites. The frames, stripes, title and names are all palette 0.

### The full-screen picture's source

`L_8495` (menu screen drawer) with `$10` = screen id **2** and `$2A` = **0**:
- pseudo-stage `$884E[2]` = **`$10`** -> `stage_id`; its data bank is `$10 | $20` = **bank $30** mapped at
  $A000 (and the visual set is `$10`, see CHR);
- the nametable is the stage's **screen `$2A` = 0**, streamed one 8-px column per frame for 32 frames by
  `nametable_write_setup` (fixed bank $CFB1), while the palette is still black (invisible).

Format (MM4's ordinary stage layout; the remix already decodes it in `mm6_scene4.c` `m4_nt_column`,
`layout_ptr`, `decode_metatiles`):
- layout pointer: `$A900 + bank30[$B500 + screen] * 64` -> for screen 0: **bank $30 $A900** (file
  0x60910), 64 bytes = 8x8 groups (32x32 px), row-major;
- group id g -> 4 metatile ids at `$A500 + g*4` (TL, TR, BL, BR);
- metatile m -> tiles `$A000+m` (TL), `$A100+m` (TR), `$A200+m` (BL), `$A300+m` (BR), palette `$A400+m & 3`.
- 30 rows are written (the last group row is half used).
Decoded: 175 distinct BG tiles in use.

### Overlays drawn on top of the streamed picture

- **Beaten-boss blanking** (`L_8518`-`L_855E`): template `$8C4F` (4 write-buffer records `[hi lo 03
  00 00 00 00]`, `$FF` end); for each beaten boss b (bit b of `$A9`), the records get PPU hi `$8C74[b]`
  and lo `$8C6C[b]` (+$20 per row), i.e. the 4x4 interior is filled with tile `$00` (all colour 0 = the
  black backdrop). One NMI flush per beaten boss (`frame_wait`), so 0-8 extra frames, under black.
  (The disassembly's comment calls `$8C74` "blank tiles": it is the PPU address high byte.)
  Addresses by MM4 boss number 0-7: `$2198 $2284 $228E $2184 $2084 $2298 $208E $2098`.
- **Mugshot sprites** for each *unbeaten* boss: list pointer `$8C3F[b]` / `$8C47[b]`, records
  `Y tile attr X`, `$FF` end, appended to OAM after the screen's base list. 53 sprites in all.
- **Base OAM list** for screen 2: `$8856[2]`/`$885A[2]` -> **`$88BF`**: the 6 cursor sprites on the centre
  cell (see 3), `$FF` end.
- **Centre face patch** (all beaten only, section 5): write-buffer records at `$887D`.

### CHR

CHR RAM. `stage_init_visuals` (fixed $DA05) with X = `$10` (the visual set = the pseudo-stage; the CAPCOM
screen alone overrides it with `$55`). Visual-set pointer: bank $28 `$B800+X` lo / `$B870+X` hi ->
**bank $28 $BAE8**. No palette bytes; four copy records `(bank, pages, src hi, dst hi)`, source address
mapped as bank + (src-$8000)/$2000:

| record | source | file offset | CHR | tiles |
|---|---|---|---|---|
| `12 10 B0 00` | bank $13 $B000-$BFFF | 0x27010 | $0000-$0FFF | all 256 BG tiles |
| `04 02 90 10` | bank $04 $9000-$91FF | 0x09010 | $1000-$11FF | sprite $00-$1F |
| `04 02 96 12` | bank $04 $9600-$97FF | 0x09610 | $1200-$13FF | sprite $20-$3F |
| `02 01 B8 14` | bank $03 $B800-$B8FF | 0x07810 | $1400-$14FF | sprite $40-$4F |

Sprite tiles used on the screen: mugshots `$00-$11, $18-$19, $22-$42` (53 sprites, 53 distinct tiles), cursor `$12` (corner), `$13` (edge), `$14` (lower corner), `$15` (blank, the cursor's hidden
phase), the Cossack face `$1A-$21`. All within `$1000-$142F`.

### Palettes

`$872E + 2*32` = **`$876E`** (file 0x7277E), copied to the fade target `$0620` and faded in:

```
BG  0: 0F 30 10 11   frames, stripes, text, blue field (colour 3), Dive/Skull/Dust
BG  1: 0F 27 26 30   Pharaoh; the Cossack face (after the reveal)
BG  2: 0F 29 30 19   Toad
BG  3: 0F 37 26 16   Ring, Bright, Drill, the "Dr." emblem
SPR 0: 0F 37 10 20   cursor (cream $37 highlight), Bright/Drill/Ring overlays
SPR 1: 0F 28 37 19   Toad overlay, Cossack face sprites
SPR 2: 0F 37 27 19   Pharaoh, Skull overlays
SPR 3: 0F 37 27 2C   Dust, Dive overlays
```

**No palette cycling.** `L_85AD` zeroes the palette-animation slots (`$06F0-$06F3`) and the select loop
(`L_80B7`) runs only the cursor. The only palette changes are the fade in/out and the all-beaten
backdrop flash (section 5).

## 2. Boss order

MM4's grid (`$8870`, cell -> stage, row-major): `04 06 07 / 03 08 00 / 01 02 05` =
Ring Dive Skull / Pharaoh [centre] Bright / Toad Drill Dust. The remix's `k_mm4_stage` in
`src/mm6_select.c` (`{20,22,23,19,-1,16,17,18,21}`, MM4 stage = k-16) is **the same order**. It is a
true 3x3 grid on the same cells as MM6's, so MM4's nametable can be used as is, names included.

## 3. The cursor

- **Graphic**: 6 sprites, sprite palette 0 (`0F 37 10 20`), front priority, laid **over the frame**:
  top-left corner `$12`, top edge `$13`, top-right `$12` H-flipped, bottom-left `$14`, bottom edge `$13`
  (not flipped), bottom-right `$14` H-flipped. They redraw the frame's corner pieces and middle bolts
  in cream (`$37`), so the chosen frame's corners light up (`select_cursor_skull.png`).
- **Position** (`L_8281`): cell index i = column + row*3 (`$10` col 0-2, `$11` row 0/3/6). Top sprites
  at OAM Y `$885E[i]` (`17 17 17 57 57 57 97 97 97`), bottom ones at that +$28; X `$8867[i]`
  (`19 69 B9` per column) for the left pair, +$13 the middle, +$26 the right. On screen: the frame's
  row 3 and row 8 tiles of the cell (y = 24..31 and 64..71 for the top row), x = 25 / 44 / 63 for the
  top-left cell.
- **Blink**: every frame, `frame_counter ($92) & 8` set -> the tiles above (`$88C0`, `$88C4` ... `$88D4`,
  i.e. bytes inside the `$88BF` list); clear -> all six get tile `$15` (blank). **8 frames on, 8 off**,
  phase from the free-running NMI counter: a move does *not* restart it (measured: after a move the
  cursor can stay hidden up to 8 frames). Before the first loop frame (and during the reveal flash) the
  list's visible tiles show.
- **Start**: centre cell (col 1, row 3), placed by the `$88BF` list.
- **Moves** (`L_8237`, new presses): LEFT/RIGHT are checked first; if either is pressed, UP/DOWN are
  ignored that frame (no diagonals; RIGHT wins over LEFT). Both axes **wrap** (col 2 -> 0, 0 -> 2;
  row 6 -> 0, 0 -> 6). The centre cell can hold the cursor.
- **Sound**: `$2E` (cursor blip) on every move, wraps included.
- The remix keeps MM6's logic (`$04`/`$05`, diagonals allowed, page change at the edges): the look should
  only draw MM4's six sprites from `$04`/`$05` (i = col + 3*row with MM6's row 0-2) and use the tables
  above, blink with any free-running counter `& 8`.

## 4. The centre picture

- **Not a face that follows the cursor.** Until all 8 Robot Masters are beaten the centre cell shows a
  static BG emblem: a red star, a cream crescent "C" and "Dr." (Dr. Cossack's mark): tiles `$DC-$EB`,
  BG palette 3 (`0F 37 26 16`), colour 0 = black backdrop. Part of the streamed nametable; no sprites,
  no animation.
- After all 8: Dr. Cossack's face replaces it (section 5). MM4 has no later picture: the face stays
  for the rest of the game (the remix's state 2 "cleared" = the face too; there is no MM4 original).

## 5. Beaten bosses, and all eight beaten

- **A beaten boss**: its cell interior becomes 16 tiles of `$00` (pure backdrop black) and its mugshot
  sprites are not drawn. The frame and the name stay. No marker, no Mega Man face (unlike MM6/the
  remix's current small face sprites `$97/$98`). See `beaten_all.png`.
- **All 8 beaten** (`$A9 == $FF`; `L_82FF`, called once after the screen is up, *every time* the select
  opens with all 8 beaten):
  1. **Backdrop flash, 40 frames**: each frame sprite palette 0 colour 0 (`$0610`) <- `$889F[(t>>2)&1]`
     (`$20` white, `$0F` black; t = `entity_tick` from 0), whole palette marked dirty. Because MM4's NMI
     uploads 32 bytes in order, `$3F10` lands last on its mirror `$3F00`: the **backdrop** flashes, i.e.
     every colour-0 pixel: the empty cell interiors, the emblem's black background, the clipped left
     column. The blue field and stripes do not flash (they are colours 1-3). White first: 4 white /
     4 black, 5 times (measured: frames 977-1016 in my run). The cursor does not blink meanwhile.
  2. **Face sprites**: 32 bytes `$88D8-$88F7` -> OAM `$0220-$023F`: 8 sprites, sprite palette 1, tiles
     `$1A-$21` at (Y,X) `5F,78 5F,80 67,78 67,80 6F,74 6F,7C 77,84 77,78`.
  3. **NT patch** `$887D` -> write buffer, flushed the next NMI: rows 12-15 cols 14-17 <- `$C2-$C5`,
     `$C6-$C9`, `$CA-$CD`, `$CE-$D1`, and attribute bytes `$23DB` <- `$44`, `$23DC` <- `$11` (the cell's
     four blocks -> BG palette 1 `0F 27 26 30`; the frame blocks sharing those bytes stay 0). 
  4. The backdrop is left at `$0F` (the last flash value is black). The face is up 1-2 frames after the
     flash ends (measured ~frame 1018; the remix's existing model uses t = 44).
- The centre then becomes selectable (the castle). A/START on it while locked does nothing (no sound).

## 6. Entering the screen and choosing a stage

Entering (`L_809D` -> `L_8495`, from GAME START / a password / after a stage):
1. `palette_fade_out` of whatever was on screen ($C457: subtract $10, $20, $30, $40, **4 frames a
   step**), OAM cleared, one frame.
2. Rendering off, CHR upload (set $10), rendering on; game state reset (`L_85AD`: no split, scroll 0).
3. Nametable streamed in 32 frames (invisible: palette black), the fade target set to `$876E`, the
   cursor list + mugshots into OAM, the beaten cells blanked (1 frame each).
4. **Music `$8879[2]` = `$10` queued**, one frame, then `palette_fade_in` ($C451: subtract $30, $20,
   $10, 0, **4 frames a step**). No other sound, no flash (unless all 8 are beaten: section 5).
5. Cursor at the centre, `entity_tick` = 0, the reveal if all beaten, then the input loop.

Choosing (`L_80D2`): A or START. Empty / locked centre: nothing. Otherwise sound **`$2A`** (confirm
jingle), then `L_8F93` (boss intro) begins with `palette_fade_out` (16 frames) and `oam_clear`. No
flashing of the chosen portrait; the cursor stays frozen in whatever blink phase it had. The centre
goes to `L_80FE` (castle map), which also starts with a fade out.

## 7. Music

Select song: **MM4 sound id `$10`** (`$8879[2]`; the screen's table `F0 12 10 F0` per screen id). The
remix already plays it on the MM4 page (`src/mm6_music.c` `k_sel_track[4] = 0x10`, `[SEL]`).
Sounds: `$2E` cursor move, `$2A` confirm (DATA_REFERENCE.md calls `$10` unnamed; it is the select theme).

## 8. Existing remix code

- `src/mm6_scene4.c` (C4, the Q4 model, `mm6_scene4_int.h`):
  - `m4_visuals(x)` = `stage_init_visuals`: loads visual set `$10` into `Q4.chr` (8 KB);
  - `m4_nt_column()`, `layout_ptr()`, `decode_metatiles()`, `m4_menu_reset()` (`L_85AD`): stream the
    select's nametable (`Z_STAGE` $22 = `$10`, `Z_SCREEN` $2A = 0, `Z_COL` $24 = 0..31) into `Q4.ciram`;
  - `build_pics()` **already builds the whole select screen** (CHR + NT, borrowing Q4 and restoring it)
    to cut out the emblem and the face; `A_SEL_PAL` $872E, `A_MENU_STAGE` $884E, `A_FACE_OAM` $88D7,
    `A_FACE_NT` $887D, `A_FLASH` $889F are named there;
  - `pic_draw()` / `mm6_scene4_centre_draw(state)` repaint the emblem / face into **MM6's** centre tile
    ids (`mm6_select_centre_ids`) with MM6's page palettes; `centre_restore()` puts MM6's back;
    `mm6_scene4_reveal_frame(t)` plays the 40-frame flash on MM6's `$0360/$0370` and draws the face at
    t = 44; `mm6_scene4_centre_sprites()` hides MM6's centre face sprites (tiles 0-6) on page 4.
  - `frame_end()` / `present()` show a Q4 scene full screen (OAM, palette, CHR, CIRAM, scroll).
- `src/mm6_title4.c` and `src/mm6_wget4.c`: whole-screen MM4 looks on Q4 (models for a full takeover;
  `mm6_wget4.c` has `title_glyph()` to borrow glyphs from another visual set).
- `src/mm6_select.c`: page 4 = `s_fit[4]` (MM4 portraits fitted into MM6's frames, palettes BG1-3 and
  sprite overlays), `k_mm4_stage`, `draw_page()` page-4 branches (centre: `mm6_scene4_centre_draw(0/1/2)`,
  fallback caption "DR.COSSACK / CASTLE|CLEAR" in MM6's font), `inject_sprites()` (beaten marker sprites
  `$97/$98`, page arrows `$CE/$CF` at y 16, x 64/184, sprite palette 2), `mm6_select_paint()` (Proto Man /
  shop icon painted into the output picture over the centre when `centre_on_screen()`).
- `src/mm6_wily4.c`: `mm6_wily4_unlocked()` (= MM4's `$A9 == $FF`), `mm6_wily4_cleared()`,
  `mm6_wily4_reveal_step()` (the reveal once, flag `F_REVEAL` saved), `mm6_wily4_cell_stage()`.
- `src/mm6_music.c`: select theme `$10` for page 4; MM4 sounds can be played with `mm6_music_mm4_scene()`.

**Which model**: Q4 / `mm6_scene4.c`. The look needs no running MM4 code: everything is static data
(set $10 CHR, the decoded nametable, `$876E`, the OAM lists), plus the cursor and the reveal, which are
a few lines of C. Reuse `build_pics()`'s borrow-Q4 pattern (or factor out a "build the select screen"
helper that keeps the CHR + NT it already makes, instead of only cutting the centre out).

## 9. Problems drawing it over MM6's select, and solutions

1. **CHR collision (the main one).** MM4 needs the whole BG table (175 tiles in use, its own frame and
   font) and sprite tiles `$00-$42` (`$1000-$142F`). MM6's select uses BG `$00-$7F` for its
   frame/font/face/Mr. X and sprite tiles `$00-$06` (its face), `$07/$08/$3F` (its cursor), `$97/$98`
   (beaten marker), `$A0-$CD` (remix overlays), `$CE/$CF` (page arrows).
   *Solution*: on the MM4 page the look owns CHR `$0000-$14FF`: upload set $10 whole, and remove from OAM
   everything MM6 draws there (its cursor object, its face object, the remix's fitted overlays and
   beaten markers): build OAM from MM4's lists at the frame's end, then add the page arrows (tiles
   `$CE/$CF` are outside MM4's range, so they survive). On leaving page 4, give MM6 its CHR back: snapshot
   the select's 8 KB CHR when the select is ready (as `mm6_shop.c` does) and restore it, or reload from
   the MM6 cart (`gfxset $8A` file 0x22010 -> $0000-$0FFF, `$1D` file 0x6410 -> $1000-$13FF; `$1400-$14FF`
   is not loaded by MM6's select, so a snapshot is safer). `draw_page()` today restores only
   `$0800-$0FFF` and the centre tiles.
2. **`pic_draw()` / `centre_restore()` write CHR at MM6's centre tile ids** (`$4C-$4F`, `$5C-$5F`,
   `$6C-$6F`, `$7C`, `$7F`). Under MM4's CHR those ids are Skull's, Toad's, Pharaoh's and Bright's
   tiles (`$65-$7F`). With the look on, these must not run; the centre comes from MM4's own nametable
   (emblem `$DC-$EB`) and, after the reveal, the `$887D` patch + 8 face sprites.
3. **Proto Man / shop icon**: `mm6_select_paint()` paints only if `centre_on_screen()` finds MM6's
   centre ids in the nametable. With MM4's nametable it never will. Make the check look-aware (accept
   `$DC-$EB` at rows 12-15 cols 14-17 on page 4 while the centre is closed). The icon is painted into
   the picture, so it costs no CHR or sprites. The swap logic (SELECT on the centre) is unchanged.
4. **The reveal**: keep `mm6_wily4_reveal_step()`'s timing but flash the look's own backdrop (`$0360` /
   `$0370`, as today) and then apply the `$887D` NT patch (tiles `$C2-$D1`, attributes `$23DB=$44`,
   `$23DC=$11`) and the 8 face sprites instead of `pic_draw(1)`. Difference to decide: MM4 replays the
   flash *every* time the select opens with all 8 beaten; the remix plays it once (`F_REVEAL`).
5. **Palette**: the look writes MM4's 32 colours into MM6's buffer `$0360-$037F` (+`$46`). MM6's fade
   (`$48`, subtracted by its NMI) then darkens it as MM6 fades, which is what we want; so do **not** use
   `mm6_scene4.c`'s `present()` as is (it zeroes `$48`, forces scroll / `$FC` / mirroring). Re-assert the
   palette every frame: MM6 writes palette set `$E0` (index 7 = `$15`) when MM6's own 8 are beaten,
   which would hit MM4's BG palette 1 colour 3.
6. **Page arrows**: they use sprite palette 2 with MM6's colours (1 = `$0F`, 2 = `$20`). Under MM4's
   SPR 2 (`0F 37 27 19`) they would come out cream/orange. Draw them in a colour MM4 has (e.g. SPR 0
   colour 3 = `$20` white, as the title letters) or give the arrow tiles MM4-palette pixels. They fit on
   row 2 beside "PRESS  START" (cols 10-21 = x 80-175; arrows at x 63 and 184).
7. **Title text**: MM4 says "PRESS  START"; the remix's other pages say "MEGA MAN n". Decision for the
   user: keep MM4's text (faithful), or write "MEGA MAN 4" in MM4's font (`$80+letter`, blank `$10`,
   digit 4 from the `$F0..` digits, **verify** the digit tile). The centre caption fallback in
   `draw_page()` ("DR.COSSACK / CASTLE") uses MM6's font ids; with the look use MM4's (`.` at `$F9`?,
   uncertain) or drop it (MM4 has no caption).
8. **Sprites per line**: MM4's own worst case is 7 with the cursor and the two arrows (computed over
   every cursor row; the face and the mugshots never coexist). OAM: 53 mugshots + 6 cursor + 2 arrows =
   61 of 64. With the face: 8 + 6 + 2. No flicker needed.
9. **Sounds**: MM6 plays `$32` on a move and `$38`/`$33` on a choice. For the look, MM4's `$2E` and
   `$2A` through `mm6_music_mm4_scene()` (suppress MM6's, as other looks do), optional.
10. **Beaten markers**: `inject_sprites()` draws MM6's small face on beaten cells; on the MM4 look the
    cell is just black (tile `$00`, done in the nametable from the remix's `beaten()`), no sprites.
11. **No PPU split, no scroll, no mirroring issue**: MM4's select is one static nametable at $2000,
    scroll 0, no IRQ (`L_85AD` clears `game_mode`); MM6's select is the same. Both clip the left 8 px.
    PPUCTRL is the same in both (BG $0000, sprites $1000).
12. **Drawing time**: MM4 streams its nametable over 32 frames under black; the look can upload all
    1 KB at once (`cyc_mod_ciram_upload`) when the page is drawn (page flips included).
13. **Shop**: `mm6_shop.c` snapshots CHR/NT/palette/OAM of the select and restores them on close, so it
    works over the look unchanged, as long as the look does not redraw while the shop is open.
14. **ROM revision**: all tables used above were read from Rev 1 and match the disassembly. The Rev 0
    layout of bank $39 is assumed identical (**not checked**).

## 10. Reference screenshot

Made with the standalone port (see the top). `select.png` = the plain screen; `beaten_all.png` = all
eight beaten with Cossack's face; `beaten_flash.png` = a white flash frame. Observations from them are
folded into the sections above (cursor blink 8/8 from the free-running counter, flash order, face
timing).
