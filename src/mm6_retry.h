/* The window SELECT opens during a stage: CONTINUE, RETRY STAGE, STAGE SELECT, SAVE AND QUIT (mm6_retry.c; issue 138). */
#ifndef MM6_RETRY_H
#define MM6_RETRY_H
#include <stdint.h>
void mm6_retry_register(void);
void mm6_retry_power(void);
/* mm6_host.c, first thing with the frame's buttons: what belongs to the window is taken out of them */
void mm6_retry_input(uint8_t buttons[2]);
int mm6_retry_open(void);                    /* the stage loop is to be held (mm6_host.c, 3E:CD52) */
void mm6_retry_held(void);                   /* .. and is: the window shows, and takes buttons */
void mm6_retry_drop(void);                   /* .. and cannot be: something came first, no window */
/* mm6_view.c: over the finished picture, in the middle; NULL: is there anything to draw? */
int mm6_retry_paint(uint32_t *out, int width);
void mm6_retry_frame(void);                  /* at the end of each frame */
int mm6_retry_tip_seen(int v);               /* the settings file: the co-op tip has been shown (-1 reads it) */
#endif
