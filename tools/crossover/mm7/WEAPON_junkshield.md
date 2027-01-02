# JUNK SHIELD (74, Junk Man)

Addresses are Rockman 7 FC's. Sheet `ra_junk_s`, ten cells of 16 x 16.

## Firing (493940, 4939A4)
- B: 3 bars, three pieces. While they are there, B again (once they are round him) sends them off: free.
- His pose, 24 frames: both arms up, then out (`WEAPON_wildcoil.md`); none for the second B.

## The pieces (TJunkShield 4C7020-4C7709, TJunkEffect 4C770C)
- 40 frames of scrap flying in; round him at 24 px, 12 degrees a frame. They go where he goes.
- Damage 1 a frame of touch; each piece is used up after 6 hits. Sent off: 3 px a frame, each straight on in the direction it stands.

## Not as there
- Each piece is a big part and a small one behind it, drawn by chance there from nine. Fifteen tiles hold four of these mixes: which, is
  chosen anew each time (`W_CHARGE`).
- A piece that is used up shows MM6's small explosion and scraps, not the ring.
