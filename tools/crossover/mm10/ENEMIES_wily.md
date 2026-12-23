# Wily's castle (st09-st0d): its own enemies and hazards

Code: `src/mm6_e10_wily.h`; each AI's comment has the routine addresses and numbers (Normal). HP: ours, one buster shot = 1. Wily 3's lift: `MM10_STAGES.md`.

| id, name | where (stage, pages) | what it does | set | class record | HP | contact |
|---|---|---|---|---|---|---|
| 01051000-2 PRESS | Wily 2: 9-11, 24-26 | pillar 48 x 192, falls every 400 frames, a variant 130 frames after the next; its foot hurts, under it he is crushed; no shot does anything | $47 | $80304DF8 | - | 26 |
| 01022500-2 SENSOR_RIGHT | Wily 2: 2 (two), 25 | once a life each: flies in from the right with a beam under it; the beam on Mega Man turns all belts round, then it flies off; shot in time it does not | $67 | $8030A54C (beam $8030A648) | 1 | 3 |
| 01021600 PUSH_ZAKO | Wily 2: 2, 5 | Nitro Man's 01021601, facing left | $35 | $802F94E0 | 6 | as there |
| 01020501 SU-JI-HORIZONTAL | Wily 4: 2-4 | Pump Man's (`ENEMIES_pump.md`) | - | - | - | - |
| 01051700 / 1 lamps | Wily 4: 5-7 | light over a teleporter, 4 frames on, 4 off, while it works (`mm6_wily10h_gate`) | $69 | $8030D8E0 | - | none |
| 01020700 MALL | Wily 5: 1-3, 8-10 | every 96 frames two drills beside Mega Man, one from below, one from above, through floor and ceiling | $0B | $802F1180 | 4 | 4 |

## The belts of Wily 2
17 runs, blocks $10C-$10E (left) and $11C-$11E (right), $100 a frame. All turn together: one switch group (`M10_SW_BELT`), shown and pushed by MM6's `$0340`
bits; a new life has them as the map does. For every object but Mega Man a belt is plain floor.

## Colours of the stock enemies
The byte at +4 of a stage's type record is the palette. It counts the set's palettes without the frozen look (0073EE, white, ACE6FF), wherever that stands in the
set. Castle stages take it from there (`pal10`, `vpal`), so some enemies have other colours than in the Robot Master's stage.

## Differences
- A press is drawn into the background: its greys go into a palette row the picture does not use, its orange foot takes the room's nearest colours.
- Its solid side is one box (MM6's biggest), kept beside Mega Man; MM10's is the whole pillar.
- A drill's way inside a wall is a wait at the next surface (same time), not an unseen object on its way.
- The dust of a drill is left out when 12 or more objects are there.
- While a sensor is in view it has its colours: the pusher beside it on page 2 then has a blue lamp instead of a red one.
- Drills pile up (a pair lives longer than the 96 frames to the next); with all 14 object places taken a pair is left out.

## Seen (QA runs, 2026-12-22)
Press: 26 from the foot, crushed, solid at its side, clock from 0 after a death. Sensor: 3, one shot, belts turned and carrying him the other way, back after a
death, unturned when it is shot first. Drill: 4, four shots, back after a death and after leaving. Ball (Wily 4): 4. Lamps: pages 5-7. Not watched: that a sensor
stays away when he leaves its page and comes back.
