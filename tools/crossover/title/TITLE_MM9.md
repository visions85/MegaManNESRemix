# MM9: boot, intro, title screen and the "password" (save / game over) screen

Research note for the random intro + title feature (and the post-stage screen). MM9 is WiiWare: everything below is
from the player's files (`game/02_0000000d/*.bin`, `rockman9.brsar`) and the DOL (`mm9-game.dol`, addresses are run
addresses; the DOL has no symbols, names below are mine). No Dolphin is installed and there is no native MM9, so
**no reference frames were captured**: all timings are read from the DOL code (60 Hz frames, NTSC).

Verified = read in the code or rendered from the files here. Inferred = marked so.

Tools used (scratch, not in the repo): a capstone disassembler with lis/addi resolution
(like `tools/crossover/mm9/ppcdis.py`), a renderer for the demo-style files (font + screen + colour frames), and a
sprite-set renderer for `obj_dat.bin` / `obj_fnt.bin` written after `frame_sprites` in `src/mm6_shop.c`.

## 1. The game's top-level modes

Main loop `80031650`: each frame it calls `table[$80301424]` from the table at **$802642F0** with the mode task
`$80301420` (byte 4 mode, 5 sub-state, 6/7 arguments; `800316C8(task, mode | sub<<8 | b6<<16 | b7<<24)` sets them).

| mode | code | what |
|---|---|---|
| 0 | `8002B434` | boot: health-and-safety strap, Capcom logo, Inti Creates logo, save check |
| 3 | `800389DC` | **the opening story** (`demo00.bin`, `dm00_txt*.bin`), 51 sub-states, jump table $802649C4 |
| 5 | `8003F64C` | **the title screen** (`title_usa.bin`), jump table $80264F30; setup `8003F988` |
| 7 | `800316F0` | game menu (`gm_menu_en.bin`: GAME START / NEW GAME / LOAD / OPTIONS / ...), sub-table $80264328 |
| 8 | `8003B4C8` | options (`opt_en.bin`) |
| 9 | `8002BDA4` | challenges (`cha_en.bin`) |
| 12 | `800362F8` | name entry (`pl_name_en.bin`) |

## 2. Power-on to title, screen by screen

All of mode 0 is **boot logo / legal: leave out** (MM6's copyright and CAPCOM stay the remix's boot).

1. Mode 0 (`8002B434`), images `03_00000003/strapImage_En_LZ.bin`, `04_00000004/060920cap_640-480_LZ.bin`,
   `080225inti_640-480e_LZ.bin` (640x480 pictures, LZ11), drawn by `800D5D8C` / `800D5B90`. Rate `$60` = $100 on
   NTSC ($133 PAL, `VIGetTvFormat` at 8002B478).
   - Strap: fade in 32 frames (step $800 of $10000), shown until a button after ~59 frames ($CA8 / $37 a frame)
     or ~1192 frames by itself, fade out 32.
   - Capcom logo: fade in 32, hold ~90 frames ($10000 / $2D8), fade out 32. Inti Creates logo: the same.
   - Sub-states $14-$1E: loading the save (`backup_msg_us.mbin` messages on errors), then 8002BA84: **mode 3**
     (or mode $0C sub 1 when `$8030142A` is set: a save-data case, not a normal boot).
2. **Mode 3, the opening story, plays on every boot before the title** (verified: 8002BA84 sets mode 3; mode 3
   ends with mode 5 at 8003B0E4 and, after a skip, at 8003B2C4). So for MM9 the story is the **intro**, not a
   post-GAME-START scene. The brief's belief ("story only after new game") is wrong for the boot path.
   - It is also reached from the name-entry object (`80036A0C`, vtable $802644A8) at 80036BFC, i.e. after a new
     game's name entry (inferred meaning). Its end always goes to mode 5 (title); what the game does after that on a
     new game was not followed.
   - Music: `800D5564` (play song) $1D at the start (80038A94; brsar name SEQ_OPENING1), $1F (SEQ_OPENING2) at
     80039CF8 / 8003AD64, and $20 (SEQ_OPENING3) is stopped at the end (8003B2A4), so it plays too.
   - Skip: bit $40 of `$8031A600` (pressed this frame; this is the **+ button**, see the title prompt) jumps to
     sub-state $32 (8003B0EC: fade, then 8003B288: stop songs $1D/$1F/$20, mode 5). In sub-states 6-7 the skip also
     sets byte 7.
   - Data: `demo00.bin` (80984 bytes, FNV $BDA80424; parts: 0 fonts (2 at least, 20-byte headers), 1 ten screens
     (32x28, one 32x56, two 14x9), 3 colour frames, 4 scripts) and `dm00_txt_en.bin` (14568, $D9E79F08). Also a
     per-line table of $F0 (8003B10C, flag 2 of $8039B223: a line effect, probably vertical).
   - Size: mode 3 is 0x800389DC-0x8003B4C8 (~11 KB, ~2700 instructions, 51 states). A transcription like the
     ending's (`mm6_ending9.c`, 489 lines) would be **~600-900 lines**. Its length in frames was not measured.
   - **Decision needed** (user rule "only what plays before the title is kept"): the story is MM9's attract intro,
     so by that rule it is kept. If it is too big for now, the title alone is self-contained (see 3).
3. Mode 5, the title (below). Left idle 1366 frames after the prompt appears, it fades out (32) and goes **back to
   mode 3**: attract loop story -> title -> story ... (8003F8EC-8003F90C).

## 3. The title screen (mode 5)

File `title_usa.bin`: 12508 bytes, FNV-1a **$AF0A78A5** (`title_pal.bin` is byte-identical; `title_jp.bin` has
another font). Same container as the demo files (`u32 n`, n+1 `u32` offsets that are **doubled**: `>>1`), but the
part order is the menu one:

| part | offset | content |
|---|---|---|
| 0 | $001C | one font: 20-byte header `00000014 0438 0000 9114 0081 000021C8 0040 0400`: tiles at +$14, 270 tiles (4bpp, 32 bytes, **low nibble = left pixel**), first tile 0, palette at +12+$21C8: 32 colours = rows 0 and 1 |
| 1 | $2230 | one screen: x 0, y 0, **64 x 28 cells** (512 px wide), cells `tile<<6 | $20 vflip | $10 hflip | palette` |
| 2 | - | empty |
| 3 | $303C | colour frames: 1 entry {5 frames, colours 1..13} = the logo flash |
| 4 | $30C8 | its script: `0002`, then (frame, ticks) 0/6 1/6 2/7 3/8 4/10 0/$FF |

Render (verified, `title_f0.png` in my scratch): cells x 0-31 hold the picture, x 32-63 are empty.
- Rows 1-8 (lines 8-71): logo "MEGAMAN®9", **palette 1** (246 cells). Row 0 blank.
- Rows 9-23 (lines 72-191): Mega Man running (cols 18-29), palette 0.
- Rows 24-25 (lines 192-207): "©CAPCOM CO., LTD. / 2008 ALL RIGHTS RESERVED." (tiles $70-$89, palette 0). This is
  legal text on the title itself: keep or paint over as the other games' notes decide (MM6's own title keeps its ©).
- Colours (RGB 5-5-5 + 0 bit): row 0/1 = 0, $03BA, $3DFE, $002A, $D940, $FB98, $FCCE, $FEEA, $F5CE, $0776, $FFFE;
  row 1 also $FFFE in 11-13.
- No sprites but the prompt; backdrop black.

Setup `8003F988`: load the file (`800AA554`), font into VRAM (`800E83A4`), palette (`800BAF48`, part 0 +12),
screen (`8000ECB8`, part 1), colour frame 0 into row 1 (`800BB938(0, part3 entry 0, $20)`: $20 bytes = row 1), sprite
set **$4D** (`800A7C78`), brightness `$26C` = 0, `$270` = +$1000, `$272` = -$1000, `$274` = $AA.

Every frame (8003F910-8003F96C): objects, then `8003FB88($270, $272)`: a **per-line horizontal offset table** of
224 lines (`8009BECC($1C0)`, flag 1 of $8039B223): lines 0-71 = `$270`/16, lines 72-190 = `$272`/16, lines 191-223 = 0;
brightness `$26C` (0-$20) goes to `$8038D7F8`.

Sequence (sub-state at task+5; all verified from the code):

| state | frames | what |
|---|---|---|
| 0-1 | 32 | setup; brightness +1 a frame to $20. Logo band at +256, Mega Man band at -256: both show the empty half, only the © lines fade in |
| 2 | 25 | slide: `$270` -= $AA (while > 0), `$272` += $AA, until `$272` >= 0; then both 0. Logo band and Mega Man band come in from opposite sides (which side is which depends on the sign of the table's use, **not verified**; reading it as a scroll, the logo enters from the left and Mega Man from the right) |
| 3 | 8 | wait ($1000 / $200) |
| 4-5 | 37 | logo flash: colour animation id $8000 (`800BB4E8`, frames from part 3, script part 4, row 1): frames 0 1 2(white) 3 4 then 0; waits for `800BB6C8($8000)` == 3 |
| 6 | 32 | wait ($1000 / $80) |
| 7 | ≤1366 | **song $18** (`800D5564`, SEQ_TITLE); prompt object `800D8F5C` (class 5 of $802819B0). Timeout ($1000 / 3 frames) -> state $14 |
| 7 + press | | bit $40 of $8031A600 (+): sound effect 1 (SE9_SELECT, `800D5234`), `$26D` = 1 (prompt removed at once), `$274` = $80 |
| 8 | 16 | Mega Man band slides out: `$272` += $80 to $800 |
| 9 | 32 | keeps sliding (cap $FFF), brightness -1 a frame; at 0: **mode 7** (game menu) |
| $14 | 32 | (timeout) brightness down; at 0: mode 3 (opening story) |

The prompt (class 5: init `800D8FEC`, run `800D9114`, `800D91D0`): sprite set $4D, at x $20, y $78 (8.8 in +$60/+$64),
motion = language byte at r13-$72D4 (`00 01 03 02 04 05`: English = motion 1 = "PUSH + BUTTON", one 8-px row,
pieces x -8..96 so about x 24-128, y 120-127). Blink: counter +1 mod 128, shown while < $60: **96 frames on, 32 off**.
r13 = $804F4660.

Music ids for `mm6_music9.c` (`mm6_music9_start(id)`, ids are the brsar's SEQ order, `96 + 4*id`): **title $18**
(SEQ_TITLE), opening $1D / $1F / $20 (SEQ_OPENING1/2/3; the remix calls $1D `M9_EPILOGUE`), game menu and save
screen $07 (SEQ_PASSWORD), game over $08.

## 4. The logo, and where "NES REMIX" goes

Pixel map of the logo's right end (verified, palette 1 indices): the "9" is **x 201-243, y 11-67** (cells 25-30, rows
1-8). Indices: 5 ($FB98) the light outline and the scanline stripes in its upper part, 8 ($F5CE) the fill, 4 ($D940)
a drop shadow one pixel apart, 2-4 px to the right and below. The "®" is x 193-200, y 38-45 (index $A = white) in
cells 24-25; the N of MEGAMAN ends at x 194 (cell 24). Nothing else lies right of x 200 in lines 8-71; x 244-255 is
empty.

Recommended: after drawing the screen, clear x **201-255, lines 8-71** to the backdrop (keeps the N and ®), and draw
"NES" over "REMIX" there (55 x 64 px: two lines of ~10x26 px letters with the 9's look: fill index 8, outline/stripes
index 5, shadow index 4). Draw it **through palette row 1** (store indices, colour at paint time) so the flash
(state 4-5) runs over it as over the 9. It must move with the logo band (lines 0-71) during the slide. No tile limit:
the overlay paints 32-bit pixels, so the glyphs can be pixel strings in C (like `gen_title_logo.py`'s GLYPHS, a new
font in the 9's style) rather than tiles.

## 5. Menu on the title: font and cursor

MM9's title has no menu (only the + prompt); its menus are separate screens. For the remix's
NEW GAME / OPTIONS (CONTINUE / NEW GAME / OPTIONS) **in MM9's style**, use MM9's menu font:

`gm_menu_en.bin` (4228 bytes, FNV **$C8CA7915**; parts: 0 font, 1 32 screens, 3 colour frames, 4 scripts):
- Font: 32 tiles, palette 32 colours (row 0: 0, $FFFE white, $3DFE, $21FA). Text cells use palette 1.
- Letters (tile numbers): space 0, N $0C, E $0D, W $0E, G $0F, A $10, M $11, S $12, T $13, R $14, L $15, O $16,
  D $17, I $18, C $19, K $1A, P $1C, B $1D, U $1E, H $1F. **All of N E W G A M C O T I U P S exist**: nothing missing.
- Ready-made strings (screens, one row): 14 NEW GAME, 13 OPTIONS, 15 LOAD, 10 GAME START, 3 BACK. No CONTINUE here:
  compose it from the letters, or take it from `sav_en.bin` screen 15 (same look).
- Screen 0 is the menu frame (32x28, blue with a dark window); not needed on the title.
- Colour frames part 3: 4 frames of colour 1: $FFFE, $BDEE, $739C, 0 (white to black); part 4: two scripts,
  3-2-1-0 and 0-1-2-3, 4 frames each: the **text fade in / out**.
- Cursor: **not determined.** Menu sets $38 (weapon icons) and $39 (E/M tanks, faces, two bracket frames
  `[  ]` in blue and white at motion 6/7 and a wide one at motion 9, EXIT) are loaded by the menu (`800A7E88`, list
  at $804EC950); the bracket frame of set $39 is the likely selection marker (inferred). The menu's run routine
  `80031B00` / `80035F8C` would settle it.
- Recommended placement: the prompt's place, left of Mega Man (x 24-136, lines ~104-160), lines 16 px apart, after
  state 7 is reached (instead of the prompt); sounds SE9_CURSOR $00 / SE9_SELECT $01.

## 6. The "password" screen: MM9's save / game over screen

MM9 has no passwords. After a stage clear / exit, and at game over, it shows its **save screen**:
`fn 8008C1E8` (setup; the screen's own task at $80273000, its kind in byte $80273001, copied to $80273FF8):

| kind | song | items (byte list at $80273FFC) |
|---|---|---|
| 0 game over | **$08** GAMEOVER | 3 2 4 5 = CONTINUE, STAGE SELECT, SAVE, TITLE (and the GAME OVER heading, inferred) |
| 1 after a stage | **$07** SEQ_PASSWORD | 2 4 5 = STAGE SELECT, SAVE, TITLE |
| 3 | $07 | (items as left) |

So MM9's "password music" is song **$07**, and the screen's choices map well onto the remix's
STAGE SELECT / CONTINUE (save, retry).

File `sav_en.bin` (8412 bytes, FNV **$2701FC4B**; language table $80273C80; demo-style order: part 0 screens,
part 1 font):
- Font: 106 tiles, 32 colours (row 0: 0, $FFFE, $3DFE, $21FA).
- Screen 0: 64x28. Left half: blue field with a dark window at about x 9-247, lines 48-175 (the menu box). Right half:
  the slot browser (BACK 1-8 tabs, three panes) and a message box: **leave out** (MM6's slot screen stays).
- Strings: 13 GAME OVER, 14 STAGE SELECT, 15 CONTINUE, 16 SAVE, 17 TITLE; 1-12 digits 0-9 : '; 18 the
  "unsaved data will be lost / return to title? YES NO" box; 19-21 TIME / WEAPON / ITEM with red bullets; 22-29 save
  messages. Leave out the slot data and messages.
- Colour frames part 4: 4 frames of colours 1-3 ($FFFE,$FDEC,$D940 -> ... -> 0): text and bullet fade; part 5 its
  scripts.
- Setup draws with `8000ED10` six times (8008C4C8-8008C6A8: strings placed into the screen), sprite sets from the
  list at $80273684 (not read). Run code `8008C840`... (states by `8008C07C`), not transcribed. Cursor: not
  determined (same open question as the menu).

## 7. How the overlay pipeline can draw it

`src/mm6_scene9.c` already does the work: `mm6_s9_screen`, `mm6_s9_palette`, `mm6_s9_colors`, `mm6_s9_sprite`,
`mm6_s9_fade`, `mm6_s9_song`, 256x224 painted by `mm6_scene9_paint` from the state alone. Gaps:
- **Files**: add `title_usa.bin`, `gm_menu_en.bin`, `sav_en.bin` (and `demo00.bin`, `dm00_txt_en.bin` for the
  story) to `k_file` with the sizes / FNVs above. `obj_dat.bin`/`obj_fnt.bin` (set $4D) are already read by
  `mm6_enemies9x.c` (`mm6_s9_sprite` draws set $4D motion 1 directly).
- **Part order**: `part(file,0)` = screens and `part(file,1)` = fonts, `part(file,4)` = colour frames is the demo
  order; `title_usa.bin` and `gm_menu_en.bin` have font 0, screen 1, colours 3, scripts 4 (`sav_en.bin` is demo
  order). Add a per-file layout.
- **Per-line offsets**: `mm6_s9_screen`'s `lines` pairs fit the two bands ({72, a}, {191, b}, {224, 0}) but wrap at
  256 (`& 255`); the title screen is 512 wide and must wrap at 512 (or clip to cells 0-31, which gives the same
  picture since 32-63 are empty).
- **Colour animation**: a script player (frame, ticks pairs) for the flash; the ending's code writes its scripts out
  as numbers, which is fine here too (0/6 1/6 2/7 3/8 4/10 then 0).
- **Brightness**: `$26C`/32 = `mm6_s9_fade(level)` directly.
- **Host**: the title runs where MM6's title runs (`src/mm6_title.c`), not in the castle-map hooks; MM6's slot and
  options screens draw over it afterwards as the brief says, so the overlay must be switched off for them.
- Size: title alone **~200-250 lines** (setup, 10 states, logo strip, menu, state record); the save screen look
  ~100 lines more; the opening story ~600-900.

## 8. Open points

- No reference frames (no Dolphin, no native MM9). Timings above are from the code.
- Slide direction (sign of the per-line table) unverified; menu and save-screen cursors unread; opening story's
  frame length unmeasured; what follows the story after a new game not followed.

## 9. Built (2026-12-20)

- `src/mm6_title9.c`: the title (mode 5): the slide, flash and hold as in section 3; the 9 cleared (x 201-255 of
  lines 8-71 and x 197-200 of lines 46-71, the ® kept), the © lines (192-207) cleared; MM6's NES REMIX strip at
  x 36 y 72 in row-1 colours 8/5/4; the menu in `gm_menu_en.bin`'s font at x 40, y 120 + 16 a row; the cursor is set
  $38 motion 14 (MM9's menu arrow); song $18 with the menu; 1366 frames idle, a 32-frame fade, then the story again.
- `src/mm6_story9.c`: the opening story (mode 3), state for state from `MM9_STORY.md`; it plays first at power-on and
  after the title idles; START skips it. Helpers added for it: a part layout per file, a line clip
  (`mm6_s9_clip`), several font headers per sprite set (`mm6_shop_frame_font`), a song fade over N frames
  (`mm6_music9_fade_frames`).
- Checked: the whole story idle (10651 frames) renders all ten screens, the pages, the city's colour change, the
  explosions, the TV, the play mark and the phone; the songs play and fade where the transcription says; START skip
  from the scroll; the menu, OPTIONS, NEW GAME; savestates mid-skip and mid-explosions match unbroken runs.
