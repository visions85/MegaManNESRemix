/* Mega Man 2's, 3's, 4's, 5's and 1's weapons on more pages of MM6's weapon menu (mm6_weapons.c). */
#ifndef MM6_WEAPONS_H
#define MM6_WEAPONS_H
#include "mm6_words.h"
#include <stdint.h>
int mm6_weapons_build(uint8_t *img, const uint8_t *mm2_prg, const uint8_t *mm3_rom);
int mm6_weapons_aliases(void);
void mm6_weapons_enable(int on);
void mm6_weapons_register(void);
int mm6_weapons_selected(void);               /* weapon 1-49 selected (1-8 MM2, 9-19 MM3, 20-22 MM2 items, 23-32 MM4, 33-42 MM5, 43-49 MM1, 50 MM9's Concrete Shot), else 0 */
int mm6_weapons_drag(int slot);
void mm6_weapons_drag_moved(int pages, int dy);             /* the objects were moved so, all of them */
void mm6_weapons_shot_gone(int slot);         /* a boss's or enemy's shot is blocked (Proto Man's shield, the Mirror Buster): takes it away */
/* after its AI ran: frames since it reached the middle (1 = this one), 0: it did not, or it is dying by itself (a hit killed it) */
int mm6_weapons_drag_end(int slot, int killed);               /* the slot's turn: 1 = the Black Hole Bomb has it (no AI) */
int mm6_weapons_freezes(int slot);            /* Time Stopper / Flash Stopper / Ice Slasher: object in that slot is stopped */
void mm6_weapons_grant(int k);                /* weapon k: full energy (owned) */
void mm6_weapons_fill(int seat);              /* all this player has: full (mm6_cheats.c) */
int mm6_weapons_colours(int k, uint8_t *light, uint8_t *dark);   /* [WGET] Mega Man's colours with weapon k (0 without its ROM) */
const char *mm6_weapons_name(int k);          /* menu name of weapon k (1-50), NULL without its ROM */
void mm6_weapons_get(int k);                  /* MM6's weapon-get screen will show weapon k */
/* MM2 damage (difficult) of the selected MM2 weapon's shot byte against an MM2
 * enemy type (boss < 0) or MM2 boss id 0-13; -1 = not an MM2 weapon shot */
int mm6_weapons_mm2_damage(int mm2_type, int boss, uint8_t shot);
int mm6_weapons_mm2_heals(int boss, uint8_t shot);   /* $FF in MM2's table: this weapon gives the boss his full energy */
/* MM3 table damage of the selected MM3 weapon's shot byte against an MM3 enemy
 * (global id); 0 tink, $58 Spark freeze, -1 = not an MM3 weapon shot */
int mm6_weapons_mm3_damage(int mm3_type, uint8_t shot);
/* selected MM3 weapon as an index into an MM3 boss's damage row (P GE NE HA MA
 * TO SN SP SH; Rush = 0, the buster), -1 = none */
int mm6_weapons_mm3_index(void);
/* MM4 table damage (bank $20 | id, $B700 + type) of the selected MM4 weapon's
 * shot byte ($E0 | n) against MM4 entity type mm4_type (bosses included);
 * -1 = not an MM4 weapon shot. Flash Stopper's shots are buster pellets: the
 * buster table. A full Pharaoh Shot (nibble 3) is x 3. Skull Barrier values
 * >= $80 mean "the enemy is deleted" (projectiles), as MM4. Rain Flush hits
 * come from the framework (inbox $E2, once per rain) and use this too. */
int mm6_weapons_mm4_damage(int mm4_type, uint8_t shot);
/* selected MM4 weapon as MM4's weapon id (4 Rain, 5 Wire, 6 Balloon, 7 Dive,
 * 8 Ring, 9 Drill, A Dust, B Pharaoh, C Flash, D Skull), -1 = none */
int mm6_weapons_mm4_index(void);
/* MM4 Skull Barrier (weapon 30): 1 when it is out and its 44 x 44 box overlaps
 * the box centred on world (x, y) with half sizes hw, hh; brk = 1 also removes it */
int mm6_weapons_barrier_touches(int x, int y, int hw, int hh, int brk);
/* MM4 Rain Flush's drops shown for `frames` frames (Toad Man's rain; MM4 $013A),
 * whatever weapon is selected (mm6_wpn4_rain.c) */
void mm6_wpn4_rain_show(int frames);
/* the weapon MM4 boss j (0-7, MM4 stage order) gives: 23 + j */
#define MM6_WEAPONS_MM4_FIRST 23
/* ---- MM5 (weapons 33-42, mm6_wpn5_<name>.c) ----
 * The weapon MM5 boss j (0-7, MM5 stage order: gravity wave stone gyro star
 * charge napalm crystal) gives: 33 + j (33 Gravity Hold, 34 Water Wave, 35
 * Power Stone, 36 Gyro Attack, 37 Star Crash, 38 Charge Kick, 39 Napalm Bomb,
 * 40 Crystal Eye); 41 Super Arrow (with Star Man), 42 Beat (MM5's). */
#define MM6_WEAPONS_MM5_FIRST 33
/* selected MM5 weapon as MM5's weapon id ($32: 1 Water, 2 Gyro, 3 Crystal,
 * 4 Napalm, 5 Super Arrow, 6 Stone, 7 Gravity, 8 Charge, 9 Star, $C Beat),
 * -1 = none (an MM6/MM2/MM3/MM4 weapon or the buster) */
int mm6_weapons_mm5_index(void);
/* MM5 table value (bank w $A800 + type; Beat: bank $0C) of the selected MM5
 * weapon's shot byte ($E0 | n) against MM5 object type mm5_type (bosses
 * included); -1 = not an MM5 weapon shot. RAW value, as MM5's 1C:809D reads it:
 * damage = value & $7F; bit 7: Water Wave / Star Crash = the target is deleted
 * (a projectile); Charge Kick: bit 7 clear = its contact cannot hurt Mega Man
 * during the kick. 0 = deflect (tink) unless the weapon never deflects
 * (Gravity Hold, Charge Kick: no effect; Water Wave: consumed). Hits by
 * Gravity Hold (screen-wide), Charge Kick (contact) and Beat come from the
 * framework with inbox $E1-$EF like any shot, so callers need not care. */
int mm6_weapons_mm5_damage(int mm5_type, uint8_t shot);
/* Gravity Hold killed this MM5 enemy (slot): the enemy code should let it fall
 * upward off screen (MM5 types $C6-$C8, 1D:B119) instead of its normal death;
 * 1 = yes. Valid in the frame of the hit. */
int mm6_weapons_mm5_gravity_kill(int slot);
/* MM5 Beat letter plate j (0-7 = M E G A M A N V, MM5 item sub $79 + j)
 * picked up: remembered (savestate); Beat (weapon 42) is granted once all
 * eight are (j < 0 only re-checks). has_letter: plate j already picked up. */
void mm6_weapons_mm5_letter(int j);
int mm6_weapons_mm5_has_letter(int j);
/* all eight as a mask (bit j = plate j), for mm6_save.c */
int mm6_weapons_mm5_letters(void);
void mm6_weapons_mm5_set_letters(int mask);
/* ---- MM1 (weapons 43-49, mm6_wpn1_<name>.c, menu page 7) ----
 * 43 Rolling Cutter (Cut Man, k 32), 44 Super Arm (Guts, 37), 45 Ice Slasher
 * (Ice, 33), 46 Hyper Bomb (Bomb, 34), 47 Fire Storm (Fire, 35), 48 Thunder
 * Beam (Elec, 36), 49 Magnet Beam (a pickup in Elec Man's stage). They share
 * MM5's $0699 value and live energy byte (s5_cur 11-17). */
#define MM6_WEAPONS_MM1_FIRST 43
/* the Magnet Beam picked up (savestate, save file), for mm6_save.c */
int mm6_weapons_mm1_magnet(void);
void mm6_weapons_mm1_set_magnet(int on);
/* [MM9] weapons 50-57 (mm6_wpn9*.c): 50 Concrete Shot, else 51 + the stage slot: 51 Magma Bazooka, 52 Hornet Chaser, 53 Black
 * Hole Bomb, 54 Tornado Blow, 55 Jewel Satellite, 56 Laser Trident, 57 Plug Ball. The mask of bosses (bit = stage slot)
 * whose weapon is won (save) */
int mm6_weapons_mm9(void);
void mm6_weapons_set_mm9(int mask);
/* [MM10] weapons 58- (mm6_wpn10*.c), MM6_WEAPONS_MM10_FIRST + the stage slot: 58 Triple Blade, 59 Water Shield, 60 Chill
 * Spike, 61 Commando Bomb, 62 Thunder Wool, 63 Rebound Striker, 64 Wheel Cutter, 65 Solar Blaze. The mask of its bosses whose
 * weapon is won (bit = stage slot; save file byte 116, mm6_save.c) */
#define MM6_WEAPONS_MM10_FIRST 58
/* [MM10] the DLC's (mm6_wpn10c.c), + special stage: 66 Mirror Buster (Enker), 67 Screw Crusher (Punk), 68 Ballade Cracker (Ballade).
 * Owned by the stages' clears, any character's (mm6_bosses_special10, mm6_char_other_special10): nothing of their own in the save */
#define MM6_WEAPONS_DLC10_FIRST 66
int mm6_weapons_mm10(void);
void mm6_weapons_set_mm10(int mask);
/* [MM7] weapons 69-76 (mm6_wpn7.c), + the stage slot (MM6X_MM7_FIRST): Danger Wrap, Wild Coil, Freeze Cracker, Slash Claw,
 * Thunder Bolt, Junk Shield, Scorch Wheel, Noise Crush. The mask of its bosses beaten (bit = stage slot) */
#define MM6_WEAPONS_MM7_FIRST 69
int mm6_weapons_mm7(void);
void mm6_weapons_set_mm7(int mask);
/* [MM7] its letter plates R, U, S, H (bits 0-3; issue 49): one picked up, all of them, for the save */
void mm6_weapons_mm7_plate(int n);
int mm6_weapons_mm7_plates(void);
void mm6_weapons_set_mm7_plates(int mask);
/* MM1 item $42 touched (the Magnet Beam pickup object, mm6_enemies.c): owned
 * from now on and its energy full (MM1: $5D |= $80, $71 = 28) */
void mm6_weapons_mm1_magnet_pickup(void);
/* selected MM1 weapon as MM1's weapon id $5F (1 Cutter, 2 Ice, 3 Bomb, 4 Fire,
 * 5 Thunder, 6 Super Arm, 7 Magnet), -1 = none: the column of an MM1 boss's
 * dmg1[] row (P C I B F E G M) */
int mm6_weapons_mm1_index(void);
/* MM1 table damage (fixed F:$FC51 + $3B * id + ai_type) of the selected MM1
 * weapon's shot byte ($E0 | n) against MM1 enemy ai_type $00-$3A; -1 = not an
 * MM1 weapon shot. MM1 rules (MM1_WEAPONS.md 1.3): hp -= value, 0 = no effect
 * (no clank); the Ice Slasher's table is all 0 (it freezes: the weapon does
 * that itself through mm6_weapons_mm1_freeze), the Magnet Beam never hits. */
int mm6_weapons_mm1_damage(int mm1_type, uint8_t shot);
/* the raw MM1 table: id 0 buster ... 6 Super Arm (as above), -1 = no ROM / out of range */
int mm6_weapons_mm1_tbl(int id, int mm1_type);
/* MM1 Ice Slasher freeze (05:$A2B1, ent_timer = $FF): the object in enemy slot
 * 8-$15 is stopped (no AI, as Time Stopper: mm6_weapons_freezes) for `frames`
 * frames, as long as the slot keeps the same object type. frozen: frames left
 * (0 = not frozen), e.g. for Fire Man's flame pillars, which turn solid. */
void mm6_weapons_mm1_freeze(int slot, int frames);
int mm6_weapons_mm1_frozen(int slot);
/* host controls (mm6_host.c): L/R cycling and the X buster button.
 * busy: switching is not allowed now (Time Stopper, an MM2 item out, Rain
 * Flush running, Gravity Hold's flash, Charge Kick mid-kick).
 * cycle: the next owned $0699 value after `value` in menu order (MM6 cells
 * 0-9, then the crossover pages in the Select order), step +1 / -1, wrapping;
 * MM5 / MM1 weapons (which all use $0699 = $3E) are named $A0 + j for weapon 33 + j
 * (value_k: the weapon of such a value or a $0699 value > 9, else 0).
 * leave: a crossover weapon is being switched away from (Rush / balloons /
 * Super Arrows removed). equip: select crossover value (as cycle returns it). */
int mm6_weapons_is_rush(int slot);           /* slot 8-$15 holds MM3's Rush (Coil / Jet / Marine) */
int mm6_weapons_busy(void);
int mm6_weapons_cycle(int value, int step);
void mm6_weapons_leave(void);
int mm6_weapons_equip(int value, int fresh);
int mm6_weapons_value_k(int value);
/* the weapon wheel (mm6_wheel.c). An entry is the menu's: a crossover weapon 1-68, or mm6_weapons_entry_buster() + MM6's own cell */
int mm6_weapons_entries(int tools, uint8_t *out, int cap);   /* the menu's weapons, or Rush and the items, in its order: how many */
int mm6_weapons_entry_buster(void);
int mm6_weapons_entry_tool(int e);
int mm6_weapons_entry_has(int e, int *value);                /* 0 not his, 1 empty, 2: and its mm6_weapons_cycle() value */
const char *mm6_weapons_entry_name(int e);
void mm6_weapons_entry_icon(int e, uint8_t px[256]);         /* 16x16, colours 0-3 of the menu; at any time */
void mm6_weapons_entry_colors(int e, uint8_t hue[4]);
int mm6_weapons_value_now(int current);                      /* $0699 as such a value */
int mm6_weapons_value_entry(int value);
int mm6_weapons_menu_cursor(void);                           /* the pause menu's cursor is on this entry, his; 0 none */
/* the X buster fired MM6's own shot with a crossover weapon equipped: the buster's
 * shot tiles $71-$7F are kept until its shots are gone (mm6_weapons.c) */
void mm6_weapons_buster_shot(void);
/* mm6_host.c: X (the buster button) is on / X is on or an MM6 buster shot is out (checks that
 * ask "is the buster being used?" while another weapon stays equipped) */
int mm6_controls_buster_held(void); int mm6_controls_slide(void);   /* (this frame's Down + A are the slide button's) */
int mm6_controls_buster_pressed(void);   /* (also while X waits for the weapon to allow it) */
int mm6_controls_buster_out(void);
/* tanks (mm6_tanks.c): the menu page shown (0 = MM6's), and one refill unit for
 * every owned crossover weapon (and MM6's own while a crossover page shows,
 * whose $0689-$0691 then hold that page); dry = only test; 1 = something to fill */
int mm6_weapons_page(void);
int mm6_weapons_refill_all(int dry);
void mm6_weapons_energies(uint8_t *out, int n);        /* weapons 1-n: energy, $80 not owned (mm6_exit.c) */
void mm6_weapons_set_energies(const uint8_t *in, int n); /* back on the weapons owned now */
/* ---- [B1b] a hostile owner: weapons fired by an enemy (the Copy Robot, mm6_boss1w_copy.c) ----
 * A foe shot is an ordinary weapon shot (slots 1-7, the weapon's own fire() / shot() / draw(), its art) run
 * in a "foe call": wpn_player_pos / _right are the owner's slot, wpn_buttons_* the owner's pad, the
 * weapon-wide RAM (W_TIMER .. W_MISC) a private copy, wpn_count / wpn_find see only the foe's shots,
 * wpn_use spends nothing, wpn_can_shoot is 1, wpn_set_frozen does nothing, and the only target is Mega
 * Man ("slot 0": wpn_target / wpn_target_box / wpn_hittable / wpn_hit). A foe shot never hits enemies;
 * its shot byte touching Mega Man (or a wpn_hit on 0) hurts him through the owner's proxy: an enemy slot
 * the framework puts on him with contact-only class $D0 | dmg for MM6's own contact check (the owner's
 * AI clears the proxy's class when its O_TIMER, 2 at each hurt, runs out). The player's shots and weapon state are untouched.
 * set: owner slot (0 = none: every foe shot is removed), proxy slot, contact damage.
 * can: weapon k has a C weapon (fire + shot) that can run as a foe.
 * fire: one call of weapon k's fire() as the foe with that pad ($40 B, $08 U, $04 D, $02 L, $01 R): 1 = a new foe shot or
 * it fired (sound $23 played unless the weapon is silent). Call it every frame the foe holds the weapon.
 * shots: the foe's live shots of weapon k (-1 any). A foe shot also goes when the player selects another
 * weapon (the art at $71-$7F is the selected weapon's). */
void mm6_weapons_foe_set(int owner, int proxy, int dmg);
int mm6_weapons_foe_can(int k);
int mm6_weapons_foe_fire(int k, int pad_new, int pad_held);
int mm6_weapons_foe_shots(int k);
int mm6_weapons_foe_energy(int k);             /* weapon k's energy (-1 empty); k 0 = MM6's own ($0699; buster: Mega Man's hp) */
/* [MM9] for the castle's blocks, lava and propellers (mm6_castle9x.h) */
int mm6_wpn_shot_in(int k, int x0, int y0, int x1, int y1);   /* a flying shot of weapon k in that box (world px): its slot or -1 */
void mm6_wpn_shot_end(int slot);
int mm6_wpn9_tornado_age(void);               /* frames since the Tornado Blow, -1 none */
void mm6_weapons_menu_select(void);           /* one of the menu's loops has its presses ($42): SELECT orders the weapons */
int mm6_weapons_fill_begin(void);            /* [W-TANK] the menu's cursor chooses the weapon to fill: 1 = the hook returns 1, 0 = none needs it */
void mm6_weapons_fill_end(void);             /* it has left the weapons */
int mm6_weapons_fill_cell(int i);            /* the menu's cell i shows a weapon with energy (not the buster) */
void mm6_weapons_menu_pane(int which);        /* the next SELECT press is L (1: the items side), R (2: the weapons) or a new order (3), mm6_host.c */
int mm6_weapons_menu_view(int set);           /* the order SELECT chose (0-2; -1 only asks) */
/* [WIDE] the open menu's strip, for the widescreen picture (mm6_menu_wide.c): tiles of the menu's BG table, icon colours 0-3 */
enum { MM6_MENU_COLS = 40 };
typedef struct { Mm6Letter name[8], line[8]; uint8_t icon[256]; } Mm6MenuCell;
typedef struct { uint8_t from, to, view;                 /* this side's columns, the first of the two the game shows */
                 uint8_t mode, main; uint8_t id[MM6_MENU_COLS], first[MM6_MENU_COLS], last[MM6_MENU_COLS]; uint8_t entry[MM6_MENU_COLS][5];   /* his weapons */ Mm6MenuCell cell[MM6_MENU_COLS][5]; } Mm6MenuStrip;
int mm6_weapons_menu_strip(Mm6MenuStrip *m);              /* 0 (and m as it was): not open */
void mm6_weapons_menu_label(const Mm6MenuStrip *m, int c, int prev, Mm6Letter t[8]);   /* over column c; prev: the column before it shows too */
int mm6_weapons_menu_open(void);          /* the pause menu is open */
void mm6_weapons_retile(void);              /* its tiles now: the letters of its name are out of them (mm6_wname.c) */
int mm6_weapons_menu_scene(void);         /* ... and gone for the screen where Rush joins him */
int mm6_weapons_menu_slid(int y);         /* the menu, on its way out there: px to the left on line y (0: at its place, 256: gone) */
/* co-op: each player has his own weapon (mm6_coop.c, mm6_host.c, mm6_hud.c) */
int mm6_weapons_tiles(uint8_t *out);
enum { MM6_WEAPONS_SHARED = 44 };                         /* weapons 33-76: one live energy byte */
void mm6_weapons_shared(uint8_t *kept, int load);         /* 1 + MM6_WEAPONS_SHARED bytes: which one is live, the others' energies */
int mm6_weapons_plat(int slot);
const uint8_t *mm6_weapons_hues(int tile);     /* a shot tile's pixels that are not in the weapon's colours (MM9, MM10), a NES colour each; NULL none */                           /* a weapon's platform (Rush, Items, ...) */
void mm6_weapons_solids(uint32_t mask);
void mm6_weapons_player_stands(void);          /* the player in RAM gets his standing picture (as 3F:E0FD with 0) */
void mm6_weapons_hitting(int k);                          /* MM6's bosses look up the damage of weapon k */
int mm6_weapons_flash_stopped(void);                      /* a Flash Stopper runs */
int wpn_sel_k(void);
int mm6_weapons_draws(void);
void mm6_weapons_draw(void);
#endif
