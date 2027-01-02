/* [MM7] The rooms of Rockman 7 FC that are higher than the picture scroll up and down as they do there (issue 48).
 * [MM10] So do the two lift shafts of Wily 3, with the lift.
 *
 * MM6 has pages of one screen and knows nothing between two of them. It does not have to: while the camera is in such a room, MM6's page is a
 * WINDOW on it. What MM6 and the objects call y 0-255 of the camera's page are 16 rows of cells from any row of the room on, not only a page's own.
 * When the camera moves on by a cell, every object's y moves by 16 the other way (and, from one page to the next, its page), so MM6's own code, the
 * weapons and the enemies go on as they are. Three things translate: what reads the terrain (mm6_tall_at), what draws the background (mm6_world.c,
 * mm6_world_tall) and what brings enemies in (mm6_tall.c). The last 0-15 px are the picture's alone: while the sprites are made (3E:D1D4 to D1F2) every
 * object stands that much higher.
 *
 * At the room's top and bottom the window is a page's own rows: there MM6's ways out are as ever.
 *
 * Coordinates (x with the page in its high byte): the WINDOW's, as the objects have them; the STAGE's, the page a cell is in and its y there; the
 * PICTURE's, the window's less the last pixels. */
#ifndef MM6_TALL_H
#define MM6_TALL_H
#include <stdint.h>
int mm6_tall_shaft(void);                                /* the last such room was [MM5] Gyro Man's elevator: pages of 240 px, the lift's 48 lines at the picture's foot */
int mm6_tall_on(void);                                   /* the camera is in such a room now */
int mm6_tall_same(int s, int p, int q);                  /* pages p and q of stage index s are in one tall room */
int mm6_tall_page(int page);                             /* this page of the stage he is in is one of such a room */
int mm6_tall_base(int s, int page);                      /* the first page of its row in the room's top row; any other page: itself */
int mm6_tall_end(int up);                                /* nothing more to scroll that way (1 outside such a room) */
int mm6_tall_px(void);                                   /* how far the window's y 0 is under the room's top; 0 outside */
void mm6_tall_at(int *x, int *y);                        /* window -> stage; as they are outside such a room */
void mm6_tall_from(int *x, int *y);                      /* stage -> window */
int mm6_tall_probe(void);                                /* at 3E:DA11: the same for MM6's own look at the terrain */
int mm6_tall_held(void);                                 /* at 38:8C09: the camera must not go to the left */
int mm6_tall_put(int x, int y, const uint8_t t[4], int pal);                   /* a cell drawn over the map, at the window's x, y: 1, it is kept here */
int mm6_tall_put_at(int page, int x16, int y16, const uint8_t t[4], int pal);  /* ... the stage's; t NULL: the map's again */
int mm6_tall_low(void);                                 /* while the sprites are made: how many px higher the objects stand (for what is drawn beside them) */
void mm6_tall_restore(void);                             /* the sprites are made */
/* a height an object remembers in a byte: of the room, not of the window, which moves on under it */
int mm6_tall_keep(int y);
int mm6_tall_kept(int near, int kept);                   /* ... and where that is in the window, near: a y within 127 px of it */
/* the picture: what was on when the sprites on the screen were made */
typedef struct { int page, above, below, x, row, fine; } Mm6TallView;   /* the camera's page, those over and under it (-1), its x in the page, the window's first row in the page (0-13), the pixels */
int mm6_tall_view(Mm6TallView *v);                       /* 0: the picture is not such a room's */
int mm6_tall_cell(int page, int x16, int y16, uint8_t t[4], uint8_t *pal);      /* a cell as it looks now: 0 none, 1 the map's, 2 one drawn over it */
int mm6_tall_over(int page, int x16, int y16, uint8_t t[4], uint8_t *pal);      /* 1: one is drawn over it */
void mm6_tall_look(int *x, int *y);                      /* picture -> stage */
void mm6_tall_show(int *x, int *y);                      /* stage -> picture */
#endif
