# WILD COIL (70, Spring Man)

Addresses in (hex) are Rockman 7 FC's (`rm7fc.exe`). Its energy is 280, 10 a bar of ours; its damage 10 is one buster hit. Sheet `ra_wild_c`,
4 pictures of 16 x 32 plain, 2 x 4 charged in two colours.

## Firing (492E8C-4930C2)
- B: he stands in a pose of 18 frames; 12 frames after the press a pair leaves, one to each side. 1 bar. Not while more than two coils are out.
- B held from the pose's end: a charge, full after 90 frames (outline red, brighter, pink, 8 frames each step; then his colours change places: 459BF8).
  Let go before that: nothing. Full: the charged pair, 2 bars. How high it springs: Up 30, nothing held 24, Down 8 (quarter px a frame).

- His pose (since 2027-01-01, `mm6_wpose7.c`): arms in, up, out to both sides, 6 frames each (in the air and on a ladder up 9, out 9); on the ground he stands still meanwhile. The
  pictures are those of the Scorch Wheel and the Junk Shield too (24 frames); how the other characters got theirs: `WEAPON_slashclaw.md`.

## The coils (4C9920-4C9D48, 4C9E00-4CA390)
- 2 px a frame sideways, only in the picture steps where it moves (falling, springing); y += v / 4, v + 1 a frame up to 28. Plain ones spring with 16.
- On the ground: three pictures standing still, then up again. Off a ceiling it drops.
- A wall: gone with a ring and the explosion's sound. A hit: gone. A shield: turned away.
- Damage 2, charged 3.

## Not as there
- The charged coils' pictures do not fit into 15 tiles at once: with more than one kind out they are shown by turns, a frame each. They hit all the time.
- The plain coil's light green is MM6's nearest colour.
