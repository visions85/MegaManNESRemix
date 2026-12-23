/* [MM9] Mega Man 9's item shop and its screws (mm6_shop.c): present when the player's MM9 files are. */
#ifndef MM6_SHOP_H
#define MM6_SHOP_H
#include <stdint.h>
void mm6_shop_register(void);
void mm6_shop_enable(int on);
int mm6_shop_load(const char *dir);              /* shp.bin, beside obj_dat.bin / obj_fnt.bin; 0 = not usable */
int mm6_shop_loaded(void);
int mm6_shop_ready(void);                        /* loaded, and the crossover is on */
/* the stage select (mm6_select.c): B opens it; while open every press comes here */
int mm6_shop_is_open(void);
void mm6_shop_show(void);
void mm6_shop_select_frame(uint8_t pressed);
void mm6_shop_stage_select(void);                /* the stage is over: the guard power up wears off */
int mm6_shop_screws(void);
int mm6_shop_hair(void);                         /* Mega Man goes without his helmet */
int mm6_shop_costume(void);                      /* Roll's costume is bought */
/* pickups and drops (mm6_tanks.c, mm6_enemies.c) */
void mm6_shop_add_screws(int n);
int mm6_shop_drop_roll(unsigned r);              /* 1: a kill that gave nothing (r random, 16 bits) leaves a small screw */
int mm6_shop_plate_busy(void);                   /* Eddie is out: tile $9E is his (no W-tank drop) */
/* the pause menu's items beside the tanks: Eddie call, guard power up */
enum { MM6_SHOP_EDDIE, MM6_SHOP_GUARD };
int mm6_shop_item_count(int item);
int mm6_shop_item_use(int item);                 /* 1 used, 0 not now */
void mm6_shop_item_icon(int item, uint8_t tile, const uint8_t pal[4]);   /* as four BG tiles of the menu */
/* [BASS] with him it is Reggae's shop, his seven items at MM10's prices, and Treble comes for Eddie and Beat (mm6_bass.c draws) */
typedef struct { int motion, tick, x, y, flip; } Mm6ShopHelper;
int mm6_shop_helper(Mm6ShopHelper out[2]);       /* the pieces to show now; motions of MM10's set $10F, x on the screen, y = feet */
int mm6_shop_rescued(void);                      /* he is being carried */
int mm6_shop_people(int *keeper, int *customer, int *tick);   /* the shop's screen is there: motions of MM10's sets $86, $8B */
enum { MM6_SHOP_KEEPER_X = 80, MM6_SHOP_CUSTOMER_X = 168, MM6_SHOP_FEET = 192 };
void mm6_shop_frame(void);                       /* host frame end: the sprite tiles */
/* MM9's sprite sets, for mm6_intro9.c too */
typedef struct { int tile, x, y, flip; } Mm6Spr9;    /* one 8x8 piece; flip as OAM: $40 x, $80 y */
int mm6_shop_frame_font(unsigned set, int frame);         /* [T9] which of the set's font headers */
int mm6_shop_frame_sprites(unsigned set, int frame, Mm6Spr9 *out, int cap);
int mm6_shop_motion_frame(unsigned set, int motion, int tick);
int mm6_shop_motion_over(unsigned set, int motion, int tick);   /* a motion that stops is at its last step */
/* mm6_save.c: version 17's bytes */
#define MM6_SHOP_SAVE 8
void mm6_shop_save(uint8_t b[MM6_SHOP_SAVE]);
void mm6_shop_restore(const uint8_t b[MM6_SHOP_SAVE]);
#endif
