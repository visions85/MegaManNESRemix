/* The weapon wheel (issue 29): eight favorite weapons on the right stick, the Mega Buster on its click, a favorite tool on
 * the left stick's click (mm6_wheel.c). */
#ifndef MM6_WHEEL_H
#define MM6_WHEEL_H
#include <stdint.h>
#include <stdio.h>
enum { MM6_WHEEL_PLACES = 8, MM6_WHEEL_TOOL = 9, MM6_WHEEL_BUSTER = 10 };   /* a wish: 1-8 a place (up, then clockwise), 9, 10 */
/* mm6_host.c, each frame before the game's: bits = the game buttons E1.. (bit 0 = up); *wheel, *held: the state, kept in the
 * savestate there. In play: his wish is *wheel & 15, 0 none; the wheel is open while *held >> 4. In the pause menu: the weapon
 * under the cursor takes the place. */
void mm6_wheel_play(int seat, uint8_t *wheel, uint8_t *held, unsigned bits, int ready);
void mm6_wheel_menu(int seat, uint8_t *wheel, uint8_t *held, unsigned bits);
/* within the player's own frame: the $0699 / mm6_weapons_cycle() value a wish means, -1 none; *back is the weapon before the
 * tool (+ 1), kept in the savestate by mm6_host.c. */
int mm6_wheel_value(int seat, int wish, int current, uint8_t *back);
void mm6_wheel_frame(int seat);          /* the same: what he can use now; new weapons take the empty places */
/* mm6_view.c: over the finished picture; seat -1 all; NULL: is there anything to draw? */
int mm6_wheel_paint(uint32_t *out, int width, int origin, int seat);
/* the pause menu: the mark of a weapon that is on the wheel, left of its icon at x, y */
void mm6_wheel_mark(uint32_t *out, int width, int x, int y, int entry);
int mm6_wheel_marks(void);               /* is there a mark to draw at all? */
/* mm6_save.c: the settings file's lines, one per save slot; a new game empties its slot's wheel; stored with a save */
int mm6_wheel_settings_line(const char *line);
void mm6_wheel_settings_write(FILE *f);
void mm6_wheel_new_game(void);
int mm6_wheel_unsaved(void);
void mm6_wheel_power(void);
void mm6_wheel_made(int camera);          /* the sprites are being made, */
void mm6_wheel_show(int on);            /* 0: open, but not to be seen: the game is not held (yet) */
void mm6_wheel_latch(void);               /* and sent: where the players stand in this picture */
int mm6_view_player_drawn(void);          /* mm6_view.c */
void mm6_view_overlay_wheel(int on);      /* mm6_view.c: the picture is composed although no view feature asks for it */
#endif
