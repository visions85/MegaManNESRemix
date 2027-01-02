# Freeze Man's stage (MM7 slot 2)

Code: `src/mm6_e7_freeze.h` (what lives there), `src/mm6_b7_freeze.h` (Freeze Man). Addresses are those of the demake's program
(Rockman 7 FC, image base $400000); its numbers are 60ths of a second and its own pixels, which are ours. Bars = its damage / 10.
Pages are the numbers of the route in `k_route[MM7 + 2]`.

## The stage

29 pages, boss doors at 26 / 27, Freeze Man on 28. Restarts: pages 14 and 27 (the demake's scenes *5 and *10).

| demake scene | pages | what stands there |
|---|---|---|
| *0 | 0-3 | penguin (pforce, page 1), polar bear (2) |
| *2 | 4-6 | polar bear (4), two somersaulters, camera setter |
| *3 | 7-12 | six icicle walkers, four footholds, two somersaulters, two big capsules |
| *4 | 13 | two footholds, the letter plate H |
| *6, *7 | 14-20 | joe, three spiked rollers (sgabyoru), two cannons (dcanon), exit item |
| *8 | 21 | polar bear with "true", energy capsule |
| *9 | 22-26 | three bomb sleds |
| *11 | 28 | Freeze Man |

**The ice that melts (TMeltIce $4A2F90, $4A302C).** The 74 cells with it are the top layer of the snow. Shot kind 8 (the Scorch Wheel, no other) takes the snow off
one cell: the slippery ice under it becomes plain ground. It is no barrier: nothing in the stage is shut by it, page 13 neither. The way up to page 13 is the ice
foothold under the ladder on page 12 (cell 170, 21); a jump from the floor does not reach the ladder. Here the cells are switch group 6 (`fz_change7`); a room that
begins has its snow again, as in the demake. What melts it here: the Scorch Wheel and Flame Blast (`fz_tick7`), and every weapon that melts MM2's and MM9's ice
in this remix (`mm6_cells_melt`: Atomic Fire, Pharaoh Shot, Fire Storm, Napalm Bomb, Magma Bazooka, Solar Blaze).

**A ladder one cell over an ice floor** (page 6, column 12). MM6's climb (38:837A) takes the higher type of the cells under his feet and at his chest; wall and water give way
to a ladder, ice did not. He was let go, took the ladder again in the same frame, and so on until the stack ran out: the game broke down there for good.
`on_ladder_ice` in `mm6_crossover9.c` (hook `mm6.crossover.ladder-ice`) puts ice to 0 there. It holds for every added stage.

**The camera on page 6** (`csf2`, TCameraSetterF2 $4A2E24: right of x 1440 the picture's left edge is held at 1280 above y 528, at 768 below).
The upper gallery is a room of its own, whose left end is the ladder up to page 7; `mm6_en9x_cam_held` holds the picture there. Without it the picture
followed him to page 5, and the ladder led nowhere.

**The quake** (the bear's roar) moves the picture one pixel up and down for 35 frames (`SHAKE_Y`).

## Enemies

| | demake | what it does |
|---|---|---|
| polar bear | TSirokuma $4A22F4, ctor $4A213C | 32 bars, 2 by touch, box 54 x 40, does not move or turn. Roars (pictures 0 1 2 0: 20, 15, 15, 10 frames), the quake from frame 20. Then an ice block (112 frames), or, placed with "true", by turns the block and three icicles (100). A big burst when it dies |
| its ice block | TSirokumaIce $4A2768 | grows 20 frames, falls to the floor, is kicked at frame 78 and slides 3 1/2 px a frame to the next wall; 2; shots bounce off; breaks with the bear while it is not kicked |
| its icicles | TSirokumaTurara $4A2A84 | over Mega Man and 51 px to both sides, hang 30 frames, fall through everything; 1 bar, 2 |
| icicle walker | TTuraraTeku $4A37FC, turn $4A3A74, icicle shot off $4A3D7C | 2 bars, 3 by touch. Rests 30 frames, walks 12 px in 88, turns at walls and where the ceiling ends. Within 56 px of Mega Man it drops its icicle; a new one after 90 + 60 frames. Shots at the icicle's height take only the icicle (2 bars) |
| its icicle | TTuraraAttack $4A3FE0 | 1 bar, 3. On the floor it is a block to stand on for 160 frames, the last 30 flickering |
| bomb sled | TBombSleigh $4A42D0, $4A42A8, $4A4478 | 3 bars, 2 by touch, 2 1/2 px a frame, over edges too, until a wall breaks it. From 64 px before Mega Man on it throws its three bombs behind it (after 30 frames, then every 15); those still on it when it dies fly ahead |
| its bombs | TBombSleighAt $4A4748, TBombSleighBomb | bounce three times, roll, turn at walls, lie, blink 60 frames, go off: 4 |
| ice foothold | TIceAsiba $4A31F4, effect $4A33C4 | 64 x 16 px of ice in the air, not slippery; when somebody has stood on it for 40 frames in all it cracks and is gone 60 frames later, until the room begins again |
| penguin, spiked roller, cannon | TPForce, TSGabyoru, TDCanon | Burst Man's, with this stage's pictures (`pforce_b`, `sgabyoru_b`) |

Different here, and why:

- The icicle walker and its icicle are one object while it hangs, the bear's three kinds of ice one kind, the sled's bombs its children: MM6 has 14 slots for enemies.
- A foothold is 64 px wide, an MM6 platform at most 32 or so: its right half is an object of its own, made while somebody is within 96 px.
- Ice that breaks: 5 pieces in the demake (23 of a foothold), 3 to 5 here, by free slots.
- The bear and the sled have three colour sets in the demake's pictures. MM6 has two for a room's enemies; the third part (the bear's
  mouth and light, the sled's lamps) takes the player's or the pickups' row (`rows` 14 in `E7_PICS`).
- Enemies die in MM6's burst and drop MM6's items and the remix's.
- `exit` (the item that ends a visited stage) is left out. `joe` and `sattacker` are the shared ones (`mm6_e7_shared.h`).

## Freeze Man (TFreezeMan $4A5338)

28 bars, 4 by touch, box 20 x 28. Damage table $4A503E-$4A50BA, in bars: buster 1 / 1 / 2, Danger Wrap 1, Wild Coil 1, **Freeze Cracker heals 4** ($4A5D60),
Slash Claw 1, Thunder Bolt 1, **Junk Shield 4**, Scorch Wheel 3, Noise Crush 1. He does nothing special when the Junk Shield hits him.

| move | |
|---|---|
| entrance $4A536F | stands in a block of ice, shakes twice, breaks it, strikes his pose: 324 frames |
| wait $4A5500 | only at the start: until Mega Man fires (then side ice) or moves (then the run) |
| run $4A5557 | 1.9 px a frame; jumps over a shot; at the wall he turns and does the next of side, falling, rising ice |
| side ice $4A572B | a leap on the spot, then one ball at 4 px a frame, at the wall six splinters |
| falling ice $4A58CE | a leap ahead with a ball straight down; from there the floor freezes both ways at 3 px a frame |
| rising ice $4A5A7B | a ball to the ceiling; from there outwards an icicle every 32 px, each hangs 40 frames and falls (3); where it lands the floor is itself again |

His ice (TFYokoIce $4A5E8C, TFCracker $4A6090, TFSitaIce $4A62D4, TFloorIce $4A651C) takes one bar and freezes Mega Man for 180 frames ($48EC79), each press of a button takes 5
off. The ice on the floor holds only his feet ($48EDA7). While he is frozen the ice hurts as any shot, and any hit sets him free. It ends with Freeze Man's end ($4A5D40), and then the floor
is itself again ($492068).

The frozen floor is switch group 7: the 14 cells of row 12 become ice (`M9_ICE` as a switch's other attribute, new: `mm6x9_alt` 6).

Different here:

- The demake shows Mega Man in ice with a picture of its own. It is used for Mega Man alone; Proto Man, Bass and two players have their own as they are hit, all of it
  in the ice's colours ($0F, $30, $21; `seized_color`, mm6_view.c). Ice at the feet alone leaves the standing picture.
- MM6 makes its bosses fall in and lets it thunder. Here his block of ice stands
  there instead, MM6's intro goes on after his pose and only fills his bar. The ice is not there yet while Mega Man walks in (in the demake it is): MM6 runs and
  draws no object but him from the door's closing until its boss begins, 80 frames.
- A wall check in his leap ahead: the demake lets him stand half in the wall for a moment.
