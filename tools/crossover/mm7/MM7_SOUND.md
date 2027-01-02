# Mega Man 7's music and sounds

Rockman 7 FC's own: `bgm/*.pttune` (pxtone tunes, sampled voices only) and `se/*.wav`. `src/mm6_music7.c` plays them; its
head has the format and which of the eight channels a sound takes.

| request of MM6's | song |
|---|---|
| a stage's music | `burst` |
| the boss | `boss1` |
| the boss is beaten | `victory` |
| the screen before the stage | `start` |
| weapon get | `weapon`, or the song of the game whose screen it is |
| select page | `select` |
| the opening and the title | `op1`, `op2`, `title` (`mm6_title7.c`) |
| the castle before a Wily stage (`mm6_scene7.c`) | `castle` |
| the ending (`mm6_ending7.c`) | `ending` |
| jukebox only | `labo` |
| game over | MM6's (Rockman 7 FC has none) |

- **Loudness**: songs and sounds at 0.53 of full. Measured as the ear hears (A-weighted, 20 s of a stage's music, nobody moving): the NES games' stages have 930 to 1350, about 1,000 on average, MM9's about 970, MM10's about 730.
  At 0.33, as it was until 2027-01-01 (set by the plain level, on `burst` alone), MM7's ten had 515 to 707, and other games' weapons were too loud there (F9 report 4a153b). Now about 950.
- MM6's own requests in a stage (shot, hit, landing, energy, door) get Rockman 7 FC's sound where it has one: `stage_sound7` in `mm6_music.c`.
  An enemy that bursts makes no sound of its own there.
- Enemies and weapons ask by name: `SFX7(name, MM6's in its place)`.
- QA: `MM6_MUSIC7_WAV=SONG:SECONDS:FILE` writes a song; `MM6_MUSIC_DEBUG=4` tells every sound.

A volley has one sound: `generalea` takes any free channel, and two or three at once are two or three times as loud. The demake plays it once ($499E9C the running
Met, $49B6D7 the flying one, $47824E Bakkon); `shoot7` has the sound, `shot7` the shots after the first (mm6_e7.h).
