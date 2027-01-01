/* [WGET] MM4's weapon-get screen as a look of the remix's weapon-get screen (mm6_wget.c). Research:
 * tools/crossover/wget/WGET_MM4.md. Hosted by mm6_scene4.c (mm6_scene4_wget_*): one MM4 frame per MM6 frame on the
 * Q4 model, every asset read from the MM4 ROM at run time.
 *
 * MM4 (bank $39 L_8CBC): visual set $16, pseudo-stage $11 screen 0 streamed a column a frame (black), palette $92DF
 * (fade targets), slot 0 = the player with sub $70 (the big bust) at X $80 Y $70, fade in, the bust spins till its
 * anim phase is 8, 30 frames, slides left to X $48 (1 px a frame, animation held), "YOU GOT" (block 0 of L_9281: a
 * letter every 10 frames with blip $35) on row 10 from column 15, 10 frames, the name on row 12, the suit flashes 60
 * frames (the weapon's block of $92EF when bit 1 of the timer is clear), 60 frames, then L_8E78's 60 frames.
 *
 * The remix's changes: the name is any weapon's (mm6_wget.c's full names) in MM4's font ($80 + letter, $9A space; a
 * '-' and digits drawn into the unused tiles $9C-$9F from MM4's title font), the suit block is built from the weapon's
 * two colours as MM4's own blocks are (pal 0 = 0F L M D, pal 1 kept, pal 2 = 0F 20 M 27, pal 3 = 0F L M 16), a second
 * thing won (Rush Jet, an item ...) is typed on rows 14 / 16 ("AND", its name) as MM4 types its Rush part's lines, and
 * the screen ends after L_8E78's wait: MM6's demo follows on the backdrop (rows 8-17 black, the bust's place), and
 * MM6's fade ends it. The fanfare ($14) is asked by mm6_music.c (the look's song). */
#include "mm6_words.h"
#include "mm6_lang.h"
#include "mm6_scene4_int.h"
#include "mm6_wget.h"
#include <string.h>

void mm6_scene4_wget_host(int on);                       /* mm6_scene4.c */
int mm6_scene4_wget_start(void);
void mm6_scene4_wget_frame(void);
int mm6_scene4_wget_over(void);
void mm6_scene4_wget_stop(void);

enum {
    A_PAL = 0x92DF,                     /* 32 bytes: BG, then the normal suit (block 0 of $92EF) */
    A_TEXT_LO = 0x94D9, A_TEXT_HI = 0x94F1,
    FONT_A = 0x80, BLANK = 0x9A, T_DASH = 0x9C, T_DIGIT = 0x9D,   /* $9C-$9F unused by set $16 */
    TEXT_COL = 15, ROW_GOT = 10, ROW_NAME = 12, ROW_AND = 14, ROW_EXTRA = 16,
    BUST_X = 0x48,
};
static uint8_t b39(unsigned a) { return m4_b(0x39, a); }

#define s_w (*mm6_wget_current())                       /* the weapon (mm6_wget.c keeps it: savestates) */

/* MM4's title font (visual set $11): the glyph of BG tile t, from the set's CHR list (bank, pages, source, destination) */
static int title_glyph(uint8_t t, uint8_t out[16])
{
    unsigned p = (unsigned)m4_b(0x28, 0xB800 + 0x11) | (unsigned)m4_b(0x28, 0xB870 + 0x11) << 8, y = 0;
    while (y < 8 && !(m4_b(0x28, p + y) & 0x80)) ++y;
    if (y < 8) ++y;
    for (;;) {
        uint8_t bank = m4_b(0x28, p + y);
        if (bank & 0x80) return 0;
        unsigned pages = m4_b(0x28, p + y + 1), src = (unsigned)m4_b(0x28, p + y + 2) << 8, dst = (unsigned)m4_b(0x28, p + y + 3) << 8;
        if (!pages) pages = 256;
        const unsigned a = (unsigned)t * 16;
        if (a >= dst && a + 16 <= dst + pages * 256u) {
            for (unsigned i = 0; i < 16; ++i) {
                unsigned s = (src + (a - dst) + i) & 0xFFFF;
                out[i] = m4_b(bank + ((s - 0x8000) >> 13), s);
            }
            return 1;
        }
        y += 4;
    }
}
static void glyphs(void)                                  /* '-' and the digits the names use into $9C-$9F */
{
    uint8_t g[16];
    memset(g, 0, sizeof g);                               /* '-': a bar in colour 1, as the letters */
    g[3] = g[4] = 0x7E;
    for (int i = 0; i < 16; ++i) m4_ppu_write((unsigned)T_DASH * 16 + i, g[i]);
    for (int d = 1; d <= 3; ++d) {                        /* ITEM-1..3: the title font's 1-3 ($01-$03), its colour 1 */
        if (!title_glyph((uint8_t)d, g)) continue;
        for (int i = 0; i < 8; ++i) { g[i] = (uint8_t)(g[i] | g[i + 8]); g[i + 8] = 0; }
        for (int i = 0; i < 16; ++i) m4_ppu_write((unsigned)(T_DIGIT + d - 1) * 16 + i, g[i]);
    }
}
static uint8_t tile_of(char c)
{
    if (c >= 'A' && c <= 'Z') return (uint8_t)(FONT_A + c - 'A');
    if (c == '-') return T_DASH;
    if (c >= '1' && c <= '3') return (uint8_t)(T_DIGIT + c - '1');
    return BLANK;
}
static unsigned col_for(const char *s)                   /* column 15, or further left for a long name */
{
    size_t n = s ? strlen(s) : 0;
    return n > 32 - TEXT_COL ? (unsigned)(32 - n) : TEXT_COL;
}

/* the suit block of a weapon with colours light / dark (MM4's blocks: M is the weapon's main colour, D one darker) */
static void suit(uint8_t out[16], uint8_t light, uint8_t dark)
{
    uint8_t mid = dark, d;
    if ((dark & 0x0F) >= 0x0D) d = 0x0F;
    else if (dark >= 0x10) d = (uint8_t)(dark - 0x10);
    else { mid = (uint8_t)(dark + 0x10); d = dark; }
    const uint8_t blk[16] = {0x0F, light, mid, d, 0x0F, 0x20, 0x37, 0x27, 0x0F, 0x20, mid, 0x27, 0x0F, light, mid, 0x16};
    memcpy(out, blk, 16);
}

static void normal(uint8_t out[16])                      /* block 0 ($92DF + 16), or Proto Man's colours on it */
{
    for (int y = 0; y < 16; ++y) out[y] = b39(A_PAL + 16u + (unsigned)y);
    if (s_w.proto) { uint8_t p[16]; suit(p, s_w.own_light, s_w.own_dark); memcpy(out, p, 4); memcpy(out + 12, p + 12, 4); }
}

/* L_9281 for a string: one letter a frame-wait of 10 (blip $35, spaces included) at row, col (locals l[0..2]) */
static void words(unsigned row, const char *s)            /* in another language (mm6_words.c) */
{
    if (mm6_lang() != MM6_LANG_ENGLISH && s) mm6_words_watch_text((int)(row * 32 + col_for(s)), s, BLANK, tile_of, s == s_w.name ? s_w.ja : s == s_w.extra_name ? s_w.extra_ja : NULL, 0);
}
#define TYPE(row, str) do {                                                              \
        Q4.l[0] = (uint8_t)(row); Q4.l[1] = (uint8_t)col_for(str); Q4.l[2] = 0;          \
        words((row), (str));                                                             \
        while ((str) && (str)[Q4.l[2]]) {                                                \
            const unsigned a_ = 0x2000 + Q4.l[0] * 32u + Q4.l[1] + Q4.l[2];              \
            W4(0x780, a_ >> 8); W4(0x781, a_ & 0xFF); W4(0x782, 0);                      \
            W4(0x783, tile_of((str)[Q4.l[2]])); W4(0x784, 0xFF); W4(Z_NT_DIRTY, 0xFF);   \
            m4_snd(0x35);                                                                \
            M4_WAIT(10);                                                                 \
            ++Q4.l[2];                                                                   \
        }                                                                                \
    } while (0)

void m4_wget_step(void)
{
    switch (Q4.pc) {
    case 0:
        W4(Z_OAMC, 4);
        m4_oam_clear();
        m4_entity_clear_all();
        m4_menu_reset();
        M4_YIELD();
        M4_VISUALS(0x16);
        glyphs();
        W4(Z_SCREEN, 0);
        W4(Z_STAGE, 0x11);
        W4(Z_COL, 0);
        do { m4_nt_column(); M4_YIELD(); W4(Z_COL, (R4(Z_COL) + 1) & 0x1F); } while (R4(Z_COL));
        for (int y = 0; y < 32; ++y) W4(PAL_T + y, b39(A_PAL + (unsigned)y));
        if (s_w.proto) {                                  /* Proto Man: his red and grey on the bust until the flash */
            uint8_t n[16];
            normal(n);
            for (int y = 0; y < 16; ++y) W4(PAL_T + 16 + y, n[y]);
        }
        W4(E_TYPE, 1);
        m4_set_sub(0, 0x70);
        W4(E_FLAGS, 0x90);
        W4(E_XS, 0); W4(E_YS, 0);
        W4(E_Y, 0x70); W4(E_X, 0x80);
        W4(Z_OAMC, 4); M4_ETICK();
        M4_FADE_IN();
        W4(Z_SKIP, R4(Z_SKIP) + 1);                       /* INC nmi_skip_render */
        do { W4(Z_OAMC, 4); M4_ETICK(); } while (R4(E_PHASE) != 8);   /* the spin (oam cursor 4: as L_8CBC set it) */
        M4_WAIT(30);
        do {                                              /* the slide */
            W4(E_X, R4(E_X) - 1);
            W4(Z_OAMC, 4); M4_ETICK();
            W4(E_V3, 0);
        } while (R4(E_X) != BUST_X);
        W4(Z_SKIP, 0);
        TYPE(ROW_GOT, "YOU GOT");
        M4_WAIT(10);
        TYPE(ROW_NAME, s_w.name);
        for (Q4.l[3] = 60; Q4.l[3]; --Q4.l[3]) {          /* the flash: the weapon's colours when bit 1 is clear */
            uint8_t blk[16];
            if (Q4.l[3] >> 1 & 1) normal(blk); else suit(blk, s_w.light, s_w.dark);
            for (int x = 0; x < 16; ++x) { W4(PAL + 16 + x, blk[x]); W4(PAL_T + 16 + x, blk[x]); }
            W4(Z_PAL_DIRTY, 0xFF);
            M4_YIELD();
        }
        M4_WAIT(60);
        if (s_w.extra_name) {                             /* the second thing, as MM4's Rush part types its lines */
            TYPE(ROW_AND, "AND");
            M4_WAIT(10);
            TYPE(ROW_EXTRA, s_w.extra_name);
            M4_WAIT(60);
        }
        M4_WAIT(60);                                      /* L_8E78 */
        Q4.fin = 1;
        for (;;) M4_YIELD();
    default:
        return;
    }
}
unsigned m4_wget_yields(void) { return __COUNTER__; }

/* ---- the look's interface (mm6_wget.h) ---------------------------------------------------------------------- */
int mm6_wget4_begin(const MM6Wget *w)
{
    (void)w;
    return mm6_scene4_wget_start();
}
#include <stdio.h>
#include <stdlib.h>
int mm6_wget4_frame(void)
{
    mm6_scene4_wget_frame();
    if (getenv("MM6_WGET4_TRACE") && !(Q4.frames % 20)) {
        int n = 0, m = 0;
        for (int i = 0; i < 256; i += 4) { n += Q4.oam[i] < 0xEF; m += Q4.ram[0x200 + i] < 0xEF; }
        fprintf(stderr, "[wget4] f %u pc %u oam %d ram %d type %02X sub %02X phase %02X x %02X y %02X flags %02X skip %02X ctrl %02X\n",
                Q4.frames, Q4.pc, n, m, R4(E_TYPE), R4(E_SUB), R4(E_PHASE), R4(E_X), R4(E_Y), R4(E_FLAGS), R4(Z_SKIP), Q4.ctrl);
    }
    return mm6_scene4_wget_over();
}
void mm6_wget4_backdrop(MM6WgetBackdrop *b)
{
    memcpy(b->chr, Q4.chr, sizeof b->chr);                /* BG $0000 (PPUCTRL $88) */
    memcpy(b->nt, Q4.ciram, sizeof b->nt);                /* $2000 (horizontal mirroring: page 0) */
    memcpy(b->pal, Q4.pal, sizeof b->pal);
    b->dx = BUST_X - 0xA0;                                /* MM6's Mega Man (x $A0) where the bust stood */
    b->dy = 0;
    mm6_scene4_wget_host(0);                              /* the model stops presenting */
}
void mm6_wget4_end(void) { mm6_scene4_wget_stop(); }
