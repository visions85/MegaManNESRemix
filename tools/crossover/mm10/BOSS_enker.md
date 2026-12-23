# Enker (special stage 1, st0e; crossover stage `MM6X_X9_MM10 + 13`, page 30)

Code: `src/mm6_b10_enker.h` (`ai_enker10`). Class 1 index $0C, set $63, spawned by the room script $80307A40 (`010C0000`, x 2768, y 5296).

## What he does
Mega Man falls into the room through the hatch. Enker drops from the top at x 208, stands 15 frames, lifts his lance for 80 (flashing from the 20th), his bar fills.
Each round: 5 frames facing the room's middle, then one of five choices ($8067DC68), never the one before:

| Choice | Moves |
|---|---|
| 0 | hop (48 px high) to the middle, hop to the far side |
| 1 | one leap (56 px) to the far side |
| 2 | dash at $300 to the far side; brakes 40 px before the wall |
| 3 | hop to the middle, dash |
| 4 | hop to the middle, lance and wave towards Mega Man, then dash or hop (1 : 1) |

After each: lance up for 96 / 64 / 32 frames (3 / 5 / 8 of 16), four shots end it; then always one wave, then 30 frames' rest (48 on Easy and Hard).
While the lance is up, plain shots that fly at him turn to its tip at $400. Wave by shots taken: 0-1 small ($380, 2 damage), 2-3 middle ($400, 4), 4 large ($580, 8).
Touch: 5. 28 hits, 1 each.

## Records and addresses
- Record $80307750: init $800FB88C, run $800FBA08, hit callback $800FB7E4, terrain $800FB6E8, end state $800FCD58. States ($80307780): intro $800FBB08,
  choice $800FBDE8, hop $800FBFC4, leap $800FC330, dash $800FC514, lance $800FC730, wave $800FCAC0.
- Wave: class 3 index $18, record $80307980 (init $800FD1B8, run $800FD3F0), damage $8067DC7C, speed $80307A30. The lance's magnet: $800FCFA4, $800FD060.
- Hit data $80307930: class byte 15, damage row $802EB370; deflect mask $FFFD3FFD: weapon ids 1, 14, 15 and 17 get through, all others bounce. The row comes from
  byte 8 of his hurt boxes. Row: `1 0 0 0 0 0 0 0 0 0 0 0 0 0 1 0 3 0 0 0 0 0` (ids 1-22; a 0 that gets through counts 1, $80058434). Id 17 also fills the lance at once
  ($800FB860). What ids 15 and 17 are was not found out.
- Sounds: $84 small and middle wave, $85 large, $86 a shot taken, $34 the bar.
- After the defeat: $800FCD58 stops track $0E, ring explosion, sets bit 1 at $8050FFD0 + $129 and + $334. The stage ($800FD910) then runs script $80307B48 ($80307A60 in
  mode 3): 180 frames, track 3, Mega Man walks to x 2688, an object `04070000` ($80307A50) appears, 180 frames, then script $802E9D08. What that object is: not found out.

## Colours
Row 2 black / gold / white, row 3 black / blue / white. MM10 has five pictures for the flash (7-11, 6 frames each); here picture 8 with those five pictures' colours
in the two rows (`enker_colours10`). Row 3's black never changes, because the energy bar uses it.

## Differences from MM10
- The flash as above; skin, cream and light blues are rounded to the two rows.
- One class per box: while a shot that must bounce is within 48 px of him, plain shots bounce too.
- MM10's extra box that takes shots during his 20 invulnerable frames is not made; those shots are counted all the same.
- Landings are up to 4 px past MM10's targets (124 / 131 for 128): his speed starts from the wall stop at 44 / 212.
- Superhero Mode uses Hard's rest (48). Other games' weapons all bounce. Ids 15 and 17 are weapons 66 and 68 (DLC_WEAPONS.md): 1 and 3 damage.
- After the defeat: 180 frames, then the fade to the rematch page (`mm6_spec10_boss_down`), no walk to the middle, no object.

## How to test
`~/mm10-remix-test/dlc/w/run.sh enker ROUTE special10-1 29 FRAMES EVERY OUT`, route: the head, `2770 LEFT`, `2900 -`. He starts at about 3050, the first choice is at
about 3300. `POKE 03E5 1B` refills Mega Man, `POKE 03ED 01` leaves him one hit or two. `MM6_BASS=1` for Bass, `MM6_WPN_MM10=1 MM6_WPN_EQUIP=58` for a weapon that bounces.
Faster: `--save-state 3300:FILE` once, then `--load-state FILE` (the frame numbers go on). `MM6_ENEMY_TRACE=1`: choices, moves, jumps, shots pulled and taken, waves.
