/* [T4] MM4's title screen as the remix's title (mm6_title.c picks a game at power-on; this is MM4's).
 * Research: tools/crossover/title/TITLE_MM4.md. Hosted by mm6_scene4.c (mm6_scene4_title_*): one MM4 frame per
 * MM6 title-loop frame, on the Q4 model (mm6_scene4_int.h), every asset read from the MM4 ROM at run time.
 *
 * MM4 (bank $39): L_8037 runs the intro (bank $1B L_8E36: not here yet), then L_8495 draws menu screen 1
 * (pseudo-stage $884E[1] = $11 screen 2 in 32 columns, visual set $11, palette $872E + 32 copied straight to the
 * live palette: the title appears at once), the OAM list $8856/$885A[1] (the cursor), music $8879[1] ($12).
 * The menu loop L_804D waits $04B0 frames, then stops the music and replays the intro.
 *
 * The remix's changes: the "IV" (rows 12-17, tiles $32-$57, BG palette 2 = MM6's VI roles) is cleared and the
 * NES REMIX strip of mm6_title_logo.h is drawn on rows 12-13 from column 8 into tiles $38-$53 (the attributes of
 * columns 8-11 / 20-23 there become palette 2); PRESS START / PASS WORD become the remix's menu (mm6_save.c owns
 * it: the rows of mm6_save.c from row 19 on, two apart, in MM4's font, row 23's attributes palette 1), with
 * MM4's cursor sprite on the row mm6_save.c's cursor is on. Input and the choice are mm6_save.c's. */
#include "mm6_words.h"
#include "mm6_lang.h"
#include "mm6_scene4_int.h"
#include "mm6_title_logo.h"
#include "mm6_title_rock.h"
#include "mm6_title_part.h"
#include <stdio.h>
#include <string.h>

void mm6_save_title_menu(int *rows, int *row);           /* mm6_save.c: 0 rows = no menu yet */
const char *mm6_save_title_label(int i);                 /* its rows' words, "" past the last */


enum {
    A_MENU_STAGE = 0x884E,              /* menu screen -> pseudo-stage */
    A_MENU_PAL   = 0x872E,              /* menu screen palettes, 32 each */
    A_OAM_LO     = 0x8856, A_OAM_HI = 0x885A,
    A_MUSIC      = 0x8879,
};
enum { SCREEN_TITLE = 1, LOGO_TILE = 0x38, FONT_A = 0x0A, MENU_COL = 6, MENU_ROW = 19,
       CUR_Y = 0x97, TIMEOUT = 0x04B0 };
static uint8_t b39(unsigned a) { return m4_b(0x39, a); }

static void nt_put(unsigned row, unsigned col, uint8_t t) { m4_ppu_write(0x2000 + row * 32 + col, t); }

/* the ROCKMAN titles (mm6_title_rock.c): its first palette is the logo's upper half, the words' one becomes the lower; they take the strip's, white there too */
static const uint8_t k_rock_pal[3] = {0, 1, 2};
static void write_now(uint16_t at, uint8_t v) { m4_ppu_write(at, v); }
static const Mm6Rock *rock(void)
{
    uint8_t nt[0x400];
    if (!mm6_rock_on()) return NULL;
    for (unsigned i = 0; i < sizeof nt; ++i) nt[i] = m4_ppu_read(0x2000 + i);
    return mm6_rock_draw(4, nt, 0, write_now, k_rock_pal, 1, 2);
}
static void logo(void)
{
    const Mm6Rock *k = rock();
    if (k) {
        for (int i = 0; i < 3; ++i) { W4(PAL + 1 + i, k->a[i]); W4(PAL + 5 + i, k->b[i]); W4(PAL + 9 + i, k->c[i]); }
        for (int i = 0; i < 16; ++i) W4(PAL_T + i, R4(PAL + i));
        W4(Z_PAL_DIRTY, 0xFF);
        return;
    }
    for (int t = 0; t < MM6_LOGO_TILES; ++t)
        for (int i = 0; i < 16; ++i) m4_ppu_write((unsigned)(LOGO_TILE + t) * 16 + i, k_logo_chr[t][i]);
    for (unsigned r = 12; r <= 17; ++r)
        for (unsigned c = 12; c <= 19; ++c) nt_put(r, c, 0);
    for (unsigned r = 0; r < 2; ++r)
        for (unsigned c = 0; c < MM6_LOGO_COLS; ++c)
            nt_put(MM6_LOGO_ROW + r, MM6_LOGO_COL + c, (uint8_t)(LOGO_TILE + k_logo_nt[r][c] - MM6_LOGO_FIRST_TILE));
    /* attribute row 3 (tile rows 12-15): the top quadrants of columns 8-11 and 20-23 to palette 2 */
    m4_ppu_write(0x23DA, (uint8_t)((m4_ppu_read(0x23DA) & 0xF0) | 0x0A));
    m4_ppu_write(0x23DD, (uint8_t)((m4_ppu_read(0x23DD) & 0xF0) | 0x0A));
}

static uint8_t font(char ch) { return ch >= 'A' && ch <= 'Z' ? (uint8_t)(FONT_A + ch - 'A') : 0; }
static void text(unsigned row, const char *s)            /* 11 cells from column 6, MM4's font */
{
    mm6_words_line((int)(row * 32 + MENU_COL), mm6_tr(s), 11, 0, font, write_now);
}
/* the remix menu over PRESS START / PASS WORD, and the cursor on its row */
static void menu(void)
{
    int rows = 0, row = 0;
    mm6_save_title_menu(&rows, &row);
    if (!rows) return;
    if (Q4.l2[0] != rows) {
        Q4.l2[0] = (uint8_t)rows;
        for (int i = 0; i < 4; ++i) text(MENU_ROW + 2 * (unsigned)i, mm6_save_title_label(i));
        /* row 23 (attribute row 5, bottom half): palette 1 under columns 6-15, as rows 18-21 */
        m4_ppu_write(0x23E9, (uint8_t)((m4_ppu_read(0x23E9) & 0x3F) | 0x40));
        m4_ppu_write(0x23EA, (uint8_t)((m4_ppu_read(0x23EA) & 0x0F) | 0x50));
        m4_ppu_write(0x23EB, (uint8_t)((m4_ppu_read(0x23EB) & 0x0F) | 0x50));
        /* row 25 (attribute row 6, top half): the same */
        m4_ppu_write(0x23F1, (uint8_t)((m4_ppu_read(0x23F1) & 0xF3) | 0x04));
        m4_ppu_write(0x23F2, (uint8_t)((m4_ppu_read(0x23F2) & 0xF0) | 0x05));
        m4_ppu_write(0x23F3, (uint8_t)((m4_ppu_read(0x23F3) & 0xF0) | 0x05));
        rock();                                          /* (the words' palette) */
    }
    W4(0x200, CUR_Y + 0x10 * row);
}


/* ---- the intro: bank $1B L_8E36 (fake stage $13) ------------------------------------------------- */
enum {
    T_BOX = 0x9422, T_PLATE = 0x942D, T_ROWS = 0x9480, T_FLY_SUB = 0x9482, T_FLY_Y = 0x9485, T_FLY_X = 0x9488,
    T_FLASH = 0x948B, T_RAMP = 0x94EB, T_GLINT = 0x950B, T_STR_LO = 0x97AC, T_STR_HI = 0x97B9, T_PALSETS = 0x8875,
    PA_PROG = 0x6F0, PA_FRAME = 0x6F4, PA_DELAY = 0x6F8,
};
static uint8_t b1b(unsigned a) { return m4_b(0x1B, a); }
static int held(void) { return (R4(Z_JOYH) & 0x10) != 0; }
static void palette_set(uint8_t y) { for (unsigned x = 0; x < 0x20; ++x) W4(PAL_T + x, b1b(T_PALSETS + y + x)); }   /* L_8866 */
static void fliers(void)                                 /* L_9279 */
{
    for (int x = 2; x < 4; ++x) {
        if (R4(E_HP + x)) {
            W4(E_HP + x, R4(E_HP + x) - 1);
            if (R4(E_HP + x)) continue;
            m4_set_sub(x, 0x0D);
        }
        unsigned nx = R4(E_X + x) + 8u;
        W4(E_X + x, nx);
        if (nx < 0x100) continue;
        W4(E_X + x, 0);
        m4_set_sub(x, 0);
        W4(E_HP + x, 0x1E);
    }
    unsigned y = ((R4(Z_TICK) >> 1) & 1) << 2;
    W4(0x612, b1b(T_GLINT + y)); W4(0x616, b1b(T_GLINT + y + 1)); W4(0x61A, b1b(T_GLINT + y + 2)); W4(0x61E, b1b(T_GLINT + y + 3));
    W4(Z_PAL_DIRTY, 0xFF);
}
static void pan(void)                                    /* L_9332's mode $0A / $0B work */
{
    if (R4(Z_MODE) < 0x0A) return;
    W4(0x69, R4(0x69) - 0x10);
    if (R4(Z_MODE) != 0x0B) return;
    W4(Z_CAMX, R4(Z_CAMX) + 8);
    Q4.l2[4] = 1;                                        /* for the split (mm6_scene4.c want_split) */
    if (R4(E_X) < 8) W4(E_TYPE, 0);
    W4(E_X, R4(E_X) - 8);
    if (R4(0x331) < 8) W4(0x301, 0);
    W4(0x331, R4(0x331) - 8);
}
static void plate(uint8_t y)                             /* L_9388 */
{
    unsigned p = b1b(T_STR_LO + y) | (unsigned)b1b(T_STR_HI + y) << 8;
    for (int i = 0x51; i >= 0; --i) W4(0x780 + i, b1b(T_PLATE + (unsigned)i));
    unsigned x = 3, row = 0, k = 0;
    for (;;) {
        uint8_t c = b1b(p + k);
        if (c == 0xFF) break;
        if (c == 0xFD) { ++k; x = b1b(T_ROWS + row++); continue; }
        W4(0x780 + x, c); ++k; ++x;
    }
    char key[16];                                        /* in Japanese, or with Rockman's names */
    snprintf(key, sizeof key, "MM4 STORY %d", y + 1);
    mm6_words_clear();
    if (mm6_words_page(key, 22 * 32 + 4, 64, 28, 0, 0, FONT_A + 'E' - 'A')) for (int r = 0; r < 3; ++r) for (int i = 0; i < 24; ++i) W4(0x783 + 27 * r + i, 0);
    else for (int r = 0; r < 3; ++r) {
        char was[25];
        for (int i = 0; i < 24; ++i) { const uint8_t c = R4(0x783 + 27 * r + i); was[i] = c >= FONT_A && c < FONT_A + 26 ? (char)('A' + c - FONT_A) : c == 0x24 ? '.' : ' '; }
        was[24] = 0;
        const char *now = mm6_names(was);
        if (strlen(now) == 24) for (int i = 0; i < 24; ++i) if (now[i] >= 'A' && now[i] <= 'Z') W4(0x783 + 27 * r + i, font(now[i]));   /* (as long as the old ones) */
    }
    W4(Z_NT_DIRTY, 0xFF);
}
static void text_colour(void)                            /* L_93C2 / L_93F1's step */
{
    int v = (int)R4(0x62D) - R4(0x08);
    W4(0x60D, v < 0 ? 0x0F : v);
    W4(Z_PAL_DIRTY, 0xFF);
}
/* entity_tick_frame (FCE3) */
#define ETF() do { W4(Z_OAMC, 4); M4_ETICK(); } while (0)
/* L_9332: X frames of the scene (0 = 256); START held cuts it short. Counter temp_0F, as MM4. */
#define RUN(n) do {                                                                  \
        W4(0x0F, (n));                                                                \
        do {                                                                          \
            if (R4(0x303)) fliers();                                                  \
            pan();                                                                    \
            ETF();                                                                    \
            if (held()) break;                                                        \
            W4(0x0F, R4(0x0F) - 1);                                                   \
        } while (R4(0x0F));                                                           \
        W4(Z_SKIP, 0);                                                                \
    } while (0)
#define SKIP() do { if (held()) goto intro_exit; } while (0)   /* L_9251: the return becomes $9231 */
#define TEXT_IN() do { W4(0x08, 0x40); W4(0x62D, 0x30);                              \
        for (;;) { text_colour(); RUN(10); if (held()) break;                         \
                   if (R4(0x08) < 0x10) break; W4(0x08, R4(0x08) - 0x10); } } while (0)
#define TEXT_OUT() do { W4(0x08, 0); W4(0x62D, 0x30);                                 \
        for (;;) { text_colour(); RUN(10); if (held()) break;                         \
                   W4(0x08, R4(0x08) + 0x10); if (R4(0x08) == 0x50) break; } } while (0)
/* L_92D0: caption y for x frames */
#define CAPTION(y, x) do { W4(0x09, (y)); W4(0x0A, (x)); TEXT_OUT(); RUN(0x3C);          \
        if (!held()) { plate(R4(0x09)); TEXT_IN(); RUN(R4(0x0A)); } } while (0)
/* L_92F0: flier x */
static void launch(int x)
{
    W4(E_TYPE + x, 0x60); W4(E_FLAGS + x, 0x80);
    m4_set_sub(x, b1b(T_FLY_SUB + x));
    W4(E_Y + x, b1b(T_FLY_Y + x)); W4(E_X + x, b1b(T_FLY_X + x));
    W4(E_YS + x, 0); W4(E_XS + x, 0);
    m4_snd(0x37);
}
/* L_9319: four whooshes, 20 frames apart (temp_08) */
#define WHOOSH() do { W4(0x08, 4);                                                    \
        do { m4_snd(0x37); if (held()) break; RUN(0x14); W4(0x08, R4(0x08) - 1); } while (R4(0x08)); } while (0)
/* L_87F1: fake stage $13, visual set x, 32 columns, camera reset */
#define DRAW_SCENE(x) do {                                                            \
        W4(Z_STAGE, 0x13);                                                            \
        M4_VISUALS(x);                                                                \
        W4(Z_COL, 0);                                                                 \
        do { m4_nt_column(); M4_YIELD(); W4(Z_COL, (R4(Z_COL) + 1) & 0x1F); } while (R4(Z_COL)); \
        W4(Z_CAMS, 0); W4(Z_CAMX, 0); W4(Z_CAMH, 0); W4(Z_SY, 0); W4(0x130, 0); W4(0x131, 0); W4(0x132, 0); \
    } while (0)
#define CLEAR_ALL() do { M4_FADE_OUT(); W4(Z_OAMC, 4); m4_oam_clear(); m4_entity_clear_all(); M4_YIELD(); } while (0)

int m4_title_in_intro(void) { return Q4.l2[3]; }
void m4_title_step(void)
{
    switch (Q4.pc) {
    case 0:
        if (mm6_title_part() == MM6_TITLE_ONLY) { W4(Z_SKIP, 0); m4_entity_clear_all(); goto title; }   /* [STYLE] another game's intro was before it */
    intro:
        /* L_8037: the intro (bank $1B L_8E36) */
        Q4.l2[3] = 1;
        W4(Z_SKIP, 0);
        CLEAR_ALL();
        /* 1: "AD 200X" */
        W4(Z_SCREEN, 5); DRAW_SCENE(0x55); palette_set(0x60);
        for (int y = 0x0A; y >= 0; --y) W4(0x780 + y, b1b(T_BOX + (unsigned)y));
        mm6_words_clear();
        if (mm6_words_page("MM4 YEAR", 0x18C, 0, 8, 0, 0, FONT_A + 'E' - 'A')) for (int y = 0; y < 7; ++y) W4(0x783 + y, 0);
        W4(Z_NT_DIRTY, 0xFF);
        M4_YIELD();
        RUN(0x78); SKIP();
        m4_snd_param(0x0A);
        M4_FADE_IN();
        RUN(0x78); SKIP();
        M4_FADE_OUT(); M4_YIELD();
        /* 2: the city */
        W4(Z_SCREEN, 0); DRAW_SCENE(0x55); palette_set(0x80);
        M4_YIELD();
        plate(0);
        M4_FADE_IN();
        RUN(0x3C); SKIP();
        TEXT_IN();
        RUN(0xB4); SKIP();
        CAPTION(1, 0x3C);
        for (int x = 3, y = 0xBA; x >= 0; --x, --y) { W4(PA_PROG + x, y); W4(PA_FRAME + x, 0); W4(PA_DELAY + x, 0); }
        RUN(0x78); SKIP();
        CAPTION(2, 0xB4);
        CAPTION(3, 0x3C);
        launch(0); RUN(0x28); SKIP();
        launch(1); RUN(0x28); SKIP();
        launch(2);
        WHOOSH();
        CAPTION(4, 0x14);
        WHOOSH(); WHOOSH(); WHOOSH();
        CAPTION(5, 0x14);
        WHOOSH(); WHOOSH(); WHOOSH();
        CLEAR_ALL();
        /* 3: the capsule */
        W4(Z_SCREEN, 1); DRAW_SCENE(0x56); palette_set(0xA0);
        W4(E_TYPE, 0x60); W4(0x301, 0x60); W4(E_FLAGS, 0x80); W4(0x529, 0x80);
        m4_set_sub(0, 0x33);
        W4(E_Y, 0x47); W4(E_X, 0x80); W4(0x331, 0x80);
        W4(E_YS, 0); W4(E_XS, 0); W4(0x391, 0); W4(0x349, 0);
        m4_set_sub(1, 0x07);
        W4(0x379, 0x77);
        ETF();
        W4(Z_SKIP, 0);
        RUN(0x60); SKIP();
        M4_FADE_IN();
        CAPTION(6, 0xB4);
        CAPTION(7, 0x14);
        m4_set_sub(0, 0x08);
        do RUN(1); while (R4(E_PHASE) != 7);
        m4_set_sub(0, 0x38);
        W4(0x08, 0); W4(0x09, 0);
        do {
            for (unsigned x = 0; x < 0x20; ++x) W4(PAL + x, b1b(T_FLASH + R4(0x08) + x));
            W4(Z_PAL_DIRTY, 0xFF);
            W4(0x08, R4(0x08) + 0x20 == 0x60 ? 0 : R4(0x08) + 0x20);
            RUN(1); SKIP();
            W4(0x09, R4(0x09) - 1);
        } while (R4(0x09));
        CLEAR_ALL();
        /* 4: the face */
        W4(Z_SCREEN, 2); DRAW_SCENE(0x56); palette_set(0xC0);
        W4(E_TYPE, 0x60); W4(E_FLAGS, 0x80);
        m4_set_sub(0, 0x34);
        W4(E_Y, 0x8B); W4(E_X, 0x80); W4(E_YS, 0); W4(E_XS, 0);
        ETF();
        W4(Z_SKIP, 0);
        RUN(0x78); SKIP();
        M4_FADE_IN();
        RUN(0xF0); SKIP();
        m4_set_sub(0, 0x09);
        do { RUN(1); SKIP(); } while (R4(E_PHASE) != 0x21);
        m4_set_sub(0, 0x37);
        RUN(0x28); SKIP();
        W4(0x08, 0);
        do {
            for (unsigned x = 0; x < 8; ++x) {
                uint8_t c = b1b(T_RAMP + R4(0x08) + x);
                W4(PAL + x, c); W4(PAL_T + x, c); W4(0x610 + x, c); W4(0x630 + x, c);
            }
            W4(Z_PAL_DIRTY, 0xFF);
            W4(0x08, R4(0x08) + 8);
            RUN(0x0A); SKIP();
        } while (R4(0x08) != 0x20);
        CLEAR_ALL();
        /* 5: the highway */
        W4(Z_SCREEN, 3);
        RUN(0x3C); SKIP();
        RUN(0x78); SKIP();
        DRAW_SCENE(0x57); palette_set(0xE0);
        for (int x = 0; x < 4; ++x) { W4(E_TYPE + x, 0x60); W4(E_FLAGS + x, 0x80); }
        m4_set_sub(0, 0x01);
        W4(E_Y, 0x4F); W4(E_X, 0x7C);
        W4(E_YS, 0); W4(E_XS, 0); W4(0x391, 0); W4(0x349, 0); W4(0x392, 0); W4(0x34A, 0); W4(0x393, 0); W4(0x34B, 0);
        W4(0x46A, 0); W4(0x46B, 0);
        m4_set_sub(1, 0x05); W4(0x379, 0x7F); W4(0x331, 0x80);
        m4_set_sub(2, 0x0D); W4(0x332, 0x40);
        m4_set_sub(3, 0x0D); W4(0x333, 0xC0);
        W4(0x37A, 0x2B); W4(0x37B, 0x2B);
        ETF();
        W4(Z_SKIP, 0);
        M4_FADE_IN();
        m4_snd_param(0x43);
        CAPTION(8, 0xB4);
        CAPTION(9, 0xB4);
        W4(PA_PROG, 0xBB); W4(PA_PROG + 1, 0xBC); W4(PA_PROG + 3, 0xBD);
        W4(PA_FRAME, 0); W4(PA_DELAY, 0); W4(PA_FRAME + 1, 0); W4(PA_DELAY + 1, 0); W4(PA_FRAME + 3, 0); W4(PA_DELAY + 3, 0);
        W4(0x302, 0); W4(0x303, 0);
        W4(0x612, b1b(T_GLINT)); W4(0x616, b1b(T_GLINT + 1)); W4(0x61A, b1b(T_GLINT + 2)); W4(0x61E, b1b(T_GLINT + 3));
        W4(Z_PAL_DIRTY, 0xFF);
        m4_set_sub(0, 0x02);
        W4(Z_LINE, 0x80); W4(Z_MODE, 0x0A);
        do { RUN(1); SKIP(); } while (R4(PA_PROG) & 0x80);
        m4_set_sub(0, 0x03);
        CAPTION(0x0A, 0xB4);
        CAPTION(0x0B, 0xB4);
        CAPTION(0x0C, 0xB4);
        RUN(0x3C); SKIP();
        m4_set_sub(0, 0x04);
        do { RUN(1); SKIP(); } while (R4(E_PHASE) != 7);
        m4_set_sub(0, 0x35);
        m4_set_sub(1, 0x06);
        do { RUN(1); SKIP(); } while (R4(E_PHASE + 1) != 2);
        m4_set_sub(1, 0x36);
        RUN(0x78); SKIP();
        m4_snd_param(0xF6);
        W4(Z_MODE, 0x0B);
        RUN(0xB4);
        M4_FADE_OUT();
    intro_exit:
        /* $9231 (also START's way out) */
        W4(Z_MODE, 0);
        for (int x = 0; x < 4; ++x) W4(PA_PROG + x, 0);
        for (int y = 0x1F; y >= 0; --y) W4(PAL_T + y, R4(PAL + y));
        RUN(0x3C);
    title:
        Q4.l2[3] = 0;
        W4(0x10, SCREEN_TITLE); W4(Z_SCREEN, 2);
        mm6_words_clear();
        /* ---- L_8495 ---- */
        M4_FADE_OUT();
        W4(Z_OAMC, 4); m4_oam_clear();
        M4_YIELD();
        if (mm6_title_part() == MM6_INTRO_ONLY) { mm6_title_over(); return; }
        W4(Z_STAGE, b39(A_MENU_STAGE + SCREEN_TITLE));
        M4_VISUALS(R4(Z_STAGE));
        m4_menu_reset();
        W4(Z_COL, 0);
        do { m4_nt_column(); M4_YIELD(); W4(Z_COL, (R4(Z_COL) + 1) & 0x1F); } while (R4(Z_COL));
        for (int i = 0; i < 32; ++i) W4(PAL_T + i, b39(A_MENU_PAL + SCREEN_TITLE * 32 + i));
        {
            unsigned p = b39(A_OAM_LO + SCREEN_TITLE) | (unsigned)b39(A_OAM_HI + SCREEN_TITLE) << 8;
            for (unsigned y = 0; y < 256 && b39(p + y) != 0xFF; ++y) W4(0x200 + y, b39(p + y));
        }
        m4_snd_param(b39(A_MUSIC + SCREEN_TITLE));
        M4_YIELD();
        for (int i = 0; i < 32; ++i) W4(PAL + i, R4(PAL_T + i));   /* screen mode 2: no fade */
        W4(Z_PAL_DIRTY, 0xFF);
        logo();
        Q4.l2[0] = 0; mm6_words_clear();
        menu();
        /* ---- L_804D (input and the choice: mm6_save.c) ---- */
        Q4.l2[1] = TIMEOUT & 0xFF; Q4.l2[2] = TIMEOUT >> 8;
        do {
            menu();
            M4_YIELD();
            if (!Q4.l2[1]--) Q4.l2[2]--;
        } while (Q4.l2[1] | Q4.l2[2]);
        m4_snd_param(0xF0);
        if (mm6_title_part() == MM6_TITLE_ONLY) { mm6_title_over(); return; }
        goto intro;
    }
}
unsigned m4_title_yields(void) { return __COUNTER__; }
