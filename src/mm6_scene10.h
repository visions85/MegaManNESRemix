/* [MM10] Mega Man 10's castle map (before each Wily stage), its story before the castle and its ending, in MM6's castle-map
 * screen (mm6_scene10.c, mm6_ending10.c; tools/crossover/mm10/CASTLE_map.md). As mm6_scene9.h: the castle flow (mm6_wily10.c)
 * calls mm6_scene10_begin and, on a 1, lets MM6 run its castle map ($51 = $0C, $F0 = 4). 0 = no scene (files missing).
 * After the map MM6 loads the stage chosen; after the ending comes the MM10 select page, and the save is written.
 * mm6_scene9.c's hook functions, painter and savestate order call these first.
 * QA: MM6_SCENE10=map:N|story:N|four|cure|ending|days|roll plays one instead of the first scene asked for (story:N, N 0-2, one of its
 * three parts and what follows); MM6_SCENE10_SKIP=N starts N frames in; MM6_SCENE10_TRACE=1. */
#ifndef MM6_SCENE10_H
#define MM6_SCENE10_H
#include <stdint.h>
enum { MM6_SCENE10_MAP = 1, MM6_SCENE10_STORY, MM6_SCENE10_ENDING, MM6_SCENE10_FOUR, MM6_SCENE10_CURE };
int mm6_scene10_load(const char *dir);            /* wily_c00, dm01, dm02, dm03, dm04, dm04_txt_en, staff00_w, m_demo01_en, font_pal (.bin) */
int mm6_scene10_begin(int scene, int arg);        /* MAP: arg = Wily stage 0-4; STORY: the map of Wily 1 follows, arg = mm6_char_who(): Proto Man's and Bass's are the city only; FOUR: after four
                                                   * masters, then the stage chosen; CURE: Proto Man's illness, the map of Wily 2 follows; ENDING, CURE: arg = mm6_char_who() */
int mm6_scene10_active(void);
int mm6_scene10_wanted(void);                     /* needs mm6_scene2.c's hooks */
int mm6_scene10_on_map(void);
int mm6_scene10_on_wait(void);
int mm6_scene10_on_select(void);
int mm6_scene10_skip_ending(int now);             /* mm6_skip.c, as mm6_scene9_skip_ending */
int mm6_scene10_picture(void);                    /* 1: draws its picture into mm6_scene9.c's (0: no scene on) */
/* [T10] MM10's opening story and title as the remix's title (mm6_title.c); its files are loaded apart from the castle's */
int mm6_scene10_title_can_play(void);
int mm6_scene10_title_begin(void);
int mm6_scene10_title_in_intro(void);
void mm6_scene10_title_frame(uint8_t held);       /* held: MM6's $40 (START skips the story) */
void mm6_scene10_title_pause(void);
void mm6_scene10_title_end(void);
void mm6_scene10_enable(int on);
void mm6_scene10_register(void);
#endif
