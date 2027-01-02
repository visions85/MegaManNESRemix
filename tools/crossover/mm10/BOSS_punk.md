# Punk (MM10, special stage 2, `special10-2`, `src/mm6_b10_punk.h`)

Class 1 index $0D (table $802E7D58): record $80307598, init $800FA488, run $800FA604; states: intro $800FA714, jumps $800FAB38, wheel $800FAF00,
beaten $800FB564. Sprite set $61. Screw Crusher: made by $800FDD74, init $800FDE58, run $800FDEE4, end $800FDFF8, thrown one's state $800FE07C; set $62.
The same object is the intro's ceiling breaker ($800FE504) and its debris ($800FE2C4). Numbers of the moves: the comment above `ai_punk10`.
Nothing in his code asks for the difficulty, so Superhero Mode changes nothing.

| | |
|---|---|
| hp, touch | 28, 5; 20 frames without hits after one |
| wheel | 8, all shots bounce |
| Screw Crusher | 6, shots bounce, goes through walls |
| boxes (hurt / attack, centre above the floor) | standing 20 x 23 / 17 x 20, 11; air, throwing 16 x 34 / 14 x 31, 16; wheel 18 x 18 / a cross of 12 x 18 and 18 x 12, 12; curling 22 x 19 / 18 x 16 |
| damage class | **$10 (16)** (byte 8 of his hurt boxes), row $802EB3C8: weapon id 1 (buster) 1, id 15 **3**, all others 0 |
| block mask | $FFFF7FFD (tested at $80058624): every weapon but ids 1 and 15 bounces off, the full charge (id 2) too |
| speeds | jump -$653, hop -$400, gravity $40, dash $5C0, off the wall $80, crusher $480 |
| sounds | $87 crusher, $88 dash, $58 the wall; intro $89 shaking, $8A the ceiling breaks |

Id 15 is the Mirror Buster (weapon 66, read from the code: DLC_WEAPONS.md).

After the defeat: $800FB564 hides him, explodes him, sets bit 2 of $80510304. The room's code ($801009D0, state 3) then runs script $80309968:
music off, 180 frames, song 3 to its end, Mega Man walks to the room's middle, object class 4 index 7 is made, the common ending $802E9D08. Blade Man's
($802F2994) has the same steps, but a fixed wait for the song. When the mode byte ($805336E8 + $245C) is 3: the short script $80309A58. No op in either was
seen to give a weapon; where MM10 awards weapons was not traced.

## Differences

- MM10's intro first shakes and breaks the ceiling for 120 frames (3 x 2 cells, debris): left out. He falls in as the wheel at x 216 as in MM10, but at MM6's
  speed and without hovering while he uncurls (`mm6_en9x_fall_pic`). His pose runs while the bar fills.
- One centred box a pose, up to 4 px smaller than MM10's.
- As in MM10 a full charge and the special weapons bounce off him (`spec_class10`, `mm6_b10_enker.h`), but for the Mirror Buster. A report asked (F9 18ff65).
- The screen's shake at the wall (under 1 px) is left out. His crushers vanish at once when he is beaten.
- MM10 lets a few shots (class 1 index $0D objects, or flag 4) destroy a crusher ($800FDE10): left out.
- His choices: MM10's odds from MM6's state.

## Outside the header

`mm6_crossover.c` sets a palette read override only for a colour that differs from MM6's: 41 slot bytes + 24 colours were 65 of 64, so the last colour of
sprite row 3 was lost in MM10's stages (Blade Man's bar was grey, is white now). `mm6_enemies.c`: his x in the intro, the falling wheel's picture.

## Testing

`~/mm10-remix-test/dlc/w/run.sh punk ROUTE special10-2 26 FRAMES EVERY OUT`, `2760 RIGHT`, `3600 -`; the fight starts at about 3508. Refill with
`POKE 03E5 1B`. `MM6_ENEMY_TRACE=1` logs jumps, throws, hops, the dash's way and the wall. Sounds were not listened to; save states not tried.
