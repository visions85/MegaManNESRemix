# Chill Man (MM10's Robot Master, stage page 23 of `chill`)

Code: `src/mm6_b10_chill.h`; its big comment has the numbers. Everything is read from MM10's DOL.

## What he does

| Move | MM10 | Here |
|---|---|---|
| Round | $800AF2D8: rest 11 frames, leap or dash (1 : 1), rest 11 (he slides on: x $F0/256), spikes 2 of 3 / nothing 1 of 3, rest 11; no choice 3 times running ($800AEC10, $800AEC90) | the same |
| Leap | $800AF8B4: crouch, vy -$500, gravity $40, vx abs(dx) / 48 | the same |
| Dash | $800AF614: 31 frames, $280 until Mega Man is behind him or a wall | the same |
| Chill Spikes | $800AFAF0: one into Mega Man's 32 px column ($300, drops from 12 frames' way before it), one in an arc to the wall ahead (vy -$1D0 + $10 a frame) | the same |
| Hard | spikes $3C0, a third spike, crouch 6; $800B0678: leap to the middle, 5 spikes at $580 to columns 0, 2, 4, 6, 8, 16 frames apart | Superhero Mode |
| Spike | $800ADE2C, $800AE3D4: 2 damage; freezes Mega Man for 100 frames or until he touches him ($800AE85C, $800AEB40) | the same |
| Ice | $800AE690: 120 frames, 4 damage, HP 4 (2 plain shots); broken by shots, Mega Man, another spike, time ($800AEA7C) | the same |

Records: his $802F4DB0 (state tables $806797A0 on, steps $802F5020, $802F5048, $802F5068, $802F50A4), spike $802F4D98, pieces $802F4C98.
Tables by difficulty: dash $802F4F68, spikes $802F4F78, crouch $802F4F88, waits $802F4F98-$802F4FC8, high leap $802F4FD8 / $802F5000;
columns $802F4E00; hit boxes $802F4E48 (his, 8 of them), $802F4CD8 (spike, wall, floor, frozen).

**MM10's difficulty byte is 0 Easy, 1 Normal, 3 Hard** ($8067B6F0, written by $801322C4). 2 is never chosen. His attack routine
gives Easy one spike, Normal two, Hard three; the 5-spike leap is asked for by `== 3` alone ($800AECB0).

Class byte (damage table $802EAEA0; his hurt box's 9th byte): **4**. His row
($802EAFA8), weapon ids from 1: buster 1, full charge 3, id 13 3, ids 16, 18 and 22 2, id 19 **5**, the rest 1. Not in the weakness chart yet.

## Pictures and colours

Set $1D, 32 frames: 0-13 his, 14-16 a spike waiting, 17-25 flying (level, slanting, down), 26 / 27 wall ice, 28 / 29 floor ice, 30 / 31 pieces.
Row 2: black, white, blue. Row 3: black, the ice's two colours. Skin: row 1.

Sounds: $42 throws, $A3 the five, $43 sticks, $21 breaks, $29 freezes.

## Differences

- One hit box for hurting and being hurt (15 x 22, 13 above the floor): MM10's is 16 x 20 (hurt) and 14 x 19 (attack), 7 px higher in the air.
- The ice's few white pixels are its light colour: with white it takes twice the sprites and flickers. The first 4 frames are white, as MM10's.
- Frozen Mega Man has his own pictures in ice colours (as in Concrete Man's concrete); he blinks from the hit. Chill Man's touch hurts him even so (4).
  Whether MM10 lets button presses shorten the ice was not found: here they do not.
- MM6 steps the intro's pictures every 4th frame, so the pose is 8 frames a picture (MM10: 6), during the bar and not before it.
- Superhero's five spikes: the waiting ones are there at once (MM10: 2 frames apart).
- Ice stands in Mega Man's way only by hurting him (its MM10 box has a second type, $0102, perhaps for his shots; not decoded).

## State

The stage's ice blocks own stage RAM bytes 0-13, so he has only bytes 14 and 15 (column, frozen frames); the last choices are in his `aux`.

## Test

`run.sh chill ROUTE chill 22 FRAMES EVERY OUT`, RIGHT from 2600 to 3180 or so; he starts at 3318. Hard's moves: `MM6_MM9_MODE=2`. Traces: `[master]`.
Refill with `POKE 03E5 1B` (1C draws a black column under the bar).
