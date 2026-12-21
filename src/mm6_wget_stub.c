/* [WGET] Looks not written yet: their begin fails, so MM6's own screen shows (mm6_wget.c). */
#include "mm6_wget.h"
#include "cyc_mod.h"
#include <string.h>
#ifndef WGET_HAVE2
int mm6_wget2_begin(const MM6Wget *w) { (void)w; return 0; }
int mm6_wget2_frame(void) { return 1; }
void mm6_wget2_backdrop(MM6WgetBackdrop *b) { (void)b; }
void mm6_wget2_end(void) {}
#endif
#ifndef WGET_HAVE3
int mm6_wget3_begin(const MM6Wget *w) { (void)w; return 0; }
int mm6_wget3_frame(void) { return 1; }
void mm6_wget3_backdrop(MM6WgetBackdrop *b) { (void)b; }
void mm6_wget3_end(void) {}
#endif
#ifndef WGET_HAVE4
/* a test look: grey screen for 400 frames */
static int s_n;
int mm6_wget4_begin(const MM6Wget *w) { (void)w; s_n = 0; return 1; }
int mm6_wget4_frame(void)
{
    for (int i = 0; i < 256; ++i) cyc_mod_poke((uint16_t)(0x200 + i), 0xF8);
    for (int i = 0; i < 32; ++i) cyc_mod_poke((uint16_t)(0x360 + i), 0x00);
    cyc_mod_poke(0x46, 1);
    return ++s_n >= 400;
}
void mm6_wget4_backdrop(MM6WgetBackdrop *b) { for (int i = 0; i < 16; ++i) b->pal[i] = 0x00; }
void mm6_wget4_end(void) {}
#endif
#ifndef WGET_HAVE5
int mm6_wget5_begin(const MM6Wget *w) { (void)w; return 0; }
int mm6_wget5_frame(void) { return 1; }
void mm6_wget5_backdrop(MM6WgetBackdrop *b) { (void)b; }
void mm6_wget5_end(void) {}
#endif
#ifndef WGET_HAVE9
int mm6_wget9_begin(const MM6Wget *w) { (void)w; return 0; }
int mm6_wget9_frame(void) { return 1; }
void mm6_wget9_backdrop(MM6WgetBackdrop *b) { (void)b; }
void mm6_wget9_end(void) {}
#endif
