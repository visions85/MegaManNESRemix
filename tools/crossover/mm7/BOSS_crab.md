# KANIGANSU (TKanigansu): the crab of room 6

Numbers in (hex) are addresses in rm7fc.exe. See ENGINE.md for notation. Damage 1 = one bar.

## Data
Sheet `kanigansu`, cells 105x70, 5 a row. hp 540 = 54 buster hits. Box 1 (22,13,79,59), box 2 (25,13,79,59). Contact 2, during the rush 4 (464A88, back to 2 at 464DE7). Default weapon table (nothing overridden, 464838).
Placement (2208,1248), always facing left (4CDF2D). Room 6 = page (8,5): x 2048-2303, y 1120-1343, floor row 82, full of water, spike ceiling. Startx/starty below = placement. No intro, no hp meter.
It has no gravity; all heights are relative to starty.

Air bubbles (`awa`) for show: every 80 frames, in turn from (30,30) and (60,30) (4648D3-46492B).

## Steps (enemydata) and what the code does in them (table 46494C)
| step | frame, frames | state |
|---|---|---|
| 0-7 | 0-7, 6 each, loop | walk |
| 9, 10 | 8, 9, held | claw shots (low claw / raised claw) |
| 11, 12 | 10, 11 (6, then held) | bubbles |
| 13 | 15, 30 | rush: rise |
| 14 | 16, 30 | rush: wait |
| 15-17 | 17,18,19, 6 each, loop | rush: fly |
| 19 | 12, held | against the wall, recover |
| 20 | 13, held | leap back |
Frames 15-19 are the red pictures.

## Walk (464985)
Direction flag starts as "forward".
- **Player behind it** (player x > x+16): moves right 0.75 px/f, legs at double speed, stops at startx; flag = forward (464996-4649CE).
- Otherwise forward: 0.3 px/f left. When more than 48 px left of startx (about 163 frames): claw shots, step 9 (4649F2-464A02).
- Backward: 0.3 px/f right. At startx: bubbles, step 11 (464A1C-464A29).
- **At either point, if hp < 270 (half), 4 times in 5 the rush replaces the attack**, step 13 (464A47-464A6E). Never when hp >= 270.

## Claw shots (464A97), 100 frames
Timer 20, 50, 80: sound `minishot`, one shot, claw chosen each time:
- player y < crab y: step 10, shot from (x+15,y+2) at angle 150 (up left), frames 1,15 (5 each), box (3,7,28,23);
- else step 9, from (x+7,y+22) at 180 (left), frames 0,14, box (2,11,29,22).
Shot `kanitama` 32x32: 3.5 px/f, damage 4, cannot be shot, passes walls (4885C0, 488725).
Timer 100: walk, flag = backward (464B5F).

## Bubbles (464B89), 60 frames
Timer 30, 37, 44 (k = 0,1,2): big bubble from (x+16, y+18k) at angle 160+10k (464BA0-464BE1). No sound. Timer 60: walk, flag = forward.
**Big bubble** (TKaniawaB, 48872C): `kanitama` frames 2,3,4, 7 each; 2 px/f; damage 3; hp 20; box (2,2,29,29).
- Shot down: two small ones at 170 and 190 (48899C).
- SOLID at (2,2): harmless, frames 5,6 (3 each), then two small ones, each at 280 + 10*Random(4), i.e. down and to the right (488888, 4888F8).
**Small bubble** (TKaniawaS, 488A08): frames 7,8,9, 7 each; 2 px/f; damage 2; hp 10; box (10,10,21,21); SOLID at (16,16): stops, frames 10,11 (3 each), gone (488B3C).

## Rush
Start: box 3 = box 2, so **every shot is deflected**; contact 4 (464A6E-464A88).
1. Step 13, 30 frames: rises 0.4 px/f = 12 px (464C2C).
2. Step 14, 30 frames: still; sound `boost` at tick 5 (464C55).
3. Steps 15-17: 4 px/f left until SOLID at (16,35) (464C6A-464C7B).
4. Hit: box 3 off (can be hurt again), sound `boost` stops, sound `eq`, screen shakes sideways +/-1 px, 2 frames each way, for 45 frames (464C88-464CFB, 4E20D3-4E217A). v = -16.
5. Step 19 (464D05): while y < starty: x +0.5, y += v/16, v+1 (a small bounce, about 41 frames, 20 px to the right); then stands at starty. 90 frames in all from the hit.
6. Step 20 (464D6E): leap back: x +2.2 px/f, y += v/16, v from -32, +1 a frame; ends when x >= startx (about 65 frames, 33 px high): x = startx, y = starty, walk, flag = forward, contact 2.
Contact stays 4 until the end of the leap.

## When hit (464EE4)
It does not blink. Palette `pc/kanigansu.pc` runs backwards (7 frames, 2 steps): sheet colours 163 ($23 purple) and 168 ($28 yellow) become $30 white for 3 frames. No invulnerable time.

## Death (464E30, 48C258-48C3AC)
- One certain drop: r = Random(50): 0 one-up; 1-15 small hp; 16-19 big hp; 20-44 small weapon; 45-49 big weapon (460174).
- The crab becomes a harmless picture (last frame) that blinks 3 frames on, 3 off for 240 frames. At 0,25,...,200 a harmless `bomb` picture (16 frames) at (x+Random(52), y+Random(35)) with sound `d6s2`. The player can move all the time. Bubbles still flying go on.
- At 240, if the player is alive, **room 7 starts at the same spot** (48C2DF). See ENGINE.md section 11: spike ceiling becomes water, the orange liquid turns purple in 60 frames, he floats up 1 px/f through the spike shaft (pages (8,5) and (8,4)) past four mines to room 8.

## Not found
Nothing open. The exact pixel at which the rush stops depends on the 4 px step (x about 2044-2047).
