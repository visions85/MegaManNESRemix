/* [T7] Rockman 7 FC's opening and title as the remix's title (mm6_title.c). mm6_scene9.c paints them, through mm6_scene10.c's hooks. */
#ifndef MM6_TITLE7_H
#define MM6_TITLE7_H
#include <stdint.h>
int mm6_title7_can_play(void);
int mm6_title7_begin(void);
int mm6_title7_active(void);
int mm6_title7_in_intro(void);
void mm6_title7_frame(uint8_t held);              /* held: MM6's $40 (START skips the opening) */
void mm6_title7_pause(void);
void mm6_title7_end(void);
void mm6_title7_picture(void);                    /* into mm6_scene9.c's */
void mm6_title7_register(void);
#endif
