# Mega Man 10's weapon-get screen

Code: `src/mm6_wget10.c`. MM10 (USA DOL) scene 6: `$800570E8` begins it, `$80057254` runs a frame, `$8005792C` says which line of the file each line of the
picture shows, and how far it is moved. Nothing of it is in the repo: all is read from the player's `w_get.bin` at run time.

## The file (`w_get.bin`, 8400 bytes, FNV-1a `5F02B7D1`)

| at | what |
|---|---|
| 48 | tiles, 4 bits a dot, the low nibble is the left dot |
| 3632 | maps: u32 offset of the first, + 8; 64 cells a row, tile in bits 6-15, `$10` turned sideways, `$20` upside down |
| 8216 | the steps of the grid's and the strips' colours |

Only the left 256 columns hold anything. Only the USA file is known here; the Japanese and European ones are still encrypted. Without this very file the look is
left out, and nothing else changes (`playable(10)`).

The big picture is a sprite set of `obj_dat.bin`: `$55` Mega Man, `$56` Proto Man, `$57` Bass. Its colours for MM10's own weapons: `$802EAE70`, `$80306C08`, a row each.

## The sequence (ticks; `T_*` in the code)

| tick | what |
|---|---|
| 0 | the big picture comes in from the right, 4 px a frame, to x 128 |
| 64 | it changes between its own and the weapon's colours every 7 frames, nine times |
| 187 | white, the whole picture |
| 247 | the grid, its lines changing colour |
| 368 | two strips come in from the left, closed: YOU GOT A NEW WEAPON! and the weapon's name |
| 432 | closed; they open 40 px each way, 2 px a frame, like a shutter |
| 501 | MM6's firing demo in the band between them (about 430 frames) |

## The remix's own

- Any weapon of any game: its name in the same letters. MM10's own (58-65, and 66-68 for Mega Man) have their colour rows on the big picture, every other its two NES colours.
- A second thing won is typed below the lower strip (`T_END_EXTRA`), as on MM9's.
- MM10's picture is 224 lines high: it stands 8 lines lower here, black above and below.
- Grid, strips and words are NES tiles, so the demo's sprites go over them. The big picture has ten colours and is painted (`mm6_bass_plot`, `mm6_wget_bass.c`).
- A look writes `$0370-$037F` too. `$0370` is the background's colour again, and MM6's hidden screen flashes it: white came through behind the big picture.
- **Widescreen** (`mm6_wget10_sides`): what lies beside the grid and the strips is drawn from the picture itself. The grid's slanting lines go on at 61.75 px less .611 a line;
  MM10's third one is further out than that, so those after it are too. The sides are one tick behind (`s_sides`), because the picture is.

## Checked (Linux, headless, 2027-01-01)

Mega Man, Proto Man, Bass; Concrete Shot, Triple Blade (an MM10 weapon), Air Shooter with ITEM-2; English, Japanese, both kinds of Spanish; two players, either of them first;
its song (`M10_GETWEAPON`); 4:3, 426 and 560 wide, every picture at the seams between sides and picture (311 pictures, no line that differs);
savestates in the middle and in the demo. The looks of MM2-5, 7 and 9 are the same pixel for pixel as before (464 pictures each).
Not tried: a real window, Windows, Mac, Android, two copies online, the other MM10 and DLC weapons' colour rows.
