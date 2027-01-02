/* [T1] [T3] MM1's and MM3's title screens as the remix's title (mm6_title.c picks a game at power-on).
 * Research: tools/crossover/title/TITLE_MM1.md, TITLE_MM3.md. Neither game has an intro before its title (MM3's
 * copyright screen is a boot screen: left out), so each is one picture drawn with rendering off and a menu; one
 * frame here per MM6 title-loop frame (3E:CEB3), every asset read from that game's ROM.
 *
 * MM1 (fixed $F956 title_score_screen, stage $0A = bank 4): CHR list $8D20, palette $8CD0, a $7F fill, the
 *   attribute rows from $8EC7 (backwards), the logo's 7 runs of incrementing tiles ($8ECF / $8ED6 / $8EDD), TM at
 *   $21D9 with its attribute $23DE; shown at once, silent (here: the ending theme), waiting forever. Left out: the 4 strings at $8EE4 (PRESS
 *   START and the copyright / licence lines). The remix: the NES REMIX strip on rows 14-15 from column 8 in BG
 *   tiles $DA-$F5 on palette 1 (0F 15 20 06: MM6's VI roles), attributes $23DA-$23DD $50; the menu at column 11
 *   (rows 17 / 19 / 21 / 23) in MM1's font ($80 + letter), MM1's game-over arrow (sprite $DA, attribute 1, X $48).
 * MM3 (bank $18 $9009, second phase): music $00, CHR banks $9BF7 (7C 76 38 39 36 25), layout 0 of bank $13 (64
 *   metatiles), palette $9C03 faded in (fade_palette_in: $30 / $20 / $10 / 0 off, 4 frames a step), the cursor
 *   $9C69 (tile $ED, attribute 1, X $28), waiting forever. The remix: the "III" (rows 11-14, columns 13-18)
 *   cleared, the strip on rows 12-13 from column 8 in BG tiles $40-$5B on palette 2 (0F 16 20 06), attributes
 *   $23DA / $23DD top halves palette 2; the menu over GAME START / PASS WORD at column 7 (rows 19 / 21 / 23 / 25) in
 *   MM3's font ($0A + letter).
 * mm6_save.c owns the menu (rows, cursor, choice); these draw it. Cursor sound: MM1 $1F, MM3 $1B (their stage
 * selects'); the choice is silent, as both titles are.
 *
 * State: the savestate record "mm6.title13" (no NES RAM claimed); nametables / CHR are PPU state. */
#include "mm6_words.h"
#include "mm6_lang.h"
#include "mm6_title13.h"
#include "mm6_crossover.h"
#include "mm6_music.h"
#include "mm6_title_logo.h"
#include "mm6_title_rock.h"
#include "cyc_mod.h"
#include "cyc_core.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))

void mm6_save_title_menu(int *rows, int *row);           /* mm6_save.c: 0 rows = no menu yet */
const char *mm6_save_title_label(int i);                 /* its rows' words, "" past the last */

enum { M_FB = 0xFB, M_FC = 0xFC, M_FA = 0xFA, M_F7 = 0xF7, M_F9 = 0xF9, M_F8 = 0xF8, M_F4 = 0xF4, M_FD = 0xFD,
       M_SY = 0x069C, M_SX = 0x069D };
static const uint16_t k_saved[] = {M_FB, M_FC, M_FA, M_F7, M_F9, M_F8, M_F4, M_SY, M_SX};
#define NSAVED (sizeof k_saved / sizeof k_saved[0])
#define NQ 64

/* MM1 (bank 4 unless named) */
enum { A1_CHR = 0x8D20, A1_PAL = 0x8CD0, A1_ATTR = 0x8EC7, A1_RUN_HI = 0x8ECF, A1_RUN_LO = 0x8ED6, A1_RUN_N = 0x8EDD };
/* MM3 (8 KB banks) */
enum { A3_CHR = 0x9BF7, A3_PAL = 0x9C03, A3_CURSOR = 0x9C69 };   /* bank $18 */
enum { A3_LAYOUT = 0xAF00, A3_META = 0xB700 };                    /* bank $13 */

typedef struct {
    uint16_t pc;
    uint8_t run, game, in_intro, rendering, k, sub, rows, row;
    uint8_t nq;
    uint16_t qa[NQ];
    uint8_t qv[NQ];
    uint8_t saved[NSAVED];
    uint8_t pal[32], target[32];
    uint8_t cur[4];                                      /* the cursor sprite */
    uint8_t rock, face[44];                              /* Rockman's title; Rockman 1: his face's sprites */
    uint32_t frames;
} Title13;
static Title13 S;

/* ---- ROM and PPU -------------------------------------------------------------------------------------------- */
static uint8_t m1(unsigned bank, unsigned addr)          /* MM1: 16 KB banks, 7 fixed at $C000 */
{
    return mm6_crossover_mm1()[bank * 0x4000u + (addr & 0x3FFFu)];
}
static uint8_t m3(unsigned bank8, unsigned addr) { return mm6_crossover_mm3()[(bank8 & 0x1F) * 0x2000u + (addr & 0x1FFFu)]; }
static const uint8_t *m3_chr1k(unsigned n) { return mm6_crossover_mm3() + 0x40000u + (n & 0x7F) * 0x400u; }

static void ppu_now(uint16_t a, uint8_t v)               /* both titles use NT $2000 only (CIRAM $000) */
{
    if (a < 0x2000) cyc_mod_chr_poke(a, v);
    else cyc_mod_ciram_upload((size_t)(a & 0x3FF), &v, 1);
}
static void ppu(uint16_t a, uint8_t v)                   /* rendering on: at the frame's end */
{
    if (!S.rendering) { ppu_now(a, v); return; }
    if (S.nq < NQ) { S.qa[S.nq] = a; S.qv[S.nq] = v; S.nq++; }
}
static uint8_t nt_read(uint16_t a)
{
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    return ci && len >= 0x400 ? ci[a & 0x3FF] : 0;
}

/* ---- the pictures ------------------------------------------------------------------------------------------- */
static void logo(unsigned row, unsigned first, uint16_t table)
{
    for (int t = 0; t < MM6_LOGO_TILES; ++t)
        for (int i = 0; i < 16; ++i) ppu_now((uint16_t)(table + (first + (unsigned)t) * 16 + (unsigned)i), k_logo_chr[t][i]);
    for (unsigned r = 0; r < 2; ++r)
        for (unsigned c = 0; c < MM6_LOGO_COLS; ++c)
            ppu_now((uint16_t)(0x2000 + (row + r) * 32 + MM6_LOGO_COL + c), (uint8_t)(first + k_logo_nt[r][c] - MM6_LOGO_FIRST_TILE));
}

static void draw_mm1(void)                               /* title_score_screen's title branch */
{
    const Mm6Rock1 *k = mm6_rock1_page();
    S.rock = k != NULL;
    if (k) {
        for (unsigned i = 0; i < sizeof k->chr; ++i) cyc_mod_chr_poke((uint16_t)i, k->chr[i]);
        for (unsigned i = 0; i < sizeof k->nt; ++i) ppu_now((uint16_t)(0x2000 + i), k->nt[i]);
        for (unsigned i = 0; i < 32; ++i) S.target[i] = S.pal[i] = k->pal[i];
        memcpy(S.face, k->oam, sizeof S.face);
        return;
    }
    unsigned a = 0;                                      /* load_stage_chr: stage $0A's list */
    for (unsigned r = 0, n = m1(4, A1_CHR); r < n; ++r) {
        uint8_t ref = m1(4, A1_CHR + 1 + 2 * r), pages = m1(4, A1_CHR + 2 + 2 * r);
        unsigned src = 0x8000 | (unsigned)(ref & 0xFC) << 6;
        for (unsigned i = 0; i < pages * 256u && a < 0x2000; ++i) cyc_mod_chr_poke((uint16_t)a++, m1(ref & 3, src + i));
    }
    for (unsigned i = 0; i < 32; ++i) S.target[i] = S.pal[i] = m1(4, A1_PAL + i);   /* load_stage_palette_aux */
    for (unsigned i = 0; i < 0x3C0; ++i) ppu_now((uint16_t)(0x2000 + i), 0x7F);
    for (unsigned x = 0; x < 8; ++x)                     /* attribute rows, X = 7..0 */
        for (unsigned c = 0; c < 8; ++c) ppu_now((uint16_t)(0x23C0 + x * 8 + c), m1(4, A1_ATTR + 7 - x));
    uint8_t y = 0;                                       /* the logo: 7 runs of incrementing tiles, X = 6..0 */
    for (int x = 6; x >= 0; --x) {
        uint16_t at = (uint16_t)(m1(4, A1_RUN_HI + (unsigned)x) << 8 | m1(4, A1_RUN_LO + (unsigned)x));
        for (unsigned n = m1(4, A1_RUN_N + (unsigned)x); n; --n) ppu_now(at++, y++);
    }
    ppu_now(0x23DE, 0xA0);
    ppu_now(0x21D9, 0x94); ppu_now(0x21DA, 0x8D);       /* TM */
    /* (the strings at $8EE4 are left out: PRESS START becomes the menu, the legal lines go) */
    logo(14, 0xDA, 0x1000);
    for (uint16_t at = 0x23DA; at <= 0x23DD; ++at) ppu_now(at, 0x50);   /* rows 14-15: palette 1 */
}

static void draw_mm3(void)                               /* bank $18 $9009, the title's phase */
{
    for (unsigned s = 0; s < 6; ++s) {                   /* select_CHR_banks: $E8-$ED, MMC3 mode 0 */
        uint8_t b = m3(0x18, A3_CHR + s);
        unsigned at = s < 2 ? s * 0x800u : 0x1000u + (s - 2) * 0x400u, n = s < 2 ? 0x800u : 0x400u;
        const uint8_t *p = m3_chr1k(s < 2 ? (b & 0xFE) : b);
        for (unsigned i = 0; i < n; ++i) cyc_mod_chr_poke((uint16_t)(at + i), p[i]);
    }
    static const uint8_t off[4] = {0x00, 0x02, 0x08, 0x0A};
    for (unsigned c = 0; c < 64; ++c) {                  /* queue_metatile_update, $28 = 0..63, layout 0 */
        unsigned mt = A3_META + (unsigned)m3(0x13, A3_LAYOUT + c) * 4;
        uint8_t blk[16], attr = 0;
        for (int q = 3; q >= 0; --q) {
            uint8_t sub = m3(0x13, mt + (unsigned)q);
            blk[off[q]] = m3(0x13, 0xBB00 + sub);
            blk[off[q] + 1] = m3(0x13, 0xBC00 + sub);
            blk[off[q] + 4] = m3(0x13, 0xBD00 + sub);
            blk[off[q] + 5] = m3(0x13, 0xBE00 + sub);
            attr = (uint8_t)(attr | (m3(0x13, 0xBF00 + sub) & 3));
            if (q) attr = (uint8_t)(attr << 2);
        }
        uint16_t at = (uint16_t)(0x2000 + (c >> 3) * 0x80 + (c & 7) * 4);
        for (unsigned r = 0; r < (c >= 0x38 ? 2u : 4u); ++r)
            for (unsigned i = 0; i < 4; ++i) ppu_now((uint16_t)(at + r * 32 + i), blk[r * 4 + i]);
        ppu_now((uint16_t)(0x23C0 + c), attr);
    }
    for (unsigned r = 11; r <= 14; ++r)                  /* the III */
        for (unsigned c = 13; c <= 18; ++c) ppu_now((uint16_t)(0x2000 + r * 32 + c), 0x24);
    logo(12, 0x40, 0x0000);
    ppu_now(0x23DA, (uint8_t)((nt_read(0x23DA) & 0xF0) | 0x0A));      /* rows 12-13: palette 2 */
    ppu_now(0x23DD, (uint8_t)((nt_read(0x23DD) & 0xF0) | 0x0A));
    for (unsigned i = 0; i < 32; ++i) S.target[i] = m3(0x18, A3_PAL + i);
    static const uint8_t k_pal[3] = {1, 3, 2};           /* (the fourth palette is free; the words' own stays) */
    uint8_t nt[0x400];
    for (unsigned i = 0; i < sizeof nt; ++i) nt[i] = nt_read((uint16_t)(0x2000 + i));
    const Mm6Rock *k = mm6_rock_on() ? mm6_rock_draw(3, nt, 0x24, ppu_now, k_pal, -1, 0) : NULL;
    S.rock = k != NULL;
    if (k) for (int i = 0; i < 3; ++i) { S.target[5 + i] = k->a[i]; S.target[13 + i] = k->b[i]; S.target[9 + i] = k->c[i]; }
    memset(S.pal, 0x0F, sizeof S.pal);
    for (unsigned i = 0; i < 4; ++i) S.cur[i] = m3(0x18, A3_CURSOR + i);
}

/* the menu (redrawn when its rows change) and the cursor on its row */
static uint8_t font(char ch)
{
    return S.game == 1 ? (ch >= 'A' && ch <= 'Z' ? (uint8_t)(0x80 + ch - 'A' + 1) : S.rock ? 0x80 : 0x7F)
                       : (ch >= 'A' && ch <= 'Z' ? (uint8_t)(0x0A + ch - 'A') : 0x24);
}
static void text(unsigned row, unsigned col, unsigned w, const char *s) { mm6_words_line((int)(row * 32 + col), mm6_tr(s), (int)w, font(' '), font, ppu); }
static void menu(void)
{
    int rows = 0, row = 0;
    mm6_save_title_menu(&rows, &row);
    const unsigned top = S.game == 1 ? S.rock ? 22 : 17 : 19, col = S.game == 1 ? 11 : 7, w = S.game == 1 || mm6_lang_spanish() ? 11 : 10;
    if (rows && S.rows != rows) {
        S.rows = (uint8_t)rows;
        for (unsigned i = 0; i < 4; ++i) text(top + 2 * i, col, w, mm6_save_title_label((int)i));
    }
    S.row = (uint8_t)row;
    if (S.game == 1) { S.cur[0] = (uint8_t)((S.rock ? 0xB0 : 0x88) + 0x10 * row); S.cur[1] = 0xDA; S.cur[2] = 0x01; S.cur[3] = 0x48; }
    else S.cur[0] = (uint8_t)(0x97 + 0x10 * row);
}

static void present(void)
{
    W(0x0200, S.rendering ? S.cur[0] : 0xF8); W(0x0201, S.cur[1]); W(0x0202, S.cur[2]); W(0x0203, S.cur[3]);
    for (int i = 4; i < 256; ++i) W(0x0200 + i, S.game == 1 && S.rock && i < 48 ? S.face[i - 4] : (i & 3) ? 0 : 0xF8);
    for (int i = 0; i < 32; ++i) W(0x0360 + i, S.pal[i]);
    W(0x46, 1);
    W(0x48, 0);
    W(M_F7, 0); W(M_SX, 0); W(M_SY, 0); W(M_F8, 0); W(M_F4, 0); W(M_F9, 0); W(M_FA, 0);
    W(M_FC, S.game == 1 ? 0x90 : 0x88);                  /* MM1: BG $1000 / sprites $0000; MM3 the other way */
    W(M_FB, 0);                                          /* vertical mirroring: NT $2000 = CIRAM $000 */
    W(M_FD, S.rendering ? (S.game == 1 ? 0x1E : 0x18) : 0);   /* MM1 shows the left 8 px, MM3 clips them */
    S.frames++;
}

/* ---- the script: one call = one frame ----------------------------------------------------------------------- */
#define YIELD() do { S.pc = __LINE__; return; case __LINE__:; } while (0)
static void step(void)
{
    switch (S.pc) {
    case 0:
        S.in_intro = 1;
        S.rendering = 0;
        cyc_mod_io_write(0x2001, 0);
        if (S.game == 1) {
            draw_mm1();                                  /* drawn with rendering off, then NMI on: at once */
        } else {
            YIELD();                                     /* (begin's $1A request to MM6 is played after this frame's step and would stop it) */
            mm6_music_mm3_scene(0x00);                   /* the title music (MM3: from power-on) */
            draw_mm3();
            for (S.k = 0x41; S.k; --S.k) YIELD();        /* 64 metatile frames, the palette reload's frame */
        }
        S.rendering = 1;
        menu();
        if (S.game == 3)                                 /* fade_palette_in */
            for (S.sub = 0x30;; S.sub = (uint8_t)(S.sub - 0x10)) {
                for (unsigned y = 0; y < 32; ++y) {
                    uint8_t v = (uint8_t)(S.target[y] - S.sub);
                    S.pal[y] = (v & 0x80) ? 0x0F : v;
                }
                for (S.k = 4; S.k; --S.k) { menu(); YIELD(); }
                if (!S.sub) break;
            }
        S.in_intro = 0;
        for (;;) { menu(); YIELD(); }
    default:
        S.run = 0;
        return;
    }
}
static const uint32_t T13_FINGERPRINT = (uint32_t)__LINE__ << 16 ^ (uint32_t)sizeof(Title13);

/* ---- the host (mm6_title.c) --------------------------------------------------------------------------------- */
static int dbg(void) { static int v = -1; if (v < 0) v = getenv("MM6_TITLE_DEBUG") != NULL; return v; }
int mm6_title13_can_play(int game)
{
    if (game == 1) return mm6_crossover_mm1() != NULL;
    if (game == 3) return mm6_crossover_mm3() != NULL;
    return 0;
}
int mm6_title13_begin(int game)
{
    if (!mm6_title13_can_play(game) || cyc_mod_isolated()) return 0;
    memset(&S, 0, sizeof S);
    for (unsigned i = 0; i < NSAVED; ++i) S.saved[i] = R(k_saved[i]);
    S.game = (uint8_t)game;
    S.run = 1;
    W(0xDC, 0x1A);                                       /* MM6: its silent track (not the title's) */
    if (dbg()) fprintf(stderr, "[title13] MM%d's title starts\n", game);
    return 1;
}
int mm6_title13_in_intro(void) { return S.run && S.in_intro; }
/* MM1's title is silent and its data has no song that is not played elsewhere: the remix gives it MM1's ending theme (user, 2027-01-02). The theme ends,
 * so it comes again. From the second frame: begin's $1A request to MM6 is played after the first one's and would stop it */
enum { MM1_ENDING = 0x0E, MM1_ENDING_FRAMES = 5640 };   /* (5576 and a second of rest) */
void mm6_title13_frame(void)
{
    if (!S.run || cyc_mod_isolated()) return;
    if (S.game == 1 && S.frames % MM1_ENDING_FRAMES == 1) mm6_music_mm1_scene(MM1_ENDING);
    step();
    if (S.run) present();
}
void mm6_title13_frame_end(void)
{
    if (!S.run || cyc_mod_isolated()) return;
    for (unsigned i = 0; i < S.nq; ++i) ppu_now(S.qa[i], S.qv[i]);
    S.nq = 0;
}
void mm6_title13_pause(void)
{
    if (!S.run) return;
    for (unsigned i = 0; i < NSAVED; ++i) W(k_saved[i], S.saved[i]);
}
void mm6_title13_end(void)
{
    if (!S.run) return;
    mm6_title13_frame_end();
    for (unsigned i = 0; i < NSAVED; ++i) W(k_saved[i], S.saved[i]);
    for (int i = 0; i < 256; ++i) W(0x0200 + i, 0xF8);
    W(M_FD, 0);
    W(0x48, 0x50);                                       /* the NMI turns rendering off */
    if (dbg()) fprintf(stderr, "[title13] ends after %u frames\n", S.frames);
    memset(&S, 0, sizeof S);
}
void mm6_title13_sfx(uint8_t id)                         /* the cursor; the choice is silent on both titles */
{
    if (id != 0x32) return;
    if (S.game == 1) mm6_music_mm1_scene(0x1F);
    else mm6_music_mm3_scene(0x1B);
}

/* ---- savestate ---------------------------------------------------------------------------------------------- */
typedef struct { uint32_t fp; Title13 s; } Saved;
static int ss_get(uint8_t *out, int cap)
{
    if (!S.run) return 0;
    if (cap < (int)sizeof(Saved)) return -1;
    Saved v = {T13_FINGERPRINT, S};
    memcpy(out, &v, sizeof v);
    return (int)sizeof v;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    uint32_t fp;
    if (!in || len != (int)sizeof(Saved)) return 0;
    memcpy(&fp, in, sizeof fp);
    return fp == T13_FINGERPRINT;
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (len) { Saved v; memcpy(&v, in, sizeof v); S = v.s; } else memset(&S, 0, sizeof S);
    return 1;
}
NES_MOD_CONSTRUCTOR(register_mm6_title13)
{
    nes_mod_register_savestate_hook("mm6.title13", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.title13", ss_valid);
}
