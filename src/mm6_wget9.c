/* [WGET] MM9's weapon-get screen as a look (mm6_wget.c): not written yet. begin fails, so MM6's own screen shows. */
#include "mm6_wget.h"
int mm6_wget9_begin(const MM6Wget *w) { (void)w; return 0; }
int mm6_wget9_frame(void) { return 1; }
void mm6_wget9_backdrop(MM6WgetBackdrop *b) { (void)b; }
void mm6_wget9_end(void) {}
