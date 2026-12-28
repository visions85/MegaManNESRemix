# BURST MAN (TBurstMan, room 15)

Numbers in (hex) are addresses in rm7fc.exe. See ENGINE.md for notation. Damage 1 = one bar. "Frame" = 48x48 cell of `burstman`, 6 a row.
Attack bubbles and bombs are from sheet `dwrap` (32x32, 5 a row).

## Data
The animation list for `burstman` in enemydata is NOT used: the constructor replaces it (46560D-46567F). The frames below are the constructor's.
hp 280 = 28 bars. Box 1 = box 2 = (16,12,31,43); box 2 is off until the fight starts (46520D, 465AC0). **Contact 4** (4651D9). No other touch damage: **the only thing of his that hurts besides his body is the bomb blast (3)**.
Room: page (18,2), x 4608-4863, y 448-671; floor row 39 (y 624), **spikes on the whole ceiling** (row 29, lower edge y 480), bumpers on both side walls (ENGINE.md section 8), back wall glows. No water in the room.
Placement (4784,672), facing left. Standing y = 581 (floor cell - 43).
Walls (465EB5): SOLID at (40,16) or (8,16) stops him. No gravity except in the jump.

**When hit** (46533C, 464F44): 60 frames invulnerable. During these he shows in turn 3 frames himself, 3 frames the 32x32 white burst `damage` in his middle, 3 frames nothing. No other reaction: no stagger, the attack goes on. **No special behaviour on a weakness.** Shots that arrive in this time are used up without effect.

## Weapon table (46557C-4655F9; entries not set there = default 459AB0)
| weapon | damage of 280 | weapon | damage |
|---|---|---|---|
| buster (0) | 10 (default) | Scorch Wheel (8) | **40** |
| half charge (1) | 10 (default) | Slash Claw (9) | 10 |
| full charge (2) | 20 (default) | Noise Crush (10) | 10 |
| **Freeze Cracker (3)** | **40** | Noise Crush charged (11) | 20 |
| its splinters (4) | 30 | Danger Wrap bubble (12) and blast/mine (13) | 0, deflected |
| Thunder Bolt (5) | 10 | Wild Coil (14), charged (15) | 10, 10 |
| its split bolts (6) | 10 | Super Arm rock (16) | 0, the rock breaks (46581C) |
| Junk Shield (7) | 10 (default) | Beat (17) | 40 (default) |

## Intro (46586F)
1. 60 frames: player loses control; if running or sliding he stops, in the air he drifts on 0.5 px/f. At frame 59 music `boss1`.
2. Rises **through the floor** inside a bubble, 1 px/f for 192 px, to y 480, just under the spikes. Sways 0.25 px/f left for 30 frames, right for 30 (common frame counter). Frames 18,19,20, 10 each.
3. Bubble bursts: sound `bubble`, frame 21 (burst ring) drawn over him for 8 frames; he falls, frame 16: y += v/4, v+1 up to 28.
4. Lands (SOLID at (24,43)): sound `etyakuti`, frame 15 for 18 frames.
5. Pose: frames 0 (60), 1 (6), 2 (6), 3 (3), 4 (held). The hp meter shows from the start of the pose (465A56).
6. On frame 4 the meter fills: +10 hp every 3 frames = 84 frames, looped sound `hprecover`. Then control returns and the fight starts.

## Attack cycle
```
WAIT -> 50%: WRAP -> JUMP -> WAIT
     -> 50%: SIDE BUBBLES -> RISING BUBBLES -> WRAP -> JUMP -> WAIT
```
**WAIT** (465B17): 60 frames, frame 0, always turns to the player. Then Random(100) < 50: WRAP, else SIDE BUBBLES.

**WRAP** (465B7F), about 262 frames: frame 0 (1), then three times: frame 10 for 60 frames, frame 11 for 10 frames. At the first frame of frame 11 he turns to the player and fires a danger wrap from (x-7,y+12) looking left or (x+24,y+12) looking right. After the third, frame 10 for 51 frames, then JUMP. No firing sound.

**JUMP** (465C37): crouch frame 15 for 11 frames; jump frame 16: v = -26, y += v/4, v+1 up to 28 (88 px high, about 53 frames), 0.75 px/f in the direction he faced at the last shot (about 40 px); lands, `etyakuti`, frame 15 for 11 frames; WAIT.

**SIDE BUBBLES** (465D89): frames 0 (1), 12 (6), 13 (6), 14 held. Counting from frame 14: at 30, 35, 40 (k=0,1,2) one side bubble from (x-8 left / x+24 right, y+14k-4); at 80 RISING BUBBLES.

**RISING BUBBLES** (465E2F): frames 0 (1), 6 (6), 7 (6), then 8 and 9 in turn, 10 each. Each time the common frame counter is divisible by 50: one rising bubble at (**player's x**, y+28). After the 4th at once WRAP, facing the player. Lasts 151-200 frames.

## Danger wrap (TDangerWrap, 488BA8, 488CD8, 488E84)
`dwrap` frames 0,1,0,2, 10 each. Harmless to touch: it **catches**. hp 280 (default weapon table), box 2 = catching box (7,8,23,24).
- Flies 0.6 px/f; y = start y - 16*sin(a), a grows 2.5 degrees a frame (0.0436332313 rad), so 144 frames a wave, first upwards.
- Starts to rise when it touches a wall (SOLID at (7,8) / (23,8)), or when it has reached the player (its x at or past his x) **and** is in the lower half of its wave (sin < 0) (488D50-488D70).
- Rising: y += v/8, v from 0, -1 a frame, to -16 = 2 px/f; keeps its sideways speed.
- SOLID at (15,8) while rising: sound `bubble`, burst picture (`kanitama` frame 11, 4 frames), and a bomb drops from the same (x,y).
- Touching the player from any side, if no big bubble exists: it disappears and he is caught.

## Big bubble round the player (TDangerBubble, 4891BC, 4892E0)
`burstman` frame 23, 48x48, at (player x-8, player y-4). hp 80.
- Each frame the player is put at (bubble x+8, bubble y). Air state ends after 6 frames, slide after 10; he stands in it and can still shoot.
- Moves 0.2 px/f in the wrap's direction (walls at (6,24),(41,24)) and rises: y += v/16, v from 0, -1 a frame, to -32 = 2 px/f. From the floor to the spikes takes about 75 frames.
- **Breaking free:** each new press of up, down, left, right or jump = -5 hp (16 presses) (489466-4894BC). His own shots also hit it (box 2 = whole bubble): buster 10 each, 8 shots.
- Broken: sound `bubble`, a bomb drops from (x+8,y+8), the player's vy = 0 and he falls (489598).
- Reaches the ceiling (SOLID at (24,8)): bursts the same way (4894D4), but the player's head is in the spikes by then: death, unless he is still invulnerable.
- No damage of its own.

## Bomb (TDangerBomb, 488FF8, 4890A4)
Frame 3. Falls: y += v/4, v+1 up to 28; rests when SOLID at (15,19) (y = cell top - 19). Harmless and cannot be shot. From frame 61 on it blinks between frames 3 and 4 every 5 frames. **120 frames after it appeared: blast** `bomb` 64x64 at (x-16,y-16), box (11,11,53,53), 16 frames, **damage 3**, sound `d6s2`.

## Side bubble (TYokoAwa, 489678, 48977C)
Frames 5,6, 10 each. 0.75 px/f. hp 20 (2 buster hits). Box (8,8,23,23). No damage: touching it **pushes** the player away from it with push = +/-36 (4.5 px/f fading to 0, about 83 px), renewed as long as they touch; to the right if player x > bubble x, else left (489808). Bursts at SOLID (16,16), burst picture, no sound. Point of it: it shoves him into the bumpers, the bumper throws him up to the spikes.

## Rising bubble (TTateAwa, 489840, 489934)
Frame 7 for 30 frames at the floor, then frame 8, rising 1.5 px/f. **A platform:** top edge at y+10, x 8-23. A player on it is carried up (frame 9 while stood on). Otherwise passes through him (489A18-489A20). Cannot be shot, no damage. SOLID at (15,1): frame 10 for 6 frames, then burst picture and sound `bubble`. Danger: it carries him into the spikes.

## Death
As every boss (465388): see ENGINE.md section 15; all his bubbles, bombs and blasts vanish at once (465426). Gives weapon 7 = Danger Wrap (465550).

## Not found / remarks
- No rising water and no floor spikes exist in his room, only the spike ceiling.
- `turanattori` etc. in enemydata are other enemies; `image/burstman` cells 5 and 17 are empty.
