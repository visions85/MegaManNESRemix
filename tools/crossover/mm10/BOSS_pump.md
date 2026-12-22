# Pump Man (MM10 stage 2's Robot Master)

Code: `src/mm6_b10_pump.h` (the fight's numbers are in the comment above `ai_pump10`). Class 1 index 1, sprite set $1A. Normal; Superhero Mode
here plays MM10's Hard. Class byte **3** (hit data byte 8), so his row of the damage table $802EAEA0 is
`1 3 1 1 1 1 1 2 1 5 1 1 1 1 2 2 1 2 5 6 1 2` (weapon ids 1-22): of the Robot Masters' weapons id 10 is his weakness (5); id 8 does 2.
Ids 19 (5) and 20 (6) are not identified (19 does 5 to every boss).

| What | Address |
|---|---|
| record, init, run | $802F4960, $800AC448, $800AC5FC |
| states: check (table at record + $18), run (+ $30) | intro - / $800AC6EC, state 1 - / $800AC9A0, shield $800AC9E8 / $800ACA14, jumps $800ACCE4 / $800ACD60, throw $800AD290 / $800AD310, wave $800AD618 / $800AD644 |
| his hit reaction (all drops burst on weapon id 10) | $800AC3CC |
| times by difficulty | $80679744-$80679774 (bytes; r13 - $74FC on) |
| jumps: how many / how far and high | $802F4C08 / $802F4BB8 |
| hit boxes: stand, bent, jump, arms up | $802F49D8, $802F4A38, $802F4AF8, $802F4A98 |
| a drop: made, init, run, end | $800AB4A0, $800AB580, $800AB66C, $800ABBF4; boxes $802F4888, numbers $802F48B8-$802F48F0 |

Pictures: 0 stand, 1 bent, 2 / 3 pumping, 7 in the air, 8 landing, 9 arms up, 10-12 and 4 intro, 13 / 14 drop, 15 its burst.
Colours: row 2 black, blue, pale blue; row 3 (and his bar) black, cyan, white; face in row 1. His blue 2039EE is NES $12, which this
program shows purple; $11 is nearer (as Fake Man's, `set_colours`).

Sounds: $40 `SE_EM_W_SHIELD_OP` at the first drop (Easy $9F), $41 `SE_EM_W_SHIELD_ST` at the throw; MM9's shot without MM10's archive.

## Left out: the EXPERT mode's wave

Difficulty 3 is EXPERT (the select's fourth title), not Hard (2); its other numbers are Hard's or nearly. There a round of fewer than
three jumps is followed by state 5: motion 9 (frame 4) 10 frames, motion 10 (5, 6) and sound $A0, a wave (class 4 index 7, $800ABCC0, $800ABE64; frames 16-19, 3 ticks
each; 10 x 10, cannot be shot) from 35 px before him, 13 up. It goes at $600 to the wall or to Mega Man (hit flag 4, $800ABD58). From the wall it
comes back in an arc (vy -$600, gravity $40, vx for his distance), from Mega Man level at $600, into his pump (within 16 px, under 25 px up); he waits for
it, then motion 11 and 30 frames. The speeds by difficulty: $802F48F8, $802F4908.

## Differences

- One box for touch and for shots, centred on him: 17 x 31 standing, 18 x 30 bent, 17 x 33 in the air, 16 x 38 arms up. MM10's are two each, 1-2 px
  off centre, a little smaller for touch; the bent arm's (8 x 17, 12 px before him) and the raised arms' width (34 x 12) are left out.
- A drop has one box, 8 x 8 (MM10: 10 x 10 for shots). It takes 3 plain shots (6 HP, an ordinary enemy's rule). MM10's weapon id 9 bursts one at once: not here.
- "Weapon id 10 bursts the whole shield" is here "a hit of 4 or more", the weakness chart's; he has no pick in `mm6_weak.c` yet, so it cannot happen until then.
- The white glint in a drop is pale blue (one sprite a drop instead of two).
- A thrown drop goes 8 px outside the picture (MM10: 64); nothing waits on the difference.
- MM6 steps the intro once every 4 frames while the bar fills (28 steps), so motion 1's ticks are divided by 4 and rounded: each picture is within 2 frames of MM10's
  length, the landing 8 for MM10's 8.
- With the shield he has more than 8 sprites a line: he and the drops flicker.

## Testing

`run.sh pump ROUTE pump 33 ...` with `pumphead.route`, RIGHT from 3260 to 3900; the fight starts at about 3910. `MM6_ENEMY_TRACE=1` logs his jumps and throws.
`POKE 03E5 1B` refills Mega Man (1C is one too many: the bar runs down the whole screen and takes his sprites). `POKE 03ED 00`, then a shot: the defeat.
`MM6_MM9_MODE=2` is Superhero Mode (checked in the log). Seen on screen: intro, shield, both jumps, throw, facing both ways, a drop bursting on Mega Man and
by shots, touch, defeat with the drops round him, teleport. The whole shield bursting was seen with the limit of 4 lowered to 1 for the test.
