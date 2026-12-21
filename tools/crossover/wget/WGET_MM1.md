# Mega Man 1: what it shows after a Robot Master, and an "MM1-style weapon-get screen" (research for the NES Remix)

Research only (2026-12-20). For the feature "each weapon won is shown on a random game's weapon-get screen, any
weapon on any game's screen".

Sources:
- Disassemblies `/home/david/code/mega-mega-man/mm1-lsmmega` (`home/boss_death.asm`, `home/items.asm`,
  `home/stage_clear.asm`, `home/clear_points*.asm`, `engine/stage_select.asm`, `constants/track.asm`) and
  `/home/david/code/mega-mega-man/mm1-plasticsmoke`. The fixed-bank addresses come from a ca65 listing of
  plasticsmoke's `src/fixed_bank.asm`; they agree with its `ENGINE.md` (`stage_clear_tally` $C05A,
  `boss_defeated` $CA2D).
- The user's ROM `Mega Man (USA).nes`.
- Headless runs of the native recomp `/home/david/code/mega-mega-man/MegaMan1NESRecomp/build/MegaManRecomp`:
  per-frame screenshots, `--frame-log` (RAM every frame), `--mem-out` (RAM, CIRAM, CHR RAM, palette, OAM) and
  `--wav-out`.

**Verified** means it was seen in a recomp run or a ROM dump. **Inferred** means it was read from the disassembly
only.

MM1 is UNROM: 16 KB PRG banks 0-6 at $8000, fixed bank 7 at $C000, CHR RAM.
ROM offset = `0x10 + bank*0x4000 + (addr & 0x3FFF)`.

Scratch files are in `/home/david/mm9-select-test/wget/mm1/`:
- the route `r6.txt` (copy: `route_gutsman_clear.txt`) and `run.sh`;
- `keyframes.png` (boss death to the stage select) and `showkeys.png` (the boss intro);
- the dumps `tally.mem`, `tally2.mem`, `show.mem`, and `*.chr` renders.

---------------------------------------------------------------------------------------------------------
## 0. Answer in one paragraph

**MM1 has no weapon-get screen. The belief is half right.**
- **Right:** there is no separate screen, the weapon is granted silently, and a score tally runs before the
  stage select.
- **Wrong:**
  - There is **no absorb flash and no colour change**.
  - There is **no teleport out**.
  - The jingle is **$04** (`track_boss_defeated`), not $00. **$00** is `track_wily_defeated`, played only after
    the Wily Machine (game mode $0A).

**What happens:**
1. The boss bursts into the 8-orb explosion.
2. A **boss orb** (item $44) drops from the top centre of the room and waits on the floor.
3. Mega Man touches it. Everything else is hidden, and **Mega Man freezes in whatever pose he was in**.
4. The victory jingle $04 plays over the frozen boss room.
5. **CLEAR POINTS** and then **BONUS** are counted up in sprite text over the room.
6. The screen goes black and **cuts to the stage select**.

The weapon bit is ORed into `weapons_owned` ($5D) **at the very end**, when the screen goes off (7:$C127). No
text names the weapon anywhere.

The only MM1 screen shaped like a weapon-get screen is the **boss intro**: a blue field, a dark band, the boss
dropping in, its name typed letter by letter, and a rolling number. That is the model to use (section 5).

---------------------------------------------------------------------------------------------------------
## 1. Boss death to the stage select, step by step (Verified: Guts Man, `r6.txt`)

Route: START, RIGHT + START at the select (Guts Man), then:
- HP 1 and RIGHT, to die on purpose;
- `aobject_screen` $0460 = $0F during the explosion, so Mega Man respawns at **checkpoint 2** (room $0F);
- walk right with HP and invincibility held;
- `aboss_hp` $06C1 = 1 at frame 2700, then buster shots;
- RIGHT at 3000-3060, to walk onto the orb.

Frame numbers are recomp frames.

| frame | Δ from touch | what | code | sound |
|---|---|---|---|---|
| 2782 | | boss HP hits 0. `boss_defeated` 7:**$CA2D** (ROM 0x1CA3D) holds 32 frames with the animation running | `animate_wait_frames` $20 | boss music still on |
| 2826 | | `spawn_death_orbs` 7:$C789: the 8-orb burst (animation $5F) at the boss. Then the orb, **item $44, slot $1F**: x **$80**, y **$28**, flags $13, velocity row $C4 (it floats down). Boss hidden (y $F8) | 7:$CA47-$CA78 | **$FF** (music off), **$12** (explosion) |
| ~2870 | | the explosion sound ends: **silence** from here (WAV RMS 0) | | |
| 2886 | | the orb lands (y $B8 on this floor). It cycles its colours (red / white frames). It **waits forever**: it is a normal pickup | | |
| **3041** | 0 | Mega Man touches it: `pickup_boss_orb` 7:**$C88B** → `stage_clear_tally` 7:**$C05A** (ROM 0x1C06A). Other entities hidden (`hide_all_entities` $C620). Mega Man is frozen (`INC ent_timer`) in his current frame (here the falling frame) | | **$1A** (pickup), **$FE**, **$04** victory jingle |
| 3041-3049 | 0-8 | `chr_upload` streams the tally font, 32 bytes per frame (8 frames) | | |
| 3049-3431 | 8-390 | **static picture**: the boss room, Mega Man frozen, the HUD bars. Waits $80 + $FF. **No flash, no palette change, no Mega Man colour change** (one picture hash from 3049 to 3431) | | jingle **$04** ≈ 3041-3408 (**≈367 frames, 6.1 s**), then silence |
| 3432-3531 | 391-490 | **CLEAR POINTS** count-up, 1 tick per frame. `clear_points` $3D ticks (here $64 = 100). Each tick adds 1000 to the score | `tally_count_loop` | **$21** every 4th frame (`frame & 3 == 0`) |
| 3532-3595 | | hold $40 frames | | silence |
| 3596-3597 | 555 | **BONUS** rows appear. The count-up runs `bonus_pearls` $AE ticks (here 1), 1000 each | `tally_bonus_loop` | $21 only on frames where `frame & 3 == 0` (none here) |
| 3597-3979 | | hold $FF + $80 frames: the final tally picture | | silence |
| 3980 | 939 | `screen_off`. The weapon bit is ORed into `$5D` (table 7:**$C148**, ROM 0x1C158: `20 10 02 40 04 08` for Cut, Ice, Bomb, Fire, Elec, Guts). Then `bank5_stage_entry` | `tally_exit` 7:$C10C | |
| 3985 | 944 | **stage select**, drawn at once (no fade). The beaten boss's portrait is unchanged | | **$01** stage select |

**Totals:**
- Boss death to orb: 44 frames.
- Orb touch to stage select: **≈944 frames (15.7 s)**. ≈390 of them are the jingle over the frozen room, ≈165
  the counting, ≈450 the silent holds.

**Other bosses (Inferred, `boss_defeated` / `stage_clear_tally`):**
- **Wily 1 boss (Yellow Devil, stage 6):** no orb. After the burst: a palette patch ($CB00 → $03D5), a hold of
  $FF frames, then the tally.
- **Wily Machine (mode $0A):** the jingle is **$00** `track_wily_defeated`, and Mega Man is hidden too.
- **Teleporter rematches in Wily 4:** 10 × 1000 points and a warp item ($43). No tally.
- **Wily stages:** no weapon. The tally exits to the next Wily stage.

### Sound ids
MM1's native ids, as the remix queues them through `m1_snd` / `mm6_music_mm1_scene`. Every id in the table was
seen in `$0580` in the frame log (Verified). The names come from lsmmega `constants/track.asm`.

| id | name | use here |
|---|---|---|
| $04 | `track_boss_defeated` | Robot Master victory jingle: one-shot, ≈367 frames |
| $00 | `track_wily_defeated` | the Wily Machine's version (Inferred use) |
| $12 | `track_explosion` | the boss burst |
| $1A | `track_pickup_ball` | orb touched |
| $21 | `track_points` | tally tick, every 4th frame |
| $02 | `track_boss_show` | the boss intro music (section 4) |
| $1C | `track_press_start` | START on the stage select |
| $FE / $FF | `mute_sfx` / `mute_music` (lsmmega) | stop codes |

The labels for $FE / $FF disagree:
- plasticsmoke's comments call $FF "stop SFX" and $FE "stop music".
- lsmmega's enum ($FC multispeed, $FD fade, $FE sfx, $FF music) fits what was heard: the boss music stops at
  the $FF.

---------------------------------------------------------------------------------------------------------
## 2. The tally picture (Verified: `tally2.mem`, frame 3700)

**Backdrop:** the boss room exactly as it was. It is the stage's own BG, palette and scroll; nothing is redrawn.
Guts Man's palette: `0F 26 17 07 | 0F 30 10 02 | 0F 26 17 02 | 0F 37 27 17 || 00 2C 11 0F | 00 20 38 0F |
00 27 15 0F | 00 37 27 17`. The HUD bars stay. The score (sprites $F0-$F9 at y $10) counts up.

**Text: sprites only, palette 1** (`20 38 0F`: white letters, black shadow). Spawned as entities by
`spawn_tally_objects` 7:$C504 (lsmmega `clear_points_object_*`: anims $87-$8A). The digits are drawn by
`draw_tally_counter` $C559 and `draw_tally_rows` $C570.

| line | OAM y | x | tiles |
|---|---|---|---|
| CLEAR | $38 | $60-$80 | B0 B2 B4 B6 B8 (+ BF blank) |
| POINTS | $40 | $70-$98 | B1 B3 B5 B7 B9 BB |
| clear points (6 digits) | $50 | $68-$90 | F0-F9 (e.g. `100000`) |
| ● 1000×nn | $60 | $60 (ball, tile **$D3**, palette 3), then $68-$98 | BD ('1') F0 F0 F0 BE ('×') + 2 digits |
| BONUS | $68 | $70-$90 | BA B3 B7 BC BB |
| bonus total (6 digits) | $78 | $68-$90 | F0-F9 |

**The sprite "font"** is not a font: 16 tiles streamed by `chr_upload` (A = $B7, X = $0B, Y = 8, `$5C` = bank 0)
from **bank 0 $B700 (ROM 0x3710)** to CHR $0B00 (sprite tiles **$B0-$BF**). Verified, both in the ROM and in the
CHR RAM dump:

| $B0 | $B1 | $B2 | $B3 | $B4 | $B5 | $B6 | $B7 | $B8 | $B9 | $BA | $BB | $BC | $BD | $BE | $BF |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| C | P | L | O | E | I | A | N | R | T | B | S | U | 1 | × | blank |

**Only the 13 letters A B C E I L N O P R S T U.** No G, W, M, D, K, F, H... **"WEAPON GET" cannot be written
with it.** Digits are the HUD's sprite digits $F0-$F9.

**Mega Man's colours:** sprite palette 0 stays `2C 11` (buster). MM1 changes it only on weapon select. The
per-weapon table is at **7:$D485 (ROM 0x1D495)**, pairs (colour 1, colour 2), Verified:

| buster | Cut | Ice | Bomb | Fire | Elec | Guts | Magnet |
|---|---|---|---|---|---|---|---|
| 2C 11 | 30 00 | 30 12 | 30 19 | 28 16 | 38 00 | 30 17 | 2C 11 |

---------------------------------------------------------------------------------------------------------
## 3. Fonts: does MM1 have A-Z, digits and '.'? Yes, in BG CHR

One 128-tile page holds everything: **bank 0 $B800 (ROM 0x3810)**, lsmmega `gfx/font/font_1.chr`. Verified, ROM
render and CHR RAM dumps:

| index in page | content |
|---|---|
| $00 | blank (colour 0) |
| **$01-$1A** | **A-Z** (all 26) |
| $1B | "r." (Dr.) |
| **$1C** | **'.'** |
| $1D | ',' |
| $1E | ''' |
| $1F | '!' |
| $20 | solid colour 3 (the "space" of the stage select / boss intro) |
| $2A-$2D | "1987" |
| $48 | © |
| **$50-$59** | **digits 0-9** |
| rest | title logo / stage-select fragments |

Letters are colour 1, with colour 3 as the ground. Where MM1 loads that page:
- **Title / game over:** to BG $1800, tiles $80-$FF. So A = $81, '.' = $9C, digits $D0-$D9 (TITLE_MM1.md
  section 4).
- **Stage select / boss intro:** to **both** BG halves ($1000 and $1800, CHR dump `show.chr`). So A = $01 or $81,
  and digits $50 or $D0. lsmmega's `lowerbits` charmap uses $01-$1A. PPUCTRL $11: BG $1000, nametable $2400.
- **In a stage:** not loaded. The stage BG CHR has no letters. The only in-stage text is the sprite tally font
  above, READY, and the HUD digits.

There is no lower case, '-', ':' or '/' in the BG font. Every weapon name of MM1-MM6 / MM9 in capitals fits it.
The longest needs 15 columns ("JEWEL SATELLITE", "BLACK HOLE BOMB").

---------------------------------------------------------------------------------------------------------
## 4. The boss intro: the screen to model (Verified: `r7.txt`, `show.mem` frame 830)

Code: bank 6, reimplemented already in the remix's `src/mm6_scene1.c` `script()` case 0, for the Wily intro.
The addresses here are from its comments:
- `select_start_pressed` $B634
- boss_intro_loop / landing / pose
- `letter_fade_rows` $B814
- `name_letter_sprite` $B856
- `select_exit` $B7EA

Data: `A_DROP` $BEE6, `A_DROP_POS` $BECB, `A_ROWS` $BF5B, `A_FLASH_Q1` / `Q2` $BDCB / $BE0B, `A_SEL_PAL` $BDAB.

Timeline after START on the select (frame 421):

| frames | phase |
|---|---|
| 421 | sounds **$1C** + **$02** (`track_boss_show`). The screen scrolls to nametable $2400: a **blue field** (tile $20 = colour 3 = $11) with a **dark band** (palette 1, colour 3 = $0C). Attributes $27D0-$27E7 = `50×8, 55×8, 05×8` → band rows **10-17** |
| 421-~490 | **palette flash**: `palette_timer` $48, white ↔ blue/band. The boss sprite drops from the top (per-stage velocity and position), 64 frames |
| ~490-~600 | lands (3 frames), then the pose program, $78 = 120 frames |
| 608-698 | **name typed** into the band, **one BG letter every 5 frames**: row **12**, column **17** "GUTSMAN" (7), then row **14**, column 17 "CLEAR POINTS" (12). Tiles $01-$1A (palette 1: `30 30 0C`, white on the dark band). No typing sound |
| 703-757 | **points roll**: sprite digits at y $80, x from $B0 leftward, rolling for `(frame & 15) + $28` frames, with **$21** every 4th frame. They settle on 50000-100000 (`clear_points` = (n+5)·10 ticks) |
| 757-829 | hold $48 = 72 frames |
| 829 | **$FE $FF**, black. 841: the stage, its music |

**Final palette** (Guts Man): `0F 3C 21 11 | 0F 30 30 0C | 0F 28 0F 0F | 0F 28 15 27 || 00 20 21 0F | 00 20 38 0F |
00 20 15 0F | 00 27 15 0F`.

**Mega Man's own sprite tiles** ($00-$3F, the same as in a stage) **are loaded on this screen**. Verified:
`show.chr` rows 0-3 equal the in-stage set. So a Mega Man sprite can be drawn on it with MM1's own frame data,
no extra CHR.

---------------------------------------------------------------------------------------------------------
## 5. Proposal: an "MM1-style weapon-get screen" (MM1 has none)

Two candidates. **A is recommended.**

### A. The boss intro screen with Mega Man and the weapon name (recommended)
It reads as MM1 and needs no new art. Most of the code exists in `mm6_scene1.c`.

**Setup:**
- **CHR:** as `select_screen()`:
  - `load_chr_list(4, 0x8D20)` plus `load_common_chr` (fixed $D81E / $D832);
  - or only the font page: bank 0 $B800 to BG $1000, plus Mega Man's sprite tiles from the title list's first
    record (bank 0 $9000 → $0000).
- **Nametable:** $20 fill; band attributes `50/55/05` at $x3D0 (rows 10-17).
- **Palette:** `A_SEL_PAL` 6:$BDAB (32 bytes). Field $11, band $0C, letters $30.

**Sequence:**
1. **Flash:** the select's flash queues 6:$BDCB / $BE0B with `palette_timer` $48. Optional: it belongs to "boss
   chosen".
2. **Music:** **$02** `track_boss_show` (the intro tune), or **$04** `track_boss_defeated` (the victory jingle,
   ≈6 s, the "got it" sound). **Recommend $04**: it is MM1's own "boss beaten" music and plays once. Stop with
   $FE / $FF at the end, as `select_exit`.
3. **Mega Man:** drops in where the boss lands. Use the boss slot's drop and landing (`A_DROP` / `A_DROP_POS` of
   any stage, e.g. Guts Man's), with MM1's player frames: jump/fall to land, standing after. Then, if wanted, set
   sprite palette 0 to the weapon's colours.
   - Colours: MM1's table 7:$D485 for MM1 weapons. For other games, the remix's own per-weapon colours (MM1 has
     no absorb flash to copy).
   - The colour switch can happen when the name finishes typing, as the "got it" moment.
4. **Text:** typed one BG letter every 5 frames, MM1's rhythm, in the band.
   - Line 1, row 12: the **weapon name**, ≤ 15 letters, columns 17-31.
   - Line 2, row 14: a short second line in MM1's manner. Suggestions:
     - **"WEAPON GET"**: all letters present in the BG font;
     - or the source game ("MEGA MAN 4");
     - or keep MM1's **"CLEAR POINTS"** with the rolling number for authenticity.
   - For names over 15 letters, start at column 15 or 16 (Mega Man lands near x $60, i.e. columns 7-9, so
     there is room).
5. **Hold** $48 frames, black, back to MM6.

**ROM assets used** (all MM1, nothing new):
- font page 0:$B800;
- sprite CHR (title list 4:$8D20 / common CHR);
- the select palette 6:$BDAB and flash 6:$BDCB / $BE0B;
- drop tables 6:$BEE6 / $BECB;
- the band attributes (`select_screen`);
- Mega Man's frames (bank 5 / 6 entity data via `m1_draw_entity`);
- weapon colours 7:$D485;
- sounds $04 (or $02), $21, $FE / $FF.

### B. The authentic one: freeze, jingle, tally (not recommended as a "screen")
This is what MM1 really does:
- Mega Man frozen over a backdrop, jingle $04, then CLEAR POINTS in the sprite font with $21 ticks, then black.
- In the remix the backdrop would be MM6's boss room, and MM6's own weapon-get screen is a separate screen.
  So this copies a non-screen.
- The sprite font cannot spell weapon names (13 letters only; section 2).

Use it only if the coordinator wants "MM1 shows no weapon get": e.g. skip the screen when MM1 is picked and
play $04 over a frozen frame.

### Remix notes
- Hosting can follow `mm6_post.c` and `mm6_title13.c`: draw with rendering off via `cyc_mod_chr_poke` /
  `cyc_mod_ciram_upload`, present over MM6's shadows. Or run it as a Q1 scene in `mm6_scene1.c`: its `m1_nmi`,
  `palette_tick` and `name_letter_sprite` already exist.
- MM6's grant and demo (3B:BD1B, `on_weapon_get` / `on_get_demo`) are separate from the look. MM1 has no demo
  (Mega Man firing the weapon) to copy. If the remix wants the demo, it is MM6's.

---------------------------------------------------------------------------------------------------------
## 6. Open questions
- Music: **$04** (victory jingle) or **$02** (boss-intro theme)? Recommend $04.
- Line 2 text: "WEAPON GET", the source game, or MM1's "CLEAR POINTS" with the rolling number (the remix has no
  score, so the number would be decoration).
- The white/blue palette flash at the start: keep it (MM1's "boss picked" cue) or not.
- Mega Man's colour change to the new weapon: MM1 has none at a weapon get. Doing it is the remix's invention
  (the other games do it).
