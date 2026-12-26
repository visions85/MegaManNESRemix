/* Paged stage select: one page per game, Mega Man 1 to 6 and (with its files) 9, each a 3x3 grid of
 * that game's bosses. Portraits are read from the player's own ROMs and fitted
 * to MM6's select screen (3 free BG palettes, 1 free sprite palette, the
 * sprite-per-line limit). MM6 and (with the crossover) MM1-MM5 are playable. */
#ifndef MM6_SELECT_H
#define MM6_SELECT_H

/* --mm1-rom/--mm3-rom/... FILE: `game` 1-5, or 0 = identify by checksum.
 * Returns the game number (1-5) or 0 when the file is not a supported ROM. */
int mm6_select_add_rom(const char *path, int game);
/* --mm-rom-dir DIR: every supported ROM in DIR (MM2 also feeds the crossover). */
int mm6_select_add_dir(const char *dir);
void mm6_select_power(void);
void mm6_select_register(void);
int mm6_select_icon(void);         /* MM6 has just put Mr. X's icon (its eight are beaten) into the centre: kept for MM6's own page */
void mm6_select_frame_end(void);   /* mm6_host.c: the looks' (mm6_sellook_frame_end), also while a turned page waits for the NMI */
/* The next stage select opens on the MM2 page (after MM2's ending, mm6_ending2.c). */
void mm6_select_show_mm2(void);
/* The next stage select opens on game g's page (1-5, 6 = MM6, 9 = MM9; mm6_exit.c). */
void mm6_select_show_game(int g);
/* [MM9] The NES colour nearest to an RGB one (the select's colour table). */
unsigned char mm6_select_nes_color(int r, int g, int b);
/* the NES code that shows one of MM9's or MM10's colours: 5 bits each of red, green, blue, then a 0 bit */
unsigned char mm6_select_mm9_color(unsigned v);
unsigned mm6_select_nes_rgb(int c);               /* the RGB that uses */
/* JSON fields (no braces) for the TCP command. */
int mm6_select_json(char *out, unsigned long cap);
#endif
