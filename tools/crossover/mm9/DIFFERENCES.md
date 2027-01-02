# How the Mega Man 9 stages differ from Mega Man 9

Every known difference from the Wii game, in one list. **Keep it up to date**: a change that adds, removes or finds a difference edits
this file in the same commit. `MM9_STAGES.md` says how things work; this file only says what is not the same.

- **limit**: NES hardware or MM6's engine; stays unless someone finds a trick.
- **choice**: we decided it; can be changed.
- **to do**: simply not made yet.

State: 2026-12-20, branch `crossover/mm9-select`, with the work of `crossover/mm9` (music, sounds, Concrete Shot) merged into it. Nothing is "to do" any
more.

## Everywhere

| Difference | Kind |
|---|---|
| Stage sounds are MM9's own since 2026-12-21 (user: "Bring over mm9 and mm10 stage sounds"): shot, landing, damage, death, deflect, hits, 1-up / tank, boss door, energy and the boss's bar, beam in / out, water (`wii_stage_sound` in `src/mm6_music.c`; table in `tools/crossover/mm10/MM10_SOUND.md`). MM6's ENERGY tick plays MM9's 0.7 s SE_ENERGY once per refill rather than per tick (where MM9 plays it per refill was not traced); a boss's bar is told from Mega Man's by the boss song playing, so an E-tank in a boss fight sounds like the boss bar. Still MM6's: the pause menu, Rush, Beat, charging, and the boss intro (MM6's scene) | choice |
| A blocked shot's clink (SE_REFLECT) leaves the music whole, in every game's stages (user, 2026-12-27: `../STAGE_SOUNDS.md`); in MM9 it takes the channels its table gives it | choice |
| The continue screen plays one of the six NES games' songs, not MM9's | choice |
| The screen that shows a new weapon is MM6's, as for the bosses of MM1-5: the weapon's name and colours, MM9's tune, and Mega Man firing it. Each game's own screen comes later, for all games together (user, 2026-12-20). MM9's: code 80098004, same picture file as the boss intro (`st_start.bin`) | choice |
| Boss intro: the stars' speeds are our own, in MM9's range; it fades in the NES's few steps; Galaxy Man's extra colour effect on it is left out | choice |
| A Robot Master's entrance pose runs while the energy bar fills (MM9: before it) and changes only every 4th frame, as MM6 steps it: each picture is within a few frames of MM9's time, but none is shorter than 4 frames (Fake Man's flicker is 2 in MM9, so he has fewer of its pictures). Until 2026-12-24 the poses ran at a quarter of the speed and never ended | limit |
| Bushes, waterfalls, clouds and false floors are in front of Mega Man and the other sprites in whole 8 x 8 px parts: a part half in front goes to the side with the larger share | limit |
| While a room change scrolls, nothing is in front of the sprites | limit |
| A room is one 16 px row taller: the top row repeats the room above | limit |
| Colours are the NES ones that look nearest in this renderer (one table for MM9 and MM10, `mm6_select_mm9_color`: their files hold another NES palette than ours; user, 2026-12-22: MM9 to match MM10), at most four background palettes in view; where a room needs a fifth, a few cells take the nearest other palette (list below) | limit |
| Enemies that share a room may share one of the console's sprite colour rows (Magma 10 cases, Hornet 8, Plug 9, Jewel 6, Tornado 4, Splash 4, Galaxy 0). The picture has their own colours all the same: "Extra colours" in `MM9_STAGES.md` | limit, not seen in the picture |
| Mets, birds, plasma balls and the cannons' small parts take a sprite colour row while no enemy in view needs it (`WISH`, `wish_colours` in `mm6_enemies9x.c`; issue 25), else MM6's skin colour; the picture has their own colours in both cases | limit, not seen in the picture |
| More than 8 sprites on a line flicker (the NO FLICKER option stops it) | limit |
| At most 14 objects at once (enemies, shots and moving parts together); what does not fit is not made | limit |
| One hit box per enemy, where MM9 uses several | choice |
| Item drops follow MM6's roll, with small screws added at MM9's rate. The same in every game's stages, mid-bosses and enemies that fall apart too (user, 2026-12-26; `en_screw`). MM9's own table (DOL `$80264FC0`, out of 256 kills) is: small life 24, large life 16, small weapon energy 24, large 16, small screw 24, 1-up 1, nothing 151 | choice |
| Enemies can also drop W, E and M tanks (1 in 384, 576 and 1536 kills); MM9's drop none | choice |
| Explosions are MM6's | choice |
| MM9's weapons do the same damage to every ordinary enemy (their own power, 1 to 4); whether some enemies take more or less in MM9 was not looked into | choice |
| The shop sells up to 9 M-tanks (MM9: 1), as every tank holds 9 here, and W-tanks too (30 screws, up to 9; its icon is the energy tank's with a W); the items stand in two rows (user, 2026-12-21) | choice |
| The shop also sells the Power Shield, Step Booster (both MM8), Tank Charger, Blue Hair, Proto Man and Bass, and scrolls right (user, 2026-12-22; `../PAUSE_MENU.md`); to Bass, a double jump (user, 2026-12-26) | choice |
| In widescreen, enemies come in at the edge of the wide picture; bosses, mid-bosses, lifts and other stage machinery wait for the 4:3 edge as before (`mm6_en9x_side` in `src/mm6_gimmicks9x.h`). MM9's picture is 4:3; in 4:3 nothing changes | choice |
| In widescreen the picture leans towards the side where the Wily 2 shark is cut at the 4:3 edge: left for its tail and body, right for its head (`mm6_en9x_boss_side` in `src/mm6_enemies9x.c`). Drawing only | choice |
| In widescreen a boss is fought in the middle of the picture, with the way in at the left dimmed and the right side black (dimmed, where the stage goes on there) (`arena`, `centered`, `shade` in `src/mm6_world.c`); the Wily 2 shark keeps its own view, above. Drawing only | choice |
| In widescreen each doorway shows one boss door: the first until it opens, then the second, which shuts behind Mega Man (`doors` in `src/mm6_world.c`). The stage data has both shut; a 4:3 picture only ever shows one. Drawing only | choice |
| In widescreen Endless Attack's screen count stands at the wide picture's right edge, as the energy meters stand at its edges (`mm6_end9_paint` in `src/mm6_end9.c`); in 4:3 it is where it was | choice |
| Mega Man moves as in MM6: he jumps off at 4.87 px a frame (MM9: 5) and walks 1.3 (MM9: 1.375), so a jump is about 2 px lower and 4 px shorter | choice |
| Solid objects push him off sideways when he is less over their edge than he has fallen into them (MM6); MM9 lands him by however little. Only Concrete Man's moving blocks have MM9's rule (issue 46) | limit |

Cells in another palette (`MM6X_LAYOUT=1` prints them): Hornet pages 9, 11; Galaxy 3; Tornado 16, 20, 21, 24, 25; Jewel 15; Splash 17, 21; Wily 2 page 20 (30 cells).

## Weapons

| Difference | Kind |
|---|---|
| Black Hole Bomb drags in every game's ordinary enemies, as MM9's does (2026-12-26). Not dragged, only hurt once: mid-bosses, enemies wider than 40 px, enemies only the castles of MM1-5 have, and everything while a boss's energy bar shows. Beams, blocks and generators stay where they are; larger enemy shots are dragged too and vanish in the middle | choice |
| An enemy dies when the middle of its hit box reaches the hole's middle; MM9 uses the enemy's own middle | limit |
| The open Black Hole Bomb breaks MM2's Crash Bomber walls, as every other game's bombs do here (user, 2026-12-21); MM9 has no such walls. Magma Bazooka is not counted as an explosive | choice |
| It also breaks MM3's castle walls for Hard Knuckle. Magma Bazooka melts the ice in MM6's stages (Blizzard Man pages 3 and 9, Wily 2 pages 4 and 18), as Flame Blast does, and Concrete Shot freezes the flame pillars in MM1's Fire Man stage, as Ice Slasher does (user, 2026-12-27) | choice |
| The MM9 weapons hurt the bosses of MM1-MM6 too: each boss is weak to one of them, with the themed damage of the other games' picks (`pick9` in `src/mm6_weak.c`, chart in `tools/crossover/weapons/MM9_WEAKNESS.md`); the others do 1 | choice |
| Hit boxes are the nearest of MM6's | limit |
| Weapons that cost half a unit take one unit every second shot | limit |
| Black Hole Bomb's two sounds were picked from a gap in MM9's list of sounds; no call for them was found | choice |
| Concrete Shot: every ordinary enemy up to 40 px wide can become a block (MM9 lists 37 kinds); conveyor belts do not move blocks | choice |
| The Copy Robot (MM1) cannot use Tornado Blow and Jewel Satellite | choice |

## Bosses

| Difference | Kind |
|---|---|
| MM9's own weapons do MM9's damage (`k_dmg9` in `src/mm6_weak.c`). On top of that each boss is weak to one weapon of each of MM1-6 that is like the MM9 one (`k_weak9`) | choice |
| Damage from the MM1-6 ones: 4 (Concrete Man 3) | choice |
| Magma Man's fire is put out by any hit of 4 or more, which is what the weapons of `k_weak9` do; in MM9 wind or water does it | choice |

| Boss | MM9's weakness (here too) | Weak here also to |
|---|---|---|
| Magma Man | Tornado Blow | Ice Slasher, Air Shooter, Top Spin, Rain Flush, Water Wave, Wind Storm |
| Hornet Man | Magma Bazooka | Fire Storm, Atomic Fire, Spark Shock, Pharaoh Shot, Napalm Bomb, Flame Blast |
| Galaxy Man | Concrete Shot | Super Arm, Crash Bomber, Hard Knuckle, Dust Crusher, Power Stone, Knight Crusher |
| Tornado Man | Plug Ball | Thunder Beam, Metal Blade, Spark Shock, Drill Bomb, Gravity Hold, Knight Crusher |
| Jewel Man | Black Hole Bomb | Hyper Bomb, Metal Blade, Magnet Missile, Drill Bomb, Gravity Hold, Silver Tomahawk, MM10's Triple Blade |
| Splash Woman | Hornet Chaser | Thunder Beam, Quick Boomerang, Magnet Missile, Dive Missile, Gyro Attack, Yamato Spear |
| Plug Man | Jewel Satellite | Super Arm, Leaf Shield, Hard Knuckle, Skull Barrier, Star Crash, Plant Barrier |
| Concrete Man | Laser Trident | Hyper Bomb, Crash Bomber, Hard Knuckle, Drill Bomb, Napalm Bomb, Flame Blast |

## Single stages

| Stage | Difference | Kind |
|---|---|---|
| all | Mega Man moves $14C a frame in the air, as in MM6; MM9 has $160. Only Endless Attack's segment 13 has MM9's speed, and its fall from a ladder that starts at rest | choice |
| Magma | Dragon: only the skull, three flames and the tail flame; no spine or legs (MM9: 11 sprites, up to 176 x 57 px). It flickers | limit |
| Magma | Dragon: Mega Man is stopped 24 px before the right edge while it lives; MM9 has a gate there | choice |
| Jewel | Swings: the platform and its rope are one object, with four of the rope's rings drawn (MM9: 5 objects) | limit |
| Splash | The file has a third set of moving colours that nothing in MM9's code was found to use; it is left out | choice |
| Tornado | The sky changes from clear to night (page 11) and to storm (page 16) in steps of 16 frames; MM9's own speed was not found | choice |
| Tornado | Rope platforms: while Mega Man goes round the rope, shots and enemies still meet him where he would stand, on top. He can only jump meanwhile, as in MM9 (its player state 12, $800AF4D0: no weapon, no walking) | choice |
| Tornado | The turn of Bass and of Mega Man in an armour is made up from their other pictures: no game has one | choice |
| Plug | Shadow: always Mega Man's; MM9 has Proto Man's for Proto Man and one without a helmet | choice |
| Concrete | Elephant: its body is drawn in the background and follows one frame late | limit |
| Concrete | Eggs and small birds drop nothing | choice |
| Concrete | Pit robot: its rubble has MM6's sound; no call for MM9's was found (its shot has MM9's since issue 96) | choice |
| Concrete | Wet concrete: MM6's throw back (about 15 px) comes first, MM9 stops him at once | limit |
| Concrete | The elephant's ball loses tiles while he stands on the same lines (8 sprites a line; the NO FLICKER option stops it) | limit |
| Hornet | The floor a rolled-out party horn leaves behind it, past its first three cells, holds from above only: he can jump up through it (MM9: solid). Everything else of it is MM9's since 2027-01-01 (issue 141) | limit |

## Wily's castle

| Stage | Difference | Kind |
|---|---|---|
| all | Weapon energy is filled up at the start of each stage; MM9's rule was not looked up | choice |
| Wily 1 | The boss doors are MM6's | choice |
| Wily 1 | Boss: totems and balls that stand still are drawn in the background in three colours each (MM9: about eight); a rolling ball and a totem walking in are sprites | limit |
| Wily 1 | Boss: a ball stops at a multiple of 8 px | limit |
| Wily 1 | Boss: a totem's shot waits a frame or more when all of MM6's object places are taken | limit |
| Wily 1 | Boss: its shots are not drawn into a black hole, and no weapon destroys them (in MM9 two can) | choice |
| Wily 1 | Boss: weapons of MM1-6 roll a ball by the strength of their hit on an enemy; only the buster hurts a totem itself | choice |
| Wily 1 | The storm's lightning goes on from room to room; MM9 starts it again in a new zone | choice |
| Wily 1, 2 | Wily 1 has 3 cases, Wily 2 has 6, of enemies that share a sprite colour row. The row takes the colours of whoever is in view; with both in view the picture has each in its own ("Extra colours" in `MM9_STAGES.md`) | limit, not seen in the picture |
| Wily 1 | Lava across a room moves in 8 px steps (MM9: 4.75 px a frame) and is drawn only where the background is empty | limit |
| Wily 1 | Lava across a room: the warning light blinks off where MM9's turns another colour; no small effect near Mega Man when he is just above or below hot lava | choice |
| Wily 1 | Lava turned to stone blinks in the lava's colours in its last second; MM9's two colours there were not compared | choice |
| Wily 1 | Police robot: one hurt box with its shield in front, where MM9 has body, head and shield | choice |
| Wily 4 | Teleporters: MM9 fades out and in; here MM6 loads the room, and Mega Man ends the way as the last bit of its beam | choice |
| Wily 4 | The ninth teleporter has a glass tube like the other eight, once they are beaten; MM9 shows only its blinking light over the platform (user, 2027-01-01, issue 137) | choice |
| Wily 4 | Rematches: the Robot Master comes in with MM6's drop and energy bar, as in his own stage | choice |
| Wily 4 | Rematches: the life he leaves comes two seconds after him, when his explosion is over; it is MM6's large life | choice |
| Wily 4 | Beams: the damage box is one 16 px piece that follows Mega Man up and down, so nothing but him is hit by them | choice |
| Wily 4 | Last fights: the machine, its jaw and the capsule are drawn in the background. Every 16 x 16 cell has one of three rows of three colours, so some pixels have the nearest colour (grey becomes white or lilac, two kinds of orange) | limit |
| Wily 4 | Machine with its skull: while its glow shows there are up to 28 tiles too many, so tiles that differ in a few pixels are drawn as one; single dots are off | limit |
| Wily 4 | The glow under the machine is orange and white; MM9's has red and cream too | limit |
| Wily 4 | Eggs have no black outline and cracks show what is behind them | choice |
| Wily 4 | Machine: one box that follows Mega Man stands for its nine boxes, and one box over its body turns shots away; shots fly through head and tail | choice |
| Wily 4 | A Black Hole Bomb or Tornado Blow that meets an egg breaks it at once; flames and balls are not moved by these weapons | choice |
| Wily 4 | The machine's quake holds Mega Man still for 16 frames when he stands; MM9's own state for it was not compared | choice |
| Wily 4 | Last fights: MM9's own weapons do what its damage table says (Concrete Shot 4 to the machine, Plug Ball 3 to the capsule, else 1); the table's third column is taken for the full charge; weapons of MM1-6 do their usual damage | choice |
| Wily 4 | A part that is hit turns the whole machine (or capsule) white for a few frames | limit |
| Wily 4 | The capsule fades in four steps and has one hurt box for MM9's two | limit |
| Wily 4 | The last fights' song is $19, taken by its name in the sound file, not traced in the code | choice |
| Wily 2 | Page 8, the spikes before the shaft: Mega Man moves $18C a frame in the air there (MM9 $160, MM6 $14C). With MM9's own speed he was still 0.4 px short under the wall; the boxes were not compared | choice |
| Wily 2 | The shutters of the corridor to the boss open and close while Mega Man walks; MM9's stop him | choice |
| Wily 2 | Boss: the shark is drawn in the background. Every 16 x 16 cell has one of three rows of three colours, so a few pixels have the nearest colour (grey becomes black, cream becomes gold) | limit |
| Wily 2 | Boss: a part that is hit turns white for two frames, the rest of the shark does not | limit |
| Wily 2 | Boss: the tail fades in over 32 frames in four steps; MM9's length was not read | choice |
| Wily 2 | Boss: every part's energy bar fills step by step. In MM9 those of the body and the head are full at once | choice |
| Wily 2 | Boss: weapons hurt it by the common rule for MM9's enemies, not by its own row of MM9's damage table | choice |
| Wily 2 | Boss: one box that follows Mega Man stands for the many boxes of its hull; shots fly through the hull | choice |
| Wily 3 | The two floor shutters before the boss open under Mega Man, a cell every 4 frames, and close above him in the next room. MM9's own timing was not read | choice |
| Wily 3 | Boss: the Twin Devil's pieces at rest are drawn in the background, the balls on their way are sprites. A 16 x 16 cell with pieces of both colours shows them in one of the two | limit |
| Wily 3 | Boss: the eye's red is a sprite over the background; white and cream in the pieces become light green | limit |
| Wily 3 | Boss: one box around the pieces at each side stands for a box on every piece | choice |
| Wily 3 | Boss: weapons hurt it by the common rule for MM9's enemies, not by its own row of MM9's damage table | choice |
| Wily 3 | Boss: the stage is cleared 180 frames after its end; MM9's wait was not read | choice |
| Wily 3 | Floating: he is pushed back by each shot. MM9's own sideways push was read from how it is used, not traced to what starts it | choice |

## Not checked against the Wii game

Not known differences, but nobody has compared them yet:

- the seven stages played from start to finish (only single rooms and boss rooms were tested);
- the boss intro, the seven newer weapons and the turn round the rope: made from MM9's code and pictures, not from a recording;
- Jewel Satellite taking enemy shots (it uses Black Hole Bomb's routine, which was seen to work), and shields turning the new weapons away;
- the music and sound effects against a recording of the Wii game;
- the welding robot taking damage from behind;
- whether placed items fall in MM9 (here they stay where they are).

## Hero and Superhero Mode

| Difference | Kind |
|---|---|
| Chosen for each stage: picking a stage (or the castle) on the MM9 page asks normal, Hero or Superhero and shows which are cleared; MM9 asks once, when a game begins | choice |
| One save holds all three versions: each has its own cleared stages, castle progress and placed energy tanks; weapons and screws are shared. A boss beaten in any version shows as beaten on the page and gives its weapon; the castle opens when all eight are beaten, in any mix of versions | choice |
| Enemies of two kinds that share a sprite colour row are more frequent: colour clashes a stage (normal / Hero / Superhero): Magma 10 / 23 / 28, Hornet 8 / 23 / 18, Galaxy 0 / 3 / 7, Tornado 4 / 4 / 7, Jewel 6 / 8 / 25, Splash 4 / 5 / 5, Plug 9 / 8 / 9, Concrete 0 / 6 / 6. The picture has their own colours all the same | limit, not seen in the picture |
| Superhero, Wily 2: it has more placements than MM6's 128 a stage, so fish, mines and saucers that stand exactly above each other come in together, and come back together | limit |

## Special stage (Fake Man)

| Difference | Kind |
|---|---|
| He is on the stage select's SPECIAL page, beside the boss rematch room, grey until all eight bosses and the castle are beaten in every MM9 version installed. In MM9 it is a paid extra, not tied to the three modes | choice |
| The corridor on pages 25-21 scrolls freely both ways; MM9 has gates there that only let him through one way | choice |
| Two pairs of sprite banks | limit |
| Fake Man: two of his blues are MM6 palette colours picked to look nearest to MM9's | limit |
| Weapons of MM1-6 of Jewel Satellite's kind (as for Plug Man) do 3 to him too | choice |
| No boss intro screen before the stage | not checked |
| Song $1C was not compared with a recording | not checked |

## Castle map and ending

| Difference | Kind |
|---|---|
| The picture is 224 lines high as in MM9, 8 lines lower, with black above and below | limit |
| Both are painted over MM6's picture in MM9's own colours. `--screenshot` does not see them, `--present-out` does | choice |
| Map: after the path the stage loads; MM9's fades are the same length, but loading takes MM6's time | limit |
| Messages go on with A, B or START; only B held writes faster (MM9: any button), because A held 3 seconds skips the ending as in the other games | choice |
| Messages: the place of the box and its small arrow (drawn by us) are set by eye, and B's speed (2 frames a letter) is ours | choice |
| Wily runs off as soon as he has landed; the code there can also be read as "after the police robots" | choice |
| Debris: left or right handed by MM6's random numbers | choice |
| What stands in front of what among the actors is set by eye | choice |
| Mega Man has his helmet in the ending's scene even with the shop's hairstyle on (the last screen follows it, as MM9) | choice |
| After the last screen the MM9 page of the stage select comes, and the game is saved; MM9 goes to its records and title | choice |

## Title screen and opening story

At power-on the remix may pick MM9's title (`src/mm6_title.c`): MM9's opening story (`src/mm6_story9.c`), then its title
(`src/mm6_title9.c`), both painted over MM6's title loop like the castle map. Research: `tools/crossover/title/TITLE_MM9.md`,
`MM9_STORY.md`.

| Difference | Kind |
|---|---|
| The title's "9" and © lines are cleared; NES REMIX is drawn under MEGAMAN in the 9's colours | choice |
| The + prompt is replaced by the remix's menu (NEW GAME / OPTIONS, CONTINUE with a save) in MM9's menu font, with the menu arrow of sprite set $38 | choice |
| START skips the story (MM9: +), from its 33rd frame, with MM9's fade from the current brightness | choice |
| The story starts one frame after the title loop does (MM6's title asks for its silent track in that frame) | limit |
| No frame of MM9 was compared: the story's timings come from a transcription of mode 3, and the backdrop (black), the song stops as fades and the sprites' place and dimming were read from the code's shape | not checked |
| The story played after a new game's name entry is left out (no name entry; the user asked for intros before the title only) | choice |

## SAVE / RETRY STAGE screen

After a boss or a game over the remix shows one game's look at random (`src/mm6_post.c`); with MM9's files installed,
MM9's save screen is one of seven (`src/mm6_scene9.c`, painted over MM6's screen). Research: `TITLE_MM9.md` section 6.

| Difference | Kind |
|---|---|
| Only the left half of `sav_en.bin` screen 0 is shown (the menu window); the slot browser and its messages are left out (MM6's slot screen stays) | choice |
| The items are the remix's SAVE / RETRY STAGE (MM9: CONTINUE / STAGE SELECT / SAVE / TITLE); RETRY is spelt with letters of the file's "RETURN" and "YES", STAGE taken from STAGE SELECT | choice |
| GAME OVER is shown after a game over only; the song is always $07 (MM9 plays $08 GAMEOVER there) | choice |
| The arrow is the title's (set $38 motion 14); MM9's own cursor for this screen was not found | not checked |
| The labels' place in the window and the 16-frame fade-in are the remix's; MM6's fade ($48) darkens it on the way out | not checked |

## Boss rematch room

| Difference | Kind |
|---|---|
| Not in MM9: the eight Robot Masters and Fake Man are also in the crossover's rematch room (stage 67, `src/mm6_hub.c`), each fought in his own stage's boss room, normal version. Fake Man's capsule is there only once he has been beaten in the special stage | choice |

## Endless Attack

| Difference | Kind |
|---|---|
| It is a cell on the stage select's ENDLESS page (every game's Endless; till 2026-12-23 above Fake Man on BOSS REMATCH), open from the start; its best screen count is in the save. Its picture is an infinity sign drawn for this port. In MM9 it is a paid extra with its own menu and online records | choice |
| The weapons, Rush and tanks are those the save owns, and tanks used are spent. MM9 starts with the buster and its own items | choice |
| Each of MM9's 34 segments and 8 boss arenas is a stage of its own; a teleporter loads the next one (MM6's reload, about a second of black). MM9's map is one stage, its teleporter a fade | limit |
| Mega Man lands from the last frames of MM6's beam, 9 px above MM9's place, not by a fall from the top of the screen (over the arenas' starts there is wall) | choice |
| The chooser, its random numbers, the level and the screen count follow MM9's code; the numbers start from the clock, not from MM9's running random number | choice |
| The run's end: back to the select page, which shows the count of the last run and the best; MM9 shows its result screen | choice |
| The count is shown at the top right in MM6's menu digits, white with a black outline, drawn over the picture (the view's compositor), not by the NES picture itself | choice |
| The arenas' Robot Masters come down as in Wily 4's rematches (MM6's boss intro object, his own stage's sprites and colours); no boss intro screen | choice |
| The arenas' shutters stay drawn; their doorways (the rows open on both sides) are open cells, and till the Robot Master is beaten Mega Man is kept 24 px from the right edge of his room. The left shutter is MM6's one-way room change | choice |
| A segment's other camera gates (GATE_L, GATE_U, GATE_UD) are left out: those rooms scroll freely | choice |
| The level is added to the damage of what touches him (MM6's hurt handler, 38:8F80), at most 127 | choice |
| Breakable blocks (BREAK_BLOCK) break to the Laser Trident only, as in Wily's castle | not checked |
| Pausing and leaving the stage ends the run; its count is kept as a run's | choice |
| Song $1B was not compared with a recording | not checked |

## Proto Man

Branch `crossover/mm9-proto` (2026-12-20). He is upstream's Proto Man (`mm6_proto.c`, its art and sprite) with MM9's rules added, and he plays in every game's stages.

| Difference | Kind |
|---|---|
| He is chosen on Mega Man 10's PLAYER SELECT after the save slot, for NEW GAME and CONTINUE, once bought in the shop in any slot (user, 2026-12-23). MM9 chooses him on the title's file menu. The select's centre is MM9's own: his face, the visor glinting on a move; with Bass, whom MM9 does not have, Mega Man's | choice |
| He has his own clears (Robot Masters, castles, MM9's modes' records) but shares weapons, items and screws with Mega Man; MM9 keeps him in a save of his own | choice |
| His sprite is upstream's, drawn over MM6's player by the view's compositor; poses MM6 has and upstream's sheet lacks (the Power and Jet adaptors' armour) stay MM6's own | limit |
| The shield (only in the air, in front, as MM9) stops every game's shots: an object made during play that hurts and is at most 8×8 half-size. MM6's two pellets ($14, $1A) bounce back as upstream does; the others vanish. MM9 bounces them all | choice |
| Double damage (upstream) and double knockback (1 px a frame; MM6's 0.25 px case gives 0.5) as MM9 ($100 against $80): the same | — |
| Shots weigh 3 (normal, mid) and 6 (full) against 6, as MM9: two small shots, or a full shot alone. A full shot with no room waits and fires when there is room (MM6's retry); MM9 does not fire it | choice |
| The full shot is 7/6 as fast as Mega Man's (MM9: $700 against $600), carried in the shot's x fraction since MM6 moves shots by whole pixels: the same | — |
| Charging keeps his colours and flashes them light every 2 frames; MM9 has a palette row of its own for him | choice |
| With MM9's files: the whistle when READY shows, SE_BLUES_CHARGE when MM6 starts its charge sound (MM6's full-charge time, not MM9's $20), SE_BLUES_SHOT on a full shot. Without them, MM6's sounds | choice |
| His held charge does not silence the music's pulse 2 and noise, as MM9's effect rule does; no charge does in any stage (user, 2026-12-26: `../STAGE_SOUNDS.md`) | choice |
| His charge times and shot sizes are MM6's (MM9: buster full at $60, hit boxes 6×6 / 8×8 / 16×8) | choice |
| He has MM6's Jet form from the start (the pause menu offers it; MM6 ties it to one of its Robot Masters). MM9 gives him his Proto Jet; MM6's Jet is the nearest, drawn with his head on MM6's Jet armour | choice |
| Items are in his colours, and the 1-UP has his face (issue 27, 2026-12-28): MM10's way and picture (`../mm10/BASS.md`); what MM9 does was not checked | choice |
| With Proto Man chosen, the MM9 page has no version menu: its stages start in the normal version (Hero / Superhero are chosen as Mega Man) | choice |
| Hero / Superhero and the special stage play as Mega Man even when Proto Man is chosen, as MM9 (character 0 there); their records are one set, shared by all: the same | — |
| Endless Attack is open to Proto Man and Bass too, each with his own best count (user, 2026-12-23); MM9 plays it as Mega Man only | choice |
| No story for him (MM9 skips its own story scenes after 1, 4, 5 and 8 bosses, which this port never had): MM4's Kalinka rescue (the stage ends when the Cossack Catcher's bar reaches 2) and its saucer escape, MM5's Wily reveal, MM6's Mr. X reveal. Castle maps and endings stay | choice |
