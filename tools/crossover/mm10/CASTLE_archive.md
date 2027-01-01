# Wily 1: the Weapons Archives

`src/mm6_c10_archive.h`; crossover stage 139 (`wily10-1`). MM10 addresses are of the DOL's memory; our y = MM10's + 16.

## MM10

| Part | Where |
|---|---|
| Controller | class 1 index $10, record $8030C878, init $8010FA28, run $8010FCBC: intro $8010FE10, fight $80110050, end $801103BC |
| Balls | $8010B97C / $8010B9F8, picture set $7B; HP $8067B394: 9 / 10 / 9 by variant; wait before a shot $8067B37C: 48, 30, 24, 24 |
| Forms | tables $8030C8C8 / $8030BFA0; hologram set $7D at (128, 40) |
| Weapons | class 2 index $1F, $80113EB0, set $7C, records from $8030CF68; Ring's beam boxes $8030D0D0, pictures $8030D0B0 |
| Flights | to a side $8010DBFC, near him $8010E0DC / $8010E488, home $8010E798 |
| Floor | variant 1's end: $80110628 empties 4 x 4 cells at (0x86, 0x8A) through $8005B700 |

| Room (our page) | Form | Move | Weakness: row of $802EAEA0 |
|---|---|---|---|
| 1 (4) | Elec | $8010D89C beam | 5 Commando |
| 1 (4) | Gemini | $8010CC74 leaps, bouncing laser | 5 Commando |
| 1 (4) | Wood | $8010C9A0 leaf shield, falling leaves | 7 Strike |
| 2 (30) | Ring | $8010BD2C ring, up, ring, down | 4 Chill |
| 2 (30) | Napalm | $8010C61C leaps with bombs | 6 Sheep |
| 2 (30) | Flame | $8010CDEC fireballs, pillars | 9 Solar |
| 3 (45) | Frost | $8010D2E4 ice spikes on the floor | 2 Blade |
| 3 (45) | Slash | $8010C7E0 leap, claw | 8 Nitro |
| 3 (45) | Tornado | $8010D594 storm ($8010F6EC, $801151F4) | 3 Pump |

One ball at a time takes a form (never one that is beaten), makes its move and flies home. It is only open to hits while it is out.
The boss song (232) plays for all three, the stage's second song (227) after the first two (`MM10_SOUND.md`; until 2027-01-01, issue 137, only the third had it here). Hits use the weakness chart (`mm6_weak_hit`) with the Robot Master of the same row.

## Here

- Rooms 1 and 2 do not end the stage. Room 2's floor is a switch group (`M10_SW_ARCHIVE`); room 3 calls `mm6_wily10_boss_down`.
- The room's gates (`k_gate10`) stay shut while the fight is on; he is held by his position as well (`ar_keep_him`).
- Stage RAM: 0-11 are the fight's while it runs (else `cyber_tick`'s), 12 the beaten rooms, 13 fight on. A restart clears 12 and 13.
- QA: `MM6_ARCHIVE_BALL=0-2` picks the ball.

## Differences

- One hit box for each object; the beam and the claw use a box over Mega Man.
- The hologram is drawn into the background in two colours, the wall's lines behind it. The room does not get dark.
- With more than four weapon sprites out, they and the balls at rest are shown every other frame.
- After a hit the machine takes no other for 20 frames.
- Falling leaves pass over the room's border.
- The last form's weapons keep their colours until the next form shoots.
