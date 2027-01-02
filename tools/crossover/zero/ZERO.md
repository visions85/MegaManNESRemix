# Zero as a player

User, 2027-01-02: fully playable; "he will use both weapons and bought in the shop", "he should not need rush", "zero will get special
platforms so rush isn't needed", "make sure you can jump from air dash", "his weapon is not m buster", "for zero let's make the buster
button become the saber button".

| What | How | Where |
|---|---|---|
| Buster | Mega Man's, with the charge; called Z.BUSTER. Everybody's weapons too | `src/mm6_zero.h` |
| Z-Saber | on the BUSTER button (pad X, key C), which fires the plain buster for the others; OPTIONS calls it Z-SABER. Works with the other extra buttons switched off. 18 frames, hits once a swing, 3 as a full charge; on the ground he stands, in the air and on a ladder he can swing too. Breaks Power Mega Man's boxes and MM1's Guts blocks | `src/mm6_zero.c` `saber`, `blade`, `boxes` |
| Moves | double jump from the start; dash where the others slide; one dash in the air (slide button, or Down + A), level for 20 frames, and A jumps out of it even after the double jump | `in_the_air` |
| No Rush | no Coil, Jet, Marine, no Power or Jet adaptor, no Super Adapter | `src/mm6_weapons.c`, `mm6_bass.c` `no_rush`, `mm6_adapt.c` |
| Platforms | his own, below | `src/mm6_zero_plat.c` |
| Shop | 300 screws, under Proto Man and Bass; he is the customer on the screen (`mm6_zero_shop`) | `src/mm6_shop.c` |
| Save | version 38: a block of his own (clears, records) | `src/mm6_save.c`, `mm6_char.c` |

Not for him: two players, MM10's own story scenes (he sees Mega Man's).

## Pictures

`make_sprites.py` makes `src/mm6_zero_sprites.h` from the PNGs here; the slash in the air and on a ladder is put together from his
own pictures. Drawn as a body over MM6's (`MM6_BODY_ZERO`, `src/mm6_view.c`).

## Platforms

Plates that hang in the air where a stage was made for Rush and his jumps do not reach. Only while he plays. Each is a solid from above
in an enemy slot, as MM2's Items are (`wpn_plat_*`), and is painted, so it needs no tiles. Table `k_plat`: stage, page, middle's x in the
page, the row his feet stand on. `MM6_ZERO_DEBUG=1` logs them.

Which places need one was tried, not guessed: `~/play910/zwalk.py STAGE SECONDS THREADS [page=P] [goal=P]` plays a stage as Zero with no weapon
but his own (life held; pits, spikes and crushers kill). **It needs a save file, not `--no-save`: without one a new game is Mega Man's.**

Tried 2027-01-02, each crossing then played again in the finished build (4:3, no window):

| Place | What is there | Plates | With them |
|---|---|---|---|
| MM9 Wily 1, page 19 | 175 px of spikes between two ladders, under a ceiling | 3 | to page 20 |
| MM3 Doc Robot, Needle Man's stage, pages 12-18 | Rush Jet's flight: gaps of 385, 321, 449 and 289 px | 12 | from page 11 to 19 |
| MM2 Wily 2, pages 2-5 | 780 px of spikes, ceiling 64 px over them: the way of Item 2, which he has too | 9 | to page 6 |
| MM4 Cossack 2, pages 3-6 | spikes for 345, 233 and 161 px | 6 | to page 7 |
| MM5 Wily 2, page 21 | spikes, the ladder 100 px higher | 1 | to page 22 |

Passed with his jumps alone, though Mega Man uses Rush there: Dark Man 1 pages 6 and 9, Dark Man 2 page 2, Dark Man 3 pages 7 and 13, MM5 Wily 1
pages 12-16, MM7 Wily 1 page 13 and MM9 Endless part 20. The Doc Robots' other three stages need none either (Spark Man's pages 12-18 and Gemini Man's
14-17 judged from pictures).

Every other castle stage of MM1-5, MM7, MM9 and MM10, MM10's three extra stages and the 34 parts of its Endless were tried the same way, the long ones
in sections. Nowhere else did he stop at a place made for Rush; where a run ended early it was a boss, a lift to ride, blocks to shoot or the
time (60-170 s), judged from a picture of the place, not played through. Not tried: MM9's Endless parts but 0-9 and 20 (Mega Man
needs Rush in 20 only), Rush Marine's ways, secret rooms.

Page starts (`page=`) do not work in Cossack 2 and in Endless; `zshot.py NAME PAGE X` pictures the places a run kept.
