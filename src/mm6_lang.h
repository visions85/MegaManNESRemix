/* mm6_lang.c: OPTIONS, LOCALIZATION (Mega Man's or Rockman's names and titles) and LANGUAGE (English, Japanese, the Spanish of Latin America and
 * of Spain); user, 2026-12-31. */
#ifndef MM6_LANG_H
#define MM6_LANG_H
#include <stdint.h>
enum { MM6_LANG_ENGLISH, MM6_LANG_JAPANESE, MM6_LANG_SPANISH_LA, MM6_LANG_SPANISH_ES, MM6_LANGS };     /* (the settings file keeps the number: new ones at the end) */
int mm6_lang(void);                         /* the one in use now: online always English, both computers draw the same picture */
int mm6_lang_rockman(void);                 /* Rockman's names and titles; online never */
int mm6_lang_setting(int v);                /* -1 reads it; a new one only when it can be had (mm6_lang_can). Returns the setting */
int mm6_lang_rockman_setting(int v);        /* likewise: 0, 1 */
void mm6_lang_restore(int lang, int rockman); /* from the settings file (-1: not that one); kept there too while a game is missing */
int mm6_lang_rockman_can(void);             /* the six Japanese games are there */
int mm6_lang_can(int v);                    /* the language's letters are there, and for Japanese those six games */
int mm6_lang_spanish(void);                 /* one of the two */
unsigned mm6_lang_missing(void);            /* bit g - 1: Rockman g was not found */
int mm6_lang_set_rom(const char *path);     /* a Japanese NES game: 1-6 which, 0 another file */
void mm6_lang_forget_roms(void);             /* before the folders are looked through again */
const char *mm6_lang_rom(int game);         /* its path, NULL not found */

/* A text of the remix, given in English. The result lives until 16 more were asked for. */
const char *mm6_tr(const char *english);    /* in the language in use, UTF-8 */
int mm6_told(const char *english);         /* the language in use has words of its own for it (Japanese: that begin with a kana or kanji) */
const char *mm6_lang_line(const char *key);              /* the line with just this key, for texts that are not in the sources in English */
const char *mm6_robot(const char *name);   /* a robot master without his MAN: "CUT" */
const char *mm6_tr_in(const char *where, const char *english);   /* a word with another translation in this place: "where: english" */
const char *mm6_names(const char *english); /* Rockman's names only, in English letters: for what cannot draw kana yet */

/* Drawing: a text is read letter by letter. A voiced kana comes as its plain one and a mark, as the NES games draw them. */
enum { MM6_MARK_NONE, MM6_MARK_VOICED, MM6_MARK_HALF };
int mm6_lang_next(const char **s, int *mark);       /* the next letter (Unicode), 0 at the end */
int mm6_lang_cells(const char *s, int inline_marks);/* how many cells it takes; inline_marks: a mark has one of its own */
const char *mm6_lang_pad(const char *s, int cells);  /* with blanks behind it up to so many cells (lives as mm6_tr's) */
int mm6_lang_code(int code, uint8_t g[8]);               /* a letter of Mega Man 9's Japanese font by its own number */
int mm6_lang_glyph(int letter, uint8_t g[8]);       /* bit 7 left; 0: not in the fonts (Mega Man 9's font_jp.bin, font_pal.bin). ASCII is the caller's */
int mm6_lang_dots(const char **s, uint8_t g[8], uint8_t mark[8]);   /* for pictures: the next letter, its dots (ASCII: blank in Japanese, where it is the caller's) and those of the cell above it; 0 at the end */
int mm6_lang_letter(const char *s, int cell);       /* the letter in that cell, 0 behind the end */
int mm6_lang_ascii(int c, uint8_t g[8]);             /* an ASCII letter in the accented ones' own style (font_pal.bin), 0: not in it. Spanish only */
int mm6_lang_pal(int c);                                 /* a letter's number in Mega Man 9's European font (-1: none), whose messages have their codes from it */
int mm6_lang_pal_glyph(int i, uint8_t g[8]);
int mm6_lang_wide(int c, int there);                     /* c, or its wide form (U+FF01 ..), which mm6_lang_glyph draws: an ASCII sign the screen's own letters have no tile for (!there). Spanish only */
void mm6_lang_mark(int mark, int above, uint8_t g[8]);   /* above: for the cell over the kana, else for the one behind it */
#endif
