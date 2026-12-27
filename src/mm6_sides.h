#pragma once
#include <stdint.h>
/* [WIDE] What a screen that is drawn for 256 pixels has beside it in the wide picture (mm6_sides.c). */
enum {
    MM6_SIDES_PAGE,      /* a menu, a select page, a room: its outermost column goes on */
    MM6_SIDES_SCENE      /* a view (a story, an ending): it goes on as the nametables have it, or mirrored */
};
/* The two sides of `out` (width x 240; the screen stands at `origin`). bg: its background, 256 x 240. ppu: the PPU drew it, so
 * its scroll and its nametables are the picture's (0: painted by the remix). opaque (or NULL): the background's coverage. */
void mm6_sides_paint(uint32_t *out,int width,int origin,const uint32_t *bg,int kind,int ppu,uint8_t *opaque);
