/* The weapon's name above Mega Man after an L/R switch (mm6_wname.c). */
#ifndef MM6_WNAME_H
#define MM6_WNAME_H
#include <stdint.h>
void mm6_wname_enable(int on);          /* with --weapon-cycle */
void mm6_wname_show(const char *name);  /* up to 8 of A-Z 0-9 . and space; NULL hides */
void mm6_wname_hide(void);
void mm6_wname_fired(int seat);            /* co-op: he pressed B: his shot needs the tiles */
int mm6_wname_up(void);                 /* 1: its letters are in $71-$78 (the weapon's tiles wait) */
void mm6_wname_menu(void);              /* the pause menu opens */
int mm6_wname_clear(void);              /* both players' names down (the weapon wheel opens); 1: one is still on the picture */
int mm6_wname_guest(uint8_t *out);        /* co-op: the other player's name (mm6_coop.c) */
int mm6_wname_letter(int oam);         /* 1: the sprite at this OAM index is one of the letters drawn this frame */
#endif
