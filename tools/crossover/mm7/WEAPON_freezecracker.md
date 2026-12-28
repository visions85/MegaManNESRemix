# FREEZE CRACKER (71, Freeze Man)

Addresses are Rockman 7 FC's. Sheet `ra_fcracker`, 32 x 32 cells.

## Firing (493760)
- B, one at a time, its splinters included; 1 bar. Up or Down held: 45 degrees up or down.

## The shot (TRFCracker 4C6558-4C6849, TRFMini 4C685C)
- 9 frames at his arm, three pictures; then 4 px a frame.
- On something solid: six splinters at 30, 90, 150, 210, 270 and 330 degrees, 4 px a frame, through walls.
- On an enemy it hits and is gone. Damage 15 there, one and a half hits, the whole one and each splinter.

## Here
- One and a half: each enemy gets 1 and 2 by turns (a bit an enemy in `$06FE`, `$06FF`); bosses go by their own table (`k_dmg7`).
- It is one of the weapons that freeze MM1's flame pillars (`cold_weapon` in `mm6_gimmick1.c`), and MM7's lava (`0xE0` hits with weapon 71 chosen).
