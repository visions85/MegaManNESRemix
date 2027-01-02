#pragma once
#include <stddef.h>
void mm6_wide_register(void);
void mm6_wide_set(int enabled);
void mm6_wide_power(void);
int mm6_wide_active(void);
int mm6_wide_drawn(void);
void mm6_wide_sides(int *l,int *r);                           /* px of the room in play left / right of the console's 256 (0 in 4:3) */
void mm6_wide_flight(int *l,int *r);                          /* the same for shots: as far as the picture goes (not in an arena) */
void mm6_wide_margins(int *l,int *r);                         /* the same, with the walls drawn beside a room narrower than the picture */
void mm6_wide_left(int id);
void mm6_wide_views_changed(void);
int mm6_wide_json(char *out,size_t cap);
int mm6_wide_room_change(void);      /* at 3E:D6F1 (all objects away): 1 = called for another room, 0 = by a script (the boss fight's, 3F:FA3D) */
