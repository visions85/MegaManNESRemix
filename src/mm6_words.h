/* mm6_words.c: other languages' letters on the console's own screens (mm6_lang.c), without tiles of their own. */
#ifndef MM6_WORDS_H
#define MM6_WORDS_H
#include <stdint.h>
/* s (as mm6_tr gives it) into the n cells from `at` (CIRAM, row * 32 + col): tiles[] gets what the caller puts into the nametable
 * there, letters from font() for ASCII and `blank` for the others, which are kept here and painted over it in the cell's own palette,
 * its colour `color` (1-3). Returns how many cells the text took. */
int mm6_words_put(int at, const char *s, int n, uint8_t blank, int color, uint8_t (*font)(char), uint8_t *tiles);
/* the same in steps, for what shows a text in several places: a tile, or a letter (from 256 on) with its mark << 16 */
typedef uint32_t Mm6Letter;
int mm6_words_read(const char *s, Mm6Letter *to, int n, uint8_t (*font)(char));           /* the first n letters; how many there were */
void mm6_words_write(int at, const Mm6Letter *l, int n, uint8_t blank, int color);         /* into the nametable */
void mm6_words_dots(uint32_t *out, int width, int height, int x, int y, Mm6Letter l, uint32_t ink);   /* a letter into a picture (a tile: nothing) */
void mm6_words_letter(int at, int letter, int mark, uint8_t tile, int color);     /* one of them */
/* the colour a screen's letters have: the one most of `letter`'s dots have that is not `blank`'s (tiles of 16 bytes) */
int mm6_words_ink(const uint8_t *letter, const uint8_t *blank);
int mm6_words_ink_at(unsigned table, uint8_t letter, uint8_t blank);   /* .. of two tiles in the pattern memory, $0000 or $1000 */
/* A screen of the games' own with names in English letters (from row `first` on): the known ones are changed. letter[tile]: which, 0 none;
 * nt gets blanks there, word[] and mark[] the letters (rows * 32) */
void mm6_words_names(uint8_t *nt, int first, int rows, const uint8_t letter[256], uint8_t blank, uint16_t *word, uint8_t *mark);
/* A line that is up at once: n cells from `at`, each written with write() (its address from $2000 on), blanks behind the text. The letters have
 * the colour this font's have on this screen. font() gives `blank` for what it does not have */
void mm6_words_line(int at, const char *s, int n, uint8_t blank, uint8_t (*font)(char), void (*write)(uint16_t addr, uint8_t tile));
/* A line that is typed in English, by whatever way: its n tiles from `at` on. As they appear they become blanks, and ja comes as fast, from
 * cell at + from on. Nothing happens when a Japanese ja has no Japanese letter. It ends when something else is written there, or _wipe / _clear */
void mm6_words_watch(int at, const uint8_t *tiles, int n, uint8_t blank, const char *ja, int from);
void mm6_words_watch_names(int at, const char *english, uint8_t blank, uint8_t (*font)(char), const char *names);
void mm6_words_watch_text(int at, const char *english, uint8_t blank, uint8_t (*font)(char), const char *ja, int from);
void mm6_words_watch_color(int color);      /* the last line's: 1-3, where the tiles do not tell (another bank further up) */
void mm6_words_buffer(void);                /* mm6_save.c, 3E:C6D7: the NMI is about to send MM6's nametable buffer */
void mm6_words_frame(void);                 /* mm6_host.c: at each frame's end */
void mm6_words_wipe(int at, int n);         /* these cells get something else (what the console writes itself needs no telling) */
void mm6_words_clear(void);
/* a picture memory that is put aside for a frame (mm6_select.c's page turning): the words now are the kept ones too; the two change places */
void mm6_words_keep(void);
void mm6_words_swap(void);
int mm6_words_cell(uint16_t addr);          /* the cell of the picture memory a nametable address ($2000-$2FFF) means now */
/* the shop, the jukebox and the options lie over a screen that comes back: its words with it (one deep) */
void mm6_words_aside(void);
void mm6_words_back(void);
/* A page of a story: `key`'s lines in another language (mm6_lang_ja.inc), row by row from cell `at` of the picture memory (rows apart), n cells wide, in the
 * middle with `middle`. The tiles there are the caller's to make blank. 0: it has none */
int mm6_words_page(const char *key, int at, int apart, int n, int middle, uint8_t blank, uint8_t like);
/* A line over the finished picture, at (x, y) of the screen: its first n letters, in the console's colour ink, on black boxes with `box`. It is
 * there as long as it is said again every frame. For speeches whose English letters are part of the stage (Mega Man 7's) */
void mm6_words_say(int x, int y, const char *s, int n, int ink, int box);
int mm6_words_paint(uint32_t *out, int width, int origin);   /* mm6_view.c; NULL: any on the screen? */
/* mm6_story6.c: Mega Man 6's ending (mm6_save.c, 3E:C6D7, before mm6_words_buffer; and its test switch, 3E:D1D4) */
void mm6_story6_buffer(void);
void mm6_story6_stage(void);
#endif
