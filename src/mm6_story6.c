/* mm6_story6.c - Mega Man 6's ending in Japanese, or in English with Rockman's names (user, 2026-12-31).
 *
 * Dr. Wily's arrest in the newspaper is typed from its lists $92-$96 (its story intro, lists $49-$5E, is
 * mm6_remix.c's now; Mr. X's reveal has no words). Each line is known here with its place; mm6_words.c puts the other letters where the English ones appear. */
#include "mm6_words.h"
#include "mm6_lang.h"
#include "cyc_mod.h"
#include "cyc_ring.h"
#include <stdlib.h>
#include <string.h>

static const struct { uint16_t at; const char *text; } k_line[] = {
    {0x2C4, "TRIUMPHANT AT LAST,"},
    {0x304, "MEGAMAN ARRESTED THE"},
    {0x2C4, "NOTORIOUS DR.WILY AND"},
    {0x304, "BROUGHT HIM TO JUSTICE."},
    {0x2C4, "SENTENCED TO PRISON"},
    {0x304, "FOR HIS CRIMES,"},
    {0x2C4, "DR.WILY NOW RULES OVER"},
    {0x304, "A PRISON CELL."},
    {0x2C4, "AT LONG LAST,"},
    {0x304, "THE WORLD IS AT PEACE."},
};
enum { INK = 1 };                                        /* (the font's tiles are not there at the frame's end: the paper's are) */
static uint8_t font(char c)
{
    static const struct { char c; uint8_t tile; } k[] = {{'.', 0x25}, {'?', 0x28}, {'!', 0x29}, {'\'', 0x2C}, {':', 0x2D}, {',', 0x2E}};
    if (c >= 'A' && c <= 'Z') return (uint8_t)(0x0B + c - 'A');
    for (unsigned i = 0; i < sizeof k / sizeof *k; ++i) if (k[i].c == c) return k[i].tile;
    return 0;
}
/* 3E:C6D7: MM6's NMI is about to send its nametable buffer $0780 ([count, bit 7: down] [high] [low] tiles ..). A line begins: it is watched from now on.
 * $92/$93 is the list's reader, $B838-$B912 where those five are */
void mm6_story6_buffer(void)
{
    const int used = cyc_mod_peek(0x47), list = cyc_mod_peek(0x92) | cyc_mod_peek(0x93) << 8;
    if (list < 0xB838 || list > 0xB912) return;
    for (int x = 0; x + 3 < used && x < 0x80; x += 3 + (cyc_mod_peek((uint16_t)(0x780 + x)) & 0x7F)) {
        const uint16_t addr = (uint16_t)(cyc_mod_peek((uint16_t)(0x781 + x)) << 8 | cyc_mod_peek((uint16_t)(0x782 + x)));   /* ($2A.., $2B..) */
        for (unsigned i = 0; i < sizeof k_line / sizeof *k_line; ++i)
            if (k_line[i].at == (addr & 0x3FF) && font(k_line[i].text[0]) == cyc_mod_peek((uint16_t)(0x783 + x))) { mm6_words_watch_text(mm6_words_cell(addr), k_line[i].text, 0, font, NULL, 0); mm6_words_watch_color(INK); }
    }
}
/* QA: MM6_SCENE6=ending (MM6_SCENE6_AT=frame, default 2400) plays it from a stage: 3E:D1D4, a stage's frame, returns to the ending (39:B18B: JMP $D1F3) */
void mm6_story6_stage(void)
{
    static int at = -1;
    if (at < 0) { const char *e = getenv("MM6_SCENE6"), *f = getenv("MM6_SCENE6_AT"); at = e && !strcmp(e, "ending") ? f ? atoi(f) : 2400 : 0; }
    if (!at || (int)cyc_ring_frame < at) return;
    CycModRegs r;
    cyc_mod_regs(&r);
    at = 0;
    cyc_mod_poke(0xF4, 0);
    cyc_mod_poke((uint16_t)(0x0100 + (uint8_t)(r.s + 1)), 0xF2);
    cyc_mod_poke((uint16_t)(0x0100 + (uint8_t)(r.s + 2)), 0xD1);
}
