/* [T5] MM5's intro and title screen as the remix's title (mm6_title.c picks a game at power-on; this is MM5's).
 * Research: tools/crossover/title/TITLE_MM5.md. Hosted by mm6_scene5.c (mm6_scene5_title_*): one MM5 frame per
 * MM6 title-loop frame, on the Q5 model (mm6_scene5_int.h), every asset read from the MM5 ROM at run time.
 *
 * MM5 (bank $17 at $8000): L8029 shows the boot screens (copyright, CAPCOM PRESENTS: left out here) and draws the
 * title into NT $2000 at boot (pseudo-stage $10 / $0F screen 0); L807D runs the intro (bank $0C $A000: ten
 * scenes in NT $2800, the last one on the title's own nametable with only BG palette 3 lit), then the title:
 * CHR / palette set $8B74 + 0, the cursor from $8C96, music $49, a fade in, and a menu loop that replays the
 * intro after $05A0 frames. START held cuts any scene short (LA1C6) and goes to the title.
 *
 * The remix's changes: the "V" (rows 12-17, columns 13-18) is cleared and the NES REMIX strip of
 * mm6_title_logo.h is drawn on rows 12-13 from column 8 on BG palette 1 (0F 26 20 16: MM6's VI roles) into 28
 * tiles the title does not use ($2B-$3F, $4B-$4F, $5B-$5C of bank $C4, patched into the CHR picture whenever
 * the title's banks are in, m5_title_chr); PRESS START / PASS WORD become the remix's menu (mm6_save.c owns it:
 * NEW GAME / JUKEBOX / OPTIONS on rows 21 / 23 / 25, with a save CONTINUE on row 19, in MM5's title font; B, C, G and I, which that font lacks,
 * are copied from MM5's ASCII font in bank $C2 into the unused digit tiles $03-$06); the ©CAPCOM 1992 line is
 * cleared. MM5's cursor sprite sits on mm6_save.c's row; its sounds are $27 (cursor) and $28 (choice). */
#include "mm6_words.h"
#include "mm6_lang.h"
#include "mm6_scene5_int.h"
#include "mm6_title_logo.h"
#include "mm6_title_rock.h"
#include "mm6_title_part.h"
#include "cyc_mod.h"
#include <stdio.h>
#include <string.h>

void mm6_save_title_menu(int *rows, int *row);           /* mm6_save.c: 0 rows = no menu yet */
const char *mm6_save_title_label(int i);                 /* its rows' words, "" past the last */

static uint8_t b0c(unsigned a) { return m5_b(0x0C, a); }  /* the intro's bank at $A000 */
static uint8_t b17(unsigned a) { return m5_b(0x17, a); }

enum {
    I_SET = 0xA3FB,                     /* LA373: per set (18 bytes): R0, R1, 16 BG colours */
    I_SPAL = 0xA467,                    /* LA373 / LA39B: sprite colours */
    I_TYPE = 0xA4A7, I_SUB = 0xA4B9, I_X = 0xA4CB, I_Y = 0xA4DD, I_DIR = 0xA4EF,   /* LA3A8: the actors */
    I_TURN = 0xA501,                    /* LA315: each silhouette's turn */
    I_TEXT_PAL = 0xA59C, I_TEXT_OFF = 0xA5A0, I_TEXT = 0xA5A3,   /* LA53F */
    T_SET = 0x8B74,                     /* L89FC: R0-R5, 32 colours (y 0 the title, $4C CAPCOM PRESENTS) */
    T_OAM = 0x8C96,                     /* L8A29: the title's sprites (y 0, 16 bytes) */
};
enum { MENU_ROW = 21, MENU_COL = 6, CUR_Y = 0xA7, TIMEOUT = 0x05A0 };
/* locals: l[0] START seen at the last frame, l[1] A50A's count, l[2] a loop index, l[3] in the intro,
 * l[6] / l[7] the title's timer, l[9] the menu's rows as drawn; l[11..15] the model's macros. l2[0]: paused. */

/* ---- the title picture -------------------------------------------------------------------------------- */
static const uint8_t k_logo_tiles[MM6_LOGO_TILES] = {
    0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38,
    0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x5B, 0x5C,
};
static void nt_put(unsigned row, unsigned col, uint8_t t) { m5_ppu_write(0x2000 + row * 32 + col, t); }

/* the ROCKMAN titles (mm6_title_rock.c): the logo's halves in the free third palette and in the words'; those take the strip's, white there too */
static const uint8_t k_rock_pal[3] = {2, 0, 1};
static void write_now(uint16_t at, uint8_t v) { if (at >= 0x2000) m5_ppu_write(at, v); }   /* (the tiles: m5_title_chr) */
static const Mm6Rock *rock(void)
{
    uint8_t nt[0x400];
    if (!mm6_rock_on()) return NULL;
    memcpy(nt, Q5.ciram, sizeof nt);
    return mm6_rock_draw(5, nt, 0, write_now, k_rock_pal, 0, 1);
}
static void rock_colors(void)
{
    const Mm6Rock *k = rock();
    if (k) for (int i = 0; i < 3; ++i) { W5(PAL_T + 9 + i, k->a[i]); W5(PAL_T + 1 + i, k->b[i]); W5(PAL_T + 5 + i, k->c[i]); }
}

static void title_patch(void)                            /* the remix's changes to the title's nametable */
{
    for (unsigned r = 12; r <= 17; ++r)                  /* the V */
        for (unsigned c = 13; c <= 18; ++c) nt_put(r, c, 0);
    for (unsigned r = 0; r < 2; ++r)
        for (unsigned c = 0; c < MM6_LOGO_COLS; ++c)
            nt_put(MM6_LOGO_ROW + r, MM6_LOGO_COL + c, k_logo_tiles[k_logo_nt[r][c] - MM6_LOGO_FIRST_TILE]);
    m5_ppu_write(0x23DA, 0xF5);                          /* rows 12-13, columns 8-11 / 20-23: palette 1 */
    m5_ppu_write(0x23DD, 0xF5);
    for (unsigned c = 10; c < 22; ++c) nt_put(26, c, 0); /* ©CAPCOM 1992 */
    rock();
}
/* the CHR picture (rebuilt by the model from the bank registers): the strip and the four letters */
void m5_title_chr(void)
{
    if (Q5.bank[0] != 0xC4 || Q5.bank[1] != 0xC6) return;
    const Mm6Rock *k = rock();
    if (k) { for (int t = 0; t < k->n; ++t) for (int i = 0; i < 16; ++i) cyc_mod_chr_poke((uint16_t)(k->tile[t] * 16 + i), k->chr[t][i]); }
    else for (int t = 0; t < MM6_LOGO_TILES; ++t)
        for (int i = 0; i < 16; ++i) cyc_mod_chr_poke((uint16_t)(k_logo_tiles[t] * 16 + i), k_logo_chr[t][i]);
    static const uint8_t k_from[4] = {0x43, 0x47, 0x49, 0x42};  /* C G I B of the ASCII font (2 KB bank $C2) */
    for (int k = 0; k < 4; ++k) {
        const uint8_t *src = m5_chr(0xC2 + (k_from[k] >> 6)) + (k_from[k] & 0x3F) * 16;
        for (int i = 0; i < 8; ++i) {                    /* its colour 1 becomes the title font's colour 2 */
            cyc_mod_chr_poke((uint16_t)((3 + k) * 16 + i), 0);
            cyc_mod_chr_poke((uint16_t)((3 + k) * 16 + 8 + i), src[i]);
        }
    }
}
static uint8_t glyph(char ch)
{
    if (ch == 'C') return 0x03;
    if (ch == 'G') return 0x04;
    if (ch == 'I') return 0x05;
    if (ch == 'B') return 0x06;
    return ch >= 'A' && ch <= 'Z' ? (uint8_t)(0x0A + ch - 'A') : 0;
}
static void text(unsigned row, const char *s)            /* 11 cells from column 6 */
{
    mm6_words_line((int)(row * 32 + MENU_COL), mm6_tr(s), 11, glyph(' '), glyph, write_now);
}
static void menu(void)
{
    int rows = 0, row = 0;
    mm6_save_title_menu(&rows, &row);
    if (!rows) return;
    if (Q5.l[9] != rows) {
        Q5.l[9] = (uint8_t)rows;
        for (int i = 0; i < 4; ++i) text(MENU_ROW + 2 * (unsigned)i - (rows == 4 ? 2 : 0), i < rows ? mm6_save_title_label(i) : "");
        /* row 25 (top of attribute row 6), columns 6-13: palette 0 */
        m5_ppu_write(0x23F1, 0xF3); m5_ppu_write(0x23F2, 0x30); m5_ppu_write(0x23F3, 0x0C);
        /* row 19 (bottom of attribute row 4), columns 6-15: the same */
        static const uint8_t keep[3] = {0x3F, 0x0F, 0x0F};
        for (unsigned i = 0; i < 3; ++i) m5_ppu_write(0x23E1 + i, Q5.ciram[0x3E1 + i] & keep[i]);
        rock();                                          /* (the words' palette) */
    }
    W5(0x200, CUR_Y - (rows == 4 ? 0x10 : 0) + 0x10 * row);
}

/* ---- the intro (bank $0C) ------------------------------------------------------------------------------ */
static void set_pal(uint8_t s)                           /* LA373 */
{
    unsigned y = s * 18u;
    W5(Z_BANK0, b0c(I_SET + y)); W5(Z_BANK0 + 1, b0c(I_SET + 1 + y));
    for (unsigned x = 0; x < 16; ++x) { W5(PAL_T + x, b0c(I_SET + 2 + y + x)); W5(0x630 + x, b0c(I_SPAL + x)); }
}
static void spal(uint8_t y)                              /* LA39B */
{
    for (int x = 15; x >= 0; --x, --y) W5(0x630 + x, b0c(I_SPAL + y));
}
static void spawn(uint8_t n, uint8_t y)                  /* LA3A8, without its closing frame */
{
    for (int x = 0; n; --n, ++x, ++y) {
        W5(E_TYPE + x, b0c(I_TYPE + y));
        m5_set_sub(x, b0c(I_SUB + y));
        W5(E_X + x, b0c(I_X + y)); W5(E_Y + x, b0c(I_Y + y));
        W5(E_T2 + x, b0c(I_DIR + y)); W5(E_V5 + x, y);
        static const uint16_t z[] = {E_XS, E_XSUB, E_YS, E_YSUB, E_T1, 0x4B0, 0x4C8, 0x4E0, 0x4F8, 0x510};
        for (unsigned i = 0; i < sizeof z / sizeof z[0]; ++i) W5(z[i] + x, 0);
    }
}
static void text_screen(uint8_t n)                       /* LA53F after its fade out and frame: rendering off */
{
    W5(Z_NTSEL, 2);
    for (int y = 3; y >= 0; --y) {
        uint8_t c = b0c(I_TEXT_PAL + (unsigned)y);
        W5(PAL_T + y, c); W5(PAL_T + 4 + y, c); W5(PAL_T + 8 + y, c); W5(PAL_T + 12 + y, c);
    }
    W5(Z_BANK0, 0xC2); W5(Z_BANK0 + 1, 0xC0);
    m5_fill_nt(0x28, 0, 0);
    unsigned y = b0c(I_TEXT_OFF + n);
    W5(E_TYPE, 0);
    for (unsigned x = 0;; ++x, ++y) {
        uint8_t c = b0c(I_TEXT + y);
        W5(0x780 + x, c);
        if (c == 0xFF) break;
    }
    m5_flush(0);
    char key[16];                                        /* in Japanese: over a picture without letters */
    static const uint8_t k_row[3] = {13, 11, 12};
    snprintf(key, sizeof key, "MM5 STORY %d", n + 1);
    const int page = Q5.mir ? 0x400 : 0;                 /* (its nametable $2800) */
    mm6_words_clear();
    if (mm6_words_page(key, page + k_row[n % 3] * 32, 64, 32, 1, 0, glyph('E'))) m5_fill_nt(0x28, 0, 0);
}
static void fall_down(int x)                             /* E979 */
{
    int s = (int)R5(E_YSUB + x) - R5(E_YV_S + x);
    W5(E_YSUB + x, s);
    unsigned p = (unsigned)(R5(E_Y + x) - R5(E_YV + x) - (s < 0)) & 0xFF;
    W5(E_Y + x, p);
    if (p >= 0xF0) { W5(E_Y + x, p + 0x10); W5(E_YS + x, R5(E_YS + x) + 1); }
}
static void rise(int x)                                  /* E999 */
{
    int s = (int)R5(E_YSUB + x) - R5(E_YV_S + x);
    W5(E_YSUB + x, s);
    int p = (int)R5(E_Y + x) - R5(E_YV + x) - (s < 0);
    W5(E_Y + x, p);
    if (p < 0) { W5(E_Y + x, (uint8_t)p - 0x10); W5(E_YS + x, R5(E_YS + x) - 1); }
}
static void gravity(int x)                               /* E9B7 */
{
    if (R5(0x52) && !x) return;
    int s = (int)R5(E_YV_S + x) - R5(0xA1);
    W5(E_YV_S + x, s);
    uint8_t v = (uint8_t)(R5(E_YV + x) - (s < 0));
    W5(E_YV + x, v);
    if ((v & 0x80) && v < 0xF9) { W5(E_YV + x, 0xF9); W5(E_YV_S + x, 0); }
}
static void fall(int x)                                  /* E7B7 for an actor (x != 0); the lab has no floor above y $93 */
{
    if (R5(E_YV + x) & 0x80) fall_down(x); else rise(x);
    gravity(x);
}
static void ring(void)                                   /* LA315's body before its frame */
{
    for (int x = 8; x >= 0; --x) {
        if (!R5(E_T1 + x)) {
            W5(E_T1 + x, 0x10);
            m5_set_dir(x, R5(E_T2 + x), 0x28);
            W5(E_T2 + x, (R5(E_T2 + x) + b0c(I_TURN + (unsigned)x)) & 0x0F);
        }
        W5(E_T1 + x, R5(E_T1 + x) - 1);
        m5_move_dir_x(x); m5_move_dir_y(x);
    }
}
static int ring_left(void) { uint8_t a = 0; for (int x = 0; x < 9; ++x) a |= R5(E_TYPE + x); return a != 0; }
static void city(void)                                   /* LA516's body after its frame: the explosions */
{
    if (R5(E_PHASE) != 0x0C) return;
    uint8_t s = (uint8_t)(R5(E_SUB) + 1);
    W5(E_SUB, s);
    m5_set_sub(0, s == 0x1D ? 0x1A : s);
    m5_snd(0x2B);
}
static void scarf(void)                                  /* LA1E3's body before its frame */
{
    if (R5(0x499)) { W5(0x499, R5(0x499) - 1); if (R5(0x499)) return; }
    m5_move_dir_x(1); m5_move_dir_y(1);
    W5(0x469, R5(0x469) - 1);
    if (R5(0x469)) return;
    W5(0x469, 0x33);
    W5(0x421, R5(0x421) ^ 3);
    W5(0x499, 0x19);
    W5(0x481, R5(0x481) - 1);
}

/* LA1D4: the pad (the host wrote $14 / $16), F363 (the actors drawn) and a frame; l[0] = START held */
#define FRAME() do { Q5.l[0] = R5(0x16) & 0x10; W5(Z_TICK, 1); m5_render(4, 0); M5_YIELD(); } while (0)
/* LA50A: x frames (0 = 256) or until START */
#define WAIT(x) do { Q5.l[1] = (uint8_t)(x); do { FRAME(); if (Q5.l[0]) break; } while (--Q5.l[1]); } while (0)
#define WAIT_SKIP(x) do { WAIT(x); if (Q5.l[0]) goto skip; } while (0)
/* LA3A8: the actors, then F363 and a frame */
#define SPAWN(n, y) do { spawn((n), (y)); FRAME(); } while (0)
/* LA364: pseudo-stage $10 screen s (metatiles of $0B) into NT $2800, then set s. DAFC costs MM5 one frame more
 * here than the model's lag (fitted to the MM5 recomp: each scene drawn so starts a frame later) */
#define SCREEN(s) do { W5(Z_SCREEN, (s)); W5(Z_STAGE2, 0x0B); W5(0x10, 8); M5_DRAW_SCREEN(); M5_YIELD(); set_pal(s); } while (0)
/* the fade out, a frame, rendering off ... rendering on, a frame, the fade in */
#define CUT_OUT() do { M5_FADE_OUT(); M5_YIELD(); m5_render_off(); mm6_words_clear(); } while (0)
#define CUT_IN() do { m5_render_on(); M5_YIELD(); M5_FADE_IN(); } while (0)
/* LA53F: a text screen */
#define TEXT(n) do { M5_FADE_OUT(); m5_oam_clear(0); m5_entity_clear(); M5_YIELD(); m5_render_off();             \
                     text_screen(n); CUT_IN(); } while (0)
/* LA2F7: Proto Man and the army */
#define ARMY() do { CUT_OUT(); SCREEN(2); SPAWN(1, 0); CUT_IN(); } while (0)

/* the last word, a sprite in MM5: with another name, or in Japanese, over the picture in its place */
static int proto_word(void)
{
    const char *const english = "PROTOMAN!?", *const s = mm6_tr(english);
    if (!strcmp(s, english)) return 0;
    mm6_words_say(64 + (64 - 8 * mm6_lang_cells(s, 0)) / 2, 105, s, 16, 0x30, 0);
    return 1;
}
int m5_title_in_intro(void) { return Q5.l[3]; }
/* the machine as MM5's boot leaves it for L807D (the boot screens left out): the title drawn into NT $2000,
 * CAPCOM PRESENTS' banks, a black picture */
void m5_title_start(void)
{
    m5_render_off();
    m5_mirror(1);
    W5(Z_STAGE, 0x10); W5(Z_STAGE2, 0x0F); W5(0x10, 0); W5(Z_SCREEN, 0);
    m5_draw_screen();
    title_patch();
    for (unsigned i = 0; i < 6; ++i) W5(Z_BANK0 + i, b17(T_SET + 0x4C + i));
    for (unsigned i = 0; i < 32; ++i) { W5(PAL_T + i, 0x0F); W5(PAL + i, 0x0F); }
    W5(Z_NTSEL, 2);
    m5_render_on();
}
void m5_title_step(void)
{
    switch (Q5.pc) {
    case 0:
        if (mm6_title_part() == MM6_TITLE_ONLY) { Q5.l[3] = 1; goto skip; }   /* [STYLE] another game's intro was before it */
    intro:                                               /* bank $0C $A000 */
        Q5.l[3] = 1;
        m5_snd_param(0x0B);
        /* 1: "IN THE YEAR 20XX AD..." */
        TEXT(0); WAIT_SKIP(0x3C);
        /* 2: Proto Man in front of the robot army */
        ARMY(); WAIT_SKIP(0xB4);
        /* 3: the white flash, the silhouettes fly out */
        M5_FADE_OUT(); m5_oam_clear(0); W5(E_TYPE, 0); set_pal(4); M5_FADE_IN();
        SPAWN(9, 1);
        do { ring(); FRAME(); if (Q5.l[0]) goto skip; } while (ring_left());
        WAIT_SKIP(0x1E);
        /* 4: the city */
        CUT_OUT(); SCREEN(1); SPAWN(1, 0x0A); CUT_IN();
        m5_snd(0x2B);
        Q5.l[1] = 0xB4;
        do { FRAME(); if (Q5.l[0]) goto skip; city(); } while (--Q5.l[1]);
        /* 5: "A VICIOUS ARMY ..." */
        TEXT(1); WAIT_SKIP(0x78);
        /* 6: the army again, then Proto Man alone */
        ARMY(); WAIT_SKIP(0x3C);
        W5(0x605, 0x0F); W5(0x625, 0x0F); W5(0x607, 0x0F); W5(0x627, 0x0F);
        W5(0x60B, 0x0F); W5(0x62B, 0x0F); W5(0x60F, 0x0F); W5(0x62F, 0x0F);
        W5(Z_PAL_DIRTY, 0xFF);
        WAIT_SKIP(0xB4);
        /* 7: "AND BEHIND THIS DESTRUCTION IS..." */
        TEXT(2); WAIT_SKIP(0x78);
        /* 8: Light Labs, the kidnapping (LA21A) */
        CUT_OUT(); SCREEN(0); spal(0x1F); SPAWN(3, 0x0B);
        W5(0x52A, R5(0x52A) | 0x20);
        W5(0x3AA, 0); W5(0x3DA, 0); W5(0x3F2, 0); W5(0x3C2, 3);
        CUT_IN();
        WAIT_SKIP(0x3C);
        do {
            fall(2); m5_move_right(2);
            if (R5(0x37A) > 0x93) { W5(0x37A, 0x93); W5(0x332, 0x64); }
            if (R5(0x332) >= 0x50) W5(E_Y, 0xC0);
            FRAME(); if (Q5.l[0]) goto skip;
        } while (R5(0x37A) != 0x93);
        W5(0x332, 0x64);
        W5(0x52A, R5(0x52A) & 0xDF);
        W5(E_X, 0x60); W5(E_Y, 0x3F);
        m5_set_sub(2, 0xA4);
        WAIT(0x1E);
        W5(0x302, 0); W5(0x3D9, 0); W5(0x3F1, 4);
        m5_set_sub(1, 0x17);
        W5(0x301, 0x1E);
        do { m5_move_up(1); FRAME(); if (Q5.l[0]) goto skip; } while (R5(0x379) >= 0x50);
        W5(0x301, 1);
        m5_set_sub(1, 0);
        WAIT(0x0F);
        W5(E_X, 0x30); W5(0x331, 0x30); W5(E_Y, 0x8F);
        m5_set_sub(1, 4);
        W5(0x379, 0x93); W5(0x3A9, 0x4C); W5(0x3C1, 1);
        W5(0x529, R5(0x529) | 0x20);
        do {
            m5_move_right(1);
            FRAME(); if (Q5.l[0]) goto skip;
            if (R5(0x331) >= 0x50) W5(E_Y, 0xC0);
        } while (R5(0x331) < 0x64);
        m5_set_sub(1, 1);
        WAIT_SKIP(0x1E);
        /* 9: Mega Man, the scarf (LA1E3) */
        CUT_OUT(); SCREEN(3); SPAWN(3, 0x0E); spal(0x2F);
        W5(0x3C1, 0); W5(0x3F1, 0); W5(0x3A9, 0xC8); W5(0x3D9, 0x78);
        W5(0x469, 0x33); W5(0x481, 3); W5(0x499, 0); W5(0x421, 5);
        CUT_IN();
        do { scarf(); FRAME(); if (Q5.l[0]) goto skip; } while (R5(0x481));
        WAIT_SKIP(0x0C);
        /* 10: the scarf on the title, "PROTOMAN!?" */
        M5_FADE_OUT(); m5_oam_clear(0); m5_entity_clear();
        W5(Z_NTSEL, 0); set_pal(5);
        W5(Z_SKIPMASK, 0xE0);
        M5_FADE_IN();
        WAIT_SKIP(0x3C);
        if (!proto_word()) spawn(1, 0x11);               /* (as many FRAMEs as before: SPAWN's and WAIT's. Every savestate holds their count) */
        FRAME();
        Q5.l[1] = 0xEC;
        do { (void)proto_word(); FRAME(); if (Q5.l[0]) break; } while (--Q5.l[1]);
        W5(E_TYPE, 0); m5_oam_clear(0);
        W5(Z_SKIPMASK, 0xF0);
        M5_FADE_OUT();
        W5(Z_SKIPMASK, 0x10);
        W5(Z_STAGE2, 0x0F);
        goto title;
    skip:                                                /* LA1C6 */
        M5_FADE_OUT(); m5_oam_clear(0); m5_entity_clear();
        W5(Z_STAGE2, 0x0F);
    title:                                               /* L807D after the intro */
        if (mm6_title_part() == MM6_INTRO_ONLY) { mm6_title_over(); return; }
        for (unsigned i = 0; i < 6; ++i) W5(Z_BANK0 + i, b17(T_SET + i));
        for (unsigned i = 0; i < 32; ++i) W5(PAL_T + i, b17(T_SET + 6 + i));
        rock_colors();
        for (unsigned i = 0; i < 16; ++i) W5(0x200 + i, b17(T_OAM + i));
        m5_snd_param(0x49);
        W5(Z_NTSEL, 0);
        Q5.l[9] = 0; mm6_words_clear();
        menu();
        M5_FADE_IN();
        Q5.l[3] = 0;
        /* L80A0 (input and the choice: mm6_save.c) */
        Q5.l[6] = TIMEOUT & 0xFF; Q5.l[7] = TIMEOUT >> 8;
        do {
            M5_YIELD();
            menu();
            if (!Q5.l[6]--) Q5.l[7]--;
        } while (Q5.l[6] | Q5.l[7]);
        if (mm6_title_part() == MM6_TITLE_ONLY) { mm6_title_over(); return; }
        goto intro;
    }
}
unsigned m5_title_yields(void) { return __COUNTER__; }
