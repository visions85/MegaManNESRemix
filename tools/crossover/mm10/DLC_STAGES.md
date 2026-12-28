# MM10's DLC: the special stages and Endless Attack

Branch `crossover/mm10-dlc` (from main 940a520). Bosses: `BOSS_enker.md`, `BOSS_punk.md`, `BOSS_ballade.md`. Their weapons (66-68): `DLC_WEAPONS.md`.

## The special stages
| stage | file | crossover | boss |
|---|---|---|---|
| `special10-1` | st0e | 144, 31 pages | Enker (page 30) |
| `special10-2` | st0f | 145, 28 pages | Punk (page 27) |
| `special10-3` | st10 | 146, 25 pages | Ballade (page 24) |

- Routes, rooms and palettes: `src/mm6_crossover9.c` (MM10 + 13 up). Flow after a win: `src/mm6_spec10.c`. Songs 237-239 (`SEQ_R10_19_SPECIAL1` - `21_SPECIAL3`).
- Select page 11, "SPECIAL" (`MM6_SPECIAL_PAGE`, after MM10's; "MM10 SPECIAL" till 2026-12-26): Enker, Punk, Ballade on the top row; the boss rematch room is its centre and Fake Man at its right (user, 2026-12-26). (Endless Attack moved to the ENDLESS page, `../NES_ENDLESS.md`.)
- Clears are per character (byte 47 of `mm6_char.c`'s blob, bits 1-3; bit 0 is Fake Man, one for all). `mm6_char_other_special10` tells the weapons what the others won.
- Bomb blocks (stage 3, 60 of them): `src/mm6_e10_special.h`. A shot sets one off; 12 frames of a 40 x 40 blast take 4; the hole stays until a death or a new start.
- Once beaten here, each has a capsule in the boss rematch room (`../hub/BOSSROOM_DESIGN.md`).
- QA: `MM6_SPEC10_CLEAR=n` wins after n frames.

## Endless Attack (st11)
- Rules: MM9's, number for number (`src/mm6_end9.c`, built a second time by `src/mm6_end10.c`). Own map, teleporters, bosses and record. Crossover stages 147-180 (`end10-0` - `33`,
  six rooms each) and 181-188 (`end10-b0` - `b7`, three rooms each). Song 236.
- Every character may run it, and MM9's too, each with his own best count in each (user, 2026-12-23). Save version 27: file bytes 178-180 the playing character's, 181-186 the other two's;
  MM9's stay at 61-63 and in the characters' blobs. In saves up to version 26 MM9's count is Mega Man's (`mm6_char_old_records`).
- A run's state is savestate record "mm6.end10".
- QA: `MM6_END10_SEED`, `_WARP`, `_STAGES`, `_BOSS_HP`, `_LEVEL`, `_TRACE` as MM9's. `_TOUR=n[.page]` with `_WARP=60`: every room of every segment from there on, one after another.

## Found on the way
- Ice in MM10 stages that also have belts (Solar, Wily 2, Endless): MM6's tile remap turned ice into another type, so nobody could land on it (Chill Man's arena). One more slot byte
  (`mm6_crossover.c`: $3E:DB34 = T_ICE).
- MM6 allows 64 overridden ROM reads per stage; MM10 stages went over, which lost the last boss colour (Blade Man's bar is white now). Only bytes that differ use one.
- The belts of Enker's (pages 2, 12, 13, 22, 23) and Ballade's stage (pages 6-9) did nothing until 2026-12-27 (issue 15): see "Belts" in `../HANDOFF.md`. That they also move to the eye (issue 17): "Moving colours" in `MM10_STAGES.md`.
- MM10's soldier that jumps on the spot (01020001) and Chill's bird from the right (01022400) are only in these stages.

## Checked (2026-12-23)
- Pictures of all 228 Endless rooms and all 84 rooms of the special stages.
- All eight arenas won and left; a chain of 38 screens; the count on the picture; the run's end, record, save, load and start from the select cell; a savestate in a run, then through
  a teleporter: the same pictures as without.
- Enker, Punk and Ballade beaten. A save made by main 940a520 loads.
- Proto Man and Bass in both Endless modes; counts kept apart over a save, a switch of character and an old save made with Proto Man chosen.
- All three weapons won; the Screw Crusher owned by Mega Man and Proto Man after a load.
- Same pictures as main 940a520 on MM9's eight stages, Fake Man, its castle, five of its Endless stages, MM10's eight stages and its castle.
