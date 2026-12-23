# MM10's DLC weapons: 66 Mirror Buster, 67 Screw Crusher, 68 Ballade Cracker

Code: `src/mm6_wpn10c.c`. Pictures: `gen_weapon_data.py` (sets $110-$112 of MM10's own files, `mm6_enemies9x.c` weapon tiles). All numbers are from MM10's DOL.

## Where MM10 has them
| | Mirror | Screw | Cracker |
|---|---|---|---|
| fire table $802EE498, index | 11 $8006CCA0 | 12 $8006CEB0 | 13 $8006D0C8 |
| input table $802EE7F8 / shoot check | $8006F65C / $8006F73C | $8006F8B0 / $8006F990 | $8006FB0C / $8006FBEC |
| class record | $802F7010 | $802F7090 | $802F70F8 |
| spawn, init, run | $800C0C24, $800C0DB0 / $800C0F84, $800C1308 | $800C1B94, $800C1C60, $800C1FB0 | $800C24AC, $800C2580, $800C2978 |
| hit / other | reflect $800C1B20, laser $800C1134 / $800C1514, end $800C15AC | hit $800C2480, checks $800C20C0 | hit $800C2F24, checks $800C2CB8 |
| palette | $802EEA00: $F5CE / $21FA | $802EEA10: $FDEC / $D940 | $802EEA20: $D67E / $803C |
| damage id (table $802EAEA0) | 15 | 16 | 17 |

Energy: halfword player + $152 + 2 * index, $100 = one unit.

## Numbers
- **Mirror**: up while B is held, box 8 x 18, needs 4 free slots and none out. A shot in it is thrown back as a laser: speed $4C0, box 9 x 9, power 3, through walls and enemies; one unit per laser, holding is free.
  Reflected: class 3 shots without bit $08 in attack byte 6 (not index 6, Pump's shield piece), and attacks with bit $20 there. Never bodies, Solar's balls, Ballade's bomb parts ($80308860 / 78); Enker's wave and Punk's crusher yes.
- **Screw**: 1/8 unit, 4 at once, speed $180 / -$500, gravity $40 (cap $700), box 12 x 12, power 1, through terrain; off a shield it goes back at $500 and up at $3C0.
- **Cracker**: 1/2 unit, 1 at once, $300 straight, $21F diagonally (up, down, up / down + side), box 12 x 12, power 3; bursts on walls and enemies: 32 x 32, 16 frames.

## Damage rows (Mirror, Screw, Cracker)
Generic 3 1 6; Blade 1 1 1; Pump 2 2 1; Chill 1 2 1; Commando 1 1 1; Sheep 1 1 1; Strike 2 1 1; Nitro 1 1 1; Solar 4 1 1; crab, block, machine, skull 1 1 1; capsule 0 0 0;
**Enker 1 0 3; Punk 3 0 0; Ballade 0 3 0**. The masters' rows are in `k_dmg10` (`mm6_weak.c`), the three's in `spec_takes10` (`mm6_b10_enker.h`).

## Getting them
Owned when the special stage is cleared (`mm6_bosses_special10()` bits 0-2), so no save change. After the fight MM6's own way runs: weapon-get screen, CONTINUE / RETRY / SAVE, the MM10 SPECIAL page.
In the weapon-get demo B is only tapped, so the mirror stays up 40 frames there. The object MM10 leaves after the defeat (04070000: record $802E8C78, init $800391D0) was not decoded.

## Not as in MM10
- Which shots the mirror takes in the other games: MM6's class $D objects up to 16 x 16, and class 1 objects with at most 1 hp, up to 12 x 12, that something fired (not from the stage's list).
- The laser hits an enemy once. The cracker's burst is MM6's explosion five times, not MM10's growing ring; it also breaks the walls Crash Bomber breaks.
- The Copy Robot cannot use the mirror.
- Their energies are not kept over a stage exit (`mm6_exit.c`, `mm6_wily5.c` keep weapons 1-57), as for 58-65.

QA: `MM6_WPN_DLC10=1` owns all three; `MM6_WPN_EQUIP=66|67|68`; `MM6_BOSS_HP=1` and `MM6_WGET_GAME` for the way after a fight.
