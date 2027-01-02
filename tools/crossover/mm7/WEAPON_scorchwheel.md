# SCORCH WHEEL (75, Turbo Man)

The game's own files call it Burning Wheel. Addresses are Rockman 7 FC's. Sheets `ra_burn_w1`, `ra_burn_w2`.

## Firing (493A1C, 493AE8)
- B, one at a time; 2 bars. It lights up round him and stays while B is held, 30 frames at least, 90 at most.
- His pose, 24 frames: both arms up, then out (`WEAPON_wildcoil.md`).

## The wheel (TBurningWheel 4C7938-4C7FA3, TBurningEffect 4C8078)
- Then 3.5 px a frame along the ground; it falls off ledges. It leaves small flames behind it (only to look at).
- Damage 4, round him too. If that killed the enemy it rolls on; else it is gone. On a wall or a shield it breaks into sparks.
- Water puts it out: bubbles.

## Here
- It melts what fire melts in the remix's stages (`mm6_cells_melt`): ice blocks. MM7's trees and ice by the `0xE0` hit with weapon 75 chosen.
- Two of its turning pictures (4 and 5) lack 7 and 4 single pixels: the four balls are not quite the same picture there.
