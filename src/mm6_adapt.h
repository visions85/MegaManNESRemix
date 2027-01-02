#pragma once
/* [S.ADAPT] Mega Man 7's Super Adapter (mm6_adapt.c): what the four letters R U S H give (user, 2026-12-29). */
#include "mm6_proto.h"
#define MM6_BODY_ADAPT 4                       /* Mm6ProtoBody.who: pose is a place in Rockman 7 FC's sheet, row * 12 + column */
enum { MM6_ADAPT_POSES = 192 };
int mm6_adapt_has(void);                       /* he can have it: the four letters, Mega Man or Proto Man, one player */
int mm6_adapt_worn(void);                      /* he has it on (with the buster: a weapon in hand hides it) */
void mm6_adapt_wear(int on);
int mm6_adapt_body(Mm6ProtoBody *b);           /* 1: he is drawn so now */
const uint8_t *mm6_adapt_picture(int pose);    /* laid out as mm6_bass_picture; facing left; 0 clear */
const uint8_t *mm6_adapt_mega(int pose);       /* the same, Mega Man's whoever plays */
uint32_t mm6_adapt_color(int index);
/* the pause menu's top row: a fourth figure, S */
void mm6_adapt_menu_open(void);
int mm6_adapt_menu_top(void);                  /* 38:9397, the row has the new presses: 0, or the address to go on at */
int mm6_adapt_menu_chosen(void);               /* the cursor is on it */
int mm6_adapt_menu_paint(uint32_t *out, int width, int origin);   /* NULL: is it there? */
/* the arm in flight: as mm6_bass_build ... */
void mm6_adapt_build(void);
void mm6_adapt_latch(void);
int mm6_adapt_objects(void);
void mm6_adapt_draw(uint32_t *out, int width, int origin);
int mm6_adapt_sound(uint8_t id);               /* 1: not to be played (his arm has its own) */
void mm6_adapt_power(void);
void mm6_adapt_end(void);
void mm6_adapt_register(void);
