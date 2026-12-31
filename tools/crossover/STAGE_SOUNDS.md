# Sound effects: every stage and weapon plays its own game's

Rule: a **stage** (MM1-5, 9, 10) plays its own game's sounds for Mega Man, doors, bars, hits, enemies, bosses and
gimmicks. A **weapon** plays its own game's sounds in any stage. MM6's stages and weapons keep MM6's.
MM9 / MM10: `mm10/MM10_SOUND.md` (and `k_wii_se` in src/mm6_music.c).

## How (src/mm6_music.c)

- `mm6_music_fx(game, id)`: effect `id` of MM1-5's own driver. When the music already runs on that driver (`S`) the
  effect goes there and takes channels from the music by the game's own priorities; otherwise a second, effects-only
  driver instance (`X`, own APU voice, own savestate record `mm6.musicfx`) plays it, and the music mutes the channels
  it holds. Only one instance, so two games' effects cannot overlap on it (the later game wins).
- `mm6_music_stage_sound(mm6id)`: MM6's id mapped to the current stage's game (table `k_nes_se`). MM6's own requests
  (`$DC` / C8B2) go through it in `on_request`. Off in MM6's title, select and boss intro (`X.song`), weapon-get and
  post-stage screens.
- `mm6_music_game_sound(game, mm6id)`: the same for a named game (a boss's hits play his own game's).
- In enemy code: `SOUND(mm6id)` = by stage, `SFX(game, id)` = that game's effect. In weapon code: `WSOUND(game, id, mm6id)`
  (MM6's as the fallback), firing sounds in `wpn_fire_sound` (src/mm6_weapons.c).
- A tick sends the driver at most one track or effect, so several requests in a frame are played on successive frames.

## MM6's ids by stage

| MM6 | what | MM1 | MM2 | MM3 | MM4 | MM5 |
|---|---|---|---|---|---|---|
| $23 | buster | 14 | 24 | 15 | 21 | 1A |
| $24 | landing | 19 | 29 | 13 | 23 | 1B |
| $25 | hurt | 16 | 26 | 16 | 24 | 1C |
| $26 | death (MM1: boss 12, Mega Man 31) | 12 / 31 | 41 | 17 | 25 | 1D |
| $27 | deflect | 1D | 2D | 19 | 2B | 1E |
| $28 | charged shot, full / half | MM6 | MM6 | MM6 | 3D / 21 | 21 / 20 |
| $29 | charging | MM6 | MM6 | MM6 | 22, then 27 every 8 f | 22 |
| $2F | 1-up, tank | 32 | 42 | 14 | 1F | 24 |
| $30 | boss door | 24 | 34 | 1D | 2C | 25 |
| $31 | bar tick | 18 | 28 | 1C | 29 | 26 |
| $35 | hit | 1B | 2B | 18 | 26 | 2A |
| $36 | explosion | 12 | 2B | 32 | 28 | 2C |
| $37 | beam in | 20 | 30 | 34 | 33 | 2D |
| $3A | beam out | 20 | 3A | 34 | 41 | 35 |
| $3B | appearing block | 13 | 3C | 27 | - | 39 |
| $3C | into water | silent | 3B | 1F | 1E | 3A |

A killed enemy adds MM4 $27 / MM5 $2B (`take_hits`). MM1-3, 9 and 10 have no charge, so MM6's hum and shot stay there,
and `hum_frame` ends the hum when the charge does (it loops until another MM6 sound replaces it). MM6's weapons and the
Rush adaptors keep MM6's sounds everywhere.

## Doors stop their sound

MM1's shutter ($24) and MM2's ($34) loop for 186 frames; the games end them with `$FE` when the door stands still (MM1
7:$D0FC, MM2 0E after either loop of columns). `on_door_still` does it at the end of MM6's opening (3E:D47D) and closing
(3E:D4B5) (issue 21: the noise went on for three seconds after the door, into the fight), `elec_room` for the floor over
Elec Man's ladder. MM3-MM5's door sounds last 12 frames.

## A charge and a clink leave the music whole

A charging hum sounds as long as the button is held, on pulse 2. In the games the music loses that channel meanwhile; here
(user, 2026-12-26) it keeps it. So it does for a blocked shot's clink (user, 2026-12-27, issue 19), which in the games takes the
melody for a moment, again and again while one fires at a shield: MM1 ($1D) both pulses and the triangle, 4 frames; MM2 ($2D)
pulse 2 and the triangle, 4; MM3 ($19), MM4 ($2B), MM5 ($1E), MM6 ($27) the same two, 5; MM9 by its table. MM10 mutes nothing.
An explosion of a stage's own game keeps it whole too (issue 30, Bomb Man's stage, where a bomb goes off every second): MM1 $12,
MM3 $32, MM4 $28, MM5 $2C, and MM6's own $36 (`k_blast` in `spares_music`). MM2's ($2B: pulse 2 and noise, 20 frames; user,
2026-12-28) is its hit as well, one sound, so in MM2 every hit keeps the music whole too. Every other effect takes its channels as before.

MM1's death sounds (issue 129): Mega Man's $31 whatever killed him (`$8F` = 0, or $FF when he fell out of the picture), a boss's $12. A
boss bursts 2 frames after his last hit here, 32 in MM1 (F:$CA2D), and the hit ($1B, priority E) shut $12 (D) out: he died in
silence. `$FE` ends the hit's sound first. MM3 to MM5 were heard before; MM2's was not listened to.

- Music on another voice than the sound (MM6's hum in MM1-3, 9; the Rush adaptors' in MM4-5; Proto Man's MM9 charge): the
  music is not muted for it (`audible`, `mm6_music9_channels`).
- A clink on the music's driver is heard on all its channels, whatever another driver's effect holds (`clink_channels`, issue 111): a charged shot in
  MM1's, MM2's and MM3's stages is MM6's own sound, still going on triangle and noise when a closed shooter blocks it, and it took the clink's triangle.
- Music and sound on one driver (a stage's own clink; the hum in MM4, MM5 and MM6 stages): the driver goes on with the held
  channel's notes but does not write them out. `fill_frame` runs the music's tick once more from the same driver RAM without the
  effect, and plays what it writes to that channel on a third voice (record `mm6.musicfill`). Nothing of the game changes: `--hash-out` is the same.
- `spares_music` tells them by where the driver reads its effect ($D0/$D1; MM1, MM2 $F0/$F1), between that effect's entry in the
  driver's table and the next: a clink's ids above; hums MM6 $29, MM5 $22, MM4 $22 and, while one charges, $27.
- MM1's and MM2's driver keeps an effect's vibrato, sweep and high byte in the channel's own block ($10-$1E): the music's are
  carried in `s_fill` meanwhile (`music.fill` in states) and handed back after it (`fill_hand_back`), or a note's swell
  would start anew at each clink. The third voice starts silent: in a rest the driver writes nothing.
- Fixed with it: `$CF` was read backwards (bit 0 is pulse 1), so an MM6 effect in an MM1-3 or 9 stage muted the wrong
  channel of the music: the hum and MM6's shots the bass, an explosion both pulses.

## A refill's blip is asked for as often as its game asks

MM6 asks for the refill's and the bars' blip ($31) every 4 frames. MM1's ($18) is two tones over 8 frames, asked for
every 8th: started anew every 4 frames only its first tone was heard, at twice the speed, and it sounded like two effects at once
(issue 30). `tick_waits` drops every other one there, and for MM2's items, which ask every 8th too (`music.bar-tick` in states).
MM2's boss bars, MM3 and MM5 ask every 4 frames as MM6 does; MM4's bars every 8, its items about every 4: left alone.

## A machine's noise silences no shot

Guts Man's lifts hum without end (MM1 $23, priority E0, pulse 2 and noise; on from screen 1 $FC, off by `$FE` at screen 5 $60). MM1's
driver refuses every effect of a lower priority meanwhile: the buster (B0), a landing, a Met's shot, a pickup, an explosion are
silent there on the NES too (checked in an emulator: the request comes, the driver's pointer stays in $23's data). A hit (E0) and
Mega Man hurt (F0) get through and end the hum until the next trigger. Gyro Man's first lift is the same (MM5 $31, then $32,
priority 8; the shot has 7).

Here (issue 28) the refused ones play on the effects-only instance, over the hum, as another game's weapons always did:
`noise_refuses` in src/mm6_music.c, table `k_noise`. They take their channels from the hum and the music as long as they last. What
the driver would accept still goes to it and ends the hum. MM1 and MM2 have no other endless effect (read from the
ROMs); MM3-MM5's were not all looked through. The game does not change (`--hash-out` the same).

The pause menu stops the hum (issue 37): `noise_frame` in src/mm6_music.c sends the stop ($FE, Gyro Man's $F1) when the menu
opens and asks for the noise again when it closes. Gyro Man's was not listened to.

A shot that an enemy's shield turns away makes the shield's sound only: Bass's half-damage shots ask `mm6_enemies_shrugs` first
(issue 35; before, a guarding Joe or Met gave the hit sound for every other shot).

## Enemies and bosses (`SFX`)

- MM2: Heat Man 38, Air Man 3F, Flash Man 21, Metal Man 23; Fly Boy 39, Sniper Armor lands 21 / shots 25, Sniper Joe,
  Met, Shotman 25, Quick beams 27, press 21, Friender and Anko dying 2B.
- MM3: Magnet Man 2A, Shadow Man 2E, Hard Man 30; cannon 1E, Bikky 20, Wanaan 22, block rows 23 (Magnet, Wily 1), Nitron
  bomb 24, Nutton 25, Elec'n 26, Penpen Maker / Big Snakey / Proto Man's walls 27, walking bomb 18. The ? box is silent.
- MM4: multi-explosions 28 (Drill Man's mine, Dive's bomb, Escaroo, Ring's machines), hopping platform 31, rain 18.
- MM5: Charge Man 42, explosions 2B, lift 31 (loops) / 32, muscler 36, pod 37, arm 38, dropper and diver 3B, gunner 3C,
  walker 3D, gravity zones 3F, hopper 45, crawling cannon 47 / 48.
- MM1's and the castles' were already in place (`mm6_music_mm1_sfx`, `_mm5_sfx`, `_mmN_scene`).

## Weapons

Firing: Atomic Fire 38, Air Shooter 3F, Bubble / Quick / Crash 24, Metal Blade 23, Time Stopper 21, Leaf Shield (31 while it
turns); Magnet 2A, Gemini 2B, Spark 2D, Shadow 2E, Needle / Hard / Snake / Rush 15, Top Spin 2C; Flash Stopper 17
(pellets 21), Rain 18, Drill 1A, Pharaoh 1B, Ring 19, Dust / Dive / Balloon 21, Wire 32, Skull silent; Gravity Hold 44,
Water Wave 40, Power Stone 43, Gyro 41 (again every 36 f), Star silent, Charge Kick 23, Napalm / Crystal / Arrow / Beat
1A; Rolling Cutter 25, Super Arm none on lifting (17 is a block's breaking; issue 129), Ice 2A, Bomb 12 (burst), Fire 2E, Thunder 1E, Magnet Beam 13. The Items are
silent. Others: Atomic Fire charging 35-37, Crash Bomb sticks 2E / shield 2D / bursts 2B, Drill and Dive explode 28,
Pharaoh thrown full 3E, Napalm bursts 2B, Beat comes 3E.

## QA

- `MM6_MUSIC_DEBUG=1`: every effect with its frame ("(fx)" = on the effects-only instance); `=4` adds MM6's requests.
- `MM6_MUSIC_DEBUG=2`: `[apu]` the music's voice each frame (periods of pulse 1, 2, triangle; their levels), `[fill]` the third
  voice's (first the channels it holds), to hold against `[apu]` of a run without the charge or the clinks. Done 2026-12-27 with a
  clink every 40 and every 8 frames in 12 stages of MM1-5: the same notes but for single frames. The melody's level under a clink,
  from the recorded sound (MM6 too): 0.9-1.06 of normal (before 0.07-0.76).
- `MM6_NES_SOUNDS_OFF=1`: the stage table off. `MM6_FX_TEST=G` plays every effect of game G, `=G:ID` one.
- The stage sounds replace work MM6's sound code did, so a busy frame that lagged may not lag now: 40+ of the 254
  `x-*` routes drift from older pictures. With MM6's requests kept running beside the new sounds, 115 of the 116 rechecked
  routes were pixel-identical (2026-12-21); the stock MM6 routes are identical in picture (168/168).
