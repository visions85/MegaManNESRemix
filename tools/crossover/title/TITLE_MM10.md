# MM10's opening story and title as the remix's title

Code: `src/mm6_story10.c`, `src/mm6_title10.c`; host in `src/mm6_scene10.c` ([T10]), choice in `src/mm6_title.c` (game 10).
QA: `MM6_TITLE_GAME=10 MM6_TITLE_DEBUG=1`, `MM6_SCENE10_TRACE=1` prints the story's states. Addresses: MM10 (WiiWare, USA) main.dol.

## Files (folder 02_0000000d; checked by size and FNV-1a, apart from the castle's files: without them only this title is missing)

| File | Size | FNV | Used |
|---|---|---|---|
| dm00.bin | 75912 | 1A245497 | 9 pictures 32x28, 8 fonts, colour lists 0 (city), 2 (bed), 3 (capsule) |
| dm00_txt_en.bin | 22688 | 80639902 | 39 pages of text: 0-1 full screens, 2 empty, 3-38 32x7 at row 21; colour list 0: in, out, pop in, pop out |
| title_en.bin | 24104 | 9A7925B3 | 2 screens 64x28 (0 used; 1 has Bass, shown by MM10 once a save flag is set); list 0 the logo (row 1), 1 the faces (row 0) |
| gm_menu_en.bin | 4228 | C8CA7915 | the letters of the menu (as in title 9) |

title_usa.bin on the disc is MM9's and is not loaded by MM10. MM10's own menu file is gm_menu_w_en.bin (same letters, cut across cells).

## Story (mode 3, $8003129C; states $802E8898; only one version for all characters)

Page times $802E8848 (a state's first page takes the next page's time); setup $80033E24, next page $80030F58, "more" $80031190.

| State | Fn | What |
|---|---|---|
| 0 | $80031364 | 60 frames of black |
| 1 | $8003180C | pages 0-1; START works after the first fade; sound $28 before page 1 |
| 2 | $80031B30 | lab, song 242: Roll walks to $74 ($80/frame), Rush to $50 ($C0); pages 3-6; before 6 all goes black, sound $2C |
| 3 | $80032314 | round the bed, pages 7-9; the song again with the picture |
| 4 | $80032834 | city, song 243, pages 10-17; it turns violet at 11, red at 17; four explosions ($801201E4, set $93, waits 0/$50/$A0/$F0, then $50) once the song has faded |
| 5 | $80032EB4 | before the lab, page 18: Mega Man walks to $60, Wily's saucer falls ($8011FE1C: vx -$100, vy 724, -8 a frame), he catches it at $9C; sounds $24, $18 |
| 6, 8, 10 | $800313F0 | pictures 4, 4, 7; pages 19-21, 23-33, 38; song 245 from 6 |
| 7 | $8003343C | picture 5, page 22, colour list 3 |
| 9 | $8003379C | picture 6: Mega Man walks to $C8, whistle $36, Proto Man beams in at $40; pages 34-37; song 244 from page 35 |
| 11 | $80033D80 | brightness -8 a frame, all stopped, the title; also START's way |

Sprite sets: Mega Man $89, Roll $8C, Rush $8E, Light $88, Beat $8F, Wily $91, Proto Man $8A, beam and smoke $00. A walk stops
within 8 pixels of its target. Idle, all of it takes 13040 frames.

## Title (mode 5, $80036C9C; setup $80036CB8, run $80036F84, sequence $80037214)

Song 225 (it does not loop: 18.1 s). Lines 0-71 scroll by $274, 72-223 by $278. The logo comes in from the right, 12 pixels
a frame, the "10" (a sprite there, set $31) from the left; flash (list 0 script 0, 55 ticks), 4 frames, faces (12 ticks), 20 frames, prompt.
Idle: 180 frames after the song's end, brightness -2 a frame, the story again.

## The remix's changes

- The "10" is cleared (colours 5-7 of row 1 black; its shadow has the wedge's colour and is cut away by lines); the wedge's tip and the TM
  stay. NES REMIX (fill 7, edge 5, shadow 1) comes in as the "10" does and flashes with the logo; it ends at x 12, line 74.
- The (c) lines (192-207) are cleared; CONTINUE / NEW GAME / OPTIONS stand at x 32, line 118, in place of the prompt.
- Arrow: set $BA motion 0. Sounds $2E (cursor), $2F (choice). MM10's fade to its menu is not played: the game starts at once, as with title 9.

State: savestate record `mm6.title10`, only there while this title is on; `mm6.scene10` and `mm6.scene9` are as before.
`mm6_s10_script` now follows a script's repeat to any pair (dm00.bin list 3 repeats from pair 3). `mm6_music10_song_over()`: the song has
played to its end (`mm6_music10_song()` still names it).

## Guessed

- The random places of the smoke on the saucer use our own generator; the smoke has set $00's own colours.
- The arrow is one of MM10's menu arrows; which its game menu shows was not found.
- Backdrop black, as in MM9's story.
- The times come from reading the code; no recording or run of MM10 was compared.

## Known

For one frame after the choice MM6's title shows, as with title 9 (seen there too).
