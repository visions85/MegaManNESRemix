#pragma once
/* [ZERO] Zero as a player in every game's stages (mm6_zero.c); bought in the shop, chosen on PLAYER SELECT. His pictures are the remix's own
 * files' (mm6_zero_sprites.h), not a game's. */
#include "mm6_proto.h"
#define MM6_BODY_ZERO 9                        /* Mm6ProtoBody.who (MM6_CHAR_ZERO is MM6_BODY_HAIR's number) */
typedef struct { const uint8_t *px; int w, h, x, y; } Mm6ZeroPic;   /* px: 0 clear, else mm6_zero_color's; x, y: its left top from his middle and the floor's last row above */
int mm6_zero_poses(void);
int mm6_zero_picture(int pose, Mm6ZeroPic *p);
uint32_t mm6_zero_color(int index, const Mm6ProtoBody *b);   /* b: with a weapon's colours or a charge, NULL: his own */
int mm6_zero_selected(void);                   /* he plays now: one player, no stage that only Mega Man has */
void mm6_zero_body(Mm6ProtoBody *b);
void mm6_zero_face(uint32_t px[256]);          /* his 1-UP face, 16 x 16, 0 clear */
const uint8_t *mm6_zero_life_face(void);       /* .. in the colour numbers of mm6_bass_life_face */
const uint8_t *mm6_zero_icon(void);            /* the selects' centre: 32 x 32 in the console's colours, nothing clear */
int mm6_zero_stands(int dx, int row, int pose);  /* his picture turned right: mm6_zero_color's number dx right of his middle, in its row from the top */
const uint32_t *mm6_zero_portrait(int *w, int *h);   /* PLAYER SELECT's big one (mm6_psel.c), 0 clear */
int mm6_zero_stand_pose(void), mm6_zero_jump_pose(void);
void mm6_zero_shop(void (*dot)(void *ctx, int x, int y, uint32_t color), void *ctx);   /* in the shop, looking at who sells */
#define MM6_ZERO_BUSTER "Z.BUSTER"               /* M.BUSTER's place while he plays (user, 2027-01-02) */
void mm6_zero_slash(void);                     /* the saber's button was pressed (mm6_host.c) */
/* mm6_bass.c's hooks, which are his too */
int mm6_zero_playing(void);
void mm6_zero_input(void);                     /* 3F:E42C */
int mm6_zero_air(void);                        /* 38:8BE7: his speed in the air, 0: MM6's */
void mm6_zero_landed(void);                    /* mm6_bass_landed, for him */
void mm6_zero_end(void);                       /* host frame end */
/* his platforms (mm6_zero_plat.c) */
#define MM6_ZERO_PLAT 0xFA                       /* $03E5 of their slots: no weapon's number */
void mm6_zero_plat_run(int slot), mm6_zero_plat_end(void), mm6_zero_plat_latch(void), mm6_zero_plat_power(void), mm6_zero_plat_register(void);
int mm6_zero_plat_objects(void);
void mm6_zero_plat_draw(uint32_t *out, int width, int origin);
void mm6_zero_register(void);
void mm6_zero_power(void);
