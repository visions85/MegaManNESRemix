/* [T1] [T3] MM1's / MM3's title as the remix's title (mm6_title13.c; hosted by mm6_title.c) */
#pragma once
#include <stdint.h>

int mm6_title13_can_play(int game);     /* game 1 or 3: its ROM is there */
int mm6_title13_begin(int game);        /* the first title-loop frame: 0 = cannot */
int mm6_title13_in_intro(void);         /* drawing / fading in: MM6's menu input is held back */
void mm6_title13_frame(void);           /* 3E:CEB3: one frame */
void mm6_title13_frame_end(void);       /* the frame's end: the menu's nametable writes */
void mm6_title13_pause(void);           /* the options / slot screen is open */
void mm6_title13_end(void);             /* the title loop was left */
void mm6_title13_sfx(uint8_t id);       /* MM6's menu sound id ($32 cursor, $33 choice) as the game's */
