#pragma once
#include <stdint.h>
void mm6_hud_register(void);
void mm6_hud_power(void);
void mm6_hud_capture(void);
void mm6_hud_latch(void);
int mm6_hud_native_part(const uint8_t *part);
int mm6_hud_edge(const uint8_t *part,int width);   /* the picture's x for a piece of the game's own meters, -1: not one */
int mm6_hud_remix(int on);   /* OPTIONS, METER POSITION: 1 REMIX, 0 ORIGINAL; -1 asks */
void mm6_hud_draw(uint32_t *out,int width,int height,int own);
