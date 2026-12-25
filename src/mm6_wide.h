#pragma once
#include <stddef.h>
void mm6_wide_register(void);
void mm6_wide_set(int enabled);
void mm6_wide_power(void);
int mm6_wide_active(void);
int mm6_wide_drawn(void);
void mm6_wide_sides(int *l,int *r);                           /* px of the room in play left / right of the console's 256 (0 in 4:3) */
void mm6_wide_left(int id);
void mm6_wide_views_changed(void);
int mm6_wide_json(char *out,size_t cap);
