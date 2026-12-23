# The crab machine (MM10 Wily 2's boss, stage st0a = `wily10-2`, page 32; `src/mm6_c10_crab.h`)

Class 1 index $0F: record $8030AA28, init $80106638, run $80106954 (states: comes in $80106BB0, waits $80106DAC, attacks $80106E70: the claws
$80106FDC, the foam $80107158), beaten $801073AC, its way each frame $801064A0. No placement makes it: the stage's script does ($80305668).
Its parts: class kind $26 (record $8030A6A0, init $80103F84; variant 0 the eyes, 1 the claws), $15 (the arm's joint, $80103C64), $14 (the platforms,
$80105A30, spikes and breaking there), $1D (foam and rings, records from $8030A918). Sprite set $6C for all. Difficulty columns 0 Easy, 1 Normal, 3 Hard
(here Superhero Mode).

| | |
|---|---|
| place | middle 88 px over the floor, never higher or lower; x 32 (Hard 80) to 8 px from the right edge |
| way | comes in at $100 from 80 px outside; then $40 towards Mega Man; a shot on the body or a claw sets it to $200 (Hard $280) back, $40 less a frame |
| hp | two eyes, 14 each; the bar is their sum. Class byte **$0A**: row 9 of $802EAEA0 ($802EB1B8): everything 1 (a full charge 3), Commando Bomb's blast (id 8) and Thunder Wool's lightning (id 10) 4 |
| eyes | at (-49, +-23); up: ball at (0, -26), leaning (-20, -18), between, for 6 frames, (-11, -24), 14 x 14, touch 4; while it waits they change every 120 or 240 frames (from leaning also 360), and lean for the claws, stand for the foam; on Hard each by itself all the time (120 / 240). Stalks and what is left of a dead one hurt too (4) |
| claws | at (-32, +-72), 20 hits (MM10: 40, taken twice), touch 4; do not come back |
| body | 6 by touch, shots bounce; Mega Man is kept 53 px from its middle |
| floor | a belt, $80 to the right, from the end of the bar to the end of the fight |
| platforms | $80 to the right at -8, 24, 40 px from its middle; eleven in turn, 112 or 160 frames apart (600 before the first comes round again); 16 or 32 px wide, one-way, spikes below (3). A wide one loses its right half 68 px before the crab's middle and breaks at 64; a small one breaks at 48 |
| a round | 120 frames (Hard 60), 30 more, one of two moves (not three times running) |
| claws' move | the lower, then the upper: shakes 32 frames (1 px), then $480 to the left, $200 up or down until 16 px from Mega Man's height (no more in the last 96 px), to the edge or 156 px; 30 frames; home at $300 |
| foam's move | claws shut before the mouth (shots bounce off them), 120 frames; foam (stops shots, 3 by touch), 60; they open; 120 frames (Hard 180) with a ring every 15 ($280 left, $80 up / down in turn) and an aimed one every 60 ($300); rings: 1 hit, 3 by touch |
| beaten | its parts burst, the flames go out, it shakes 1 px, a blast every 8 frames for 64 frames; then the stage is cleared |
| sounds | $7E ring, $7F claw shakes, $80 claw flies, $AE platform breaks, $1F blasts, $34 bar |
| colours | background rows red / magenta / white, red / white / gold, magenta / white / gold; a 16 x 16 cell gets the one that loses least. Rings: sprite row 2 = red, gold, white |

All of it but the rings is drawn into the background every frame (`crab_tick10`, from the stage's frame), from the objects and the stage RAM (`CR_*`),
in the tiles and colour rows the page leaves free. Hidden objects carry the hit boxes.

## Differences

- Heights + 16 (MM6's rooms are a row taller).
- MM6 has one box to an object: the body's turns shots away in front of its shell, or, with a shot at mouth height, there; what hurts Mega Man
  (body, stalks, foam, platforms' spikes) is tested by hand and the object goes to him then (as the shark's).
- Grey (rivets, nozzles) is shown white; a black outline is the black room.
- The variant 2 falling fragment ($8030A990) is in the class but nothing found makes it; not made here.
- Weapons of other games and MM6 do their usual damage to an enemy.
- At most 14 objects: with four platforms a ring can be left out.

## Testing

`~/mm10-remix-test/castle/run.sh crab ROUTE wily10-2 32 FRAMES EVERY OUT` (or page 29: he falls through 30 and 31). `MM6_ENEMY_TRACE=1` prints its moves, claws, eyes and hits.
Slot 8 is the body ($03ED the bar). Holding x and y (`HOLD 0486 60`, `HOLD 04CB 4C`, lower eye `A6`, upper claw `2E`) and tapping B beats it in about 2100 frames.
Page 29: `2850 LEFT`, `2895 -` drops him through the shutter; `3700 POKE 04CB EE` kills him in the fight, he starts at 29 again.
