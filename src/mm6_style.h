/* [STYLE] Whose screens the remix shows around the stages: OPTIONS, PRESENTATION (mm6_style.c; user, 2027-01-02) */
#ifndef MM6_STYLE_H
#define MM6_STYLE_H

/* STYLE: 0 the remix's own way, 1-10 that game's screens everywhere, MM6_STYLE_CUSTOM each screen by its own row */
enum { MM6_STYLE_REMIX = 0, MM6_STYLE_CUSTOM = 20 };
enum { MM6_PART_INTRO, MM6_PART_TITLE, MM6_PART_WGET, MM6_PART_SAVE, MM6_PART_OVER, MM6_PARTS };
/* what a part shows: a game's number, or one of these */
enum { MM6_SHOW_RANDOM = 0, MM6_SHOW_REMIX = 11, MM6_SHOW_NONE = 12, MM6_SHOW_STAGE = 13 };

int mm6_style(int set);                       /* set < 0: only read */
int mm6_style_custom(int part, int set);      /* CUSTOM's value for a part, kept while another style is on */
int mm6_style_shows(int part);                /* the value that counts now; online MM6_SHOW_RANDOM: both computers must show the same */
int mm6_style_game(int part);                 /* the same, with the stage's own game found: a game, MM6_SHOW_REMIX / _NONE, or MM6_SHOW_RANDOM */
void mm6_style_load(void);                    /* from the settings file (mm6_save.c) */
void mm6_style_write(void *file);             /* into it: a FILE * */
#endif
