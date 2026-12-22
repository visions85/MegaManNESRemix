# Nitro Man (Robot Master of MM10's stage 7)

Code: `src/mm6_b10_nitro.h` (`ai_nitro10`, `ai_niwheel10`); all numbers are in the comment above `ai_nitro10`. Decoded from the DOL.

- Record $80303A90 (init $800E8B58, run $800E8D04; states $80303AE0: intro $800E8E14, bike $800E9464, wheels $800EA160, stopped by the
  Chill Spike $800EA424; choice $800EA6D4). Sprite set $43 (motions 0-14), sounds $54 / $55 (drives off / brakes), $49 (wheels).
- Wheel Cutter record $80303A20 (spawn $800E7CC8, state $800E8134), set $44, sound $56 when it starts to roll. Variant 0 of the same class is the
  dust behind the bike ($800E8068, set $43 motion 14).
- Tables by difficulty (byte 0 Easy, 1 Normal, 2 never chosen, **3 Hard**: menu table $8067B6F0): speed $80303C48, faster $80303C58, braking $80303C68, turns $80303CA0 (16 each), wheels' top
  speed $80303A70, faster $80303A80; the choice's tables $80303D18 / 28 / 38 (near, middle, far).
- Hit data: himself 14 x 24, damage 4; bike 19 x 26, braking 18 x 23, on the back wheel two boxes 20 x 29, 5; wheel 14 x 14 (hurts in
  10 x 10), 4, HP 1. 20 frames without hits after one.
- **Class byte 8** (his hurt boxes' byte 8). Row $802EB108 of the damage table: buster 1, full charge 3, id 6 **5**, ids 8 and 10 2, the other
  Robot Master weapons 1.
- Colours: rows 2 / 3 = black, red, white / black, grey, white (the wheels' and the bar's too); cream is MM6's skin (row 1).

Superhero Mode plays MM10's Hard (the tables' last column): $600 with $70 a frame up and down, 2-4 turns (4 / 8 / 4 in 16), wheels up to $480
with $30 a frame. His code tests the difficulty only for Easy, so no move is Hard's own. Random choices mix in the frame, both positions and HPs
(MM6's plain numbers repeat from run to run); the odds are MM10's.

## Differences

- The entrance: MM10's drives in from the left edge and brakes; MM6's intro lets him fall, so he falls on his bike, lands, gets off and does his motion 1.
  MM6 steps that animation once in 4 frames (while the bar fills, 28 steps in all), so its times in `k_master` are MM10's / 4.
- One box for shots and touch (MM6): the wheel's is 12 x 12, the back-wheel ride's 20 x 28; the last wheel picture's box is not 5 px lower.
- MM10's reaction to the Chill Spike (30 frames stopped, state 3) and the 36 frames without hits some weapons give are left out. Easy too.
- The room's side columns are walls for the wheels up to the top (the shutter's cells are open in the map).

## Testing

`--mm2-stage nitro --mm2-checkpoint 2410:30`, right through the doors from frame 2600, the fight from about 3330. `MM6_ENEMY_TRACE=1` logs his moves,
turns and each wheel ("[master] wheel 2 climbs at 233"). `POKE 03E5 1B` refills Mega Man, `POKE 03ED 01` for the defeat; `POKE 048E 28` during the bar puts him on the
left. `MM6_MM9_MODE=2`: Superhero.
