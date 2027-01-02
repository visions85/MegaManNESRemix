# WILY 1 (`wily1`, `wily7-1`, the castle's first stage)

Numbers in (hex) are addresses in rm7fc.exe; see ENGINE.md for notation. Damage in bars of 28, hp in buster hits (10 there). "Frame" = 1/60 s.
Code: `src/mm6_e7_wily1.h` (rooms, lifts, lights, what is drawn over the map), `src/mm6_b7_forte.h` (Bass), `src/mm6_b7_guts.h` (Guts Man), enemies of other stages: `src/mm6_e7_castle.h`.
Pages: k_route of `MM7 + 8` in `src/mm6_crossover9.c`. Rooms (scenes) there -> pages here: 0 -> 0-8 | 1, the roof -> 9-12 | 2 -> 13 | 3 -> 14-18 | 4, the shaft -> 19, 20 | 5 -> 21 |
6, Bass -> 22 | 7 -> 23-25 | 8, the corridor -> 26 | 9, Guts Man -> 27. Restarts: 21 and 26.
Scene 0's camera rule (4D91F1: not back under x 2048 once he is up over y 512) needs nothing: that part is page 9, a room of its own.

## Machines
**Lifts on rails** (TKaiten 4B0744, 4B0244). Fourteen, on nine closed ways: 3 in the first room (pages 6-8), 7 in the long one (15-18), 4 in the shaft (19, 20). 1 px a frame, all begin with the room.
On plain rail one can stand on them; where the rail is dotted (chip 510) they turn over, 24 frames a turn, again and again, and whoever stands there falls. Same here. A lift is where the room's clock says (`w1_rail_at7`),
because MM6 keeps nothing that is out of the picture. In the shaft he rides from one screen into the next: the clock is put right by the few px the change of screens costs, so that the lift is under him again.
Their `kaiten` in the shaft is the sheet `kaiten_a`.

**The lights** (`pc/wily1.pc`; TKaiten 4B0801, TPanel 4B0DC0). While somebody rides on a lift, or stands on one of seventeen places in the map, everything goes black in 15 frames, floor and rails too (the
file names every colour of the stage's picture), and light again in 8: only he, the lifts and the enemies are still to be seen.
TPanel is only that: an invisible sensor. It neither turns nor drops.

**Shutters** (sdShatter) on both sides of Bass's room: the left one shuts when he is in (he is walked on to x 24, out of the doorway), the right one opens when Bass has gone.
**Wind** of the fans (`bohuu`): Cloud Man's (`cl_wind7`).

**Page 13 needs Rush Coil**, there as here: the pillar with the tyre stack is 80 px over the floor under the ladder, a jump reaches 52 (48 here), and on a ladder the jump button only lets go. Everybody has it (weapon 17; Bass: Treble Boost).

## Bass (TWily1Forte 4B1424), page 22
28 bars, contact 4, 60 frames safe after a hit. Weapons, bars: Danger Wrap, Thunder Bolt, Scorch Wheel, Noise Crush 2; Wild Coil and Freeze Cracker 1 (whole: 2); Slash Claw, Junk Shield 1.
He beams in, talks, his bar fills. Then he leaps about, 1.4 px a frame, v -20 or -24 (v / 4 px a frame), and turns at the walls. Straight up when a charged shot is on its way. When Mega Man is within 10 px of his height he shoots
(4 px a frame, 2 bars), every 50 frames at most. After the fourth leap he charges: his colours tell; after the sixth he lets go (5 px a frame, 4 bars). Beaten he goes to the right side, says his last words and beams out; the stage's song comes back.
Here: the words are our own English ones. A or B makes them faster. Bass as the player hears none of it: they fight at once.

### Played as Bass: the rival is Mega Man (F9 report 083224)

`rival7()` (`mm6_e7_castle.h`) = `mm6_bass_selected()`: Bass, alone. (Two players are only ever Mega Man and Proto Man: Bass stays.) Only pictures, colours and shots'
pictures change; the object code, hitboxes, damage and timing are Bass's, so the traces (`MM6_ENEMY_TRACE=2`) are the same line for line.

- `k_pic7` holds Mega Man's pictures after Bass's, in the same order (`rival_hold7(o, n, first)`, `WF_RIVAL7`, `WFS_RIVAL7`). `BLUE7` in `rows`: made with `k_rival7`'s colours.
- Row 2 is his blue, row 3 too (his bar). `wf_colours7` sets them each frame and gives the room's back when he is gone; `view_colours` (`mm6_enemies9x.c`) keeps its hands off.
- `k_as7` changes a colour of his only when he has none of it (Bass's shots turn white to skin; his may not).
- No picture of his own for: landing (a step of his walk), worn and hurt at the end (`rival_worn`, put together in `made()` of `mm6_rm7fc.c`: he stands, eyes open or shut, with Bass's steam).

## Guts Man (TGutsman 4B3E24), page 27
28 bars; only his head (16 x 16) can be hit, from the machine shots bounce off. 60 frames safe after a hit. Contact 4. Weapons: Slash Claw 2; every other of MM7's 0, so says his table; the buster 1.
1. **Rock** (4B2CA0): he leaps on the spot, the floor shakes, the ceiling comes down 16 px (three times, 4B38DC) and a rock falls: over or beside Mega Man in 3 of 10, somewhere on the left in 15 of 100, else in front of the machine. It bounces
   once and lies; one can stand on it. On his head: 4 bars, and it bursts. Then he drives at it, 4 px a frame, and it slides to the left wall: it takes 4 from whom it meets on the floor and shoves along whom it meets in the air. At the wall it bursts.
   **Slash Claw and a full Noise Crush send it back at him: 4 bars** (4B38B4).
2. **Grab** (4B45CD), 1 time in 4 when he is back at the right: claw open for 80 frames, then faster and faster to the left, up to 4 px a frame. A hit throws him back for 16 frames. Whom he gets he carries to the left and rams into the ceiling:
   2 bars, and 2 more for each row it has come down, so 4 to 8 (4B474F). Then he sticks there until frame 63 and falls.
Beaten: a piece of the machine falls off and bounces, explosions for 420 frames, the picture is white for 16, he is gone.
Here: machine and rock together are some 110 sprites, more than MM6's 64: they are shown by turns and flicker (whole with `--no-flicker on`). Mega Man is not shown in his hurt pose while the claw has him.
The lowered ceiling is drawn over the map (`w1_cell7`) and is solid by three switch groups (0x60-0x62). It is up again after a death.

## Enemies
All of other stages: ball thrower, thunder acorn, egg bird, tyre stack (`twheel_a`), fan robot, propeller bomber, flying helmet (`gobottu_a`), roaches' nest, swallows.

## Shared machinery this stage added
None. In `src/mm6_weak.c` its two rows.

## After Guts Man's machine is beaten
A rock still falling bursts on his head without hurting (it stayed solid and pressed him through the floor: dead after the win), and the ceiling's hold on him is off
(`mm6_wily7_won`), or his beam out hung at y 108 for six seconds.
