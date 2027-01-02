/* The screen about a newer version, before the title (mm6_upscreen.c). */
#ifndef MM6_UPSCREEN_H
#define MM6_UPSCREEN_H
#include <stdint.h>
void mm6_upscreen_register(void);
void mm6_upscreen_due(void);                            /* power-on, and back at the title: the next title begins with it, if there is something to say */
int mm6_upscreen_title(void);                           /* 3E:CEB3, before anything else there: 1 while the title waits for it */
int mm6_upscreen_is_open(void);
int mm6_upscreen_holds(void);                           /* open, or the title waits in the dark for the answer: no button reaches the menu */
void mm6_upscreen_title_frame(uint8_t pressed);         /* 3E:CEB9 while it is open: the new presses */
#endif
