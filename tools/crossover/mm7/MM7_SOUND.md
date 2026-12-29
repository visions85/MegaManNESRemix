# Mega Man 7's music and sounds

Rockman 7 FC's own: `rockman7fc/bgm/*.pttune` (pxtone tunes, sampled voices only) and `rockman7fc/se/*.wav`. `src/mm6_music7.c` plays them; its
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
| jukebox only | `castle`, `labo`, `ending` |
| game over | MM6's (Rockman 7 FC has none) |

- **Loudness**: songs at 0.33 of full, so that they are as loud as MM6's beside them (measured on `burst` against MM6's stages).
- MM6's own requests in a stage (shot, hit, landing, energy, door) get Rockman 7 FC's sound where it has one: `stage_sound7` in `mm6_music.c`.
  An enemy that bursts makes no sound of its own there.
- Enemies and weapons ask by name: `SFX7(name, MM6's in its place)`.
- QA: `MM6_MUSIC7_WAV=SONG:SECONDS:FILE` writes a song; `MM6_MUSIC_DEBUG=4` tells every sound.
