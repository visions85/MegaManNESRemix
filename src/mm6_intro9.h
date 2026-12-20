/* [MM9] Mega Man 9's screen before a boss stage (mm6_intro9.c): present when the player's MM9 files are. */
#ifndef MM6_INTRO9_H
#define MM6_INTRO9_H
int mm6_intro9_load(const char *dir);            /* st_start.bin, beside the stage files; 0 = not usable */
void mm6_intro9_enable(int on);
void mm6_intro9_register(void);
#endif
