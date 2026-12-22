# Nitro Man's stage (st07): enemies and gimmicks

Code: `src/mm6_e10_nitro.h`; each AI's comment has the routine addresses and numbers (Normal). HP: ours, one buster shot = 1.

| id, name | what it does | set | class record | HP | differences |
|---|---|---|---|---|---|
| 01021900 / 01 HELIMET | flying Met, up and down / across round its place; shut: shots bounce; opens at each end, three bullets | $39 | $803006D0 | 1 | one box for shell and body (cy 3) |
| 01021500 TIERED_ZAKO | two robots, one on the other; each goes on alone (the lower faster, the upper flies off and shoots) | $33 | $802F90D8 | 3, upper 1 | aimed bullet by Mega Man's place, not MM10's 256 angles |
| 01020000 BACK_MG_JOE | shield soldier: 2 x 3 bullets, jumps; 4 shots in 19 frames knock his shield off | $02 | $802E8D08 | 6 | a shot on the shield is used up, not thrown back; "Mega Man jumps" = no floor under him; his stun by one weapon is left out |
| 01021601 PUSH_ZAKO | charges with its shield (up to 31 px; its head is open), goes back to its post, turns | $35 | $802F94E0 | 6 | as above; its walk back plays the walk backwards; knocked back it resumes with the 20 frames' wait |
| 01050908-0F, 10-17, 18-1F COUNT_BOMB (also Chill Man's stage) | block that counts down from n once touched, 32 x 32 burst (4) | $21 | $802F6348 | - | the ones on walls start at a touch from any side |
| 04050C00-07 SMALL_CAR / BIG_CAR | the four roads' buses and trucks, signs, traffic lights | $2C | $802F77C8 | - | see below |

## Traffic
`tick_nitro` runs the road the camera is on (pages 4-7, 9-12, 14-17, 18-22), so the placements themselves do nothing. Cars are up to
96 x 64, more than sprites can show: they, the lights and the signs are drawn into the background each frame (`nit_scene`),
in BG row 1 (free in these rooms) and row 2's blue-green; free pattern tiles hold them and go back when the road is left.

- In 16 px cells round a car the road's two dark lines are black (row 1 has white, orange and the light's colour).
- At the picture's left edge a car, light or sign is cut off up to 16 px early (that column of the nametable is also the right one).
  Walking left, a cell at the right edge can have wrong colours for a frame.
- The car orange is NES $17 by `mm6_select_mm9_color`, as every MM10 colour.
- Any contact with the front counts as a crash, also while Mega Man blinks. The horn's range up and down (128 px) is a guess.
- As the room scrolls away up or down, a car or light still in it takes the next room's colours for a moment.
