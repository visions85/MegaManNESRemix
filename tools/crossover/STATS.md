# Game stats

OPTIONS has a page STATS: from the title for any of the three save slots, over the pause menu (SELECT) for the game
being played. `SHOW` picks the list, `PAGE` turns it.

| List | What is in it |
| --- | --- |
| TOTALS | time played, stages cleared, bosses and enemies beaten, deaths, game overs, continues, favorite weapon, shots, charged shots, hits and damage taken, jumps, slides, E/W/M tanks used, screws found, extra lives, stages quit, Endless runs |
| DEATHS | by cause (enemies, bosses, pits, spikes, crushed, force beams) with their share, then by character |
| SHOTS | weapons by shots fired |
| WEAPON TIME | weapons by the time they were the one in hand |
| STAGES | stages by deaths in them; Endless counts as one stage per game, Super Endless as one more |

## Rules

- One text file per save slot beside the save: `<save>.stats`. A line per number, zeros left out, unknown lines skipped,
  so a new stat needs no save version. Names at the ends of the lines are for reading only; the ids count
  (`m` MM6's own, `x` crossover, `e` Endless).
- Written after a death, a stage, a game over, a continue, a save, back at the title, and every minute.
- NEW GAME counts from zero, and the slot's old file stays until the new game's save is written. CONTINUE goes on.
- A shot is a use: a barrier, Rush or Top Spin counts once when it is called up. A buster pellet fired beside a weapon
  (Rush out, Beat, Flash Stopper) is the buster's.
- Counts only while a stage is played: the weapon-get screens fire each new weapon by themselves.
- Nothing is counted online. Loading a save state or rewinding takes nothing back.
- An energy of exactly $80 is a kill by a stage's own code (a press, a crusher), shown as crushed.

## Code

`src/mm6_stats.c` (its head lists the hooks, `mm6.stats.*` in `game.toml`), the page in `src/mm6_options.c`. A new weapon whose
`fire()` returns 1 is counted already; see `mm6_stats.h` for the other cases. A new stage needs nothing, a new kind of
enemy only `en_take_hits`.

`MM6_STATS_TRACE=1` prints each count on stderr with its frame.
