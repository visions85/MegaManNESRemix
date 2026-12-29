# Endless for Mega Man 1-7

User, 2026-12-23 (MM7: 2026-12-28). MM9's Endless Attack with the NES games' own stages, one mode for each game. Code: `src/mm6_endnes.c`.

## Rules (MM9's)

- Five segments, then a Robot Master he has not met in this cycle; no segment twice between two bosses, nor the last one again. MM1's cycle has six bosses, the others' eight.
- Each finished cycle adds 1 to the damage he takes (at most 28), as MM9's code does.
- A screen counts when it is not among the last eight. One life. The save's weapons and tanks; what is used is spent.
- A best count for each game and each character (Mega Man, Proto Man, Bass): save version 28, 54 bytes; MM7's in version 34, 9 bytes. Older saves load with 0.
- Leaving by the pause menu ends the run, and its count stands.

## The ENDLESS page

Page 12 (`MM6_ENDLESS_PAGE`), after the special stages. A page of its own since 2026-12-28 (user: all games listed on one page, with faces from the games in place of weapon icons): `src/mm6_endless_art.c`. Each game is a line with a boss's face, its name and the best count, Super Endless the bar below. Each is locked until its game is completed (user, 2026-12-23): `SUPER_ENDLESS.md`.

## Segments

A segment is a run of about five pages of an existing stage: no converted stage of its own. `src/mm6_endnes_data.h` holds the stage, the pages, where he lands and where the teleporter stands. MM6's reload at a restart page (`$F0` = 2, no life lost) brings him there.

- Made by `qa/endless_cut.py` from play-throughs of every stage (the position log of a won walk): he lands where the walk stood, and the teleporter is where it stood.
- Left out: the boss's corridor and room, the castles' boss rushes and last bosses, and castle stretches where the walk used Rush or an item. So every segment can be finished with the buster.
- Also left out (`SKIP`): Wave Man's jet ski ride, and all but one part of MM1 Wily 3's empty water tunnel.
- 277 segments: MM1 26, MM2 37, MM3 42, MM4 52, MM5 45, MM6 31, MM7 44.
- `qa/endless_bad.txt` lists spots that failed when tried (moving lifts, vanishing blocks, spikes); the cutter takes the next one.
- He may walk or jump past the teleporter: leaving the last page takes him on too.
- If there is no floor under the beam, it starts again from the top a little further along.

## What a run must not touch

The stages are the real ones, so `mm6_endnes_run()` turns off what they do for the save: castle progress (`mm6_wily1.c` - `mm6_wily5.c`), the fortress reached and its energy capsules (`mm6_exit.c`), defeats and weapons (`mm6_bosses.c`). An arena is loaded as the rematch room does it (the corridor before the boss).

## QA

`MM6_ENDN_GAME`, `_SEED`, `_SEG`, `_TOUR`, `_WARP`, `_GATE`, `_STAGES`, `_BOSS_HP`, `_LEVEL`, `_TRACE`: see the head of `src/mm6_endnes.c`. `MM6_POS_LOG=1` now covers MM6's own stages and shows the weapon.

## Found on the way

- Flash Man's boss room (his own stage too, older than Endless): MM6 walks him in until x >= $40 before the intro. Jumping through the door so that he came in at y $56-$6D, he fell past the ledge at x $30, stood in the gap and the boss never came. `mm6.boss.walk-in` (3F:FA39, `src/mm6_bosses.c`): standing right before a wall, he has arrived. For every converted stage.

2026-12-29: a piece may begin in the middle of a room: `mm6_endnes_stage_begin` lets the camera go right ($71 = 1). The Balloon and the Wire end a piece as its teleporter does (HANDOFF.md, issues 83 and 84).
