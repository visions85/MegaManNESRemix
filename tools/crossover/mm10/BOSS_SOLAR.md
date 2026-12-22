# Solar Man (MM10 stage 7, stage slot MM6X_X9_MM10 + 7)

Code: `src/mm6_b10_solar.h` (the head comment has every number of his moves). Sun, blazes and waves are one kind, `T_BLAZE10`.

## DOL
| what | where |
|---|---|
| class 1 index 9 | record $802F7AC0, init $800C856C, run $800C8758 |
| states 0-5 | intro $800C885C, idle $800C8D40, recharge $800C8E50, lean $800C8F30, jump $800C93D0, rain $800C9C10 |
| when he leans | $800C8B7C |
| his fire: class 2 index $0E | record $802F7CD8, init $800CA1E8, run $800CA460 (variant 0 sun, 1 thrown up, 2 dropped, 3 / 4 waves) |
| tables by difficulty (Easy, Normal, -, Hard) | $802F7C28 (idle, recharge, lean, crouch, landing), $80679B90 (the sun's usual level), $802F7F00 (speeds), $802F7F40 (rain waits) |
| places, gravities, sun offsets | $802F7C88, $802F7CA0, $802F7F50 |
| damage row | class byte 9: $802EB160 (buster 1, full charge 3, Triple Blade 1, id 4 6) |
| pictures | he set $2D, fire set $2E |

Superhero Mode is Hard (difficulty 3; 2 is never chosen): idle 24 frames, sun usually at level 2, and after a round of jumps that
ends at a wall either the rain or a jump over all four places, even odds.

## Colours
Row 2 is the fire's (orange, cream, white of set $2E), row 3 (also the bar's) black, red, yellow; white and black pixels of his go to
MM6's own row 1. `k_master.row2` indexes of 16 and more mean "colour n - 16 of the next set" (`set_colours`), and such a row leaves
black out (`make_master`).

## Differences
- One box for hurting and being hurt; the leaning box is not shifted 6 px forwards.
- In the intro the sun is part of his pictures (9-14, `solar_canvas10`): MM6's intro runs no other object. It all plays while the bar
  fills (one step in 4 frames there), the last picture stands still, and in Superhero Mode too it shows level 1.
- MM10 lets blazes wait 32 px above the screen; here they wait under it and fall from its top edge, the waits longer by the difference.
- The rain's order is by fixed waits, not by watching the blaze before (the same unless a water weapon puts one out).
- "Weapon id 4" (it makes the sun smaller, puts fire out, and he does not lean from it) is Bubble Lead, Rain Flush, Water Wave,
  Ice Slasher, Laser Trident and Blizzard Attack. Ice Slasher would freeze fire: `so_thaw` puts it out instead. Rain Flush's rain
  reaches the sun only.
- With sun, waves and a blaze in sight there are more than 64 sprites or 8 in a line: they flicker, as MM6's do.

## Test
Stage `solar`, page 24, run right into the door; `POKE 03E5 1B` refills Mega Man, `POKE 03ED 01` leaves him one hit.
`MM6_MM9_MODE=2` is Superhero Mode; `MM6_WPN_BEATEN=FFFFFFFFFFFFFFF MM6_WPN_FULL=1 MM6_WPN_EQUIP=45` (24) gives Ice Slasher (Rain
Flush). `MM6_ENEMY_TRACE=1` prints jumps, blazes, hits on the sun and rain.
