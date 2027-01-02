# WILY 2 (Rockman 7 FC `wily2`): fire blocks, coils, belts, Super Forte, the turtle

Numbers in ($) are addresses in rm7fc.exe; ENGINE.md has the notation. "v" is a speed there: v/4 px a frame. Damage in bars of 28, hp in buster hits (hp there / 10).
Code here: `src/mm6_e7_wily2.h` (the stage), `src/mm6_b7_super.h` (Forte), `src/mm6_b7_kame.h` (the turtle), the enemies in `src/mm6_e7_castle.h`. The stage is index 9 of MM7's
(`W27`), 24 pages, boss door on page 21, restarts on pages 9 and 22. Pages and rooms ("scenes"): 0-2 scene 0; 3, 4: 1; 5: 2; 6, 7: 3; 8: 4; 9: 5; 10: 6 (Forte); 11: 7; 12: 8; 13: 16; 14: 9;
15-17: 10; 18, 19: 11; 20: 12; 21: 13; 22: 14; 23: 15 (the turtle).

## Fire blocks (TFireBlock $47A31C, `fireblock_g1` .. `g4`): pages 16, 17, 20
They are part of the map (solid); each blows fire on a clock of its own, two waits by turns. `k_w2_block7` has the page, the cell, the way it blows, the waits and where the clock starts.
- The fire is background, not sprites: `w2_paint7` draws it over the page's cells, `w2_fit7` finds slots for its tiles. Its colour row was made free: the floors' bright green is the pipes'
  green on pages 16, 17 and 20 (and in the floor row over 17 and 20).
- It hurts by its own boxes (`w2_burn7`), at any player's place. The page's one object (list 0x22000) does that; there are no other objects for it.
- The Freeze Cracker stops one, as there: it stands as ice (a sprite then) and goes on afterwards.

## Coils (`coil2`, $4AB224): page 13
Spring Man's side coils in other colours: 13 in the left wall, 10 in the right. Background at rest, a sprite while they move. The push is Spring Man's.

## Belts
Chips 718/719 are on pages 8 and 13 only. The frogs (`keron_a`) are carried while they sit ($463904), 0.4 px a frame. Nothing else there rides on them in the demake.

## Moving background
`wily2_1` in scenes 0-5 and from 8 on, `wily2_2` in scenes 6 and 7 ($4D925B). The lift's girders on page 10 move until Forte is beaten and stand from page 11 on.

## The room changes 9 -> 10 and 10 -> 11
Those rooms have far more tiles together than there are slots (506 on the screen, 256 slots), so the terrain's packer lets tiles of both rooms share a slot, and the old room's show. That was
garbage in the new room for two seconds. While the picture moves the new room is black (`w2_black7`), then it gets light in 12 frames (`w2_dark7`). The demake just scrolls.

## Super Forte (TSuperForte $4B5BD0, TSuperGospel $4B7F38, TForteArm $4B7AEC): page 10
28 bars, 4 by touch, 60 frames safe after a hit. Scene, talk, Gospel comes, they leap together; the bar fills. The fight: flight, dash and return, fist (6), then three leaps with shots (2; with
half his strength gone the first is a loaded one, 4). He falls, talks, beams off.
- The way right is shut until then: his x stops at $EC and the camera stays. Afterwards the restart is page 11, the demake's `continuescene = 7`, so nobody fights him twice.
- He falls half as fast there while Forte fights, as in the demake.
- The flash of their joining is white in 4 of 16 frames, the background only. The demake whitens the whole picture 2 of 4 frames for 60 frames.
- The talk is shortened to three lines of 26 letters. Proto Man and Bass have no talk.
- A leap rule for a place this room does not have is left out.

### Played as Bass: Mega Man, Rush and the Super Adapter

As in Wily 1 (`STAGE_wily1.md`); `SF_RIVAL7`, `SG_RIVAL7`, `SS_RIVAL7`. Blue Mega Man beams in, Rush comes down instead of Treble (he does not roar), they merge, Super Mega Man fights.
Bass's flight is Super Mega Man's jets; the arm is his own (`superarm`); landing is a step of his walk; the red beam is `rock_warp`.
The sheets `buster_b`, `rock_warp` and `rush` are required files because of this (`mm6_rm7fc.inc`; they are in the same download as the rest).
The stage now has 1731 sprite tiles; over 1792 the flip bits change their meaning (`many_tiles`), so there is little room for more.

## The turtle (TKame $4B8630, TKameFire $4B9BE4, TKameMini $4B9EA0): page 23
28 bars, 4 by touch. Only the head can be hurt, and only while it is out; 60 frames safe after a hit, white by turns.
| | there | here |
|---|---|---|
| fires ($4B8917) | four, 6 frames apart, the first re-aims every 20 frames, 1.25 px a frame, 2 each; 1 in 4 once more. They set him on fire ($4B9B20) | the same |
| rush ($4B8A79) | shuts, rises 16 px, v/6 to the left wall, back at 2.4; 2 in 5 again, four at most | the same |
| shell ($4B8D2F) | leaves its shell, three small ones come out of it, one of three kinds | the same |
| small ones | 3 hits, 3 by touch; 1 walks and hops, S spins about and bounces ten times, E digs and comes up under him | the same |
| end ($4B910E) | bursts for 480 frames, a flash | the same, then `cs_beaten7` |

- Its greens are background (`w2_kame_paint7`, made anew from `ram7` for each frame), what is red, orange or white a sprite. The white marks in the greens are the light green.
- Its lowest row of pixels is in the floor and is not drawn: the floor has other colours.
- A small one behind the shell's front is cut off in steps of 8 px.
- The small ones drop what MM6's table gives, not the demake's own odds.

## Enemies
In `mm6_e7_castle.h`, the demake's colours for this stage. The bombs on the bomb sled (page 1) are black with white eyes, on a black wall: only the eyes and fuses are to be seen. That is the sheet.

## Pages 15 to 18: the way up, and the colours
- **15 to 17 are one room of three screens** and scroll, as there. With two players they are pages, and 16 -> 17 has no ladder: `w2_up7` lets him leap out of the top from the block at the right (x >= 168), or with more than a leap from anywhere.
  Two players: either one leads, the other comes along. While one of them only *stood* at the picture's top (y < 8), the leader could not jump: `room_check` (mm6_coop.c) changed
  players to ask whether that one flies up, and the change used up the leader's buttons. `looks_up` puts them back. It holds for every MM7 room that is open at the top.
- **The ladder of page 17 hangs two cells lower than there** (`w2_dress7`): MM6's leap ends at the ceiling, so he passed 22 px under it.
- **15 -> 16 in the right colours**: the two rooms want more than four colour rows together. `stay7` / `stays7` in `mm6_stage7.h` work out, for every MM7 stage, which row the old room keeps
  until the change is over. Some tiles of page 15's machinery still break up while it scrolls out (shared tile slots).
