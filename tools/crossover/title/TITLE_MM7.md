# MM7's opening story and title as the remix's title

Code: `src/mm6_title7.c`; choice in `src/mm6_title.c` (game 7), painted by `src/mm6_scene9.c` through `mm6_scene10.c`'s hooks.
QA: `MM6_TITLE_GAME=7 MM6_TITLE_DEBUG=1`. Savestate record `mm6.title7`. Source: Rockman 7 FC (`../mm7/MM7_STAGES.md`), rm7fc.exe $4D2B1C and $4D2E9C.

## What is shown

| part | frames | picture | song |
|---|---|---|---|
| the year | 450, then 30 dark | words only | `op1` |
| Dr. Wily's defeats | 7 x 150 | `op_wily1`-`7`, by turns left and right, the last in the middle | |
| newspaper | 360-840 | `op_newspaper` | |
| BUT... | 900-1080 | words only; the song fades out in 2 s | |
| the eight robots | 8 x 100 | `op_NAME`: Freeze, Junk, Burst, Cloud, Spring, Slash, Shade, Turbo | `op2` |
| the city | 570 | `op_town`, an explosion (`op_mini`) every 5 frames, Dr. Wily's saucer from 240 on | |
| Bass | 660 | `op_rock` from the right, `op_forte` from the left | |
| title | until a choice; after 1800 frames the opening again | logo, NES REMIX, Proto Man (`op_title`), the remix's menu | `title` |

A picture's colours of $80 and more come and go by `pc/fade.pc` and `pc/op_boss.pc`. START goes to the title.

## Not as in Rockman 7 FC

- **The logo** is Mega Man 9's, read from the player's `title_usa.bin` at run time, in MM7's blue and orange (user, 2026-12-28: the fan game's
  says ROCKMAN). No 7 behind it: tried the same day, the user took it out again. Without MM9's files this title is not picked.
- Yellow is the fan game's own, $E8D020: the NES's $28 is greenish.
- The words are English, by the sense of the Japanese ones, and typed twice as fast (4 frames a letter; there 7 or more).
- Its first screen (ROCKMAN 20th ANNIVERSARY, song `presents`) is left out; so are PASS WORD and the (c) line.
- START does not flash the screen; the menu's sounds are its `select` and `start`.
- 16:9: only the city goes on at the sides. (MM9's and MM10's titles are black there too since then: their logos came again, mirrored.)

## Checked 2026-12-28

The whole opening and the skip; the menu; 16:9; a state saved in the opening and loaded: the same picture by picture. Songs in place by ear only of the recording's level.
