/* [MM9] Mega Man 9's item shop and its screws (mm6_shop.c): present when the player's MM9 files are. */
#ifndef MM6_SHOP_H
#define MM6_SHOP_H
#include "mm6_tanks.h"
#include <stdint.h>
void mm6_shop_register(void);
void mm6_shop_enable(int on);
int mm6_shop_load(void);                         /* shp.bin, beside obj_dat.bin / obj_fnt.bin; 0 = not usable */
int mm6_shop_loaded(void);
int mm6_shop_ready(void);                        /* loaded, and the crossover is on */
/* the stage select (mm6_select.c): B opens it; while open every press comes here */
int mm6_shop_is_open(void);
void mm6_shop_show(void);
void mm6_shop_select_frame(uint8_t pressed);
void mm6_shop_stage_select(void);                /* the stage is over: the guard power up wears off */
int mm6_shop_screws(void);
void mm6_shop_screw_icon(uint8_t tile);          /* the big screw as four BG tiles of the pause menu */
/* what is bought once and stays his; most of it can be put away and taken out again (the shop; the pause menu's item page) */
enum { MM6_SHOP_COSTUME = 1, MM6_SHOP_HAIR = 2, MM6_SHOP_SHIELD = 4, MM6_SHOP_STEP = 8, MM6_SHOP_BLUE = 16, MM6_SHOP_CHARGER = 32, MM6_SHOP_PROTO = 64,
       MM6_SHOP_BASS = 128, MM6_SHOP_BALANCER = 256, MM6_SHOP_JUMP = 512, MM6_SHOP_ARM = 1024, MM6_SHOP_KEEP = 2048, MM6_SHOP_ZERO = 8192, MM6_SHOP_N_EDDIE = 4096, MM6_SHOP_N_BEAT, MM6_SHOP_N_GUARD, MM6_SHOP_N_SHOCK };
int mm6_shop_owned(void);                        /* the first eight as a byte (mm6_save.c) */
int mm6_shop_has(int flag);
int mm6_shop_on(int flag);                       /* and in use */
void mm6_shop_wear(int flag, int on);
void mm6_shop_give(int flag);
int mm6_shop_count(int n);                       /* MM6_SHOP_N_: how many he has */
int mm6_shop_guard_on(void);
void mm6_shop_hit(void);                         /* 38:84B0, Mega Man is hit: the charge keeper (mm6_host.c) */
int mm6_shop_charge(void);                       /* the tank charger: 0-27 of 28 units */
void mm6_shop_menu_dots(int flag, const uint8_t pal[4], uint8_t px[256]);
void mm6_shop_menu_icon(int flag, uint8_t tile, const uint8_t pal[4]);
int mm6_shop_hair(void);                         /* Mega Man goes without his helmet */
int mm6_shop_blue(void);                         /* and his hair is blue */
int mm6_shop_costume(void);                      /* Roll's costume is bought */
/* pickups and drops (mm6_tanks.c, mm6_enemies.c) */
void mm6_shop_add_screws(int n);
void mm6_shop_beat_calls(void);                  /* [MM7] all three Beat calls: Slash Man's stage, the cage */
int mm6_shop_drop_roll(unsigned r);              /* a kill that gave nothing (r random, 16 bits) leaves a screw: MM6_TANK_SCREW_S or _L (mm6_tanks.h), else 0 */
int mm6_shop_gift_roll(unsigned n, unsigned of); /* n in of: a big screw among what MM3's Surprise Box and MM5's Eddie give (never without screws) */
void mm6_shop_kill_roll(int x, int y);          /* a kill without any item roll (world px): MM9's 24 in 256 for a screw */
int mm6_shop_plate_busy(void);                   /* Eddie is out: tile $9E is his (no W-tank drop) */
/* the pause menu's items beside the tanks: Eddie call, guard power up */
enum { MM6_SHOP_EDDIE, MM6_SHOP_GUARD };
int mm6_shop_item_count(int item);
int mm6_shop_item_use(int item);                 /* 1 used, 0 not now */
void mm6_shop_item_icon(int item, uint8_t tile, const uint8_t pal[4]);   /* as four BG tiles of the menu */
/* [BASS] with him it is Reggae's shop, his seven items at MM10's prices, and Treble comes for Eddie and Beat (mm6_bass.c draws) */
int mm6_shop_aside(int slot, Mm6Aside a[4]);   /* the sprites of the screw or balloon there that are beside the console's 256 px (Mm6Aside, mm6_tanks.h; 4 at most) */
const uint8_t *mm6_shop_screw(int tile, int attr, int known);   /* a sprite with these is a screw: its 64 dots, 1-3 the colours of who plays, 6 and 7 the next row's; NULL: it is none */
typedef struct { int motion, tick, x, y, flip; } Mm6ShopHelper;
int mm6_shop_helper(Mm6ShopHelper out[2]);       /* the pieces to show now; motions of MM10's set $10F, x on the screen, y = feet */
int mm6_shop_rescued(void);                      /* he is being carried */
int mm6_shop_people(int *keeper, int *customer, int *tick);   /* the shop's screen is there: motions of MM10's sets $86, $8B */
int mm6_shop_faces(void (*dot)(void *, int, int, uint32_t), void *ctx);   /* skin and fair hair on the shop's icons, painted over the picture; NULL: are they on the screen? */
int mm6_shop_shade(uint32_t *out, int width, int origin);   /* after them: what he cannot buy in grey, the prices; NULL: are they on the screen? */
int mm6_shop_zero(void);                      /* Zero stands at MM6_SHOP_CUSTOMER_X, painted by mm6_zero_shop */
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
