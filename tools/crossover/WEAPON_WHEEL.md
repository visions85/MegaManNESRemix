# The weapon wheel (issue 29; user, 2026-12-28: "build it like the mock-up")

Eight favorite weapons on the right stick, as in Mega Man 11, and a favorite tool. `src/mm6_wheel.c`; the buttons come from the engine.

| Controller | Key | In play | In the pause menu, on a weapon |
|---|---|---|---|
| Right stick, 8 ways | 1-8 (up, then clockwise) | the wheel opens and the action stops; let go: the one pointed at is in hand | puts it there; one already on the wheel changes places |
| Right stick click | 0 | Mega Buster in hand | |
| Left stick click | 9 | favorite tool, again: the weapon before it | on a tool: makes it the favorite |

- The game stands still while the wheel is open (user, 2026-12-28: "lets make the wheel pause the action"; before, it went on and a direction took the
  weapon at once). Only the music goes on. The other buttons do nothing; a click (Mega Buster, tool) shuts the wheel with that choice.
- How: a hook at 3E:CD52, the top of MM6's stage loop, jumps to the loop's one-frame wait (3E:CD60), so no object, sprite or scrolling step runs. The
  scenery's colour tasks (NMI counts `$25`-`$28`) get their frame back, and the stages' own clocks (`mm6_crossover_frame`: colours, appearing blocks,
  layers) are left out while the loop is held. In a blink's dark half, or with the last weapon's name still up, the hold waits a few frames.
- A direction counts after 3 frames, so the stick on its way to a corner does not flicker over the neighbour; let go sooner, the last one counts.
- A room change that begins in the frame the wheel opens: the wheel shuts unseen and opens after the change. A pick made then is taken after it.
- No weapon yet: the stick does nothing, and nothing stops.
- In co-op either player's wheel stops the game for both.
- The switch is the one L and R make (`equip` in `mm6_host.c`), under the same conditions: not while hurt, not with Rush or an item out, not in the
  middle of Time Stopper. With the stick held, the wheel opens when that ends.
- The clicks are also halves of L3 + R3 (settings), SELECT + R3 (rewind) and SELECT + L3 (save states), so they act when let go, and not at all when a
  chord took them (`cyc_input_taps`). A player who bound the right stick to something else keeps it for that.
- Places nobody chose are filled by the weapons he owns, in the menu's order, and then stay. The first tool he has is the favorite until he chooses.
- A dark icon: no energy, or not his at the moment.
- Favorites are per save slot, in `<progress file>.settings`: `favorites 1 x5 m3 - ...` (x a crossover weapon's number, m MM6's own menu cell, the
  ninth the tool). A new game empties its slot's. Not in the save, not in savestates; a state holds the weapon to go back to
  after the tool and whether the wheel is open: loaded with the stick let go, it takes the weapon it pointed at.
- Both players of a co-op game use the slot's favorites, each with his own stick; in split views each half has its own wheel. The split views' pause
  menu is MM6's own, so favorites are not chosen there.
- Online the rows carry only L and R, so the wheel does nothing there, like the buster, slide and tank buttons.
- OPTIONS -> WEAPON WHEEL has the keys, and a controller button for each place for those who want one.
- RIGHT STICK there (issue 111, 2026-12-30): OFF, the stick does nothing. The keys 1-8 and the two clicks stay. In the player's settings (`[Input] RightStick`
  in config.ini), not in the save.

The picture is drawn over the finished frame (`mm6_wheel_paint`), so nothing of it is in the console's own sprites. After the switch the weapon's name
stands over him for a moment, as after L / R.

The chosen icon is in the colours he wears with that weapon, the others in the pause menu's greys (user, 2026-12-28).

QA: `MM6_WHEEL="x5 m3 - .."` gives a new game those favorites; it needs `--weapon-cycle on` and owned weapons (`MM6_WPN_BEATEN=FFFFFFFFFFFFFFFF`); input routes have `X1:E1` .. `X1:E8` (the places), `X1:E9` (tool), `X1:E10` (buster), `X1:-`.
