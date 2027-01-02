# Shade Man's stage (MM7 slot 7)

Code: `src/mm6_e7_shade.h` (tables, terrain, words), `src/mm6_b7_shade.h` (what lives there, the light, the lift), `src/mm6_b7_shademan.h` (Shade Man), `src/mm6_b7_shblues.h`
(Proto Man, Forte, Gospel). Addresses are those of the demake's program (Rockman 7 FC, image base $400000). Bars = its damage / 10. Pages are those of `k_route[MM7 + 7]`.

## The stage

46 pages, boss doors at 43 / 44, Shade Man on 45. Restarts: pages 7 and 14 (the demake's scenes 6 and 22).

| pages | what is there |
|---|---|
| 0 | the gate at night: the moon comes up, then he may move; the laughing crow; coffins |
| 1-3 | the graveyard (zombies out of the ground) |
| 4-13 | bats, crows, presses, candles |
| 14 | the hall: the pumpkin. Its floor or its right wall breaks |
| 15, 16, 17 | under the hall; behind the green shutter Proto Man |
| 18-20, 21-23 | were-knights; the cellar with the candles |
| 24-27 | the lift |
| 28-33 | the other way: zombies, blade throwers |
| 34-36 | the wall walk under the moon: wolves |
| 37-41, 42 | bats, presses; both ways meet at 41 |
| 43 | Forte |

**The light** ($4582D0, `fb_7DE` 0-16). The background's and some sprites' colours, 16 light. Here `SH_DARK` = 16 less it, four steps of the NES palette. It starts at 7 and comes up
with the moon (page 0); in later rooms it comes back by 1 in 8 frames. It has to reach 16 on page 0 ($471147: the last picture too): one less, and the sky there stayed black and
the rooms after it a step too dark, until 2027-01-02.

**The moon** (TMoon $47109C). Ten pictures, 8 frames each; Mega Man may move 30 frames after the last ($4710F8). Over the wall walk (34-36) it comes and goes: 480 frames behind clouds, 960
out; the were-knights there are wolves meanwhile. It keeps its own colours when it is dark. Its pole (`moon_hasira`) is loaded there and never drawn.

**The candles** (TCandleMaster $4746C0, TCandle $474544). Pages 21-23 are dark; fire that touches a candle lights it, and while one burns the room is light. A candle goes out half a second
after it has left the picture. There only Scorch Wheel is fire; here every game's fire weapons are (the ones that melt MM6's ice, `sh_fire7`). A full charge lights the room as it is let
go, then it fades in 16 frames (as there).

**The hall's floor and wall, the shutters**: switch groups EXIT, GOAL, SHUT; the lift's ledges LIFTFLOOR, its shut window ARCHIVE. The shutter 13 / 14 opens for
who stands at it on the floor (x from $D0) and shuts behind him at x $20 of page 14; it does not open again before a restart. All these cells are in `s_alt`
(`mm6_crossover9.c`): when that table was full (2048, all eight stages of MM7 in it) the shutter never opened; it has 4096 now.

**Page 8 to 9**: the ladder hangs in the room above, over the ledge at x > 160. He jumps to it (`sh_up7`: from x 184 on; from the ledge's left end he fell back at once, issue 48).

**He is held** (moon, lift, stone, carried; `sh_hold7`, `sh_held7`): the stage's tick comes after his own move, so one player's input is taken by an object that comes before him, two
players' in the tick. His safe time after a hit is $A2.

**The lift** (TEvShade $474998). He stands on it between two ledges; a quake, the ledges fall, up at 0.5 px a frame at first and before each floor, else 1 px. At the two floors with
windows it waits until its rounds of zombies are over; one window is broken open. There one picture scrolls with it. Here MM6 changes rooms: four pages, the lift goes over from room to
room with him (`sh_up7`), like MM10's.

## Enemies

| | demake | what it does |
|---|---|---|
| laughing crow | TKyoron $46DFC4 | 8 bars, 4 by touch; every 158 frames a note at him, 45 degrees up or down at most; laughs when it hits |
| coffin, zombie | TZombie $46ED50 | the coffin cannot be hurt; opens at 48 px. The zombie: 4 bars, 2; 0.7 or 1.1 px a frame; sinks at a wall or after 4 s; with half its bars gone its head flies off |
| graveyard | TZombieSetter $46FC48 | every second one more, two at most, near him, not twice at the same place |
| were-knight | TGiriamu $4738F0 | 2 bars, 2; 85 px to either side; rides at him, hops. Wolf: 24 bars, leaps at him |
| blade thrower | TRagger $4705AC | 4 bars, 1 by touch; falls out of its window as he is under it, throws the blade round him, leaps aside |
| bat | TBatton $4713C0 | 2 bars, 2; wakes after 2 s with him within 48 px, 0.8 px a frame, back up after a bite |
| press | TPress $4717D0 | shakes 30 frames at 56 px, falls (4 to who is under it), lies 60 frames, goes up at 1 px; he can ride on it |
| pumpkin | TVan $471F58, TVanAt $473394, TVanAtRandom $4736AC | below |

**The pumpkin.** Hops twice, leaps at him, opens its mouth: three seeds, or it rises on its flame and seeds rain. Eyes and mouth have 24 hits each; an open mouth has no eyes. Without eyes it
breaks the right wall (page 28), without a mouth the floor's left half (page 15). Its shell turns shots away (class 6); a shot inside one of the two boxes counts (`sh_met7`).

What is different: MM6 has two sprite palettes for a stage's own. The crow and the coffins have four rows together, so no dead rise while the crow is in the picture. A zombie behind the
stones is cut off at their edge. The blade throwers have dark colours only while none in the picture is awake. A press is no floor for who is under it while it falls: it hurts him and
puts him out at the nearer side.

## Proto Man (TBlues $48378C, page 17)

28 bars, 4 by touch, 60 frames safe after a hit. His moves are at the head of `mm6_b7_shblues.h`. His shield turns away what comes from before him unless he leaps, runs into a leap or
shoots; his back is free. He has no meter, there or here. Song `boss1`, then the stage's.

- **When he is there.** In the demake only when he was met in Cloud Man's and in Turbo Man's stage (`fb_D38`, `fb_D39`) and not beaten yet. Here always, once a visit: his other two
  scenes keep no save bit.
- **What he gives.** There the Proto Shield. The remix has Proto Man with his shield as a player, so he throws an energy tank.
- The room's camera stands still while he is there (MM6's $71 = 0).
- Proto Man or Bass as the player: no words (the remix leaves the stories out for them), the fight stays, and the tank.

## Forte and Gospel (TShadeForte $46DD50, TShadeGospel $46DC5C, page 43)

A scene, no fight and no song of its own: Gospel leaps before the wounded Forte and growls, Forte talks (four texts), Gospel steps back, both beam away. Once a visit. Left out when Proto
Man or Bass is the player.

**The words.** There the picture's top 64 px turn black for them. Here the ceiling's cells (28 a room, columns 2-15) are their own pictures (`sh_cell7`, `sh_step7`): ceiling, black, letters; two lines,
own English. A letter in 5 frames, two a frame while A or B is held; on after 180 frames or a button.

## Shade Man (TShadeMan $4A8D70)

His moves with their addresses are at the head of `mm6_b7_shademan.h`. 28 bars, 4 by touch; the entrance ($4A9158): he flies down from over the picture, 1 px a frame.

- Wild Coil 3 (charged 6), everything else the buster's 1; Noise Crush 0. While he rises, or in his last three moves, he gives Noise Crush back as a big wave ($4AA008).
- Carrying: a bar goes from Mega Man to him every 30 frames, 150 frames, 5 less for every button.
- Stone: 180 frames, a hit does not end it. The player's colours are the greys of sprite row 0. Two players: each by himself.
- While he waits for his wave nothing hurts him: his armour's colours turn (`shade_armor.pc`).

## Music

`start`, `shade`; `boss1` with Proto Man. `shade_intro`, `shade_a` and `start_a` are one hidden song (`fb_D5D`, $4D4BC8, $4D16FB, $471142): hold a button while Shade Man is chosen. Here
**B held while he is chosen**: `start_a`, `shade_intro` once, then `shade_a` again and again. There only while he is not beaten, here always. `alert` is not this stage's: it is Wily's
capsule's (TWCapsule).
