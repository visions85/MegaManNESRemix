# The Wily Machine (MM10, Wily 4, stage st0c, page 16; `src/mm6_c10_machine.h`)

Class 1 index $13: record $80310A68, init $8011BED0, run $8011C200, states from $80310BD0. Sprite set $94, the saucer $73. Torpedo, rocket,
shot, bulb and electric balls: $8011D880-$8011F200; their boxes $80310C70-$80310CF0, speeds $80310D30-$80310D7C (four columns by difficulty: 0 Easy,
1 Normal, 3 Hard). [ ] = Superhero Mode = Hard. Heights here are MM10's + 16.

| | |
|---|---|
| energy | 28 and 28; 20 frames without hits after one (as everywhere in this port, not decoded for it) |
| damage class | skull **$0C** (row $802EB268): Solar Blaze (id 13) 3; cab **$0D** (row $802EB2C0): Water Shield (id 4) 3; both: buster 1, charge 3, every other weapon a player has 1 |
| comes in | from the right to x 184, 30 frames, back to 202, 30 frames, bar; song 240 |
| form 1 | sinks 32 px in 32 frames, torpedo and rockets, rises, torpedo |
| torpedo | long $200, short $380 [$400]; low: one of the two after 30 frames, high: short at once; the next move when it is 120 (100) px off. Rides him; shots bounce; the nose bursts on him, 6 |
| rockets | two, 30 frames apart, $180, after 20 frames $20 of a turn every 10; 210 [270] frames; one shot; 5 |
| between | 4 blasts 8 frames apart ($80310AB8), five at once; 60 frames, up to y 86, bar |
| form 2 | four shots, a dash of 84 px and more to the left and back after each of the first three; then bulb and lightning in either order |
| shot | $300 [$3C0], aimed 24 / 36 px over his middle by turns, turning round its way (16 px); 4 |
| bulb | after 30 [24] frames; falls, brakes, $400 [$500] at him; no damage: holds him until it has had 6 shots or a hit knocks him out of it |
| lightning | down to y 146; two balls to ceiling and floor at x 112 / 6 by turns; the wall grows 12 px a frame, goes $200 [$280] to the other place, stays 30 frames; 4. Right of x 112 is safe |
| end | 7 blasts 8 frames apart ($80310AE0), shaking; Wily's saucer dips and flies up out; `mm6_wily10_boss_down` |

Background (`machine_draw10`, three rows of three colours, new tiles every frame, at most 251): machine, skull / cab, torpedoes, lightning, saucer.
Sprites (31 pictures, `machine_canvas10`): rockets, shots, bulb, electric balls. Slot 8 owns the bar and is put where something of the machine
touches Mega Man; hidden parts carry the weak spot, the armour and the torpedoes' decks.

## Seen on screen
All of the above rows in Normal (from page 16, and through page 7's teleporter to the end of the stage), a torpedo ridden with a hit on the skull from it, the bulb's catch and
its opening by his own shots, both ways of the lightning, both weaknesses, death in the fight (restart on page 7). Superhero Mode: form 2 looked at (shots, dash, lightning, bulb); its form 1 (faster torpedo, longer rockets) was not.

## Differences
- Fewer colours: cream is white, cyan blue, the navy of the treads teal; a hit makes the torpedoes white too.
- MM10 says when a sprite is behind another; here rockets, shots and bulb are always before the machine.
- The armour that turns shots away is two or three boxes near MM10's six to nine (what touches him has all of MM10's).
- The bulb that has him takes shots in 48 x 48 (MM10 40 x 39), else his own would start outside it.
- He is thrown back the way he does not look, as MM6 does it.
- MM10's reactions to weapon ids 18, 19 and 22 (2, 5, 2) are left out: no such weapons here. Easy too.

Testing: `MM6_WILY10_FORM=2` starts with form 2; `POKE 03ED FF` ends a form; `MM6_ENEMY_TRACE=1` logs moves ("machine n" = MS10_ number).
Teleporter: `MM6_WILY10_MASK=FF MM6_QA_BEAM=128:116`, page 7.

Speeds read again (2027-01-01, a player's report that the attacks are too fast; [Easy] {Hard}), all equal to ours on Normal:
rockets $180 on every difficulty (`$80310D40` on), first turn after 20 frames (`$8011E604`), then every 10 (13-relative `$8067B558`);
bulb [$3C0] $400 {$500} (`$803116E0`), falls with $40 up to $700, brakes by $C0/$100 to $80; electric balls wait 30 frames
(`$8067B5F8`), fly [$700] $900 (`$80311710`), the wall goes [$1C0] $200 {$280} (`$803116F0`); dashes $20, past $2C0 back to $200
(`$80310B20`, `$80310B30`). The report's recording ran at 58 frames a second. Easy is the only slower one, and the remix has no Easy.
