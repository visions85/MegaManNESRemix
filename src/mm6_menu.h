#pragma once
#include <stdint.h>
void mm6_menu_register(void);
void mm6_menu_power(void);
void mm6_menu_input(uint8_t buttons[2]);
void mm6_menu_frame(void);
int mm6_menu_draw(uint32_t *out,int width,int height,const uint32_t *native);
/* a colour through the game's fade ($48: 0 = none, $30 up = black); gray: as the menu greys what is not chosen */
uint32_t mm6_menu_shaded(uint32_t c,int gray,int shade);
