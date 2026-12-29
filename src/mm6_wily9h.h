/* [MM9] Mega Man 9's Wily 4 (crossover 87): the teleporter room and the eight rematches (mm6_wily9h.c). */
#ifndef MM6_WILY9H_H
#define MM6_WILY9H_H

enum { MM6_WILY9H_HUB = 9, MM6_WILY9H_LAST = 18 };   /* pages: the teleporters, the last fight; the rematches are between */

/* The teleporters' lights: 1 = the one at (x, y: MM9's) is there now. */
int mm6_wily9h_gate(int x, int y);
/* The rematch on now: the Robot Master's own stage (76-83), -1 none. While it is on, the enemy module runs that stage's
 * kinds, with the sprites and colours of its boss room; the terrain stays Wily 4's. */
int mm6_wily9h_guest(void);
int mm6_wily9h_guest_page(void);
/* MM6's intro object $93 in slot 8 (the boss of the stage slot's boss bytes comes down); [E9] the arenas too */
void mm6_wily9h_intro(void);
/* MM6's large life $39 there: its slot, -1 none free */
int mm6_wily9h_drop_life(int page, int x, int y);
int mm6_wily9h_seen(void);                /* all players who live are drawn */
/* from mm6_wily9.c */
void mm6_wily9h_leave(void);
void mm6_wily9h_result(void);              /* the stage is left or reloaded */
void mm6_wily9h_loaded(int warped);        /* Wily 4 loads, after a teleporter or not */
void mm6_wily9h_frame(void);
void mm6_wily9h_enable(int on);
void mm6_wily9h_register(void);
#endif
