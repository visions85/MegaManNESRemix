#pragma once
/* [BASS] Mega Man 10's Bass as a player in every game's stages (mm6_bass.c); chosen on the stage select (mm6_char.c).
 * His pictures are the player's own MM10 files': without them he is not offered. */
#include "mm6_proto.h"
enum { MM6_BASS_FRAMES = 60, MM6_BASS_W = 64, MM6_BASS_OX = 32, MM6_BASS_OY = 36 };
void mm6_bass_register(void);
void mm6_bass_power(void);
void mm6_bass_end(void);                       /* host frame end */
int mm6_bass_ready(void);                      /* MM10's files are there */
#define MM6_BASS_BUSTER "B.BUSTER"               /* M.BUSTER's place while he plays (F9 42bb95) */
int mm6_bass_selected(void);                   /* he plays now (Mega Man in Hero / Superhero, the special stage, Endless) */
int mm6_bass_no_story(void);                   /* ... and no Mega Man with him (co-op always has one): the stories are left out */
int mm6_bass_guest(void);                      /* Proto Man or Bass plays: no story scenes, the overlay draws him */
void mm6_bass_body(Mm6ProtoBody *b);
int mm6_bass_pictures(unsigned set, int frames, uint8_t (*pic)[MM6_BASS_W * MM6_BASS_W]);   /* a set's first frames, laid out so */
const uint8_t *mm6_bass_picture(int frame);    /* MM6_BASS_W squared, 0 clear, else MM10's colour 1-15; facing left */
int mm6_bass_jump_frame(void);                 /* the frame of his jump */
uint32_t mm6_bass_color(int index);            /* his own colours */
/* Treble Boost: weapon 17 (Rush Coil's) while he plays */
enum { MM6_BASS_TREBLE = 17 };
const uint8_t *mm6_bass_life_face(void);      /* the 1-UP as Proto Man or Bass: 16 x 16 of MM10's colours 0-7; NULL: MM6's */
const uint8_t *mm6_bass_shot_tile(int owner, int tile);   /* MM10's picture of his shot in place of MM6's, as an NES tile; NULL: not one */
void mm6_bass_landed(void);                    /* his jump out of a dash is over without the floor (a liquid that carries him): its speed goes */
int mm6_bass_flying(void);                     /* the Treble Boost carries him */
int mm6_bass_treble(void);                     /* 1: weapon 17 is his Treble Boost, and he has no Rush */
int mm6_bass_treble_fire(int k);               /* the weapon's fire(): each frame while selected */
int mm6_bass_menu_paint(uint32_t *out, int width, int origin);   /* Bass or Proto Man on the pause menu; NULL: is it there? */
/* [HAIR] Mega Man without his helmet (the shop's hairstyle) */
#define MM6_BODY_HAIR 3                        /* Mm6ProtoBody.who */
#define MM6_HAIR_BLUE 8                        /* mm6_hair_picture's colour for blue hair */
int mm6_bass_face(int proto, uint32_t px[256]);   /* 16 x 16, 0 clear; 0: no picture */
const uint8_t *mm6_blue_part(unsigned set, const uint8_t *src, uint32_t n);   /* mm6_en9x_part's: the set's tiles with blue hair, or src */
int mm6_blue_color(unsigned set);             /* the colour number of blue hair in it now, 0 none */
int mm6_hair_on(void);
int mm6_hair_body(Mm6ProtoBody *b);            /* 1: he is drawn so now */
unsigned mm6_hair_set(void);                   /* his sprite set (laid out as $140), 0: with his helmet */
const uint8_t *mm6_hair_picture(int frame);    /* as mm6_bass_picture, frames 0-30 */
int mm6_bass_treble_icon(uint8_t px[16][16]);  /* the menu's icon, NES colours 0-3 */
/* the sprites that are not Mega Man's object (Treble himself): built with the frame's sprites, latched at its DMA */
void mm6_bass_build(void);
void mm6_bass_latch(void);
int mm6_bass_objects(void);
void mm6_bass_draw(uint32_t *out, int width, int origin);
void mm6_bass_shop(void (*dot)(void *ctx, int x, int y, uint32_t color), void *ctx);   /* the shop's two, over its screen */
void mm6_view_dot(uint32_t *out, int width, int origin, int x, int y, uint32_t color);   /* mm6_view.c: behind what is drawn already */
int mm6_bass_plot(unsigned set, int frame, int x, int y, void (*dot)(void *ctx, int x, int y, int c), void *ctx);   /* a sprite set's picture, dot by dot; the first one at a place is in front */
uint32_t mm6_bass_own_color(unsigned set, int c);   /* its colour c (16 and up: its further rows) */
const uint32_t *mm6_bass_portrait(int *w, int *h);   /* MM10's picture of him (set $57), whole; 0 = clear; NULL without its files */
