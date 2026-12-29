/* [HUB] The boss rematch room (mm6_hub.c): crossover stage MM6X_HUB, reached from the 7th select page. */
#ifndef MM6_HUB_H
#define MM6_HUB_H
#include <stdint.h>
#include <stddef.h>

#define MM6_HUB_RMS 46          /* Robot Masters: 0-37 crossover stages k, 38-45 MM6's stages $51 0-7 */
/* [MM9] with MM9's stages: 46-53 its Robot Masters (stage MM6X_MM9_FIRST + rm - 46), 54 Fake Man (MM6X_SPEC9) */
#define MM6_HUB_FAKE 54
/* [MM10] with MM10's: 55-62 its Robot Masters (stage MM6X_MM10_FIRST + rm - 55), 63-65 Enker, Punk and Ballade (MM6X_SPEC10_FIRST + rm - 63) */
#define MM6_HUB_MM10 55
#define MM6_HUB_SPEC10 63
/* [MM7] 66-73 MM7's (stage MM6X_MM7_FIRST + rm - 66), always there */
#define MM6_HUB_MM7 66
/* the hall's Robot Masters: MM1-7, with MM9's, with MM10's, with both */
#define MM6_HUB_RMS7 54
#define MM6_HUB_RMS79 63
#define MM6_HUB_RMS710 65
#define MM6_HUB_RMS_MAX 74
#define MM6_HUB_SLOTS_MAX (MM6_HUB_RMS_MAX + 1)   /* their capsules and the exit */
#define MM6_HUB_FLOORS 5        /* each two pages wide: floor f = pages 2f, 2f + 1 */
#define MM6_HUB_FLOORS_MAX 6    /* with MM9's and MM10's */
#define MM6_HUB_GUESTS 4        /* those whose capsule comes once they are beaten in their special stage: Fake Man, MM10's three */
#define MM6_HUB_BEAM_Y 102      /* slot byte 33: the beam's first floor test (the corridor, row 8) */

/* ---- the stage, built at install from MM6's own data (mm6_crossover.c converts it) ---- */
int mm6_hub_build(const uint8_t *img, size_t size);   /* the cart image (stock banks); 0 = failed */
int mm6_hub_pages(void);
/* cell (x16, y16) of page `page`: tiles TL TR BL BR, palette, MM6 type (0 air, 1 solid, 3 ladder top,
 * 4 ladder); returns bit 0 for a capsule's glass (a switch cell: alt = its dark tiles, the same type), bit 1 for a
 * cell of a guest's cubicle (its own id; hid = what it shows while he is not beaten, *hpal, *htype), bits 2-3 which guest */
int mm6_hub_cell(int page, int x16, int y16, uint8_t tiles[4], uint8_t *pal, int *type, uint8_t alt[4],
                 uint8_t hid[4], uint8_t *hpal, int *htype);
const uint8_t *mm6_hub_chr(void);
const uint8_t *mm6_hub_palette(void);

/* ---- play ---- */
int mm6_hub_unlocked(void);     /* every Robot Master with a stage beaten, or QA MM6_HUB_OPEN=1 */
int mm6_hub_cleared(void);      /* the room has been cleared (at least once) */
int mm6_hub_won_count(void);
int mm6_hub_total(void);        /* the Robot Masters that can be fought now */
int mm6_hub_rematch(void);      /* a rematch is being played (its boss counts as unbeaten) */
void mm6_hub_enter(void);       /* the select chose the room */
void mm6_hub_leave(void);       /* EXIT STAGE: no rematch pending */
int mm6_hub_take_left(void);    /* EXIT STAGE left the room or a rematch (once): the select shows its page */
/* 3E:CD84 (from mm6_exit.c): 0 = not ours, 1 = handled ($F0 set), 2 = the exit: back to the select */
int mm6_hub_result(void);
void mm6_hub_stage_begin(void); /* 3E:CDC3 (from mm6_exit.c) */
/* save bytes: won mask (6 bytes low first: bits 0-45 the first 46 Robot Masters by their slot in the four-floor hall,
 * 46-47 MM9's first two) + flags (bit 0: cleared; bits 1-7: MM9 Robot Masters 48-54) */
void mm6_hub_save(uint8_t out[7]);
void mm6_hub_load(const uint8_t in[7]);
#define MM6_HUB_SAVE10 2        /* [MM10] save version 30: the won bits of Robot Masters 55-65 */
void mm6_hub_save10(uint8_t out[MM6_HUB_SAVE10]);
void mm6_hub_load10(const uint8_t in[MM6_HUB_SAVE10]);
int mm6_hub_won7(void);        /* [MM7] save version 34: the won bits of Robot Masters 66-73 */
void mm6_hub_set_won7(int mask);
void mm6_hub_frame(void);
void mm6_hub_enable(int on);
void mm6_hub_register(void);
#endif
