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
girders fall on Wily, Mega Man jumps back. A last piece on Wily's head. Treble comes down, digs him out and beams away with him. Bass comes, says three things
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

## The ending (not built)

$4C1B40 ends with `fb_411 = 8`: $4DECEC sets it up, $4DF4AC runs it (six states), then the select page (`fb_411 = 4`).

| frames | picture | |
|---|---|---|
| 0-539 | `ed_castle` (96 x 96, first two cells), middle, on black | explosions (`ed_bomb`, 16 x 16: 0,1,2,3,0, 4 frames each) at chance places on it, from 60 on, one each 30 frames and faster, 6 at the fastest; sound explosion, off at 480. From 180 on its second cell. At 480 song `ending` and colours `flash.pc` |
| 540-1559 | flames of `ed_castle` (cells 2-5, 8 frames each); in front Mega Man on a rock (`ed_rockman`, 48 x 112, 8 cells, 9 frames each), `ed_ground` (96 x 112, 3 cells, 12 frames each) below; `flash.pc` moves its colours | fades out at 1500 |
| 690 more | `ed_forte1` (256 x 224): Bass and Treble on a cliff, under stars; it comes in from x 128 by 0.75 px a frame; his eyes are shut, from 300 on open (`ed_forte2`); fades out at 660 | |
| 8 x 180 | stars go by (TMoveStar), band `sel_start1`, BOSS CHARACTERS for 60 frames; then each of the eight in his pose with number and name (DWN.No-49 FREEZE MAN, 50 JUNK, 51 BURST, 52 CLOUD, 53 SPRING, 54 SLASH, 55 SHADE, 56 TURBO) | order and pictures: $4DFEDC |
| 1820 px | `ed_staff` (256 x 1820) goes up half a px a frame over the stars, to PRESENTED BY ... | A or START there: fade, song off, select page |

The song is `bgm/ending`, not among those of `mm6_music7.h` yet. No other text than the names; the strings at $4DF13C (a staff list) are never drawn.
