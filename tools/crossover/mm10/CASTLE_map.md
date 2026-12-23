# MM10: castle map, story before the castle, ending

Decoded from `mm10-game.dol` and the files of `02_0000000d/` (2026-12-22). Code: `src/mm6_scene10.c` (host, files, map),
`src/mm6_ending10.c` (story, ending, staff roll), both drawing with `src/mm6_scene9.c` (MM9's scenes: same picture formats).
Flow: `src/mm6_wily10.c`. Every picture and text is read from the player's files at run time; each file is checked by size and FNV-1a.

## When
| scene | here | in MM10 |
|---|---|---|
| story (three parts), then the map | first entry of the castle: nothing of it beaten; once (flags bit $40 in the save); Proto Man sees the city part only, as in MM10 | the same moment (all eight masters beaten) |
| castle map | before each of the five stages: from the select page, after a clear (CONTINUE after a game over restarts the stage at once, as MM9's castle here) | the same |
| ending, "a few days later", staff roll | after Wily 5, then MM10's select page | the same, then its results |

START ends the story (on to the map) or the ending's current part; A held 3 s skips the ending (`mm6_skip.c`). A and B turn the pages.
With a file missing nothing plays: the stage, or the select page, follows at once.

QA: `MM6_SCENE10=map:N|story:N|ending|proto|days|roll`, `MM6_SCENE10_SKIP=frames`, `MM6_SCENE10_TRACE=1`
(with `MM6_SELECT_PAGE=10 MM6_WILY10_OPEN=1`, `MM6_WILY10_CLEAR=300`).

## Files
Parts (u32 count, then offsets * 2): 0 fonts, 1 screens, 3 colour frames, 4 colour scripts. A colour script is a list of
{frame, ticks}, ended by 0,$FF (stops) or 0,$FE (repeats); player `$80070D24` / `$80070F04`.
| file | what |
|---|---|
| wily_c00 | screen 0 the castle (32x64), 1 the station (32x56) |
| dm02 | base, Wily's sign, city, its three screens twice, Roll with the medicine |
| dm04, dm04_txt_en | under the earth, the last picture; three pages of text |
| staff00_w | 1 the earth, 2-52 the pages |
| m_demo01_en | texts: offsets at 4 + 2i, letters from $66; codes as MM9's |

## Castle map (`$80042344`; steps `$80042614`, `$80042AD4`, `$80042E3C`, `$80043368`)
- Fades 32 frames. View (lines from the picture's top) $E0; before Wily 1 it goes $120 -> $DF, a line in 4 frames.
- Wily 1: saucer (set $91, `$80120A84`; lid `$80120CD4`) in from x -$20, 1 px a frame, to $80; 60 frames; the lid rises 28 px, Wily waves 120 frames,
  it closes; then it swings away, smaller at each of 7 half turns of 64 frames (amplitude $60 px, less $DB6/256 each), while script 3 brings the day.
  Song 249 when the view has arrived. 180 frames later the dark.
- Wily 2-4: song 249, 310 frames. Wily 5: song 250, 120 frames.
- Dark = script 1, 56 frames of lightning (backdrop white while count & 8), then the path (`$80120684`, set $95 at $80,$70): motion 3k 60 frames,
  3k+1 grows (sound $34 every 4 frames), 3k+2 blinks 200 frames.
- Wily 5: the path leaves downwards (4 px a frame) with the castle, which goes black (script 4); the lift's line (`$80120950`, motion 14);
  485 frames later the station comes in from below (4 px a frame, slowing to 1), its path (motions 15-17), colours to the dark, lightning.
- The five changes of colour before the lightning in `$8004283C` never happen (the count is never 0 there): not made.

## Story: `$800452B4` base, `$80045AE0` city, `$800460F0` lab; ending `$80047C5C` (Proto Man `$80048144`), `$80048B3C`
Lists of steps in `mm6_ending10.c`, one line per case of MM10's. Songs 246, 247, 248, 244; 251 under the last picture, which stays until it ends.
Actors' sets by kind: `$80310DC4`. A letter in 4 frames; after a press 3 a frame.

## Staff roll (`$8005346C`: `$80053588`, `$800537C0`, `$80053AE4`), song 252
Stars (set $A3) from the middle, one more every 2 frames, each times (258 + 0-15) / 256 a frame; title; band (set $B3) with the eight masters
(sets 4C 4D 4F 4E 50 51 52 53, motion 3; colours white -> own from the sets' own part 2), 51 pages, the earth with the sunrise.

## The two scenes before the end (flags $10 and $20 in the save, each once, both characters)
- After four masters (`$80044DFC`, dm01): two pictures, messages 0-4 and 5-7, song 244. MM10 shows it back at the select page when exactly four are beaten; here it
  comes when the next MM10 stage is chosen with four to seven beaten (`mm6_wily10_before_stage`), then that stage begins.
- After Wily 1, before Wily 2's map (`$80046E18`, dm03; MM10: nine stages cleared): Proto Man is ill, Mega Man gives him the cure. Songs 246, 244; messages 25-28.
QA: `MM6_SCENE10=four|cure`, `MM6_MM10_WON=hex` (masters beaten, for the first scene only).

## Left out
Bass's scenes are in since he plays (`BASS.md`). Mega Man goes without his helmet here too with the shop's hairstyle (`mm6_hair_on`). Not in: MM10's results after the roll.
That screen (menu mode sub 15, `$8004B0EC`; messages $2C, $2D, $58 of m_sys_en.bin): CLEAR TIME, the whole game's play time ($2458, frames, at most 99:59:59);
NEW RECORD! when it beats the best on Normal (characters 0 and 1); pop-ups for awards just earned; then, the first time, YOU CAN NOW ACCESS HARD MODE.
The game's opening story (dm00) plays before the title: `../title/TITLE_MM10.md`.

## Different from MM10
- The saucer's sound does not fade (it stops after 256 frames; 128 in the ending): the sound player has no fade for effects.
- The stars' directions come from a fixed list, not from MM10's random numbers.
- MM10 lets START skip a story scene only once it has been seen; here always.
- 224 lines of picture, 8 lines down, as MM9's scenes.

## Seen in the game (2026-12-22, `--present-out`; `--screenshot` does not show these pictures)
From the select page: story, the five maps with their stages, the ending and page 10 again; START's skips; the ending's texts turned with A; the staff roll
to its end (18441 frames) with its song; CONTINUE; a save made at Wily 3 (its map, no story again); EXIT STAGE and in again; the cleared castle again;
savestates taken on the map and in the story, loaded in a fresh start (same picture 400 frames later); without MM10's files; Proto Man (the city, maps, his ending); MM9's maps and the start of its ending.
Two faults of the select found by this, in every MM10 stage: EXIT STAGE took stages from 128 up for MM6's fortress (`mm6_exit.c`, MM6_CODE), and
the centre could not be chosen after an MM10 stage, all 64 read overrides being taken (`mm6_select.c` gives the stage's palette back).
