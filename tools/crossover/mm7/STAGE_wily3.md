# Wily 3 (the demake's `wily3`)

Code: `src/mm6_e7_wily3.h` (what lives there), `src/mm6_b7_ned.h` (Hannya Ned), the enemies it shares with the other castle stages in `src/mm6_e7_castle.h`, the crab and
the rising liquid in `src/mm6_e7.h` (Burst Man's; extended to this stage). Addresses are those of the demake's program (Rockman 7 FC, image base $400000);
its numbers are 60ths of a second and its own pixels, which are ours. Bars = its damage / 10. Pages are the numbers of the route in `k_route[MM7 + 10]`.

## The stage

38 pages, boss doors at 35 / 36, Ned on 37. Restarts: pages 17 and 36. Who dies before page 17 begins at the start, as there.

| demake room | pages | what is there |
|---|---|---|
| 0-3 | 0-8 | glass over spikes, to be seen only near him |
| 4, 5 | 9-12 | belts |
| 6 | 13-16 | the eight rockets |
| 7 | 17 | the ways part: up to the tanks (18-22) or down to the crab (23-34); both come to page 35 |
| 8, 9 | 18-22 | blocks that appear, an E, an M and a W tank; a stegosaur |
| 10 | 35 | E tank, the boss's door |
| 11, 12 | 23-28 | down into the liquid |
| 13 | 29 | the crab |
| 14 | 30-33 | the liquid rises, and he with it |
| 15 | 34 | the way to page 35 |
| 16, 17 | 36, 37 | Ned |

**The glass** (rooms 0-3, the front layer). The demake draws the cells of its front layer there only near him (64 px each way), what is solid of it is there all
the time. Here the 28 pieces are ordinary map cells; each frame `w3_seen_tick7` notes for each piece if one of the players is near, and after each upload `w3_glass7` puts the empty tile over those that
are not to be seen (`w3_over7`: the same for a wide picture). So they take no tiles of their own, and nothing of the room before shows in them while the rooms change.
With two players each lights up what is near him.

**Page 2.** From the right ledge to the left one it is 38 px at the height of three cells: more than a jump from a run (26 frames at 1.4 px there, 1.3 here). A jump out of a
slide does it, there and here.

**The rockets** (`countjet`, TCountJet $4BADC8). They wait until he stands on one; then half a pixel a frame to the right, a number each 50 frames, 4 to 0, and after the 0 a blast
that hurts (2 bars). One that is gone is back when its place has been out of the picture.

**The tanks.** `scan` is the demake's S tank: an M tank here; `wcan`: a W tank (Wily 4 has one too).

**The crab's room** (page 29). The same crab as Burst Man's, but the spikes hang under the ceiling (map row 98) and a shutter closes behind him. When it is beaten the spikes
go, the liquid's colours turn (`yakueki`), and it rises from line 792 on at Burst Man's speed: `crab_room7`, `shaft7`, `liquid_room7` with this stage's own numbers. It stops on
page 33 (`SHAFT7_TOP`), where its surface stays; a ladder leads on. A death there begins at page 17, as in the demake.

**Colours and pictures that move.** The six cells of [ChipAnim] by themselves (`mm6_rm7_steps`), of the colours only `yakueki`.

## Hannya Ned (TNed2 $4BB3F8, TNed2Beam, TNed2Bomb, TNed2Missile)

| | demake | here |
|---|---|---|
| the room | goes on to the right with it, 1 px a frame | page 37 stands still; the road runs to the left under them and takes along who stands on it, shots do not drift |
| his entry | control is taken, he walks to the right edge and turns round; the picture follows | the same; the picture's last 16 px are the road's first |
| it comes | from above, 2 px a frame; bobs 24 px up and down in 96 frames; 28 bars | the same |
| missiles | one each 50 frames from (x + 32, y + 96), 1/10 px a frame faster each frame up to 4; he can ride them; sides and nose 2 bars. After 3 to 6 of them the beam (3: 40 in 100 each time) | the same |
| the beam | fifteen pieces from the brow, 72 degrees down to 4.5 under level, back, up, down (0.9 a frame, 155 frames); ends at something solid; 2 bars | the same; all pieces are drawn, one object hurts: the piece at a player |
| bombs | runs to x 128 at 2 px a frame, back at 1; a hatch opens at 120 and at 96, after 30 frames a bomb; 2 bars, its blast too; a shot sets it off | the same |
| hurt | only its eyes (16 x 26), 60 frames safe; its body turns shots away; touch 4 | the same |
| its end | 480 frames of blasts, sinks 1 px in 10 frames, the ground shakes, white | the same, then the fanfare |

It is 144 x 144 px: far too many sprites. As with the T. rex the whole page is background, made anew from `ram7` for each frame (`ned_make7`): Ned in black, two greens and
white, in the colour row the page does not use; what is red is sprites (three bands and the ring of the jet, `ned_red7`). At most 248 of 255 tiles are used (`[ned7] at x, y: n tiles`
with `MM6_ENEMY_TRACE`); when they would not do, the last ones take the tile most like them. Where the jet's flame and its lower tip hang into the road they take the road's
colours. The demake's grey-green has no place of its own (three colours a cell): it is the darker green.

Weapons (`C7_NED` in `src/mm6_weak.c`): what cuts. Of the MM7 weapons the Slash Claw 3, Junk Shield 2, Noise Crush 2 or 4 when charged; the others bounce off, as there.
