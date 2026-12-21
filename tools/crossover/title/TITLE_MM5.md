# Mega Man 5: intro, title screen and password screen (research for the NES Remix)

Research only (2026-12-20). Covers what MM5 plays from power-on to its title, the title itself, the
"MEGA MAN NES REMIX" logo plan, the title font and menu, the password screen (added to the scope: the remix's
post-stage screen in MM5's look), and how much of the existing MM5 scene model (`src/mm6_scene5.c`,
`src/mm6_scene5_int.h`, `src/mm6_ending5.c`) can host it.

Sources:
- The user's ROM `Mega Man 5 (USA).nes`: PRG 256 KB in 32 x 8 KB banks, CHR ROM 256 KB.
- `da65` disassemblies of PRG bank **$17** (at $8000), bank **$0C** (at $A000) and the fixed banks $1E/$1F made
  for this note. The lsmmega disassembly leaves all of these as `.bin`, except `home/reset.asm`.
- Headless runs of the native recomp `/home/david/code/mega-mega-man/MegaMan5NESRecomp/build-r5/MegaMan5Recomp`
  with `--mem-out` dumps (RAM, CIRAM, palette, OAM; CHR is ROM, so tiles were read from the ROM by the dumped
  bank registers $EA-$EF).

**Verified** means checked in a ROM read or a recomp run. **Inferred** means read from the code only. File
offsets:
- PRG bank b, address a → `0x10 + b*0x2000 + (a & 0x1FFF)` (bank $17: `0x2E010`; bank $0C: `0x18010`).
- CHR 1 KB bank k → `0x40010 + k*0x400`.

MM5 runs MM4's engine: the routine names match `TITLE_MM4.md` and `mm6_scene5_int.h`.

## Key question: does the opening story play before the title? **Yes. It is the intro, kept.**
Verified by the recomp from power-on with no input:
1. Copyright.
2. CAPCOM PRESENTS.
3. The whole story: "IN THE YEAR 20XX AD...", Proto Man and the robot army, the city attack, "AND BEHIND THIS
   DESTRUCTION IS...", Dr. Light kidnapped at his lab, Mega Man finding the scarf, "PROTOMAN!?".
4. The title at frame 2468.

START on the title goes **straight to the stage select** (verified, frame 840): MM5 plays no story after GAME
START. So the user's "story after the title is left out" rule removes nothing here. The story is MM5's intro.

**Button bits** (MM5 `$14` new presses / `$16` held, from `C2E5`): A $80, B $40, Select $20, START $10, Up $08,
Down $04, Left $02, Right $01.

---------------------------------------------------------------------------------------------------------
## 1. Power-on to title, screen by screen

Flow:
1. RESET (FE00) → thread `$DDE8` (fixed): bank $17 at $8000, bank $0C at $A000, `JSR $8000`.
2. 17:`L8000` with `$30` = 0 → `L8029`.
3. The fixed bank's thread loop gives one frame per `FF22` (frame_wait), as in `mm6_scene5_int.h`.

| # | screen | code | content | kept? |
|---|---|---|---|---|
| A | copyright | 17:`L91C9` | "© CAPCOM CO., LTD. 1992 / © CAPCOM U.S.A., INC. 1992 / LICENSED BY NINTENDO" | **boot logo: left out** |
| B | CAPCOM PRESENTS | 17:`L8029`-`L807A` | CAPCOM PRESENTS logo | **boot logo: left out** |
| C | story | 17:`L807D: JSR $A000` → 0C:`$A000` | 10 scenes (below) | **intro: kept** |
| D | title | 17:`L8080`-`L80D0` | MEGA MAN V logo, Proto Man's scarf, PRESS START / PASS WORD, ©CAPCOM 1992 | **title: kept** |

### A. Copyright (17:L91C9)
- Fade out, clear entities / OAM / scroll, rendering off.
- `C343` clears NT $2000.
- Write-buffer list `$9213` (80 bytes, ASCII text, A = $41) → `$0780`, `C298` flush.
- BG palette `$9262` (16), CHR R0/R1 = **$C2/$C0** (an ASCII font set).
- Rendering on, fade in, **120 frames** (`FF24` $78).

### B. CAPCOM PRESENTS (17:L8029)
1. Music stop `$F0` (EC5B), `L91C9` (A above).
2. `F3F2`, mirroring **horizontal** (`FFB7` A=1). In this note "NT $2800" = CIRAM $400.
3. **Two screens are drawn here, with rendering off** (`DAFC`, the pseudo-stage screen drawer, `$10` = nametable
   high byte):
   - `$26`=`$27`=$10, `$23`=1, `$10`=8 → CAPCOM PRESENTS into **NT $2800**.
   - `$27`=$0F, `$23`=0, `$10`=0 → **the title screen into NT $2000**. It stays there for the whole intro:
     the intro only draws into NT $2800, except its last scene, which shows NT $2000 (below).
4. `L89FC` Y=$4C (CHR $CC/$CE, palette `$8BC0`), `$FD`=2 (show NT $2800), rendering on, fade in, **150 frames**.

Neither boot screen tests buttons.

### C. The intro, 0C:$A000 (ROM 0x18010)
Every wait goes through `LA50A` (X frames) → `LA1D4`:
- `$9D`=1, `C2E5` (pad), `F363` (entity render + frame).
- Returns **`$16 & $10` = START held**.
- On START every scene jumps to **`LA1C6`**: fade out, OAM and entities cleared, `$27`=$0F, RTS → the title.

The other helpers:
- `LA53F(n)`, **text screen**:
  1. Fade out, clear, rendering off, `$FD`=2.
  2. BG palettes all `0F 30 30 30` (`LA59C`), CHR **$C2/$C0**.
  3. `C343` clears NT $2800.
  4. Write-buffer text `LA5A3 + LA5A0[n]`, flush, rendering on, fade in.
- `LA364(s)`: `DAFC` of **pseudo-stage $0B** screen s into NT $2800 (`$27`=$0B, `$10`=8), then `LA373(s)`.
- `LA373(s)`: CHR R0/R1 + 16 BG colours from `LA3FB + 18·s`; sprite colours `LA467` → `$0630`.
- `LA39B(Y)`: another sprite-palette row set from `LA467`.
- `LA3A8(X=count, Y=first)`: spawns X scene actors from tables `LA4A7` (type) / `LA4B9` (sub, via `EA98`) /
  `LA4CB` (x) / `LA4DD` (y) / `LA4EF` (`$0480` = direction index), then `F363`.

Scene CHR / palette sets (`LA3FB`, verified):

| set | R0 R1 | BG palette |
|---|---|---|
| 0 Light Labs | D4 D6 | 0F 27 2B 1A / 0F 20 21 11 / 0F 20 14 16 / 0F 00 00 00 |
| 1 city | D4 D6 | 0F 20 2A 19 / 0F 20 22 13 / 0F 00 00 00 / 0F 00 00 00 |
| 2 Proto Man + army | E0 E2 | 0F 21 12 03 / 0F 11 0F 01 / 0F 21 12 01 / 0F 12 03 01 |
| 3 Mega Man close-up | AC AE | 0F 21 11 01 / 0F 11 29 19 / 0F 20 11 01 / 0F 20 21 11 |
| 4 flash | E0 E2 | all $30 (white) |
| 5 scarf (title CHR) | C4 C6 | 0F 11 21 16 / 0F 30 21 16 / 0F 26 28 16 / 0F 17 27 06 |

Text screens (write-buffer records: PPU hi, lo, count−1, ASCII tiles):
- 0: `$29A6` "IN THE YEAR 20XX AD...".
- 1: `$2969` "A VICIOUS ARMY" / `$29A6` "OF ROBOTS IS BENT ON" / `$29E6` "DESTROYING THE WORLD!!".
- 2: `$298A` "AND BEHIND" / `$29E6` "THIS DESTRUCTION IS...".

Script (0C:$A000), in order:

| # | code | what | wait (frames) |
|---|---|---|---|
| 1 | A000 | **music $0B** (opening), text 0 | 60 |
| 2 | A014 `LA2F7` | screen 2 / set 2: Proto Man in front of the robot army. Actor type $1E sub $13 at ($80,$7B) | 180 |
| 3 | A021 | fade out, palette set 4 (white), 9 silhouettes (type $1E subs $14/$15, `LA315`: each turns every 16 frames, `F470` speed $28) fly out in a ring until all are off | + 30 |
| 4 | A04D | screen 1 / set 1: the city, actor sub $1A at ($80,$80), sound **$2B**. `LA516`: explosions, sound $2B again each time slot 0's animation loops | 180 |
| 5 | A07A | text 1 | 120 |
| 6 | A089 | screen 2 again | 60 |
|   | A096 | BG colours 1 and 3 of palettes 1-3 → $0F: the army vanishes, Proto Man stays | 180 |
| 7 | A0BE | text 2 | 120 |
| 8 | A0CD | screen 0 / set 0 + sprite row `LA39B` $1F: Light Labs. 3 actors (Y $0B: sub $18 at ($30,$77), type $6D sub $65, type $01 sub $A2). 60 frames, then **`LA21A`**: the kidnapping (actor 2 falls to y $93 and walks, actor 1 rises off-screen, uses `E7B7` fall + `E8E6` / `E94A` moves) | 60 + action + 30 |
| 9 | A124 | screen 3 / set 3 + sprite row $2F: Mega Man close-up. 3 actors (Y $0E). **`LA1E3`**: the scarf drifts down, swinging (direction flips every $33 frames, 3 swings, pauses of $19) | + 12 |
| 10 | A17F | **NT $2000 (the title screen) shown**, `$FD`=0, set 5, skip mask `$A9`=$E0 so the fade lights **only BG palette 3**: only the scarf on the title shows. 60 frames, then actor Y $11 (sub $19 at ($58,$6B)): the **"PROTOMAN!?"** sprite text | 60 + 236 |
| end | A1AE | OAM cleared, `$A9`=$F0, fade out, `$A9`=$10, `$27`=$0F, RTS | |

### D. Title (17:L8080)
- `L89FC` Y=0: CHR + palette set `$8B74`.
- `L8A29` Y=0 A=$10: 4 sprites from `$8C96` → OAM.
- **Music $49** (title).
- `$FD`=0 (NT $2000, drawn at boot), timer `$10/$11` = **$05A0 = 1440 frames**, fade in (`C3EB`, 4 frames a step).

**Idle title → attract loop (verified):** on timeout `JMP L807D` → the intro again from text 0 (music $0B). **The
boot screens are not repeated.** There is no demo. A cursor move does **not** reset the timer.

### Music (MM5 sound ids, `tools/crossover/mm5/MM5_MUSIC.md`)
- Boot: $F0 (stop).
- Intro: **$0B** "opening" (A000), effects **$2B** (destroyed) in the city scene.
- Title: **$49**. Cursor **$27**, confirm **$28**.
- Stage select: $0D. Password: **$13**. Game over: **$12**.
- `mm6_music_mm5_scene()` passes ids to MM5's driver as is.

### 6. Reference frames (native recomp, USA, headless from power-on, `--shot-every 4`)
Input lines are `FRAME BUTTONS`, `-` releases.

Idle (no input):

| frames | phase |
|---|---|
| 0-8 | power-on |
| 28-36 fade in, **36-160**, out 160-168 | A copyright (boot) |
| 184-196 fade in, **196-352**, out to 364 | B CAPCOM PRESENTS (boot) |
| **368**-456 | 1 text 0 (music $0B from ~366) |
| **472**-672 | 2 Proto Man + army (the picture animates on a 12-frame cycle) |
| **680**-816 | 3 white flash, ring of silhouettes |
| **832**-1032 | 4 city attack |
| **1040**-1188 | 5 text 1 |
| **1204**-1276, 1276-1464 | 6 Proto Man + army, then Proto Man alone |
| **1476**-1624 | 7 text 2 |
| **1632**-1872 | 8 Light Labs, the kidnapping |
| **1884**-2124 | 9 Mega Man close-up, the scarf |
| **2132**-~2456 | 10 scarf on the title, "PROTOMAN!?" |
| **2460**-2468 fade in; **2468** | **title** (music $49) |
| 3908-3920 | timeout, fade out |
| **3932** | text 0 again (= 368 + 3564) |

With START:
- `600 START` / `604 -` (in scene 2): fade 604-612, black, **title faded in at 624-632**.
- `800 START` on the title: fade 804-812, **stage select 828-840**.
- `2520 DOWN`, `2540 START`: the password entry screen (`L83BA`), shown by frame 2600.

---------------------------------------------------------------------------------------------------------
## 2. Title screen (verified by the `--mem-out` dump at frame 2600)

**CHR** (`L89FC` Y=0, `$8B74`): R0-R5 = **C4 C6 00 00 08 00**.
- BG 2 KB banks $C4 (tiles $00-$7F) and $C6 (tiles $80-$FF).
- Sprites R2-R5.
- No IRQ split, no palette or CHR animation on the title.
- Mirroring horizontal, NT $2000, scroll 0.

**Palette** (`$8B7A`): `0F 21 20 11 | 0F 26 20 16 | 0F 26 28 16 | 0F 17 27 06 || 0F 00 00 00 | 0F 00 00 00 |
0F 11 21 16 | 0F 00 00 00`.

**Nametable** (pseudo-stage $0F screen 0, `DAFC` at boot):
- MEGA MAN logo: rows 5-11, tiles $80-$FF (row 5 columns 10-21 … row 11 columns 4-27).
  - "TM" = font letters `1D 16` at row 11, columns 28-29.
- **V**: rows 12-17, columns 13-18 (tiles in section 3), palette 1.
- Scarf: rows 20-24, columns 19-29, tiles $40-$7F, palette 3.
- "PRESS START": row 21, column 6: `19 1B 0E 1C 1C 00 1C 1D 0A 1B 1D`.
- "PASS WORD": row 23, column 6: `19 0A 1C 1C 00 20 18 1B 0D`.
- "©CAPCOM 1992": row 26, column 10: `2A 0B 0C 0F 0B 11 12 00 01 09 09 02` (the CAPCOM glyphs are special
  tiles, section 4).
- Attributes `$23C0`: `FFx8 | FF FF 07 05 05 0D FF FF | FF 03 00 00 00 00 0C CF | FF FF FF 75 D5 FF FF FF |
  FF FF FF F7 FD FF FF FF | FF 33 00 00 FC FF FF FF | FF FF 3F 0F 0F CF FF FF | FFx8`.
  - The menu text (rows 20-23, columns 6-15) is palette 0: colour 2 = $20 white.

**Sprites:** OAM list `$8C96` (4 entries). Only entry 0 shows: **cursor Y $A7, tile $86, attribute 2 (sprite
palette 2: 11 21 16), X $28** (column 5). Entries 1-3 are parked at Y $F8.

**Menu loop** (`L80A0`):
- **START or A** (`$14 & $90`) confirms.
- **Select / Up / Down** (`& $2C`): sound **$27**, cursor Y `eor $10` ($A7 ↔ $B7). It does not blink.
- Confirm: sound **$28**. Y = $A7 → `L80E1` stage select. Otherwise `L83BA` password entry.

**Remix menu in MM5's style (recommendation).** Keep column 6, the cursor at X $28, Y step $10.
- Without a save: "NEW GAME" row 21, "OPTIONS" row 23: exactly PRESS START / PASS WORD's places. Cursor Y $A7 /
  $B7. Nothing else to change.
- With a save: "CONTINUE" row 21, "NEW GAME" row 23, "OPTIONS" row 25 (cursor Y $A7 / $B7 / $C7).
  - Row 25 is palette 3 at columns 6-13. Set attribute **$23E9** `FF` → `F3`, **$23EA** `3F` → `30`,
    **$23EB** `0F` → `0C` (the top halves of columns 6-13 → palette 0).
  - The scarf (columns 19+) and ©CAPCOM (row 26) are untouched.
- Clear the old words with $00. Sounds $27 / $28. Three items need a real Up/Down (MM5 only toggles two).
- **Three letters are missing from the title font** (section 4). They must be drawn into free tiles.

---------------------------------------------------------------------------------------------------------
## 3. The logo: "V" → "NES REMIX"

The V uses these tiles (palette 1 throughout):
```
row 12  cols 13-18: 3B 3C 3D 3E 3F 3A
row 13  cols 13-18: 4B 4C 4D 4E 4F 37
row 14  cols 14-17: 5B 5C 5D 5E
row 15  cols 14-17: 6C 6D 5F 6E
row 16  cols 15-17: 7C 7D 7E
row 17  cols 15-16: 38 39
```
- That is 25 tiles in bank $C4. None is used elsewhere on the title.
- **Palette 1 = `0F 26 20 16`**: orange fill, white edge, dark-red shadow. This is **exactly MM6's VI palette**
  (roles 1/2/3 of `gen_title_logo.py`). **The MM6 strip can be reused pixel for pixel.**
- **Placement:** MM6's own parameters fit: **rows 12-13, column 8, X_OFF 4** (pixels 68-182). The logo ends at
  row 11 and is centred on x = 128. The scarf starts at row 20.
- **Clear the V:** rows 12-17, columns 13-18 → $00.
- **Attributes** (top halves of attribute row 3, rows 12-13):
  - $23DA `FF` → `F5`.
  - $23DD `FF` → `F5`.
  - $23DB `75` and $23DC `D5` already have palette 1 on top.
- **Tiles (28 needed):** the generator wants one FIRST..LAST range, but no 28-tile range is free. **Give it a
  list:**
  - $2B-$3F (21: $2B-$36 unused on the title, $37-$3F from the V; $32/$33 are blank).
  - $4B-$4F (5).
  - $5B-$5C (2).
  - Do not touch $2A (©) or $40-$4A (scarf).
  - Other unused title tiles: $03-$08 (digits 3-8), $10, $13-$15, $17?, $1A, $1E/$1F, $21-$29, $50, $A0, $AF.
    $17 (N) and $1E (U) are needed by the menu: keep them.
- **CHR is ROM in MM5.** The scene model rebuilds MM6's CHR RAM from MM5's bank registers whenever they change
  (`mm6_scene5.c`, `Q5.dirty_chr`, around line 722). The strip tiles and the three letters (section 4) must be
  re-applied after each rebuild while banks C4/C6 are in.

---------------------------------------------------------------------------------------------------------
## 4. Fonts

**Title font** (bank $C4, colour 2, verified glyph dump), MM4's layout: letter = $0A + n.
- Digits 1-9 at $01-$09. $00 is blank.
- A $0A, D $0D, E $0E, J $13 … Z $23. $24-$2F punctuation, © $2A.
- **But $0B, $0C, $0F, $10, $11, $12 hold the "CAPCOM" glyphs** (C A P C O M) for the © line. So **B, C, F, G,
  H, I are missing**.
- For the menu, **C, G and I are missing**:
  - NEW GAME needs G.
  - CONTINUE needs C and I.
  - OPTIONS needs I.
  - N E W A M O T U P S are present: N $17, E $0E, W $20, A $0A, M $16, O $18, T $1D, U $1E, P $19, S $1C.
- **Fix:** copy C / G / I from the ASCII font in bank **$C2** (tiles $43 / $47 / $49, same glyph shapes, verified
  for D). They are drawn in colour 1, so move plane 0 to plane 1 (colour 2). Put them into free tiles, e.g.
  **$03 / $04 / $05** (digits 3-5 are not used on the title: "1992" uses $01 $09 $02).
  - Then NEW GAME = `17 0E 20 00 04 0A 16 0E`, CONTINUE = `03 18 17 1D 05 17 1E 0E`, OPTIONS =
    `18 19 1D 05 18 17 1C`.
- The intro's text screens use the ASCII font in CHR $C2 (A = $41, colour 1).

**Password-screen font** (CHR set $72: R0 = $D0): **ASCII, A-Z at $41-$5A, space $20**, colour 1. Full alphabet,
verified.

---------------------------------------------------------------------------------------------------------
## 7. Password screen (for the remix's post-stage screen)

MM5's post-stage screen **already is STAGE SELECT / CONTINUE**, which is the remix's choice. It is MM4's design
redrawn.

**Code (bank $17):**
- **After a boss** `L853B`:
  1. `L866A` (draw).
  2. `L87B9` (the password as dot sprites in OAM $0210+).
  3. `L884A` X=3 (text set 3).
  4. **Music $13**, cursor, fade in, menu `L8562`.
- **Game over** `L85E2`:
  1. `L866A`, `L87B9`, text set 2 "GAME OVER" (row 23, column 12).
  2. **Music $12**.
  3. 256 frames, or until A/B.
  4. Cursor, **music $13**.
  5. Stage < 8: text set 3 and `L8562`. Fortress: text set 4 "CONTINUE" alone, cursor Y $B7.
- **Entry from the title** `L83BA`: `L866A`, OAM `$9024` (the selector frame), music $13. In the remix the title
  menu replaces it.

**Setup `L866A`** (17:$866A):
1. Fade out, scroll / entity / OAM clear, rendering off.
2. `F3F2`, horizontal mirroring.
3. `DAFC` of `$26`=$10 / `$27`=$0F **screen 1** into NT $2000 (`$10`=0).
4. `L89FC` **Y=$72**: CHR **D0 D2 00 00 08 00**, palette `0F 20 2C 1C | 0F 20 16 06 | 0F 1C 0C 01 | 0F 20 11 02 ||
   0F 0F 0F 0F | 0F 0F 20 36 | 0F 0F 20 11 | 0F 0F 20 16`.
5. Rendering on (the caller fades in).

**Nametable** (verified dump, NT $2000):
- Top band: row 0 $30, row 1 $7C. Bottom band: rows 28-29 $7D.
- **Backdrop: the single tile $10**, palette 0.
- **Grid box with 1-6 / A-F labels:** rows 2-19, columns 2-19, plus a pipe entering from the left edge at rows
  5-9, columns 0-4.
- **Ball selector box** (blue / red ball, BG tiles $5C): rows 4-11, columns 22-31.
- **END box:** rows 12-19, columns 22-31.
- **Text box:** rows 20-26, columns 4-30.
  - Interior rows 22-24, columns 6-28.
  - Side pipes at rows 22-23 (columns 0-5 and 29-31).
  - Joints `$99` on its top edge at row 20, columns 11 and 25, with stubs `$98/$97` at rows 18-19.
- Attributes: `0A x8 | 00 00 00 00 00 00 70 00 | 00 x8 x3 | 00 C0 F0 F0 F0 F0 F0 00 | 00 x8 | 0A x8`.
  - The text rows 22-23 are palette 3 and row 24 is palette 0. Both have colour 1 = $20 white.

**Text sets** (`L884A` X: `$9073` → records at `$9078`, format hi, lo, count−1, tiles, `$FF` end):

| set | records |
|---|---|
| 0 | `$22E9` 15 spaces |
| 1 | `$22E9` "PASS WORD ERROR" |
| 2 | `$22EC` "GAME OVER" |
| 3 | `$22CB` "STAGE SELECT" (row 22, column 11); `$22EC` 9 spaces; `$230B` "CONTINUE" (row 24, column 11) |
| 4 | `$22EB` "CONTINUE  " |

**Menu `L8562`:**
- Cursor = OAM 0: **Y $AF** (row 22, STAGE SELECT, the default), tile **$8F**, attribute 1, X **$48** (column 9).
- START or A (`& $90`) confirms.
- Up/Down (`& $0C`): `eor $10` ($AF ↔ $BF), sound $27. It does not blink.
- Confirm on $AF → `L865A` (refill owned meters) + `L80E1` stage select. Otherwise → `L8590` (refill, `$69`=0,
  RTS: the stage again).

**The remix's look without the password** (the backdrop is one plain tile, so this is easier than MM6's circuit
board):
- Draw `L866A`'s screen, then fill **rows 2-19, all columns** with **$10** (grid, labels, left pipe, ball box,
  END box).
- Replace the joints `$99` at row 20, columns 11 and 25 with the plain top-edge tile **$03**.
- Set attribute byte **$23CE** `70` → `00` (the ball box).
- **Skip `L87B9`** (no dot sprites) and clear OAM but the cursor.
- **Text:**
  - "SAVE" (`53 41 56 45`) at **$22CB** (row 22, column 11). This is MM6's STAGE SELECT action.
  - "RETRY STAGE" (`52 45 54 52 59 20 53 54 41 47 45`) at **$230B** (row 24, column 11).
  - Both fit the 23-wide interior.
  - Or keep MM5's own "STAGE SELECT" / "CONTINUE" (set 3).
  - Every letter of S A V E R T Y G L C O N I U exists ($41-$5A).
- **Cursor:** tile $8F, attribute 1, X $48, Y $AF / $BF, sound $27.
- **Music $13.** For a game over, optionally "GAME OVER" + $12 + 256 frames first, as `L85E2`.

---------------------------------------------------------------------------------------------------------
## 5. Model fit (`mm6_scene5.c`, `mm6_scene5_int.h`, `mm6_ending5.c`)

The MM5 model is a full machine copy:
- `Q5.ram` (2 KB) and `Q5.ciram` with MM5's mirroring.
- MMC3 CHR registers → MM6's CHR RAM rebuilt from CHR ROM.
- `m5_nmi`, protothread scripts (`M5_YIELD` = `FF22`).
- Fixed-bank routines as C functions.

The intro / title code is the same kind of code as the castle scenes it already runs.

**Already there (reuse as is):**
- `m5_draw_screen` (`DAFC`, any `$26/$27/$23/$10`), `M5_DRAW_SCREEN`, `m5_flush` (`C298/C29C` write buffer),
  `m5_fill_nt` (`C343`), `m5_mirror` (`FFB7`), `m5_render_off/on`, `m5_oam_clear`, `m5_entity_clear`,
  `m5_scroll_reset`.
- Fades `M5_FADE_IN/OUT` **with the skip mask `$A9`** (scene 10 needs `$A9`=$E0). `M5_WAIT`.
- Entities: `m5_set_sub` (`EA98`), `m5_render` / `M5_RENDER` (`F363` → `DF5E`), moves `E90C/E92A/E94A/EA65/EA86`,
  `E8E6` (`move_right`), `m5_set_dir` (`F470`). Scene actor type $1E is drawn by the same renderer the castle
  scenes use.
- Sound queue `m5_snd` / `m5_snd_param` → `mm6_music_mm5_scene`.
- Hosting: the castle-map host (3B:BB4C / 3E:C5F6), as for every scene.

**Missing:**
1. **The intro script** 0C:`$A000`-`$A1C5` and its helpers:
   - `LA1D4`, `LA50A`, `LA516`, `LA53F`, `LA364/LA373/LA39B/LA3A8`, `LA315`, `LA21A`, `LA1E3`, `LA2F7`.
   - Data from bank $0C (a `b0c()` reader like `b17()`).
   - `LA1C6` as the START exit.
2. **`E7B7`** (fall with a floor probe, used by the kidnapping `LA21A`) is not in the scene model. It exists for
   bosses (`mm6_boss5_*.c`), so port or wrap it.
3. **A held-buttons byte:** the intro skip tests `$16 & $10` (START held). The menus use `$14` new presses.
   `Q5.pad` is MM6's new presses today. MM6's button bits are the same as MM5's (same engine).
4. **The title:**
   - The two boot-time `DAFC`s: only the title one is needed, into NT $2000 before the intro (scene 10 shows it).
   - `L89FC` set 0, OAM `$8C96`, music $49.
   - The remix menu patch (text, 3 letters, attributes, cursor).
   - The logo swap: tiles, attributes, **CHR patch after every CHR rebuild**.
   - Idle 1440 → intro replay.
5. **The password look:** `L866A` (`DAFC` $0F screen 1, set $72), the row 2-19 fill, joints, attribute, text,
   cursor, music $13.

**Size estimate:**
- Intro: ~350 lines (script ~200, helpers ~150).
- Title + menu + logo + CHR patch: ~150 lines.
- Password look: ~70 lines.
- `E7B7` and the held pad: ~40 lines.
- Total ≈ **600 lines** in a new `mm6_title5.c` on the Q5 model.

**Open points:**
- Replay after idle: the same intro, or a new random game.
- MM5's title has "©CAPCOM 1992" on row 26. The boot copyright is dropped, but this line is part of the title
  picture: keep it or blank it (coordinator).
- `LA21A` / `LA2D0` were read only far enough to size them (the kidnap actors' exact paths come from the
  transcription, checked against frames 1632-1872).

---------------------------------------------------------------------------------------------------------
## Built (2026-12-20): `src/mm6_title5.c` on the Q5 model (`mm6_scene5.c`: `mm6_scene5_title_*`, scene 5)

- The boot screens are left out. At begin the title is drawn into NT $2000 (pseudo-stage $10 / $0F screen 0)
  with the remix's patches; CAPCOM PRESENTS' banks are set and the picture is black.
- The intro (bank $0C) is transcribed scene by scene, including the ring of silhouettes, the city's explosions,
  the kidnapping (E7B7 as gravity only: the lab has no floor above y $93) and the scarf.
- START held cuts any scene to the title (LA1C6). The title replays the intro after $05A0 frames.
- Pseudo-stage screens drawn with DAFC cost one frame more than the model's lag, so `SCREEN` adds a yield
  (fitted to the recomp).
- Checked against the MM5 recomp:
  - With rows 11-17 and 20-26 masked, remix frames 391-2690 are identical to MM5's 300-2599 (offset 91). That
    covers the whole intro, scene 10 and the title fade-in.
  - The START skip, the 2- and 3-row menus (with a save), OPTIONS open/close, NEW GAME and the idle replay
    (music $49 at 2545, $0B again at 4001) all work.
  - A savestate taken in the lab scene matches an unbroken run for 499 of 499 frames.
- Logo tiles: $2B-$3F, $4B-$4F, $5B-$5C. C / G / I go to $03-$05, copied from bank $C2's ASCII font with its
  plane 0 moved to plane 1. They are patched after every CHR rebuild while banks C4/C6 are in (`m5_title_chr`).
- The ©CAPCOM 1992 line on row 26 is cleared, as on MM1.
- Correction to section 2: row 25's attributes are $23F1-$23F3 (attribute row 6), not $23E9-$23EB. The values
  F3 / 30 / 0C are right.
- Not done: the post-stage screen (section 7).
