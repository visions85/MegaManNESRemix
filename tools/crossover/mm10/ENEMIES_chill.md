# MM10 enemies: Chill Man's stage

Code: `src/mm6_e10_chill.h` (the numbers and routine addresses are in each AI's comment). Normal difficulty, HP = MM10's / 2.
"Seen" = in pictures of a run, at a real placement.

| id, name | what it does | set | class record | state / differences |
|---|---|---|---|---|
| 01020601 / 02 SHILD_ATTACKER | flies 128 px and back behind its shield; open while it turns; four quick shots knock the shield off, it leaves | $0A | $802F0FE8 | done: chill (green), commando; water-blue (type parameter 1) in chill's shaft and sheep |
| 01020A00 ICE_BREAK_ENEMY | hops high or low, 32 px a hop; its landing cracks ice | $12 | $802F30C0 | done |
| 01020E00 BIGEYE | hops at Mega Man, a big hop while he is in the air; its landing cracks ice | $18 | $802F3548 | done: red here, pink (type parameter 1) in commando |
| 01020F00 SNOW_DARUMA | throws its head, which bursts into four shots; grows another | $19 | $802F4328 | done |
| 01022401 BIRD | flies over, drops an egg that opens and flies level | $66 | $80309AE8, egg $8030A5C0 | done; one bird at a time from each placement |
| 01050201-04, 10050208 ICE_BLOCK | 61 blocks: the first hit cracks, the second breaks | $11 | $802F3280 | done, see below |

SU-JI and COUNT_BOMB, also in this stage, are in the other stages' files.

## Ice blocks

Not in MM6's object list (61 of its 128 entries). They are switch cells (group `M10_SW_ICE`), and `tick_chill` keeps a broken and a
cracked bit for each. The three 10050208 blocks are not in MM10's map; the converter writes them in. The stage has one more part than
before (splits 6, 8, 13, 15), for the 32x32 blocks they need. Cells of pages 4 or more apart may share a 16x16 id; the tick sets MM6's
bits for the pages about the camera each frame.

Used memory: stage RAM bytes 0-13, and $0670, $0683, $067E, $067F (MM4's random number bytes).

Differences:
- MM10's Chill Spike (ids 5 and 6) does nothing to a block, as in MM10; every other weapon counts.
- MM6's own shots are used up. Other games' weapons go on, and count again after 16 frames: one that stays on a block (a Crash Bomb
  stuck to it) cracks and then breaks it before it explodes.
- With no free object slot a cracked block breaks at once, not after 10 frames, and pieces may be missing.

An explosion breaks a whole block (seen with the Commando Bomb). Until 2026-12-22 the group had number 9, MM3's shutters' (`SW_SHUT3`), whose cells
share ids by picture: breaking one block blanked every block on the screen. Not checked: the sounds by ear.
