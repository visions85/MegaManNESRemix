# JUNK MAN'S STAGE (`junk`, slot 5)

Numbers in (hex) are addresses in rm7fc.exe; see ENGINE.md for notation. Damage in bars of 28, hp in buster hits (10 there). "Frame" = 1/60 s.
Code: `src/mm6_e7_junk.h` (rooms, machines, enemies), `src/mm6_b7_junk.h` (Junk Man). Pages: k_route of `MM7 + 5` in `src/mm6_crossover9.c`.
Rooms there -> pages here: 0-2 -> 0-3, 4 | elevator 1: page 5 | the lava: 6-12 | 8 / 10: page 13 | elevator 2: page 14 | 11: 15-17 | 12, the shaft: 18-22 | 13, chains and magnets: 23-26 |
14, rides: 27-30 | 15: 31, 32 | 17: 33 | 18, Junk Man: 34. The two ways part on page 8 (over the falls to page 9, or down to page 17 and up the shaft) and meet on page 27.

## Enemies
| class | what it does | here |
|---|---|---|
| TMettoruRun 499CA0 | shut 60 frames and until he is within 112 px; opens (15), three shots, runs 48-79 px at 1.5 px a frame, shuts (5) | same |
| TMettoruHeli 49B5E8 (made by the lift, 499B0C) | on both elevator rides, one every 60 frames, ten of them, from over the screen: 1 px a frame, after 80 px 30 frames' rest, a slanting shot, on | same. A placed maker does it (E7_MORE, pages 5 and 14) |
| TGokkiroti 49BE48 | roach: sits 20, runs 40 at 1.5 px a frame, on floors, walls, ceilings, round corners; flies off or drops now and then; 1 hit, 2 | same; on a ceiling its box is one of MM6's sizes, a few px larger |
| TGokisu 49CE1C | nest: solid, 4 hits; every 120 frames, where at most one roach of its own lives, one comes out; broken, up to two fly out | same; its solid box is 24 px wide (30 there): MM6's next one is 32 and held him in the 16 px beside it. A green one (`gokisu_a`) on page 4 stands under the ledge and closes the way: it has to be shot |
| dcanon, tpropellern, sgabyoru, btank | as in Burst Man's stage | their own sheets: `dcanon_a/_c/_f`, `tpropellern_a`; the spikes run on the shaft's lifts |
| TDCrasher 49EC94 | scrap snake: LEAP over its pit, 108 px wide, 46 high, 13 pieces 20 frames apart (441 frames); LOOK if he is within 96 px of its height (its eye, 38 px up, nothing hits it); OUT to his side, 1.5 px a frame, six pieces; HALT 60; BACK. Head 8 hits, 4 bars; pieces 3, shots bounce off | same. Its pieces are drawn straight into the sprites; one unseen part stands where a shot or he is nearest and does the hurting and bouncing |
| TPropelleride 4A09C4, TPropDust 4A0F28, TPropDustGen 4A1434 | rides on a round of 480 frames: 101 px their way (an angle), 120 frames each; sink 6 px with a load. Scrap falls on them at 120 and 360 of the round, shoots two ways every 120 frames, 1.5 px a frame | the round is the room's clock; the 6 px are one step; the solid box is 34 px wide, 24 there: Mega Man runs 1.3 px a frame here, 1.4 there, and jumped 6 px short on page 29; out of the picture a ride goes on unseen (MM6 would take it away until its place comes into the picture anew), as do the magnets of pages 24-26; scrap falls only where it is in view |

## The rooms
**Lava** (THLava 49A3C8, TVLava1 49AAD0, TVLava2 49AE98). It kills. Ice (Freeze Cracker 49A440) makes stone of it for 90 frames: a level pool can be walked on, a fall turns to
stone, breaks from the top down and is gone until he comes back. Here the lava is in the map's cells (`E7_CELLS`), with switched stone cells; the middle of a frozen fall is sprites. Our other ice does it too
(`jk_shot7`): Ice Slasher, Concrete Shot, Chill Spike, Blizzard Attack, as for MM1's pillars. (`MM6_E7_HIT` takes every shot for ice or current and
so does not test the weapons: issue 104.) Colours: the lava's $16/$28/$37 are drawn in the girders' $15/$27/$30, for a view has four palettes. While the fall
on page 8 is stone, the nest beside it is shown in the stone's row.

**Scrap over the lava** (TJunkLava 49D098): 120 frames under the ceiling, falls (v/4, 7 px at most), floats and sinks 1/5 px a frame, breaks on stone. He can stand on it. Shot: gone, here until the page is entered anew.

**Elevators** (TElevatorController 499B0C, 4D6519), pages 5 and 14: shutters shut, 660 frames' ride (the shafts' walls go by, `image/elevator`, the flying Mets board), then the way out opens.

**The shaft** (TLiftSmall 49D800, TLiftBig 49DC70, TDynamo 49E110), pages 18-22. Electricity (Thunder Bolt 49E698; ours too: Spark Shock, Thunder Beam, Thunder Wool) makes the dynamo spark for 40 frames; then the lifts
run at 1 px a frame, the left ones against the right ones: a bolt going right sends the left ones down. Again: they stop. A lift that leaves the room at one end comes in at the other (448-1568). The spikes on the lifts die when it
starts (49E339). A lift going up with him under a ceiling, or coming down on him, crushes him (49D8B8, 49DA10). Without power there are ladders. Here MM6 shows one page at a time: how far the lifts have gone is one
number (JK_WAY), and whatever page is shown gets its lifts from that; the lift he rides goes with him from page to page. The big lift is two objects (upper and lower half), so that MM6 keeps it at the picture's edge; there, where MM6 keeps none, the lifts are drawn by hand (`jk_liftpics7`).
Page 18 with the dynamo and two lifts needs more than MM6's 64 sprites: some parts are missing by turns.

**Chains and magnets** (TChain 49FC20, TMagnet 49FE84, scrap 4A04D8), pages 23-26. The dynamo of page 24 runs at first; electricity stops it, and with it the chains, the magnets and their scrap. A magnet goes 76.8 px to the side and
back, 128 frames each way, lets its scrap go at the far end and gets new scrap up the chain (0.75 px a frame; he can ride it). Mega Man in the air under a magnet is drawn up to it and hangs there; he goes along with it if he holds its way.

**The glow** (`junk.pc`, 4D8EC3): of 240 frames the back wall is lit in 0-15, 48-50, 54-56 and 72-111, in the whole stage.

## Junk Man (TJunkMan 4673D0)
28 bars, contact 4, 60 frames safe after a hit. Weapon table (467048-4670BE), in bars: **Thunder Bolt 4**, Slash Claw 2, Scorch Wheel 0, every other 1.
Entrance (467404): scrap flies up at his place (local x 200) from frame 80 on; at 200 he whirls up out of it (v -37), lands, the floor shakes 60 frames, pose, bar.
1. **Stomp** (467664): crouch 50 frames, leap on the spot (v -29 = 108 px), quake. Who stands on the floor within the next 30 frames sinks in 6 px and is stuck until frame 210, or until something hits him. Five rocks (TJunkDust2 468A1C) 40 frames apart, one in ten right over him,
   2 bars, shots bounce off. After 240 frames:
2. **Magnet** (467968): shots bounce off. At 60 scrap begins to fly to his claw: TJunkDust3 469188, three sizes of 30 frames, then sparks; 36 hits, 2 bars, one can stand on it. At 210 it falls to the floor, at 254 he throws it: faster by 1/4 px a frame each frame, up to 12, to the wall; it takes
   Mega Man along, and at the wall both go back 8 px. Then he whirls up 8 px a frame, out of the picture, and comes down on the pile. It bursts, and he goes on with 3; if it was shot, with 4.
3. **Shield** (467CCA): eight pieces round him (TJunkDust4 4699E0), 16 x 24 wide after 60 frames; nothing hits him. After 90 a hop (1.2 px a frame), 20 frames later they fly at Mega Man. Whom they touch they hold, without harm, until he has pressed 28 buttons or is hurt.
4. **Magnet jump** (467F11): hops (1.85-2.2 px a frame, by his distance) to the wall, leaps off it (3.5 px a frame), and at the top of the leap throws a rock (TJunkDust5 46A23C, 6 px a frame, 2 bars). Twice, then 1.

Here: the shield takes every shot (there it has 280 hits; nobody gets through in its two seconds). Its pieces are the small ones of the sheet, set evenly. Eight bits of scrap fly to the pile, not sixteen, half of them by turns; fifteen to thirty of the
entrance's are every second one: MM6 has 64 sprites. The scrap on the floor is the demake's front layer: he and Mega Man stand behind it, there as here.
His floor is y 208 in his own room, in Wily 4 and in the rematch room: he stands at 193 (`JB_FLOOR7`; it was 209 until 2027-01-01, and he stood 16 px deep in the scrap).

**The front layer, by tiles** (`front7` and `build_stage7` in `mm6_stage7.h`, since 2027-01-01). A cell of it more than half full is in front as a whole. Of any other, each 8 x 8 tile more than half full is,
if the rest of that tile is black: the NES puts a sprite behind a whole tile, so any other colour in it would cover him too. That is the rims of Junk Man's floors and scrap. Slash Man's leaves and trunks have sky beside them and stay
as they were (tried: half his face was sky). Turbo Man's pages 18-20 and Wily 1 and 4 have a few such tiles.

## Left out
- `rj` (TRJ 45ED20, page 22, the top of the shaft): the Rush Jet. The remix has MM6's; big weapon energy lies there instead.
- `splate`: the letter plate S (`mm6_e7_shared.h`). `csj` (TCameraSetterJ): moves the demake's camera limit on page 31, where our pages are screens anyway. `furisuku`: made for all stages together.
- Rooms no way leads to (3, 10, 16) with a tank and four spikes.

## Shared machinery this stage added
`E7_CELLS` + `Tile7.by` + `Stage7.step` (mm6_stage7.h, mm6_e7.h): cells of its own pictures laid over the map, whose step a stage counts itself (the lifts' shafts at 1 px a frame, the chains, the stone).
`Stage7.late` (mm6_e7.h, called from `on_split` in mm6_crossover4.c): sprites drawn by hand after MM6's objects. The snakes', the boss's and the lifts' parts go before the objects on odd frames and after them on even ones, so he
is not hidden behind them by the 8 sprites a line. A box that only shots shall meet is class $A: class 1 with damage 0 makes him flinch.

## Ways, as played
Page 3: over the roaches' nest, down the ladder. Page 4: left off the ledge, right along the floor, shoot the green nest (4 hits), on to the shutter: it opens from x $D0. Page 5: 660 frames' ride, then the right shutter opens from x $D0
(page 14 the same). Page 8: down (9-16), or right (17) to the shaft. In the shaft with power: on the left lift up to page 20, there over to the ladder at its left before the deck of page 21 crushes him, along the deck to the ladder at the right.
Page 29: at home (360-480 of the round) from the first ride's scrap shoot the second's, up onto the second; at home again shoot the third's scrap and jump (46 px).
