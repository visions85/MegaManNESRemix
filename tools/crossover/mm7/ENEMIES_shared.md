# ENEMIES of more than one stage, and Burst Man's in other colours

Notation as in ENEMIES_burst.md: (hex) = address in rm7fc.exe, `vy/4` = y += vy/4, then vy changes; x, y = the picture's top left corner. In our game: `src/mm6_e7_shared.h`
(kinds `T_CM_...7`, ids 0x3000-0x3A00 the colours, 0x4000-0x4900 the shared enemies). A placement looks right only for the exact word `cdRight` (4598DC); every other word, a
number or `sdRight` too, is left (default 4CD80B).

## Colours: which stage has which (from the constructors)

| kind | stage, room | sheet | ours |
|---|---|---|---|
| sgabyoru (4617BC) | burst 9 | `_a` | T_GABY7A (was there) |
| | freeze 7 | `_b` | T_CM_GABYB7 |
| | junk 12 | `_c` | T_CM_GABYC7 |
| | spring 4 | `_d` | T_CM_GABYD7 |
| | slash 1 | `_e` | T_CM_GABYE7 |
| | burst 2, junk 16 | plain | T_GABY7 |
| tpropellern (461E47) | junk 0 | `_a` | T_CM_PROPA7 |
| | spring 7 | `_b` | T_CM_PROPB7 |
| | burst, junk 6 and 8, cloud 2 | plain | T_PROP7 |
| pforce (463DAF) | cloud 1 | `_a` | T_CM_FORCEA7 |
| | freeze 0 | `_b` | T_CM_FORCEB7 |
| | burst, spring 2 | plain | T_FORCE7 |
| dcanon (4614F9) | junk 8 | `_a` | T_CM_CANONA7 |
| | junk 15 | `_c` | T_CM_CANONC7 |
| | junk 9 | `_f` | T_CM_CANONF7 |
| | burst, freeze 7 | plain | T_DCANON7 |
| keron | slash 5 | plain (`_a` only in the castle) | T_KERON7 |
| furisuku (49B984) | spring 1 | `_a`, its ball plain | T_CM_FLIPA7 |
| | junk 15 | plain | T_CM_FLIP7 |
| turanattori (495088) | slash 0 | `_a` | T_CM_SWALLOWA7 |
| | cloud 0, 1 | plain | T_CM_SWALLOW7 |
| gobottu (49624C) | turbo 14, 16 | `_a` | T_CM_GOBOA7 |
| | slash 2 | `_b` | T_CM_GOBOB7 |
| | cloud 3 | plain | T_CM_GOBO7 |

`dcanon_b`, `dcanon_e`, `joe_a`, `keron_a` and the other letters belong to the castle or to nothing. The colours change nothing else, so these kinds run Burst Man's code.

Some lines stand in two rooms' lists, in one of them outside its camera: cloud 4 has cloud 2's propeller bomber, junk 17 has junk 15's `furisuku`, junk 16's `sgabyoru` (211,12)
is above its room. There nobody ever sees them.
The three `sgabyoru` of junk 12 (the shaft with the lifts) are set down like all others by $461DDA, which knows only the map: all three land on the shaft's bottom. The one from row
87 is there when he is; those from rows 77 and 67 are out of the picture at once and go ($45FE50), so nobody sees them either. The same here. Ours keeps one of each (`list7`) and leaves out what is on no page of the route.

## joe (TJoe 4973F8, 497294): Sniper Joe
Data: 32x48, hp 40 / 4, contact 3. Box 1 (10,22,30,47), box 2 (10,22,21,47), box 3, his shield, (19,26,30,47), turned with him. Always faces the player, never walks.
- Step 0 (frame 0): 60 frames, then random 0-5. 0-3 shoot: frame 1 for 10, frame 0 for 40, frame 2 for 5, frame 3 for 40, the shot at its start. 4, 5 leap: frame 4 for 10, then frame 5
  with vy -20 or -24 (`vy/4`, +1 up to 28), straight up: 52 or 75 px. Tests (24,14) for a ceiling, (24,41) for the floor.
- The shield is away in steps 3, 4 (frames 2, 3) and 6, 7 (the leap). Its top is 4 px under his: a shot at the height of his head passes over it.
- Shot TJoeAt: `joe_at` 16x16, 2 frames, 4 each, 4 px/f, damage 2, box (3,2,12,12), from (x+26,y+24) or (x-4,y+24), sound `minishot`. Walls do not stop it.

## furisuku (TFurisuku 49B984, 49B828; ball 49BCFC): ball thrower
Data: 32x32, hp 40 / 4, contact 2, boxes 1 and 2 (0,12,31,31). Set down on the ground.
- Waits, facing the player, until its clock is over 90; it begins at 60. Then it looks once whether he is 85 px or more away: "far" has pictures of its own (7-12).
- 25 frames' wind-up (frames 1,2,3,2,3), then three times frame 4 for 10 and frame 5 for 10 with a ball at its start, n = 3, 2, 1.
- Ball: near vx n/2, vy -7-3n; far vx 3n/4, vy -12-3n (`vy/4`, +1 up to 24). hp 10 / 1, damage 2, box (11,11,20,20); shot it bursts and drops like an enemy. No terrain. Sound `generalea`.

## turanattori (TTuranattoriA 495088, TTuranattoriB 495340): four swallows
Data: 32x32, hp 10 / 1, contact 2, boxes (4,4,28,21). The leader and three behind it, 32 px apart.
- Fly 2 px/f towards the side he was on. As soon as he is no more than 32 px ahead (or behind) the leader turns: 2 px/f down at 45 degrees, away from him, frames 2, 3 (5 each), 4. At his
  height (his y <= its y) it flies on level, the first way.
- The others turn at the leader's x and y (f_570, f_574). If the leader is shot they fly straight on for good. All bob 1 px every 10 frames.

## gobottu (TGobottu 49624C): flying helmet
Data: 32x32, hp 10 / 1, contact 2, box (9,1,23,23). 0.75 px/f the way it is placed; y = placement + 24 sin a, a from 180 on, 2 degrees a frame (up first). Frames 0-3, 5 each. Terrain does not matter.

## eddie (TEddie 4C3C98, 4C3B64, 4C40B4, 4C40E0)
No boxes: never hit, never hurts. Walks 1 px/f towards him from the moment the room is entered (frames 3,6,3,7, 5 each), falls over edges, stops within 48 px of him.
Then frame 3 for 30, 4 for 10, 8 for 30 (in its 2nd frame the item), 3 for 60, 2 and 1 for 5 each, frame 0 up and away, 6 px/f.
**Item** (4C3F0C): random 0-31: 0-11 big life energy, 12-22 big weapon energy, 23-26 1-UP, 27-28 E tank, 29-30 W tank, 31 S tank. Thrown vy -15 (`vy/4`, +1 up to 28), 1.2 px/f ahead until it
lands, walls stop it. Taken, it sets a flag (game+D5E = 0, set again at 492068 when a life begins): no Eddie any more in this life. Left lying, he is there again the next time.

## sattacker (TSAttacker 4A2BEC): shield attacker
Data: 32x32, hp 40 / 4, contact 3, boxes (0,4,31,27), the shield: its front half. Line: NAME,X,Y,way,LEFT,RIGHT, the last two in cells: where its picture turns.
Starts facing him. 10 frames' rest (frame 0), 2.5 px/f (frames 1,2,0, 3 each) to the end, frames 3,4,5 for 10 each, turned round, again. The shield is up all the time.

## Not as there

- **The S tank** is the remix's M tank.
- **Eddie's item** is MM6's from the first frame: it can be caught in the air, there too. An item MM6 takes away because its time is over or it is out of the picture counts as left lying. W and M tank share one tile: while one of them lies about, he throws an E tank instead. Every
  other item an enemy leaves is the remix's draw (`mm6_enemies.c`), not the demake's table.
- **Joe's shield** is a class of the whole object in the remix (shots at his front bounce); a shot at the height of the 4 px over it opens it for that frame.
- **Speeds** at an angle are 0x16A/0x100 px (1.414), the sine goes in straight lines between tens of degrees (the machines of an online match must agree to the bit).
- **Out of sight**: MM6 lets an enemy go at the picture's edge, as the demake does at its own; the swallows, the shield attacker and Eddie stay for 128 px more (`FAR7`), which is what they need
  for their formation and their way.
- **8 sprites a line**: four swallows in a line, or a Joe beside something, flicker as on the NES unless "less flicker" is on.
