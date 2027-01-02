# Slash Man's stage (MM7 slot 3)

Code: `src/mm6_e7_slash.h` (what lives there), `src/mm6_b7_slash_king.h` (the T. rex), `src/mm6_b7_slash_tree.h` (the trees), `src/mm6_b7_slash_jail.h`
(the cage), `src/mm6_b7_slash.h` (Slash Man). Addresses are those of the demake's program (Rockman 7 FC, image base $400000); its numbers are 60ths of
a second and its own pixels, which are ours. Bars = its damage / 10. Pages are the numbers of the route in `k_route[MM7 + 3]`.

## The stage

34 pages, boss doors at 31 / 32, Slash Man on 33. Restarts: pages 19 and 32. Who dies before page 19 begins at the start, as there.

| demake room | pages | what is there |
|---|---|---|
| 0 | 0-6 | two stegosaurs, six logs, waterfalls |
| 1 | 7 | the way up: a spinning spike |
| 2 | 8-16 | two long necks |
| 3 | 17, 18 | the way round and down |
| 4 | 19-22 | the T. rex |
| 5 | 23-26 | five trees, four hives, four frogs; the special gate |
| 6 | 27, 28 | over the last tree: the cage |
| 7 | 29-31 | the laboratory: three eggs |
| 8, 9 | 32, 33 | Slash Man |

`gobottu`, `turanattori` and `joe` are the shared helper's.

**Colours that move.** `taki` (keys 177, 145, 129), the waterfalls: only in pages 0-6, for the boss's girders have the same colours. `king_appear`, the sky
while the T. rex is there: black in 20 frames, and back when it is beaten. `king_dmg` is not used: the T. rex's row is not one of the map's, its white is
written with its picture.

**The ways up and down.** MM6 changes to a page over or under this one by the camera's page, and locks up when the camera is not exactly on a page's edge.
Who falls from page 18 while he drifts to the left would do that. On such a ladder's last part, or in such a fall, the camera runs to the edge (3 or 8 px a
frame) and he waits at the picture's border till it is there (`sl_edge7`).

## The T. rex (TKing $47FE9C, TKingBack, TKingFire, TKingEnergy)

| | demake | here |
|---|---|---|
| comes | when the picture's left edge is at map x 336 (page 19, x 112); falls 1/4 px a frame faster each frame, 7 at most | the same, but only once the sky is black (20 frames later): sky and body share the background |
| walks | ten pictures, 8 frames each; 63 px in 104 frames ($4806A8); the ground shakes at 0 and 5 | the same |
| the picture | its left edge goes with the steps as far as page 21, and pushes him | the same; it follows at 8 px a frame at most, a step of 26 px there is one jump |
| the fight | page 21. Forward or back ($480B88); every step 8 - lost/8 frames, every rest 20 - lost/2 | the same |
| fire ($480D90) | 16 in 100 at a rest: the jaw opens (16 frames), a flame every 8 frames, 4 px a frame, 31-60 degrees down, 36 frames long, 3 bars | the same |
| energy ($480C9C) | 10 in 100: three balls after 45 frames, straight and 45 degrees up and down, 4 bars; up to three times | the same |
| hurt | only its head ($48087C), only on page 21 (before that it is whole again each frame); body 3 bars by touch | the same |
| hp | 32 | 32 |
| beaten | blinks 120 frames, explosions every 8 | the same; leaves something, the sky comes back in 20 frames |

It is 208 x 160 px. Sprites do not suffice (the picture alone is some 300), so it is background, in the colour row that its four pages do not use and in
the tile slots that no column on the screen needs (`mm6x7_used`, `mm6x7_lend`); where there are too few, the most alike tiles become one. Only its green lamps
are sprites. **Different from the demake:** where a 16 px cell at the picture's edge belongs to both sides, up to 4 px of it are black; hit, all of it
turns white for 8 frames (there `king_dmg` changes four colours); platforms and spikes in front of it are drawn over it cell by cell.

## The trees (TTree $481290, TTreeFire $4813E0)

There only the Scorch Wheel (weapon 8) lights them; here every shot of fire: Atomic Fire, Fire Storm, Flame Blast, Pharaoh Shot, Solar Blaze and the others in
`fire_weapon` (mm6_weapons.c), and whatever calls `mm6_cells_melt` (the Scorch Wheel does). Its middle must be on a leaf (front chip, column below 9, not
355 / 356).

A leaf is gone as soon as it burns. Its flame is three pictures of 4 frames, three times (36 frames); in the second round it lights the leaf over it (after
16 frames), right of it (17), under it (18), left of it (19). Of the two middle columns the crown's last three rows leave the trunk's end (chip - 26).

Behind the last tree is a ladder (chip 47, column 330, rows 12-19) from page 26 up to 27. It hangs too high for a jump: he needs Rush, or what lifts him.

Here where and when each tree was lit is kept (`ram7` 22-31), the rest follows from it (`tr_age7`). Flames, trunks and ladder are background tiles in lent
slots. The ladder is a switch group (`slash_change7`, `M10_SW_EXIT`) with new kinds of the other state: 6 a ladder, 7 its top. **Different:** the flames have
the trunk's two colours; the ladder is white on page 26 (its own colours on 27); after a restart the trees are whole again.

What is burnt is put over MM6's columns after each upload (`tr_draw7`). The nametable is as wide as the picture, so a cell half out of it may no longer have its place there: only the columns that are still the camera's are written
(`en_cell_parts`). Until 2027-01-01 all were, and every second column of the next trees was sky. To the left MM6 brings a column in 4 px late; until then a burnt leaf takes the place of the right edge's last column, which is out of the picture
(`tr_parts7`). Nothing is put there while the pause menu is open (`on_sent9`).

## The cage (TJail $482FB8)

64 x 48 px on seven links. Shots bounce off, each a push of 20 (60 at most) the way it flies; angle + v / 300 rad a frame, v one less a frame, a fifth less near
the middle. A **full charge** breaks it: it falls blinking, bounces once and is gone; then Beat flies off in three swings (32, 56 frames, then up).

There he is won for good (game + 471, bit 1; the cage is not there again). MM7's Beat catches him who falls into a hole, which here is the shop's *Beat call*:
he leaves **three of them** (the most one can have). The cage is there again each time. Bass has no charge: twelve hits of his buster break it (no weapon
gets through to it; until 2027-01-02 nothing of his broke it).

At rest it is background, its inside black there and see-through in the demake; swinging or falling it is sprites (48 and the links), which may flicker.

## Enemies

| | demake | what it does |
|---|---|---|
| log | TMaruta | nothing hurts it, it hurts nobody: floats down the waterfall, tips and sinks under him; begins 30 frames x its number later |
| stegosaur | TSutegorasu $47DB24 | 24 hits, in its head only; 2 bars by touch. Four rounds of steps, 15 px each, the ground shakes. Then with him in front its back's three cutters (TSutegoCutter $47E480: 20 frames there, a leap, 20 frames, off along the floor; 3 bars), else a missile (TSutegoMissile $47E7DC: 2 px a frame, 10 degrees nearer to him every third frame for 240; one hit) |
| long neck | TTekunodon $47F1E8 | he rides on its back. After 60 frames it gets up and runs, 1.8 px a frame; leaps where the ground ends, ducks, turns at walls |
| spinning spike | TGabyoru $461AB7 | the brown one; as Burst Man's |
| hive | THive $481880 | 2 hits. A bee every 60 frames while there are fewer than two; shot, it shakes and four come out. When its tree has burnt it falls |
| bee | TBee $481F0C | 1 hit, 2 bars. 20 frames at him, 2.6 px a frame, then round and round |
| egg | TTamagodon $48263C | 2 hits, 2 bars. Wobbles when he is within 85 px, hatches within 64 or when shot; runs 2 px a frame, jumps at him |
| frog | TKeron | as Burst Man's, in this stage's colours |

**Different:** the long neck's leap off the high pillar goes over the picture's top, where MM6 takes objects away: it is held at y 4, he sees no difference. The
stegosaur's head and the long neck's side are objects of their own that are not seen.

## Slash Man (TSlashMan $46AC6C)

28 bars, 4 by touch. Heights are from his axis, 15 px over the floor.

1. ($46B11B) Leaps at Mega Man, 44 frames long and as far as he is, or 24 px. With him nearer than 40 px a claw (TSlashManClaw: 48 px wide, then 34, 20; 2 bars),
   which throws the buster's shots back (1 bar).
2. After two hits, four claws, or one hit of a weapon that he fears ($46B3EE; nothing hurts him till he is down again): backwards up to the wall, to the other, out over
   the girders. 60 frames later five slimes, 50 frames apart. He slides down in the other corner, hangs there 60 frames and pounces at him, 7 px a frame, 25-85 degrees
   down; 1 in 5 he just drops.

**The slime** (TBetoFall $46C684). On Mega Man: 300 frames without buttons, 7 less for each button pressed. On the floor it lies 75 frames; who steps into it is held for 360,
can turn and shoot, 7 less for each button. Fire burns what lies there (there: the Scorch Wheel).

**Weakness.** Freeze Cracker 6 (and he flees at once), Scorch Wheel 4 (likewise); there Danger Wrap does nothing.
