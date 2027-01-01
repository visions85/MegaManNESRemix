#pragma once
#include <stdint.h>
/* [THEME] the pause menu's colour as red, green, blue (mm6_menu_theme.c). For every save slot (mm6_save.c's settings) */
typedef struct { uint8_t on, rgb[3]; } Mm6MenuTheme;
extern Mm6MenuTheme mm6_menu_theme;
int mm6_menu_theme_showing(void);                                        /* the pause menu is on screen, in his colour */
void mm6_menu_theme_paint(uint32_t *out, int width, int origin);         /* over the native 256 pixels at origin */
uint32_t mm6_menu_theme_border(void);                                    /* the border now (its fade too), his or MM6's */
uint32_t mm6_menu_theme_line(void);                                      /* the boxes' lines as they are when nothing fades */
void mm6_menu_theme_preview(uint32_t *out, int width, int x, int y);     /* a small menu, 128 x 56, for OPTIONS */
