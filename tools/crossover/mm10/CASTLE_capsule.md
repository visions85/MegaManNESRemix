# Wily's capsule (Wily 5, page 18)

Code: `src/mm6_c10_capsule.h`. Addresses are main.dol's (USA, WiiWare). Speeds 8.8 px a frame; y here = MM10's + 16. [ ] = MM10's Hard, here
Superhero Mode. Easy (one volley, a third move that only changes place) is left out.

| What | MM10 |
|---|---|
| Object | class 1 index $11, record $8030C8F8, init $80110848, run $80110ACC (the manager: states $8030C920, moves $8030C930); it makes both capsules ($80111128) |
| Capsules | record $8030C9C0, init $80111624, run $80111820, states $8030C9E8, motions $8030CA88, set $73: 0-4 real, 5-10 copy, 17-19 fading, 20 Wily |
| Balls | class $1E: init $80112A64, run $80112B68, end $80113D98, states $8030CB60 |
| Energy, touch | 28 hits; 5 ($8030CA10 real, $8030CA40 copy); balls 3, large and dropped 4 |
| Places | 3 x 3: x 48 / 128 / 208, y 64 / 112 / 160 ($8030CAA8); the sides: x 24 / 232, y 112 ($8030CAF0) |

- **Start** ($80111A10): real one at x 48, copy at x 208, y 144; 12 frames fading in, 30 waving, bar, both vanish.
- **Round** ($80110BF4, $80110C8C): both gone, 60 frames, one of two moves by chance, at most twice running ($8030C970). They appear (12 frames),
  40 frames later the attacker attacks. The real one first, then in turns. After it at least 40 frames, then they vanish.
- **Volley** ($80110E6C, $80111F60, two different places of nine): five balls in a half ring ($80112CCC, $200 for 17 frames, 20 still), the real one
  laughs when the copy attacks, both vanish, then the balls fly at Mega Man one by one ($80112DE4: $500, 20 [10] frames apart, $8067B3F0) up to 6 px
  from the edge; 2 [3] times. Then ($80110FB8, $801124E8, $80113254) both appear at the sides; after 30 frames the balls fly into the other one.
- **Large ball** ($80110F18, $801121E8, $801135B8, at the sides): down, across, up into the other one, $4C0 [$500]; thrown by the real one it turns
  48 px over the floor, by the copy in the floor. Then ($801137BC) 10 frames, and it sweeps the room at $480 [$500], 1-3 [2-4] times, dropping
  balls ($80113BEC) at x 56 104 152 200 or 80 128 176 in turns ($8030CB80), and at each edge.
- **Copy** ($80111348): takes every shot, no damage; whirls for 44 frames and answers with a pellet ($700) at Mega Man.
- **Defeat** ($80112644): the copy bursts; 120 frames with an explosion every 15; Wily flies up at $300; over the top: the stage ends.
- **Weakness:** class byte $0E, its row of $802EAEA0 at $802EB318: buster 1, full charge 3, Chill Spike 2, all else 0 (mask $FFFFBF99: it bounces off).
  Here the same for MM10's weapons; the other games' do their own damage (no pick in the weakness chart yet).

## Here
- Capsules: background, new every frame (`capsule10_draw`, up to 79 of 174 free tiles). Page 18's two free palette rows are white / orange / red
  and white / cream / red; the copy's grey is colour 1 of the floor's row, which no tile of the page uses. Sprites: balls, pellet, Wily.
- **Differences:** before the Earth, a 16 x 16 cell with a capsule in it has the Earth in that cell's colours, or the capsule's arms in black; one box (41 x 41)
  for touching and being hit (MM10: 38 x 39 and 41 x 41); a hit shows as a white flash of 20 frames (length as for the Robot Masters, not decoded for him);
  the pellet's damage, 2, is the Fort's; random numbers are MM6's; Ice Slasher freezes nothing here.
- QA: `MM6_CAP10_MOVE=0` only volleys, `1` only the large ball. `MM6_ENEMY_TRACE=1`: moves, places, hits.

## Low gravity (not built)
Stage $0D's own code, $8010A69C (record $8030BE68, entry $0D of the stage table $802EA328, read at $8004B758), sets Mega Man's gravity to 40 %
($80074E40 with $28: his +$126) every time it runs, without looking at the page. $80072540 (in the air; the fall: $8007265C) takes $40 x percent / 100: **$19 instead of
$40 a frame**, jumps about 2.56 times as high. Take-off speed and the fall's cap ($700) have no part in it. The capsule sets the same 40 % itself
($80110A5C, $80110B68), but only in stage $13. No compare with $0D has to do with gravity.
