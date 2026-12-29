#pragma once
#include <stdint.h>
/* [WIDE] the pause menu over a widescreen picture's whole width (mm6_menu_wide.c); out NULL: is it on the screen? */
int mm6_menu_wide_paint(uint32_t *out, int width, int origin);
int mm6_menu_marks_paint(uint32_t *out, int width, int origin);   /* the weapon wheel's marks, when the menu is not widened; NULL: any? */
