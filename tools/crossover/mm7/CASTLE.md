# Mega Man 7's castle (Wily 1-4)

Crossover stages 197-200, names `wily7-1` .. `wily7-4`; in the enemy files `MM6X_X9_MM7 + 8` .. `+ 11`. From Rockman 7 FC like the eight
stages (`MM7_STAGES.md`). What each stage holds: `STAGE_wily1.md` .. `STAGE_wily4.md`.

| part | file |
|---|---|
| maps, restarts, ways up and down | `mm6_crossover9.c` (`k_route[MM7 + 8]` ..), `mm6_stage7.h` |
| the flow: open, reached, won, on to the next, the save | `mm6_wily7.c/.h` |
| the castle and the road to the next stage, before each of them | `mm6_scene7.c/.h` |
| the ending, after Wily 4 (`STAGE_wily4.md`) | `mm6_ending7.c/.h` |
| Wily 4's capsules and the rematches | `mm6_wily7h.c` |
| what the four stages share: life bar, hits, the end of a boss, cells that change | `mm6_e7_castle.h` |
| enemies, gimmicks | `mm6_e7_wily1.h` .. `mm6_e7_wily4.h` |
| bosses | `mm6_b7_forte.h`, `_guts`, `_super`, `_kame`, `_ned`, `_machine`, `_capsule` |

## Flow

- It opens when all eight weapons are won: the mark in the centre of MM7's select page. It leads to the stage reached last; after the castle is cleared to
  Wily 1 again.
- Saved: stages beaten, the stage reached and cleared, rematches won (save version 33, `mm6_save.c`; older saves read as "nothing yet").
- Before each stage, from the select page and after the one before: Rockman 7 FC's scene ($4DCFB8, $4DD260; since 2027-01-01, F9 report c71852: until then there was none). 750 frames the
  castle, its song, lightning at 630 and 690; then by night the road from the last mark to this one, 8 px every 4 frames; 90 frames more. START goes on to the road, then out (there it cannot
  be left out). Not after a death, and not in WILY'S MEGALOPOLIS, as for the other castles. QA: `MM6_SCENE7`, `MM6_SCENE7_SKIP`, `MM6_SCENE7_TRACE`.
- A boss is down: its end is seen out, the fanfare while he stands still, he beams away, the next stage (`won`, `mm6_wily7.c`).
- **Restarts** are Rockman 7 FC's: its x is not always the middle (`.cpx`).
- **A floor just under the picture** (`k_low`, `load_map` in `mm6_rm7fc.c`): there one stands on the first line below a room. Here he would be in the room
  below, or dead. Two hollows have that, in Wily 2 and in Wily 4's shaft: their last row gets the floor. (`hub`'s search over all four maps found no more.)
- **Wily 4's pages 3 and up are reached by capsule only** (`.loose = 3`), but 12 to 15 are a shaft again: `.link` names its ways. The map's empty
  screen between 14 and 15 is left out.

## Rematches

`mm6_wily7h.c`: he lands, the boss of the stage slot becomes the Robot Master (`mm6_wily7h_guest`), the fight; a large life falls where he was beaten; when
it is taken he beams away 15 frames later and comes down at that capsule, which is closed (broken glass) from then on. After the eighth: page 12.
A death starts again on page 3, what is won is kept.

The Robot Master's own file runs in the rematch. What differs is asked with two things (`mm6_e7.h`):

- `duel7()`: a rematch is on. `last7(s)`: he is in stage s's boss's room, at home or in the rematch. Use `last7`, not a page number.
- `Stage7.duel(k, s)` (once a frame) and `.duel1(k, s)` (for each player): a stage's own `tick` and `each` do **not** run in the rematch, Wily 4's do.
  Whatever the fight needs of them goes in here (Burst Man's bubble, the wind and rain of Cloud Man, Shade Man's shaking, Freeze Man's floor).

Their rooms are the home rooms with the floor a row lower for Spring, Freeze, Turbo and Burst Man. Freeze Man starts 16 to the left, Junk Man 16 to the right.

Four traps, all met here:

- `mm6_wily9h_intro` loads MM6's boss colours: load the room's again after it (`en_reload_room`).
- The boss's seven landing colours come from the stage slot's record, which is the castle's: `end9_boss_palette` puts his in. (MM10's castle had this fault too: its
  rematch bosses land and strike their pose in MM6's orange, and get their own colours when the fight starts. Seen with 8cbab1f and main's build of 2026-12-27.)
- MM6's intro stops him in the frame it begins. A fight that starts in the frame he lands leaves him undrawn until it is over: wait until everyone has his picture
  (`mm6_wily9h_seen`; MM9's and MM10's rematches too).
- The second tile list of a stage is used on its last page: also in the rematch (`placed_tile`).

QA: `MM6_WILY7_OPEN=1`, `MM6_WILY7_CLEAR=n` (won n frames after the start), `MM6_WILY7_MASK=hex` (rematches won), `MM6_WILY7_REFIGHT_HP=n`, `MM6_WILY7_TRACE=1`.
