/* [MM9] Mega Man 9's castle map (before each Wily stage) and its ending, in MM6's castle-map screen (mm6_scene9.c,
 * mm6_ending9.c). As the other games' scenes: the castle flow (mm6_wily9.c) calls mm6_scene9_begin and, on a 1, lets
 * MM6 run its castle map ($51 = $0C, $F0 = 4); the scene plays there. 0 = no scene (files missing): go on at once.
 * After the map MM6 loads the stage chosen; after the ending comes the MM9 select page, and the save is written.
 * QA: MM6_SCENE9=map:N|ending|pages|roll|last plays one instead of the first castle map asked for; MM6_SCENE9_TRACE=1. */
#ifndef MM6_SCENE9_H
#define MM6_SCENE9_H
#include <stdint.h>
enum { MM6_SCENE9_MAP = 1, MM6_SCENE9_ENDING };
int mm6_scene9_load(const char *dir);             /* demo03-05.bin, dm04_txt_en.bin, m_demo01_en.bin, font_pal.bin */
int mm6_scene9_begin(int scene, int arg);         /* MAP: arg = Wily stage 0-3 */
int mm6_scene9_active(void);
int mm6_scene9_wanted(void);                      /* needs mm6_scene2.c's hooks */
int mm6_scene9_on_map(void);                      /* from mm6_scene2.c's hooks */
int mm6_scene9_on_wait(void);
int mm6_scene9_on_select(void);                   /* from mm6_ending2.c's */
int mm6_scene9_skip_ending(int now);              /* mm6_skip.c: the ending plays (1); now = 1 ends it */
int mm6_scene9_paint(uint32_t *out, int width, int origin);   /* mm6_view.c: the picture; out NULL: any on screen? */
void mm6_scene9_enable(int on);
void mm6_scene9_register(void);
#endif
