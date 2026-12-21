# Mega Man 4: intro, title screen and password screen (research for the NES Remix)

Research only (2026-12-20). Covers what MM4 plays from power-on to its title, the title itself, the
"MEGA MAN NES REMIX" logo plan, the title font and menu, the password screen (added to the scope: the remix's
post-stage screen in MM4's look), and how much of the existing MM4 scene model (`src/mm6_scene4.c`,
`src/mm6_scene4_int.h`, `src/mm6_ending4.c`) can host it.

Sources: disassembly `/home/david/code/mega-mega-man/mm4` (bank $39 title/menus, bank $1B story cinematics,
fixed bank), the user's ROM `Mega Man 4 (USA) (Rev 1).nes`, and headless runs of the native recomp
`/home/david/code/mega-mega-man/MegaMan4NESRecomp/build/MegaMan4Recomp` (with `--mem-out` dumps of RAM, CIRAM,
CHR RAM, palette and OAM). **Verified** means checked in a ROM dump or a recomp run. **Inferred** means read from
the disassembly only.

**Rev 1 vs the disassembly.** `src/mm6_crossover4.c` records that Rev 0 and Rev 1 differ in 3 PRG bytes only
(bank $2C $B74A, $FFF0-$FFF1). None of them is in code or data used here. Bank $2C is used by visual set $57, but
only bytes $9800-$9FFF, which do not include $B74A. Every table below was read from the Rev 1 ROM.
ROM file offset = `0x10 + bank*0x2000 + (addr & 0x1FFF)`.

**Disassembly label warning.** In bank $39 the comments call `$2A` "mode / scroll config". `$2A` is really the
**screen number** inside the pseudo-stage that `nametable_write_setup` (CFB1) draws: `Z_SCREEN` in
`mm6_scene4_int.h`. In bank $1B, "CHR set N -> $2A" is the same thing: the screen to draw. In bank $39 `L_8495`,
`$10` is the *menu screen id* that indexes the `$884E` / `$8856` / `$8879` / `$872E` tables.

---------------------------------------------------------------------------------------------------------
## 1. Power-on to title, screen by screen

Flow: RESET → task `$C50C` sets `irq_enable`=1, maps bank $39 and calls `39:$8000` → `JMP L_800C`.

| # | screen | code | content | kept? |
|---|---|---|---|---|
| A | copyright | `39:L_800C`: `$10`=3, `$2A`=4, `L_8495` (forces visual set **$55**), `frame_wait_x 120` | "© CAPCOM 1991 / © CAPCOM U.S.A., INC. 1991 / LICENSED BY NINTENDO OF AMERICA INC." | **boot logo: left out** |
| B | CAPCOM PRESENTS | `$10`=0, `$2A`=1, `L_8495` (stage `$884E[0]`=$10, visual set $10, music $F0 = stop), `frame_wait_x 120` | "CAPCOM PRESENTS" logo | **boot logo: left out** |
| C | story intro | `39:L_8037: JSR call_bank_1B_then_39` (FDCD) → `1B:$8000 JMP L_8E36` | 5 scenes of pictures with teletype-style caption plates (below) | **intro: kept** |
| D | title | `$10`=1, `$2A`=2, `L_8495` → menu loop `39:L_804D` | MEGA MAN / IV logo, PRESS START / PASS WORD, helmet | **title: kept** |

Neither boot screen can be skipped: both use `frame_wait_x` and nothing reads the pad. The `L_8495` screen draw is
fade out (16 frames), OAM clear, rendering off, visual set, `L_85AD` reset, 32 frames of `nametable_write_setup`
(one column per frame), palette `$872E + id*32` → `$0620`, OAM list (`$8856/$885A[id]`), music `$8879[id]`, then
`palette_fade_in`. The exception is pseudo-stage ≠ $10 with `$2A`=2, which **copies the palette straight to $0600**.
That is the title's case, so **the title appears instantly with no fade** (verified: the first title frame is
already at full brightness).

### C. The intro, `1B:L_8E36` ($8E36, ROM 0x36E46)
All scenes use **fake stage $13** through `L_87F1` (stage_id=$13, then `L_87FB`): rendering off, `stage_init_visuals X`,
rendering on, 32 columns of `nametable_write_setup` one per frame, camera/scroll reset. Pseudo-stage $13 lives in
bank $33 (`$13|$20`). The screen comes from `$2A`. Palettes come from `L_8866` (32 bytes at `$8875+Y` → fade targets).
Actors are type **$60** (scene actor: animation only, no behaviour) with subtypes set by `entity_set_subtype` (F446).
Each frame is `entity_tick_frame` (FCE3).

| scene | `$2A` / visual set / palette Y | what | captions (plate, hold) |
|---|---|---|---|
| 1 "AD 200X" | 5 / $55 / $60 | black screen, box strip `$9422` (PPU $218C, 7 tiles "AD 200X", O for zero). 120 black → **music $0A** → fade in → 120 → fade out | — |
| 2 city | 0 / $55 / $80 | city skyline. Caption 0 drawn, fade in, 60, text fade out, 180. Then captions 1. Palette-anim programs **$B7-$BA** start on rows 0-3 (sunset to night). Then 2, 3. Fliers 0/1/2 (`L_92F0`, triples `$9482/$9485/$9488`, sound $37) and whoosh x4 (`L_9319`). Then captions 4, 5 | 0..5 |
| 3 capsule | 1 / $56 / $A0 | Rock in the capsule: slot 0 sub $33 at ($80,$47), slot 1 sub 7 at ($80,$77). 96 frames, fade in, captions 6, 7. Slot 0 sub 8 until anim phase 7, then sub $38. **Flash cycle**: 256 frames of 32-byte palettes from `$948B` (3 sets, `$60` bytes) | 6, 7 |
| 4 face | 2 / $56 / $C0 | Mega Man's face: slot 0 sub $34 at ($80,$8B). 120, fade in, 240. Sub 9 until phase $21, sub $37, 40 frames. **White ramp**: 4 steps x 10 frames of 8 colours from `$94EB` into BG/sprite row 0 | — |
| 5 highway | 3 / $57 / $E0 | (60 + 120 black frames before the draw.) Slot 0 sub 1 at ($7C,$4F), slot 1 sub 5 at ($80,$7F), slots 2/3 sub $0D at X $40/$C0 Y $2B (streaks, recycled by `L_9279`, which also alternates the eye-glint colours `$950B`). Fade in, **music $43**, captions 8, 9. Then pal-anim **$BB/$BC/$BD** on rows 0/1/3 (the sky). Slots 2/3 despawned. Slot 0 sub 2. **IRQ split: `scanline_counter`=$80, game mode $0A** (sky band scrolls by `$69` -= $10/frame). Run until program 0 ends. Sub 3, captions 10, 11, 12, 60 frames, sub 4 until phase 7, slot 0 sub $35, slot 1 sub 6 until slot-1 phase 2, slot 1 sub $36, 120 frames. **Music fade $F6**, **game mode $0B** (fly-off: camera +8/frame, both actors −8/frame and despawn at the edge) for 180 frames, fade out | 8..12 |
| exit | `$9231` | game mode 0, pal-anim slots cleared, live palette → targets, `L_9332` 60 frames, RTS to bank $39 → title | |

Caption plate, `L_9388`: the template `$942D` ($52 bytes, write-buffer records with blank rows) plus the string
(`$97AC/$97B9` lo/hi, 13 captions; `$FD` = next row, `$FF` = end; row offsets from `$9480`). The text colour is
`$060D`. It fades through `L_93C2` (in) and `L_93F1` (out), 5 steps x 10 frames each. `L_92D0` = fade old out →
60 frames → draw → fade in → hold X. The caption font is the BG font of these visual sets: digits/letters $0A-$23,
space = $00.

**Skip.** `L_9251` (called after nearly every wait) tests **`joy1_held & $10` (START held, not a new press)**.
`L_9332`, `L_92D0`, `L_9319` and the caption fades also cut their waits short while START is held. On START the
return address is replaced, so the RTS goes to **$9231**, the exit above. A, B and Select do nothing in the intro.
If START is still held, the exit's 60-frame wait is cut too.

**Idle title → attract loop.** The title waits **$04B0 = 1200 frames**. Then `queue_sound_param $F0` (stop) and
`JMP L_8037`: the **intro replays from scene 1. The two boot screens are not repeated.** There is no demo.

### Music (MM4 sound ids, verified in RAM `$D9` = last `queue_sound_param`)
- Intro part 1: **$0A** (from scene 1). Intro part 2: **$43** (from scene 5). Fade: $F6. Stop: $F0.
- Title: **$12** (`39:$8879[1]`; `DATA_REFERENCE.md` lists $12 as unnamed). CAPCOM PRESENTS: $F0. Stage select: $10.
- Menu: cursor blip **$2E**, confirm **$2A**. Intro SFX: $37 (flier launch), $42 (an unreferenced whoosh loop).
- Password screen: **$0D**. Game over: $0E (jingle), then $0D.

### 6. Reference frames (native recomp, Rev 1, headless from power-on)
Frame N = `--screenshot` index (`s_0NNNN.png`). Input lines are `FRAME BUTTONS`, and `-` releases. **`NONE` is not
accepted** (it silently kills the input file).

Idle (no input):

| frames | phase |
|---|---|
| 0-7 | power-on grey, then black |
| ~60-68 fade in; **68-208** | A copyright (boot) |
| **260-396** | B CAPCOM PRESENTS (boot) |
| 396 | intro starts (fade, draw scene 1 in black, 120 black) |
| ~557 fade in; **569-701** | scene 1 "AD 200X" (music $0A from ~557) |
| 748-760 | scene 2 city fades in |
| 832-852 caption 0 in, 1072-1092 out, 1172-1192 caption 1 in | captions (10 frames per fade step) |
| 1316-1772 | sunset palette animation |
| ~1960-2950 | fliers, captions 2-5 |
| 2952-2964 | fade out |
| **3108** | scene 3 capsule (captions 3236, 3576) |
| 3672-3928 | flash cycle (8-frame period visible) |
| **4112** | scene 4 face; white ramp 4560-4608; black 4612 |
| 4612-4848 | black (fade + 180 holds + draw) |
| **4848** | scene 5 highway fades in (music $43); caption 8 at 4972, caption 9 at 5312 |
| **5540** | sky palette animation + split (mode $0A); captions 10/11/12 from 5684 / 6024 / 6364 |
| ~6816-6996 | fly-off (mode $0B), fade out 6996-7008 |
| 7008-7123 | exit wait + title draw (black) |
| **7123** | **title**, instant, music $12. Static picture (one hash for 1200 frames) |
| 8323 | timeout, music stop, fade |
| 8331-8508 | intro restarts; "AD 200X" at **8508** (= 569 + 7939) |

With START (`1000 START` / `1004 -` during caption 0, then `1500 START` / `1504 -`): fade out 1002-1014, black,
**title at 1054**. START on the title: fade from 1501, stage select at ~1562.

Password-entry check (`1000 START`, `1100 SELECT`, `1150 START`): fade 1151-1159, the password screen fades in
1203-1215. The cursor blinks on an 8-frame period.

---------------------------------------------------------------------------------------------------------
## 2. Title screen (verified by the `--mem-out` dump at frame 7200)

- **Data:** menu screen id 1 → `$884E[1]` = pseudo-stage **$11** (bank **$31** at $A000) and visual set **$11**,
  screen `$2A`=2, drawn by `nametable_write_setup` column by column. Visual set $11 (bank $28 `$BAFA`, ROM 0x51B0A):
  `bank $14, 16 pages from $8000 → PPU $0000` (the whole BG table) and `bank $04, 1 page from $9200 → PPU $1000`
  (sprite tiles $00-$0F, the cursor).
- **PPUCTRL** $88: BG $0000, sprites $1000, 8x8. Scroll 0, nametable $2000. **No IRQ split** (`L_85AD` sets
  game_mode 0), no palette animation, no sprites but the cursor.
- **Palette** `39:$874E` (ROM 0x7275E): `0F 11 2C 16 | 0F 21 20 11 | 0F 26 20 16 | 0F 11 01 28 || 0F 0F 0F 0F |
  0F 0F 0F 0F | 0F 11 2C 20 | 0F 26 28 16`.
- **Nametable** (rows/columns of $2000):
  - MEGA MAN logo: rows 5-11, columns 4-27, tiles **$80-$FF** (palettes 1/2 by attribute).
  - "IV": rows 12-17 (exact tiles in section 3), palette 2.
  - "PRESS START": row 19, columns 6-16 ($2266). Tiles `19 1B 0E 1C 1C 00 1C 1D 0A 1B 1D`.
  - "PASS WORD": row 21, columns 6-14 ($22A6). Tiles `19 0A 1C 1C 00 20 18 1B 0D`.
  - Helmet: rows 19-25, columns 21-29, tiles $58-$7F.
- **Attributes** (`$23C0`): `00x8 | 00 00 58 5A 5A 52 00 00 | 00 54 55 55 55 55 51 00 | 00 00 00 AA AA 00 00 00 |
  00 40 50 5A 12 00 00 00 | 00 04 05 05 00 F0 3F 00 | 00 00 00 00 00 0F 0F 03 | 00x8`.
  - The menu text is palette 1 (white = colour 2 $20) in rows 18-21, columns 6-15.
  - Rows 22-23 there are palette 0, where colour 2 = $2C cyan.
- **Menu cursor:** one sprite from the OAM list `39:$88A1` (ROM 0x728B1): `97 06 03 28` = Y $97, tile **$06**,
  attribute 3 (sprite palette 3: $26 / $28 / $16, an orange-red ▶), X $28 (column 5). The rest of the list is
  terminated by $FF.
- **Menu loop** `39:L_804D`:
  - A new press of START or A (`$90`) confirms.
  - A new press of Select, Up or Down (`$2C`) **all move the cursor down**: +$10, wrapping $B7 → $97.
  - A move plays sound $2E. Confirm plays $2A, then: cursor $97 → stage select `L_809D`; otherwise the password
    entry `L_9672`.
  - The cursor does not blink.

**Remix menu in MM4's style (recommendation).** Keep the column and the cursor:
- With a save: "CONTINUE" row 19, "NEW GAME" row 21, "OPTIONS" row 23. Without one: NEW GAME on row 19 and
  OPTIONS on row 21.
- All start at column 6. Clear the rest of the old text (PRESS START is 11 wide).
- The cursor stays at X $28, Y $97 + $10·i.
- For row 23, set the attribute bottom halves to palette 1: bytes $23E9/$23EA/$23EB from `04 05 05` to `44 55 55`.
  Otherwise the row draws in cyan.
- Sounds: $2E to move, $2A to confirm. Real Up/Down can go in, or keep MM4's "everything moves down" quirk.

---------------------------------------------------------------------------------------------------------
## 3. The logo: "IV" → "NES REMIX"

The IV (palette 2 throughout) uses these tiles:
```
row 12  cols 13-19: 32 33 33 33 33 33 38
row 13  cols 13-19: 42 43 44 45 46 47 48
row 14  cols 13-18: 39 3A 3B 3C 3D 3E
row 15  cols 13-18: 39 4A 4B 4C 4D 4E
row 16  cols 12-17: 40 41 52 3F 54 55
row 17  cols 12-17: 50 51 53 4F 56 57
```
- That is 33 distinct tiles in **$32-$57**. $34-$37 and $49 are in that range but not on the title nametable ($49
  is blank).
- **All 38 tiles $32-$57 are free** once the IV is cleared. The sprites use $1000, so nothing else needs them.
- The free area is rows 12-17 (48 px) between the MEGA MAN logo (ends at row 11) and the menu (row 19), the full
  width of columns 4-27.
- The CHR source is bank $14 at $8000 (tile t at ROM `0x28010 + t*16`), loaded by visual set $11.

**The IV's palette matches MM6's VI:** BG palette 2 = `0F 26 20 16` (1 orange fill, 2 white edge, 3 dark-red
shadow). These are exactly the roles `gen_title_logo.py` draws. **The MM6 strip can be reused unchanged.** It is
"NES REMIX", 12-px glyphs + edge + shadow = 15 px tall, 114 px wide, **2 rows x 15 columns, 28 distinct tiles**.
Recommended placement and attributes, as on MM6:
- **Rows 12-13, column 8, X_OFF 4** (pixels 68-182). MM4's logo is centred at x=128. X_OFF 7 centres the strip
  exactly but makes it 16 columns wide.
- Tile numbers: `FIRST_TILE $38, LAST_TILE $57` (32 slots, 28 needed; the $49 blank is inside the range and free),
  or start at $32 with LAST $57.
- Clear the IV cells: rows 12-17, columns 12-19 → tile $00.
- **Attribute fix-up:** the strip spills into columns 8-11 and 20-22, which are attribute palette 0.
  - Set the top-half quadrants of attribute bytes $23DA (columns 8-11) and $23DD (columns 20-23) to palette 2:
    `00` → `0A`. $23DB/$23DC are already `AA`.
  - Rows 14-15 will be blank, so the bottom halves do not matter.
- A generator variant needs only `FIRST_TILE`/`LAST_TILE` (and the output names) changed.

---------------------------------------------------------------------------------------------------------
## 4. Fonts

- **Title BG font** (visual set $11, verified CHR dump):
  - Digits 1-9 at $01-$09. $00 is blank (MM4 writes O for zero).
  - **A-Z at $0A-$23** (letter = $0A + n).
  - Punctuation $24-$2F (. , - = ? ! © ◀ ▶ ' /).
  - **No letters are missing:** every one of N E W G A M C O T I U P S is there.
  - NEW GAME = `17 0E 20 00 10 0A 16 0E`, CONTINUE = `0C 18 17 1D 12 17 1E 0E`, OPTIONS = `18 19 1D 12 18 17 1C`.
- The intro captions use the same $0A-based font from visual sets $55/$56/$57.

---------------------------------------------------------------------------------------------------------
## 7. Password screen (for the remix's post-stage screen)

MM4's post-stage screen **already is STAGE SELECT / CONTINUE**, which is the remix's choice.

**Code (bank $39):**
- `L_8E78` ($8E78) after a stage: 60 + 60 frames, `L_8F49` with text set 1, music **$0D**, `L_9886` (password
  display = dot sprites), menu `L_8E8F`.
- Game over `L_8EF7`: text set 4 "GAME OVER", jingle $0E, password, 256 frames, music $0D. Then text set 1 and the
  2-option menu, or on fortress stages text set 2 ("CONTINUE" alone, cursor Y $B7).
- Password entry from the title: `L_9672`.

**Setup `L_8F49`** (draws the screen):
1. Fade out.
2. OAM clear, `L_85AD`.
3. Rendering off, **visual set $17**, rendering on.
4. Pseudo-stage **$11 screen 1** (`$2A`=1) in 32 columns via `nametable_write_setup`.
5. The header text `L_92C9`: X = set; offsets `$9529`, records at `$952E` in write-buffer format.
6. Palette `$9509` → targets, fade in.

**Palette** `39:$9509`: `11 30 2C 01 | 11 01 30 0F | 11 00 00 00 | 11 00 00 00 || 11 30 11 16 | 11 00 00 00 ...`
(blue backdrop $11).

**Nametable** (verified dump):
- Blue tiled backdrop: a repeating 4x4 tile block. Rows by (row mod 4): `C8 C9 CA CB / D8 D9 DA DB / CC CD CE CF /
  DC DD DE DF`. Attribute palette 0.
- **Password grid box** (frame + 6x6 cells, labels 1-6 / A-F): rows 3-17, columns 5-19.
- **END button**: rows 8-13, columns 20-29.
- **Text box**: rows 20-27, columns 6-27. Interior tile $D1, frame $C0-$C3/$D0/$D3/$D4-$D7, shadow $E7-$EB.

**Text records** (font letter = **$80 + n**, A-Z at **$80-$99**, $9A = box-interior space):

| set | records |
|---|---|
| 0 | `$22E9` 15 spaces (blank) |
| 1 | `$22CB` "STAGE SELECT" (row 22, column 11); `$230B` "CONTINUE" (row 24, column 11); `$22EC` 9 spaces |
| 2 | `$22EB` "CONTINUE  " |
| 3 | `$22E9` "PASS WORD ERROR" |
| 4 | `$22EC` "GAME OVER" |

**All letters for STAGE SELECT / CONTINUE / SAVE / RETRY exist** ($80-$99 full alphabet, in BG CHR of set $17).
Digits 2-5 are at $BB-$BF only in the red label style, so they are not usable as text.

**Menu `L_8E8F`:**
- Cursor = OAM $0290: Y **$AF** (row 22 = STAGE SELECT, the default), tile **$02**, attribute 0, X **$48**
  (column 9).
- START or A (new press) confirms. Select, Up or Down: +$10, wrap $CF → $AF, sound $2E.
- Confirm on $BF (CONTINUE): $2A, refill owned meters, RTS into the stage. Otherwise: $2A, refill, `JMP L_809D`
  stage select.
- The disassembly's comment says "mapping unverified". The code reads as above: $AF = STAGE SELECT, $BF = CONTINUE.

**The password itself** is sprites only:
- Entry: `$98F9` block of $A0 bytes into OAM $0200-$029F (the 6x6 dot slots at Y $27-$77, X $38-$88).
- Display: `L_9886` encodes the dots into OAM.
- **To leave the grid out:**
  - Draw no dot sprites (skip `L_9886`).
  - Overwrite the grid box (rows 3-17, columns 5-19) and the END button (rows 8-13, columns 20-29) with the
    backdrop block pattern above.
  - Set their attribute bytes to 0: currently `44 55 55 55` etc. in rows 2-17, attribute rows 0-4.
  - The text box stays. Optionally move it up or centre it.
- The two remix choices fit the existing rows 22 / 24 in column 11 with MM4's own text records.

---------------------------------------------------------------------------------------------------------
## 5. Model fit (`mm6_scene4.c`, `mm6_scene4_int.h`, `mm6_ending4.c`)

**Already there (reuse as is):**
- The Q4 RAM/PPU/CHR model, `m4_nmi` (scroll source `$69/$6A` for modes ≥ 9, which covers $0A/$0B), and the
  protothread yield macros.
- `m4_visuals` / `M4_VISUALS` (DA05 + lag), `m4_nt_column` (CFB1, any stage: it uses `stage|$20`),
  `m4_menu_reset` (L_85AD).
- Fades (`M4_FADE_IN/OUT`), `m4_oam_clear`, `m4_entity_clear_all`, `m4_set_sub`, `m4_init_pos`, `m4_snd` /
  `m4_snd_param`.
- **`m4_entity_tick`**: type-$60 actor animation and sprites; the ending drives the same kind of actors.
- The ending's **`DRAW_SCENE`** macro is `L_87F7`/`L_87FB`. The intro's `L_87F1` is the same with stage **$13**
  instead of $14 (make the stage a macro argument).
- The ending's **`palette_set`** (L_8866, `$8875+Y`) and its **`ETF`** (entity_tick_frame).
- The ending's **pal-anim engine** (`pal_anim` / `pal_prog`, bank $20 $B800). It is `static` in
  `mm6_ending4.c`: export it or move it to scene4.
- `mm6_scene4.c` already draws MM4's **stage select** through `A_MENU_STAGE` $884E / `A_SEL_PAL` $872E. The
  title (screen 1) and password backdrop are the same pipeline with another id or visual set.
- `want_split()` handles **mode $0A** at any line (the intro uses line $80, the ending $60).

**Missing:**
1. **Game mode $0B split** (intro fly-off), two splits:
   - At line $80+1: X = `camera_x_lo` (C2DC) on the shadow's nametable.
   - At latch $28 → line $80+$28+2 (C2FE): X = 0.
   - The split layer (`mm6_layer4.c` ext_splits, walks `S3.cur`) takes an array.
   - `want_split` / `ext_split` / `frame_end` in scene4 assume one entry (`s_split[1]`, `arm[4]`, `narm==1`) and
     must take 2.
2. **The intro script** `L_8E36` and its helpers:
   - `L_9251` (skip → $9231 exit).
   - `L_9279` (flier recycler + eye glint).
   - `L_92D0` (caption), `L_92F0` (launch), `L_9319` (whooshes).
   - `L_9332` (X frames + mode $0A/$0B pans).
   - `L_9388` (plate), `L_93C2`/`L_93F1` (text fade).
   - Data are all bank $1B reads, `b1b()` exists.
   - The skip needs **START held**. `Q4.pad` is MM6's new presses today, so a held-buttons byte must be added
     to the model.
3. **The title:**
   - `L_8495` for screen 1: visual set $11, stage $11 screen 2, palette $874E instant, OAM list $88A1, music $12.
   - Then the remix menu patch (text rows, cursor, attributes), the logo swap (section 3), and the 1200-frame
     idle → intro replay.
4. **The password look:** `L_8F49` (visual set $17, stage $11 screen 1, `$9509`), grid erase, text set 1,
   cursor $AF/$BF, music $0D.
5. Sound: route $0A / $43 / $12 / $0D / $2E / $2A / $37 / $F6 / $F0 through `mm6_music_mm4_scene`, as the ending
   does. Check that $43 and $12 are known to the mod's MM4 driver.

**Size estimate:**
- Intro: ~300-350 lines of C (the main script ≈ 250 asm lines → ~180 C lines, plus helpers ~120).
- Title + menu + logo: ~120 lines.
- Password look: ~80 lines.
- Mode $0B two-line split: ~30 lines.
- Exporting pal_anim, a parameterised DRAW_SCENE and a held-pad byte: ~20 lines.
- Total ≈ **550-600 lines** in a new `mm6_title4.c` (or `mm6_intro4.c`) on the Q4 model.
- No new hooks if it hosts the way the castle map scenes do. How the title host hands over to MM6's title/menu is
  the coordinator's design.

**Open points:**
- Whether the remix's idle timeout replays the same game's intro (MM4 replays from scene 1 without the boot
  screens) or picks again.
- Scene 1's 120 black frames before "AD 200X" could be kept for timing fidelity.
