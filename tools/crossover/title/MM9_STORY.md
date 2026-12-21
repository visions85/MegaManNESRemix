# MM9's opening story (mode 3): a frame-exact spec

The attract intro MM9 plays at boot before the title (and again after the title has been idle; see `TITLE_MM9.md` 1-3).
Code `fn_800389DC` (0x2960 bytes, 51 sub-states, jump table $802649C4), setup `8003B33C`. English (language index 1 at
$8036CF50) throughout. No emulator and no video exist: everything here comes from the DOL and the files.
**Verified** = read in the code, or rendered from the data. **Inferred** = marked so.

The whole state machine was transcribed into Python and run (`sim.py`, below): every frame number in this note comes from
that run, not from hand arithmetic. Frame 0 is the first call of mode 3.

**Result: 10651 frames (177.5 s at 60 Hz); in frame 10650 mode 5 (the title) is set; the title's first frame is 10651.**
Nine scenes on ten screens of `demo00.bin`; 28 text pages from `dm00_txt_en.bin`; three songs; three sound effects.

Scratch (not in the repo; `S` = `/tmp/claude-1000/-home-david-code-mega-mega-man/1d27a1ee-5d91-486c-97c5-6f124333fd61/scratchpad/m9`):
`S/mode3.s` (disassembly), `S/sim.py` (the transcription: run it to get `S/timeline_full.txt`, every event by frame, and
`S/rows.pkl`, the state of every frame), `S/render_frames.py F...` (renders frames of the run from the files), `S/parse.py`,
`S/render_story.py`, `S/sprites.py`, `S/spr2.py`.

## 1. The helpers mode 3 calls

The video hardware is a **GBA-like emulation**: `*(0x80301280+0x40)` = $803012C0 points to I/O registers laid out like
the GBA's (DISPCNT +0, BGnCNT +8+2n, BG3HOFS +$1C, BG3VOFS +$1E). A "layer" argument `0x38` means `>>4` = 3 = **BG3**.
Mode 3 uses BG3 only (setup: DISPCNT mode 0, only BG3 on).

| helper | arguments | effect (verified unless marked) |
|---|---|---|
| `8000EF20(layer)` | 0x38 | returns the VRAM address of BG3's tile (character) base, from BG3CNT bits 2-5 |
| `800E83A4(font, vram)` | font header, `8000EF20(0x38)` | uploads the font's 4bpp tiles to VRAM at tile number `base` (header +6, & $3FF): picture fonts at 0, the text font at **512**, so both live together |
| `800BAF48(font+12, 0)` | palette sub-header | copies the font's palette (header +16 bytes; +18 bit 7 = compressed) into palette row `header[19]` (32 bytes a row). Picture fonts: row 0 (font 3: 64 bytes = rows 0-1); text font: **row 4** |
| `8000ECB8(layer, screens, i, x, y)` | 0x38, part-1 list, index, cell x, cell y (signed bytes) | copies screen `i`'s cells **raw** into BG3's map at cell (x, y) (32x32-cell blocks of $800 bytes; empty cells overwrite too) |
| `8000EE80(0x38, 0, 4)` | | BG3CNT &= ~$BC, \|= 4: tiles from character block 1 |
| (store) `BG3CNT = 2` / `= $8002` | | priority 2; size 0 = **32x32 cells**, or size 2 = **32x64 cells** (256x512, for the scrolling city) |
| (store) `*(regs+$1C) = 0` | | BG3HOFS = BG3VOFS = 0 |
| `8009BECC(bytes)` | $1C0 | allocates from the per-frame scratch arena (double-buffered $6000 bytes); 0 if full |
| (stores) `$8039B190+$A0 = table`, `+$93 \|= 2` | | a **per-line table of 224 u16** for this frame; flag 2 = per-line **vertical** offset of BG3 (inferred from the title's flag 1 = horizontal, and it gives the right picture) |
| `800BB4E8(id, script, frames, set, dest, 0)` | | starts **colour animation** `id` (24 slots at $8038D9B8, found by id+1, else a free one): `frames` = a colour-frame entry, `set` = a script set, `script` = its index, `dest` = palette byte offset (0 = row 0, $20 = row 1, $80 = row 4); the entry's colours `first..last` go to `dest + 2*first` |
| `800BB6C8(id)` | | **ticks** animation `id` once (`800C9F8C`) and returns its state; returns **3 = finished** (also when there is no such slot). Mode 3 only advances an animation by calling this |
| `800BB7B8(id)` | | frees slot `id`; the colours it last wrote stay |
| `800BB2B0()` (from `800E7FA4`, the frame commit) | | every frame, for every slot: writes frame `script[pos].frame` of its entry into the palette. Order: after the mode's code (inferred from the call chain) |
| `800C9EBC/800C9EEC/800C9F8C` | | the script player (same as sprite motions, `mm6_shop.c` `motion_frame`): see 4.4 |
| `800D5564(song)` | $1D, $1F, $20 | stops the song playing, starts `song` (4 parts, table $802805C0) |
| `800D56A4(song)` | | stops `song` if it plays |
| `800D5798()` | | forgets the current song id and calls `800D49F8` (a general stop: inferred) |
| `800D5838(song, frames)` | ($1D, $80), ($1F, $100), ($20, $80) | `800D4B88(handle, frames)` on parts 0, 1, 3: **stop with a fade-out over `frames`** (NW4R `SoundHandle::Stop(fadeFrames)`: inferred from the shape) |
| `800D5234(se)` | $13, $16, $19 | sound effect. Names from `rockman9.brsar` (game id = string index − 19 in that range, matching `mm6_music9.h`): **$13 SE_EXPLOSION, $16 SE_TELEPHONE, $19 SE_TV** |
| `800E3A98(task, kind)` | 0-5 | creates an object of class 12 (vtable $80281770) with kind byte +$15: the story's sprites (4.5) |
| `800E6A78(task+$48)` | | begins a sprite draw list (128 priority buckets, per-frame) |
| `800E8D30(pool, $100)` | pool `*(r13-$5D18)` | runs every object's update |
| `800E8FC4(pool, task+$48)` | | objects put their sprites into the draw list |
| `800E69E8(task+$48)` | | draws the list through the view at task+$254 (centre $8000, $7000 = 128, 112, so **object coordinates are screen pixels**: inferred) |
| `800E8BB8(pool)` | | removes all objects |
| `8009C04C(0, $8043CD08, $20)`, `800A78AC()` | | per-frame clears (sprite bookkeeping); not needed |
| `800316C8(task, 5)` | | mode 5 (title), sub-state 0 |
| `8003B33C(task)` | | setup: view object at +$254; loads **`demo00.bin`** (name at $80264A90) to the arena (`*(0x80319D7C)` + $C29000) and **`dm00_txt_en.bin`** (name table $80264928 by language) after it, pointer in task+$270; sprite set **$60** (`800A7C78`); brightness byte 0; BG3CNT = 2, BG3 only; +$26F = 0, +$26C = 0, **+$26D = 1** |
| (store) `palette+$2500 = task[$26C]` | every frame | **brightness** 0 (black) .. $20 (full) |

## 2. Task fields and globals

Task r30 = $80301420 (the mode task). Offsets:

| field | meaning |
|---|---|
| +5 | sub-state (0..$32) |
| +7 | 1 = skipped during the scroll (states 6-7): the skip fade keeps the line table |
| +8 (s16) | timer A (the main countdown) |
| +$A (s16) | timer B (after the scroll; at the very end) |
| +$26C | brightness 0..$20 |
| +$26D | **next text page** (starts at 1; page 0 is blank and never shown) |
| +$26E | pages left in this scene |
| +$26F | text font index (0) |
| +$270 | `dm00_txt_en.bin` |
| +$274 | 1 = skip allowed (set in state 2 once brightness is $20; cleared only in state 0) |
| +$48.. | sprite draw list; +$254.. the view (x $8000, y $7000) |

Globals: $8036CF50 language (1 = English); $8031A600 buttons pressed this frame (bit $40 = **+**); `*(0x80319D7C)`+$C29000
`demo00.bin`; $803012C0 I/O registers; BG3VOFS = u16 at $803012DE; $8039B190 line-effect block; $8038D9B8 colour
animation slots; `*(0x8038B2F8+$184)` palette RAM (+$2500 brightness).

Per-language tables (index = language; English values in **bold**): pages per scene, bytes at r13−$7CE0, −$7CD8, −$7CD0,
−$7CC8, −$7CC0, −$7CB8, −$7CB0, −$7CA8, −$7CA0 = **1, 2, 1, 2, 3, 4, 3, 4, 4** (28 pages); time per scene, u16 at
$80264940.. ($802648C8 + $78, $84(the scroll scene's page count, **4**), $90, $9C, $A8, $B4, $C0, $CC, $D8, $E4, $F0) =
**240, 4, 960, 480, 240, 480, 720, 960, 720, 960, 960**. The hold per page is time / pages = **240 frames for every page
in English**.

## 3. State by state

Picture = `demo00.bin` screen, drawn at cell (0, 0) unless said. "Page P" = `dm00_txt_en.bin` screen P (32x7) at cell
row 21 (lines 168-223), x 0; in the city scenes at row **51** of the 32x64 map (shown at lines 168-223 too, see state 7).
Text font palette: row 4 = 0, $FFFE, $FDEC, $D940; the text tiles use colour 1 only, so a page's look is **row 4 colour 1**,
set by the text colour scripts (4.3): `IN` = script 0 (fade in), `OUT` = script 1 (fade out), `POP` = script 2 (appears
one tick after its first tick). An animation started in one state is only ticked by the states that call `800BB6C8`;
until its first tick the slot shows its first frame (for IN and POP: black).

"Fall through" = the next state runs in the same frame.

| st | code | what it does |
|---|---|---|
| 0 | 80038A80 | setup (8003B33C); st 1, fall through |
| 1 | 80038A94 | **song $1D**; font 0 + palette, picture **0**; text font + palette (row 4); page 1; P = 2; pages = 1; IN; timer 60; st 2, fall through |
| 2 | 80038C08 | brightness +1 a frame to $20 (32 frames); skip allowed; timer 60 down; pages−1, timer = 240, st 3, fall through |
| 3 | 80038C7C | tick; until it returns 3 (IN done) wait; then timer 240 down (when it reaches 0: free the slot); next frame: OUT, timer 60, st 4, fall through |
| 4 | 80038D0C | tick; until 3 (OUT done) wait; free; if pages: timer 60 down, then page P, P+1, IN, pages−1, timer 240, st 3. Else timer 60, st 5, fall through |
| 5 | 80038E0C | brightness −1 a frame to 0 (32); timer 60 down; st 6, fall through |
| 6 | 80038E48 | BG3CNT = **$8002 (32x64)**; HOFS = VOFS = 0; font 1, picture **1 (32x56)**; page P (=2) at **row 51** (P not advanced); pages = 4; IN (not ticked until state 8: page 2 stays black through the scroll); line table; timer 60, timer B 60; st 7, fall through |
| 7 | 8003910C | while brightness < $20: +1, line table. Timer 60 down (line table). Then **scroll**: while VOFS < 240: redraw font 1 / picture 1 / page P at row 51 (same picture), line table with the current VOFS, **VOFS+1** (one frame each for VOFS 0..239). Then (no table) timer B 60 down; P+1, pages−1, timer 960/4 = 240, st 8, fall through |
| 8 | 800396E0 | like 3 (IN, hold 240, OUT), then st 9 |
| 9 | 80039770 | like 4 with page rows 51 and next st 8; when no pages: **colour animation id 0 = `demo00` entry 0, set 0 script 0, dest row 0** (the city day to night); timer 120; **song $1D fade-out over 128 frames**; st $A, fall through |
| $A | 800398CC | tick until 3 (140 ticks); timer 120 down; free; page P at row 51, P+1; IN; pages = 2−1; timer 240; stop current song and $1D; **create objects kind 2, 3, 4, 5** (explosions); st $B, fall through |
| $B | 800399F0 | like 3 (hold 240) |
| $C | 80039A80 | like 4 (row 51, next st $B); when no pages: timer 60, st $D, fall through |
| $D | 80039B80 | fade out (32) + 60; st $E, fall through |
| $E | 80039BBC | BG3CNT = 2 (32x32); VOFS = 0; font 2, picture **2**; page P (8), P+1; pages = 1; timer 60; st $F, fall through |
| $F | 80039CC8 | fade in 32 + timer 60; **song $1F**; IN; pages−1; timer 240; st $10, fall through |
| $10 | 80039D7C | like 3 |
| $11 | 80039E0C | like 4 (row 21, next st $10); when no pages: timer 60, st $12, fall through |
| $12 | 80039ECC | fade out 32 + 60; st $13, fall through |
| $13 | 80039F08 | font 3 (rows 0-1), picture **3**; page P (9) (P not advanced); pages = 2; **POP**; timer 60; st $14, fall through |
| $14 | 8003A018 | fade in 32 + timer 60; P+1, pages−1, timer 240; st $15, fall through |
| $15 | 8003A090 | tick until 3; timer 240 down (free at 0); next frame timer 60, st $16, fall through (**no fade-out**) |
| $16 | 8003A0E0 | tick/free; if pages: timer 60 down, then page P replaces the old one at once, P+1, pages−1, timer 240, st $15. Else st $17, fall through |
| $17 | 8003A198 | font 3, **screen 4 (TV static, 14x9) at cell (9, 9)**; colour animation id 0 = `demo00` entry 1, set 1 **script 1**, dest **row 1**; timer 150; **SE $19**; st $18, fall through |
| $18 | 8003A280 | 150 frames: timer−1 and tick (the static flickers); then free, font 3, **screen 5 (Wily on TV) at (9, 9)**; timer 60; st $19, fall through |
| $19 | 8003A340 | timer 60 down; page P (11), P+1; pages = 3−1; timer 720/3 = 240; st $1A, fall through |
| $1A, $1B | 8003A3CC, 8003A41C | like $15, $16 (no colour animation: pages swap at once) |
| $1C | 8003A4DC | fade out 32 + 60 |
| $1D | 8003A518 | font 4, picture **6**; page P (14), P+1; pages = 4; POP; timer 60; **object kind 0**; st $1E, fall through |
| $1E-$21 | 8003A640.. | fade in + 60; then like $15/$16 (hold 240, 60 more, next page at once); fade out 32 + 60 |
| $22 | 8003A7F8 | font 3, picture **7**; page P (18), P+1; pages = 3; POP; timer 60 |
| $23-$26 | | as $1E-$21 (state $24 also frees slot 0 when its hold ends) |
| $27 | 8003AAD4 | font 5, picture **8**; page P (21), P+1; pages = 4; POP; timer 60; **object kind 1** |
| $28-$2A | | as $1E-$20; when no pages: **song $1F fade-out over 256 frames**, timer 60, st $2B |
| $2B | 8003AD84 | fade out 32 + 60; stop current song and $1F (92 frames into the 256-frame fade: the song is cut, inferred); st $2C, fall through |
| $2C | 8003ADCC | font 6, picture **9**; page P (25), P+1; pages = 4; POP; timer 60; **song $20**; st $2D, fall through |
| $2D-$2F | | as $1E-$20; when no pages: timer 60, timer B 90, **song $20 fade-out over 128 frames**, st $30, fall through |
| $30 | 8003B080 | timer B 90 down; brightness −1 to 0 (32); timer 60 down; stop current song and $20; remove objects; **mode 5** |
| $31 | 8003B2C8 | nothing (after mode 5 is set) |
| $32 | 8003B0EC | the skip (6) |

Every frame after the state code (8003B2C8): sprite list begin, objects run and draw, list flushed, brightness byte stored.

Per **faded page** (scenes A, B, B2, C), page drawn in frame D (in state 4/9/$C/$11; the first page of a scene: see the
table in 5): first tick D+1; colour 1 = black until D+8, $739C from D+9, $BDEE from D+17, white from D+25; IN done D+32;
slot freed D+271; OUT starts D+272 (still white); $BDEE from D+280, $739C from D+288, black from D+296; OUT done D+303;
next page drawn at **D+363**.
Per **instant page** (scenes D-H): the next page replaces it 301 frames after it was drawn (300 for page 11 → 12, as
state $19 falls into $1A in the same frame).

## 4. Data

### 4.1 `demo00.bin` (80984 bytes, FNV-1a $BDA80424) and `dm00_txt_en.bin` (14568 bytes, $D9E79F08)

Container: `u32 n` (5), then n+1 `u32` offsets, **doubled** (`>>1`). Part order (both files; **not** the order
`mm6_scene9.c` assumes, which is screens 0, fonts 1, colours 4):

| part | demo00.bin | dm00_txt_en.bin |
|---|---|---|
| 0 fonts | $001C: 7 font headers | $001C: 1 font header |
| 1 screens | $FA28: list of 10 | $0490: list of 29 |
| 2 | empty | empty |
| 3 colour frames | $13B98: list of 2 entries | $38AC: list of 1 |
| 4 script sets | $13C28: list of 2 sets | $38BC: list of 1 set |

- Font header (20 bytes, offsets from the header): +0 u32 tile data offset; +4 u16 tile bytes / 8 (tiles × 4); +6 u16 first
  tile number (& $3FF: 0, text 512); +8 $91140081; +12 u32 palette offset **from +12**; +16 u16 palette bytes; +18 flags
  (bit 7: compressed; here 4); +19 palette row. 4bpp tiles, 32 bytes, low nibble = left pixel. Colours RGB 5-5-5 + a 0 bit.
- Lists: `u32` offsets from the list's start; count = first offset / 4.
- Screen: u16 x, y, w, h (x = y = 0 here), then w×h u16 cells: `tile << 6 | $20 vflip | $10 hflip | palette row`
  (tile minus the font's first tile).
- Colour entry: u8 frames, u8 first colour, u8 last colour, u8 0, then frames × (last−first+1) u16 colours.
- Script set: u16 offsets from the set's start (count = first / 2); script = (frame, ticks) byte pairs; ticks $FF = stop,
  $FE = loop to the pair index in the frame byte (relative to the script).

demo00 fonts (tiles, palette): 0: 138, row 0 ($F83E, 0, $FFFE, $739C, $BDEE); 1: 442, row 0; 2: 166, row 0; 3: 366, rows 0-1
(64 bytes); 4: 304, row 0; 5: 320, row 0; 6: 252, row 0. Colour 0 of row 0 is $F83E (magenta) in fonts 0, 3, 4, 6 and 0 in
1, 2, 5: it is never seen (empty pixels and cells show the black backdrop: inferred, as the ending's pictures).

demo00 screens (cells used; all pictures leave rows 20-27 empty, the text band):

| scr | size | font | picture (rendered: `S/story_scr<n>.png`, all in `S/story_contact.png`) |
|---|---|---|---|
| 0 | 32x28 | 0 | grey flashback in a window (cells 8-23 × 8-19): Wily kneeling, begging, debris |
| 1 | 32x56 | 1 | the city, 448 lines: sky with clouds (top), towers, a tube road and a domed saucer-platform; rows 50-55 empty |
| 2 | 32x28 | 2 | Dr. Light's lab on a green hill, in a window (cells 8-23 × 8-19) |
| 3 | 32x28 | 3 | Dr. Light (left, from behind), a TV showing NEWS (burning city, robots, a reporter), Mega Man (right, alarmed) |
| 4 | 14x9 | 3 | TV static (palette **row 1**: grey/black dots), for cell (9, 9) = the TV's screen x 72-183, y 72-143 |
| 5 | 14x9 | 3 | Wily on the TV, on cyan, arms spread |
| 6 | 32x28 | 4 | grey/white "video": Wily (left) shouting, hand up; Light (right) grinning (rows 4-19) |
| 7 | 32x28 | 3 | Light, the TV with Wily and "SWISS BANK 19-871-217", Mega Man |
| 8 | 32x28 | 5 | Auto, Eddie with a telephone on his head, Roll covering her ears (rows 3-19) |
| 9 | 32x28 | 6 | Beat, Mega Man (helmet, fists), Rush, determined (rows 5-19) |

demo00 colour entries: **0** = 12 frames of row-0 colours 1-5: day (blue sky $3BA... ) → orange → purple → night
(frame 11: $E7E8, $19D6, 0, 0, $19D6, lit windows on dark blue) (`S/story_city_anim.png`); **1** = 2 frames of row-1
colours 2-3: ($739C, 0) / (0, $739C), the static's dots swapping. Sets: **set 0 script 0** = frames 0/20, 1/20, 3/20,
5/20, 7/20, 9/20, 11/20, stop (140 ticks, frames 2, 4, 6, 8, 10 unused); **set 1** has one script listed (0/8 1/8 0/8 1/8
0/8 1/8 0/5 1/5, loop) but the game asks for **script 1**, whose offset word is the first pair's bytes (0008): it starts
at set+8 = 0/8 1/8 0/5 1/5, loop to its pair 0 (a 26-tick cycle: 8, 8, 5, 5).

`dm00_txt_en.bin`: one font (34 tiles, first tile 512, palette row 4: 0, $FFFE, $FDEC, $D940; text uses colour 1 only); 29
pages 32x7, **no control codes** (they are pictures of text, not a message file: no writer is needed). Colour entry 0:
4 frames of row-4 colour 1: $FFFE, $BDEE, $739C, 0. Set 0: script **0** 3/8 2/8 1/8 0/8 stop (IN); **1** 0/8 1/8 2/8 3/8
stop (OUT); **2** 3/1 0/1 stop (POP); 3 0/1 3/1 stop (unused).

Pages (`S/story_text_pages.png`; page 0 blank): 1 DR. WILY: "I'M SO SORRY. PLEASE FORGIVE ME!" · 2 IT IS THE YEAR 20XX,
AND THE WORLD BREATHES A COLLECTIVE SIGH OF · 3 RELIEF NOW THAT MEGA MAN HAS ONCE AGAIN PUT AN END TO DR. WILY'S PLANS ·
4 FOR WORLD DOMINATION. · 5 BUT THEN... · 6 ROBOTS START GOING WILD ALL OVER THE WORLD! COULD THIS BE DR. WILY · 7 UP TO
HIS OLD TRICKS!? · 8 DR. LIGHT'S LABORATORY · 9 MEGA MAN: "DR. LIGHT! IT'S YOUR ROBOTS!" · 10 DR. LIGHT: "YOU'RE RIGHT,
THOSE ARE THE ROBOTS I CREATED!" · 11 DR. WILY: "LADIES AND GENTLEMEN, THIS IS NOT MY DOING! · 12 THESE ROBOTS ARE DR.
LIGHT'S CREATIONS. THIS PROVES HE'S HAD · 13 EVIL DESIGNS ON THE WORLD ALL THIS TIME!" · 14 DR. LIGHT: "IT'S TIME I TURNED
MY EFFORTS TO WORLD · 15 DOMINATION. WHY DON'T YOU JOIN ME, DR. WILY!" · 16 DR. WILY: "I CAN'T JOIN YOU. I'VE CHANGED MY
EVIL WAYS. · 17 YOU NEED TO STOP THIS NONSENSE!" · 18 DR. WILY: "I, DR. WILY, HAVE CREATED MY OWN ROBOTS · 19 TO STOP DR.
LIGHT. BUT ONLY YOUR DONATIONS CAN HELP ME COMPLETE THEM. · 20 ONCE MY ROBOTS ARE FINISHED, THEY WILL SAVE THE WORLD!" ·
21 ROLL: "WE GOT ANOTHER CALL! THE PHONE IS RINGING · 22 OFF THE HOOK!" · 23 AUTO: "PEOPLE KEEP CALLING DR. LIGHT TO
COMPLAIN! · 24 WHAT SHOULD WE DO?" · 25 MEGA MAN: "FOR STARTERS, I'M GOING TO DO SOMETHING ABOUT · 26 THOSE ROBOTS!" ·
27 DR. LIGHT: "THANKS, MEGA MAN! BE CAREFUL OUT THERE! YOU · 28 HAVEN'T DONE THIS IN AWHILE."

### 4.2 The scrolling city (states 6-$D)

BG3 is 32x64 cells. The line table (states 6, 7 and the skip from them): lines **0-159 = BG3VOFS**, lines **160-223 =
240**. Screen line y shows map line y + offset. The text page sits at map rows 51-57 (lines 408-463), so it is always at
screen lines 168-223 (row 50 = lines 160-167 is empty). VOFS: 0 until frame 577, **VOFS = F − 578 for F = 578..817**, 240
from 818 (no table then; the whole screen at 240, which gives the same picture). So the picture pans down from the sky
(map lines 0-159) to the street (240-399) at 1 line a frame, only in lines 0-159; lines 160-223 stay the text band.
Equivalent for the overlay: picture 1 with dy = −VOFS clipped to lines 0-159; page at row 21.

### 4.3 The colour script player (`800C9EEC` start, `800C9F8C` tick; state byte +7)

Start: pos 0, ticks = t0 + 1; state 0. Tick: ticks−1; when it reaches 0, pos+1 and ticks = t(pos) ($FF: stay, state 3;
$FE: pos = the pair's frame byte). On the last real pair (the next is $FF), the state becomes 1, then 2 at ticks = 2,
and **3 at ticks = 1**. Result, after k ticks (k ≥ 1), the frame is the one at `t = k−1` in `mm6_shop_motion_frame`'s
sense (pair i covers t in [Σt<i, Σt≤i)), before any tick it is pair 0's; **finished (3) at k = Σt** (IN/OUT 32, POP 2,
city 140, explosion motions 28). After the slot is freed, its last colours stay in the palette.

### 4.4 Sprites: set $60 (objects class 12, update `800E3C28`)

`obj_dat.bin` / `obj_fnt.bin` part $60. **Its font part holds three font headers** (at +0, +$14, +$28; tiles at
header + u32, palette at header + 12 + u32): frame header byte 3 selects which (frames 0-15: font 0, 16: font 1, 17-18:
font 2). Motions: 0 = frame 16 (a green ▶ "play" mark); 1 = 17/10 18/10 loop (a ringing phone handset with sparks);
2-5 = explosions (4n+0/2 4n+1/2 ×5, 4n+2/4, 4n+3/4, stop; 28 ticks): white flashes shaped to the skyline
(`S/story_set60_frames.png`, `S/story_expl_zoom.png`; on the city: `S/story_city_anim.png` bottom row).

| kind | made in | position | behaviour | removed when owner state ≥ |
|---|---|---|---|---|
| 0 | $1D | 128, 112 (frame 16's pieces at x 224, y 16) | blinks: shown 17 frames, then hidden 9 / shown 9 | $22 |
| 1 | $27 | 128, 112 | motion 1 (frame 17 at once, 18 after 10, loop 20); **SE $16** twice in its first frame, then every 61 frames | $2C |
| 2-5 | $A | 136, 160 | hidden; after a delay of **0, 56, 28, 84** frames (kinds 2, 3, 4, 5): shown, motion = kind restarted, **SE $13**; every **113** frames again; hidden the frame after its motion finishes (shown 28 frames) | $E |

Objects update after the state code in the same frame (so a kind made in state $A updates in that frame) and are drawn
over BG3 (inferred) and dimmed with it (inferred).

## 5. Timeline of an idle run (English)

| frame | event |
|---|---|
| 0 | song **$1D**; picture 0 (Wily begging), page 1 drawn (black); fade in 0-31 (brightness = F+1) |
| 33 | + skips from here on (state 2 set +$274 in frame 32) |
| 92-123 | page 1 fades in (white 116); held; fades out 363-394 (black from 387) |
| 394-425 | fade out; black 426-485 |
| 486 | picture 1 (city, sky), page 2 drawn (black); fade in 486-517; still 518-577 |
| 578-817 | **scroll** VOFS 0→239 (240 from 818) |
| 878 | page 2 fades in (white 902-1156), out to 1180 |
| 1240, 1603, 1966 | pages 3, 4, 5 (period 363) |
| 2269 | page 5 gone; **city colour animation** (day 2269-2288, frame 1 2289, 3 2309, 5 2329, 7 2349, 9 2369, night 2389-); **song $1D fades out over 128** |
| 2528 | stop $1D; page 6 (white 2552); **explosions**: SE $13 at 2528, 2556, 2584, 2612, then each +113 (2641 2669 2697 2725, 2754 ... 3262) |
| 2890 | page 7 (white 2915; gone 3193) |
| 3193-3224 | fade out (explosions go on); black to 3284 |
| 3285 | picture 2 (lab), page 8 drawn; objects removed; fade in 3285-3316 |
| 3377 | **song $1F**; page 8 fades in (white 3401), out 3648-3679 |
| 3679-3710 | fade out; black to 3770 |
| 3771 | picture 3 (TV news), page 9 drawn (black); fade in 3771-3802 |
| 3864 | page 9 appears (POP) |
| 4164 | page 10 replaces it |
| 4405 | **TV static** (screen 4) + **SE $19**; flicker 4405-4554 |
| 4555 | Wily on the TV (screen 5) |
| 4615, 4915, 5216 | pages 11, 12, 13 (instant) |
| 5457-5488 | fade out (page 13 stays); black to 5548 |
| 5549 | picture 6 (video), page 14 (black), ▶ blinking; fade in to 5580; page 14 appears 5642 |
| 5942, 6243, 6544 | pages 15, 16, 17 |
| 6785-6816 | fade out; black to 6876 |
| 6877 | picture 7 (Swiss bank), page 18 (appears 6970); ▶ removed |
| 7270, 7571 | pages 19, 20 |
| 7812-7843 | fade out; black to 7903 |
| 7904 | picture 8 (Auto, Eddie, Roll), page 21 (appears 7997), phone: **SE $16** 7904 (×2), 7965, 8026, ... every 61 ... 9185 |
| 8297, 8598, 8899 | pages 22, 23, 24 |
| 9140 | **song $1F fades out over 256**; screen fades out 9140-9171; black to 9231 |
| 9232 | stop $1F (cut); **song $20**; picture 9 (Mega Man, Beat, Rush), page 25 (appears 9325); phone removed |
| 9625, 9926, 10227 | pages 26, 27, 28 |
| 10468 | **song $20 fades out over 128**; held 90 frames (10468-10557) |
| 10558-10589 | fade out; black 10590-10650 |
| 10650 | stop $20; objects removed; **mode 5** (title) |

Total **10651 frames** (frames 0-10650 in mode 3). Every frame of the run, with its picture, VOFS, page, colours and
sprites, is in `S/rows.pkl`; `S/story_frames.png` and `S/story_frames2.png` are 36 frames of the run rendered from the
files (they match the description above).

## 6. Skip and the end

- At the top of every call: if +$274 and **+ pressed** (bit $40 of $8031A600): if the state is 6 or 7, +7 = 1; state =
  **$32**. Allowed from frame 33 to the end (also during state $30).
- State $32: brightness −1 a frame (from wherever it is); while +7, the line table is rebuilt (the scroll split stays).
  The frame brightness is 0 at entry: remove objects, stop the current song and $1D, $1F, $20 **at once** (no music
  fade), free colour animations 0 and 1, **mode 5**. So a skip takes brightness + 1 frames (≤ 33). Objects keep running
  during it (explosions and the phone go on; their removal rule ignores state $32).
- The end (state $30) and the skip both go to **mode 5, sub-state 0**: the title (`TITLE_MM9.md` 3), which sets its own
  brightness 0 and fades in. The title left idle 1366 frames returns to mode 3, sub-state 0: the story again.

## 7. C structure for the remix

One file (`mm6_story9.c`, or inside the MM9 title host) in the `mm6_ending9.c` style: a small state record stepped once a
frame, the picture painted from the state alone with the `mm6_s9_*` helpers. The state machine can be transcribed 1:1
from `S/sim.py` (≈ 40 states share 6 patterns: setup, fade in, hold, next page, fade out, end): ~350-450 lines.

```c
typedef struct { uint8_t st, bright, pages, page, next, ok, scrolled, pic, tv, row;
                 int16_t timer, timer_b; uint16_t vofs, frame;
                 struct { uint8_t on, what, script; uint16_t k; } anim;        /* what: text, city, static; k ticks */
                 uint8_t txt, city, stat;                                      /* colour frames last written */
                 struct { uint8_t on, kind, vis; uint16_t t, a, b, mt; } obj[4]; } Story9;
```

Drawing a frame: `mm6_s9_clear()`; `mm6_s9_palette(F9_STORY, font)`; city: `mm6_s9_colors(F9_STORY, 0, city, 0)`; picture
(`dy = −vofs`, lines 0-159 only for picture 1); TV: `mm6_s9_rect(72, 72, 184, 144)` then screen 4/5 at (9, 9) with
`mm6_s9_colors(F9_STORY, 1, stat, 1)` while the static runs; text: `mm6_s9_palette(F9_STXT, 0)` (row 4),
`mm6_s9_colors(F9_STXT, 0, txt, 4)`, page at (0, 21) for every scene (the row-51 placement shows there); sprites
`mm6_s9_sprite(0x60, motion, tick, x, y, 0, 0)`; `mm6_s9_fade(bright)`. Sound: `mm6_s9_song($1D/$1F/$20)`,
`mm6_s9_sfx(0x13 / 0x16 / 0x19)`.

Helpers to add or change:
1. **Files**: `demo00.bin` (80984, $BDA80424) and `dm00_txt_en.bin` (14568, $D9E79F08) in `k_file`, and a **per-file
   part layout**: these two have fonts in part 0, screens in 1, colour frames in 3, scripts in 4 (`mm6_s9_screen`,
   `mm6_s9_palette` and `mm6_s9_colors` hard-code screens 0, fonts 1, colours 4). The same fix serves `title_usa.bin`.
2. **A line clip for `mm6_s9_screen`** (draw only lines y0..y1), for the city's lines 0-159. No 512-wide screen is needed:
   picture 1 is 32x56 (tall), not wide.
3. **Colour-script frames** with MM9's tick rule (4.3): frame after k ticks, finished at Σt. The scripts are tiny: write
   them as numbers in the C as the ending does, or read part 4.
4. **`mm6_s9_sprite` with several fonts per set**: set $60's frame header byte 3 picks font header 0/1/2 (tiles and palette
   per header); `set_tiles` now assumes one header of 12 or 20 bytes, which is wrong for set $60 (its first header says
   tiles at +$3C).
5. **A song fade-out over N frames** (128 and 256); `mm6_music9_fade()` has one fixed rate.
6. No text writer and no message parsing: the pages are screens.

Input: the skip is MM9's +; map it to the remix's START (as the title prompt) and allow it from frame 33.

## 8. Open questions

- **Backdrop**: empty pixels are assumed black. Colour 0 of row 0 is $F83E (magenta) in four fonts; if the engine drew
  palette 0 as the backdrop, pictures 0, 3, 6, 7, 9 would sit on magenta, which cannot be meant. The GX clear colour was
  not traced.
- **Frame order**: the colour commit (`800E7FA4`) and the line table are taken to apply in the same frame as the mode
  code that sets them (one frame of offset is possible).
- **Sound**: `800D5838` as "stop with N-frame fade" and `800D5798` → `800D49F8` as "stop" are inferred from their
  shape (NW4R). Song $1F is stopped 92 frames into a 256-frame fade (cut at partial volume) if that reading is right.
- **Line-table flag 2 = vertical** is inferred (the title's flag 1 is horizontal); the picture it gives is coherent.
- **Sprites**: drawn over BG3, dimmed by the brightness, view = identity, and the hide timing of the explosions (the object
  motion player `800E94CC` was not read; the same player as the colours was assumed): all inferred.
- Mode 3 is also entered after a new game's name entry (`80036BFC`); what follows its end there was not traced.
- Other languages differ only in the tables of 2 (page counts and times) and the text file; not checked further.
