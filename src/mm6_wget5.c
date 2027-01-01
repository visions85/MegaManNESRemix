/* [WGET] MM5's weapon-get screen as a look of the remix's weapon-get screen (mm6_wget.c). Research:
 * tools/crossover/wget/WGET_MM5.md. Hosted by mm6_scene5.c (mm6_scene5_wget_*): one MM5 frame per MM6 frame on the
 * Q5 model, every asset read from the MM5 ROM at run time.
 *
 * MM5 (bank $17 L8860): horizontal mirroring, pseudo-stage $10 / $0F screens 3 and 4 into NT $2000 / $2800 (DAFC),
 * CHR and colours L89FC y $98, Mega Man (slot 0, animation $1B: the spin) at x $80 y $6C, scroll Y $57 and the IRQ
 * split (mode 6: NT $2800 from row 14) at line $CE, a fade in; the shutter (scroll and split line 3 a frame closer
 * till the scroll is 0: the rails close on the green band); the stars ($8FE0, 16 sprites drifting down-left, L8A4A
 * each frame); four turns of the spin with Mega Man's colours fading in from black every 8 frames; two turns of the
 * flash (every 8 frames the weapon's colours $8ED7 or the normal ones, by bit 3 of the frame counter); 60 frames;
 * the text (a letter every 8 frames at PPU $2AC6, spaces free; a second thing on rows 24 / 26 after "AND"); 180
 * frames. MM5 then goes to its password screen; here the look is over and MM6's demo follows on the backdrop.
 *
 * The remix's changes: the name is any weapon's (mm6_wget.c's full names: MM5's font has A-Z, 0-9, '-' and '.'), as
 * "YOU GOT <name>." (moved left when it would run past column 31); with a second thing won (Super Arrow, Rush Jet,
 * an item ...) MM5's three-line form: "YOU GOT <name>", "AND" where MM5's Gyro text has it, "<extra>." centred on
 * row 26 as MM5 centres "RUSH JET." / "SUPER ARROW.". "YOU GOT " and "AND" and their places come from MM5's own texts.
 * The flash uses the weapon's two colours in MM5's palette order (0F 0F light dark: MM5's $8ED7 blocks are the same
 * colours as the remix's for MM5's weapons). Proto Man: his colours (light $10, dark $16, as the MM4 look) from the
 * set-up through the flash's "normal" frames. No music here (mm6_music.c plays MM5's $14) and no sounds (MM5's
 * screen has none).
 *
 * The split: MM6 shows it (mm6_scene5.c ext_split, mode 6), so the look is MM5's picture. The demo's backdrop is one
 * nametable without a split; see mm6_wget5_backdrop. */
#include "mm6_words.h"
#include "mm6_lang.h"
#include "mm6_scene5_int.h"
#include "mm6_wget.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int mm6_scene5_wget_start(void);                          /* mm6_scene5.c */
void mm6_scene5_wget_frame(void);
int mm6_scene5_wget_over(void);
void mm6_scene5_wget_host(int on);
void mm6_scene5_wget_stop(void);

enum {
    A_SET = 0x8B74, SET_Y = 0x98,       /* L89FC y $98: R0-R5 ($8B74), then 32 colours ($8B7A) */
    A_COL = 0x8ED7,                     /* L8971: 4 colours per stage (sprite palette 0), +$20 the normal ones */
    A_FACE = 0x8EFB,                    /* L8971: sprite palette 1 at each flash */
    A_TEXT_OFF = 0x8EFF, A_TEXT = 0x8F07,   /* L89B1: the stages' texts (ASCII = tiles, $5C hi lo = a new line) */
    A_REC = 0x8FDB,                     /* L89A3: the write record: the first letter's PPU address */
    A_STARS = 0x8FE0,                   /* L8A3A: 16 star sprites -> OAM $02C0 */
    STAR_BANK = 0x49,                   /* L8A3A: sprite bank R3 */
    MM_ANIM = 0x1B, MM_X = 0x80, MM_Y = 0x6C,
    SCROLL0 = 0x57, LINE0 = 0xCE, IRQ_MODE = 6, SHUT_STEP = 3,
    TEXT_STAGE = 0,                     /* "YOU GOT " from Gravity Man's text */
    AND_STAGE = 3,                      /* "AND" and the rows of the three-line form from Gyro Man's */
};
static uint8_t b17(unsigned a) { return m5_b(0x17, a); }

#define s_w (*mm6_wget_current())                       /* the weapon (mm6_wget.c keeps it: savestates) */

/* ---- the text --------------------------------------------------------------------------------------------- */
typedef struct { uint16_t a; uint8_t t; } Cell;
enum { MAXC = 96 };

static unsigned text_at(int stage) { return A_TEXT + b17(A_TEXT_OFF + (unsigned)stage); }
static uint8_t glyph(char c)                             /* MM5's font: ASCII tiles ($20 space is a box: never) */
{
    if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '.') return (uint8_t)c;
    return 0;
}
/* one line of letters from PPU address a (columns past 31 dropped; spaces write nothing and cost no frame) */
static int s_demo;                                       /* the letters are where the demo's backdrop has them (mm6_wget5_backdrop) */
static const char *s_say;                                /* the next line in another language, for words() below; NULL: not wanted */
static int emit(Cell *c, int n, unsigned a, const char *s)
{
    if (s_say) { const int at = (int)((s_demo ? 0 : Q5.mir ? a >> 11 & 1 : a >> 10 & 1) * 0x400 + (a & 0x3FF)) + 32 * s_demo; const int over = (int)(a & 0x1F) + mm6_lang_cells(s_say, 0) - 31; mm6_words_watch_text(at, s, 0, glyph, s_say, over > 0 ? -over : 0); s_say = NULL; }
    for (unsigned i = 0; s[i] && n < MAXC; ++i) {
        uint8_t t = glyph(s[i]);
        if (!t || (a & 0x1F) + i > 31) continue;
        c[n].a = (uint16_t)(a + i); c[n].t = t; ++n;
    }
    return n;
}
static unsigned fit(unsigned a, size_t len, unsigned col)   /* a's row at col, moved left to end by column 31 */
{
    if (col + len > 32) col = len >= 31 ? 1 : (unsigned)(32 - len);
    return (a & ~0x1Fu) | col;
}
/* every letter MM5's L89B1 would write for this weapon, in order */
static int cells(Cell *c, int say)                       /* say: tell mm6_words.c the other language's too */
{
    const char *name = s_w.name ? s_w.name : "", *extra = s_w.extra_name;
    char got[16], and_[8], line[64];
    unsigned p = text_at(TEXT_STAGE), k = 0, sp = 0;
    while (k < sizeof got - 1) {                         /* "YOU GOT ": up to its second space */
        uint8_t ch = b17(p + k);
        got[k++] = (char)ch;
        if (ch == ' ' && ++sp == 2) break;
    }
    got[k] = 0;
    const unsigned a1 = (unsigned)b17(A_REC) << 8 | b17(A_REC + 1);
    snprintf(line, sizeof line, "%s%s%s", got, name, extra ? "" : ".");
    char ja[96];
    if (say) { snprintf(ja, sizeof ja, mm6_tr_in("MM5", extra ? "YOU GOT %s" : "YOU GOT %s."), s_w.ja ? s_w.ja : name); s_say = ja; }
    int n = emit(c, 0, fit(a1, strlen(line), a1 & 0x1F), line);
    if (!extra) return n;
    /* Gyro Man's text: "... \ hi lo AND \ hi lo RUSH JET." (a new line's letters start at lo + 1) */
    unsigned a2 = a1 + 0x40, a3 = a1 + 0x80, y = 0, i = 0;
    strcpy(and_, "AND");
    p = text_at(AND_STAGE);
    for (; y < 64 && b17(p + y) != 0x5C; ++y) {}
    if (y < 64) {
        a2 = ((unsigned)b17(p + y + 1) << 8 | b17(p + y + 2)) + 1;
        for (y += 3; i < sizeof and_ - 1 && b17(p + y) != 0x5C; ++y) and_[i++] = (char)b17(p + y);
        and_[i] = 0;
        if (b17(p + y) == 0x5C) a3 = ((unsigned)b17(p + y + 1) << 8 | b17(p + y + 2)) + 1;
    }
    if (say) s_say = mm6_tr_in("MM5", "AND");
    n = emit(c, n, a2, and_);
    if (say) { snprintf(ja, sizeof ja, mm6_tr_in("MM5", "%s."), s_w.extra_ja ? s_w.extra_ja : extra); s_say = ja; }
    snprintf(line, sizeof line, "%s.", extra);
    const size_t len = strlen(line);
    return emit(c, n, fit(a3, len, (unsigned)(16 - (int)len / 2 < 1 ? 1 : 16 - (int)len / 2)), line);
}

/* ---- colours ---------------------------------------------------------------------------------------------- */
static void normal(uint8_t out[4])                       /* $8ED7 + $20, or Proto Man's */
{
    for (int i = 0; i < 4; ++i) out[i] = b17(A_COL + 0x20u + (unsigned)i);
    if (s_w.proto) { out[2] = s_w.own_light; out[3] = s_w.own_dark; }
}
static void weapon(uint8_t out[4])                       /* $8ED7 + stage * 4 for any weapon: 0F 0F light dark */
{
    for (int i = 0; i < 2; ++i) out[i] = b17(A_COL + 0x20u + (unsigned)i);
    out[2] = s_w.light; out[3] = s_w.dark;
}

/* ---- the script ------------------------------------------------------------------------------------------- */
static void stars(void)                                  /* L8A4A's moves: y + 1, x - 1; stars 0-7 twice */
{
    for (int x = 0x3C; x >= 0; x -= 4)
        for (int k = 0; k < (x < 0x20 ? 2 : 1); ++k) {
            W5(0x2C3 + x, R5(0x2C3 + x) - 1);
            W5(0x2C0 + x, R5(0x2C0 + x) + 1);
            if (R5(0x2C0 + x) == 0xF0) W5(0x2C0 + x, 0);
        }
}
/* L8A4A: the stars, then F391 (OAM 4-$BF cleared, the entities drawn) and a frame */
#define STAR_FRAME() do { stars(); m5_render(4, -1); M5_YIELD(); } while (0)
/* L8A7D: n frames of L8A4A with $0570 cleared first (local l[1]) */
#define STAR_WAIT(n) do { Q5.l[1] = (uint8_t)(n); do { W5(E_TIMER, 0); STAR_FRAME(); } while (--Q5.l[1]); } while (0)

/* locals: l[0] the letter, l[1] STAR_WAIT, l[2] turns left ($0E), l[3] the fade amount ($0F); l[11..15] the model's */
void m5_wget_step(void)
{
    switch (Q5.pc) {
    case 0:
        m5_entity_clear();                               /* (C3F1's fade out of the stage select: nothing to fade) */
        m5_oam_clear(0);
        m5_scroll_reset();
        M5_YIELD();
        m5_render_off();
        m5_mirror(1);
        W5(Z_STAGE, 0x10); W5(Z_STAGE2, 0x0F);
        W5(0x10, 0); W5(Z_SCREEN, 3);
        M5_DRAW_SCREEN();
        W5(0x10, 8); W5(Z_SCREEN, 4);
        M5_DRAW_SCREEN();
        for (int i = 0; i < 6; ++i) W5(Z_BANK0 + i, b17(A_SET + SET_Y + (unsigned)i));   /* L89FC */
        for (int i = 0; i < 32; ++i) W5(PAL_T + i, b17(A_SET + 6 + SET_Y + (unsigned)i));
        if (s_w.proto) { uint8_t p[4]; normal(p); for (int i = 0; i < 4; ++i) W5(PAL_T + 16 + i, p[i]); }
        W5(E_TYPE, 1);
        W5(E_XS, 0); W5(E_YS, 0); W5(E_FLAGS, 0);
        m5_set_sub(0, MM_ANIM);
        W5(E_Y, MM_Y); W5(E_X, MM_X);
        W5(Z_SY, SCROLL0); W5(Z_LINE, LINE0); W5(Z_MODE, IRQ_MODE);
        m5_render_on();
        M5_YIELD();
        M5_FADE_IN();                                    /* (the music $14 is mm6_music.c's) */
        do {                                             /* L8901: the shutter */
            W5(Z_SY, R5(Z_SY) - SHUT_STEP);
            W5(Z_LINE, R5(Z_LINE) - SHUT_STEP);
            M5_YIELD();
        } while (R5(Z_SY));
        W5(Z_TICK, 0);
        Q5.l[3] = 0x30; Q5.l[2] = 4;
        for (int i = 0; i < 0x40; ++i) W5(0x2C0 + i, b17(A_STARS + (unsigned)i));   /* L8A3A */
        W5(Z_BANK0 + 3, STAR_BANK);
        for (;;) {                                       /* L8925: four turns, the colours in from black */
            if (!(R5(Z_TICK) & 7)) {
                for (int y = 7; y >= 0; --y) {
                    int c = R5(PAL_T + 16 + y) - Q5.l[3];
                    W5(PAL + 16 + y, c < 0 ? 0x0F : c);
                }
                W5(Z_PAL_DIRTY, 0xFF);
                if (Q5.l[3]) Q5.l[3] = (uint8_t)(Q5.l[3] - 0x10);
            }
            STAR_FRAME();
            if (R5(E_PHASE) | R5(E_TIMER)) continue;
            if (!--Q5.l[2]) break;
        }
        W5(Z_TICK, 0);
        Q5.l[2] = 2;
        for (;;) {                                       /* L895D: two turns of the flash */
            if (!(R5(Z_TICK) & 7)) {
                uint8_t blk[4];
                if (R5(Z_TICK) & 8) weapon(blk); else normal(blk);
                for (int y = 0; y < 4; ++y) {
                    W5(PAL + 16 + y, blk[y]); W5(PAL_T + 16 + y, blk[y]);
                    W5(PAL + 20 + y, b17(A_FACE + (unsigned)y)); W5(PAL_T + 20 + y, b17(A_FACE + (unsigned)y));
                }
                W5(Z_PAL_DIRTY, 0xFF);
            }
            STAR_FRAME();
            if (R5(E_PHASE) | R5(E_TIMER)) continue;
            if (!--Q5.l[2]) break;
        }
        STAR_WAIT(0x3C);
        if (mm6_lang() != MM6_LANG_ENGLISH) { Cell c[MAXC]; (void)cells(c, 1); }
        for (Q5.l[0] = 0;; ++Q5.l[0]) {                  /* L89B1: the text */
            {
                Cell c[MAXC];
                if (Q5.l[0] >= cells(c, 0)) break;
                W5(0x780, c[Q5.l[0]].a >> 8); W5(0x781, c[Q5.l[0]].a & 0xFF); W5(0x782, 0);
                W5(0x783, c[Q5.l[0]].t); W5(0x784, 0xFF);
                W5(Z_NT_DIRTY, 0xFF);
            }
            STAR_WAIT(8);
        }
        STAR_WAIT(0xB4);                                 /* L89F4 (then MM5's password screen: here MM6's demo) */
        Q5.fin = 1;
        for (;;) M5_YIELD();
    default:
        return;
    }
}
unsigned m5_wget_yields(void) { return __COUNTER__; }

/* ---- the look's interface (mm6_wget.h) ---------------------------------------------------------------------- */
int mm6_wget5_begin(const MM6Wget *w)
{
    (void)w;
    return mm6_scene5_wget_start();
}
int mm6_wget5_frame(void)
{
    mm6_scene5_wget_frame();
    if (getenv("MM6_WGET5_TRACE") && !(Q5.frames % 10)) {
        int n = 0;
        for (int i = 0; i < 256; i += 4) n += Q5.oam[i] < 0xEF;
        fprintf(stderr, "[wget5] f %u pc %u oam %d sub %02X phase %02X timer %02X tick %02X sy %02X line %02X narm %u l %02X %02X %02X %02X\n",
                Q5.frames, Q5.pc, n, R5(E_SUB), R5(E_PHASE), R5(E_TIMER), R5(Z_TICK), R5(Z_SY), R5(Z_LINE), Q5.narm,
                Q5.l[0], Q5.l[1], Q5.l[2], Q5.l[3]);
    }
    return mm6_scene5_wget_over();
}

/* The backdrop: MM5's finished picture is two nametables (NT $2000 to line 119, then NT $2800 from its pixel row 114:
 * the lower rail and the text 6 px lower than their rows). One nametable can't shift by 6 px, and shifting the lower
 * part a whole row (2 px off) would put the band's last green row and the rail's top in one attribute block (green
 * needs palette 2, the rail palette 1). So: NT $2000's rows 0-14, NT $2800's rows 15-21 where they are (the rail 6 px
 * higher than under the split), its text rows 21-28 one row down (2 px lower); attributes rebuilt from each tile's
 * own palette (no block mixes two). */
static uint8_t pal_of(const uint8_t *nt, unsigned r, unsigned c)
{
    const uint8_t a = nt[0x3C0 + (r >> 2) * 8 + (c >> 2)];
    return (uint8_t)((a >> ((r & 2) << 1 | (c & 2))) & 3);
}
void mm6_wget5_backdrop(MM6WgetBackdrop *b)
{
    for (unsigned a = 0; a < 0x1000; ++a)                /* BG $0000 (PPUCTRL $88): R0 / R1 as 2 KB banks */
        b->chr[a] = m5_chr((Q5.bank[a >> 11] & 0xFE) + ((a >> 10) & 1))[a & 0x3FF];
    uint8_t pal[30][32];
    for (unsigned r = 0; r < 30; ++r) {
        const uint8_t *nt = r < 15 ? Q5.ciram : Q5.ciram + 0x400;
        const unsigned sr = r <= 21 ? r : r - 1;
        for (unsigned c = 0; c < 32; ++c) {
            b->nt[r * 32 + c] = nt[sr * 32 + c];
            pal[r][c] = pal_of(nt, sr, c);
        }
    }
    for (unsigned qr = 0; qr < 8; ++qr)
        for (unsigned qc = 0; qc < 8; ++qc) {
            uint8_t v = 0;
            for (unsigned q = 0; q < 4; ++q) {           /* each 16x16 block: the palette of its first non-blank tile */
                const unsigned r0 = qr * 4 + (q >> 1) * 2, c0 = qc * 4 + (q & 1) * 2;
                uint8_t p = 0;
                for (unsigned k = 0; k < 4; ++k) {
                    const unsigned r = r0 + (k >> 1), c = c0 + (k & 1);
                    if (r < 30 && b->nt[r * 32 + c]) { p = pal[r][c]; break; }
                }
                v |= (uint8_t)(p << (q * 2));
            }
            b->nt[0x3C0 + qr * 8 + qc] = v;
        }
    memcpy(b->pal, Q5.pal, sizeof b->pal);
    b->dx = MM_X - 0xA0;                                 /* MM6's Mega Man (x $A0 y $74) where MM5's spun */
    b->dy = MM_Y - 0x74;
    mm6_scene5_wget_host(0);                             /* the model stops presenting */
    if (mm6_lang() != MM6_LANG_ENGLISH) { Cell c[MAXC]; mm6_words_clear(); s_demo = 1; (void)cells(c, 1); s_demo = 0; }
}
void mm6_wget5_end(void) { mm6_scene5_wget_stop(); }
