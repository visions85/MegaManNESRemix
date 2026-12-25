#pragma once
#include <stdint.h>
/* MM6's air bubble and splash on crossover stages (mm6_water.c) */
void mm6_water_register(void);
void mm6_water_enable(int on);
const uint8_t *mm6_water_tile(int slot, int tile);   /* the 16 bytes a sprite of that object is drawn with; NULL: the tile in CHR-RAM */
int mm6_water_keeps(int id, const uint8_t *src);           /* 1: sprite tile id is lent to the water now; src is put back after (mm6_water.c) */
