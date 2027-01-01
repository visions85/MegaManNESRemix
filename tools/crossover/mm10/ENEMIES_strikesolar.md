# Mega Man 10: the enemies of Strike Man's and Solar Man's stages

Code: `src/mm6_e10_strike.h`, `src/mm6_e10_solar.h` (each AI's comment has its addresses and numbers). HP here is half of MM10's, a buster shot does 1.
"Seen" = at one of MM10's own placements, in its colours, moving as decoded, hurting Mega Man and dying to shots.

## Strike Man (st06, stage name `strike`)

| id | what it does | set | class record | state, differences |
|---|---|---|---|---|
| 01021000 PITCHER_STRAIGHT (red) | throws a ball that dips to the ground before Mega Man and rises past him; the next one when it is gone | $1B | $802F4490, ball $802F4568 | seen |
| 01021001 PITCHER_INDUCTION (blue) | its ball stops after rising and flies straight at him | $1B | same | seen. On page 2 it has the springer's purple until that is out of view |
| 01021D00-03 LOCKER | a locker opens for 125 of every 256 frames (64 later per number), a robot looks out and shoots once; shot, the locker stays empty until he starts again | $3F | $80302EE0 | seen, both colours (type record parameter 1: light blue, page 3). The flash of the door half open is black, not green: no colour row left |
| 01021E00 BASKET_BALL | throws a ball out of its back that hops 48 px at a time | $40 | $80302FA0, ball $80303000 | seen |
| 01021E01 RUGBY | the ball's hops are 64 x 16 and 40 x 40 px in turn | $40 | same | seen |

Two rocket balls beside Mega Man (pages 10, 22) are more than 8 sprites a line and flicker; that was so before.

## Solar Man (st08, stage name `solar`)

| id | what it does | set | class record | state, differences |
|---|---|---|---|---|
| 01021400, 01, 03 FOLLOW_MISSILE | crawls to and fro on ceiling, floor or right wall, launches a homing missile every 180 frames | $32 | $802F8F00 | seen on all three; shot down on the floor only. 02 (left wall) is written, no stage of ours places it. MM10's box is two boxes, here one |
| 01021A06, 07 SUNFLOWER | closed (shots bounce) 114 frames, a beam, open 60 / 90 frames | $3B | $803007C0, beam $80300918 | seen. The beam is white and MM6's skin colour. Frame 6 (motion 5) is not used |
| 01021B00, 01 SEPARATE | darts at Mega Man; **splits by itself** (not when shot) while no more than two of its kind are there | $3C | $80300868 | seen |
| 01050B00-04, 06 PROMINENCY | two vents 80 px (00: 48) apart send streams of five flames in turn | $2A | $802F6D30 | 00, 01, 02, 03, 04, 06 seen; a flame takes three buster shots (killed with Metal Blade and Crash Bomber in the test). 05 is written, not placed. The next vent starts when the whole stream is gone |
| 01050B09, 0A | the picture of a pair's second vent, for when MM10 has dropped the pair | $2A | same | not objects here: all vents are in the map |
| 02050F04 BRECK_BLOCK_CB_4 | the Commando Bomb's block before the E-tank on page 21 | map | $803035B0 | seen, broken with Crash Bomber. As on Blade Man's stage every explosive breaks it |

The vents (32 x 24 px, 12 sprites each) would take all sprites of their lines. `build_vents` (`src/mm6_crossover9.c`) puts their pixels into the map's cells at
install; their colours are exactly the metal's BG row. Only the fire inside an open vent and the flames are sprites. The stage has five parts of 256 blocks for that
(splits 4, 12, 18, 21) and 235 of 256 BG tiles.

Colours: launchers and separators have sprite row 2, sunflowers and flames row 3. With a sunflower in view the cartridge's flames are orange / yellow instead of red / orange; the picture has them right ("Extra colours", `../mm9/MM9_STAGES.md`).

Not tested: either stage from start to finish; the Commando Bomb itself (not a weapon yet).

## Colours 4, 8 and 12

Sets $3B, $3F and $40 use colours 4, 8 or 12, which `add_tile` leaves out, and the colours' order differs from set to set. `E10_MAPS` in a stage's file (`k_map10` in
`mm6_enemies9x.c`) names for a kind, from a frame on, which colour each one becomes (and a shift in x). Black, white, own colour is the order for
all kinds here, so two kinds that clash are only tinted.
