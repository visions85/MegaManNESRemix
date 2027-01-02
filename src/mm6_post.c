/* [POST] The screen after a boss or a game over (MM6's SAVE / RETRY STAGE screen, 3F:F2B4) in a random game's
 * look. Each time it opens one game is picked (mm6_post_pick, which mm6_music.c's [CONT] asks for the song, so
 * look and music agree): MM6's own screen, or MM1-MM5's password screen (MM1's game-over screen: MM1 has no
 * passwords) drawn from that game's ROM, without the password grid, with SAVE / RETRY STAGE in that game's font
 * and its cursor; or, with MM9's files installed, MM9's save screen (mm6_scene9.c paints it over MM6's picture).
 * Research: tools/crossover/title/TITLE_MM{1,2,3,4,5}.md section 7, TITLE_MM9.md section 6.
 *
 * MM6 keeps running its own screen underneath: its menu (mm6_save.c: row $05B1, 0 SAVE, 1 RETRY STAGE) and its
 * choice stay in charge; this draws the other game's picture over it. The game is picked when the screen opens
 * (3F:F2B4, from mm6_save.c), and from there MM6's colours are kept black so its grid never shows. The look starts
 * when MM6 has drawn its screen (3F:F473), steps one frame at each frame's end (present: OAM, palette, scroll, mask
 * of MM6's shadows), and ends when MM6 goes on past it (3E:CD41 the stage select, 3E:CD49 the stage again),
 * putting MM6's shadows back. MM6's own fades ($48, which its NMI takes off every colour) darken this picture too.
 *
 * The menu has three rows (user, 2026-12-20): CONTINUE (MM6's STAGE SELECT), RETRY STAGE (MM6's CONTINUE) and
 * SAVE AND QUIT. MM6's own menu (bank $3C $801D, after its GAME OVER box after a game over) toggles one bit of
 * $05B1 on UP / DOWN; here the row is this file's: hook mm6.post.menu (3C:8079, where MM6 has just placed its
 * cursor after the menu opened or moved, before it draws it) takes the row from the press, puts MM6's cursor on
 * it and leaves $05B1 at MM6's meaning (0 the stage select, 1 the stage again); START / A on SAVE AND QUIT is seen
 * at that frame's end. The save was written when the screen opened (3F:F2B4), so SAVE AND QUIT goes on as RETRY
 * STAGE to 3E:CD49, where this file sends MM6's main thread into its frame wait (3E:C5F6, 255 frames, returning
 * to 3E:CCEB: the title, past MM6's intro) instead, and shows one game's game over screen (a new random pick, its
 * look with GAME OVER and no menu, its game over tune: mm6_music_game_over) for GO_HOLD frames (START / A ends it
 * after GO_MIN), then fades out (black), ends, and wakes the thread ($25) for the next frame; the title is picked
 * again (mm6_title_return). MM6's own game over screen is its box with GAME OVER, so MM6 is picked only after its
 * own look (another look has drawn over its picture or kept its colours black).
 *
 * QA: MM6_CONT_MUSIC=1..6 or 9 (or MM6_POST_GAME) forces the game; MM6_OVER_GAME=1..6|9 the game over's game;
 * MM6_POST_DEBUG=1 traces.
 * State: the savestate record "mm6.post" (no NES RAM claimed); nametables / CHR are PPU state. */
#include "mm6_words.h"
#include "mm6_title_rock.h"
#include "mm6_lang.h"
#include "mm6_post.h"   /* (the yields below are known by their lines, in the save states too: no new line above POST_FINGERPRINT) */
#include "mm6_stats.h"
#include "mm6_crossover.h"
#include "mm6_crossover5.h"
#include "mm6_scene9.h"
#include "mm6_title_logo.h"
#include "mm6_music.h"
#include "cyc_mod.h"
#include "cyc_core.h"
#include "cyc_ring.h"
#include "mod_function_hooks.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))

enum { M_FB = 0xFB, M_FC = 0xFC, M_FA = 0xFA, M_F7 = 0xF7, M_F9 = 0xF9, M_F8 = 0xF8, M_F4 = 0xF4, M_FD = 0xFD,
       M_SY = 0x069C, M_SX = 0x069D, M_ROW = 0x05B1, M_CUR_Y = 0x04CB, M_NEW = 0x42 };
static const uint16_t k_saved[] = {M_FB, M_FC, M_FA, M_F7, M_F9, M_F8, M_F4, M_SY, M_SX};
#define NSAVED (sizeof k_saved / sizeof k_saved[0])

typedef struct {
    uint16_t pc, k;
    uint8_t run, game, over, rendering, sub, row, out, blink, ctrl, mask, menu;   /* menu: MM6's cursor is up */
    uint8_t quit, fade48;                               /* the game over of SAVE AND QUIT; MM6's $48 when it began */
    uint8_t saved[NSAVED];
    uint8_t pal[32], target[32];
    uint8_t cur[4], cy[3];                              /* the cursor sprite; its Y on each row */
    uint32_t frames;
} Post;
static Post S;
static uint8_t s_pick;                                  /* this screen's game (1-6, 9), picked when the screen opens
                                                           (F2B4) or at its song request if that came first; 0 none */
static uint8_t s_dark;                                  /* F2B4 to F473: MM6's colours black (another game's look) */
static uint8_t s_mup, s_mrow, s_quit;                   /* MM6's menu is up; its row 0-2; SAVE AND QUIT chosen (2: in the window of mm6_retry.c) */
static uint8_t s_ctrl6 = 0x90, s_mask6 = 0x1E;          /* MM6's own screen's PPUCTRL / mask shadows (at F473) */
static int dbg(void) { static int v = -1; if (v < 0) v = getenv("MM6_POST_DEBUG") != NULL; return v; }

/* ---- ROM and PPU -------------------------------------------------------------------------------------------- */
static uint8_t m1(unsigned bank, unsigned addr) { return mm6_crossover_mm1()[bank * 0x4000u + (addr & 0x3FFFu)]; }
static uint8_t m3(unsigned bank8, unsigned addr) { return mm6_crossover_mm3()[(bank8 & 0x1F) * 0x2000u + (addr & 0x1FFFu)]; }
static const uint8_t *m3_chr1k(unsigned n) { return mm6_crossover_mm3() + 0x40000u + (n & 0x7F) * 0x400u; }
static void ppu(uint16_t a, uint8_t v)                  /* rendering off; NT $2000 = CIRAM $000 */
{
    if (a < 0x2000) cyc_mod_chr_poke(a, v);
    else cyc_mod_ciram_upload((size_t)(a & 0x3FF), &v, 1);
}
static void nt(unsigned row, unsigned col, uint8_t t) { ppu((uint16_t)(0x2000 + row * 32 + col), t); }

/* ---- MM1: its game-over screen (F:$FA5C gameover_draw, stage $0A's CHR and palette) -------------------------- */
enum { A1_CHR = 0x8D20, A1_PAL = 0x8CD0 };
static void draw_mm1(void)
{
    unsigned a = 0;
    for (unsigned r = 0, n = m1(4, A1_CHR); r < n; ++r) {           /* load_stage_chr: stage $0A's list */
        uint8_t ref = m1(4, A1_CHR + 1 + 2 * r), pages = m1(4, A1_CHR + 2 + 2 * r);
        unsigned src = 0x8000 | (unsigned)(ref & 0xFC) << 6;
        for (unsigned i = 0; i < pages * 256u && a < 0x2000; ++i) cyc_mod_chr_poke((uint16_t)a++, m1(ref & 3, src + i));
    }
    for (unsigned i = 0; i < 32; ++i) S.target[i] = m1(4, A1_PAL + i);
    S.target[0x0B] = 0x11;                                          /* $03DB: BG palette 2 colour 3 = blue */
    for (unsigned i = 0; i < 0x3C0; ++i) ppu((uint16_t)(0x2000 + i), 0xA0);
    for (unsigned i = 0; i < 0x40; ++i) ppu((uint16_t)(0x23C0 + i), 0xAA);
    S.ctrl = 0x90; S.mask = 0x1E;                                   /* BG $1000, sprites $0000 */
    S.cur[1] = 0xDA; S.cur[2] = 0x01; S.cur[3] = 0x50;              /* the arrow record at $FA58 */
    S.cy[0] = 0x80; S.cy[1] = 0x90; S.cy[2] = 0xA0;
}

/* ---- MM3: its game-over password page (bank $18 $985D): layout 2 of bank $13, the grid and boxes left out ---- */
enum { A3_LAYOUT = 0xAF00, A3_META = 0xB700, A3_BGPAL = 0x9C43, A3_SPPAL = 0x9C23 };
static void draw_mm3(void)
{
    static const uint8_t banks[6] = {0x7C, 0x76, 0x00, 0x01, 0x36, 0x34};   /* $E8-$ED as the screen leaves them */
    for (unsigned s = 0; s < 6; ++s) {
        unsigned at = s < 2 ? s * 0x800u : 0x1000u + (s - 2) * 0x400u, n = s < 2 ? 0x800u : 0x400u;
        const uint8_t *p = m3_chr1k(s < 2 ? (banks[s] & 0xFE) : banks[s]);
        for (unsigned i = 0; i < n; ++i) cyc_mod_chr_poke((uint16_t)(at + i), p[i]);
    }
    if (mm6_rock_on() && mm6_rock_rom(3)) {                          /* the wallpaper says ROCKMAN III, as on the select screen (mm6_sellook3.c) */
        const uint8_t *p = mm6_rock_rom(3) + 0x40000 + banks[0] * 0x400 + 0x620;
        for (unsigned i = 0; i < 64; ++i) cyc_mod_chr_poke((uint16_t)(0x620 + i), p[i]);
    }
    /* the letters $0A-$23: colour 3, black in the box's palette and blue in its edge's, becomes 0, black in both: the
     * third line shares its attribute cells with the edge, which needs its own palette (issue 121: a black bar below it) */
    for (unsigned t = 0x0A; t <= 0x23; ++t)
        for (unsigned y = 0; y < 8; ++y) {
            const uint8_t *q = m3_chr1k(banks[0] & 0xFE) + t * 16 + y;
            const uint8_t both = q[0] & q[8];
            cyc_mod_chr_poke((uint16_t)(t * 16 + y), q[0] & ~both); cyc_mod_chr_poke((uint16_t)(t * 16 + y + 8), q[8] & ~both);
        }
    static const uint8_t off[4] = {0x00, 0x02, 0x08, 0x0A};
    for (unsigned c = 0; c < 64; ++c) {                             /* layout 2: metatile_to_chr_tiles */
        unsigned mt = A3_META + (unsigned)m3(0x13, A3_LAYOUT + 2 * 64 + c) * 4;
        uint8_t blk[16], attr = 0;
        for (int q = 3; q >= 0; --q) {
            uint8_t sub = m3(0x13, mt + (unsigned)q);
            blk[off[q]] = m3(0x13, 0xBB00 + sub); blk[off[q] + 1] = m3(0x13, 0xBC00 + sub);
            blk[off[q] + 4] = m3(0x13, 0xBD00 + sub); blk[off[q] + 5] = m3(0x13, 0xBE00 + sub);
            attr = (uint8_t)(attr | (m3(0x13, 0xBF00 + sub) & 3));
            if (q) attr = (uint8_t)(attr << 2);
        }
        uint16_t at = (uint16_t)(0x2000 + (c >> 3) * 0x80 + (c & 7) * 4);
        for (unsigned r = 0; r < (c >= 0x38 ? 2u : 4u); ++r)
            for (unsigned i = 0; i < 4; ++i) ppu((uint16_t)(at + r * 32 + i), blk[r * 4 + i]);
        ppu((uint16_t)(0x23C0 + c), (c >> 3) < 5 ? 0 : attr);       /* the grid's and boxes' palettes go */
    }
    static const uint8_t wall[4][5] = {{0x25, 0x25, 0x25, 0x25, 0x25}, {0x63, 0x64, 0x65, 0x25, 0x62},
                                       {0x73, 0x74, 0x75, 0x25, 0x72}, {0x52, 0x53, 0x25, 0x25, 0x25}};
    for (unsigned r = 0; r <= 20; ++r)                               /* the wallpaper over the grid and boxes */
        for (unsigned c = 0; c < 32; ++c) nt(r, c, wall[r % 4][c % 5]);
    for (unsigned i = 0; i < 16; ++i) { S.target[i] = m3(0x18, A3_BGPAL + i); S.target[16 + i] = m3(0x18, A3_SPPAL + i); }
    S.ctrl = 0x88; S.mask = 0x18;                                   /* BG $0000, sprites $1000; left 8 px clipped */
    S.cur[1] = 0xED; S.cur[2] = 0x00; S.cur[3] = 0x38;              /* password_cursor_init $93E9 (8 px left, as the lines) */
    S.cy[0] = 0xAF; S.cy[1] = 0xBF; S.cy[2] = 0xCF;
}

/* ---- MM2: its game-over menu box (game_over_screen_init $B101): CHR group 3, layout $8E40 of bank $05 ---------- */
enum { A2_CHR_LOAD = 0xC644, A2_LAYOUT = 0x8E40, A2_META = 0x8000, A2_META_ATTR = 0x8400, A2_PAL = 0xAEF9 };   /* $0F; $05; $0D */
static const uint8_t *mm2(unsigned bank, unsigned addr) { return mm6_crossover_mm2() + bank * 0x4000u + (addr - (bank == 0x0F ? 0xC000u : 0x8000u)); }
static int mm2_chr_group(unsigned group)                            /* chr_ram_bank_load, its tables from its operands */
{
    const uint8_t *code = mm2(0x0F, A2_CHR_LOAD);
    if (code[3] != 0xBD || code[8] != 0xBD || code[0x19] != 0xBD || code[0x1E] != 0xBD || code[0x23] != 0xBD) return 0;
    unsigned t_count = (unsigned)(code[5] << 8 | code[4]), t_start = (unsigned)(code[10] << 8 | code[9]);
    unsigned t_page = (unsigned)(code[0x1B] << 8 | code[0x1A]), t_pages = (unsigned)(code[0x20] << 8 | code[0x1F]);
    unsigned t_bank = (unsigned)(code[0x25] << 8 | code[0x24]);
    unsigned n = mm2(0x0F, t_count + group)[0], e = mm2(0x0F, t_start + group)[0], at = 0;
    for (unsigned k = 0; k < n; ++k, ++e) {
        unsigned bank = mm2(0x0F, t_bank + e)[0], page = mm2(0x0F, t_page + e)[0], pages = mm2(0x0F, t_pages + e)[0];
        if (bank > 0x0E) return 0;
        const uint8_t *src = mm2(bank, page << 8);
        for (unsigned i = 0; i < pages * 256u && at < 0x2000; ++i) cyc_mod_chr_poke((uint16_t)at++, src[i]);
    }
    return 1;
}
static void draw_mm2(void)
{
    (void)mm2_chr_group(3);
    static const uint8_t quad[4][2] = {{0, 0}, {2, 0}, {0, 2}, {2, 2}};   /* metatile_column_render_loop, into NT $2000 */
    for (unsigned i = 0; i < 64; ++i) {
        uint8_t m = mm2(0x05, A2_LAYOUT + i)[0];
        unsigned c = i >> 3, rr = i & 7;
        ppu((uint16_t)(0x23C0 + rr * 8 + c), mm2(0x05, A2_META_ATTR + m)[0]);
        uint8_t blk[4][4];
        const uint8_t *q = mm2(0x05, A2_META + m * 4u);
        for (int k = 0; k < 4; ++k) {
            uint8_t t = (uint8_t)(q[k] << 2);
            blk[quad[k][0]][quad[k][1]] = t; blk[quad[k][0] + 1][quad[k][1]] = (uint8_t)(t + 1);
            blk[quad[k][0]][quad[k][1] + 1] = (uint8_t)(t + 2); blk[quad[k][0] + 1][quad[k][1] + 1] = (uint8_t)(t + 3);
        }
        for (int y = 0; y < (rr == 7 ? 2 : 4); ++y)
            for (int x = 0; x < 4; ++x) nt(rr * 4 + (unsigned)y, c * 4 + (unsigned)x, blk[y][x]);
    }
    for (unsigned i = 0; i < 32; ++i) S.target[i] = mm2(0x0D, A2_PAL + i)[0];
    S.ctrl = 0x90; S.mask = 0x1E;                                   /* BG $1000, sprites $0000 */
    S.cur[1] = 0x22; S.cur[2] = 0x00; S.cur[3] = 0x40;              /* game_over_cursor_oam $B1E9 (8 px left, as the lines), blinking */
    S.cy[0] = 0x60; S.cy[1] = 0x70; S.cy[2] = 0x80;
    S.blink = 1;
}

/* ---- MM4: its password screen (39:L_8F49): visual set $17, pseudo-stage $11 screen 1, palette 39:$9509 -------- */
uint8_t m4_b(unsigned bank8, unsigned addr);                        /* mm6_scene4.c: MM4's PRG, 8 KB banks */
enum { A4_VIS_LO = 0xB800, A4_VIS_HI = 0xB870, A4_PAL = 0x9509 };   /* $28; $39 */
static uint8_t nt_get(unsigned row, unsigned col)
{
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    return ci && len >= 0x400 ? ci[(row * 32 + col) & 0x3FF] : 0;
}
static void draw_meta(uint8_t (*rd)(unsigned, unsigned), unsigned bank, unsigned lay, unsigned grp, unsigned tiles, const uint8_t quad[4])
{                                                                   /* 64 32x32 metatiles: 4 16x16 ids, 4 tile tables + an attribute one */
    for (unsigned c = 0; c < 64; ++c) {
        unsigned g = grp + (unsigned)rd(bank, lay + c) * 4;
        uint8_t blk[16], attr = 0;
        for (int q = 3; q >= 0; --q) {
            uint8_t id = rd(bank, g + (unsigned)q);
            blk[quad[q]] = rd(bank, tiles + id); blk[quad[q] + 1] = rd(bank, tiles + 0x100 + id);
            blk[quad[q] + 4] = rd(bank, tiles + 0x200 + id); blk[quad[q] + 5] = rd(bank, tiles + 0x300 + id);
            attr = (uint8_t)(attr | (rd(bank, tiles + 0x400 + id) & 3));
            if (q) attr = (uint8_t)(attr << 2);
        }
        for (unsigned rr = 0; rr < (c >= 0x38 ? 2u : 4u); ++rr)
            for (unsigned i = 0; i < 4; ++i) nt((c >> 3) * 4 + rr, (c & 7) * 4 + i, blk[rr * 4 + i]);
        ppu((uint16_t)(0x23C0 + c), attr);
    }
}
static void draw_mm4(void)
{
    unsigned p = (unsigned)m4_b(0x28, A4_VIS_LO + 0x17) | (unsigned)m4_b(0x28, A4_VIS_HI + 0x17) << 8, y = 0;
    while (y < 8 && !(m4_b(0x28, p + y) & 0x80)) ++y;              /* stage_init_visuals DA05: its colours (unused here) */
    if (y < 8) ++y;
    for (;;) {                                                      /* then CHR pages: bank, pages, source, destination */
        uint8_t bank = m4_b(0x28, p + y);
        if (bank & 0x80) break;
        unsigned pages = m4_b(0x28, p + y + 1), src = (unsigned)m4_b(0x28, p + y + 2) << 8, dst = (unsigned)m4_b(0x28, p + y + 3) << 8;
        if (!pages) pages = 256;
        for (unsigned i = 0; i < pages * 256u && dst + i < 0x2000; ++i) {
            unsigned a = (src + i) & 0xFFFF;
            cyc_mod_chr_poke((uint16_t)(dst + i), m4_b(bank + ((a - 0x8000) >> 13), a));
        }
        y += 4;
    }
    static const uint8_t quad[4] = {0x00, 0x02, 0x08, 0x0A};
    const unsigned bank = 0x11 | 0x20;                              /* nametable_write_setup: stage $11, screen 1 */
    draw_meta(m4_b, bank, 0xA900 + (unsigned)m4_b(bank, 0xB500 + 1) * 64, 0xA500, 0xA000, quad);
    for (unsigned r = 0; r < 20; ++r)                               /* the grid and the END button: the backdrop */
        for (unsigned c = 4; c < 32; ++c) nt(r, c, nt_get(r, c & 3));
    for (unsigned i = 0; i < 5 * 8; ++i) ppu((uint16_t)(0x23C0 + i), 0);
    for (unsigned i = 0; i < 32; ++i) S.target[i] = m4_b(0x39, A4_PAL + i);
    S.ctrl = 0x88; S.mask = 0x1E;                                   /* BG $0000, sprites $1000 */
    S.cur[1] = 0x02; S.cur[2] = 0x00; S.cur[3] = 0x48;              /* 39:L_8E8F's cursor */
    S.cy[0] = 0xA7; S.cy[1] = 0xB7; S.cy[2] = 0xC7;
}

/* ---- MM5: its password screen (17:L866A): screen 1 of $26 = $10 / $27 = $0F, the record at 17:$8BE6 --------- */
uint8_t m5_b(unsigned bank8, unsigned addr);                        /* mm6_scene5.c */
uint8_t m5_rd(unsigned addr);
const uint8_t *m5_chr(unsigned bank1k);
enum { A5_REC = 0x8BE6 };                                           /* bank $17: CHR banks $E8-$ED, then 32 colours */
static uint8_t m5_lay(unsigned bank, unsigned a) { return m5_b(bank, a); }
static void draw_mm5(void)
{
    for (unsigned s = 0; s < 6; ++s) {                              /* MMC3: 2 KB, 2 KB, 4 x 1 KB */
        uint8_t b = m5_b(0x17, A5_REC + s);
        unsigned at = s < 2 ? s * 0x800u : 0x1000u + (s - 2) * 0x400u, n = s < 2 ? 0x800u : 0x400u;
        const uint8_t *src = m5_chr(s < 2 ? (b & 0xFE) : b);
        for (unsigned i = 0; i < n; ++i) cyc_mod_chr_poke((uint16_t)(at + i), src[i]);
    }
    uint8_t quad[4];
    for (unsigned q = 0; q < 4; ++q) quad[q] = m5_rd(0xD78B + q);
    const unsigned lay = 0xB600 + (unsigned)m5_b(0x10, 0xA900 + 1) * 64;   /* D7A3 layout_ptr: screen 1 */
    draw_meta(m5_lay, 0x0F, lay, 0xB200, 0xAD00, quad);            /* D758 / D6C0: bank $27 = $0F */
    for (unsigned r = 2; r < 20; ++r)                               /* the grid, the ball box, the END box: the backdrop */
        for (unsigned c = 0; c < 32; ++c) nt(r, c, 0x10);
    nt(20, 11, 0x03); nt(20, 25, 0x03);                             /* the joints on the text box's top edge */
    ppu(0x23CE, 0);
    for (unsigned i = 0; i < 32; ++i) S.target[i] = m5_b(0x17, A5_REC + 6 + i);
    S.ctrl = 0x88; S.mask = 0x1E;
    S.cur[1] = 0x8F; S.cur[2] = 0x01; S.cur[3] = 0x48;              /* 17:L8562's cursor */
    S.cy[0] = 0xA7; S.cy[1] = 0xB7; S.cy[2] = 0xC7;
}

/* ---- MM6: its own screen, still there after its own look; the box reads GAME OVER, as after a game over ------- */
static uint8_t font6(char c) { return (uint8_t)(0x0B + c - 'A'); }
static unsigned over_col(unsigned col);
static void draw_mm6(void)
{
    for (unsigned r = 22; r <= 26; ++r)
        for (unsigned c = 6; c <= 28; ++c) nt(r, c, 0x00);
    static const char over[] = "GAME OVER";
    const char *const ja = mm6_tr(over);
    if (mm6_told(over)) mm6_words_line((int)(24 * 32 + over_col(12)), ja, mm6_lang_cells(ja, 0), 0, font6, ppu);
    else for (unsigned i = 0; over[i]; ++i) if (over[i] != ' ') nt(24, 12 + i, font6(over[i]));
    for (unsigned i = 0; i < 32; ++i) S.target[i] = R(0x0360 + i);
    S.ctrl = s_ctrl6; S.mask = s_mask6 ? s_mask6 : 0x1E;
}

/* the menu's lines in the game's font */
static uint8_t font(char c)
{
    return S.game == 1 ? (uint8_t)(0x81 + c - 'A') : S.game == 3 ? (uint8_t)(0x0A + c - 'A') : S.game == 4 ? (uint8_t)(0x80 + c - 'A') : (uint8_t)c;   /* MM2, MM5: ASCII */
}
static void text(unsigned row, unsigned col, const char *s)
{
    const char *const ja = mm6_tr(s);
    if (mm6_told(s)) { mm6_words_line((int)(row * 32 + col), ja, mm6_lang_cells(ja, 0), nt_get(row, col), font, ppu); return; }
    for (; *s; ++s, ++col) if (*s != ' ') nt(row, col, font(*s));
}
/* ... GAME OVER in the middle of where its 9 letters stand, when it is longer */
static unsigned over_col(unsigned col) { return mm6_lang_spanish() ? col - (unsigned)(mm6_lang_cells(mm6_tr("GAME OVER"), 0) - 9) / 2 : col; }
/* MM5's box has three rows inside (22-24), for one line; three lines need five: its top goes a row up, its bottom a row
 * down, and row 24's sides fill in (issue 109: the first and last line stood on the pipes) */
static void mm5_box(void)
{
    static const uint8_t k_move[6][2] = {{19, 20}, {20, 21}, {21, 24}, {27, 26}, {26, 25}, {25, 24}};   /* to, from */
    for (unsigned i = 0; i < 6; ++i)
        for (unsigned c = 0; c < 32; ++c) nt(k_move[i][0], c, nt_get(k_move[i][1], c));
}
static void lines(void)
{
    switch (S.game) {
    case 1:
        if (S.over) text(9, over_col(12), "GAME OVER");
        text(16, 12, "CONTINUE"); text(18, 12, "RETRY STAGE"); text(20, 12, "SAVE AND QUIT"); break;
    case 2: text(12, 10, "CONTINUE"); text(14, 10, "RETRY STAGE"); text(16, 10, mm6_lang_spanish() ? "MM2: SAVE AND QUIT" : "SAVE AND QUIT"); break;   /* (14 cells in its box) */
    case 3:                                                         /* a row up, a column left: three in its box */
        text(22, 9, "CONTINUE"); text(24, 9, "RETRY STAGE"); text(26, 9, "SAVE AND QUIT"); break;
    case 5: mm5_box();                                              /* fall through */
    case 4: text(21, 11, "CONTINUE"); text(23, 11, "RETRY STAGE"); text(25, 11, "SAVE AND QUIT"); break;   /* (one row up) */
    default: break;
    }
}
/* SAVE AND QUIT's game over: GAME OVER where each game shows it (MM1 F:$FA5C $212C; MM2 $21CC; MM3 $270A, its
 * text box; MM4 / MM5 $22EC) */
static void over_line(void)
{
    switch (S.game) {
    case 1: text(9, over_col(12), "GAME OVER"); break;
    case 2: text(14, over_col(12), "GAME OVER"); break;
    case 3: text(24, over_col(10), "GAME OVER"); break;
    case 4: case 5: text(23, over_col(12), "GAME OVER"); break;
    default: break;
    }
}

static void present(void)
{
    const int show = S.rendering && S.menu && !(S.blink && (S.frames & 8));
    W(0x0200, show ? S.cy[S.row < 3 ? S.row : 0] : 0xF8); W(0x0201, S.cur[1]); W(0x0202, S.cur[2]); W(0x0203, S.cur[3]);
    for (int i = 4; i < 256; ++i) W(0x0200 + i, (i & 3) ? 0 : 0xF8);
    for (int i = 0; i < 32; ++i) W(0x0360 + i, S.pal[i]);
    W(0x46, 1);                                                     /* ($48, MM6's fade, stays MM6's: its fade-out darkens this) */
    if (S.quit) W(0x48, 0);                                         /* (the game over fades itself) */
    W(0x47, 0);                                                     /* MM6's own nametable uploads (its menu lines) are dropped */
    W(M_F7, 0); W(M_SX, 0); W(M_SY, 0); W(M_F8, 0); W(M_F4, 0); W(M_F9, 0); W(M_FA, 0);
    W(M_FC, S.ctrl);
    W(M_FB, 0);                                                     /* vertical mirroring: NT $2000 = CIRAM $000 */
    W(M_FD, S.rendering ? S.mask : 0);
    S.frames++;
}
static void fade(int sub)                                           /* the NES fade: every colour $10 per step darker */
{
    for (unsigned y = 0; y < 32; ++y) {
        int v = S.target[y] - sub;
        S.pal[y] = v < 0 ? 0x0F : (uint8_t)v;
    }
}

/* ---- the script: one call = one frame ----------------------------------------------------------------------- */
enum { GO_HOLD = 300, GO_MIN = 60 };                     /* the game over: frames shown at most, before START / A ends it */
#define YIELD() do { S.pc = __LINE__; return; case __LINE__:; } while (0)
static void step(void)
{
    switch (S.pc) {
    case 0:
        S.rendering = 0;
        cyc_mod_io_write(0x2001, 0);
        memset(S.pal, 0x0F, sizeof S.pal);
        switch (S.game) { case 1: draw_mm1(); break; case 2: draw_mm2(); break; case 3: draw_mm3(); break;
                          case 4: draw_mm4(); break; case 6: draw_mm6(); break; default: draw_mm5(); break; }
        if (S.quit) over_line(); else lines();
        S.rendering = 1;
        if (S.game == 1) memcpy(S.pal, S.target, sizeof S.pal);    /* MM1: at once */
        else
            for (S.sub = 0x40; S.sub; ) {                           /* fade_palette_in: 4 frames a step */
                S.sub = (uint8_t)(S.sub - 0x10);
                fade(S.sub);
                for (S.k = 4; S.k; --S.k) YIELD();
            }
        if (!S.quit) for (;;) YIELD();
        for (S.k = 0; S.k < GO_HOLD && !(S.k >= GO_MIN && (R(M_NEW) & 0x90)); ++S.k) YIELD();
        for (S.sub = 0; S.sub < 0x40; ) {                           /* out: 4 frames a step */
            S.sub = (uint8_t)(S.sub + 0x10);
            fade(S.sub);
            for (S.k = 4; S.k; --S.k) YIELD();
        }
        S.out = 2;                                                  /* MM6's thread wakes: the title */
        for (;;) YIELD();
    default:
        return;
    }
}
static const uint32_t POST_FINGERPRINT = (uint32_t)__LINE__ << 16 ^ (uint32_t)sizeof(Post);

/* ---- the host ----------------------------------------------------------------------------------------------- *
 * [STYLE] OPTIONS, PRESENTATION can name the game (mm6_style.c; user, 2027-01-02): the save screen after a boss, the game over screen when the
 * lives are gone and for SAVE AND QUIT. MM6's own game over then also comes where its picture is not underneath (after another game's save
 * screen, from the pause menu): MM6's thread loads it (3F:F2AB, as 3F:F2B4 does) before it waits, in the dark (S.out LOADING). */
#include "mm6_style.h"
static int playable(int g)
{
    if (g == 1) return mm6_crossover_mm1() != NULL;
    if (g == 2) return mm6_crossover_mm2() != NULL;
    if (g == 3) return mm6_crossover_mm3() != NULL;
    if (g == 4) return mm6_crossover_mm4() != NULL;
    if (g == 5) return mm6_crossover_mm5() != NULL;
    if (g == 9) return mm6_scene9_wanted();
    return g == 6;
}
int mm6_post_pick(void)
{
    if (s_pick) return s_pick;
    const char *e = getenv("MM6_POST_GAME");
    if (!e || !*e) e = getenv("MM6_CONT_MUSIC");
    int g;
    const int told = mm6_style_game(R(0xF0) == 3 ? MM6_PART_OVER : MM6_PART_SAVE);
    if (e && ((*e >= '1' && *e <= '6') || *e == '9')) g = *e - '0';
    else if (told && playable(told)) g = told;
    else {
        uint32_t h = (uint32_t)cyc_ring_frame * 0x9E3779B1u;
        h ^= h >> 15; h *= 0x85EBCA6Bu; h ^= h >> 13;
        g = (int)(h % (playable(9) ? 7u : 6u)) + 1;                 /* MM1-MM6, MM9 when its files are installed */
        if (g == 7) g = 9;
    }
    s_pick = (uint8_t)g;
    if (dbg()) fprintf(stderr, "[post] frame %u: game %d picked\n", (unsigned)cyc_ring_frame, g);
    return g;
}
void mm6_post_arm(void)
{
    if (S.run || cyc_mod_isolated()) return;
    s_mup = s_mrow = s_quit = 0;
    const int g = mm6_post_pick();
    s_dark = playable(g) && g != 6;
}
void mm6_post_begin(void)
{
    s_dark = 0;
    if (S.run || cyc_mod_isolated()) return;
    s_ctrl6 = R(M_FC); s_mask6 = R(M_FD);
    const int g = mm6_post_pick();
    if (!playable(g) || g == 6) return;
    memset(&S, 0, sizeof S);
    for (unsigned i = 0; i < NSAVED; ++i) S.saved[i] = R(k_saved[i]);
    S.game = (uint8_t)g;
    S.over = R(0xF0) == 3;
    if (g == 9 && !mm6_scene9_post_begin(S.over)) return;
    S.run = 1;
    if (dbg()) fprintf(stderr, "[post] frame %u: MM%d's screen (%s)\n", (unsigned)cyc_ring_frame, g, S.over ? "game over" : "after a boss");
}
static void end(void)
{
    if (!S.run) return;
    mm6_words_clear();
    if (S.game == 9) {                                              /* MM6's own screen was underneath all along */
        mm6_scene9_post_end();
        if (dbg()) fprintf(stderr, "[post] frame %u: ends after %u frames\n", (unsigned)cyc_ring_frame, S.frames);
        memset(&S, 0, sizeof S);
        return;
    }
    for (unsigned i = 0; i < NSAVED; ++i) W(k_saved[i], S.saved[i]);
    for (int i = 0; i < 256; ++i) W(0x0200 + i, 0xF8);
    W(M_FD, 0);                                                     /* (MM6 has faded out: rendering stays off) */
    if (dbg()) fprintf(stderr, "[post] frame %u: ends after %u frames\n", (unsigned)cyc_ring_frame, S.frames);
    memset(&S, 0, sizeof S);
}
static int playable(int g);
/* SAVE AND QUIT: one game's game over (a pick of its own; MM6's only while its screen is underneath) */
static int over_pick(int was)
{
    const char *e = getenv("MM6_OVER_GAME");
    if (e && ((*e >= '1' && *e <= '6') || *e == '9') && playable(*e - '0')) return *e - '0';
    const int told = mm6_style_game(MM6_PART_OVER);
    if (told && playable(told)) return told;
    static const int k_games[] = {1, 2, 3, 4, 5, 6, 9};
    int ok[8], n = 0;
    for (unsigned i = 0; i < sizeof k_games / sizeof k_games[0]; ++i) {
        const int g = k_games[i];
        if (playable(g) && (g != 6 || was == 6)) ok[n++] = g;
    }
    uint32_t h = ((uint32_t)cyc_ring_frame ^ 0x5bd1e995u) * 0x9E3779B1u;
    h ^= h >> 15; h *= 0x85EBCA6Bu; h ^= h >> 13;
    return n ? ok[h % (unsigned)n] : 6;
}
enum { LOADING = 9 };                                       /* S.out: MM6 draws its screen, its colours are gathered in S.target */
/* 3E:CD49 after SAVE AND QUIT: MM6's main thread waits in 3E:C5F6 (A = 255 frames) and returns from it to 3E:CCEB */
static int quit_begin(void)
{
    const int was = s_pick;
    end();
    s_pick = s_dark = s_mup = s_mrow = s_quit = 0;
    const uint8_t f48 = R(0x48);
    int g = over_pick(was);
    memset(&S, 0, sizeof S);
    for (unsigned i = 0; i < NSAVED; ++i) S.saved[i] = R(k_saved[i]);
    S.quit = 1; S.over = 1; S.fade48 = f48;
    if (g == 9 && !mm6_scene9_post_begin(1)) g = 5;
    S.game = (uint8_t)g; S.run = 1;
    CycModRegs r;
    cyc_mod_regs(&r);
    static const uint8_t push[6] = {0xCC, 0xEA, 0xC5, 0xF5, 0xF2, 0xAA};   /* CCEA (the wait's RTS -> CCEB), then C5F5 (-> C5F6); first F2AA (-> F2AB) */
    const int n = g == 6 && was != 6 ? 6 : 4;
    for (int i = 0; i < n; ++i) W(0x0100 | (uint8_t)(r.s - i), push[i]);
    r.s = (uint8_t)(r.s - n);
    if (n == 6) { S.out = LOADING; memset(S.target, 0x0F, sizeof S.target); for (int i = 0; i < 32; ++i) W(0x0360 + i, 0x0F); W(0x46, 1); }
    r.a = 0xFF;
    cyc_mod_set_regs(&r);
    mm6_music_game_over(g);
    W(0x03A0, 0);                                                  /* nobody is in play: from the SELECT window he and his meter stayed in the picture, in this screen's tiles (issue 140) */
    if (dbg()) fprintf(stderr, "[post] frame %u: SAVE AND QUIT: MM%d's game over\n", (unsigned)cyc_ring_frame, g);
    return 1;                                                       /* "RTS": to C5F6 */
}
/* a stage was left to quit: the next time MM6 comes to its stage select (a Megalopolis run's card may be first) */
void mm6_post_quit(void) { s_quit = 2; }
static int on_return(uint16_t addr)
{
    if ((addr == 0xCD49 ? s_quit : s_quit == 2) && !cyc_mod_isolated()) return quit_begin();
    if (!cyc_mod_isolated()) mm6_stats_post();
    end(); s_pick = 0; s_dark = 0; s_mup = s_mrow = s_quit = 0;
    return 0;
}
/* 3C:8079: MM6's menu has opened ($05B1 0) or moved (UP / DOWN, $05B1 toggled): this file's row instead */
static int on_menu(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    static const uint8_t k_y[3] = {0xB2, 0xC2, 0xD2};               /* rows 22, 24, 26 (mm6_save.c's lines) */
    const uint8_t p = R(M_NEW);
    if (!s_mup) { s_mup = 1; s_mrow = 0; }
    else if (p & 0x08) s_mrow = (uint8_t)((s_mrow + 2) % 3);
    else if (p & 0x04) s_mrow = (uint8_t)((s_mrow + 1) % 3);
    W(M_ROW, s_mrow ? 1 : 0);
    W(M_CUR_Y, k_y[s_mrow]);
    return 0;
}
void mm6_title_return(void);   /* mm6_title.c */
/* the game over is over (black): MM6's thread goes on to the title (3E:CCEB) next frame */
static void quit_end(void)
{
    mm6_words_clear();
    if (S.game == 9) mm6_scene9_post_end();
    else {
        for (unsigned i = 0; i < NSAVED; ++i) W(k_saved[i], S.saved[i]);
        for (int i = 0; i < 256; ++i) W(0x0200 + i, 0xF8);
        W(M_FD, 0);
    }
    W(0x48, S.fade48);
    if (dbg()) fprintf(stderr, "[post] frame %u: the game over ends after %u frames: the title\n", (unsigned)cyc_ring_frame, S.frames);
    memset(&S, 0, sizeof S);
    mm6_title_return();
    W(0x25, 1);                                                     /* the wait ends next frame */
}
int mm6_post_running(void) { return S.run; }
int mm6_post_open(void) { return S.run || s_pick || s_dark || s_mup; }
void mm6_save_cover_grid(void);                 /* mm6_save.c */
/* MM6's thread has drawn its screen and waits in C5F6 (its A, X and Y are on the stack, then CCEA): the game over can begin */
static int loaded(void)
{
    const uint8_t s = R(0x29);
    for (int i = 0; i < 32; ++i) { const uint8_t v = R(0x0360 + i); if (v != 0x0F) S.target[i] = v; W(0x0360 + i, 0x0F); }
    W(0x46, 1);
    if (R(0x21) != 1 || R(0x0100 | (uint8_t)(s + 4)) != 0xEA || R(0x0100 | (uint8_t)(s + 5)) != 0xCC) return 0;
    for (int i = 0; i < 32; ++i) W(0x0360 + i, S.target[i]);        /* (draw_mm6 takes them from there) */
    if (R(M_FC)) s_ctrl6 = R(M_FC);
    if (R(M_FD)) s_mask6 = R(M_FD);
    mm6_save_cover_grid();
    S.out = 0;
    if (dbg()) fprintf(stderr, "[post] frame %u: MM6's screen is loaded\n", (unsigned)cyc_ring_frame);
    return 1;
}
void mm6_post_frame_end(void)
{
    if (s_mup && !s_quit && !S.quit && !cyc_mod_isolated() && (R(M_NEW) & 0x90)) {   /* START / A: MM6 takes the choice */
        s_quit = s_mrow == 2 ? 1 : 0;
        if (dbg()) fprintf(stderr, "[post] frame %u: row %d chosen\n", (unsigned)cyc_ring_frame, s_mrow);
        if (!s_quit) s_mup = 0;
    }
    if (s_dark && !S.run && !cyc_mod_isolated()) {                  /* MM6 draws and fades in its own screen: black */
        for (int i = 0; i < 32; ++i) W(0x0360 + i, 0x0F);
        W(0x46, 1);
    }
    /* MM6's own screen: loaded and still black (F2AB, before its fade): its grid goes now, not after the fade (F9 report 074838) */
    if (s_pick == 6 && !S.run && !s_mup && !cyc_mod_isolated() && R(M_FD) && R(0x48) >= 0x50) mm6_save_cover_grid();
    if (!S.run || cyc_mod_isolated()) return;
    if (S.quit) {                                                   /* SAVE AND QUIT's game over: MM6's thread waits */
        if (S.out == LOADING && !loaded()) return;
        if (S.game == 9) {
            S.frames++;
            if (S.out < 2) {
                if (S.k >= GO_MIN && S.k < GO_HOLD && (R(M_NEW) & 0x90)) S.k = GO_HOLD;
                if (++S.k >= GO_HOLD + 16) S.out = 2;
            }
            const int out = S.k > GO_HOLD ? (S.k - GO_HOLD) * 4 : 0;
            W(0x48, 0);
            mm6_scene9_post_frame(-2, out > 0x40 ? 0x40 : out);
        } else {
            step();
            present();
        }
        if (S.out == 2) quit_end(); else W(0x25, 2);                 /* the wait: held, or over next frame */
        return;
    }
    S.menu = s_mup;
    S.row = s_mup ? s_mrow : 0;
    if (S.game == 9) { S.frames++; S.pc = 1; mm6_scene9_post_frame(S.menu ? S.row : -1, R(0x48)); return; }
    step();
    present();
}

/* ---- savestate ---------------------------------------------------------------------------------------------- */
typedef struct { uint32_t fp; Post s; uint8_t pick, dark, mup, mrow, quit, ctrl6, mask6; } Saved;
static int ss_get(uint8_t *out, int cap)
{
    if (!S.run && !s_pick && !s_dark && !s_mup && !s_quit) return 0;
    if (cap < (int)sizeof(Saved)) return -1;
    Saved v = {POST_FINGERPRINT, S, s_pick, s_dark, s_mup, s_mrow, s_quit, s_ctrl6, s_mask6};
    memcpy(out, &v, sizeof v);
    return (int)sizeof v;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    uint32_t fp;
    if (!in || len != (int)sizeof(Saved)) return 0;
    memcpy(&fp, in, sizeof fp);
    return fp == POST_FINGERPRINT;
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (len) { Saved v; memcpy(&v, in, sizeof v); S = v.s; s_pick = v.pick; s_dark = v.dark; s_mup = v.mup; s_mrow = v.mrow; s_quit = v.quit; s_ctrl6 = v.ctrl6; s_mask6 = v.mask6; }
    else { memset(&S, 0, sizeof S); s_pick = s_dark = s_mup = s_mrow = s_quit = 0; }
    return 1;
}
NES_MOD_CONSTRUCTOR(register_mm6_post)
{
    nes_mod_register_savestate_hook("mm6.post", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.post", ss_valid);
}
static const char *const k_hooks[] = {"mm6.post.select", "mm6.post.again", "mm6.post.menu"};
void mm6_post_enable(int on)
{
    for (unsigned i = 0; i < sizeof k_hooks / sizeof k_hooks[0]; ++i) nes_mod_set_function_hook_enabled(k_hooks[i], on);
    if (!on) { memset(&S, 0, sizeof S); s_pick = s_dark = s_mup = s_mrow = s_quit = 0; }
}
void mm6_post_register(void)
{
    if (!nes_mod_register_function_entry_plugin("mm6.post.select", 0xCD41, on_return) ||
        !nes_mod_register_function_entry_plugin("mm6.post.again", 0xCD49, on_return) ||
        !nes_mod_register_function_entry_plugin("mm6.post.menu", 0x8079, on_menu))
        fprintf(stderr, "[post] return hooks not registered\n");
}
