# Mega Man 3: the weapon-get screen ("YOU GOT ...") (research for the NES Remix)

Research only (2026-12-20). The remix wants a random game's weapon-get screen each time a weapon is won, for any
weapon from any game. This note covers MM3's screen: every phase, timing, backdrop, Mega Man's sprite and colour
change, text and font, music, and how it could show another game's weapon.

Sources:
- Disassembly `/home/david/code/mega-mega-man/mm3`:
  - `src/bank18_stage_select.asm` $9410-$9580: the screen.
  - `src/fixed/game_loop.asm` `frame_loop_boss_defeated`: the caller.
  - `src/fixed/player_states.asm` `player_victory` / `player_teleport`: the in-stage part before it.
- The user's ROM `Mega Man 3 (USA).nes`.
- Headless runs of the native recomp `Megaman3NESRecomp/build/MegaMan3Recomp`:
  - Start: route `tests/routes/boot_snake.route` (Snake Man stage gameplay), saved at frame 7700.
  - The saved state was patched: RAM `$59` = 1 ("boss defeated" flag) and, for other bosses, `$22` = stage id.
    RAM sits at byte 91 of the `CYCSTATE` file, with no checksum.
  - Loaded with `--load-state`, then `--shot-every 1` and `--mem-out` at frame 8100 / 8250.
  - Scratch files are in `/home/david/mm9-select-test/wget/mm3/`:
    - `f1/` and `g0` `g1` `g7` `shots/`: screenshots.
    - `m8100.bin`: memory dump. `nt8100.bin`: nametable.
    - `chr.png`, `font2.png`: CHR pages.
    - `sheet1.png`, `sheet2.png`: contact sheets.

**Verified** means seen in a recomp run, a memory dump or ROM bytes. **Inferred** means read from the disassembly
only.

**Address conventions:**
- MM3 is MMC3 with 8 KB PRG banks. ROM offset = `0x10 + bank*0x2000 + (addr & 0x1FFF)`.
- Bank $18 runs at **$8000** here, so its addresses are `$9xxx`.
- Bank $03's tables are read with bank $03 at **$A000**.
- CHR ROM starts at 0x40010. 1 KB page n is at `0x40010 + n*0x400`.

**Disassembly label warnings:**
- `bank18_stage_select.asm` calls this screen **"Robot Master stage intro"** (`robot_master_intro` $9410, entry
  jump `$9000`). Its comments say the following, all wrong for this screen:
  - "boss sprite drops": it is Mega Man's teleport beam **rising**.
  - "boss face palette flash": it is Mega Man's flash into the weapon colours.
  - "fade_palette_to_black": it is a **fade-in** of one BG palette.
- It really is the weapon-get screen. The only caller is `frame_loop_boss_defeated` (fixed), when RAM `$59` != 0.
  `$59` is incremented by `player_teleport` when Mega Man leaves the screen after a boss.
- `MUSIC_BOSS_INTRO = $35` in `constants.inc` is really the weapon-get music. Memory note: MM3 labels mislead.
- `SFX_WEAPON_GET = $31` is the in-stage absorb jingle. It is not part of this screen.

---------------------------------------------------------------------------------------------------------
## 1. Where it sits in MM3's flow

1. A boss dies. Player state $0C `player_victory` runs: walk to x $80, the super jump, 4 batches of "absorb"
   explosions, then **SFX $31** (`victory_phase_continue`). The weapon is granted there: ammo slot = $80, then the
   HUD update.
2. State $0D `player_teleport` waits 60 frames, then plays the teleport beam out (SFX_TELEPORT). When Mega Man
   leaves the top of the screen it:
   - sets `bosses_beaten` ($61) |= bit;
   - `inc $59`;
   - for Needle (stage 0): `$AD` = full (Rush Jet);
   - for Shadow (stage 7): `$AB` = full (Rush Marine).
   (Inferred)
3. The game loop sees `$59` != 0. It sets banks $18 / $10 and calls **`18:$9000` → `$9410`**, the screen (Inferred;
   the screen was verified by setting `$59`).
4. The screen does `jmp stage_loading_entry` ($9581): the stage select, or the Doc Robot stage select after all 8.
   In the runs, the password screen ("STAGE SELECT" box) followed.
5. **Doc Robot stages ($08-$0B) and Wily stages have no weapon-get screen.** `$9410` jumps straight to
   `stage_loading_entry` when `stage_id >= 8`. (Inferred)

---------------------------------------------------------------------------------------------------------
## 2. The screen, phase by phase (18:$9410, ROM 0x31420)

Frame 0 = the first frame of the screen code. Frames were measured in the Snake run (absolute 7701 = 0), one
screenshot per frame. **The pad is never read: the screen cannot be skipped.** (Inferred: only `task_yield_x` and
frame loops; no input was given in the runs.) Total: **about 575 frames, 9.6 s**.

| frames | what (code) | V/I |
|---|---|---|
| (entry) | Refill every weapon whose ammo byte has bit 7 set (the newly won weapon is $80) to $9C (`$9410`). If stage >= 8, go to stage loading. | I |
| 0-12 | `fade_palette_out` of the stage (3 steps, 4 frames each), then black | V |
| ~13 | OAM cleared; **`submit_sound_ID_D9 $35`**: the weapon-get music (RAM `$D9` = $35 in the dump; audio non-silent throughout); `reset_stage_state` | V |
| 13-40 | Rendering off, black. Nametable $2000 filled from **layout 7 of pseudo-stage $14** (`$22` = $14 temporarily; `metatile_screen_ptr_by_id 7`, `fill_nametable_progressive`, 4 rows per frame; the disassembly says bank $13 $B0C0). Then PPU tables 03:**#5** ("YOU GOT") and 03:**#(stage+6)** (the weapon name). CHR from 18:$9D46, palette from 18:$9D16 into `$0620`. | V (result) / I (sources) |
| 41-52 | `fade_palette_in`: the orange bands appear; text is still invisible (its BG palettes are all `0F`) | V |
| 53-86 | Entity slot 0 = Mega Man: x $80, y $E8, **anim $B0** (teleport beam, bank $1B), facing right. Y -= 4 per frame up to $74 (**the beam rises from below**). When anim state = 2: **anim $1A** (the big pose). | V |
| 87-147 | Holds 60 frames (`task_yield_x $3C`) | V |
| 148-179 | **Slides right**: x $80 → $C0, 2 px per frame (32 frames) | V |
| 180-239 | Holds 60 frames | V |
| 240-255 | `$954A` Y=3: **BG palette 1 fades in** from palette 0 (subtract $30/$20/$10/$00, 4 frames per step) → **"YOU GOT"** appears (visible steps at 244 / 248 / 252). Then 30 frames. | V |
| 286-301 | Y=7: **BG palette 2 fades in** → **the weapon name** | V |
| 302-335 | Chained **colour flash**: 17 iterations × 2 frames. Even: weapon colours (18:$9BB7 table) into **sprite palettes 0 and 2** (`$0610` / `$0618`, colours 1-3). Odd: Mega Man's blue from `$0630` / `$0638`. **Ends on the weapon colours.** | V |
| 336-351 | Y=$0B: **BG palette 3 fades in** → **"AND" / "RUSH JET"** or **"RUSH MARINE"** (Needle and Shadow only; nothing visible for the others). Then 30 frames. | V |
| 382-561 | Holds 180 frames (`task_yield_x $B4`) | V |
| 562-574 | `stage_loading_entry` → the stage select's `fade_palette_out` → next screen. Music $35 plays until the next screen requests its own (Inferred). | V |

**There is no weapon demo** (verified: no shot or test firing in any run; the code has none).

---------------------------------------------------------------------------------------------------------
## 3. Backdrop (verified: nametable dump at 8100, `nt8100.bin`)

- Nametable $2000:
  - Rows 0-6: horizontal stripes. Rows 0, 1, 3 = tile $54; rows 2, 4, 5 = $44; row 6 = $35.
  - Rows 7-22: black (tile $24, all colour 0).
  - Rows 23-29: the mirror. Row 23 = $36; rows 24, 25, 27 = $44; rows 26, 28, 29 = $54.
  - Scroll 0. No sprites besides Mega Man.
- Attributes:
  - `$23C0-$23D7` = 00: rows 0-11, palette 0.
  - `$23D8` = **A5**: rows 12-13 palette 1, rows 14-15 palette 2.
  - `$23E0` = **FA**: rows 16-17 palette 2, rows 18-19 palette 3.
  - `$23E8` = **0F**: rows 20-21 palette 3, rows 22-23 palette 0.
  - Rest 00. Every attribute row is the full width.
- It is easy to rebuild directly (no need to decode the level layout): 7 stripe rows top and bottom plus black.
- CHR (`$E8-$ED`, table **18:$9D46**, ROM 0x31D56) = **7C 7E 38 39 36 25**:
  - BG: 2 KB banks $7C (pages $7C-$7D) and $7E. The font and stripes are in pages $7C / $7D.
  - Sprites: 1 KB pages $38, $39, $36, $25.
- Palette **18:$9D16** (ROM 0x31D26), 32 bytes:
  - BG0 = `0F 20 26 0F` (orange stripes, white text colour). BG1-3 = `0F 0F 0F 0F` (text hidden until its fade).
  - SP0 = `0F 30 3C 11`, SP1 = `0F 16 26 27`, SP2 = `0F 01 2C 11`, SP3 = `0F 30 37 26`.
  - Verified in `$0620` and `$3F00` (BG1-3 become `0F 20 26 0F` after the fades).

---------------------------------------------------------------------------------------------------------
## 4. Mega Man (verified: OAM dump at 8100)

- One entity (slot 0) drawn by MM3's own sprite system:
  - **anim $B0**: the beam, bank $1B.
  - **anim $1A**: the pose, bank $1A. It is a big jumping / fist-raised Mega Man.
  - The pose is static (the picture hash is unchanged for 60+ frames).
- Final position x $C0, y $74. The drawing is **60 sprites**:
  - box x $A8-$DF, y $48-$A7;
  - tiles $00-$3A and $69 (sprite pages $38 / $39);
  - all four sprite palettes are used: mostly 2 (body), 3 (face, `30 37 26`), 0 (highlights), 1 (3 sprites).
  - Up to 7 sprites share a scanline (under 8), so there is no flicker.
- **Colour change:** table **18:$9BB7** (ROM 0x31BC7), 8 bytes per stage (stage order Needle, Magnet, Gemini, Hard,
  Top, Snake, Spark, Shadow):
  - bytes 1-3 → SP0 colours 1-3;
  - bytes 5-7 → SP2 colours 1-3;
  - bytes 0 and 4 (0F) are unused.
  - SP1 and SP3 never change.

| boss | SP0 (1-3) | SP2 (1-3) |
|---|---|---|
| base (blue) | 30 3C 11 | 01 2C 11 |
| Needle | 30 30 17 | 07 30 17 |
| Magnet | 30 10 16 | 06 10 16 |
| Gemini | 30 30 21 | 11 30 21 |
| Hard | 30 10 01 | 0C 10 01 |
| Top | 30 27 00 | 00 28 00 |
| Snake | 30 30 19 | 09 30 19 |
| Spark | 30 30 26 | 16 30 26 |
| Shadow | 30 34 14 | 04 34 14 |

- Rule (holds except Top Spin): with the weapon's in-game (light L, dark D):
  - SP0 = `30 L D`.
  - SP2 = `darker(D) L D`, where darker(D) = D - $10. For D < $10, MM3 uses $0C for $01 and $00 for $00.
- Exception: Top Spin's in-game colours are `36 00` (remix `k_wpn`), but this screen uses 27 / 28.
- Verified: snake end colours `30 30 19 / 09 30 19` in `$3F10` at 8100; Needle, Magnet and Shadow pictures in
  `sheet2.png`.

---------------------------------------------------------------------------------------------------------
## 5. Text and font

**No typing effect.** Each line is written whole into the nametable while the screen is black. It appears by its
BG palette fading in (4 steps), one palette per line group (verified: frame-by-frame screenshots).

PPU write tables in bank $03:
- Pointers: low **03:$A56D**, high **03:$A580**, index X (ROM 0x657D / 0x6590).
- Record format: `hi lo count-1 tiles...`, ended by a byte with bit 7 set.
- Writer: 18:`$939E` → queue `$0780`. Decoded from the ROM; verified on screen:

| # | PPU | row, col | text |
|---|---|---|---|
| 5 | $2188 | 12, 8 | YOU GOT |
| 6 (Needle) | $21E5 / $224A / $2288 | 15,5 / 18,10 / 20,8 | NEEDLE CANNON / AND / RUSH  JET (two spaces) |
| 7 (Magnet) | $21E5 | 15, 5 | MAGNET MISSILE |
| 8 (Gemini) | $21E5 | 15, 5 | GEMINI LASER |
| 9 (Hard) | $21E7 | 15, 7 | HARD KNUCKLE |
| 10 (Top) | $21E7 | 15, 7 | TOP SPIN |
| 11 (Snake) | $21E7 | 15, 7 | SEARCH SNAKE |
| 12 (Spark) | $21E6 | 15, 6 | SPARK SHOCK |
| 13 (Shadow) | $21E5 / $224A / $2288 | 15,5 / 18,10 / 20,8 | SHADOW BLADE / AND / RUSH MARINE |

- Line rows and palettes:

  | row | content | palette | appears |
  |---|---|---|---|
  | 12 | YOU GOT | 1 | first |
  | 15 | weapon name | 2 | second, before the flash |
  | 18 / 20 | AND / Rush item | 3 | last, after the flash |

- Names are roughly centred on column 11-12. The longest is **MAGNET MISSILE (14)**. One name line only (no
  wrapping).
- **Font** (BG page $7C, ROM 0x5F010; verified by rendering the CHR):

  | tile | glyph |
  |---|---|
  | $00-$09 | 0-9 |
  | $0A-$23 | A-Z |
  | $24 | blank colour 0 (the fill) |
  | $25 | space, solid colour 3 (= black here) |
  | $26 | . |
  | $27 | , |
  | $28 | ' |
  | $29 | ! |
  | $2A | "r." (for "Dr.") |
  | $2B | : |
  | $3C | © |

  - Glyphs are colour 1 with a colour 0 shadow on colour 3.
  - **No `-`, `&`, `?`, `/`, lowercase.**
- **Space for a name:**
  - Row 15 is y 120-127. There Mega Man's leftmost sprite is x $B2 (178, column 22). Column 0 is free.
  - So **22 letters fit (columns 0-21)**. With a 1-column margin, **20 (columns 1-20)**.
  - Row 12's leftmost sprite is x $AC (column 21), so YOU GOT stays at column 8.
  - Rows 18 and 20 are under Mega Man's feet (x $C1+, column 24), so they also fit about 22.

---------------------------------------------------------------------------------------------------------
## 6. Rush, Proto Man, Doc Robot

- **Rush Jet / Rush Marine** have no screen of their own. They are the extra "AND / RUSH JET" (Needle) and
  "AND / RUSH MARINE" (Shadow) lines, appearing last (verified).
- **Rush Coil** is owned from the start: no screen (Inferred).
- **Proto Man** (Break Man) encounters are in-stage cutscenes. There is no get screen (Inferred).
- **Doc Robots and Wily bosses**: no screen (section 1). Out of scope.

---------------------------------------------------------------------------------------------------------
## 7. Showing another game's weapon on MM3's screen

Model: a C scene like `src/mm6_scene3.c`, reading the player's MM3 ROM. It already has the needed pieces:
- `m3_reset_anim` / `m3_update_sprites`, with entity anims from bank $1A / $1B;
- `m3_metatile_ptr` + `m3_fill_nt` (or simply the stripe rows from section 3);
- fades;
- the PPU-table writer;
- MM3 music through `mm6_music_mm3_scene` ($35).

Sequence: port $9410-$9580 1:1, except:
1. **Name**: write the foreign name in MM3's font at row 15, centred on about column 11.5:
   `col = max(1, 12 - len/2)`, max 20-22 letters.
   - The remix only has 8-letter menu names (`k_wpn[].name`, e.g. "M.BLADE"), so a **full-name table** is needed.
     MM3's own entries can come from 03:#6-#13.
   - Every MM1-MM6 / MM9 weapon name is at most 15 letters, e.g. QUICK BOOMERANG, BLIZZARD ATTACK, SILVER
     TOMAHAWK, JEWEL SATELLITE. They fit on one line.
   - Missing glyphs: MM2's "ITEM-1" needs `-` → write "ITEM 1". `&` / `?` are not in the font.
2. **Second item**: rows 18 / 20 (palette 3, shown after the flash) can carry an "AND / <item>" pair. Possible uses:
   MM6 adapters, MM4's Wire / Balloon, MM5's Beat. Or leave them blank: palette 3's fade then shows nothing.
3. **Colours**: from `k_wpn[k].pal` (`0F L D`; MM5 from its ROM via `pal_off`):
   - SP0 = `30 L D`;
   - SP2 = `darker(D) L D`, with darker(D) = D-$10 if D >= $10, else $0F (MM3 itself uses $0C for $01 and $00 for
     $00);
   - write them in the flash's even frames.
   - For MM3's 8 weapons use 18:$9BB7 as is: it differs for Top Spin.
   - `apply_get_palette` in `mm6_weapons.c` already has a similar "darker" rule.
4. **Not used**:
   - `stage_id` look-ups: the name / colour tables are indexed by stage 0-7, so a foreign weapon needs the remix's
     data instead.
   - The `$9410` ammo refill and `reset_stage_state`: the remix grants the weapon itself.
   - `stage_loading_entry`: return to the remix's flow instead, e.g. its post-stage screen.
5. **Will not work as is / open**:
   - **Proto Man mode**: MM3 has no big Proto Man. The pose is Mega Man's, so a Proto Man player would get a
     recoloured Mega Man, or the remix must skip MM3 for him.
   - Foreign weapons whose colours are Mega Man's blue (e.g. MM1's M.BEAM `2C 11`) give a flash with no visible
     change. Harmless.
   - The full screen takes about 9.6 s and cannot be skipped. Keep or shorten?
   - Music $35's length and loop were not checked by ear (`$D9` = $35 and non-silent audio only).
