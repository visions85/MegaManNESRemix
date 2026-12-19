/* [MM9] Objects of the Mega Man 9 stages (crossover 76-83), built at install from the player's own unpacked files
 * and read by mm6_enemies.c through its KIND / FRAME / SPR / ANIM / TILE accessors (absolute indices above every
 * other set). See mm6_enemies9x.c. */
#ifndef MM6_ENEMIES9X_H
#define MM6_ENEMIES9X_H
#include "mm6_enemies_ai.h"

#define MM6_EN9X_KBASE 0x0900u
#define MM6_EN9X_FBASE 0x9800u
#define MM6_EN9X_SBASE 0x20000u
#define MM6_EN9X_ABASE 0x9800u
#define MM6_EN9X_TBASE 0xE000u

int mm6_en9x_load(const char *dir);              /* the folder of wsc_nrm.bin, obj_dat.bin, obj_fnt.bin; 0 = not usable */
const uint8_t *mm6_en9x_part(int fnt, unsigned set, uint32_t *len);   /* obj_dat.bin (0) / obj_fnt.bin (1): a sprite set */
const uint8_t *mm6_en9x_weapon_chr(void);   /* Concrete Shot's 24 tiles as NES 2bpp, NULL without the files (mm6_weapons.c) */
int mm6_en9x_item(uint8_t type);          /* the MM6 item a placed MM9 item becomes, -1 not an item */
int mm6_en9x_build(void);                        /* after mm6x9_build; returns the stages built */
int mm6_en9x_ready(int k);
const Mm2Stage *mm6_en9x_stage(int k);
const Mm2Obj *mm6_en9x_obj(int k, unsigned i);
const Mm2Room *mm6_en9x_room(int k, unsigned r); /* only rooms with objects of ours: page ranges */
unsigned mm6_en9x_stage_kind(int k, unsigned i);
const Mm2Kind *mm6_en9x_kind(unsigned i);
const Mm2Frame *mm6_en9x_frame(unsigned i);
const Mm2Spr *mm6_en9x_spr(unsigned i);
const Mm2Anim *mm6_en9x_anim(unsigned i);
const Mm2Tile *mm6_en9x_tile(unsigned i);        /* off = offset in mm6_en9x_chr() */
const uint8_t *mm6_en9x_chr(void);               /* the sprite tiles, converted to NES 2bpp */
int mm6_en9x_boss(int k, uint8_t *body, uint8_t *intro, uint8_t *pose, uint8_t pal[2][3]);   /* the Robot Master; 0 = none */
void mm6_en9x_boss_drawn(int f);                 /* the sprite pass: his frame in it, -1 none */
void mm6_en9x_boss_dma(void);                    /* the sprite DMA: that frame's tiles into CHR-RAM */
AiFn mm6_ai9(uint8_t type);
#endif
