# How the Mega Man 9 stages differ from Mega Man 9

Every known difference from the Wii game, in one list. **Keep it up to date**: a change that adds, removes or finds a difference edits
this file in the same commit. `MM9_STAGES.md` says how things work; this file only says what is not the same.

- **limit**: NES hardware or MM6's engine; stays unless someone finds a trick.
- **choice**: we decided it; can be changed.
- **to do**: simply not made yet.

State: 2026-12-19, branch `crossover/mm9-select`, with the work of `crossover/mm9` (music, sounds, Concrete Shot) merged into it.

## Everywhere

| Difference | Kind |
|---|---|
| Mega Man's own sounds (shot, jump, landing, damage), hits on enemies and the boss's energy bar sound like MM6's | choice |
| The continue screen plays one of the six NES games' songs, not MM9's | choice |
| Only Concrete Man gives a weapon (Concrete Shot); the other seven bosses give none | to do |
| The intro screen before a boss stage is MM6's | to do |
| Bushes, waterfalls, clouds and false floors are in front of Mega Man and the other sprites in whole 8 x 8 px parts: a part half in front goes to the side with the larger share | limit |
| While a room change scrolls, nothing is in front of the sprites | limit |
| Moving colours (water, lava, lights) stand still for the few frames in which MM6 sends graphics, as at a restart | limit |
| A room is one 16 px row taller: the top row repeats the room above | limit |
| Colours are the nearest NES ones, at most four background palettes in view; where a room needs a fifth, a few cells take the nearest other palette (list below) | limit |
| Enemies that share a room may share a sprite colour row, so some have colours not their own: Magma 10 cases, Hornet 8, Plug 9, Jewel 6, Tornado 4, Splash 4, Galaxy 0 | limit |
| More than 8 sprites on a line flicker (the NO FLICKER option stops it) | limit |
| At most 14 objects at once (enemies, shots and moving parts together); what does not fit is not made | limit |
| One hit box per enemy, where MM9 uses several | choice |
| Item drops follow MM6's roll, with small screws added at MM9's rate. MM9's own table (DOL `$80264FC0`, out of 256 kills) is: small life 24, large life 16, small weapon energy 24, large 16, small screw 24, 1-up 1, nothing 151 | choice |
| Enemies can also drop W, E and M tanks (1 in 384, 576 and 1536 kills); MM9's drop none | choice |
| Explosions are MM6's | choice |
| Enemies do not react to MM9's own weapons | to do |
| Energy tanks stop at 4 | choice |

Cells in another palette (`MM6X_LAYOUT=1` prints them): Hornet pages 9, 11; Galaxy 3; Tornado 16, 20, 21, 24, 25; Jewel 15; Splash 17, 21.

## Bosses

| Difference | Kind |
|---|---|
| Weaknesses: MM9's are MM9 weapons, of which only Concrete Shot is here. Each boss is weak to one weapon of MM1-6 each that is like the MM9 one (`k_weak9` in `src/mm6_weak.c`) | choice |
| Damage from those: 4 (Concrete Man 3); the same 4 from Concrete Shot on Galaxy Man | choice |
| Magma Man's fire is put out by any hit of 4 or more, which is what the weapons of `k_weak9` do; in MM9 wind or water does it | choice |

| Boss | MM9's weakness | Weak here to |
|---|---|---|
| Magma Man | Tornado Blow | Ice Slasher, Air Shooter, Top Spin, Rain Flush, Water Wave, Wind Storm |
| Hornet Man | Magma Bazooka | Fire Storm, Atomic Fire, Spark Shock, Pharaoh Shot, Napalm Bomb, Flame Blast |
| Galaxy Man | Concrete Shot | Concrete Shot, Super Arm, Crash Bomber, Hard Knuckle, Dust Crusher, Power Stone, Knight Crusher |
| Tornado Man | Plug Ball | Thunder Beam, Metal Blade, Spark Shock, Drill Bomb, Gravity Hold, Knight Crusher |
| Jewel Man | Black Hole Bomb | Hyper Bomb, Metal Blade, Magnet Missile, Drill Bomb, Gravity Hold, Silver Tomahawk |
| Splash Woman | Hornet Chaser | Thunder Beam, Quick Boomerang, Magnet Missile, Dive Missile, Gyro Attack, Yamato Spear |
| Plug Man | Jewel Satellite | Super Arm, Leaf Shield, Hard Knuckle, Skull Barrier, Star Crash, Plant Barrier |
| Concrete Man | (see `k_weak9`) | Hyper Bomb, Crash Bomber, Hard Knuckle, Drill Bomb, Napalm Bomb, Flame Blast |

## Single stages

| Stage | Difference | Kind |
|---|---|---|
| Magma | Dragon: only the skull, three flames and the tail flame; no spine or legs (MM9: 11 sprites, up to 176 x 57 px). It flickers | limit |
| Magma | Dragon: Mega Man is stopped 24 px before the right edge while it lives; MM9 has a gate there | choice |
| Jewel | Swings: the platform and its rope are one object, with four of the rope's rings drawn (MM9: 5 objects) | limit |
| Splash | Octopus: its ink does not blacken Mega Man (how MM9 does it was looked for in its code and not found) | to do |
| Splash | The file has a third set of moving colours that nothing in MM9's code was found to use; it is left out | choice |
| Tornado | The sky changes from clear to night (page 11) and to storm (page 16) in steps of 16 frames; MM9's own speed was not found | choice |
| Tornado | Rope platforms: Mega Man stands upright on them; MM9 turns him round the rope | to do |
| Plug | Shadow: after a jump at a wall it presses against the wall again first; MM9's paces on | choice |
| Concrete | Elephant: its body is drawn in the background and follows one frame late | limit |
| Concrete | Eggs and small birds drop nothing | choice |
| Concrete | Pit robot: its shot and rubble have MM6's sounds; no call for MM9's was found | choice |
| Jewel | Stone head: its thuds are MM6's sound | to do |

## Not checked against the Wii game

Not known differences, but nobody has compared them yet:

- the seven stages played from start to finish (only single rooms and boss rooms were tested);
- the music and sound effects against a recording of the Wii game;
- the welding robot taking damage from behind;
- whether placed items fall in MM9 (here they stay where they are).
