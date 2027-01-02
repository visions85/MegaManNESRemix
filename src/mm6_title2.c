/* [T2] MM2's intro and title screen as the remix's title (mm6_title.c picks a game at power-on; this is MM2's).
 * Research: tools/crossover/title/TITLE_MM2.md. One MM2 frame (its work up to wait_for_vblank_0D, then its NMI
 * work) per MM6 title-loop frame (3E:CEB3), on the pattern of mm6_ending2.c; every asset read from the MM2 ROM.
 *
 * MM2 (bank $0D title_screen_init $9EE7): the copyright screen (a boot screen: left out), then
 *   the story: CHR group 2, two screens of bank $07 metatile layout ($8A00 -> NT $2000, $8A40 -> NT $2800, MMC1
 *     horizontal mirroring), the city fading in (title_rooftop_pal_frames, 3 palettes 8 frames apart), music $0E,
 *     5 pages of 2 lines (prologue_text_column_load from $AD46, rows 24 / 26) faded in and out on palette_ram+5;
 *   the pan up the building (NT $2800 base, scroll_y $F0 down 0.5 px a frame, title_building_column writing the
 *     title's rows / attributes into NT $2000 above), then NT $2000 $F0 -> $C0, the roof (black BG palette, Mega
 *     Man, scroll -2 a frame to 0), the logo CHR (bank $09 $B000 -> PPU $1000, 80 rows of 32 bytes, one a frame),
 *     32 frames, then the BG palette: the title at once; the window / ledge sprites fall with the pan;
 *   START (new press) anywhere in the story: title_skip_to_rooftop (rendering off, the title drawn whole);
 *   the title (title_menu_init): music $0D, 2816 frames idle (a cursor move restarts it), then music off, Mega Man
 *     teleports out and flies off, 62 frames, and MM2 starts again from the copyright: here, from the story.
 * The remix's changes: the "II" (rows 13-16, columns 13-18) is cleared and the NES REMIX strip (mm6_title_logo.h)
 * drawn on rows 13-14 from column 8 into BG tiles $80-$9B on palette 0 (0F 15 20 06: MM6's VI roles), attributes
 * $23DA-$23DD 0; NORMAL / DIFFICULT are never written (title_tile) and the remix's menu takes their place (mm6_save.c owns it): NEW GAME / JUKEBOX /
 * OPTIONS on rows 18 / 20 / 22, with a save CONTINUE on row 16 before them, in MM2's font ($C0 + letter), with MM2's
 * blinking cursor (tile $A2, attribute 1, X $30) on mm6_save.c's row. Its menu sounds are MM2's ($2F, $3A).
 *
 * State: the savestate record "mm6.title2" (no NES RAM claimed); nametables / CHR are PPU state. */
#include "mm6_words.h"
#include "mm6_lang.h"
#include "mm6_title2.h"
#include "mm6_crossover.h"
#include "mm6_music.h"
#include "mm6_title_logo.h"
#include "mm6_title_rock.h"
#include "cyc_mod.h"
#include "cyc_ring.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))

void mm6_save_title_menu(int *rows, int *row);           /* mm6_save.c: 0 rows = no menu yet */
const char *mm6_save_title_label(int i);                 /* its rows' words, "" past the last */

/* ---- MM2 labels (bank $0D unless named) ------------------------------------------------------------------- */
enum {
    A_ROOF_FRAMES = 0xAA4F,             /* title_rooftop_pal_frames, 3 x 32 */
    A_ROOF_PAL    = 0xAA8F,             /* title_rooftop_palette, 32 */
    A_BLACK_PAL   = 0xAAAF,             /* title_black_palette, 16 */
    A_GROUND_PAL  = 0xAABF,             /* ending_ground_palette, 16 */
    A_BIRD        = 0xAAE3,             /* title_bird_y_offset / _tile_id / _attr / _x_offset, 4 a sprite */
    A_MM_LO       = 0xAB23, A_MM_HI = 0xAB30,   /* title_megaman_def_ptr_lo / _hi */
    A_STORY       = 0xAD46,             /* prologue_text_column_load's base */
    A_BRIGHT      = 0xAE54,             /* title_fade_brightness, 32 */
    A_TELEPORT    = 0xAE7B,             /* title_teleport_anim_table */
    A_TITLE_NT    = 0xB2F1,             /* wily_castle_attr_data: 64 attribute bytes, then 30 rows bottom-up */
};
enum { A_LOGO_CHR = 0xB000 };           /* bank $09: BG tiles $00-$9F of the title */
enum { A_STORY_NT = 0x8A00, A_SKY_NT = 0x8A40, A_METATILES = 0x8000, A_META_ATTR = 0x8400 };   /* bank $07 */
enum { A_CHR_LOAD = 0xC644 };           /* 0F: chr_ram_bank_load */

/* the remix's title */
enum { LOGO_TILE = 0x80, LOGO_ROW = 13, FONT_A = 0xC1, MENU_COL = 8, CUR_TILE = 0xA2, CUR_ATTR = 0x01, CUR_X = 0x30 };
/* frames MM2 spends with rendering off drawing the story screens / the skipped-to title (measured on MM2) */
#ifndef STORY_BLACK
#define STORY_BLACK 16
#endif
#ifndef SKIP_BLACK
#define SKIP_BLACK 4
#endif

/* MM6 RAM the title drives (restored when it pauses or ends) */
enum { M_FB = 0xFB, M_FC = 0xFC, M_FA = 0xFA, M_F7 = 0xF7, M_F9 = 0xF9, M_F8 = 0xF8, M_F4 = 0xF4, M_FD = 0xFD,
       M_SY = 0x069C, M_SX = 0x069D };
static const uint16_t k_saved[] = {M_FB, M_FC, M_FA, M_F7, M_F9, M_F8, M_F4, M_SY, M_SX};
#define NSAVED (sizeof k_saved / sizeof k_saved[0])
#define NQ 192

typedef struct {
    uint16_t pc;                                         /* the script's resume point (0 = not running) */
    uint8_t run, in_intro, rendering, flag, sy, sy_sub, fc, pad, held;
    uint8_t type[16], xs[16], ypx[16], ysub[16];         /* ent_type / ent_x_screen / ent_y_px / ent_y_sub */
    uint8_t vel, vel_sub;                                /* ent_y_vel / _sub (slot 0, shared) */
    uint8_t mm_frame, mm_timer, mm_y, mm_scr;            /* ent_spawn_type / ent_anim_backup / ent_y_spawn_px / ent_x_spawn_scr */
    uint8_t gc, plo, phi, ipage, t00, k;                 /* general_counter, general_ptr, indirect_page, temp_00 */
    uint16_t timer, col_addr, src;                       /* ending_timer, col_update_addr, general_ptr (16-bit) */
    uint8_t col_n, col[32];                              /* col_update_count / _tiles (addr in col_addr) */
    uint8_t rows, row;                                   /* the menu drawn, the cursor's row */
    uint8_t nsnd, snd[8];
    uint8_t nq;
    uint16_t qa[NQ];                                     /* PPU writes for the frame's end (MM2's NMI) */
    uint8_t qv[NQ];
    uint8_t saved[NSAVED];
    uint8_t pal[32], oam[256];
    uint32_t frames;
} Title2;
static Title2 S;

static const uint8_t *mm2(unsigned bank, unsigned addr)
{
    const uint8_t *p = mm6_crossover_mm2();
    return p ? p + bank * 0x4000u + (addr - (bank == 0x0F ? 0xC000u : 0x8000u)) : NULL;
}
static uint8_t d(unsigned addr) { return mm2(0x0D, addr)[0]; }
static void sound(uint8_t id) { if (S.nsnd < sizeof S.snd) S.snd[S.nsnd++] = id; }
static void flush_sounds(void)
{
    if (R(0xDC) != 0xFF) return;                         /* MM6's own request goes first */
    for (int i = 0; i < S.nsnd; ++i) mm6_music_mm2(S.snd[i]);
    S.nsnd = 0;
}

/* ---- PPU side: MM2 runs its title with horizontal mirroring ($2000 = CIRAM $000, $2800 = CIRAM $400) ------- */
static void ppu_now(uint16_t a, uint8_t v)
{
    if (a < 0x2000) cyc_mod_chr_poke(a, v);
    else cyc_mod_ciram_upload((size_t)(((a >> 11) & 1) << 10 | (a & 0x3FF)), &v, 1);
}
static void ppu(uint16_t a, uint8_t v)                   /* rendering on: at the frame's end, as MM2's NMI */
{
    if (!S.rendering) { ppu_now(a, v); return; }
    if (S.nq < NQ) { S.qa[S.nq] = a; S.qv[S.nq] = v; S.nq++; }
}

static int chr_group_to(unsigned group, uint8_t *to)      /* chr_ram_bank_load (0F:C644), as mm6_ending2.c; to: NULL = CHR RAM */
{
    const uint8_t *code = mm2(0x0F, A_CHR_LOAD);
    if (!code || code[3] != 0xBD || code[8] != 0xBD || code[0x19] != 0xBD || code[0x1E] != 0xBD || code[0x23] != 0xBD) return 0;
    unsigned t_count = (unsigned)(code[5] << 8 | code[4]), t_start = (unsigned)(code[10] << 8 | code[9]);
    unsigned t_page = (unsigned)(code[0x1B] << 8 | code[0x1A]), t_pages = (unsigned)(code[0x20] << 8 | code[0x1F]);
    unsigned t_bank = (unsigned)(code[0x25] << 8 | code[0x24]);
    unsigned n = mm2(0x0F, t_count + group)[0], e = mm2(0x0F, t_start + group)[0], at = 0;
    for (unsigned k = 0; k < n; ++k, ++e) {
        unsigned bank = mm2(0x0F, t_bank + e)[0], page = mm2(0x0F, t_page + e)[0], pages = mm2(0x0F, t_pages + e)[0];
        if (bank > 0x0E) return 0;
        const uint8_t *src = mm2(bank, page << 8);
        for (unsigned i = 0; i < pages * 256u && at < 0x2000; ++i, ++at) if (to) to[at] = src[i]; else cyc_mod_chr_poke((uint16_t)at, src[i]);
    }
    return 1;
}
static int chr_group(unsigned group) { return chr_group_to(group, NULL); }

/* metatile_column_render over one 64-byte layout of bank $07 (the format of mm6_ending2.c's render_layout) into
 * CIRAM page `page` */
static void render_layout(unsigned layout, unsigned page)
{
    static const uint8_t quad[4][2] = {{0, 0}, {2, 0}, {0, 2}, {2, 2}};
    const size_t base = (size_t)page << 10;
    for (unsigned i = 0; i < 64; ++i) {
        uint8_t m = mm2(0x07, layout + i)[0];
        unsigned c = i >> 3, r = i & 7;
        uint8_t attr = mm2(0x07, A_META_ATTR + m)[0];
        cyc_mod_ciram_upload(base + 0x3C0 + r * 8 + c, &attr, 1);
        uint8_t blk[4][4];
        const uint8_t *q = mm2(0x07, A_METATILES + m * 4u);
        for (int k = 0; k < 4; ++k) {
            uint8_t t = (uint8_t)(q[k] << 2);
            blk[quad[k][0]][quad[k][1]] = t;
            blk[quad[k][0] + 1][quad[k][1]] = (uint8_t)(t + 1);
            blk[quad[k][0]][quad[k][1] + 1] = (uint8_t)(t + 2);
            blk[quad[k][0] + 1][quad[k][1] + 1] = (uint8_t)(t + 3);
        }
        int rows = r == 7 ? 2 : 4;
        for (int y = 0; y < rows; ++y) cyc_mod_ciram_upload(base + r * 0x80 + c * 4 + y * 0x20, blk[y], 4);
    }
}

/* ---- MM2's title routines ------------------------------------------------------------------------------- */
static void clear_oam(void) { memset(S.oam, 0xF8, sizeof S.oam); }

static void spawn_bird(uint8_t t)                        /* title_spawn_bird */
{
    for (int x = 2; x < 0x0F; ++x)
        if (!S.type[x]) { S.type[x] = t; S.xs[x] = 0xFF; S.ypx[x] = 0xE0; S.ysub[x] = 0; return; }
}
static int fall(int x)                                   /* the spawners' count-down: 1 on the borrow */
{
    unsigned s = (unsigned)S.ysub[x] - S.vel_sub, b = s >> 8 & 1;
    S.ysub[x] = (uint8_t)s;
    unsigned y = (unsigned)S.ypx[x] - S.vel - b;
    S.ypx[x] = (uint8_t)y;
    return (y >> 8) & 1;
}
static void update_birds(void)                           /* title_update_birds */
{
    for (int x = 2; x < 0x0F; ++x) {
        if (!S.type[x]) continue;
        unsigned s = (unsigned)S.ysub[x] + S.vel_sub;
        S.ysub[x] = (uint8_t)s;
        unsigned y = (unsigned)S.ypx[x] + S.vel + (s >> 8);
        S.ypx[x] = (uint8_t)y;
        S.xs[x] = (uint8_t)(S.xs[x] + (y >> 8));
        if (S.xs[x] == 0 && S.ypx[x] >= 0xE8) S.type[x] = 0;
    }
    if (S.flag || S.sy >= 0xA8) {
        if (fall(0)) { spawn_bird(1); S.ysub[0] = 0; S.ypx[0] = 0x48; }
        if (fall(1)) { spawn_bird(2); S.ysub[1] = 0; S.ypx[1] = 0x48; }
    }
    unsigned v = (unsigned)S.vel_sub + 2;
    S.vel_sub = (uint8_t)v;
    S.vel = (uint8_t)(S.vel + (v >> 8));
    if (S.vel == 2) S.vel_sub = 0;
    unsigned y = (unsigned)S.mm_y + S.vel;
    S.mm_y = (uint8_t)y;
    S.mm_scr = (uint8_t)(S.mm_scr + (y >> 8));
}
static void render_birds(void)                           /* title_render_birds */
{
    clear_oam();
    uint8_t o = 0;
    for (int x = 2; x < 0x0F; ++x) {
        if (!S.type[x]) continue;
        unsigned t = S.type[x] == 1 ? 0 : 0x30, n = S.type[x] == 1 ? 12 : 4;
        for (; n; --n, t += 4) {
            unsigned y = (unsigned)S.ypx[x] + d(A_BIRD + t);
            if ((uint8_t)(S.xs[x] + (y >> 8))) { S.oam[o] = 0xF8; continue; }
            S.oam[o] = (uint8_t)y;
            S.oam[(uint8_t)(o + 1)] = d(A_BIRD + t + 1);
            S.oam[(uint8_t)(o + 2)] = d(A_BIRD + t + 2);
            S.oam[(uint8_t)(o + 3)] = d(A_BIRD + t + 3);
            o = (uint8_t)(o + 4);
        }
    }
    S.t00 = o;
}
static void render_megaman(void)                         /* title_render_megaman */
{
    unsigned p = d(A_MM_LO + S.mm_frame) | (unsigned)d(A_MM_HI + S.mm_frame) << 8;
    unsigned n = d(p), i = 1;
    uint8_t x = S.t00;
    if (!x) return;
    for (;;) {
        unsigned y = (unsigned)S.mm_y + d(p + i);
        if ((uint8_t)(S.mm_scr + (y >> 8))) S.oam[x] = 0xF8;
        else {
            S.oam[x] = (uint8_t)y;
            S.oam[(uint8_t)(x + 1)] = d(p + i + 1);
            S.oam[(uint8_t)(x + 2)] = d(p + i + 2);
            S.oam[(uint8_t)(x + 3)] = d(p + i + 3);
        }
        i += 4;
        x = (uint8_t)(x + 4);
        if (!x || !--n) return;
    }
}
static void advance_anim(void)                           /* title_advance_megaman_anim */
{
    if (--S.mm_timer) return;
    S.mm_timer = 5;
    if (++S.mm_frame == 2) S.mm_frame = 0;
}
static void text_line(void)                              /* prologue_text_column_load */
{
    const int line = (int)(((unsigned)S.ipage << 8) + S.gc) / 27;
    unsigned y = S.gc;
    for (unsigned x = 0; x < 27; ++x) {
        S.col[x] = d(A_STORY + ((unsigned)S.ipage << 8) + y);
        if (++y == 0x100) { y = 0; S.ipage++; }
    }
    S.col_n = 27;
    S.gc = (uint8_t)y;
    char key[16], was[28];                               /* in Japanese, or with Rockman's name */
    snprintf(key, sizeof key, "MM2 STORY %d", line / 2 + 1);
    if (line & 1 ? mm6_told(key) || mm6_lang() == MM6_LANG_JAPANESE : mm6_words_page(key, 24 * 32 + 3, 64, 27, 1, 0, 0xC5)) { memset(S.col, 0, 27); return; }
    for (int x = 0; x < 27; ++x) was[x] = S.col[x] >= 0xC1 && S.col[x] <= 0xDA ? (char)('A' + S.col[x] - 0xC1) : S.col[x] == 0xDC ? '.' : ' ';
    was[27] = 0;
    const char *const now = mm6_names(was);              /* (as long as the old ones: MEGAMAN, DR.LIGHT) */
    if (strlen(now) == 27) for (int x = 0; x < 27; ++x) if (now[x] >= 'A' && now[x] <= 'Z') S.col[x] = (uint8_t)(0xC1 + now[x] - 'A');
}
/* a tile of the title's nametable (row r, column c), as $B2F1 holds it, but with NORMAL / DIFFICULT left out:
 * the remix's menu takes their place, and PRESS START (row 24, columns 6-16) stands two rows lower, clear of it (user, 2026-12-27) */
static uint8_t own_tile(unsigned r, unsigned c)
{
    if (c >= 6 && c < 17 && r == 24) return 0;
    if (c >= 6 && c < 17 && r == 26) {
        const char *const s = mm6_told("PRESS START") ? mm6_tr("PRESS START") : "";      /* (Japan has it in English too) */
        if (strlen(s) == 11) return s[c - 6] >= 'A' && s[c - 6] <= 'Z' ? (uint8_t)(FONT_A + s[c - 6] - 'A') : 0;
        r = 24;
    }
    if ((r == 19 && c >= 8 && c < 14) || (r == 21 && c >= 8 && c < 17)) return 0;
    return d(A_TITLE_NT + ((r ^ 0x1F) << 5) + c);
}
/* The ROCKMAN titles (mm6_title_rock.c): rows 6-13 from Rockman 2, in the tiles MM2 loads for its logo ($00-$9F), so they come in as MM2's do:
 * the nametable while the view climbs the building, the tiles after it, the colours last. */
static const uint8_t k_rock_pal[3] = {2, 1, 0};          /* (the second is the lit windows' too: Rockman 2 has them alike) */
static const Mm6Rock *rock(void)
{
    static uint8_t used[256];
    if (!mm6_rock_on()) return NULL;
    if (!used[0xA0]) {
        for (unsigned r = 14; r < 30; ++r) for (unsigned c = 0; c < 32; ++c) if (r > 17 || c < 12 || c > 19) used[own_tile(r, c)] = 1;
        memset(used + 0xA0, 1, 0x60);
    }
    return mm6_rock_title(2, used, 0);
}
static uint8_t title_tile(unsigned r, unsigned c)
{
    const Mm6Rock *k = r < 18 ? rock() : NULL;
    if (!k || (r >= 14 && (c < 12 || c > 19))) return own_tile(r, c);
    return r >= MM6_ROCK_ROW && r < 14 ? k->nt[r - MM6_ROCK_ROW][c] : 0;
}
static uint8_t title_attr(unsigned i)                    /* 0-63 */
{
    const uint8_t v = d(A_TITLE_NT + 0x3F - i);
    return rock() ? mm6_rock_attr(i, v, k_rock_pal) : v;
}
static void logo_tiles(unsigned first, unsigned n, uint8_t *to)   /* the title's background tiles */
{
    const Mm6Rock *k = rock();
    memcpy(to, mm2(0x09, A_LOGO_CHR + first * 16), n * 16);
    if (k) for (int i = 0; i < k->n; ++i) if (k->tile[i] >= first && k->tile[i] < first + n) memcpy(to + (k->tile[i] - first) * 16, k->chr[i], 16);
}
static void rock_colors(void)
{
    const Mm6Rock *k = rock();
    if (k) for (int i = 0; i < 3; ++i) { S.pal[9 + i] = k->a[i]; S.pal[5 + i] = k->b[i]; S.pal[1 + i] = k->c[i]; }
}
static void building_column(uint8_t s)                   /* title_building_column */
{
    if (s & 1) {
        unsigned x = s ^ 0x3F;
        S.col[1] = title_attr(0x3F - x);
        S.col[0] = title_attr(0x3E - x);
        S.col_addr = (uint16_t)(0x2300 | ((s - 1) | 0xC0));
        S.col_n = 2;
        return;
    }
    unsigned a = s >> 1;
    if (a >= 0x1E) return;
    S.col_addr = (uint16_t)(0x2000 + a * 32);
    for (unsigned i = 0; i < 32; ++i) S.col[i] = title_tile(a, i);
    S.col_n = 32;
}
static void column_fill(void)                            /* ppu_column_fill (0F:C747): 32 bytes of bank $09 */
{
    logo_tiles((unsigned)(S.src - A_LOGO_CHR) / 16, 2, S.col);
    S.col_n = 32;
}

/* the remix's logo and menu --------------------------------------------------------------------------------- */
static void logo(void)
{
    if (rock()) return;                                            /* (it stands already) */
    for (int t = 0; t < MM6_LOGO_TILES; ++t)                       /* tiles not on the title's nametable */
        for (int i = 0; i < 16; ++i) cyc_mod_chr_poke((uint16_t)(0x1000 + (LOGO_TILE + t) * 16 + i), k_logo_chr[t][i]);
    for (unsigned r = 13; r <= 16; ++r)                            /* the II */
        for (unsigned c = 13; c <= 18; ++c) ppu((uint16_t)(0x2000 + r * 32 + c), 0);
    for (unsigned r = 0; r < 2; ++r)
        for (unsigned c = 0; c < MM6_LOGO_COLS; ++c)
            ppu((uint16_t)(0x2000 + (LOGO_ROW + r) * 32 + MM6_LOGO_COL + c),
                (uint8_t)(LOGO_TILE + k_logo_nt[r][c] - MM6_LOGO_FIRST_TILE));
    for (unsigned a = 0x23DA; a <= 0x23DD; ++a) ppu((uint16_t)a, 0);   /* rows 12-15, columns 8-23: palette 0 */
}
static uint8_t font(char ch) { return ch >= 'A' && ch <= 'Z' ? (uint8_t)(FONT_A + ch - 'A') : 0; }
static void text(unsigned row, const char *s) { mm6_words_line((int)(row * 32 + MENU_COL), mm6_tr(s), mm6_lang_spanish() ? 11 : 10, 0, font, ppu); }   /* 10 cells from column 8, MM2's font */
/* the menu (redrawn when its rows change), the cursor; 1 when the cursor moved (MM2 restarts its idle timer) */
static int menu(void)
{
    int rows = 0, row = 0;
    mm6_save_title_menu(&rows, &row);
    if (!rows) return 0;
    if (S.rows != rows) {
        S.rows = (uint8_t)rows;
        const unsigned top = rows == 4 ? 16 : 18;        /* (PRESS START is on row 26: title_tile) */
        for (unsigned i = 16; i < 24; ++i) text(i, i >= top && !((i - top) & 1) ? mm6_save_title_label((int)(i - top) / 2) : "");
        const uint8_t a = d(A_TITLE_NT + 0x3F - 0x23);   /* rows 16-17, columns 12-15: the palette of rows 18-19 (the II's was another) */
        ppu(0x23E3, (uint8_t)((a & 0xF0) | a >> 4));
    }
    int moved = S.row != row;
    S.row = (uint8_t)row;
    S.oam[0x81] = CUR_TILE; S.oam[0x82] = CUR_ATTR; S.oam[0x83] = CUR_X;     /* title_cursor_oam_data */
    S.oam[0x80] = (S.fc & 8) ? (uint8_t)((rows == 4 ? 0x80 : 0x90) + 0x10 * row) : 0xF8;
    return moved;
}

/* wait_for_vblank_0D's NMI work, into MM6's buffers (the PPU writes at the frame's end) */
static void present(void)
{
    if (S.col_n) {
        for (unsigned i = 0; i < S.col_n; ++i) ppu((uint16_t)(S.col_addr + i), S.col[i]);
        S.col_n = 0;
    }
    for (int i = 0; i < 256; ++i) W(0x0200 + i, S.oam[i]);
    for (int i = 0; i < 32; ++i) W(0x0360 + i, S.pal[i]);
    W(0x46, 1);
    W(0x48, 0);
    W(M_F7, 0); W(M_SX, 0); W(M_SY, 0); W(M_F8, 0); W(M_F4, 0);
    W(M_F9, S.sy);
    W(M_FA, S.flag ? 1 : 0);                             /* sprite_8x16_flag 2 = PPUCTRL bit 1: NT $2800 */
    W(M_FC, 0x90);                                       /* MM2's ppuctrl: BG $1000, sprites $0000, NMI */
    W(M_FB, 1);                                          /* horizontal mirroring (MMC1 control $0F) */
    W(M_FD, S.rendering ? 0x1E : 0);
    if (S.rendering) S.fc++;
    S.frames++;
}

/* ---- the script: one call = MM2's work up to its next wait_for_vblank_0D ------------------------------------ */
#define YIELD() do { S.pc = __LINE__; return; case __LINE__:; } while (0)
#define START() (S.pad & 0x10)                          /* MM6's new presses: START */
#define SKIP_ON_START() do { if (START()) goto skip; } while (0)

static int alone(void); static void step(void)
{
    switch (S.pc) {
    case 0: if (mm6_title_part() == MM6_TITLE_ONLY) { if (!alone()) { S.run = 0; return; } goto skip; }   /* [STYLE] another game's intro was before it */
    story:
        /* title_screen_init (the copyright screen left out), then the story screens with rendering off */
        S.in_intro = 1;
        S.rendering = 0; S.flag = 0; S.sy = 0; S.sy_sub = 0; S.col_n = 0;
        cyc_mod_io_write(0x2001, 0);
        if (!chr_group(2)) { S.run = 0; return; }
        {
            static const uint8_t zero[0x400];
            cyc_mod_ciram_upload(0, zero, sizeof zero);
            cyc_mod_ciram_upload(0x400, zero, sizeof zero);
        }
        render_layout(A_STORY_NT, 0);
        render_layout(A_SKY_NT, 1);
        memset(S.pal, 0x0F, sizeof S.pal);
        clear_oam();
        for (S.k = STORY_BLACK; S.k; --S.k) YIELD();
        S.rendering = 1;
        for (int x = 0; x < 16; ++x) { S.xs[x] = 0; S.type[x] = 0; }
        S.ysub[0] = 0x80; S.ypx[0] = 0; S.ypx[1] = 0x28; S.ysub[1] = 0;
        S.ypx[2] = 0; S.ypx[3] = 0x47; S.type[2] = S.type[3] = 2;
        S.ypx[5] = 0x27; S.ypx[6] = 0x6F; S.type[5] = S.type[6] = 1;
        S.vel_sub = 0x80; S.vel = 0;
        S.flag = 0; S.sy = 0; S.gc = 0;
        S.plo = 8;                                       /* title_rooftop_fade_speed */
        for (;;) {                                       /* the city fades in */
            if (--S.plo == 0) {
                S.plo = 8;
                for (unsigned y = 0; y < 32; ++y) S.pal[y] = d(A_ROOF_FRAMES + S.gc + y);
                S.gc = (uint8_t)(S.gc + 32);
                if (S.gc == 0x60) break;
            }
            render_birds();
            YIELD();
            SKIP_ON_START();
        }
        /* prologue_crawl_init: five pages of two lines */
        sound(0x0E);
        S.gc = 0; S.ipage = 0;
        do {
            text_line();
            S.col_addr = 0x2303;
            YIELD();
            SKIP_ON_START();
            text_line();
            S.col_addr = 0x2343;
            S.plo = 0x1F; S.phi = 0x0A;
            for (;;) {
                if (--S.phi == 0) {
                    S.phi = 0x0A;
                    S.pal[5] = d(A_BRIGHT + S.plo);
                    if (--S.plo == 0xFF) break;
                }
                YIELD();
                SKIP_ON_START();
            }
        } while (S.gc != 0x0E);
        /* the pan up the building */
        S.flag = 2; S.sy = 0xF0;
        for (;;) {                                       /* title_pan_accel */
            unsigned v = (unsigned)(S.sy << 8 | S.sy_sub) - 0x80;
            S.sy_sub = (uint8_t)v; S.sy = (uint8_t)(v >> 8);
            if (v > 0xFFFF) break;
            if (S.sy < 0x40) building_column(S.sy);
            update_birds();
            render_birds();
            YIELD();
            SKIP_ON_START();
        }
        S.sy = 0xF0; S.sy_sub = 0; S.flag = 0;
        for (;;) {                                       /* title_pan_decel_loop */
            unsigned v = (unsigned)(S.sy << 8 | S.sy_sub) - 0x80;
            S.sy_sub = (uint8_t)v; S.sy = (uint8_t)(v >> 8);
            if (S.sy == 0xC0) break;
            update_birds();
            render_birds();
            YIELD();
            SKIP_ON_START();
        }
        for (unsigned x = 0; x < 16; ++x) S.pal[x] = d(A_BLACK_PAL + x);   /* title_rooftop_init */
        S.mm_frame = 0; S.mm_timer = 8; S.mm_scr = 0xFF; S.mm_y = 0xB7;
        for (;;) {                                       /* title_rooftop_scroll */
            S.sy = (uint8_t)(S.sy - 2);
            update_birds();
            if (!S.sy) break;
            render_birds();
            advance_anim();
            render_megaman();
            YIELD();
            SKIP_ON_START();
        }
        S.gc = 0x50; S.col_addr = 0x1000; S.src = A_LOGO_CHR;   /* title_ground_columns */
        do {
            advance_anim();
            render_birds();
            render_megaman();
            column_fill();
            YIELD();
            S.col_addr = (uint16_t)(S.col_addr + 0x20);
            S.src = (uint16_t)(S.src + 0x20);
        } while (--S.gc);
        for (S.gc = 0x20; S.gc; --S.gc) {
            advance_anim();
            render_birds();
            render_megaman();
            YIELD();
        }
        if (mm6_title_part() == MM6_INTRO_ONLY) { mm6_title_over(); return; } for (unsigned x = 0; x < 16; ++x) S.pal[x] = d(A_GROUND_PAL + x);
        rock_colors();
        goto menu_init;

    skip: if (mm6_title_part() == MM6_INTRO_ONLY) { mm6_title_over(); return; }   /* title_skip_to_rooftop */
        S.rendering = 0;
        cyc_mod_io_write(0x2001, 0);                     /* disable_nmi_and_rendering: from now, as MM2 */
        S.col_n = 0;
        for (unsigned t = 0; t < 0xA0; ++t) { uint8_t b[16]; logo_tiles(t, 1, b); for (unsigned i = 0; i < 16; ++i) cyc_mod_chr_poke((uint16_t)(0x1000 + t * 16 + i), b[i]); }
        for (unsigned r = 0; r < 30; ++r)
            for (unsigned c = 0; c < 32; ++c) ppu_now((uint16_t)(0x2000 + r * 32 + c), title_tile(r, c));
        for (unsigned i = 0; i < 64; ++i) ppu_now((uint16_t)(0x23C0 + i), title_attr(i));
        for (unsigned x = 0; x < 32; ++x) S.pal[x] = d(A_ROOF_PAL + x);
        for (unsigned x = 0; x < 16; ++x) S.pal[x] = d(A_GROUND_PAL + x);
        rock_colors();
        memset(S.type, 0, sizeof S.type); memset(S.xs, 0, sizeof S.xs);
        S.mm_frame = 0; S.mm_scr = 0;                    /* (cleared with them: $0410 / $0450) */
        S.mm_y = 0x77; S.mm_timer = 8;
        S.type[2] = 1; S.ypx[2] = 0xCC;
        S.type[3] = 2; S.ypx[3] = 0xA4;
        S.sy = 0; S.flag = 0;
        render_birds();                                  /* (MM2 keeps the last OAM; nothing shows while dark) */
        for (S.k = SKIP_BLACK; S.k; --S.k) YIELD();
        S.rendering = 1;
        S.pad = 0;

    menu_init:                                           /* title_menu_init */
        sound(0x0D);
        S.timer = 0x0B00;
        logo();
        S.rows = 0; mm6_words_clear();
        S.in_intro = 0;
        for (;;) {                                       /* title_menu_loop (MM6's menu has the input) */
            render_birds();
            advance_anim();
            render_megaman();
            if (menu()) S.timer = 0x0B00;
            YIELD();
            if (S.timer-- == 0) break;
        }
        /* idle: Mega Man teleports out (title_start_pressed with ending_state set), then the story again */
        S.in_intro = 1;
        sound(0xFF);
        S.gc = 0x19;
        for (;;) {                                       /* title_teleport_loop */
            if (!(S.fc & 1)) {
                if (S.gc == 4) sound(0x3A);
                if (--S.gc == 0xFF) break;
            }
            S.mm_frame = d(A_TELEPORT + S.gc);
            render_birds();
            render_megaman();
            YIELD();
        }
        for (;;) {                                       /* title_fly_away */
            S.mm_frame = 0x0A;
            unsigned v = (unsigned)(S.mm_scr << 8 | S.mm_y) - 8;
            S.mm_y = (uint8_t)v; S.mm_scr = (uint8_t)(v >> 8);
            if (S.mm_scr && S.mm_y < 0xF0) break;
            render_birds();
            render_megaman();
            YIELD();
        }
        render_birds();
        for (S.gc = 0x3E; S.gc; --S.gc) YIELD();
        if (mm6_title_part() != MM6_TITLE_ONLY) goto story; else { mm6_title_over(); return; }
    default:
        S.run = 0;
        return;
    }
}
/* ---- [INTRO] the title's rooftop for the remix's intro (mm6_remix.c), read from the ROM alone ---------------- */
int mm6_title2_roof(uint8_t chr[0x2000], uint8_t nt[0x400], uint8_t pal[32])
{
    if (!mm2(0, 0x8000) || !chr_group_to(2, chr)) return 0;
    memcpy(chr + 0x1000, mm2(0x09, A_LOGO_CHR), 0x50 * 0x20);
    for (unsigned r = 0; r < 30; ++r) for (unsigned c = 0; c < 32; ++c) nt[r * 32 + c] = title_tile(r, c);
    for (unsigned i = 0; i < 64; ++i) nt[0x3C0 + i] = d(A_TITLE_NT + 0x3F - i);
    for (unsigned x = 0; x < 32; ++x) pal[x] = d(A_ROOF_PAL + x);
    for (unsigned x = 0; x < 16; ++x) pal[x] = d(A_GROUND_PAL + x);
    return 1;
}
/* Mega Man there: picture `frame` (0-1 his hair in the wind, $0A the beam) or, frame < 0, the teleport's step
 * -frame - 1 (0 the last, $18 the first): (y, tile, attributes, x) each; returns the count */
int mm6_title2_megaman(int frame, uint8_t out[64][4])
{
    if (!mm2(0, 0x8000)) return 0;
    if (frame < 0) frame = d(A_TELEPORT + (unsigned)(-frame - 1));
    const unsigned p = d(A_MM_LO + (unsigned)frame) | (unsigned)d(A_MM_HI + (unsigned)frame) << 8, n = d(p);
    for (unsigned i = 0; i < n && i < 64; ++i) for (unsigned j = 0; j < 4; ++j) out[i][j] = d(p + 1 + i * 4 + j);
    return n < 64 ? (int)n : 64;
}
static const uint32_t T2_FINGERPRINT = (uint32_t)__LINE__ << 16 ^ (uint32_t)sizeof(Title2);   /* the script's layout */

/* [STYLE] the title without the story: what the story's start would have loaded */
static int alone(void)
{
    static const uint8_t zero[0x400];
    S.in_intro = 1; S.rendering = 0;
    cyc_mod_io_write(0x2001, 0);
    if (!chr_group(2)) return 0;
    cyc_mod_ciram_upload(0, zero, sizeof zero);
    cyc_mod_ciram_upload(0x400, zero, sizeof zero);
    return 1;
}

/* ---- the host (mm6_title.c) --------------------------------------------------------------------------------- */
static int dbg(void) { static int v = -1; if (v < 0) v = getenv("MM6_TITLE_DEBUG") != NULL; return v; }
int mm6_title2_can_play(void) { return mm6_crossover_has_mm2() && mm6_crossover_mm2() != NULL; }
int mm6_title2_begin(void)
{
    if (!mm6_title2_can_play() || cyc_mod_isolated()) return 0;
    memset(&S, 0, sizeof S);
    for (unsigned i = 0; i < NSAVED; ++i) S.saved[i] = R(k_saved[i]);
    S.run = 1;
    W(0xDC, 0x1A);                                       /* MM6: its silent track (not the title's) */
    if (dbg()) fprintf(stderr, "[title2] starts\n");
    return 1;
}
int mm6_title2_active(void) { return S.run; }
int mm6_title2_in_intro(void) { return S.run && S.in_intro; }
void mm6_title2_frame(uint8_t held)
{
    if (!S.run || cyc_mod_isolated()) return;
    flush_sounds();
    /* new presses, as MM2 reads them after its frame wait (MM6's own $42 is cleared by mm6_save.c while the story
     * holds its menu back) */
    S.pad = held & (uint8_t)~S.held;
    S.held = held;
    step();
    if (!S.run) return;
    present();
    flush_sounds();
}
/* the frame's end: MM2's NMI writes (rows, attributes, CHR rows, the logo, the menu) */
void mm6_title2_frame_end(void)
{
    if (!S.run || cyc_mod_isolated()) return;
    for (unsigned i = 0; i < S.nq; ++i) ppu_now(S.qa[i], S.qv[i]);
    S.nq = 0;
}
void mm6_title2_pause(void)
{
    if (!S.run) return;
    for (unsigned i = 0; i < NSAVED; ++i) W(k_saved[i], S.saved[i]);
}
void mm6_title2_end(void)
{
    if (!S.run) return;
    mm6_title2_frame_end();
    for (unsigned i = 0; i < NSAVED; ++i) W(k_saved[i], S.saved[i]);
    for (int i = 0; i < 256; ++i) W(0x0200 + i, 0xF8);
    W(M_FD, 0);
    W(0x48, 0x50);                                       /* the NMI turns rendering off */
    if (dbg()) fprintf(stderr, "[title2] ends after %u frames\n", S.frames);
    memset(&S, 0, sizeof S);
}
/* MM6's menu sounds on MM2's title: the cursor $2F, the choice $3A (MM2's START: the teleport) */
void mm6_title2_sfx(uint8_t id) { mm6_music_mm2(id == 0x32 ? 0x2F : 0x3A); }

/* ---- savestate ---------------------------------------------------------------------------------------------- */
typedef struct { uint32_t fp; Title2 s; } Saved;
static int ss_get(uint8_t *out, int cap)
{
    if (!S.run) return 0;
    if (cap < (int)sizeof(Saved)) return -1;
    Saved v = {T2_FINGERPRINT, S};
    memcpy(out, &v, sizeof v);
    return (int)sizeof v;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    uint32_t fp;
    if (!in || len != (int)sizeof(Saved)) return 0;
    memcpy(&fp, in, sizeof fp);
    return fp == T2_FINGERPRINT;
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (len) { Saved v; memcpy(&v, in, sizeof v); S = v.s; } else memset(&S, 0, sizeof S);
    return 1;
}
NES_MOD_CONSTRUCTOR(register_mm6_title2)
{
    nes_mod_register_savestate_hook("mm6.title2", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.title2", ss_valid);
}
