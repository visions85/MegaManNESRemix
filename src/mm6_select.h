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
/* Which game a file is, by its contents: 1-6 (Mega Man 1-6, USA), 0 none of them or not readable. */
int mm6_select_identify(const char *path);
/* The file of each of them in DIR, whatever its name: out[1-6], "" when it is not there. */
typedef char Mm6RomPaths[7][1100];
void mm6_select_scan_dir(const char *dir, Mm6RomPaths out);
unsigned mm6_select_scan_rockman(const char *dir);   /* the Japanese NES games in it, for LANGUAGE (mm6_lang.c): bit g - 1 */
void mm6_select_scan_other(const char *dir, const char *out[6]);   /* the releases in it that cannot be used, by game: "European"; NULL none */
#define MM6_MM7_PAGE 14         /* [MM7] Mega Man 7's (mm6_select_show_game takes its game number, 7, too) */
/* its portraits, for its look (mm6_sellook7.c): a tile and its palette; all colours; the i-th sprite over them (NULL: no more) */
int mm6_select_fit7(int cell, int tile, uint8_t t[16]);
int mm6_select_fit7_colours(uint8_t pal[32]);
const uint8_t *mm6_select_fit7_sprite(int i, int *cell, uint8_t *tile, uint8_t *pal, uint8_t *x, uint8_t *y);
#define MM6_SPECIAL_PAGE 11     /* the page of the special stages: MM10's (Enker, Punk, Ballade), the boss rematch room, Fake Man */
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
unsigned char mm6_select_mm10_look(unsigned v);    /* the same for the portraits of MM10's select page */
unsigned mm6_select_nes_rgb(int c);               /* the RGB that uses */
/* JSON fields (no braces) for the TCP command. */
int mm6_select_json(char *out, unsigned long cap);
#endif
