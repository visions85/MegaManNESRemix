# MM10 in the weakness chart

`src/mm6_weak.c` (`k_weak10`, `pick10`). Made 2026-12-22; the picks are open to change.

## Blade Man

MM10's own table (DOL $802EAEA0, a row for each boss of 22 weapon ids from 1; his number is 2): buster 1, full charge 3, Triple Blade 1,
weapon id 7 2, id 8 **5**; the rest 1. Ids 7 and 8 are the Commando Bomb's missile and blast (inferred: id 8 alone breaks the
"BRECK_BLOCK_CB" blocks). So he is weak to explosives, 4 a hit, a little less than the Commando Bomb:

| Game | Weapon |
|---|---|
| MM1 | Hyper Bomb |
| MM2 | Crash Bomber |
| MM3 | Hard Knuckle |
| MM4 | Drill Bomb |
| MM5 | Napalm Bomb |
| MM6 | Flame Blast |
| MM9 | Black Hole Bomb |

Seen in fights: Hard Knuckle, Napalm Bomb and Black Hole Bomb 4, buster and Triple Blade 1. The table alone was checked for the others.

## The other seven

Their rows follow his in stage order (numbers 3-9). Each has one weapon well above the rest, and which one it is follows from the ids: 3 Triple
Blade, 4 Water Shield, 5-6 Chill Spike, 7-8 Commando Bomb, 9-10 Thunder Wool, 11 Rebound Striker, 12 Wheel Cutter, 13 Solar Blaze (3 and 7-8 known, the others
inferred: they are in stage order and give MM10's known circle of weaknesses). Weapons of the same kind stand in for it:

| Boss | MM10's own | MM1 | MM2 | MM3 | MM4 | MM5 | MM6 | MM9 | Damage |
|---|---|---|---|---|---|---|---|---|---|
| Pump Man | Thunder Wool 5 | Thunder Beam | Leaf Shield | Spark Shock | Skull Barrier | Charge Kick | Knight Crush | Plug Ball | 4 |
| Chill Man | Solar Blaze 3 | Fire Storm | Atomic Fire | Spark Shock | Pharaoh Shot | Napalm Bomb | Flame Blast | Magma Bazooka | 3 |
| Commando Man | Wheel Cutter 4 | Rolling Cutter | Quick Boomerang | Top Spin | Ring Boomerang | Gyro Attack | Yamato Spear | Hornet Chaser | 3 |
| Sheep Man | Rebound Striker 3, and more with its bounces ($80058374) | Rolling Cutter | Quick Boomerang | Gemini Laser | Ring Boomerang | Crystal Eye | Knight Crush | Hornet Chaser | 4 |
| Strike Man | Triple Blade 4 | Rolling Cutter | Metal Blade | Shadow Blade | Ring Boomerang | Gyro Attack | Silver Tomahawk | Hornet Chaser | 3 |
| Nitro Man | Chill Spike 5 | Ice Slasher | Bubble Lead | Needle Cannon | Rain Flush | Water Wave | Blizzard Attack | Splash Trident | 4 |
| Solar Man | Water Shield 6 | Ice Slasher | Bubble Lead | Top Spin | Rain Flush | Water Wave | Blizzard Attack | Splash Trident | 4 |

MM10's own weapons do MM10's own damage (`k_dmg10`): the number in the first column, 1 to the rest, and these: Commando Bomb's blast 5 to Blade Man
(the bomb itself 2), 2 to Pump Man and Nitro Man; Wheel Cutter 2 to Strike Man; Thunder Wool's lightning 2 to Nitro Man. Chill Spike's 5 is its
ice, Thunder Wool's 5 its lightning; the flying spike and the cloud do 1. Rebound Striker does 1 more to Sheep Man for each bounce.

Seen in fights: Wool on Pump, Blaze on Chill, Wheel on Commando, Striker on Sheep (3 to 7), Triple Blade and Wheel on Strike, Spike and Wool
on Nitro, Shield on Solar, Commando Bomb on Blade (2 and 5).

## MM10's weapons against the other games' bosses

One MM10 weapon for each row, from the row's theme (`pick10`): Rolling Cutter or Silver Tomahawk -> Triple Blade; Wind Storm -> Wheel Cutter;
Plant Barrier -> Water Shield; Super Arm or Knight Crush -> Rebound Striker; Ice Slasher -> Chill Spike, or Water Shield where Water Wave is the MM5
pick; Hyper Bomb -> Commando Bomb; Fire Storm -> Solar Blaze; Thunder Beam -> Thunder Wool. The damage is the row's; every other MM10 weapon
does 1. The table alone was checked, not each fight.

| Weapon | Weak to it (damage) |
|---|---|
| Triple Blade | Bubble 3, Flash 3, Metal 4, Crash 4, Magnet 4, Spark 3, Dust 3, Crystal 3, Elec 4, Yamato 3, Jewel 4, Doc Flash 3, Doc Bubble 3, Doc Crash 4, Doc Metal 3, Gamma phase 2 1, Mothraya 3, Cockroach Twin 2, Tako Trash 3, Wily Machine 4-1 2, Dark Man 2 2, Dark Man 3 2, Circring Q9 3, Wily Press 3, Wily Machine 5 3 |
| Water Shield | Heat 4, Air 4, Gemini 4, Pharaoh 2, Dive 3, Gravity 3, Star 3, Fire 3, Tomahawk 3, Plug 4, Fake Man 3, Mecha Dragon 3, Doc Air 3, Doc Heat 4, Dark Man 1 2 |
| Chill Spike | Quick 4, Snake 3, Alien 1, Doc Quick 3 |
| Commando Bomb | Hard 3, Toad 3, Drill 2, Stone 3, Guts 4, Concrete 3, Guts-Dozer 4, Square Machine 3, Metall Daddy 2, Wily Machine 4-2 3, Copy Robot 2, Dark Man 4 2 |
| Thunder Wool | Needle 4, Wave 3, Napalm 2, Ice 4, Knight 3, Tornado 4, Splash 4, Wily Machine 4, Kamegoro Maker 3, Yellow Devil MK-II 3, Holograph 4, Wily Machine 3 4, Cossack Catcher 2, Wily Capsule 1, Yellow Devil 3, Big Pets 3, Wily Capsule 2 |
| Rebound Striker | Top 4, Skull 3, Charge 3, Cut 4, Wind 3, Centaur 3, Galaxy 4, Gamma phase 1 2, CWU-01P bubble 10, Wily Machine 1-2 2 |
| Wheel Cutter | Shadow 4, Bright 3, Gyro 3, Flame 3, Magma 4 |
| Solar Blaze | Wood 4, Ring 2, Bomb 3, Blizzard 3, Plant 3, Hornet 4, Doc Wood 3, Wily Machine 1-1 3 |
