/* W-tanks and M-tanks beside MM6's E-tanks (mm6_tanks.c). */
#ifndef MM6_TANKS_H
#define MM6_TANKS_H
#include <stdint.h>
void mm6_tanks_register(void);
void mm6_tanks_enable(int on);
/* counts (0-9) for mm6_save.c */
int mm6_tanks_w(void);
int mm6_tanks_m(void);
void mm6_tanks_set_counts(int w, int m);
/* placed tanks (E, W, M) collected in this game: keys for mm6_save.c */
#define MM6_TANKS_GOT_MAX 128
int mm6_tanks_collected(uint16_t *out, int cap);
void mm6_tanks_set_collected(const uint16_t *keys, int n);
/* host: the Use-tank button (CYC_GAME_Z) for seat, called from the 924D dispatch */
void mm6_tanks_button(int seat);
void mm6_tanks_fill(int cell);            /* the pause menu: a W-tank for the weapon in this cell (mm6_weapons.c) */
void mm6_tanks_menu_box(void);            /* the pause menu's tank box again */
int mm6_tanks_busy(void);                     /* an in-play refill freezes the game */
/* enemy drops: object type $1D with one of these in $03FC is a dropped W- / E- / M-tank */
enum { MM6_TANKS_DROP_W = 0xFF, MM6_TANKS_DROP_E = 0xFC, MM6_TANKS_DROP_M = 0xFB,
       MM6_TANKS_DROP_SCREW_S = 0xFE, MM6_TANKS_DROP_SCREW_L = 0xFD };   /* [MM9] */
unsigned mm6_tanks_random(void);              /* 16 random bits from MM6's RAM (read only; $E1 / $E2 alone are not random) */
int mm6_tanks_drop_roll(int n);               /* 12 in n a W-tank, 8 an E-tank, 3 an M-tank, else 0 */
/* host frame end: the W / M plate tile */
void mm6_tanks_frame(void);
/* crossover list builder: placed tank kind (0 none / E, 1 W, 2 M) of a source object,
 * and the final MM6 list index n of stage `stage` that got it */
int mm6_tanks_placed(int stage, int index, uint8_t type, uint8_t sub);
void mm6_tanks_list(int stage, int n, int kind, int key);   /* key: its number in the saves (< 128) */
/* [MM9] screws are E-tank objects of two more kinds (mm6_shop.c draws and counts them) */
enum { MM6_TANK_SCREW_S = 3, MM6_TANK_SCREW_L = 4,
       MM6_TANK_BALLOON = 5,                  /* MM4's Balloon at the end of Pharaoh Man's side way (drawn there too) */
       MM6_TANK_WIRE = 6 };                   /* MM4's Wire under the pit past Dive Man's second Moby (drawn there too) */
int mm6_tanks_balloon(void);                  /* picked up in this game */
/* A sprite the mod adds to an item, for the picture beside the console's 256 px (mm6_sprites_capture): x in the stage, y and the rest as in the OAM */
typedef struct { int x, y; uint8_t tile, attr; } Mm6Aside;
int mm6_tanks_aside(int slot, Mm6Aside *a, uint8_t t[16]);   /* 1: the letter of the W- or M-tank there, with its tile */
int mm6_tanks_wire(void);
int mm6_tanks_kind(int slot);                 /* -1 not a tank, 0 E, 1 W, 2 M, or a screw */
int mm6_tanks_on_screen(void);                /* a W / M tank is out: tile $9E is its plate */
int mm6_tanks_two_letters(void);              /* a W- and an M-tank are out: the tile has the W */
const uint8_t *mm6_tanks_letter(int x, int y); /* the M's tile, if the letter there is an M's all the same; else NULL */
int mm6_tanks_common_tile(int tile, uint8_t out[16]);   /* sprite tile of the common set ($80-$9F) as the ROM has it */
/* object `slot` (-1: a free one) becomes an item MM6 would have dropped at x, y (world px); type $1D: kind. 0 no slot */
int mm6_tanks_make_item(int slot, int type, int kind, int x, int y);
#endif
