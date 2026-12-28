# ENEMIES of Burst Man's stage

Numbers in (hex) are addresses in rm7fc.exe; figures without an address in the "Data" lines come from `enemydata` (decoded text). See ENGINE.md for animation notation ("step k" = 0-based list index, "frame" = sheet cell), boxes, damage and the default weapon table.
hp is given as hp / buster hits. Damage 1 = one bar. OPEN = air or water, SOLID = 2,4,15. `vy/4` means: y += vy/4, then vy changes.
Enemy bullets = `generalea` 8x8, frame 0, box (0,0,7,7), straight line, passes through walls, blockable by a shield (4881A8, 4882A0).
Blast = `bomb` 64x64, frames 0-15, 1 frame each, hurts for all 16 frames in box (11,11,53,53) (488068, 48818C).

## btank (TBTank): tank with a flying top
Data: 48x48, hp 40 / 4, contact 2, box 1 (14,15,33,47), box 2 (14,15,33,29).
**Two targets** (460D9C): the rider = box 2, hp 40, killing it kills everything. The tracks = box (14,30,33,47) (460B1F) with their own 40 hp (460AEA). When the tracks run out the top flies off with hp 20 (460F41), box 1 = box 2.
Drives (steps 0,1: frames 0,1, 5 frames each): 1 px/f (460C04, 460C5A). Stops 30 frames and turns (460BED) when, looking right, the points (35,32) and (35,47) are both air or both not air (wall or edge), or x+38 passes the room's right limit; looking left the points are (12,32),(12,47). (Test here is byte = 0, so water counts as "not air".) No gravity.
Flying top (steps 3-6: frames 2,3,4,5, 4 frames each), always faces the player:
1. rises 1 px/f until more than 48 px above its placement y (460CCA);
2. waits 60 frames;
3. fixes dx = (player x + 32 - x)/72 if looking right, (player x - 32 - x)/72 if looking left (460CF9, 460D1D);
4. for 73 frames x += dx, y += k/10 with k = 36 down to -36 (460D30-460D6C): a swoop 67 px deep and back up;
5. again from 1.
No shots, no sounds. Normal death.

## cbomb (TCBomb): wall button with countdown
Data: 32x32, hp 280, contact 0, sheet 8 columns. Box 3 (deflects every shot) = box 4 (solid): cbLeft (6,8,27,23), cbUp (8,5,23,26), cbRight (4,8,25,23) (4610CF, 461118, 46115E). **Cannot be shot; only set off by touch, does not hurt by itself.**
Touch side (461494, 46144C, 461470): cbUp when stood on; cbLeft when the player pushes against its left side; cbRight against its right side. Other sides are just solid.
Steps (461080): frames 0,1,5,2,5,3,5,4,7,5,(jump to 7) with 0,15,5,15,5,15,5,15,2,2 frames; cbUp adds 8 to every frame, cbRight 16. So 3,2,1,0 count down, then it flickers white. In the first 10 frames of the push it is drawn 4 px pushed in: right for cbLeft, down for cbUp, left for cbRight (461230).
Timer from the touch (46137C): sound `countdown` at 0, 20, 40, 60; at 80 sound `d6s2` and a blast at (x-16,y-16), damage 2. Gone; comes back by the normal respawn rule.

## dcanon (TDCanon): ceiling cannon
Data: 32x32, hp 20 / 2, contact 3, boxes 1 and 2 (7,0,25,17).
Steps 0-6: frames 0,1,2,3,2,3,2 with 60,7,23,7,7,7,90 frames, then back to step 2. First shot 111+20 = 131 frames after appearing, then a round of 134 frames.
In step 6 at tick 20 and tick 80 one bullet each, 1.5 px/f, damage 2, sound `generalea` (461664). Rounds alternate: down-left 225 then down-right 315; next round left 180 then right 0; and so on. Start: 180 and 225 from (x+3,y+9), the others from (x+22,y+9).

## sgabyoru (TSGabyoru): spinning floor spike
Data: 32x16, hp 10, contact 2, boxes 1 and 2 (8,4,23,15). Sheet `sgabyoru`, in **room 9** `sgabyoru_a` (4617E5).
Weapon table all 0 except Danger Wrap bubble and blast = 40 (461938-461951): **everything else is deflected.**
Appears, then is set down on the ground below (461DDA). Speed 0.75 px/f; **2 px/f when |player y - y| <= 16** (461AB7, 461BB5, 461BDD). Any shot that touches it stops it for 60 frames, frame 0 (461DAD, 461C00).
Turning (461C44, 461CCF): looking right points (22,8),(22,16); looking left (9,8),(9,16). Turn when both are open or both are not (edge or wall) or one is a ladder. Slow: waits 60 frames, then turns; fast: turns on the next frame.
When it speeds up: one dust puff `kemuri` 8x8 (frames 0,1,2, 4 each) behind it: moving right at (x-8,y+8) mirrored, moving left at (x+32,y+8) (461B5B-461BAE); the other side if it was waiting to turn (461AF3-461B49).
Steps 0-3: frames 0-3, 3 frames each; step 5: frame 0, still. No sounds.

## tpropellern (TTPropellern): propeller bomber
Data: 32x32, hp 20 / 2, contact 2, boxes 1 and 2 (7,6,26,29). Steps 0,1: frames 0,1, 4 each; steps 3,4: frames 2,3, 4 each.
A counter t runs 0..210 (461FC4): +1 a frame, and while t<100 a 1 in 10 chance of +5 more.
- t<120: hovers: y += v/48; v+1 while y < placement y+24, else v-1. So it swings between placement y and about +48. No sideways movement. Every 32 counts it turns to the player.
- t = 120, 150, 180: stands still and shoots one bullet, 1.5 px/f, damage 2, sound `generalea` (4622A4). Height difference d = |y - player y|: d>=64: 290 (left 250) from (20,28) (left (4,28)); 32-63: 315 (225) from (22,23) ((2,23)); <32: 0 (180) from (25,14) ((-1,14)).
- t = 210: t = 0.
Bombing (461FD0-46201C): if t<120, |x - player x| <= 16, player below, and frame counter divisible by 32: 120 frames standing still in steps 3,4; bomb after 20 and after 70 frames. Looking right from (x-7,y+15) then (x+10,y+15); left (x-11,y+15) then (x+5,y+15).
Bomb (4882B8, 4884B4): sheet `tpropellern` frames 4,5, 10 each; box (13,9,19,21); damage 2; vy+1 up to 28, y += vy/8 (max 3.5 px/f); on SOLID at (16,21) or on the player: sound `explosion`, small burst, gone. No blast area.
Death: normal, plus its propeller flying up (sheet frames 6,7, 4 each, y += v/4, v from 0 down to -24) (461F90, 48CDE0).

## cfn24 (TCfn24): floating mine
Data: 32x32, hp 30 / 3, contact 3, boxes 1 and 2 (6,5,25,26). Sheet `cfn24`, in **room 12** `cfn24_a` (462514). Steps 0-5: frames 0,1,2,3,2,1, 10 each.
Moves 0.75 px/f down until 32 px below placement, up until placement y, and so on (462594). No sideways movement.
With the moving water (rooms 7, 12): while the surface is above it (it is submerged) it moves as described. **As soon as the surface is at or below its y it is put on the surface (y = surface y) at once and rides it from then on**, also when the water rises again (462618-462637, 4625F5). In room 12 the water starts at 848, below all mines (816, 832), so they snap onto the surface when they appear unless the water is high at that moment. In room 7 they are always submerged.
Touching the player: contact 3, then it blows up (blast with damage 0) (462644). Shot down: blast at (x-16,y-16) with damage 2 (46268C). **Never drops an item, no burst of its own, no sound.**

## kintotto (TKintotto): fish
Data: 32x32, hp 10 / 1, contact 2, boxes 1 and 2 (5,9,26,25). Steps 0-12: frames 0,1,2,1,0,1,2,1,0,1,2,1,4, 10 each, then from step 1. (Frame 4 = mouth, once a round.)
Room without moving surface (rooms 3; 462780-462837): swims 0.75 px/f in its facing (placed facing left); after 256 px (342 frames) it turns right and keeps going right until it despawns. Up and down: y += v/48; v+1 while y < placement y+32, else v-1: swings placement y .. +64, about 222 frames a round.
**Rooms with the moving surface (8, 12; 46283F-462898):** no swimming. Falls: y += vy/4, vy+1 up to 16. On each frame in which the surface is at or above its y: vy = -16 (hops about 34 px out of the water) and a count +1; at 20 it dies by itself (burst, drop, sound `athit`).

## mettoru (TMettoru): diving Mettaur
Data: 32x32, hp 10 / 1, contact 1, box 1 (7,7,25,25), box 2 same but only while open, box 3 (7,15,25,25) only while hidden (deflects). Placement: y+6 (4CDEF5).
Steps: 0 frame 0 hidden; 1,2 frames 1,2, 7 each; 3 frame 3, 7; 4 frame 4, 7; 5 frame 5, 21; back to 3; 7,8 frames 2,1, 7 each, then 0.
Gravity always: vy+1 up to 8, y += vy/4 (2 px/f) (4629DC). Floor at (16,26), ceiling at (16,6), sides (8,16),(25,16).
- Hidden (462B3F): faces the player; after more than 60 frames on the ground and |x - player x| <= 112 it opens (step 1).
- Step 4, tick 1: jump vy = -24, i.e. 69 px high (462C8E). Steps 4 and 5: walks 1 px/f in its facing.
- Step 5, tick 1, **first round only**: one bullet, 1.5 px/f, damage 1, straight ahead, from (x+7,y+5) or (x-7,y+5), sound `generalea` (462D4C-462DF2).
- After two rounds of steps 3-5 it hides (462C2F). So: open, jump and shoot, jump, hide.
In rooms with the moving surface it cannot jump, walk or shoot while the surface is below its y (462CB1, 462D0A), and never rises above the surface (462A5A).
Air bubble at (x+20,y+8), left (x+4,y+8), every (placement x mod 32)+96 frames (462960).

## keron (TKeron): frog
Data: 32x32, hp 30 / 3, contact 1, boxes 1 and 2 (6,16,27,31) sitting, (4,4,28,31) jumping (463AF6).
Steps: 0 frame 0, 60; 1 frame 1, 7; 2 frame 0, 7, back to 1; 4 frame 2, jumping.
Sits 60 frames, croaks (steps 1,2) and at the start of the third step 2 (about 95 frames after landing) turns to the player and jumps (463A9A-463AD9): vy = -24, y += vy/5, vy+1 up to 20 (60 px high, falls at most 4 px/f), 1 px/f sideways.
Wall at (28,4),(28,20) or (3,4),(3,20): turns round in the air. Ceiling at (26,4),(5,4): vy=0. Lands when SOLID at (26,20) or (5,20): y = top of that cell - 31, sound `etyakuti` (463BAB-463C29).

## pforce (TPForce): somersaulting two-foot walker
Data: 48x48, hp 40 / 4, contact 2, box 1 (2,18,45,47), box 2 (2,24,45,47). Set down on the ground when it appears (463FF8).
Steps 0-4: frames 0-4, 5 each. It does not glide: **when step 3 starts x jumps 28 px forward** (463EBF, 463ECE); the pictures make it a flip. One round 25 frames. Step 4 start: sound `etyakuti` (463FA9).
After the jump, turn (step 1) if SOLID at (30,25), or if (30,20) and (30,48) are both open; looking left the points are x+17 (463EDE, 463F49).

## bblock (TBBlock): disappearing blocks, three in a row
Data: 16x24 picture, solid part (0,0,15,15), deflects nothing, indestructible.
Placement: three points A,B,C, then **start phase, delay** (462F4D, 462F5E). After `delay` frames (nothing shown) the phase counter goes up every 60 frames, 0-3 (462FC8):
phase 0: A appears; 1: A stays, B appears; 2: B stays, C appears; 3: C stays. A round is 240 frames, each block stands 120.
Appearing: frames 0-4, 5 each, last held; solid from the first frame; sound `block` on the second frame if on screen (463001-463057). Vanishes at once, no picture. Starts when the room is entered and never stops.

## Items
See ENGINE.md section 14 (oneup, ecan, hpbig, wpbig, rplate).

## Placements in pixels
(mettoru: +6 already added. Last column: facing, item slot.)

| room | kind | position | parameters |
|---|---|---|---|
| 0 | btank | (304,113) | cdLeft |
| 0 | btank | (752,81) | cdLeft |
| 0 | cbomb | (432,136) | cbUp |
| 0 | cbomb | (574,114) | cbUp |
| 0 | cbomb | (574,144) | cbUp |
| 0 | cbomb | (816,96) | cbLeft |
| 0 | cbomb | (848,72) | cbLeft |
| 0 | cbomb | (880,48) | cbLeft |
| 0 | cbomb | (912,24) | cbLeft |
| 1 | dcanon | (800,302) | - |
| 1 | cbomb | (940,331) | cbUp |
| 1 | cbomb | (964,331) | cbUp |
| 1 | cbomb | (940,411) | cbUp |
| 1 | cbomb | (964,411) | cbUp |
| 1 | oneup | (816,272) | 0 |
| 2 | sgabyoru | (960,640) | cdLeft |
| 2 | cbomb | (912,468) | cbRight |
| 2 | cbomb | (802,628) | cbUp |
| 2 | cbomb | (830,631) | cbRight |
| 2 | tpropellern | (944,528) | cdLeft |
| 2 | ecan | (960,480) | 1 |
| 3 | cbomb | (1136,848) | cbUp |
| 3 | cbomb | (1312,848) | cbUp |
| 3 | cfn24 | (976,768) | - |
| 3 | cfn24 | (1136,768) | - |
| 3 | cfn24 | (1264,800) | - |
| 3 | cfn24 | (1376,800) | - |
| 3 | kintotto | (1136,768) | - |
| 3 | kintotto | (1312,768) | - |
| 3 | cbomb | (1420,731) | cbUp |
| 3 | cbomb | (1444,731) | cbUp |
| 3 | oneup | (1392,720) | 2 |
| 4 | cbomb | (1395,1016) | cbUp |
| 4 | cbomb | (1421,1016) | cbUp |
| 4 | hpbig | (1472,1008) | 0 |
| 5 | mettoru | (1424,1254) | - |
| 5 | mettoru | (1568,1286) | - |
| 5 | mettoru | (1632,1222) | - |
| 5 | mettoru | (1824,1254) | - |
| 5 | mettoru | (1888,1190) | - |
| 5 | mettoru | (1728,1190) | - |
| 6 | kanigansu | (2208,1248) | cdLeft |
| 7 | cfn24 | (2160,1056) | - |
| 7 | cfn24 | (2080,1008) | - |
| 7 | cfn24 | (2064,960) | - |
| 7 | cfn24 | (2112,912) | - |
| 8 | kintotto | (2448,736) | - |
| 8 | kintotto | (2672,736) | - |
| 8 | wpbig | (2208,832) | 1 |
| 9 | bblock | (2640,608) → (2736,608) → (2608,560) | phase 0, delay 60 |
| 9 | sgabyoru | (2656,640) | cdLeft |
| 10 | bblock | (2928,336) → (2976,320) → (3024,336) | phase 0, delay 180 |
| 10 | bblock | (3024,288) → (3088,304) → (3152,280) | phase 1, delay 180 |
| 11 | keron | (3152,560) | cdRight |
| 11 | keron | (3200,592) | cdRight |
| 12 | mettoru | (3264,774) | - |
| 12 | kintotto | (3376,736) | - |
| 12 | cfn24 | (3552,816) | - |
| 12 | mettoru | (3552,822) | - |
| 12 | kintotto | (3616,752) | - |
| 12 | mettoru | (3840,822) | - |
| 12 | kintotto | (3872,784) | - |
| 12 | mettoru | (4016,758) | - |
| 12 | cfn24 | (4064,816) | - |
| 12 | kintotto | (4096,784) | - |
| 12 | cfn24 | (4144,832) | - |
| 12 | kintotto | (4144,800) | - |
| 12 | kintotto | (4256,800) | - |
| 12 | mettoru | (4256,790) | - |
| 12 | rplate | (3528,720) | - |
| 12 | hpbig | (3832,768) | 2 |
| 13 | pforce | (4288,529) | cdLeft |
| 15 | burstman | (4784,672) | cdLeft |
