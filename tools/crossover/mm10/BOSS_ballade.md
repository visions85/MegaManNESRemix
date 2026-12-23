# Ballade (special stage 3, MM10's DLC)

Code `src/mm6_b10_ballade.h` (`T_BALLADE10`, `T_BALBOMB10`), stage MM6X_X9_MM10 + 15 (special10-3, map st10), room page 24, last restart page 23.
Decoded from MM10's DOL: class 1 index $0E, record $803086A8, init $800FE944, run $800FEAC8, end $800FF764. Sprite set $64, bomb set $65.

## Fight
| Step | MM10 | What he does |
|---|---|---|
| Intro | $800FEB98 | falls $40 a frame in the jump picture, poses, the bar fills. MM6's intro object does it here |
| Stand | $800FEE68 | 13 frames, turns to Mega Man, then the next move |
| Jumps | $800FEFD8 | 2-4 of them: 3 frames, lays a bomb (not within 16 px of a live one of this round), up at $6A2, gravity $40, vx = half the distance / 26; 3 frames after landing. Then the run |
| Run | $800FF3CC | $380 to the wall, then the throw. If he hurts Mega Man he stops and jumps again |
| Throw | $800FF590 | 11 frames, 5 with his arm out, the bomb, waits until it has gone off, 9 frames. Then the jumps |

- Looks: 1 in 8 he has pictures 8-15 (horns up) instead of 0-7, chosen in the init and kept all fight. He does **not** change form in the fight.
- Difficulty: nothing differs between Normal and Hard; Easy only throws slower ($300).
- 28 hp, contact 4. Boxes (hurt / touch): stand and run 16x30 / 14x29, jump 14x28 / 12x26, throw 13x25 / 11x24. One box a pose here, between the two.
- QA: `MM6_BALLADE_FORM=1` or `2` forces the look.

## Bombs (class 3 index $1A, record $80308890, init $800FF954, run $800FFB14, blast $800FFB78)
- 1 hp, touch 5. Blast 32x32, 5 damage, 8 frames, however it is set off. A shot sets off either kind. All vanish when he is beaten.
- Laid ($800FFD58): 8 px over the floor; 115 frames or Mega Man's touch, then blinks 75 frames (every 6, under 45 left every 4, under 10 every 2), then goes off.
- Thrown ($800FFE94): 16 px ahead, 12 up, level at $4C0; goes off at Mega Man or at a wall.
- Class 3 index $19 (record $803085A8) is not his: its sets are $61 / $62, Punk's.

## Damage
Class byte $11 (17), from his hit data ($80308708, byte 8), not from a `$80089948` call. Row $802EB420: weapon id 1 (buster) 1, id 16 3, all others 0.
Mask +$C = $FFFEFFFD: every weapon but ids 1 and 16 bounces off. Id 16 is the Screw Crusher (weapon 67, DLC_WEAPONS.md): 3 damage.
His bomb deflects weapon id 4 only.

## After the defeat ($800FF764)
Stops effect 14, big explosion ($80037A18) 13 px over his feet, flag $80510304 |= 2 (then cleared), byte $805100F9 |= 2, state 4. No weapon and no other flag is set
in his own code. What the stage script does next was not traced.

## The floor (BOMB_LAND, class 5 index $15)
His bombs never reach it. They are enemy attacks (group 1), which the pair table ($80057BB8 on) tests only against hurt boxes of groups 0 and 2; BOMB_LAND has
an attack box only ($8030AB58) and its callback $80107788 answers owner class 1. None is spawned in his room: the four yellow cells in its floor are plain solid terrain.

## Sounds
Lay $8B, throw $8C, blast $A6 (`SE10_EM_BALLADE_*`, names ours).

## Edits outside the header
- `mm6_music10.h`: the three ids. `mm6_enemies9x.c`: the header is included in the E10_MAPS list too (the bomb's colour order).
- `mm6_enemies.c`, `mm6_enemies9x.h`: `mm6_en10x_intro_form`: his other look in MM6's intro object.
- `mm6_crossover.c`: palette read overrides only where the byte differs. The table (64) was one short in the DLC stages, so the last boss colour stayed $00 (white shown as grey).

## Differences from MM10
- The intro is MM6's (its timing and landing). The pose's first picture lasts 4 frames.
- The blinking bomb is drawn in sprite row 1: cream with white, MM10's is all white.
- Blast picture: the engine's burst. One box for hurt and touch.

## Testing
Restart on page 23, `RIGHT` from 2760, `-` at 3600. Seen (2026-12-23): intro in both looks, jumps with laid bombs, blink, blast, run (also stopped by
Mega Man), throw, both sides, touch 4, blast 5, bombs shot, defeat with a live bomb (it vanishes), teleport out; Superhero Mode played. A buster shot takes 1;
the last hit is the one at 0 hp (the bar's rule for every boss here).
