# Mega Man 7's weapons

By Rockman 7 FC (`WEAPON_*.md`: what was read there, and what is not as there). Tiles are cut from its sheets by `tools/crossover/weapons/rm7_weapons.py`
into `src/mm6_weapons_data.h` (places only, no pictures); the program fills them at start (`mm6_rm7_weapon_chr`).

## 69 Danger Wrap (Burst Man)

| | |
|---|---|
| energy | 2 of 28 a shot |
| bubble | one at a time, not while a blast shows; 9 frames at his arm, then 1 px a frame (Left or Right held: 2, Up: 1/4), rising up to 2.5 px |
| mine (Down + B on the ground) | up to three; lies 132 frames, or until an enemy touches it |
| damage | 2 by touch, 2 by the blast (42 x 42 px for 16 frames), once each; twice on a wall or when a mine's time is up |

It does not catch enemies in the bubble, as the SNES game's does: Rockman 7 FC has nothing of the kind.

In the other games' stages the blast breaks what bombs break. Who is weak to it: the bosses weak to MM1's Hyper Bomb (`mm6_weak.c` `pick7`).

Not as there:
- A weapon has 15 tiles at once. A blast takes all of them, so for its few largest frames another bubble or mine is not drawn, and with
  two blasts only the newer one is. They still hit.
- The tile set changes with the picture (`on_frame`), not when the shot is made: else the picture on the screen would be drawn with the new tiles.
- On the weapon-get screens the bubble passes through the walls of the stage that lies under them.

## 70-76

Energy in bars of 28, damage in buster hits. All in `src/mm6_wpn7.c`; QA: `MM6_WPN7_TRACE=1` prints every hit and, each frame, the energy, the charge
and the shots.

| Weapon | Boss | Energy | How many | What it does | Damage |
|---|---|---|---|---|---|
| 70 Wild Coil | Spring | 1, charged 2 | a pair, while no more than two are out | a coil to each side, bouncing; B held 90 frames: big ones, Up / nothing / Down: how high | 2, charged 3 |
| 71 Freeze Cracker | Freeze | 1 | one, splinters too | straight, with Up or Down at 45 degrees; six splinters off a wall | 1 1/2 |
| 72 Slash Claw | Slash | 1 | one | a stroke before him, 19 frames, five boxes | 2 each |
| 73 Thunder Bolt | Cloud | 1 | one, halves too | through walls; on an enemy two halves go up and down | 3, halves 1 |
| 74 Junk Shield | Junk | 3 | one | three pieces round him, B again: off they fly | 1 a frame, 6 hits a piece |
| 75 Scorch Wheel | Turbo | 2 | one | burns round him while B is held (30 to 90 frames), then along the ground | 4 |
| 76 Noise Crush | Shade | 1, the big one 0 | two | comes back from walls; caught, the next one is big and goes through walls | 2, big 4 |

In the other games' stages: Freeze Cracker freezes MM1's flame pillars (`mm6_gimmick1.c`) and puts out Solar Man's flames (MM10, `mm6_b10_solar.h`), Scorch Wheel melts what fire melts
(`mm6_cells_melt`), Danger Wrap breaks what bombs break; ice and bomb blocks of MM10's stages go by the shot's place, as with every weapon. Bosses:
`MM7_WEAKNESS.md`.

What holds for all of them:
- The pictures are drawn by the weapon (Danger Wrap's by MM6, as objects): Claw and Wheel before him (`WpnDef.draw`), as they are in front of him there; the others after him
  (`late`, 3F:E27A), or he would lose parts wherever a line has more than eight sprites.
- Slash Claw (20 frames), Wild Coil (18), Junk Shield and Scorch Wheel (24): a pose of the weapon's own, in which he stands still on the ground, as there (`mm6_wpose7.c`, 2027-01-01; MM6's shooting
  pose until then). The other four shoot (15 frames there, MM6's 16 here).
- On a ladder he turns before the shot (`on_fire`), else it would go the way he stood.
- What is taken in one frame by several parts of a weapon is added; bosses keep their safety frames (`$0640`), and a shot waits rather than be lost in them.
- No state outside NES RAM: `$06F2` pose, `$06F4` charge, `$06F9-$06FF` seven bytes, and the shots' own fields; all are cleared when a weapon is chosen.
- On the weapon-get screens there are no walls, and the ground is where he stands.
