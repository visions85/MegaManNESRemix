/* Robot Master weakness chart: every boss (crossover 0-37: 0-31 MM2-MM5, 32-37 MM1;
 * MM6's own 38-45) is weak
 * to one weapon of each Mega Man game (mm6_weak.c). */
#ifndef MM6_WEAK_H
#define MM6_WEAK_H
#include <stdint.h>

enum { MM6_WEAK_BOSSES = 46, MM6_WEAK_MM6 = 38 };   /* MM6's bosses: 38 + MM6 boss index ($063D) */

/* the boss's pick for game g (1-6, 9, 10): MM1-MM5 the mm6_weapons.c weapon number (MM1 43-48
 * Cutter Arm Ice Bomb Fire Thunder), MM6 the MM6 weapon id 5-C, [MM9] g = 9: weapon 50-57, [MM10] g = 10: 58-65 (its DLC's 66-68: no boss's pick) (every *_pick below too) */
int mm6_weak_pick(int boss, int g);
/* themed damage of a hit (inbox byte v) on crossover boss `stage` (0-37) when the hit
 * is that boss's pick from another game, else -1 (the boss's own game: its tables) */
int mm6_weak_hit(int stage, uint8_t v);
/* MM6's boss table entry for id E (31:9A45 + 16 * row + $E) with weapon k selected */
uint8_t mm6_weak_mm6_entry(int row, int k);
/* Time Stopper on crossover boss `stage`: frames per HP drained, 0 = none */
int mm6_weak_time_drain(int stage);
/* Flash Stopper freezes crossover boss `stage` (its MM4 pick, outside MM4) */
int mm6_weak_flash_freezes(int stage);

/* [A] MM2's Wily Castle bosses (MM2 boss_id 8-13): the pick for game g (1-6), the chart's themed
 * damage, and whether the hit (inbox byte v) is one of the boss's themed picks (not MM2's own) */
int mm6_weak_fortress_pick(int boss_id, int g);
int mm6_weak_fortress_dmg(int boss_id);
int mm6_weak_fortress_hit(int boss_id, uint8_t v);

/* [W3a] Mega Man 3's endgame bosses (mm6_boss3w.h B3W_*: 0-7 Doc Robots, 8-13 the castle): the pick
 * for game g, the chart's themed damage, and whether the hit v is a themed pick (not MM3's own) */
int mm6_weak_mm3x_pick(int boss, int g);
int mm6_weak_mm3x_dmg(int boss);
int mm6_weak_mm3x_hit(int boss, uint8_t v);

/* [K4a] Mega Man 4's endgame bosses (mm6_boss4w.h B4W_*: 0-8): the pick for game g, the chart's themed
 * damage, and whether the hit v is a themed pick (not MM4's own: MM4's rows keep their damage) */
int mm6_weak_mm4x_pick(int boss, int g);
int mm6_weak_mm4x_dmg(int boss);
int mm6_weak_mm4x_hit(int boss, uint8_t v);

/* [B1a] Mega Man 1's Wily castle bosses (mm6_boss1w.h B1W_*: 0-4): the pick for game g, the chart's themed
 * damage, and whether the hit v is a themed pick (not MM1's own: MM1's rows keep their damage) */
int mm6_weak_mm1x_pick(int boss, int g);
int mm6_weak_mm1x_dmg(int boss);
int mm6_weak_mm1x_hit(int boss, uint8_t v);

/* [D5a] Mega Man 5's endgame bosses (mm6_boss5w.h B5W_*: 0-8): the pick for game g, the chart's themed
 * damage, and whether the hit v is a themed pick (not MM5's own: MM5's rows keep their damage) */
int mm6_weak_mm5x_pick(int boss, int g);
int mm6_weak_mm5x_dmg(int boss);
int mm6_weak_mm5x_hit(int boss, uint8_t v);

/* [MM7] The bosses of its castle: the pick for game g, and what the hit (inbox byte v) takes of the 28 bars: 0 it bounces off, -1 no hit */
enum { C7_FORTE, C7_GUTS, C7_SUPER, C7_KAME, C7_NED, C7_MACHINE, C7_CAPSULE, C7_BOSSES };
int mm6_weak_castle7_pick(int boss, int g);
int mm6_weak_castle7_dmg(int boss, uint8_t v);
#endif
