# DANGER WRAP, the player's weapon (weapon 7)

Numbers in (hex) are addresses in rm7fc.exe. Sheet `ra_dwrap`, 32x32 cells in one row. Damage in hp points (buster = 10).

**This fan game does NOT trap enemies.** There is no code that wraps an enemy in a bubble and floats it away, as the original does: the bubble simply explodes on contact (4C607C). If you want trapping you must design it yourself.

## Firing (492BE3-492D09)
- Costs **20 of 280 = 2 of 28 bars**, 14 uses, bubble and mine alike (493646, 4936EE). Needs at least 20 left.
- Press shot while standing, running, in the air or on a ladder; not while sliding. Shooting pose 15 frames.
- **Down held and standing or running: a mine.** At most 3 mines at once (492C5E). Bubbles do not count.
- Otherwise a bubble, only if no bubble and **no blast** (bubble's or mine's) is on screen (492C70-492CB9). Mines lying about do not matter.
- Bubble type: left or right held: fast; else up held: steep; else normal (492CC4-492D09).

## Bubble (TRDangerWrap: 4C5DBC, 4C5ECC)
- Appears at (player x+20 facing right, x-21 left; y+2; in the air y-5; on a ladder y-3). Sound `dwrap`.
- Frames 0,1,2, 3 each: it grows and **stays at his arm for these 9 frames** (follows the player). Then frames 3,4 in turn, 10 each (bomb inside).
- Then flies in the direction it was fired: normal 1 px/f, fast 2 px/f, steep 0.25 px/f (4C5F66-4C5FAB).
- All types rise: y += v/16, v from 0, -1 a frame, to -40 = 2.5 px/f after 40 frames (4C5FAD-4C5FCA). So the path curves upwards; a normal one is 49 px up after 40 frames.
- Box (9,8,22,22). Damage kind 12: 20.
- Explodes on SOLID at any of its corners (9,8),(22,8),(9,22),(22,22), also during the first 9 frames; and on touching an enemy, armour included.
- Leaves the screen: gone without a blast (4C4E14).

## Mine (TRDangerTrap: 4C62E8, 4C63EC, 4936E8)
- Appears at (x+20 / x-21, y+2), no sound. Falls straight: y += v/4, v+1 up to 20 = 5 px/f; rests when SOLID at (13,19) or (19,19), y = cell top - 19. If the ground goes it falls again.
- Frame 5 for 60 frames, then frames 5,6,7, 4 each. **After 6 of these rounds (60+72 = 132 frames) it explodes by itself** (4C6486).
- Box (13,12,19,19), kind 13: 20. Explodes when it touches an enemy.
- Leaves the screen: gone without a blast.

## Blast (TRDangerBomb: 4C610C, 4C6264)
- `bomb` 64x64 at (x-16,y-16), centred on the bubble or mine; frames 0-15, 1 frame each = 16 frames. Sound `d6s2`.
- Box (11,11,53,53) = 42x42. Kind 13: **20**. Does not hurt the player.
- It hits **every enemy that overlaps it in the first frame in which it hits anything**; the next frame its box is switched off (4C629C, 4C6273). If nothing is near it stays live for the 16 frames. Deflected: box off at once (4C62B8).

## Damage in practice
- Bubble or mine on an enemy: 20 for the touch + 20 from the blast a frame later = **40**, on enemies without invulnerable time. Bosses (60 frames invulnerable): 20.
- Bubble against a wall, or a mine that runs out: the code makes **two blasts on the same spot** (one in the step 4C605A / 4C64AB, one when the dead shot is cleared, 4D7555 -> 4C60BC / 4C6508), so enemies near take 2 x 20. It looks like an oversight (INFERRED), but it is what the program does.
- Special values: floor spike `sgabyoru` 40 (one touch kills, the only weapon that works); Burst Man 0; crab mini-boss and other enemies of the stage default 20.

## Not found
Nothing open.
