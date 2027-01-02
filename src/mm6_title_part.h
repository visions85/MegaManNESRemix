/* [STYLE] A game's intro and its title, apart (mm6_title.c): one game's intro can come before another's title */
#ifndef MM6_TITLE_PART_H
#define MM6_TITLE_PART_H
enum { MM6_TITLE_WHOLE, MM6_INTRO_ONLY, MM6_TITLE_ONLY };   /* whole: its own intro, its title, and after a while the intro again */
int mm6_title_part(void);       /* which of them the game on the screen plays */
void mm6_title_over(void);      /* its part is over: the intro's end, or the title without a button for as long as that game waits */
#endif
