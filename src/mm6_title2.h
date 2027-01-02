/* [T2] MM2's intro and title as the remix's title (mm6_title2.c; hosted by mm6_title.c) */
#pragma once
#include "mm6_title_part.h"
#include <stdint.h>

int mm6_title2_can_play(void);          /* MM2's ROM is there */
int mm6_title2_begin(void);             /* the first title-loop frame: 0 = cannot */
int mm6_title2_active(void);
int mm6_title2_in_intro(void);          /* the story (or the idle teleport) plays: MM6's menu input is held back */
void mm6_title2_frame(uint8_t held);    /* 3E:CEB3: one MM2 frame; held = MM6's held buttons ($40) */
void mm6_title2_frame_end(void);        /* the frame's end: MM2's NMI writes */
void mm6_title2_pause(void);            /* the options / slot screen is open */
void mm6_title2_end(void);              /* the title loop was left */
void mm6_title2_sfx(uint8_t id);        /* MM6's menu sound id ($32 cursor, $33 choice) as MM2's */
int mm6_title2_roof(uint8_t chr[0x2000], uint8_t nt[0x400], uint8_t pal[32]);   /* [INTRO] the rooftop's picture, for mm6_remix.c */
int mm6_title2_megaman(int frame, uint8_t out[64][4]);   /* [INTRO] Mega Man on it */
