# Pump Man (MM10 stage 2's Robot Master)

Code: `src/mm6_b10_pump.h` (the fight's numbers are in the comment above `ai_pump10`). Class 1 index 1, sprite set $1A. Normal; Superhero Mode
here plays MM10's Hard (column 3). Class byte **3** (hit data byte 8), so his row of the damage table $802EAEA0 is
`1 3 1 1 1 1 1 2 1 5 1 1 1 1 2 2 1 2 5 6 1 2` (weapon ids 1-22): of the Robot Masters' weapons id 10 is his weakness (5); id 8 does 2.
Ids 19 (5) and 20 (6) are not identified (19 does 5 to every boss).

| What | Address |
|---|---|
| record, init, run | $802F4960, $800AC448, $800AC5FC |
| states: check (table at record + $18), run (+ $30) | intro - / $800AC6EC, state 1 - / $800AC9A0, shield $800AC9E8 / $800ACA14, jumps $800ACCE4 / $800ACD60, throw $800AD290 / $800AD310, wave (Hard) $800AD618 / $800AD644 |
| his hit reaction (all drops burst on weapon id 10) | $800AC3CC |
| times by difficulty | $80679744-$80679774 (bytes; r13 - $74FC on) |
| jumps: how many / how far and high | $802F4C08 / $802F4BB8 |
| hit boxes: stand, bent, jump, arms up | $802F49D8, $802F4A38, $802F4AF8, $802F4A98 |
| a drop: made, init, run, end | $800AB4A0, $800AB580, $800AB66C, $800ABBF4; boxes $802F4888, numbers $802F48B8-$802F48F0 |

Pictures: 0 stand, 1 bent, 4-6 as a pump, 16-19 the wave, 2 / 3 pumping, 7 in the air, 8 landing, 9 arms up, 10-12 and 4 intro, 13 / 14 drop, 15 its burst.
Colours: row 2 black, blue, pale blue; row 3 (and his bar) black, cyan, white; face in row 1. His blue 2039EE is NES $12, which this
program shows purple; $11 is nearer (as Fake Man's, `set_colours`).

Sounds: $40 `SE_EM_W_SHIELD_OP` at the first drop (Easy $9F), $41 `SE_EM_W_SHIELD_ST` at the throw; MM9's shot without MM10's archive.

## Hard: the wave

Difficulty 3 is Hard (the menu's table $8067B6F0 is 0, 1, 3; 2 is never chosen), so Superhero Mode plays the fourth column: 1 / 2 / 3 jumps in 6 / 8 / 2 of 16, near
jumps 48 px high, 8 frames before a far one, the kinds at random, and state 5 after a round of fewer than three jumps (and its throw).
The wave is class 4 index 7 (made $800ABCC0, init $800ABD8C, run $800ABE64, its states $800ABF90 out / $800AC080 back, boxes $802F4930, speeds $802F48F8 / $802F4908,
sound $A0 `SE_EM_PUMPSLUGGER`, stopped when it is in). Its way back from the wall hangs on +$CC, which no code sets in that case: the last user of the
object leaves it, mostly one of his drops (its angle, so not 0: level). Level is what is here; an arc now and then is possible in MM10.

## Differences

- One box for touch and for shots, centred on him: 17 x 31 standing, 18 x 30 bent, 17 x 33 in the air, 16 x 38 arms up, 20 x 24 as a pump. MM10's are two each, 1-2 px
  off centre, a little smaller for touch; the bent arm's (8 x 17, 12 px before him) and the raised arms' width (34 x 12), and the pump's spout (22 x 8) are left out.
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
`MM6_MM9_MODE=2` is Superhero Mode (checked in the log). Seen on screen: intro, shield, both jumps, throw, facing both ways, drops hurting Mega Man and going on, a drop bursting
by shots, touch, defeat with the drops round him, teleport. The whole shield bursting was seen with the limit of 4 lowered to 1 for the test.
The wave, in Superhero Mode: after the throw and right after the jumps (`POKE 03A0+slot 00` takes his drops away), both ways, back from the wall and from Mega Man
(`POKE 0486 C8` just before it puts Mega Man at a distance), a shot bouncing off it, 8 damage, defeat with it out. Not seen in MM10 itself: all from the code.
