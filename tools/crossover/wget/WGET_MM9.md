# Mega Man 9: its weapon-get screen, and how to show any game's weapon on it (research for the NES Remix)

Sources: the DOL (`mm9-files/mm9-game.dol`, read with `tools/crossover/mm9/mm9lib.py` / `ppcdis.py`), the matching decomp
`mm9decomp` (C for 80097C94, 80097CAC, 80097FCC, 800E2044, 800E214C, the shot scripts 800E2988-800E3814; the rest read as
disassembly), and the files `game/02_0000000d/st_start_en.bin`, `obj_dat.bin`, `obj_fnt.bin`, `font_pal.bin`.
Scratch (renders, disassembly): `/home/david/mm9-select-test/wget/mm9/` (`mega_frames.png`, `st_text.png`, `st_tiles.png`,
`st_map0.png`, `*.s`, `render_wget.py`, `render_st.py`).

**Verified** = read in the code or data (an address or offset is given). **Inferred** = follows from what was read but was
not watched in MM9 running. MM9 coordinates are its 256x224 picture; the NES Remix shows it 8 lines lower (as `mm6_intro9.c`).
Frame counts are NTSC (the US release); PAL values differ (below).

## 0. Answer in one paragraph

MM9's weapon-get screen is demo scene 6 (`80097C94`), a sibling of the boss intro: the same black sky, the same blue band
opening from the middle and the same drifting stars (its two drawing routines are byte copies of the intro's), from the same file
`st_start.bin`. Mega Man (the normal stage sprite, not a big picture) beams in at the centre of the band, closes his eyes,
"YOU GOT A NEW WEAPON!" types out above him (row 9), he flashes white 4 times, glows into the weapon's two colours, the weapon
name types out below him (row 18), and he fires the weapon to the right twice (once for Black Hole Bomb and Jewel Satellite)
into an empty screen. No enemy, no target. Song 4 (GET WEAPON) plays from the first frame. About 734 frames (12.2 s).
For a foreign weapon: the backdrop and text are easy (the font is the NES-style one, and `font_pal.bin` has the same glyphs plus
F, Q, V, digits and punctuation); Mega Man's colours are just two colours (light, dark); the demo is best left to MM6's engine,
which already runs every weapon in MM6's own weapon-get demo.

## 1. Where it lives (Verified)

| What | DOL address | DOL file offset |
|---|---|---|
| Demo-scene table (11 handlers); entry 6 = weapon get | 80273618 (+0x18 = 80273630) | 0x26F6F8 |
| Scene handler: `lbl_804ECDC8[state]` = {init 80097CAC, run 80097FCC} | 80097C94 | 0x8E4B4 |
| Init | 80097CAC | 0x8E4CC |
| Run (8 steps, below) | 80097FCC | 0x8E7EC |
| Band opening: per-line scroll table, 224 entries | 80098294 | 0x8EAB4 |
| Band + stars (34 strips) | 800986B8 | 0x8EED8 |
| Flash / colour script / name load (tick `obj+3`) | 80098B10 | 0x8F330 |
| Type line 1 (row 9) / line 2 (row 18) | 80098F4C / 80098FD4 | 0x8F76C / 0x8F7F4 |
| Star table (32 x {u16 line, u16 speed/256}) | 802744A8 | 0x270588 |
| File names by language (`st_start.bin`, `_en`, `_fr`, `_ge`, `_it`, `_sp`) | 80274470 | 0x270550 |
| Colour-script per weapon `01 02 03 05 04 06 07 08` | 804ECDC0 | 0x2BA4E0 |
| Name map per weapon `11 10 0A 0E 0B 0F 0C 0D` | 804ECDD0 | 0x2BA4F0 |
| Mega Man object: create | 800E2044 | 0xD8864 |
| Mega Man object: main (14 steps, jump table 802816EC) | 800E2264 | 0xD8A84 |
| Object states: 0 Mega Man, 1-8 the shots | 8028169C | 0x27D77C |
| Weapon sprite sets `$101 $102 $103 $105 $104 $106 $107 $108` | 80281678 | 0x27D758 |
| Weapon palette rows `3 6 7 9 8 10 11 12` | 802816C0 | 0x27D7A0 |
| Player palettes, 16 bytes a row (8 colours RGB5551) | 8027EBA8 | 0x27AC88 |
| Player sprite sets `$140 $141 $180` (by player type 0/1/2) | 804ED3B8 | 0x2BAAD8 |
| "White" flash colours `FFFE` x4 | 804ED3C0 | 0x2BAAE0 |
| Tornado Blow start places (4 x {s32 x, s32 y}, 8.8) | 80281728 | 0x27D808 |

- The init: loads `st_start_xx.bin` (`fn_800AA554(lbl_80274470[language])`; `_en` is byte-identical to `st_start.bin`, 4880
  bytes; `_sp` is 4944) to the buffer at `*(80316D78+0x3004) + 0xCD5000`, sets layer `$38` up, draws map 0, copies map 9 into
  its work buffer (`obj+0x10F4`), loads BG palette rows 0-1 from the file, starts song 4, starts colour script 0 (10 for player
  type 2), creates the Mega Man object `fn_800E2044(obj, n, 0)` where `n = (obj+0x2154 & 0xFFF) - 1` = the stage slot
  (0 Magma, 1 Hornet, 2 Galaxy, 3 Tornado, 4 Jewel, 5 Splash, 6 Plug, 7 Concrete: the crossover's `mm6x_mm9_stage` order).
- Exit: `fn_800D56A4(4)` (stop song 4) and `fn_8008C07C(obj, 0x108)` = scene 8, state 1 (80273638 -> 8008C1CC). What scene 8
  is was not followed (Inferred: back towards the stage select / save).
- `n >= 0xE` skips the decrement and the name load (a dead path; MM9 has 8 weapons).

## 2. The file: `st_start.bin` (Verified)

Archive header: u32 6, offsets >> 1. Offsets in `st_start_en.bin`:

| Part | Offset | Content |
|---|---|---|
| 0 maps | 0x020 | u32 table of 18 map offsets (from 0x20); a map = u16 x, y, w, h, then cells (`tile << 6`, $20 vflip, $10 hflip, palette in the low 4 bits) |
| 1 tiles | 0xD38 | 20-byte header (`+4` u16 $A0 = tile bytes / 8 -> 40 tiles), 40 4bpp tiles at 0xD4C; palette header at 0xD44 -> palette at 0x124C, 0x40 bytes = BG rows 0-1 |
| 4 colour frames | 0x128C | one list: 12 frames, colours 1-2 of BG row 1 |
| 5 colour scripts | 0x12C4 | 12 scripts, script k = frame k held |

Maps: 0 the 32x32 backdrop (offset 0x068; band = 4 rows of tile 38 in palette row 1, stripes tiles 8-11, stars tiles 1-7);
1-8 the boss names (boss intro); **9 "YOU GOT A NEW WEAPON!"** (0x0AB0); **10-17 the weapon names** (0x0AF8, 0x0B40 ... 0x0CF0,
every 0x48): 10 BLACK HOLE BOMB, 11 JEWEL SATELLITE, 12 PLUG BALL, 13 CONCRETE SHOT, 14 TORNADO BLOW, 15 LASER TRIDENT,
16 HORNET CHASER, 17 MAGMA BAZOOKA. Each is one 32-cell row, the text centred: start column = (32 - length) / 2 (checked on all
nine: 21 chars at col 5, 15 at col 8, 13 at col 9, 12 at col 10, 9 at col 11).

Palette (RGB5551 as `mm6_scene9.c rgb()`): row 0 = 0000 21FA 3DFE FFFE (black, blue, light blue, white: the stripes, stars and
letters, letters are colour 3 = white); row 1 = 07C0 20E2 3DFE (band fill = colour 1 = 20E2, dark navy).

Colour frames (part 4): colour 1 is 20E2 in all 12 frames; colour 2 is 002A (frame 0, blue), 0000 (1-8), 3DFE (9), A000 (10,
red), 739C (11, grey). **Open**: no cell of map 0 uses row 1 colour 2 (only tile 38, pixel value 1), so whether the "flash"
scripts (11 grey / 0 or 10 back, then 1-8 black) show anywhere could not be settled from the data. A capture of the real MM9
would settle it. If the effect is invisible, nothing is lost by leaving it out.

## 3. The font (Verified)

Tiles 12-37 of the file: `G A L X Y M N J E W P U C O R T D S H B L K T I Z !`. So 23 letters
(A B C D E G H I J K L M N O P R S T U W X Y Z) and `!`; **no F, Q, V, no digits, no `.` or `-`**. L and T exist twice: tiles
$0E / $1B (used by the boss names) and $20 / $22 (used by most weapon names); one of each pair is 1 px further right.
Tile 0 is the space.

`font_pal.bin` (1 bpp, bit 0 left, glyph g at 0x20 + 8g; `mm6_s9_glyph`) is the same font: 24 of the 26 tiles above are
bit-identical to its glyphs (A = 11 ... Z = 36, `!` = 37; the two 1-px-shifted duplicates are the exceptions). It also has
`0`-`9` = 1-10, F = 16, Q = 27, V = 32 and ASCII punctuation from 37 (`!`) on, so `-` = 49, `.` = 50, `,` = 48. Any weapon name of
any game can be written in MM9's own letters (as 1 bpp in colour 3, white).

Longest name: a row shows columns 2-31 (30 cells; columns 0-1 are never copied). Centred as MM9 centres, **28 characters**.
MM9's longest are 15 (BLACK HOLE BOMB, JEWEL SATELLITE); the crossover's longest full names (QUICK BOOMERANG, SILVER TOMAHAWK,
BLIZZARD ATTACK, 15) fit easily.

## 4. The screen, step by step (Verified; frame numbers Inferred from the counters, +-1)

Run routine 80097FCC, `obj+2` = step, `obj+8` = timer, `obj+4` = fade (0-32, brightness). Every frame after the switch it runs
the object pools (`804EE948`, `804EE730`), so Mega Man moves from frame 1.

| Step | Frames | What |
|---|---|---|
| 0 | 1-15 | fade in (+2 a frame to 32), band closed (80098294) |
| 1 | 16-46 | band opens from the middle: half-height h = timer*24/256, timer += 8 (32 frames). Lines 0x58-h .. 0x88+h show; same table as the intro |
| 2 | 47-61 | stars start drifting (800986B8), 15 frames |
| 3 | 62-92 | 31 frames |
| 4 | 93-219 | 127 frames; **line 1** typed: map 9 cell k (column 2+k) at about frame 93+4k, 30 cells; the letters (cols 5-25) from ~frame 105 to ~185. No sound per letter |
| 5 | 220-418 | 199 frames. 80098B10 tick 0 = frame 220 (below). **Line 2** (the name) typed from frame 220+71 = 291, a cell every 4 frames, done ~407 |
| 6 | 419-717 | 299 frames: 80098B10 keeps running; Mega Man's demo goes on |
| 7 | 718-733 | fade out (-2 a frame); then stop song 4, scene 8 |

PAL (VIGetTvFormat 1): step 2 = 13, step 4 = 106 (0x6A); the rest equal.

80098B10 (`obj+3`, a u8 tick counted from step 5's first frame):
- ticks 0, 16, 32, 48: colour script 11 (grey) and `obj+6` = 1 (Mega Man **white**);
- ticks 8, 24, 40: colour script 0 (10 for player type 2) and `obj+6` = 2 (Mega Man **his own colours**);
- tick 56: copies the weapon's name map (`804ECDD0[n]`) into the line-2 buffer, colour script `804ECDC0[n]` (all black frames),
  `obj+6` = 3 (Mega Man takes **the weapon's colours**).
- The tick is a u8: it wraps at 256, so ticks 256-312 (frames 476-532, in step 6) repeat the colour scripts and `obj+6` writes.
  Mega Man no longer looks at `obj+6` by then; only the (unsettled, section 2) colour scripts would show it.

The stars: 800986B8 equals the intro's 8008BAF0 except the table address; the table at 802744A8 is entry-for-entry the intro's
80273598: 32 strips, lines 19-64 and 163-208 every 3, speeds 391-872 /256 px a frame (moving left). Aside: `mm6_intro9.c` says its
speeds are made up; the real ones are this table.

## 5. Mega Man (Verified unless marked)

Object type $0B in pool `804EE948`, created by 800E2044: `obj+0x14` = player type (0 / 1 / 2 by `fn_800B58F8(player, 0/1)`;
2 is Proto Man by its sprite set $180 and its red band, Inferred), `obj+0x15` = n, `obj+0x88` = 0 (state 0 = 800E2264). It
loads the sprite sets `$140|$4000` (player) and `80281678[n]` (the weapon's shot set).

Place: x 0x8000, y 0x7C00 (8.8) = **(128, 124)**, facing right (`+0x54 |= 0x400`, flip flag). His sprite set `$140` in
`obj_dat.bin` / `obj_fnt.bin` (12-byte font header, no palette: colours from 8027EBA8). Steps of 800E2264:

| Step | What |
|---|---|
| 0-1 | his own palette (row 0 of 8027EBA8; +0x100 = row 16 for type 2); spawn an effect object (`fn_80041028`, type 2 in pool 804EE730) at his place and wait until its state >= 2 (Inferred: the warp-in beam) |
| 2-3 | motion $13 = frame 0 (standing), 120 frames |
| 4-5 | motion $14 = frame 31 (eyes closed); follow `obj+6` of the screen: 1 -> white (804ED3C0), 2 -> his palette; 3 -> next |
| 6-7 | motion $1A = frame 33 (white glow, 4 ticks), frame 32 (sparkles, 5 ticks); palette = `8027EBA8 + 16 * 802816C0[n]`; wait for the motion's end |
| 8-9 | motion 0 (stand, blinking), 120 frames; repeats = 0 for n = 2 (Black Hole) and 4 (Jewel), else 1 |
| 10-11 | motion $0A = frame 7 (shooting); spawn the shot (type $0B, state n+1) at (+21, -11) px (type 2: +13, -7); 20 frames |
| 12-13 | motion 0, 90 frames; then back to step 8 if a repeat is left (the repeat is set again at step 9, so it keeps firing every 230 frames until the screen ends) |

Renders: `mega_frames.png` (frames 0, 7, 31, 32, 33). Palette loads are 8 bytes (`fn_800BAFDC(src, $200 + 32*row, 8)`), so
only colours 0-3 change; 6 (white, FFFE) and 7 (skin, FF28) stay. **Colours 2 = light, 3 = dark.**

| Weapon (n) | Row | Light | Dark |
|---|---|---|---|
| normal Mega Man | 0 | 3DFE (57,189,255) | 03BA (0,115,238) |
| Proto Man base (type 2) | 16 | BDEE (189,189,189) | D940 (222,41,0) |
| 0 Magma Bazooka | 3 | FCCE (255,156,57) | E016 (230,0,90) |
| 1 Hornet Chaser | 6 | FFFE white | F5CE (246,189,57) |
| 2 Black Hole Bomb | 7 | A47E (164,139,255) | 803C (131,0,246) |
| 3 Tornado Blow | 9 | FFFE white | 4ED2 (74,222,74) |
| 4 Jewel Satellite | 8 | FFFE white | 0776 (0,238,222) |
| 5 Laser Trident | 10 | F5CE (246,189,57) | 5CBE (90,148,255) |
| 6 Plug Ball | 11 | FFFE white | F3FE (246,123,255) |
| 7 Concrete Shot | 12 | BDEE (189,189,189) | 739C (115,115,115) |

The weapon colours are the same rows for every player type (step 6 does not add 0x100).

Timeline (Inferred): he is waiting with eyes closed well before frame 220 (beam-in + 120 frames). Flash frames 220-275,
weapon colours and glow at 276-284, stands 120, **first shot at ~frame 405**, second at ~635 (none for Black Hole / Jewel), the
screen ends at 733.

## 6. The demo shots (Verified from the decomp C, sounds by `include/game/sound.h`)

All are object type $0B with a state; they need no terrain and hit nothing. "Off" = x > 288 px (0x12000) or y < -32.

| State | Weapon | Set | Sound | Motion |
|---|---|---|---|---|
| 1 (800E2988) | Magma Bazooka | $101 | $26 SE_M_BAZOOKA | 3 fireballs: right, and at +-0x1C/256 of a turn (~39 deg), 4.75 px/f |
| 2 (800E2BF4) | Hornet Chaser | $102 | $27 SE_H_CHASER | one hornet at angle $E8 (up-right), 2 px/f |
| 3 (800E2D50) | Black Hole Bomb | $103 | $28 looped, then $29 | right at 0.75 px/f for 60 frames, then opens (motion 1) for 240 frames, in place |
| 4 (800E2EE0) | Tornado Blow | $105 | $2B SE_T_BLOW | 4 tornadoes start at (128,224) + 80281728 = (28,184), (78,264), (178,144), (228,304); rise, accelerating 0.375 px/f^2 to 5.5 px/f, gone above y -32 |
| 5 (800E3178) | Jewel Satellite | $104 | $2A SE_J_SATELLITE | 4 gems spawned; timer 150 frames (Inferred: they circle him, then leave; not read in detail) |
| 6 (800E35A4) | Laser Trident | $106 | $2C SE_L_TRIDENT | right, 1 px/f + 0.5 a frame up to 6 px/f |
| 7 (800E36E4) | Plug Ball | $107 | $2D SE_PLAZMABALL | falls at 4.5 px/f to y 118 (0x7600), then right at 4.5 px/f |
| 8 (800E3814) | Concrete Shot | $108 | $2E, then $15 SE_CEMENT_CONGEAL | arc: 3.5 px/f right, gravity 0.25 px/f^2, lands at y 118; hardens (motion 1), block 42 frames, cracks 30, 8, gone |

y 118 is the floor line under Mega Man's feet; nothing is drawn there. Mega Man makes no sounds of his own on this screen.

## 7. Music and sounds (Verified)

- `fn_800D5564(4)` at init: music set 4 of table 802805C0 = **song 4 = `M9_GETWEAPON`** (`src/mm6_music9.h`); `fn_800D56A4(4)`
  stops it at the exit. `mm6_music9.c` already plays it (MM6 request $16).
- The effects are those of section 6; nothing on the typing or the flash.
- **Open**: the song's length and whether it loops were not measured; the screen is 12.2 s.

## 8. Showing any game's weapon on MM9's screen (proposal)

**Backdrop and band.** Reuse `mm6_intro9.c`'s `background(t)`: its picture is the same file and the same routines (80098294 =
8008B6CC and 800986B8 = 8008BAF0 but for the identical star table). It cuts the picture into NES tiles (<= 256) and nametable, so
MM6's sprites still draw on top. The steps of section 4 map onto its T_OPEN / T_STARS clock.

**Text.** Line 1 = map 9's cells (columns 2-31, row 9 = MM9 y 72, NES y 80). Line 2 = the weapon's full name, centred at column
(32 - len) / 2 on row 18 (MM9 y 144, NES y 152), each letter from the st_start tiles where they exist and from `font_pal.bin`
for F, Q, V, digits, `-`, `.` (same glyph shapes). Type both as MM9 does: a cell every 4 frames from column 2. Being BG tiles, they
fold into the same tile cut as the backdrop (letter colour = white on the band).

**Mega Man's colours.** MM9 changes only light and dark (colours 2, 3). For a foreign weapon: the weapon's NES pair
`k_wpn[k-1].pal[1], pal[2]` (`src/mm6_weapons_data.h`; MM5 from its ROM) is the light / dark pair, exactly what
`apply_palette(k)` (`src/mm6_weapons.c`) writes to MM6's sprite palette 0. The MM9 flash: 7 switches 8 frames apart between white
(light = dark = $30) and the normal colours, then the weapon's. For MM9's own weapons the table above gives MM9's real colours,
should an RGB path (scene9) be used instead.

**Mega Man and the demo.** Two ways:
1. *Recommended:* keep MM6's demo machinery for every weapon (the remix already runs any weapon there: `on_get_demo`, 3B:BE42,
   player object type $04, object loop $F0 frames with B pressed on a timer). Move the player to MM9's place (x 128, NES y ~132,
   facing right), retime B to MM9's cadence (first shot ~185 frames after the flash, then every 230), and draw the MM9 backdrop
   behind it. The MM9 weapons (50-57) already exist in MM6's engine (`mm6_wpn9*.c`), so they go the same way and nothing in MM9's
   demo objects has to be ported. Needs a floor at his feet for weapons that fall (Plug Ball, Concrete, MM6's own Flame Blast
   etc.): check what MM6's demo stands on (its map is page 7).
2. *MM9's own demo only for MM9 weapons:* port section 6 (eight small scripts, no terrain) and draw Mega Man from set $140
   (frames 0, 7, 31, 32, 33, as the rope platforms do via `mm6_enemies9x.c`). Gives the glow/sparkle frames and MM9's exact
   shots, but a second path for 8 of 57 weapons. Optional polish on top of 1.

The painted 256x224 path of `mm6_scene9.c` (castle map, post screen) replaces MM6's whole picture, so MM6's sprites would not
show; it fits only if the demo is MM9's own (way 2) or if scene9 learns to keep MM6's sprite layer.

**Song**: `M9_GETWEAPON` through `mm6_music9` from the first frame; stop it at the end as MM9 does.

## 9. Open questions

1. Where (if anywhere) the colour scripts show: BG row 1 colour 2 is used by no backdrop cell (section 2).
2. The warp-in effect (type 2 object, `fn_80041028`, its `$144`): what it looks like and how many frames it takes.
3. Song 4's length / loop.
4. Jewel Satellite's demo motion (800E3178, not decompiled) in detail.
5. What scene 8 (8008C1CC) is, i.e. where MM9 goes after the screen (irrelevant to the remix, which returns to MM6's flow).
6. Nothing was checked against a recording of MM9 itself; the frame numbers come from the counters.
