/* [INTRO] The remix's own intro in place of MM6's before the NES REMIX title (mm6_remix.c; hosted by mm6_title.c) */
#pragma once
#include <stdint.h>

int mm6_remix_can_play(void);            /* the six games' ROMs are there */
void mm6_remix_begin(void);              /* the title loop's first frame after the boot screens */
int mm6_remix_frame(uint8_t held, int menu);   /* 3E:CEB3, each frame of the title loop: MM6's held buttons ($40); menu: the options, the slots or the player select are open. 1: it is over, and another game's title comes (mm6_title_part) */
int mm6_remix_blocking(void);            /* it plays: MM6's title menu gets no input */
void mm6_remix_stop(void);               /* the title loop was left */
int mm6_remix_paint(uint32_t *out, int width, int origin);   /* the compositor's picture; NULL: on screen? */
