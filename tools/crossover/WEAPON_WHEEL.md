# The weapon wheel (issue 29; user, 2026-12-28: "build it like the mock-up")

Eight favorite weapons on the right stick, as in Mega Man 11, and a favorite tool. `src/mm6_wheel.c`; the buttons come from the engine.

| Controller | Key | In play | In the pause menu, on a weapon |
|---|---|---|---|
| Right stick, 8 ways | 1-8 (up, then clockwise) | that favorite in hand, the wheel shows while it is held | puts it there; one already on the wheel changes places |
| Right stick click | 0 | Mega Buster in hand | |
| Left stick click | 9 | favorite tool, again: the weapon before it | on a tool: makes it the favorite |

- The game does not pause. A direction counts after 3 frames (or when let go sooner), so a push to a corner does not take its neighbour first.
- The switch is the one L and R make (`equip` in `mm6_host.c`), under the same conditions: not while hurt, not with Rush or an item out, not in the
  middle of Time Stopper. While the stick is held it waits for that to end.
- The clicks are also halves of L3 + R3 (settings), SELECT + R3 (rewind) and SELECT + L3 (save states), so they act when let go, and not at all when a
  chord took them (`cyc_input_taps`). A player who bound the right stick to something else keeps it for that.
- Places nobody chose are filled by the weapons he owns, in the menu's order, and then stay. The first tool he has is the favorite until he chooses.
- A dark icon: no energy, or not his at the moment.
- Favorites are per save slot, in `<progress file>.settings`: `favorites 1 x5 m3 - ...` (x a crossover weapon's number, m MM6's own menu cell, the
  ninth the tool). A new game empties its slot's. Not in the save, not in savestates; a state only holds the weapon to go back to after the tool.
- Both players of a co-op game use the slot's favorites, each with his own stick; in split views each half has its own wheel. The split views' pause
  menu is MM6's own, so favorites are not chosen there.
- Online the rows carry only L and R, so the wheel does nothing there, like the buster, slide and tank buttons.
- OPTIONS -> WEAPON WHEEL has the keys, and a controller button for each place for those who want one.

The picture is drawn over the finished frame (`mm6_wheel_paint`), so nothing of it is in the console's own sprites. The name after L / R is not shown for
the wheel's own switches: the wheel says it.

The chosen icon is in the colours he wears with that weapon, the others in the pause menu's greys (user, 2026-12-28).

QA: `MM6_WHEEL="x5 m3 - .."` gives a new game those favorites; input routes have `X1:E1` .. `X1:E8` (the places), `X1:E9` (tool), `X1:E10` (buster), `X1:-`.
