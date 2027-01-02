# MM10's music and sound effects

MM10's songs and effects play from the player's own `rockman10.brsar` (`--mm10-dir`, found where its objects are:
`02_0000000d/rockman10.brsar`, 5,846,016 bytes, FNV-1a $70D30CFE). Nothing of it is in the repository. Without it, MM10
stages play MM6's music, and MM10 code plays MM9's sounds (or MM6's).

## The player (`src/mm6_music10.c` = `src/mm6_music9.c` built with `M10 1`)

MM10 uses MM9's sound engine and NW4R archive format, so MM9's player plays it with these changes (all under `M10`; MM9's
build is unchanged, its audio byte-identical to before in a page-9 and a page-6 run):

| | MM9 | MM10 |
|---|---|---|
| A song | 4 sequences, one per NES channel (sound 96 + 4 x song, table $802805C0) | **one** sequence with up to 16 tracks (song table $802E7AF8: song i = sound 210 + i) |
| Tracks / voices | 8 / 4 per sequence (its songs have up to 6) | 16 / 16 |
| Bank | 72 waves | 71 waves (67 8-bit, 4 ADPCM) |
| Effects | single waves in RWSD files (96) | the same (210; 12 are `SE_BLANK*`, volume 0); one is 16-bit PCM (now read too) |
| Volumes | songs 64, effects 60 | songs 80, effects 100 (each sound's own byte is used) |
| Effect rule | effect table $80280440 {sound, channels, priority}; an effect silences the music's channels it holds | table **$802E77E0** (198 effects), rule at **$80020354**: every effect holds all four channels; a new one is refused while one with a smaller priority number plays (unless that one is sound 58, `SE_WEAPON_MENU`), else it stops the others. The music is never silenced (MM10 mixes effects over it) |

Savestates: `mm6.music10` (its own record); MM9's `mm6.music9` record is the same size as before.
QA: `MM6_MUSIC_DEBUG=1` logs requests, songs and effects; `=3` also each Wii song on / off (`[music9]`, `[music10]`).

## Songs (`src/mm6_music.c`, `mm10_song_for`)

| MM6 request | MM10 song |
|---|---|
| stage ($00-$07) | 216 + the stage (216 `SEQ_R10_CASTLE` Blade, 217 SEWAGE Pump, 218 ICEBERG Chill, 219 MINEFIELD Commando, 220 CYBERSPACE Sheep, 221 STADIUM Strike, 222 HIGHWAY Nitro, 223 SUN Solar) |
| boss $0C | 224 BOSS |
| ready $10 | 212 GAMESTART |
| stage clear $13 | 213 STAGECLEAR |
| game over $14 | 215 GAMEOVER |
| weapon get $16 | 214 GETWEAPON: on MM10's own look (`wget/WGET_MM10.md`), and with the looks off |
| select page 10 | 211 STAGESELECT |

The stage songs are taken by the archive's own names (MM10 starts them from stage data, `$80041648`: not decoded). One Wii
song plays at a time: an MM9 song stops MM10's and the other way round; F0/F2 stop, F3/F4 pause and F6 fade both.
The castle: 226 WILY1_1, 228-231 Wily 2-5; Wily 1 after a restart at a checkpoint 227 WILY1_2 (MM10's song table $802EA210; `$80041678` takes 17 for 16 when
the restart number `$8050FFE0` is set), and after the first and the second Archive: st09's own routine ($800EAF04, 14 steps in its byte $B) runs script $80304B10 when one is beaten:
op 18 02 (stop), 18 00 with $11 (227). Script op $18: 00 a song by number (+ 210), 01 the stage's ($802EA210), 02 stop. Bosses: 232 WILYBOSS on Wily 1-3 (Wily 1: all three Archives,
scripts $803048E8, $80304978, $80304A08: stop, 40 frames, the song, 60 frames, the Archive), 224 for the rematches, 240 WILYMACHINE, 241 WILYCAPSULE. Map 249 / 250, story and ending 242-248, 251, roll 252 (`CASTLE_map.md`).
The DLC: Endless 236, special stages 237-239 (`DLC_STAGES.md`). Title 225 and the opening: `../title/TITLE_MM10.md`. Not used yet: 210 MENU, shops (233-235: by character, $802EACAC), 253 CHALLENGE, 254 ALLSTAGECLEAR.

## Effects

**Loops:** effects $24, $35, $75, $A0, $A4, $B7, $BF are looping waves: they play until stopped (`$800205B8`) or until another effect takes the channels.
The player plays them so (MM9's stay single). Who starts one stops it where MM10 does: `mm6_music10_sfx_stop`; a stage or boss song also ends one.
**The sandstorm is heard under the rest** (F9 report `bef19e`, 2027-01-02; not as MM10): $B7, $B8 and $BF have priority 1, so MM10's rule refuses every shot, landing, hit and
explosion (2 to 6) while it blows: the Wii is silent too ($80020354: a bigger number than the one playing is refused). Here those play over it and it goes on (`over_noise`, `src/mm6_music9.c`), as over Guts Man's lifts
(issue 28). What may cut it (priority 0: his death, a bar's tick) still does. In the pause menu it is silent and goes on from there afterwards, as the storm does (`render_step`; MM10's own menu sound ends it, and $BF follows). It ends with the stage's song: after SAVE AND QUIT it went on over the game over and the title.
$75 (Archive's leaf shield) stops as the leaves set out ($80114E44), $35 with the saucer, $A4 with the sensor's beam, $B7 / $BF with the wind, $A0 with Pump Man's wave. Shots play over $A0, $A4 and the storm here (`noise`, `src/mm6_music9.c`), and the pause menu silences them.

**Castle check (2026-12-22):** every effect id the castle's code asks for (all calls of $80020354 in the DOL) is played by the remix. 33 of them, recorded in the
fights (`--wav-out`) and matched against the archive's own waves decoded apart from the player: right wave, pitch 1.0, 4-6 ms after the request, one level (0.33).

MM10 code plays MM10's own effect ids (`mm6_music10.h` `SE10_*`, the table's index), each where MM10's own code plays it
(`li r3, ID; bl $80020354`):

| Who | Effect | MM10 |
|---|---|---|
| select page | $2E cursor (cell changed), $2F choose | $80136398, $801361E8 |
| Triple Blade | $02 throw, $3E reflected | $8007A9F8, $8007B06C |
| Water Shield | $03 made, $04 let go | $8007B400 on |
| Chill Spike | $05 throw, $06 sticks, $21 breaks, $29 an enemy freezes | $8007C390 on; $29 in each enemy's frozen state |
| Commando Bomb | $16 fired, $08 turns, $07 blast | $8007DA98 on |
| Thunder Wool | $09 thrown, $0A lightning | $8007F68C on |
| Rebound Striker | $0B each kick and bounce | $80080BD0 on |
| Wheel Cutter | $0C, $17 lands | $80081DD8 on |
| Solar Blaze | $0D, $0E splits | $800B4C48 on |
| Springer | $64 when it springs | $8003B8C0 |
| flying axe | $4C into the floor | $8003C7E0 |
| propeller gunner, cannon | $4F shot; the cannon's shell bursts $1F | $80097490, $800A20CC |
| seesaw | $B2 turns over; $B3 each time its arrow lights while it blinks; $B4 goes back | $800AA974, $800AAF38, $800AAFA8 |
| the Fort | $1F explosions, $4F tower cannons, $AC gate, $A7 its collapse (in its shaking step) | $800B9ECC..., $800BC26C, $800BBB30, $800BA254 |
| Blade Man | $3F his blades (Normal's: $802F2720 has $98 / $3F / $99 by difficulty), $4E wall landing | $8009E6DC, $8009E024 |

## Stage sounds: MM6's own, as MM9's or MM10's (`wii_stage_sound`, `src/mm6_music.c`)

User 2026-12-21: "Bring over mm9 and mm10 stage sounds". In an MM9 or MM10 stage, while it is played, the sounds MM6's own
engine asks for (its request $C8B2) are that game's own. Not while its boss intro (the game-start song is on), the weapon-get
screen or the post-stage screen shows: those keep MM6's. MM6's ids by its sound table and where MM6 asks for them
(`MM6_MUSIC_DEBUG=4` logs each with the stage); MM9's and MM10's effects by their archive names, MM10's calls found in its DOL.

| MM6 | when | MM9 | MM10 | a call of it in MM10 (by `li r3, ID; bl $80020354`; not all traced to the player) |
|---|---|---|---|---|
| $23 | shot (the buster; MM6's own weapons keep $23, MM1-5's play their own: ../STAGE_SOUNDS.md) | $21 SE_BUSTER | $00 | $80079F40 |
| $24 | landing | $25 SE_LANDING | $01 | $80066C64 |
| $25 | Mega Man hurt | $0F SE_DAMAGE | $1B | $8006627C |
| $26 | Mega Man's or a boss's death | $0E SE_OUT | $1A | $80037B44 |
| $27 | a deflected shot (MM6's "enemy_immune") | $3E SE_REFLECT | $3E | $8003D594 |
| $2F | 1-up, tank | $04 SE_GET_ITEM | $32 | $8007443C |
| $30 | boss door | $05 SE_SHUTTER | $33 | $8008C920 |
| $31 | a bar's tick, Mega Man's and a boss's | $06 SE_GAGE, each tick | $34, each tick | $8007412C (his energy), $8009DC00 (a boss's: every 4 frames, as MM6). Not $17 / $23 SE_ENERGY: the rings of a weapon won ($800423BC / $800392B4; issue 96) |
| $35 | a hit on an enemy, kills too ("enemy_hit") | $14 SE_HIT | $20 | $800937D8 |
| $36 | explosion | $13 SE_EXPLOSION | $1F | |
| $37 | beam in | $11 SE_APPEAR | $1D | $800380D0 |
| $3A | beam out | $12 SE_EXIT | $1E | $800381F0 |
| $3C | into water | $10 SE_IN_WATER | $1C | $80038468 |

Each goes through the game's own rule (MM9: channels and priority, so a landing under a shot is not heard; MM10: one at a
time by priority). Kept MM6's: the pause menu ($32-$34, $38), Rush and Beat, charging ($29), MM6's weapons and enemies,
the boss intro's sounds. Screws: MM10's own GET_SCREW in its stages (`mm6_tanks.c`). QA: `MM6_WII_SOUNDS_OFF=1` keeps
MM6's. Checked 2026-12-21: all eight MM9 Robot Master stages walked and shot through (`~/mm10-remix-test/snd/walk.route`) and
Blade Man's stage and fight; MM2, MM3, MM5 and MM6 stage audio byte-identical to before.

Checked (2026-12-21): logs and recordings of page 10, Blade's stage pages 5, 6, 7, 10 (the Fort), 13 and his fight show
each sound and song above, stage clear included (Blade Man beaten with enemy HP poked to 1); not game over; flips 9 -> 10 -> rematch room -> 10 -> 9 swap the select songs. Not heard against the Wii game.
Not seen: the seesaw's blink / return sounds (the test seesaw is against a pillar and never leaves home).
