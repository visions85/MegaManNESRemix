# Strike Man (MM10, stage st06, `src/mm6_b10_strike.h`)

Class 1 index $0C: record $802F7190, init $800C2F74, run $800C3148 (states from $802F71C0: intro $800C3238, look $800C34E8, hop throw
$800C371C, leap throw $800C3A78, spin $800C3E64, rest $800C4890, ball $800C49B4; a check before the ball's step $800C4944). Sprite set $2B.
His balls: class 1 index $0D, spawner $800C51F0, init $800C5480, run $800C5768, move $800C5980, terrain $800C5360, end $800C5FD4, hit
$800C52A4. Numbers: the comment above `ai_strike10`; tables $802F7404-$802F755F, $80679AFC-$80679B2C (four columns by difficulty: 0 Easy, 1 Normal, 3 Hard; 2 is never chosen).

| | |
|---|---|
| hp, touch | 28, 4; 20 frames without hits after one |
| damage class | **7** (byte 8 of his hurt boxes): MM10's table gives weapon id 3, Triple Blade, 4, the buster 1, a full charge 3. Not in the weakness chart yet: Triple Blade does 1 here |
| boxes (centre from the floor, size) | standing 11, 22 x 22; throwing 12, 23 x 23; hop 14, 20 x 24; ball 10, 19 x 19 (shots bounce); ball thrown 11 x 10 |
| ball's damage | 2, then 3, 4, 5, 6, 7 after each bounce |
| speeds | thrown $480 (Easy $3C0, Hard $500), 45 degrees = 181/256 of it on each axis |
| bounces | 5 (Easy 4, Hard 6), the spin's 5 |
| colours | rows 2 / 3 = black, red, orange / black, pink, magenta; white is row 1's |
| sounds | $52 throw, $53 he bounces, $48 a ball bounces, $A1 spin, $A2 dizzy |

Superhero Mode plays MM10's Hard (difficulty 3, column 3); only Hard has the spin (pictures 11-16).

## Differences

- One box a pose, centred 11 px above his feet (in the air 20 x 26, MM10: two boxes; the spin 40 x 20, MM10: 46 x 8 and 15 x 13); MM10's
  attack boxes are 3-4 px smaller than the ones shots hit.
- His intro's pose is stepped every fourth frame by MM6, so it has a quarter of MM10's ticks, and runs while the bar fills (MM10: before).
- $800C4EE4 (a third landing: vy -$480) is there but not reached: he uncurls first, in MM10 too.
- His choices: MM10's odds from MM6's state mixed with a byte of his own.
- A Triple Blade that ends a ball flies on; in MM10 not checked.

## Testing

`~/mm10-remix-test/b10/run.sh strike ROUTE strike 24 FRAMES EVERY OUT`; he starts at about 3320. Refill Mega Man with `POKE 03E5 1B` ($1C draws a black
column under his bar). `MM6_MM9_MODE=2` for the spin, `MM6_WPN_MM10=1 MM6_WPN_EQUIP=58` for Triple Blade. `MM6_ENEMY_TRACE=1`: moves, throws, bounces, aims, cuts.
