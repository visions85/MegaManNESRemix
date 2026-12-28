# NOISE CRUSH (76, Shade Man)

The game's files call it Crush Noise. Addresses are Rockman 7 FC's. Sheets `ra_cn1` (32 x 16), `ra_cn2` (48 x 32).

## Firing (493B2C, 493C10, 49311C)
- B: the small one, 1 bar; not with two out. With one taken in: the big one, free.

## The waves (TCrashNoise1 4C8F5C-4C9585, TCrashNoise2 4C9588-4C9909)
- It grows in place (2 frames a step, four steps), then 3 px a frame.
- The small one comes back from walls, up to seven times (not again within 16 px of the last one). When it meets him he takes it in: he glows as with
  a full charge, and the next one is the big one.
- The big one goes through walls. Damage 2 and 4; one hit, then gone.

## Not as there
- It is taken in only after its first wall. There he stands still while it grows; here he can run, and would run into his own at once.
- When a big one is out the small one's growing pictures are not in the tile set; the two are shown by turns.
- With him the waves are more than the console's eight sprites on a line: they are drawn after him (`WpnDef.late`), so they lose pieces, not he.
