# Pump Man's stage (MM10 stage 2, `pump`): enemies and water

Code: `src/mm6_e10_pump.h`. Addresses are MM10's (DOL). Our HP is half of MM10's (Normal), contact damage is MM10's.
"Seen" = seen in the game at its own placement, in its colours, moving, hurting Mega Man and dying to the buster.

| id | name | set | class record | what it does | state |
|---|---|---|---|---|---|
| 01020500 / 01 | SU-JI, bouncing ball (up-down / left-right) | $9 | $802F0F78 | rests 96 frames, crosses at $200 to the next wall, back; first towards Mega Man. HP 10, touch 4 | seen (also in Chill Man's stage: moving and in its colours) |
| 01020800 | PIPU, pipe robot | $D | $802F1460 | flies in from the top in an arc, docks in the pipe's gap, every 96 frames lobs a pellet (3) at Mega Man. HP 12, touch 4 | seen |
| 01020C00 / 01 | NUMET, slime Met (floor / ceiling) | $15 | $802F41F0 | walks within 64 px of its place, hides from shots and within 24 px, opens and throws three slimes. A slime sticks for 300 frames: the floor is ice to Mega Man (speed changes 5/256 a frame, $80072980); a slide throws it off. HP 2, touch 2 | floor: seen. Ceiling: seen, not killed or touched |
| 01022300 | LOBSTER, shrimp (param2 1 brown, 2 blue) | $46 | $80304C58 | sinks, darts at Mega Man at $380 slowing over 22 / 36 / 44 frames; hit in a dart it is thrown back; the current carries it. HP 6, touch 3 | brown: seen. Blue: seen, not killed |
| 01050100 / 10050101 | ARAPOP, bubble machine (up / sideways) | $10, bubble $F | $802F0E20 for both (class 05 table $802EFB00) | harmless; blows a bubble (HP 12) that rises at $C0, drifts $100 with the current and carries Mega Man (he can shoot, not move). It pops at a wall, 16 px from spikes, or by a shot that hits it away from him | up: seen, with a ride and a pop. Sideways: seen blowing, not ridden |
| 01041C00-03 | BUBLE | - | $80313BE0 | picture only, pushes nothing: small bubbles across or up at $100, one every 60-119 frames | seen |
| 10050300 | WATER_FALL | $0 | $802F3438 ($800A2810) | in a waterfall (cell bit $200) +$40 gravity in the air, a splash, a sound | seen: the jump is about half as high |
| 10050400 | WIND_ADJUST | - | $802F3450 ($800A2BD4) | the current: $80 a frame, side by the cell's low nibble (6 / 7); not while the next room scrolls in (`en_room_scroll`) | seen, page 12 |

## Differences

- A docked pipe robot is not solid (MM10: a 16 x 32 body), touching it hurts. It is drawn in front of the gap's water: taken from
  its purpose, not from MM10's draw order (`mm6_e10_plug`).
- The shrimp's Superhero bullet is left out. A hit throws it away from Mega Man, not along the shot. It is held at the picture's top edge.
- At most 3 small bubbles (MM10: 8).
- Sprite limits: the machine has one colour less and the big bubble is white without its cyan shade (both have them back in the picture: "Extra colours" in `../mm9/MM9_STAGES.md`), and while a bubble is out two
  machines are drawn on alternate frames.
- Two sprite rows a room (in the cartridge's own picture; with the extra colours every one of these is right): the slime Met's body is white on pages 28 and 31 and dull orange on page 16; slimes are blue, not
  magenta, while a pipe robot, a blue shrimp or a bubble machine is there. Page 22's shrimp is right once page 23 is reached.
- The sounds are MM10's effects by number; they have not been checked by ear.
