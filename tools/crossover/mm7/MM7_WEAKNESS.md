# MM7 in the weakness chart

`src/mm6_weak.c` (`k_weak7`, `k_dmg7`, `pick7`). Made 2026-12-27; the picks are open to change.

## MM7's Robot Masters

MM7's own weapons do what they do to them in Rockman 7 FC, a tenth of its numbers (`k_dmg7`): two numbers where the weapon has a lesser and a full hit
(plain and charged coil, splinter and whole cracker, half and whole bolt, small and big wave). 0: it bounces off.

| Boss | Danger Wrap | Wild Coil | Freeze Cracker | Slash Claw | Thunder Bolt | Junk Shield | Scorch Wheel | Noise Crush |
|---|---|---|---|---|---|---|---|---|
| Burst | 0 | 1 / 1 | **3 / 4** | 1 | 1 / 1 | 1 | **4** | 1 / 2 |
| Spring | 1 | 0 | 1 / 1 | **4** | 0 | 1 | 1 | 1 / 2 |
| Freeze | 1 | 1 / 1 | 0 | 1 | 1 / 1 | **4** | 3 | 1 / 2 |
| Slash | 0 | 1 / 1 | **4 / 6** | 1 | 1 / 1 | 1 | 4 | 1 / 2 |
| Cloud | **4** | 1 / 1 | 1 / 1 | 1 | 2 / 2 | 1 | 1 | 1 / 2 |
| Junk | 1 | 1 / 1 | 1 / 1 | 2 | **4 / 4** | 1 | 0 | 1 / 2 |
| Turbo | 1 | 1 / 1 | 1 / 1 | 1 | 0 | 1 | 0 | **3 / 6** |
| Shade | 1 | **3 / 6** | 1 / 1 | 1 | 1 / 1 | 1 | 1 | 0 |

Weapons of the other games of the same kind as the one in bold stand in for it; the damage is that weapon's plain hit, 4 at most:

| Boss | Theme | MM1 | MM2 | MM3 | MM4 | MM5 | MM6 | MM9 | MM10 | Damage |
|---|---|---|---|---|---|---|---|---|---|---|
| Burst | fire (Scorch Wheel) | Fire Storm | Atomic Fire | Needle Cannon | Pharaoh Shot | Napalm Bomb | Flame Blast | Magma Bazooka | Solar Blaze | 4 |
| Spring | blades (Slash Claw) | Rolling Cutter | Metal Blade | Shadow Blade | Ring Boomerang | Gyro Attack | Silver Tomahawk | Hornet Chaser | Triple Blade | 4 |
| Freeze | shields and heavy things (Junk Shield) | Super Arm | Leaf Shield | Hard Knuckle | Skull Barrier | Star Crash | Plant Barrier | Jewel Satellite | Water Shield | 4 |
| Slash | cold (Freeze Cracker) | Ice Slasher | Bubble Lead | Gemini Laser | Rain Flush | Crystal Eye | Blizzard Attack | Splash Trident | Chill Spike | 4 |
| Cloud | what bursts or gets up to him (Danger Wrap) | Hyper Bomb | Crash Bomber | Magnet Missile | Dive Missile | Napalm Bomb | Wind Storm | Tornado Blow | Wheel Cutter | 4 |
| Junk | current, heat, weight (Thunder Bolt) | Thunder Beam | Metal Blade | Spark Shock | Pharaoh Shot | Gravity Hold | Centaur Flash | Plug Ball | Thunder Wool | 4 |
| Turbo | what makes the air shake (Noise Crush) | Super Arm | Air Shooter | Top Spin | Rain Flush | Gyro Attack | Wind Storm | Tornado Blow | Wheel Cutter | 3 |
| Shade | what jumps, creeps or kicks (Wild Coil) | Super Arm | Quick Boomerang | Search Snake | Pharaoh Shot | Charge Kick | Knight Crush | Concrete Shot | Rebound Striker | 3 |

(Super Arm: in Rockman 7 FC it is 2 to Turbo Man and 4 to Shade Man.) Everything else does the buster's 1.

## The castle's bosses

`k_castle7` in `src/mm6_weak.c`, made 2026-12-28 in the same way: MM7's weapons do a tenth of what they do in Rockman 7 FC, the lesser and the full hit. The buster does 1,
fully charged 3. (Rockman 7 FC gives the Capsule nothing for a small shot and 1 for a full charge: see `STAGE_wily4.md`.)

| Boss | Danger Wrap | Wild Coil | Freeze Cracker | Slash Claw | Thunder Bolt | Junk Shield | Scorch Wheel | Noise Crush |
|---|---|---|---|---|---|---|---|---|
| Bass (Wily 1) | **2** | 1 / 2 | 1 / 2 | 1 | **2 / 2** | 1 | **2** | **2 / 2** |
| Guts Man's machine (Wily 1) | 0 | 0 | 0 | **2** | 0 | 0 | 0 | 0 |
| Super Bass (Wily 2) | **2** | 1 / 2 | 1 / 2 | 1 | **2 / 2** | 1 | **2** | **2 / 2** |
| The turtle (Wily 2) | 1 | **2 / 3** | 0 | 0 | 0 | 0 | 0 | 0 |
| Hannya Ned (Wily 3) | 0 | 0 | 0 | **3** | 0 | 2 | 0 | 2 / 4 |
| Wily Machine (Wily 4) | 0 | 0 | 1 / 1 | 0 | **2 / 2** | 0 | **2** | 0 |
| Wily Capsule (Wily 4) | 0 | **1 / 2** | 1 / 1 | 0 | 0 | 0 | 0 | 0 |

Guts Man's rock, sent back at him by the Slash Claw or a full Noise Crush, takes 4 from him (`mm6_b7_guts.h`).

| Boss | Theme | MM1 | MM2 | MM3 | MM4 | MM5 | MM6 | MM9 | MM10 | Damage |
|---|---|---|---|---|---|---|---|---|---|---|
| Bass | heavy blows | Super Arm | Crash Bomber | Hard Knuckle | Dust Crusher | Power Stone | Knight Crush | Concrete Shot | Rebound Striker | 3 |
| Guts Man's machine | blades (Slash Claw) | Rolling Cutter | Metal Blade | Shadow Blade | Ring Boomerang | Gyro Attack | Silver Tomahawk | Hornet Chaser | Triple Blade | 2 |
| Super Bass | shields and heavy things, as Freeze Man | Super Arm | Leaf Shield | Hard Knuckle | Skull Barrier | Star Crash | Plant Barrier | Jewel Satellite | Water Shield | 2 |
| The turtle | what bounces, bursts or runs along the ground (Wild Coil) | Hyper Bomb | Crash Bomber | Search Snake | Pharaoh Shot | Charge Kick | Knight Crush | Black Hole Bomb | Commando Bomb | 3 |
| Hannya Ned | blades (Slash Claw) | Rolling Cutter | Metal Blade | Shadow Blade | Ring Boomerang | Gyro Attack | Silver Tomahawk | Hornet Chaser | Triple Blade | 3 |
| Wily Machine | current and heat, as Junk Man | Thunder Beam | Metal Blade | Spark Shock | Pharaoh Shot | Gravity Hold | Centaur Flash | Plug Ball | Thunder Wool | 2 |
| Wily Capsule | what jumps up to it, as Shade Man | Super Arm | Quick Boomerang | Search Snake | Pharaoh Shot | Charge Kick | Knight Crush | Concrete Shot | Rebound Striker | 2 |

## MM7's weapons against the other games' bosses

One MM7 weapon for each row, from the row's theme (`pick7`): Hyper Bomb -> Danger Wrap; Wind Storm -> Noise Crush; Plant Barrier -> Junk Shield;
Rolling Cutter -> Slash Claw; Super Arm -> Wild Coil; Ice Slasher -> Freeze Cracker; Fire Storm -> Scorch Wheel; Thunder Beam -> Thunder Bolt. Without
an MM1 pick the MM6 one decides (Yamato Spear or Silver Tomahawk -> Slash Claw, Blizzard Attack -> Freeze Cracker, Flame Blast -> Scorch Wheel, Knight
Crush -> Wild Coil, Centaur Flash -> Thunder Bolt). The damage is the row's; every other MM7 weapon does 1. 0: the boss's own code rates the hit.

| Weapon | Weak to it (damage) |
|---|---|
| Danger Wrap | Gemini 4, Hard 3, Shadow 4, Toad 3, Drill 2, Stone 3, Guts 4, Picopico-kun 0, Guts-Dozer 4, Boobeam Trap 0, Square Machine 3, Metall Daddy 2, Wily Machine 4-2 3, Copy Robot 2, Dark Man 4 2, Jewel 4, Concrete 3, Blade 4 |
| Wild Coil | Top 4, Skull 3, Charge 3, Cut 4, Wind 3, Centaur 3, Gamma phase 1 2, CWU-01P bubble 10, Wily Machine 1-2 2, Galaxy 4 |
| Freeze Cracker | Heat 4, Quick 4, Snake 3, Pharaoh 2, Star 3, Fire 3, Mecha Dragon 3, Alien 1, Doc Quick 3, Doc Heat 4, Dark Man 1 2, Nitro 4, Solar 4 |
| Slash Claw | Flash 3, Metal 4, Spark 3, Dust 3, Crystal 3, Elec 4, Yamato 3, Doc Flash 3, Doc Metal 3, Circring Q9 3, Wily Machine 5 3, Commando 3, Sheep 4, Strike 3 |
| Thunder Bolt | Bubble 3, Needle 4, Magnet 4, Wave 3, Napalm 2, Ice 4, Knight 3, Wily Machine 4, Doc Bubble 3, Kamegoro Maker 3, Yellow Devil MK-II 3, Holograph 4, Wily Machine 3 4, Mothraya 3, Cockroach Twin 2, Cossack Catcher 2, Tako Trash 3, Wily Machine 4-1 2, Wily Capsule (MM4) 1, Yellow Devil 3, Big Pets 3, Wily Press 3, Wily Capsule (MM5) 2, Tornado 4, Splash 4, Pump 4 |
| Junk Shield | Air 4, Dive 3, Gravity 3, Tomahawk 3, Doc Air 3, Gamma phase 2 1, Plug 4, Fake Man 3 |
| Scorch Wheel | Wood 4, Ring 2, Bomb 3, Blizzard 3, Plant 3, Doc Wood 3, Wily Machine 1-1 3, Dark Man 2 2, Hornet 4, Chill 3 |
| Noise Crush | Crash 4, Bright 3, Gyro 3, Flame 3, Doc Crash 4, Dark Man 3 2, Magma 4 |
