#ifndef MM6_CHEATS_H
#define MM6_CHEATS_H
/* OPTIONS' CHEATS that act while he plays (issues 125, 133, 143; mm6_cheats.c). The switches are mm6_save.c's: mm6_save_cheat */
void mm6_cheats_enable(int on);   /* the hooks (they act only with a cheat on) */
int mm6_cheats_ammo(void);        /* a shot costs nothing now */
int mm6_cheats_lives(void);       /* a death costs no life now */
int mm6_cheats_hp(int hp);        /* the health his meter shows for this one */
/* ONE-HIT ENEMIES, ONE-HIT BOSSES (issue 143): what a hit of dmg takes, on whatever keeps an energy of its own. Nothing stays nothing; else
 * enough for any energy, and what is left is below 0. Bosses': while a boss's energy bar is up */
int mm6_cheats_dmg(int dmg);
#endif
