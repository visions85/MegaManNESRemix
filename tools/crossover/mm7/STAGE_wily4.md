# Wily 4: the Wily Machine, the Wily Capsule and the end (MM7 slot 11)

Code: `src/mm6_e7_wily4.h` (the page), `src/mm6_b7_machine.h`, `src/mm6_b7_capsule.h`. The capsule room, the rematches and pages 3-11: `src/mm6_wily7h.c`.
Addresses are those of the demake's program (Rockman 7 FC, image base $400000); its numbers are 60ths of a second and its own pixels, which are ours. Bars =
its damage / 10. He falls down the shaft of pages 12-14 (scene 10) into page 15 (scenes 11 and 12: the same place, no change of room between them).

**Restart.** Scene 11 sets $C1C = 10: a death in either fight goes on at scene 10, here page 12 (`mm6_wily7h.c`), and the machine has to be beaten again.

**How they are drawn.** Machine (144 x 144), capsule, lightning, thunder ball and waves, the 16 balls of its end, Wily with the girders, Bass's words: into the
background (`w4_put7` into a picture of NES colours, `w4_show7` cuts it into tiles and lends the page's three free colour rows). As sprites they would be 18 in
a line. Sprites: the machine's hat and Wily's face in its window (their colours do not fit into the rows), the small ones, the four aimed balls, scrap, Treble,
Bass. The background's part is made right after the NMI (`w4_sent7`), its colours with the sprites (`w4_draw7`), which the NMI sends: until 2027-01-02 both were made in
the sprite pass, in the middle of the picture, and the machine was torn at line 62 whenever it moved (F9 report 085128). The hat's turn comes before the machine moves,
so machine and face show the pose kept in `WMV_`. When the ground shakes the background does, the sprites do not: the machine is drawn against it. With both feet
down each leg stands 1 px further in than there, 96 px apart: then both are made of the same tiles. When a picture needs more than the page has (230), single dots go
first; that happens in some frames of its walk in. White from a hit: all but the dark blue, as `wmachine.pc`.
Nothing of it is drawn while the pause menu has the screen (`mm6_crossover_menu`, from the moment MM6 clears it): it stood on the menu in pieces, in its own colours,
until 2027-01-01 (F9 report 18ff65). The same held for Wily 2's turtle, MM9's shark and Twin Devil and MM10's machine and capsule.

## The Wily Machine (TWMachine $4BD840, 28 bars, song boss2)

He is held as soon as he stands and walks to x 48. It walks in for ten steps (about 95 frames each, so 16 seconds), its window opens ($4BDC00), the bar fills.

| state | | |
|---|---|---|
| hop | $4BDC63 | six hops of 1.238 px a frame, both feet together; it goes down in its knees before and after each. One can run beneath it |
| stomp | $4BDDB4 | up out of the picture at 6 px, down again at x 160 when he is right of the middle, else at x 0; the screen shakes 32 frames. Then a hop or a walk, one of two |
| walk | $4BDF91 | lets two small ones out, four steps, then hops that end where he is (at least 13/64 px a frame) until it has him behind it; out at the other side, and a stomp |

Only the window can be hit (21 x 38). By touch 4 bars, from the front only; a shot from behind bounces off its back ($4BE8C1). After a hit 60 frames without.
**The small ones** (TWMini $4BFCC8): one straight up, one ahead, land, wait a second, 1.2 px a frame at him, turn when he is behind them after a second. 2 bars. No shot
stops them, only its feet do. **Its end** ($4BE3EA): song off, Wily looks down, explosions faster and faster for 480 frames, white, 90 frames later the capsule.

## The Wily Capsule (TWCapsule $4C0A70, 28 bars, song boss3)

Comes down in the middle, puts out its spikes, the bar fills. Then by turns: gone for 180 frames; there for 120 at one of eight places ((0,32) (120,32) (128,48) (56,64)
(176,80) (0,88) (168,96) (0,128)); 90 frames after it came, four balls. Only while it is there can it be hit; after a hit 30 frames without.

| | | |
|---|---|---|
| balls | TWAttack $4C2A0C | out to the four corners 18 frames, still 18, at him 18, still 18, at him until they are out. Each is one of three: **red** burns (held 180 frames, 5 fewer for each press; 2 bars, 1 at once and 1 each 36 frames), **blue** freezes (2 bars, Freeze Man's ice), **yellow** 4 bars |
| lightning | TWThunder $4C2C84 | if it was hit in those 120 frames: comes down on it from above, it charges itself, no harm |
| thunder ball | TWThunderBall $4C2F7C | then falls from it, 6 px a frame, 4 bars |
| waves | TWThunderWave $4C31A4 | from where it lands, two each way, faster by 1/4 and 1/8 px each frame, 4 bars |

## The end ($4C0E63 to $4C1B40)

Capsule goes to its place, he to x 96; it blinks for 60 frames, bursts into 16 balls, white. Wily falls out and bows; victory2 (once). He stands and pleads while
Mega Man charges (300 frames). The alarm (`alert.pc`: what is black goes red and back, 10 frames a step), the castle shakes, scrap; Mega Man looks to and fro; three
girders fall on Wily, Mega Man jumps back. A last piece on Wily's head. Treble comes down, digs him out and beams away with him. (Who plays Bass sees Rush do it, without the roar: user 2027-01-02.) Bass comes, says three things
(A goes on faster), goes. The castle shakes again, scrap, explosions; 240 frames later Mega Man beams away.

Words there: 「ロックマン、こんかいは おれたちの まけだ……」, 「しかし！！ オレは さらに つよくなってやる！！」, 「また、あおうぜ！ ロックマン！！ じゃあな！！」.

## Different here

- The fanfare of the remix plays while the castle shakes, and the picture fades when he has beamed away; there 360 frames later, without a fanfare.
- No words when the player is Bass (`mm6_bass_guest`): Bass does not come then.
- A wave's lowest 8 px are behind the floor's edge.
- Buster on the capsule: there only a full charge hurts it (1 bar). Here 1 and 3, as on every castle boss: `mm6_weak_castle7_dmg`.
- On fire Mega Man has the demake's picture; Proto Man, Bass and two players their own as they are hit, in its colours (as in the ice).

## The moving background

`[ChipAnim]` of Wily 4 (8 chips, 10 frames a step) is done by `mm6_stage7.h`. `wily4.pc` (60 frames; colours 140, 155, 171) runs in
scene 1 alone, page 3 (`w4_glow7`): $4D910F starts it there again each time its clock is at 0, and backwards ($4CC844: 60 down to 0). In the rematches' rooms (scenes 2-9)
nobody starts it, so it stands at its first step; the walls of Slash Man's, Cloud Man's and Turbo Man's rooms have the same three colour numbers and flashed here until
2027-01-01 (issue 137). Scene 10 takes it away. The rain (fb_D2D) falls only in Cloud Man's rematch.

## The ending

Built 2027-01-02 (F9 report 085810): `mm6_ending7.c/.h`. There $4C1B40 ends with `fb_411 = 8`: $4DECEC sets it up, $4DF4AC runs it (six states), then the select page
(`fb_411 = 4`). Here `mm6_wily7.c` begins it when Wily 4 is won, in MM6's castle-map screen like the castle (`mm6_scene7.c`), through `mm6_scene10.c`'s functions.

| part | frames | picture | |
|---|---|---|---|
| CASTLE | 0-539 | `ed_castle` (96 x 96 cells) at (80, 16) on black: cell 0, from 180 on cell 1 | explosions from 60 on (`ed_bomb`, 16 x 16: 0-3, 4 frames each) at (84 + 8 r, 36 + 6 r), r 0-9 by chance; the next after 30 - (t - 60) / 6 frames, 6 at the least; each restarts the sound `explosion`, until 480 |
| | 480 | | song `ending`; colours $80 and up go through `flash.pc` to white, its five steps in 60 frames. The black behind the picture ($8D) too |
| | 540-1559 | `ed_castle` cells 2-5 in turn (flames, 8 frames each), `ed_ground` (96 x 112, 3 cells, 12 each) at (80, 112), Mega Man on his rock (`ed_rockman`, 48 x 112, 8 cells, 9 each) at (104, 112) | from 600 on `flash.pc` backwards, 60 frames; fades out at 1500 |
| BASS | 690 | `ed_forte1` (256 x 224): Bass and Treble on a cliff; in from x 128, 1 px a frame (it takes 0.75 off and rounds, every frame); from 300 on `ed_forte2`, his eyes open | fades out at 660 |
| BOSSES | 4191 | stars (TMoveStar: 18 of `ed_star`, six each at 1, 2 and 3 px a frame, 64 lines above and 64 below), over them the band `sel_start1` at y 80: BOSS CHARACTERS at (68, 108) for 359 frames, then each of the eight 479: 60 nothing, his pose, 120 later DWN.NO-49 at (24, 104) and his name at (160, 104), a letter every 8 frames | its clock counts to 180 eight times, and stands 299 frames each time it gets there (and at 0). Order, cells and ticks: $4DFEDC, `k_boss` |
| ROLL | 3700 | at 30 `ed_staff` (256 x 1820) takes the band's place, from 60 on 1 px up every other frame, under the stars | |
| LAST | | PRESENTED BY ... stands until A or START: song off, out, the select page 50 frames later | |

Brightness goes in 16 steps, and the colours a row of the NES's down every 4 of them; the same here. No other text than the names; the strings at $4DF13C (a staff list) are never
drawn, nor are `ed_2ch` and `ed_shootingstar`.

**As the endings of MM9 and MM10 here:** the clear is saved before it begins, and once more on the select page; A held 3 seconds skips it (`mm6_skip.c`); MM7's select page comes after
it; none in WILY'S MEGALOPOLIS (`mm6_megal_clear` comes first). It plays at every clear, for every character, and the one on the rock is always Mega Man, as in MM9's.

**The staff are not to be changed or left out**: `ed_staff` is drawn as it is, in every language. The bosses' names go through `mm6_tr` (Japanese has its own); BOSS CHARACTERS is
English in the Japanese game too.

Different here: where the explosions and the stars are is made up (a hash, so that the picture follows from the state); a star comes in at the right edge instead of 16 px before it. Wide
picture: stars, band, white and the cliff with its stars go on at the sides (`mm6_ending7_wide`), the castle and the staff have black there. Rockman 7 FC's flash to white is kept: one,
five steps up in 60 frames, 60 white, five steps down. The remix has no option against flashing to obey (`recomp-ui` has a filter, `recomp_flash_guard.h`, which nothing here uses; it would work
on the finished picture, this one too).

State: "mm6.ending7", none while it is off. QA: `MM6_ENDING7=castle|flames|bass|bosses|roll|last` starts there, `MM6_ENDING7_SKIP=N` N frames on, `MM6_ENDING7_TRACE=1`; with
`MM6_WILY7_CLEAR=30 --mm2-stage wily7-4` it begins 30 frames after the stage.

`flash.pc` has 64 rows, so `RM7_CYCROWS` went from 20 to 64. `fade.pc` (56 rows) was cut by it too: the pictures of MM7's opening (`mm6_title7.c`) go dark and come back step by step now,
as their table says; before, most of their colours stayed until the picture changed.
