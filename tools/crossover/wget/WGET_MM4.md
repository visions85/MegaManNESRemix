# Mega Man 4: the weapon-get screen (research for the NES Remix)

Research only (2026-12-20). Covers MM4's weapon-get screen ("YOU GOT / FLASH STOPPER") from entry to exit, and
how the remix could show **any** weapon from any game (MM1-6, MM9) on it when MM4 is the randomly picked look.

Sources: disassembly `/home/david/code/mega-mega-man/mm4` (bank $39 `L_8CBC`, fixed bank), the user's ROM
`Mega Man 4 (USA) (Rev 1).nes`, and headless runs of the native recomp
`/home/david/code/mega-mega-man/MegaMan4NESRecomp/build/MegaMan4Recomp`. The run used a single-player version of
`tests/routes/coop-boss.route` (Bright Man, boss HP poked low, buster shots). It took a savestate at frame 3900,
a screenshot every frame from 3901 to 4800, and `--mem-out` dumps at 4060/4070/4078/4100/4300/4449/4451/4520.
Scratch files: `/home/david/mm9-select-test/wget/mm4/` (`solo.txt` route, `s3900.cycstate`, `run3/s_NNNNN.png`,
`mem_*.txt`, `bg_tiles.png` / `sp_tiles.png` CHR sheets, `flash.png`).

**Verified** means seen in the ROM or in a recomp run. **Inferred** means read from the disassembly only.
ROM file offset = `0x10 + bank*0x2000 + (addr & 0x1FFF)` (8 KB banks). The Rev 0 / Rev 1 differences (3 bytes,
bank $2C $B74A and $FFF0-1) do not touch anything used here.

---------------------------------------------------------------------------------------------------------
## 0. Summary

- **There is no weapon demo.** MM4's screen is a **big Mega Man bust** (an animated sprite) on a black room
  with a wire-grid floor and ceiling. The bust spins, slides left, "YOU GOT" and the weapon name are typed,
  and the suit flashes into the weapon's colours. Nothing is fired. (Verified)
- For a foreign weapon the screen needs only three things: **the name** (typed with MM4's font, A-Z only),
  **the weapon's colours** (three colours; the remix already derives them in `apply_get_palette`), and
  **the grant** done in C. No foreign-weapon code has to run, so no MM6 object loop is needed underneath.
- Best host: a new scene in `src/mm6_scene4.c`. It already models MM4's visual-set loader, nametable streamer,
  entity animator (sub $70 is a pure animation), fades, NMI and sound queue. MM6's thread is parked in a frame
  wait meanwhile.

---------------------------------------------------------------------------------------------------------
## 1. Entry and routing (Inferred, plus the run)

- Stage-end handler: bank $39 entry 2 (`$8003` vector → `$8C7C`). It is reached from fixed `L_C822`, which the
  disassembly mislabels "game over"; it is the generic stage end.
- `L_8C85`: for a robot master stage (`stage_id` < 8) not yet beaten (`bosses_beaten & $FCBF[stage]`), it sets the
  bit and falls through to **`L_8CBC`, the ceremony**. A rematch jumps straight to `L_8E78` (password screen).
- Fortress stages never show it.
- Stage numbering (`stage_id`): 0 Bright, 1 Toad, 2 Drill, 3 Pharaoh, 4 Ring, 5 Dust, 6 Dive, 7 Skull.

---------------------------------------------------------------------------------------------------------
## 2. Phases and frame timing

Code is bank $39 `L_8CBC`-`L_8E78` (ROM 0x72CCC-0x72E88). Frame numbers are from the recomp run (Bright Man).
"+n" is frames from the first visible frame of the screen (4082).

| # | code | what happens | run frames | V/I |
|---|---|---|---|---|
| 1 | `palette_fade_out` | the boss room fades, 4 frames per step | 4009-4022 | V |
| 2 | `oam_clear`, `entity_clear_all`, `L_85AD`; rendering off; **visual set $16**; rendering on; `$2A`=0; `stage_id`=$11 (pseudo-stage); 32 × (`nametable_write_setup` + `frame_wait`), one column per frame | black | 4023-4081 | V (black), I (detail) |
| 3 | palette `39:$92DF` (32 bytes) → fade targets `$0620`; slot 0 = **type $01 (player) sub $70**, flags $90, X $80, Y $70; one `entity_tick_frame` | | | V (RAM) |
| 4 | refill all owned meters `$B0-$BE` (bit 7 set → $9C) | | | I |
| 5 | **`queue_sound_param $14`** (weapon-get fanfare), `palette_fade_in` | music starts in the black part (`$D9`=$14 by 4060) | ~4060-4081 | V |
| 6 | `INC nmi_skip_render`; loop `entity_tick_frame` until `ent_anim_phase` = 8: the bust **spins** (side, front, side ...: 8 phases × 9 frames) at X $80 | screen appears at full brightness | **4082-4151** (+0..+69) | V |
| 7 | `frame_wait_x 30` | hold | 4152-4182 | V |
| 8 | `DEC ent_x_px` + `entity_tick_frame` with `ent_var3`=0 (animation held) until X = $48: the bust **slides left 1 px/frame**, 56 frames | | 4183-4238 | V |
| 9 | `nmi_skip_render`=0; `L_9281` block 0 **"YOU GOT"**, typed | 7 letters × 10 frames | 4239-4308 | V |
| 10 | `frame_wait_x 10` | | 4309-4318 | V |
| 11 | **the grant**: `$B0[$93B1[stage]]` = $9C (owned + full) | | | I |
| 12 | `L_9281` block stage+1 = **the weapon name**, typed | 13 letters × 10 frames ("FLASH STOPPER") | 4319-4448 | V |
| 13 | **flash**, `entity_tick` = 60 frames: every frame the 16 sprite colours `$0610-$061F` (and targets `$0630-`) = the normal suit (`$92EF` block 0) or the weapon's (block stage+1). The weapon colours show when bit 1 of the counter is clear, so the period is 4 frames (2 on, 2 off). The last frame is the weapon colours, and they stay (targets too) | | 4449-4508 | V |
| 14 | `frame_wait_x 60` | hold | 4508-4568 | V |
| 15 | Toad (stage 1) / Drill (stage 2) only: the Rush part (section 7). Otherwise `JMP L_8E78` | | | I |
| 16 | `L_8E78`: `frame_wait_x 60`, then `L_8F49` = fade out → the password screen (music $0D) | hold, then fade out | 4569-4628, fade **4629-4640** | V |

Totals: about **59 black frames**, then the picture for **547 frames** (4082-4628, about 9.1 s), then a
16-frame fade. Only the typing (row 12) depends on the name: **10 frames per character, spaces included**.

The fade-in (step 5) runs in RAM: `$0600` is part-faded at 4070 and full at 4078. But the PPU palette is still
all $0F at 4078, and the screen goes from black to full brightness at 4082 (Verified in the recomp). Why
was not determined (Inferred: rendering or uploads stay off until the first `nmi_skip_render` frame). A remix
version may simply cut in, as the recomp shows, or fade in over 16 frames.

---------------------------------------------------------------------------------------------------------
## 3. The backdrop

- **Visual set $16** (pointer `28:$B800/$B870 + $16` → record `28:$BB1F`, ROM 0x51B2F). Verified: the CHR RAM dump
  matches the ROM byte for byte.
  - **BG $0000-$0FFF** = bank $18 `$9000-$9FFF` (16 pages, ROM 0x31010-0x3200F).
  - **Sprites $1000-$1FFF** = bank $04 `$8000-$8FFF` (16 pages, ROM 0x08010-0x0900F).
  - The record has no colour bytes (first byte $FF).
- **Nametable**: pseudo-stage **$11** (layout bank $31 at $A000), **screen 0** (`$2A`=0), drawn by
  `nametable_write_setup`. The title uses screen 2 and the password screen uses screen 1 of the same pseudo-stage.
  Verified CIRAM:
  - **rows 0-6**: a wire-grid ceiling in perspective (tiles $A0-$FF);
  - row 7: a horizon band;
  - **rows 8-17: empty, filled with tile $9B** (solid colour 3 = black under BG palette 0);
  - **rows 18-29**: a wire-grid floor in perspective.
  - Attributes: palette 1 for the grids, 0 for the empty band. Scroll 0. BG uses table $0000, sprites $1000.
- **Palette `39:$92DF`** (ROM 0x732EF), BG: `0F 29 19 0F | 0F 3C 2C 11 | 0F 2C 11 01 | 0F 00 00 00`. The backdrop is
  black. The text is BG palette 0 colour 1 = **$29 green**. The grids use palette 1 ($3C/$2C/$11).
  - The sprite half starts as `$92EF` block 0 (normal suit).
  - Verified: `$0600` at frame 4520 = `0F 29 19 0F 0F 3C 2C 11 0F 2C 11 01 0F 00 00 00 | 0F 20 14 04 0F 20 37 27 0F 20 14 27 0F 20 14 16`.

---------------------------------------------------------------------------------------------------------
## 4. Mega Man (the bust) and his colours

- Slot 0, type $01, **subtype $70**, flags $90, at Y $70.
  - Spin at X $80 until animation phase 8, then slide to X $48.
  - 44 to 46 sprites, Y $50-$88, 40 × 56 px. Tiles $84-$C9 in the final pose, from sprite CHR bank $04.
  - The final pose is a right-facing profile, OAM attributes $40-$43 (H-flip, **sprite palettes 0-3**).
  - (Verified: OAM at 4300 / 4520 has 44 sprites at X $2F-$57. Slot 0 phase 8, X $48.)
- **Suit colours, `39:$92EF`** (ROM 0x732FF): 16 bytes per block (sprite palettes 0-3); block 0 = normal,
  block stage+1 = the weapon:

| block | pal 0 (body) | pal 1 (skin) | pal 2 | pal 3 |
|---|---|---|---|---|
| normal | 0F 2C 11 01 | 0F 20 37 27 | 0F 20 11 27 | 0F 2C 11 16 |
| Flash | 0F 20 14 04 | 0F 20 37 27 | 0F 20 14 27 | 0F 20 14 16 |
| Rain | 0F 31 29 19 | = | 0F 20 29 27 | 0F 31 29 16 |
| Drill | 0F 10 16 06 | = | 0F 20 16 27 | 0F 10 16 16 |
| Pharaoh | 0F 36 26 16 | = | 0F 20 26 27 | 0F 36 26 16 |
| Ring | 0F 38 18 08 | = | 0F 20 18 27 | 0F 38 18 16 |
| Dust | 0F 20 10 00 | = | 0F 20 10 27 | 0F 20 10 16 |
| Dive | 0F 20 11 01 | = | 0F 20 11 27 | 0F 20 11 16 |
| Skull | 0F 3C 21 1C | = | 0F 20 21 27 | 0F 3C 21 16 |

  The pattern, for a weapon with light / mid / dark colours L / M / D:
  - **pal 0 = `0F L M D`**;
  - **pal 1 = `0F 20 37 27`** (fixed);
  - **pal 2 = `0F 20 M 27`**;
  - **pal 3 = `0F L M 16`**.

  D is M − $10 except Skull ($1C). The remix's MM6 weapon-get code already computes exactly this triple from a
  weapon's two colours (`apply_get_palette` in `src/mm6_weapons.c`: c1, mid, dark, with the MM5-from-ROM case).
  So any weapon k gives its MM4 block with no new data.
- In `flash.png`, the body and helmet take L/M/D, and the face, eye and white stay. (Verified: Bright Man's purple.)

---------------------------------------------------------------------------------------------------------
## 5. Text, typing and font

- **Writer `39:L_9281`** (ROM 0x73291), Y = block:
  - Pointers: lo `39:$94D9` (ROM 0x734E9), hi `39:$94F1` (ROM 0x73501). Each record is PPU hi, PPU lo, the
    tiles, then $FF.
  - One tile per write-buffer record (`$0780` hi, lo, count 0, tile, $FF), flushed by the next NMI.
  - Then `frame_wait_x 10` and the next column.
  - Sound **$35** (typewriter blip, `queue_sound`) on every character, spaces included. Blocks $0B-$12 (boss
    names, the stage intro) are silent. (Inferred; the timing is Verified.)
- **Records** (Verified by decoding the ROM; rows and columns from the PPU address):

| block | 39:addr (ROM) | PPU | row, col | text |
|---|---|---|---|---|
| 0 | $93D5 (0x733E5) | $214F | 10, 15 | YOU GOT |
| 1-8 | $93DF.. (0x733EF..) | $218F | 12, 15 | FLASH STOPPER, RAIN FLUSH, DRILL BOMB, PHARAOH SHOT, RING BOOMERANG, DUST CRUSHER, DIVE MISSILE, SKULL BARRIER |
| 9 / $0A | $9457 / $9462 | $218F | 12, 15 | RUSH JET / RUSH MARINE |
| $0B-$12 | $9470.. | $224A-$224C | 18, 10-12 | boss names (stage intro) |
| $13 | $94CF (0x734DF) | $21D5 | 14, 21 | ADAPTOR |

- **Layout**: "YOU GOT" on row 10, the name on row 12, both from **column 15** (X 120). The bust occupies about
  columns 5-11. Rows 8-17 are empty from column 0 to 31.
  - **Longest name that fits: 17 characters** (columns 15-31). 16 if column 31 is to be avoided (TV overscan).
  - MM4's longest is RING BOOMERANG (14). The longest names in the crossover (QUICK BOOMERANG, JEWEL SATELLITE,
    BLACK HOLE BOMB, SILVER TOMAHAWK, BLIZZARD ATTACK) are 15: **all fit on one line**.
  - Also usable: row 14 (Rush's "ADAPTOR" line) for a third line or a two-line name.
- **Font** (Verified, CHR dump of visual set $16, `bg_tiles.png`):
  - **A-Z = $80-$99** (letter = $80 + n);
  - **$9A = blank** (colour 0: the space between words);
  - **$9B = solid colour 3** (the fill; black here);
  - **$9C-$9F empty**.
  - **No digits, no '.', no '-', no other punctuation** in this CHR. Names must be full words: the remix's
    8-character menu names ("F.STOPPR") cannot be printed. A full-name table is needed (none exists in `src/`).
  - For a name with a digit or a hyphen (MM2's ITEM-1/2/3), poke glyphs into the unused tiles $9C-$9F. MM4's title
    font (visual set $11, bank $14: digits $01-$09, punctuation $24-$2F) is the same style (Inferred), so its
    tiles can be copied.

---------------------------------------------------------------------------------------------------------
## 6. Sound and music

- **Music $14** (weapon-get fanfare): `queue_sound_param` just before the fade-in. Verified: `$D9` = $14 from
  frame 4060 to the end of the screen. Nothing else is queued until the password screen's **$0D**.
- **Typewriter blip $35** per character (Inferred, see section 5).
- No teleport sound: sub $70 is the bust, not a beam.

---------------------------------------------------------------------------------------------------------
## 7. The Rush part (Toad → Rush Marine, Drill → Rush Jet; Inferred, probably out of scope)

After phase 14, for stage 1 or 2 only:
1. Grant (`$B3` Marine for Toad, `$B2` Jet for Drill), set `$64`=$70 (fade skip mask), fade out, clear OAM.
2. Patch `39:$93B9` blanks rows 10 and 12 from column 15 with $9B.
3. One BG colour (`$0603`) blinks between $16 / $0F (`$938F`): 4 × 10 frames, then 60 frames.
4. Slot 0 becomes **Rush (type $81, sub $36)**, palette `$937F`. Fade in, 30 frames.
5. Rush walks from X $80 to $48.
6. "YOU GOT" / "RUSH MARINE" or "RUSH JET" (blocks $0A / 9; the code picks 9 for stage 2) / "ADAPTOR" (block $13,
   row 14 column 21), with 10-frame gaps, then 60 + 60 frames.

This three-line layout could serve the remix's Rush or adaptor gets, if ever wanted.

## 8. Item gets: Wire and Balloon (Inferred, out of scope)

- They are **in-stage pickups**, with **no get screen**: bank $3B `L_BC4A`/`L_BC66` ($BC66, ROM 0x77C76).
- A pickup with subtype ≥ $51 sets the meter `$0064+sub` (`$B5` Wire / `$B6` Balloon) = $9C.
- It plays **jingle $3A**, sets `ceremony_timer` = $FF and player state **$11**. Mega Man stands for 255 frames,
  then teleports out with `$1F` = 1.
- Fixed `L_C7F6` sends state $11 to `L_C835` / `L_C541`: the **stage is re-entered at checkpoint 1**. Lives are not
  touched. Nothing is shown.

---------------------------------------------------------------------------------------------------------
## 9. Showing another game's weapon on MM4's screen (the remix)

### What changes per weapon
- **Name**: row 12, column 15, typed at 10 frames per character with blip $35, in MM4's font ($80 + letter, $9A
  space). It needs a full-name table (section 5). "YOU GOT" stays.
- **Colours**: phase 13 alternates block 0 with the weapon block of section 4, built from the weapon's colours.
  - Take `c1, mid, dark` as `apply_get_palette` makes them for MM6's BG-palette flash.
  - Write pal 0 `0F c1 mid dark`, pal 2 `0F 20 mid 27`, pal 3 `0F c1 mid 16`, with pal 1 unchanged.
  - MM6's own weapons have only light / dark too; the same function covers every game.
- **Timing**: only phase 12's length changes.
- **Demo: none.** MM4 shows no shot, so nothing foreign has to run. This is the simplest look of all: no MM6
  object loop underneath, no shot tiles, and no `$0699` stand-in during the screen.
  - Adding a demo would be an invention: Mega Man is a bust, with no room for a standing figure.
  - If a demo is wanted for consistency, the only fitting place is after phase 14, on a separate MM6-run
    stretch. That would be a different screen. **Recommendation: no demo for MM4's look.**

### How to host it (recommendation, Inferred)
1. **A new scene in `mm6_scene4.c`** (say `MM6_SCENE4_WEAPON_GET`, arg = remix weapon k). The model already has
   every piece:
   - `m4_visuals(0x16)` and `m4_nt_column` with `Z_STAGE`=$11 and `Z_SCREEN`=0 for 32 frames;
   - `m4_set_sub(0, 0x70)` with `E_TYPE`=1 and `E_FLAGS`=$90, then `m4_entity_tick` (animation only, which is all
     sub $70 needs; `ent_var3`=0 holds it during the slide);
   - the `$0780` write buffer for the letters, fades and `m4_snd`;
   - the music through `mm6_music_mm4_scene(0x14)`, as the other MM4 scenes play MM4 ids.

   The script is a transcription of section 2, with the name and the colours from C instead of
   `$94D9[stage+1]` and `$92EF[stage+1]`. Data comes from the player's MM4 ROM at run time (`m4_b`), as
   `mm6_title4.c` / `mm6_post.c` do.
2. **Entry**: `mm6.boss.weapon-get` at 3F:F6FB (`on_weapon_get`, `src/mm6_bosses.c`), where MM6 is about to run its
   own screen 3B:BD1B.
   - When the pick is MM4, do the grant in C: `mm6_weapons_grant(k)` for crossover weapons. For MM6's own weapons,
     the same effect as BD1B's BE34: `$0688+F700[$51]` = $1B.
   - Then park MM6's main thread in its frame wait **3E:C5F6** with a pushed return to the RTS that ends F6FB's
     `JSR CB28`. This is the same trick as `mm6_post.c` `quit_begin` (push the return addresses, A = 255) or
     `mm6_scene4_on_map`.
   - Run one MM4 frame per MM6 frame, presenting Q4's picture.
   - Release the wait (`$25`) when the scene ends, restore MM6's shadows (`end_scene`), and let MM6 go on to
     F2B4 (the post screen, itself in a random look).
   - MM6's fade (`$48`) should be 0 while the scene runs (the scene does its own fades).
3. The skip of MM6's screen when a weapon has no name (`return 1` today) remains the fallback when the MM4 ROM is
   missing (`mm6_crossover_mm4()` NULL). The pick should then exclude MM4, as `mm6_post.c playable()` does.

### Open questions
- Is a remix-wide full-name table wanted, with names up to 15 to 17 characters? The menu names cannot be used
  (they need '.').
- Names with digits or a hyphen (MM2 ITEM-1/2/3): poke glyphs into $9C-$9F, or spell them out ("ITEM ONE")?
- Faithful cut-in at frame +0, or a visible 16-frame fade-in? Real hardware was not checked. The recomp shows
  a cut.
- Should the Rush part ever be reused (Rush and adaptor gets), or always skipped? The remix grants Rush differently.
- The $35 blip on every character (spaces included) is from the code only. It was not checked in a WAV
  (`--wav-out` was not run).
