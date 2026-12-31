/* [ITEMS] the shop's things in the pause menu (mm6_items.c): the first two columns of its strip (mm6_weapons.c) */
#ifndef MM6_ITEMS_H
#define MM6_ITEMS_H
#include "mm6_words.h"
#include <stdint.h>
#define MM6_ITEMS_N 10                           /* two columns of five: what stays his, what is used up */
int mm6_items_ready(void);                       /* there is a shop */
int mm6_items_has(int i);
const char *mm6_items_name(int i);
void mm6_items_line(int i, Mm6Letter t[8]);        /* what the menu shows under it: ON, OFF, how many (MM6's menu tiles) */
void mm6_items_dots(int i, const uint8_t pal[4], uint8_t px[256]);   /* its icon, 16x16, in the colours pal */
void mm6_items_icon(int i, uint8_t tile, const uint8_t pal[4]);
int mm6_items_use(int i);                        /* A: puts it away / takes it out, or uses one; 0 = cannot */
#endif
