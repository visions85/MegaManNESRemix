/* [POST] The SAVE / RETRY STAGE screen in a random game's look (mm6_post.c). */
#ifndef MM6_POST_H
#define MM6_POST_H
int mm6_post_pick(void);                /* the game: 1-6, 9 (mm6_music.c asks it for the song) */
void mm6_post_quit(void);               /* mm6_exit.c: out to the title instead of the stage select that comes next */
void mm6_post_arm(void);                /* mm6_save.c, 3F:F2B4: the screen opens (MM6's picture kept black for another look) */
void mm6_post_begin(void);              /* mm6_save.c, 3F:F473: MM6's screen is drawn */
void mm6_post_frame_end(void);          /* mm6_host.c, every frame's end */
int mm6_post_running(void);              /* another game's look on it */
int mm6_post_open(void);                 /* the screen, MM6's own look too */
void mm6_post_register(void);
void mm6_post_enable(int on);
#endif
