# Commando Man (the boss)

Code: `src/mm6_b10_commando.h` (`ai_commando10`, `ai_combomb10`; numbers and addresses in the comments). Room: the stage's last page (36);
restart page 35.

| | MM10 |
|---|---|
| Record, init, run | $802F5220, $800B298C, $800B2B1C; sprite set $22; class byte 5 (hurt boxes $802F52A8) |
| Intro | $800B2BD8: fall, crouch 4 + 5 frames, motion 1 (12 + 31), motion 0 |
| Fight | $800B2FA8 (turn, pick, 30 frames, move); pick $800B2868; moves 0-2 $800B3158, move 3 $800B384C |
| Tables | way and height $802F5278, jump frames $806797E8, rests $806797F0 / $80679800 / $80679804, pictures $806797F8 |
| Bombs | class 2 index $0A: $800B3F44, run $800B41F8, set $23; flight $800B43C4, burst $800B4978, flame $800B466C, on Mega Man $800B4B48 |
| Stun | $80074F54 sets it, $8006A270 is Mega Man's state: $45 frames |

| Move | Odds of 16 (Hard) | |
|---|---|---|
| hop | 6 (4) | 48 px, 64 high; a bomb from the top; 20 frames' rest |
| leap | 6 (4) | 80 px, 96 high; stops, a bomb after 10 frames, drops; shaking 20 frames, stun in the first 12; 48 rest |
| shot | 4 (2) | a bomb straight ahead that never turns |
| punch | 0 (6) | Hard only: a jump, then a flame along the floor to the wall; the leap's shaking and stun; 60 rest |

Never the same move a third time running. Bombs fly at $300 (the shot's $240, Hard $300), have 1 hp, turn down within 24 px of Mega Man's x, burst
on walls and floor into flames that go both ways along it (10 counted), and blow up on Mega Man. Contact 4, bombs and flames 5.

**Difficulty**: MM10's menu writes 0 Easy, 1 Normal, **3 Hard** (table $8067B6F0, written at $801322C4); 2 is not one of the menu's. Superhero Mode
here takes the entries for 3.

Colours: row 2 black, green, white; row 3 black, yellow and the bombs' red, which is in the next set's palette (`16 + c` in `k_master`'s
rows, `set_colours`). The bombs are a kind of their own (`k_mate10`); their black, white and cream are row 1's (`k_map10`). His pictures are
22-33 sprites, 6-11 a line, so parts of him, Mega Man and the bombs beside him flicker (every other frame).

Differences: one hit box a pose in place of MM10's two or three (his hurt and contact boxes are nearly the same); no shaking or landing
effect in the intro (MM6's); no puff when a bomb turns or is burst; Mega Man keeps standing while stunned (as with Concrete Man) instead of
MM10's stunned picture; the random numbers are made from the engine's, the frame and the places of both (same odds).

Stage RAM: bytes 9-14. 0-8 are written every frame by the stage's own tick.

Test: `~/mm10-remix-test/b10/run.sh commando ROUTE commando 35 6000 2 OUT`; `MM6_ENEMY_TRACE=1` prints `[master] commando: ...`;
`MM6_MM9_MODE=2` for the punch. The fight starts at about frame 3323.
