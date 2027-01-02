# Turbo Man's stage (MM7 slot 6)

Code: `src/mm6_e7_turbo.h` (what lives there), `src/mm6_b7_turbo.h` (Turbo Man). Addresses are those of the demake's program
(Rockman 7 FC, image base $400000); its numbers are 60ths of a second and its own pixels, which are ours. Bars = its damage / 10.
Pages are the numbers of the route in `k_route[MM7 + 6]`.

## The stage

36 pages, boss doors at 33 / 34, Turbo Man on 35. Restarts: pages 18 and 34 (the demake's scenes *10 and *17).

| demake scene | pages | what is there |
|---|---|---|
| *0 | 0-3 | Truck Joe on page 1, four roaders |
| *1, *2 | 4, 7 | two bakkons, a joe |
| *3 | 8-12 | three bakkons, the ring of tyres, two tyre stacks, a signal; a hole on page 10 |
| *4, *5 | 13, 6, 5 | what the hole leads to: capsules, the second Truck Joe, back to page 4 |
| *6, *7 | 14, 15 | a tyre stack each, the special signal on 14, signals |
| *8, *9 | 16, 17 | Proto Man; an eddie |
| *10 | 18-20 | 17 fire blocks, greys |
| *11-*13 | 21-26 | the shaft with 15 fires |
| *14, *15 | 27-31 | the ride: three gobottus, the lion lorry on 30 |
| *16 | 32, 33 | three roaders, two gobottus |
| *17, *18 | 34, 35 | Turbo Man |

`gobottu`, `joe` and `eddie` are the shared helper's. `next` is only a mark between two scenes, `cst1` (TCST1 $46CD00) lets the camera go on to the right on
the lorry: neither is needed here. The room at grid (17, 2), map cells 274-285, 29-39, is a leftover: closed on all sides, blank, no scene's camera shows it.

**Rooms side by side.** Page 4 and page 15 are rooms of their own, as there (*1, *7: the picture stands still): their ladders are at x 200, and MM6 changes rooms
up and down with the picture where it is. From 5 he comes back to 4, and from 16 to 15, through the left edge: MM6's exit kind 6 ($D6AF), which MM6 has and
does not use (`exit_to` in `mm6_crossover9.c`, a link to the left over a gate). Coming into page 4 that way he is kept at x 248: 232 is in a block.
**The hole of page 10** (columns 9 and 10) is in the middle of a row: while he falls in, `tb_hole7` moves the picture back to the page's start, 4 px a frame.

**Ways that are shut.** Two walls that are not seen, collision 15 set by the program and taken away when the machine is beaten: column 0 of page 5 (Truck Joe,
$4779BB) and columns 7 and 8 of page 30 down to the lorry's bed (TSisiTruck $47BF92, off at $47C881). Here they are switch cells (`turbo_change7`, group
`M10_SW_GOAL`: the one whose other state may be a wall), set each frame from `ram7`.

**The signals** (TNormalSignal $47936C): one lamp after the other, 30 frames each, one of the four steps dark. **The special signal** ($4794CC, page 14) is hit by the Thunder
Bolt only: it blinks 60 frames, its lights run 120, then it drops what it has. There: a part of the Super Arm, its homing. Here: a big screw (the shop sells that part).

**The fire blocks** (TFireBlock $47A31C, frozen $47A9B4): 17, each with two waits by turns (`k_tb_fire7`), all from the room's start. 108 frames after its wait (its four windows light
one after the other) the flame grows to 64 px in 16 frames and shrinks again, or stays for 30. 4 bars. The Freeze Cracker freezes all of it for 180 frames:
the flame is a pillar of ice to stand on. `fireblock_w2` is the same block (white, other waits).

**The shaft** (TDeathFire $47B600): 15 fires, each from its wall after its delay, 4 px a frame to the next wall, where it stays. Whoever is not blinking dies in it.

**The ride** (TSisiScroll $47BE58, TSisiWheel): the lorry stands still, the sky moves 1 px a frame to the left, hills and road 2: bands of the picture (`tb_ride7`, `mm6x4_layer`),
which works since they repeat every 16, 4 and 2 cells. The lorry with its turning wheels is background.

**Proto Man** (TTurboBlues $479D1C). Mega Man walks to x 48 of page 16 and waits; the song stops, the whistle, 240 frames later he lands, says two things, goes; the song begins
again. There he comes only with an option set, and says that the four RUSH plates will come in handy (the way to the Super Adapter). In the remix he
says so of the screws. Only the meeting, nothing new. Once he was met he is gone until the stage is begun again.

## Enemies

| | demake | what it does |
|---|---|---|
| Truck Joe | TTruckJoe $4772F8 | 16 bars, only the driver can be hit, 1 by touch. Page 1: comes in from the left when Mega Man is at x 384, who is held meanwhile. Forward 1 px a frame; with Mega Man behind it, it brakes, puts up its fist and backs away at 0.75 px; the ground shakes. The second one (page 6 to 5) is the same without the entrance |
| roader | TTurboRoader $477BE4 | 2 bars, 3 by touch. Three times to and fro on the spot, then at him, faster by 1/8 px each frame up to 2; past him or at a wall it brakes, waits 10 frames and turns. Truck Joe runs it over |
| bakkon | TBakkon $4780D4 | 3 bars, 2. Shut for 100 frames (nothing hurts it), leaps 52 px high, open, three shots at the top |
| tyres on chains | TWheel $478578, $47840C | eight on a ring of 880 px, pages 8-12, 1 px a frame. On top a lift; at its side it throws him back |
| tyre stack | TTWheel $478958, TTWheelAt | 8 bars, 2. Shoots its tyres off, the first after 30 frames, then every 70, and falls onto the next; from the last one's floor it leaps at him |
| lion lorry | TSisiTruck $47C12C | 24 hits in its eye, which is shut for 45 frames after each. The more it lost, the sooner the mouth opens: small lions in one of seven ways |
| small lion | TMiniSisi $47CABC | 4 bars, 2. Out to the right, 3 px a frame, and back at one of five heights |
| its pieces | TSisiBroken $47CC8C | five, bounce once |

## Turbo Man (TTurboMan $4A7444)

28 bars, 4 by touch, box 32 x 32. He falls in, lands (`etyakuti`), his engine runs while the bar fills. Then one state after the other for good:

1. **The burning wheel** (TTurboBurningWheel, balls $4A854C, throw $4A86F4). It grows round him from frame 32 on (radius 8/15 px a frame up to 16; four big fires, four small ones at half
   the speed). At 95 he jumps 88 px high, 6 frames after the top he throws it at Mega Man, 4 px a frame, never behind himself (then straight down). On the floor it
   rests 20 frames, rolls on at 4 px, up the wall, and at the ceiling its four fires fall (TTurboFlame $4A8918), each at most 85/36 px a frame towards Mega Man, and burn
   on the floor for 100 frames: 20 px high, 30 from frame 10 to 70, 20 to 90, then 10. 2 bars each; nothing destroys them.
   The wheel sets him on fire ($4A81C7, element 1; `fire_on7`, mm6_b7_freeze.h), as the red balls of the Wily Capsule do.
2. **The engine** ($4A7882). He pulls Mega Man to him 2 px a frame (not while he blinks), at least 60, at most 180 frames, 1 chance in 120 a frame between; 90 frames more without it.
3. **The car** ($4A7DC8). Nothing hurts it. It starts after 10 to 30 or 60 to 80 frames (1 in 20 a frame), 6 px a frame to the other wall, brakes there and turns round. Then state 1 after
   the first run 15 times in 100, after the second 50 in 85, after the third 15 in 35, after the fourth always; else it drives again. Whom it hits at full
   speed it takes along, 10 px a frame and less by 1/4 each frame ($4A8010); in a wall he loses 2 bars more ($4A794E).

Its exhaust (TTurboGas $4A8120) hurts nobody. Damage (enemydata, tenths): buster 1, Freeze Cracker 1, Thunder Bolt 0, Junk Shield 1, Scorch Wheel 0, Slash Claw 1, **Noise Crush 3,
charged 6**, Danger Wrap 1, Wild Coil 1 (there also: Super Arm 2). The other games' picks in `mm6_weak.c`: Super Arm, Crash Bomber, Hard Knuckle, Dust Crusher, Power Stone, Knight Crush.

## Different here, and why

- **Gold.** The demake's $28 is a gold (232, 208, 32), the remix's $28 is lime: the beams (`own7_`) and the flames (`E7_COLS`, `E7_AS`; Wily 2's: `w2_colours7`) take $27.
- **Upside down.** The hanging flames are the rising ones turned over (attribute bit 7). Only a stage with more than 1792 tiles uses that bit for its tile numbers (`many_tiles`).
- **Sprites.** Truck Joe has some 50 of them: he is shown by turns (TWICE7). A flame of 64 px has 32; three at once are more than an NES has, so parts of them flicker, as does Turbo Man's wheel. With
  `--no-flicker on` all of it is whole. What the shaft's fires leave behind them, the fire blocks' windows, the signals, the wheels and the lion's face are background cells (E7_CELLS).
- **The first Truck Joe** comes in from the edge of the screen: the demake pulls the camera back for him, MM6 cannot.
- **The shaft** is one room there and four here (22 to 25), so its delays count from when he comes into each: less by 0, 70, 195 and 300 frames, the time the rooms above take.
- **The lorry beaten**, sky and road run on to where the map has them (at most two seconds) instead of stopping at once.
- **Colours.** The stage has 16 palettes and no more, four on a screen. So: the mountains' darkest green $09 is $0A; the boss doors' light grey is white (in his room: grey); the first signal
  is all yellow, the green lamp has the green of the girders; six pixels of the shaft's barrels;
  on page 5 two cells at the bottom and the pipe's end at the left have their neighbours' colours.
  Greys $2D and $3D of the sheets are $00.
- **Played as Proto Man or Bass** the scene is left out (they have no stories in the remix).
- **Freed walls and the ring** start afresh with a restart, as the room does there.

`made()` in `src/mm6_rm7fc.c` puts three sheets together from the demake's: `twheel_3`, `twheel_a_3` (the stack's body and tyres in one picture) and `firebar_i` (the frozen flame).
