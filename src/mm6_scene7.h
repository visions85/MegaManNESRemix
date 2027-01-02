/* [MM7] Mega Man 7's castle before each Wily stage (mm6_scene7.c; tools/crossover/mm7/CASTLE.md), in MM6's castle-map screen like mm6_scene9.h and mm6_scene10.h:
 * the castle flow (mm6_wily7.c) calls mm6_scene7_begin and, on a 1, lets MM6 run its castle map ($51 = $0C, $F0 = 4). After it MM6 loads the stage chosen.
 * mm6_scene10.c's functions call these first. QA: MM6_SCENE7=N plays Wily stage N's (0-3) in place of the first asked for; MM6_SCENE7_SKIP=N starts N frames in;
 * MM6_SCENE7_TRACE=1. */
#ifndef MM6_SCENE7_H
#define MM6_SCENE7_H
#include <stdint.h>
int mm6_scene7_begin(int stage);                  /* Wily stage 0-3; 0 = no scene (Rockman 7 FC's pictures are missing) */
int mm6_scene7_wanted(void);
int mm6_scene7_active(void);
int mm6_scene7_on_map(void);
int mm6_scene7_on_wait(void);
int mm6_scene7_picture(void);                     /* 1: draws its picture into mm6_scene9.c's */
int mm6_scene7_lit(uint32_t *white);              /* [WIDE] lightning: what is black beside the picture is this now */
void mm6_scene7_enable(int on);
void mm6_scene7_register(void);
#endif
