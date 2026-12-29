# The jukebox

User, 2026-12-26: "a jukebox mode to the main menu. It should allow shuffling and custom play queue". 2026-12-27: "make the jukebox
support widescreen"; "move press start down where it is too close to menu options" (MM2's title, `src/mm6_title2.c`).

JUKEBOX is a row of every title's menu (CONTINUE when there is a save, NEW GAME, JUKEBOX, OPTIONS). It holds 260 songs of the nine games ([MM7] since 2026-12-28, 29 songs).
Not in an online match: like OPTIONS it is one computer's own.

## Controls

| Where | Button | Does |
|---|---|---|
| the list | Up / Down (held: runs) | the song |
| | Left / Right | the page: QUEUE, ALL, one per game |
| | A | plays it, and then the rest of that page; on the song that plays: pause |
| | START | into the queue, or out of it; on the QUEUE page picks it up |
| | SELECT | to the player's buttons |
| | B | leaves; the title's music goes on where it was |
| a queued song in the hand | Up / Down, A or START, B | moves it, drops it, takes it out of the queue |
| the buttons | arrows, A | previous, play / pause, next, QUEUE THEM ALL (on the QUEUE page: CLEAR THE QUEUE, asks once more), SHUFFLE, REPEAT |
| anywhere | L / R | previous / next song |

It opens on the QUEUE page when there is a queue. Queue, shuffle and repeat are kept in `<progress file>.settings`: `jukebox-mode SHUFFLE
REPEAT` (repeat 0 off, 1 all, 2 one) and `jukebox 2:05 9:14 ...` (game:song in hex, eight a line). One queue for all save slots.

## What plays

- **A page** plays from the chosen song on. Tunes that end within 12 s (GAME START, STAGE CLEAR, WEAPON GET) are passed over then, and by QUEUE
  THEM ALL; chosen or queued by hand they play.
- **Shuffle** mixes the page or the queue with the chosen song first (Fisher-Yates), and anew each round.
- **A song that loops** plays at least twice and up to about a minute (eight times at most), then fades over 4 s. One that ends plays once.
- **REPEAT ONE** never fades.
- No menu sounds while a song plays.

## Songs

`src/mm6_jukebox_songs.h`: game, the game's own number, frames before the loop, frames of the loop, name; the order is the lists'. MM9's numbers
are its song ids, MM10's its sound numbers in rockman10.brsar. Names were given by where the game plays them, not from a sound test.
Left out: MM1 $06 (Fire Man again), MM2 $12 (a hum of 16 frames), MM6 $1A (silence), MM9 $03 (a sound), MM4 $44 (empty), $3F (one channel; where
MM4 plays it was not found).

The lengths are measured, not listened for: `MM6_JUKE_SCAN=G` prints them at frame 600 (`mm6_music_juke_scan`), and
`tools/crossover/jukebox/lengths.py LOG...` writes them into the header. A loop is where a channel's driver state comes again (64-bit
hashes: 32 bits gave Wind Man a false one), and the notes of two rounds are compared. Under 90 of 100 alike is printed: only MM4's Bright Man
(60), whose four channels all give the same loop.

## Sound (`src/mm6_music.c`, "[JB]")

A third instance of the NES drivers (`J`) with its own voice, and MM9's / MM10's players used for their songs with the title's song put aside
(`mm6_music9_hold`). MM6's driver runs in the jukebox as the others do (`MM6_DRV`), not the console's own, which is paused ($F3 / $F4).
While it is open the title's music stands still. Savestate records: "mm6.jukebox" (empty while closed) and "mm6.musicjuke".

## Picture (`src/mm6_jukebox.c`)

MM6's menu font in BG tiles in three colours, 32 columns; the title's tiles, names and palette are kept and put back. **Widescreen**
(`mm6_jukebox_wide_paint`, in the presented picture only, so states and 4:3 do not know about it): the same code draws a wider sheet.

| Picture | Lists | Beside them |
|---|---|---|
| 16:9 | one | YOUR QUEUE; on the QUEUE page COMING UP |
| 21:9 | one, game and time both | the same |
| 32:9 | two columns | YOUR QUEUE and COMING UP; on the QUEUE page COMING UP |

COMING UP follows shuffle; the round after this one is not known yet, so its list ends there. Under 48 columns (384 pixels) the 32 columns stay.

## Tests

`/mnt/nvme/jukebox-test` (scripts, not in the repository): `titles2.py` (all titles, with and without a save), `a1.py` (every song is heard),
`a2.py` (MM6 against its own driver), `a3.py` (the title's music goes on), `a4.py` / `a4b.py` / `a7.py` (savestates, main's too), `a5.py` (loop, fade,
next), `j2.py` (next, shuffle, repeat, queue), `w1.py` (widescreen), `n1.py` (online), `reg.py` (QA routes against main's build, frames and sound).
