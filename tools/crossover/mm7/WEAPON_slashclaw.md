# SLASH CLAW (72, Slash Man)

Addresses are Rockman 7 FC's. Sheet `ra_slashc`, five cells.

## Firing (4940F8)
- B, one at a time; 1 bar. On the ground, in the air, on a ladder.

## The stroke (TSlashClaw 4CA3FC-4CA76D)
- Five pictures of 4 frames, the last one 3, always before him, wherever he goes. Each picture has a box of its own; each may hit once.
- Damage 2 a picture: an enemy that stands in all of them takes several hits, a boss one (his safety frames).

## His pose (mm6_wpose7.c, 2027-01-01, F9 report 18ff65)
- `rockman.bmp` row 20: four pictures on the ground, in the air and on a ladder each, for the first 5, then 4, 4 and 7 of 20 frames ($48DB80). He stands still on the ground meanwhile.
- Proto Man, Bass and Mega Man without his helmet have none there: his body in their colours with the head of their own pictures, put together at the first use.

## Not as there
- It does not go through an enemy's shield.
