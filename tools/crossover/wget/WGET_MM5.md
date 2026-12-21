# Mega Man 5: the weapon-get screen (research for the NES Remix's random weapon-get look)

Research only (2026-12-20). Covers how MM5 shows a weapon won from a Robot Master, phase by phase, and how the
remix could show any weapon (MM1-MM6, MM9) in MM5's look.

**The main finding: MM5's screen has no weapon demo.** Mega Man spins in a green band under a starfield, flashes
between his normal colours and the weapon's colours, and then "YOU GOT ...." is typed below. Nothing is fired.

Sources:
- The user's ROM `Mega Man 5 (USA).nes`, with `da65` disassemblies of PRG bank **$17** (at $8000) and the fixed
  banks $1E/$1F (at $C000). The lsmmega disassembly leaves bank $17 as `.bin`.
- Headless runs of the native recomp `MegaMan5NESRecomp/build-r5/MegaMan5Recomp`, using `--frame-log` (RAM,
  CIRAM, palette, OAM for every frame) and `--shot-every 1`.

**How the runs reached the screen:** copies of the ROM were patched so that 17:`L80E1` (the stage select, reached
by START on the title) begins `LDA #stage / STA $6C / JMP $8860`.
- The recomp checks the ROM's CRC32 (header database) and its PRG FNV hash. Both were restored with 5 forged bytes
  at bank $1B $1FB0 (zero padding) and 4 bytes in CHR 0x19000 (an all-zero 8 KB region).
- The runs used `--interp-only`.
- Input: `800 START` (skips the intro), `1000 START` (title). Screen set-up ends at frame 1026.
- Scratch, scripts and pictures: `/home/david/mm9-select-test/wget/mm5/` (`forge3.py`, `p0.nes`-`p7.nes`,
  `fl.py`, `sheet*.png`, `end34.png`, `mm_anim.png`).
- Stages 0 (Gravity), 3 (Gyro) and 4 (Star) were run.

**Verified** means seen in the ROM or a recomp run. **Inferred** means read from the code only.

File offsets:
- PRG bank b, address a → `0x10 + b*0x2000 + (a & 0x1FFF)`. Bank $17: `0x2E010 + (a - $8000)`.
- CHR 1 KB bank k → `0x40010 + k*0x400`.

---------------------------------------------------------------------------------------------------------
## 1. Entry, exit, code map (bank $17)

| addr (file) | what |
|---|---|
| 17:$801F (0x2E02F) | bank $17 entry with state $10: `$69`=0, `F465`, `JMP L8860` |
| **17:$8860** (0x2E870) | the weapon-get screen. `$6C` = stage. Stage ≥ 8 goes to the castle routines `L9272` / `L92CD` / `L9331` |
| 17:$887B | already owned (`F2B2[$6C] & $67`): straight to the stage select `L80E1`. Otherwise `$67` = `$6E` |
| 17:$8887-$88FE | set-up (section 2) |
| 17:$8901 | shutter (section 3, phase 2) |
| 17:$8925 | spin and fade-in (phase 3) |
| 17:$895D | colour flash (phase 4) |
| 17:$899C | 60-frame pause, then the text (phase 5) |
| 17:$89E4 | grants: `$B0+id` = $9C, for 1 or 2 ids |
| 17:$89F4 | 180-frame hold, then `JMP L853B` (the password screen, `TITLE_MM5.md` section 7) |
| 17:$8A3A | the stars: 64 bytes from `$8FE0` → OAM `$02C0`, sprite bank `$ED` = $49 |
| 17:$8A4A | per frame: move the stars, then `JMP F391` (entities drawn + frame) |
| 17:$8A7D | wait A frames, running `8A4A` (`$0570` forced 0) |

There is **no fade-out** in this routine. `L853B` → `L866A` fades out (**Verified**: frames 1696-1712).

---------------------------------------------------------------------------------------------------------
## 2. Set-up and backdrop (Verified: `--frame-log` at frame 1690)

1. `C3F1` (fade out), `C39D`, `C38F`, `C3B8`, frame, `C2D1` (rendering off), `F3F2`, mirroring **horizontal**
   (`FFB7` A=1).
2. `DAFC` pseudo-stage **`$26`=$10, `$27`=$0F**:
   - **screen 3** → NT $2000 (`$10`=0);
   - **screen 4** → NT $2800 (`$10`=8).
3. `L89FC` **Y=$98**, record 17:$8C0C (0x2EC1C).
   - CHR R0-R5 = **D2 00 00 00 00 00**.
   - Palette 17:$8C12 (0x2EC22): **`0F 20 26 17 | 0F 20 26 17 | 0F 0F 0F 0B | 0F 20 0F 0F || 0F 0F 2C 11 |
     0F 0F 20 37 | 0F 00 00 00 | 0F 00 00 00`**.
4. Mega Man (slot 0):
   - `$0300` = 1, `$0348` = `$0390` = `$0528` = 0;
   - `EA98` A=**$1B** (the animation);
   - x `$0330` = **$80**, y `$0378` = **$6C**.
5. `$FA` (scroll Y) = **$57**, `$9B` (IRQ line) = **$CE**, `$99` (IRQ mode) = 6.
6. `C2DB` (rendering on), frame, **music $14** (`EC5B`), fade in `C3EB`.

**Nametables** (rows × 32 columns):
- **NT $2000 (screen 3):**
  - rows 0-6 are $00 (black);
  - row 7 has the top of the centre hub, `60 61 62 63` at columns 14-17;
  - rows 8-9 are the **top rail**: `14 15` repeated, `13` at columns 12 and 19, hub `6C 70 71 72 73 6D` /
    `7C 78 79 7A 7B 7D` at columns 13-18;
  - rows 10-29 are **$01** (solid colour 3, palette 2 = **$0B dark green**).
- **NT $2800 (screen 4):**
  - rows 0-17 are $01 (green);
  - rows 18-19 are the **bottom rail** (hub `6E 68 69 6A 6B 6F` / `7E 64 65 66 67 7F`);
  - row 20 has `74 75 76 77` at columns 14-17;
  - rows 21-29 are $00 (black). The text goes here.
- **Attributes:**
  - `$23C0`: `ffx11 3f cf ff ff ff | a5 a5 a5 a1 a4 a5 a5 a5 | aa x40`. The rails are palettes 0/1 (`0F 20 26
    17`); the green is palette 2.
  - `$2BC0`: `aa x32 | 5a 5a 5a 1a 4a 5a 5a 5a | ff ff ff f3 fc ff ff ff | ff x16`. The text rows 20-29 are
    palette 3: `0F 20 0F 0F`, white on black.
- BG uses only tiles < $80, all in CHR 1 KB banks **$D2/$D3** (R0). R1 ($00) is unused.

**The split** (fixed-bank IRQ `C169`, `JMP ($97)`):
- Mode 6 writes `$2006` = **$29C0** (NT $2800, row 14, fine Y 0), scroll 0 and PPUCTRL `$FF | 2`.
  - Verified by the RAM (`$99`/`$9A` = 6, `$96` on) and the picture.
  - The handler is in the fixed bank after `C182`; the `C290` table was not decoded.
- In the final picture:
  - lines 0-119: NT $2000 at scroll 0;
  - from line 120 (`$9C`+1, `$9C`=$77): NT $2800 from row 14.
- So **the lower part is shifted down exactly one tile row**. The finished picture fits in **one nametable**:
  - NT $2000 rows 0-14;
  - then NT $2800 rows 14-28 as rows 15-29. The bottom rail lands at rows 19-20 and the text at row **23**.
  - Verified pixel rows: top rail y 66-79, green 80-149, bottom rail 150-165, text from about y 182.
- Mask `$FE` = $18: the left 8 pixels are hidden for BG and sprites (Verified: black left column).

**Stars:** 16 sprites, OAM `$02C0-$02FF`, list 17:$8FE0 (0x2EFF0), format Y / tile / attribute / X.
- Tiles **$76** (sprites 0-7) and **$77** (8-15), from sprite bank R3 = **$49**.
- Attribute **$21**: palette 1, **behind the BG**. They show only over the black and are hidden by the band and
  rails.
- Every frame (`8A4A`) each star moves Y+1, X-1. Stars 0-7 move twice (2 px a frame). Y wraps from $F0 to 0.
- Verified: down-left drift, two speeds.

---------------------------------------------------------------------------------------------------------
## 3. Phases and frame timing (Verified, stage 0; T = frame 1026, the first frame after set-up)

| # | frames | T+ | what |
|---|---|---|---|
| 1 | 1027-1040 | 1-14 | **music $14** queued (1027). Fade in (`C3EB`, 4 frames a step). The whole screen is green: top scroll $57, split at $CE, only a sliver of the bottom rail at y 237-239. No sprites |
| 2 | 1043-1071 | 17-45 | **shutter**: `$FA` and `$9B` both −3 a frame for 29 frames ($57→0, $CE→$77). The top rail slides down from off-screen to y 66; the bottom rail slides up from about y 216 to 150; the green band stays between them |
| 3 | 1072-1231 | 46-205 | stars appear. **Mega Man appears black** and fades in. Every 8 frames sprite palettes = target − `$0F` ($30, $20, $10, 0): normal colours from 1097. He **spins** (animation $1B: front, side, back, 8 frames of 5 = a 40-frame turn, the frame `$0540` 0-7, sprite bank `$EC` 00/02). The loop ends on the 4th turn's end (`$0E` = 4) |
| 4 | 1232-1311 | 206-285 | **colour flash**, 2 more turns (80 frames). Every 8 frames sprite palette 0 = `8ED7[$6C*4]` (weapon) when `$9D & 8`, else `8ED7+$20` = `0F 0F 2C 11` (normal). Palette 1 = `8EFB` `0F 0F 20 37` each time. **It always ends in the weapon's colours** (the last write is at `$9D`=72, bit 3 set) |
| 5 | 1312-1371 | 286-345 | 60 frames (`8A7D` A=$3C), still spinning |
| 6 | 1373-1509 | 347-483 | **typing**: 8 frames a letter, spaces free. Stage 0: 18 letters, last ('.') at 1509 |
| 7 | 1509-1689 | 483-663 | 180 frames (`8A7D` A=$B4), then `L853B`: fade out 1696-1712, the password screen, music $13 (1717) |

Total: about 670 frames from set-up to the fade-out. With two-line texts the typing is longer (more letters).

**Sound:**
- Only **music $14** (17:$88F9). There is no letter-typing sound and no effect.
- Verified: the sound queue `$DC-$E3` held only $28 (title confirm), $14 and then $13 (password screen).
- **Correction to `tools/crossover/mm5/MM5_WEAPONS.md` 5.3 / 8:** "sound $3C at 17:$899C" is the 60-frame wait
  (`LDA #$3C / JSR L8A7D`), not a sound.

**Weapon colours, `8ED7`** (17:$8ED7, 0x2EEE7, 4 bytes per stage, sprite palette 0 entries 0-3, Verified):

| stage | colours | | stage | colours |
|---|---|---|---|---|
| 0 Gravity | 0F 0F 20 14 | | 4 Star (and Super Arrow) | 0F 0F 28 17 |
| 1 Wave | 0F 0F 20 11 | | 5 Charge | 0F 0F 20 26 |
| 2 Stone | 0F 0F 20 07 | | 6 Napalm | 0F 0F 27 12 |
| 3 Gyro (and Rush Jet) | 0F 0F 20 1A | | 7 Crystal | 0F 0F 20 2C |
| +$20 normal | 0F 0F 2C 11 | | | |

- Entries 1-3 are in **MM6's order** (the same as MM6's normal `0F 2C 11`).
- They equal the remix's `k_wpn[].pal_off` colours for MM5 weapons (Gravity: `pal_off` PRG 0x256F = `0F 20 14`, Verified).

**Mega Man's sprite** (Verified OAM):
- Entries 1-7: tiles $00-$07 around (X $74-$84, Y $60-$70).
- Sprite palettes 0 (body) and 1 (face, `0F 20 37`).
- Animation $1B swaps sprite bank R2 (`$EC`) between $00 and $02.

---------------------------------------------------------------------------------------------------------
## 4. Text, font, layout (Verified)

**String:** 17:`$8F07 + 8EFF[$6C]`. `8EFF` (0x2EF0F) = `00 17 2C 42 69 92 A8 BE`.
- Bytes are **ASCII = tile numbers**.
- $20 (space) writes nothing: the column advances and there is no wait.
- **$5C hi lo** = new line. The next letter goes to PPU (hi, lo+1).
- $2E ('.') is written and **ends** the text.
- Then come 2 grant ids (the second is 0 for none).

**Write:** the 5-byte write-buffer record 17:$8FDB = `2A C6 00 00 FF` (one tile, `$19`=$FF flush). The first
letter goes to **PPU $2AC6** (NT $2800 row 22, column 6).

The texts (Verified on screen for stages 0, 3 and 4):

| stage | row 22 (col 6) | row 24 | row 26 |
|---|---|---|---|
| 0 | YOU GOT GRAVITY HOLD. | | |
| 1 | YOU GOT WATER WAVE. | | |
| 2 | YOU GOT POWER STONE. | | |
| 3 | YOU GOT GYRO ATTACK | AND ($2B0E, col 14) | RUSH JET. ($2B4C, col 12) |
| 4 | YOU GOT STAR CRASH | AND (col 14) | SUPER ARROW. ($2B4A, col 10) |
| 5 | YOU GOT CHARGE KICK. | | |
| 6 | YOU GOT NAPALM BOMB. | | |
| 7 | YOU GOT CRYSTAL EYE. | | |

Grants: 07, 01, 06, 02+0B, 05+09, 08, 04, 03.

**Font:** CHR 1 KB banks $D2/$D3 (R0), file 0x74810.
- Each glyph is colour 1 (white) on colour 3, with a colour-0 drop shadow. In palette 3 (`0F 20 0F 0F`) this
  reads as white on black.
- Glyph tiles (the others in $20-$5F are an outlined "box" placeholder):
  - **A-Z $41-$5A**;
  - **0-9 $30-$39**;
  - **'.' $2E, ',' $2C, '-' $2D, '?' $3F, '=' $3D**;
  - $22-$25 and $2F (a bar) are other glyphs.
- **Not usable:** $20 (space) is a box, so never write it; use $00, which is blank. '!' $21 and the apostrophe
  $27 are boxes too.

**Fit:** row 22 starts at column 6, and the visible area is columns 1-31.
- "YOU GOT " is 8 letters, so **a name of up to 17 characters plus '.'** fits on row 22 (to column 31).
- MM5's own longest line is 21 characters (columns 6-26).
- For a long name or two names, use MM5's three-line form: "AND" at column 14 of row 24, then the second line
  roughly centred on row 26 (column = 16 − len/2).

---------------------------------------------------------------------------------------------------------
## 5. Beat letters, Super Arrow, Rush Jet (brief; out of scope)

- **Rush Jet** and **Super Arrow** have no screen of their own. They are the second grant on Gyro's and Star's
  screens, in the three-line text above (Verified).
- **Beat letters** (M-E-G-A-M-A-N-V) are silent pickups (sound $24, a bit in `$6D`; `MM5_WEAPONS.md` 5.1-5.2).
  Bank $17 touches `$6D` / `$BC` only in the password decoder (17:$8761 area).
  - No Beat weapon-get screen was found in bank $17 (**Inferred**; other banks not searched).

---------------------------------------------------------------------------------------------------------
## 6. Showing any game's weapon in MM5's look

**Name.** Build "YOU GOT " + full name + ".". The remix's `k_wpn[].name` are 8-letter menu abbreviations
("Q.BOOMER", "M.MISSIL"). **A full-name table is needed** (open point, shared with every look).
- The longest full names (QUICK BOOMERANG, BLACK HOLE BOMB, 15) fit on one row.
- Characters allowed: A-Z, 0-9, `. , - ? =`. Spaces become a skipped column.
- Two-weapon gets (if the remix has any) can use the AND form.

**Colours.**
- In phase 4, use the weapon's 3 colours from `mm6_weapons.c` (`apply_palette`'s `p[0..2]`, the same order) in
  place of `8ED7[$6C*4]`: `0F p0 p1 p2` ↔ normal `0F 0F 2C 11`, ending on the weapon's.
- Palette 1 stays `0F 0F 20 37` (the face).
- MM6 / MM2 / MM3 / MM4 / MM9 colour triplets need no conversion: MM5's order is MM6's.
- The MM1 remapping in `mm6_weapons.c` is for tiles, not for `pal[]`. Check this when building.

**The demo.**
- **MM5 has none. The faithful MM5 look shows no firing.** I recommend keeping it that way: every MM5 weapon gets
  no demo either.
- The "look over MM6's engine" model (`mm6_post.c`) is not needed for a demo. If the coordinator still wants one
  in every look, see the variant at the end of this section.

**How to build it (recommended): a Q5 scene, like `mm6_title5.c`.**
- Everything the screen uses is already in the scene model (`mm6_scene5.c` / `mm6_scene5_int.h`):
  - `m5_draw_screen` (`DAFC` pseudo-stage $10/$0F, screens 3 and 4), `m5_mirror`, `m5_render_off/on`;
  - CHR from `$EA-$EF` (rebuilt by the model), `m5_set_sub` (`EA98` animation $1B on slot 0), `m5_render` (`F391`);
  - fades `C3EB`, write-buffer `m5_flush`, the sound queue (`m5_snd_param(0x14)` → `mm6_music_mm5_scene`).
- **One addition:** `want_split()` handles IRQ modes 5 and 2 only. **Add mode 6:** `$2006` = $29C0 → nt 2,
  y 112 (row 14, fine 0), x 0, at line `$9C`+1.
  - Without it, the shutter (phase 2) cannot be shown as MM5 does.
  - Fallback: draw the finished one-nametable picture (section 2) and skip the shutter.
- The script is about 120 lines of C: the 7 phases above, stars `8FE0`/`8A4A`, the colour flash and the typing
  loop (`89B1`).
- **Hosting:**
  - In `on_weapon_get` (3F:F6FB, `src/mm6_bosses.c`), when the pick is MM5, grant the weapon as MM6 would and
    return 1 (skip MM6's 3B:BD1B):
    - `mm6_weapons_grant(w)` for crossover weapons;
    - `$0688+id` = $1B for MM6's own.
  - Run the scene in the castle-map host (3B:BB4C / 3E:C5F6), as the title and the endings do.
  - Afterwards MM6 goes on to its SAVE / RETRY screen (3F:F2B4, whose look is picked separately by `mm6_post`).
  - Check: does skipping BD1B skip anything else MM6 does there (the `$06A5` path, the palette `$09` restore,
    `F708` gfx)? MM6_WEAPON_NOTES section 4: BD1B ends with a fade only, and the grant is BE34.
- **Music:** $14 through MM5's driver. MM5's jingle is a short tune whose end is not timed to the screen; the screen
  runs about 11 s.

**Variant with a demo (only if wanted, not MM5's):** let MM6's BD1B run underneath and present over it, as
`mm6_post.c` does.
- MM6's demo (slot 0, the player at x $A0 y $74, `$F0` frames of B presses) would start after MM5's phase 5.
- Present: MM5's BG (CIRAM, BG CHR $D2/$D3, BG palette) plus OAM made of MM6's demo sprites (player + shots,
  sprite tiles $71-$7F and MM6's sprite CHR) moved into the band (y about 96-140), with MM6's sprite palettes.
- Problems:
  - MM6's screen and MM5's have unrelated timelines (MM6 would need to be held or stretched);
  - the band has no floor for MM6's player to stand on;
  - both games want OAM and sprite CHR.
- Not recommended.

---------------------------------------------------------------------------------------------------------
## 7. Open questions

1. A full weapon-name table for "YOU GOT ..." (all looks need it). The current names are 8-letter menu
   abbreviations.
2. Demo or no demo in looks whose game has none: MM5 has none. Recommendation: none.
3. When MM5's look is picked, the post screen after it is a separate pick. MM5 itself goes straight to its
   password screen with no fade of its own (the fade is `L866A`'s).
4. Mode 6 split in the Q5 presenter, or the one-nametable approximation without the shutter.
5. Not checked: the `C290` IRQ table bytes; Mega Man's exact OAM frames per animation step (rendered by MM5's
   `DF5E` in the model anyway); stages 1, 2, 5-7 on screen (only their data was read).
