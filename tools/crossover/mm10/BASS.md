# Bass in Mega Man 10 (WiiWare)

Read from `mm10-game.dol` and `obj_dat.bin` / `obj_fnt.bin`. Static reading only: **nothing was checked against the running game.**
[R] = read in code or data at the address given. [I] = inferred. Lines without a mark in a section headed [R] are read.
Units: speeds in 1/256 px per frame; y down; x, y = the feet (floor line). Pictures face LEFT as stored; object +$A bit $10 = facing right.

## 0. Which character is Bass [R]
Player +$9: **0 Mega Man, 1 Mega Man without helmet, 2 Proto Man, 3 Bass.** `$800740A0(player, n)` returns 1 when +$9 == n.
The save's character ($80535A5D, $80535B46) uses the same numbers. So:
- The code at $80079EC0 (kind 2, effect $10) is **Proto Man's** charge shot, not Bass's. Every "kind 2" test is Proto Man.
- **The `*_x.bin` menu files are the Xbox 360 version's** (GAMERTAG, ACHIEVEMENTS), not Bass's; `_p` / `_w` = PS3 / Wii [I]. No menu file of his own was found.

## 1. Movement [R]
State = player +$11: 0 stand, 1 walk, 2 air, 3 ladder, 6 hurt, 7 death, 9 / 10 teleport in / out, **15 dash, 16 Treble flight**.
Decision functions $802EDD84, handlers $802EDDC8. All four characters share them; the differences are kind tests.

| | Value | Where |
|---|---|---|
| Walk | $160 (1.375 px); from standing the first 7 frames are the step ($100) | $800665C4 |
| Jump | vy -$500, gravity $40 a frame, fall limit $700; about 50 px high [I] | $80072E78, $80072540 |
| Jump button let go while rising | vy = 0 | $80066DB0 |
| In the air | $160 by the pad, stops at once without it | $80072CC4, $800727A8 |
| Water | gravity x 0.35 (35 %) | $80072588 |
| Ladder | $160 (top picture $100), stands still while shooting | $8006752C |

Walk, jump, ladder: the same as Mega Man's. **No double jump** (air decisions $800657C4: ladder, button let go, Treble only).

**Dash** (state 15, test $80072220, handler $8006A524, decisions $800660B0)
- **DOWN held + jump pressed**, from standing or walking only (same input as Proto Man's slide). No double tap, no button of its own.
- **$280 (2.5 px) for 25 frames** (62 px). Dust at the start ($80037798). Direction = facing.
- Ends early at a wall or when the other direction is pressed; no floor = falls; **jump = jumps out of it, and the whole jump keeps $280** ($80072CE0).
- Falling off an edge also enters state 2 from 15, so it keeps $280 too [I].
- **He is not lower**: standing box, and the wall test uses the standing box. **He cannot pass slide gaps.** No shooting during it ($80064E68).

**Boxes** (list by pose: terrain $802EE888[3], hurt $802EE7C8[3])

| Pose | Terrain, centre y / half w, half h | Hurt box, centre y / w x h |
|---|---|---|
| all but these, and the dash | -10 / 6, 10 | -10 / 12 x 20 |
| ladder top (slot 6) | -7 / 6, 7 | -7 / 12 x 14 |

(Mega Man's slide: -7 / 12, 7 and -7 / 24 x 14.)

**Damage**: Bass takes the normal amount. Doubling (hit flag $10, set at $80075450-$80075480) is for kinds 1 and 2 only.
Invincible 90 frames ($5A), 106 for hits with flag 4 ($800589B4). Knockback $80 (0.5 px) a frame backwards ($800687D4) while motion 8 runs (30 frames [I]).

## 2. Bass Buster [R]
Class 4 object $0A: record $802F50C8, made $800B0E78, runs $800B0F40 / $800B1040. Fired by $8006AF10.

- **Direction** ($8006AF74): UP + left/right = diagonal up; UP alone = straight up; DOWN (with or without left/right) = diagonal down; else ahead. Never straight down.
- **Held fire = a shot every 5 frames** ($8006B1FC); a fresh press fires at once. **4 on screen** (weight 3 of 12, $806790A8). Shooting picture stays 16 frames after the last shot.
- Speed 5 px: ahead (±$500, 0), up (0, -$500), diagonal ±$389 on both axes ($800B1200).
- **Cannot walk while fire is held** with the buster ($800721B4), nor climb ($80073264). He can turn, and moves freely in the air. With other weapons he walks and shoots as Mega Man does.
- Attack box 4 x 4 (data $802F50E0), power 1, weapon id **$0E**. **Stops at terrain** ($8005D160). Off screen by 4 px = gone. Deflected: effect $3E, flies off backwards at (∓$500, -$3C0).
- No charge shot. Sound $00, Mega Man's own.
- **Damage**: ordinary enemies lose 2 x the power, except from id $0E ($80058350): **half of Mega Man's (1 against 2)**.
  Bosses: `$802EAEA0` column 13 is 1 in every row 1-14, the same as Mega Man's plain shot. Boss stays invulnerable 20 frames ($14; $24 for flag-4 hits).

Muzzle, px ahead / y from the feet ($802F5190); columns are his state:

| | stand | walk | air | ladder | Treble |
|---|---|---|---|---|---|
| ahead | 21, -11 | 21, -11 | 21, -11 | 21, -11 | 21, -11 |
| up | 4, -26 | 4, -26 | 5, -26 | 7, -26 | 7, -26 |
| diagonal up | 17, -21 | 17, -21 | 14, -20 | 14, -20 | 21, -11 |
| diagonal down | 17, -1 | 17, -1 | 14, -2 | 14, -1 | 21, -11 |

The object is first drawn at this point (its speed is taken off beforehand).

## 3. Robot Master weapons [R]
The same eight, same slots (+$110: 1 Triple Blade, 2 Water Shield, 3 Chill Spike, 4 Commando Bomb, 5 Thunder Wool, 6 Rebound Striker, 7 Wheel Cutter, 8 Solar Blaze).
The fire table $802EE570 has one function per weapon for all characters, and no kind-3 test was found in them: **they fire as Mega Man's do** (no seven-way aim, walking allowed).
Poses: buster pictures $0A-$0D; only Rebound Striker ($806790D0) uses the open-hand ones, slots $14-$17.

## 4. Treble Boost = weapon 9 [R]
**He has it from the start**: new game weapon bits $201 (buster + 9), $80076050. Mega Man has $201 (9 = Rush Coil); Proto Man $601.
Bass never gets weapon 10 (Rush Jet): masked out at $80076048, and the award after four bosses is for kinds 0 and 1 only ($800573D4).

Object class 4 $0B, record $802F51A0; touch $800B2810.
1. **Call**: weapon 9, fire pressed, energy >= 8, Treble not out ($8006C6FC). A beam falls from the screen's top 24 px ahead: vy $200, +$80 a frame, limit $600.
2. **Lands**: set 0 motion 7, then set $10D motion 1. **Waits 300 frames** ($12C), then leaves. Touching him joins.
3. **Join** (state 16): effect **$19**, motion $31 (12 frames), then motion $2F.
4. **Flight** ($800732E8): each axis speeds up $40 a frame to **$180 (1.5 px)**, slows $10 a frame without the pad. Up beats down. Idle bob ±2 px, 32-frame cycle. Walls stop him; he cannot leave by the top.
5. **Energy**: 8 a frame ($800B2198), nothing extra for shots. Full = $1C00 = 28 units ($80075FC4), so **896 frames (14.9 s)**; one unit = 32 frames.
6. **Shots**: each fire press sends three, diagonal up, ahead, diagonal down, all from (21, -11); 5 px a frame; next volley when all three are gone.
   Data $802F5110: power 1, **weapon id 1** (so 2 to ordinary enemies). **They pass through terrain.** Sound $00.
7. **Ends** at 0 energy, weapon change or death: he falls (state 2). Treble leaves: set 0 motion 8, then up at -$200, -$80 a frame, limit -$600.
8. A hit in flight: damage and effect $1B, **no knockback**.

## 5. Shop [R]
Shop keeper **Reggae** (set $86), song 235 `SEQ_R10_41_SHOP_FORTE`. By character: $802EACAC; text `m_shop_en.bin`.
Bass's 7 items: lists $80678FC8 (which), $80678FB8 (screws); Mega Man's 10: $802EAC64, $802EAC44.

| Item | Bass | Mega Man |
|---|---|---|
| 1 UP | 30 | 20 |
| Energy Tank | 40 | 30 |
| Weapon Tank | 40 | 30 |
| Mystery Tank | - | 50 |
| Guard Power Up | - | 50 |
| **Treble Item** (Mega Man: Eddie Call) | 20 | 10 |
| **Treble Rescue** (Mega Man: Beat Call) | 30 | 20 |
| Shock Guard | 30 | 20 |
| Energy Balancer | 150 | 100 |
| Book of Hairstyles / Helmet | - | 20 |

Both Treble items use set $10F with palette $142. While rescued Bass shows motion $2F / $32 (slots $2C / $2F).

## 6. Pictures: set $143 (`bass_motions.png`, all frames in `set143_frames.png`)
The set's file has **no palette**: its tiles start at byte 12, not 20, so `sets.py` / `frames.py` draw it shifted. Same for $140-$142, $100-$109, $10C, $10D, $110-$112.
Origin (red cross) = x, y = the feet. Pose slot -> motion table $802EE138. Steps are frame:ticks.

| Motion | Pose | Steps |
|---|---|---|
| $00 | stand, blink | 0:100 1:8 loop |
| $01 | step | 2:1 |
| $02 | run | 3:7 4:7 5:7 4:7 loop |
| $03 | jump / fall | 6 |
| $05 / $06 | ladder climb / top | 21:8 22:8 loop / 24 |
| **$07** | **dash** | 25 |
| $08 | hurt | (18:3 19:3) x 5 |
| $0A / $0B / $0C / $0D | shoot ahead: stand / run / air / ladder | 7 / 8:7 9:7 10:7 9:7 loop / 11 / 23 |
| $25 / $26 / $27 | stand: up / diagonal up / diagonal down | 39 / 40 / 41 |
| $28 / $29 / $2A | air: the same | 42 / 43 / 44 |
| $2B / $2C / $2D | ladder: the same | 45 / 46 / 47 |
| $15 / $16 / $17 / $18 | open hand: stand / run / air / ladder | 12 / 15:7 16:7 17:7 16:7 loop / 13 / 14 |
| $2E | end of teleport in, then 16 frames' wait | 49:3 48:3 49:5 48:1 |
| $31 | joining Treble | 54:4 55:3 57:4 56:1 |
| $2F / $30 | flight / flight shooting | 51:3 50:3 loop / 53:3 52:3 loop |
| $32 | rescue flicker | 59 |
| $19 | carried (slot $18) | 18 |

Also there: $09 (frame 20, a crouch), $04, $14, $1A (white flash 28:4 27:5). Frames 29-38 are filled blocks and 58 is a copy of standing: unused fillers [I].
Teleport in ($80037F14): beam set 0 motion 6 (vy $200, +$80, limit $600), motion 7 and effect $1D on landing, then motion $2E. Out: effect $1E, then no picture of his own.

**Colours** (`bass_colours.png`): 8-entry rows at $802EE950 + 16 x row, RGB5A1. Pixels use entries 1-3 and 5-7 only.
**Weapons change only entries 2 (hair, trim) and 3 (body)**; 1 and 5 black, 6 white, 7 skin. Row: buster **$14** (orange $FCCE, grey $739C), Treble Boost **$15** (purple $783C, grey $739C), weapons 1-8 = rows **3-10**, Mega Man's own rows.

**Shot and Treble** (`treble_shot.png`): shot = set 0 motion $17 (frame 70, 8 x 8, white core, cream rim, black edge; the same in every weapon's colours).
Treble = set $10D (0 still, 1 waiting) and set 0 motions 6-8, in Bass's current row (purple). Scenes: set $90 (2 = howl).

**Menus and scenes** (`bass_menus_scenes.png`, `bass_portrait.png`)

| What | Set, motion |
|---|---|
| Weapon menu: small Bass / face / "TB" icon | $27: 2 / 6 / $1E |
| Stage select centre face | $37: $10, $11 |
| Shop face; TR, TI icons | $7F: $11; $15, $16 |
| Item menu TR, TI | $29: $E, $F |
| Name plate BASS / FORTE | $5A: 5 / 2 |
| Character select portrait | $57: 0 |
| Scene actor (kind 8 of $80310DC4) | $8B: 0 stand, 1 run, 2-3 collapses, 4 arrives, 5 dash, 6 stand with arm |

The weapon menu, shop and name sets were matched to their use by eye; only $27 motions 2 / 6 ($8008DAF0) are read [I for the rest].

## 7. Sounds
Own: effect **$19** (joining Treble) and song **235** (shop). Shared: $00 shot, $01 landing, $1A death, $1B hurt, $1D / $1E teleport, $3E deflected.
No other song of his own in the archive's names. `m_demo01_en.bin` holds his story lines.

## 8. Open
- Nothing measured in the running game: dash length, 5-frame rate and jump height most need a check.
- Firing weapon 9 while Treble is out but not joined seems to give a plain single shot; how many may fly is not decoded.
- What effect-dust, if any, differs for his dash; use of motions $04, $09, $14, $1A.
- Set $10E (purple, with a propeller): use not found.
- Exact end of the hurt state (the 30 frames are the motion's length).
- Water's effect on jump speed and walking (only gravity was read).

# In the remix (2026-12-22)

Bass plays the whole remix. He is chosen on PLAYER SELECT (`PLAYER_SELECT.md`; not there without MM10's files; until 2026-12-23 SELECT on the select page's centre). He is bought in
Mega Man's shop first (300 screws; user, 2026-12-22).
Own clears, shared weapons (every boss weapon too), items, tanks and screws: `mm6_char.c`, save version 25.

| What | Where |
|---|---|
| Buster, dash, Treble Boost (weapon 17), pictures, icons, pause menu pictures | `mm6_bass.c` |
| Treble Item / Treble Rescue and his shop (MM10: seven items, Reggae, song 235) | `mm6_shop.c` |
| Portrait on the weapon-get screens | `mm6_wget_bass.c` |
| His two story scenes and his ending | `mm6_scene10.c`, `mm6_ending10.c`, `mm6_wily10.c` |

All pictures are read from the player's MM10 files while the game runs; none is in the source.

## Different from MM10
- His shop sells the Mystery Tank too, for 50 screws as in Mega Man's; MM10 does not give it to him (issue 150). The icon is motion 1 of set $7F.
- Round the rope on Tornado Man's platforms (MM9): MM10 has no such picture of him; `mm6_turn.c` makes it from frames 0, 21 and 24, with the Treble Boost from 57 too.
- His shot is MM10's picture (`mm6_bass_shot_tile`) in place of MM6's tile $85; its box is still MM6's.
- He comes and goes in MM6's beam, in orange and grey (`beam_colors` in `mm6_proto.c`; Proto Man in red and grey), not MM10's motions 6-8.
- Items are in the colours of who plays (Bass orange and grey, Proto Man grey and red), and the 1-UP has his face, as in MM10: its item set (1) has no
  palette of its own and three 1-UPs, frames 11, 14 and 16. The picture alone: `mm6_proto_item_colors`, `mm6_bass_life_face`, drawn in `mm6_sprites.c`
  (`item`; `mm6_sprites_item` while he is not in the stage yet, and for a tank's letter). With a weapon they have its colours, as ever (the console
  row's, which are not always Bass's own for it). With two players they stay Mega Man's blue.
- The screws too (reported 2027-01-02), whoever plays: in both games' set 1 frames 11-13 they have colours 1-3, the player's row, and a head in
  6 and 7, white and skin. They were white and tan. Two of the console's rows would take two sprites a tile: it has the player's row alone, the
  head in his light colour, and the picture has the head right (`mm6_shop_screw`, `screw` in `mm6_sprites.c`). Life energy is never the player's.
- A jump out of the dash (hook 38:8343, `mm6_char.c`; Mega Man and Proto Man out of their slide too) keeps its speed. QA: `MM6_SLIDE_STOPS=1` is MM6's way.
- The dash keeps the slide's low box: the other games' stages have gaps only a slide passes. MM10's cannot pass them.
- Half damage: an ordinary enemy takes every second shot (hook 38:9067, where MM6 uses up a shot that hit). Bosses take full damage.
- A double jump (user, 2026-12-26; MM10 has none, Mega Man & Bass has): his shop sells it for 400 screws, for good, and it can be switched off there
  and in the pause menu. `double_jump` in `mm6_bass.c`: once in the air, out of a jump or a fall, A starts MM6's own jump again; letting go cuts it
  short; out of a dash it keeps the dash's speed. Ready again on the floor, a ladder, or when something holds him (the Wire). Not on Wave Man's jet ski,
  not while Treble carries him, and not while a spring throws him up faster than a jump. It counts as a jump in STATS. No sound or picture of its own.
- The scenes leave out the dash's dust.

## Weapon-get screens
MM2, MM3, MM4 and MM6: his character select portrait (set $57), cut to the screen's space. MM5 and MM9: his small sprites. After the flash the
orange and grey turn into the weapon's two colours. The demo's player picture moves with the look's own offset (`mm6_wget_demo_shift`; Proto Man too).

## Pause menu
NOR box and the face by the lives: set $27, frames 16 / 47 (Bass) and 15 / 46 (Proto Man), mirrored to face left as MM6's Mega Man does.
Shown while the label reads NOR; without MM10's files MM6's Mega Man stays.

## QA
`MM6_BASS=1` plays him, `MM6_BASS_DEBUG=1` traces; `MM6_SCENE10=treble|bass`; `MM6_WPN_EQUIP=17` starts with Treble Boost; `MM6_WGET_GAME=n` picks the screen.
