/* [WGET] MM2's weapon-get screen ("GET EQUIPPED WITH ...") as a look of the remix's weapon-get screen (mm6_wget.c).
 * Research: tools/crossover/wget/WGET_MM2.md. One MM2 frame (its work up to wait_for_vblank_0D, then its NMI work)
 * per MM6 frame, at the frame's end, on the pattern of mm6_title2.c / mm6_post.c; every asset read from the MM2 ROM.
 *
 * MM2 (bank $0D weapon_get_screen_init $BAE0): CHR groups 3 then 6, layout $8F40 of bank $05 (the window, the wall,
 * the menu box), 11 frames with rendering off, the palette password_target_palette $AEF9 with every sprite colour
 * black, the big Mega Man (bank $09 sprite block 6, through ending_draw_sprites' own table operands), his colours
 * faded in from password_target_palette+$30 (palette_inc_range: 5 steps on the frame_counter & 7 grid), the marker
 * -X- (weapon_get_draw_name), then 14-cell records typed one cell per 8 frames (weapon_get_text_upload: GET EQUIPPED,
 * WITH, the name, Quick Man's second line), then 156 frames of the colour flip (weapon_get_name_blink: default
 * colours on even counts, the weapon's on odd ones, ending on the weapon's), then the PASSWORD / STAGE SELECT menu.
 *
 * The remix's changes: the name is any weapon's (mm6_wget.c's full names) in MM2's font (ASCII A-Z, space $40,
 * '.' $5C, '-' $94, digits $A0+d with BG palette 1 colours 2/3 black, as MM2's item path sets them); a name over
 * 14 letters is split Quick-style ("QUICK" / "-BOOMERANG"); a line of 13-14 letters starts one record cell earlier
 * or takes a 15th cell. The marker is MM2's letter for MM2's eight, -n- for ITEM-n, else the name's initial. The
 * colours are the weapon's light / dark; Proto Man's (light $10, dark $16) stand for the default ones until the
 * flip ends. A second thing won: "AND <it>" typed on row 14 as one more record when both names take one line, else a second
 * page as MM2's item path ends (weapon_get_clear_nt, the marker, GET EQUIPPED / WITH / its name, 125 frames of the
 * flip between its colours and the weapon's, ending on its), without Dr. Light's message. No menu: the picture is
 * held HOLD frames and the look is over; MM6's demo then plays over the backdrop (the BG half, the screen, the BG
 * colours) with MM6's Mega Man where the big one stood. No sound: MM2 pushes none (the song is mm6_music.c's).
 *
 * State: the savestate record "mm6.wget2" (its fingerprint: the script's layout); CHR / nametables are PPU state,
 * re-sent after a load. */
#include "mm6_words.h"
#include "mm6_lang.h"
#include "mm6_wget.h"
#include "mm6_crossover.h"
#include "cyc_mod.h"
#include "cyc_ring.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))

/* ---- MM2 labels -------------------------------------------------------------------------------------------- */
enum {
    A_PAL       = 0xAEF9,               /* $0D password_target_palette: 32 colours, then the sprite fade targets at +$30 */
    A_LETTERS   = 0xBE12,               /* $0D weapon_name_data: the eight marker letters */
    A_RECORDS   = 0xBE1A,               /* $0D the text records: PPU address hi, lo, 14 tiles */
    A_WPAL      = 0xBF5A,               /* $0D weapon_get_pal_lo / _hi, pairs: 0 = the default colours */
    A_LAYOUT    = 0x8F40,               /* $05 the weapon-get screen's 64 metatiles */
    A_META      = 0x8000, A_META_ATTR = 0x8400,   /* $05 */
    A_DRAW      = 0x860C,               /* $09 ending_draw_sprites (its table operands) */
    A_CHR_LOAD  = 0xC644,               /* $0F chr_ram_bank_load (its table operands) */
};
enum { REC_GET = 0x08, REC_WITH = 0x09, ROW_NAME = 12, ROW_NAME2 = 14, REC_COL = 11 };
enum { T_SPACE = 0x40, T_DOT = 0x5C, T_DASH = 0x94, T_DIGIT = 0xA0, T_CLEAR = 0x00 };
enum { BUILD_BLACK = 11, FC0 = 2, FLIP = 0x9C, FLIP2 = 0x7D, HOLD = 60 };
enum { PIC_X = 0x4B };                  /* the big Mega Man's middle (sprites X $37-$5F) */

/* MM6 RAM the look drives (mm6_wget.c restores it) */
enum { M_FB = 0xFB, M_FC = 0xFC, M_FA = 0xFA, M_F7 = 0xF7, M_F9 = 0xF9, M_F8 = 0xF8, M_F4 = 0xF4, M_FD = 0xFD,
       M_SY = 0x069C, M_SX = 0x069D };

typedef struct {
    uint16_t pc;                                         /* the script's resume point */
    uint8_t run, fin, rendering, fc, gc, k, dirty_nt, dirty_chr;
    uint8_t ncell, cells[16];                            /* the record being typed (col_update) */
    uint16_t addr;
    uint8_t pal[32], oam[256];
    uint8_t nt[0x400];                                   /* the screen (NT $2400 in MM2; CIRAM $000 here) */
    uint8_t chr[0x2000];
    uint32_t frames;
} Wget2;
static Wget2 S;
static int dbg(void) { static int v = -1; if (v < 0) v = getenv("MM6_WGET_DEBUG") ? atoi(getenv("MM6_WGET_DEBUG")) : 0; return v; }

static uint8_t rom(unsigned bank, unsigned addr)
{
    return mm6_crossover_mm2()[bank * 0x4000u + (addr - (bank == 0x0F ? 0xC000u : 0x8000u))];
}
static uint8_t d(unsigned addr) { return rom(0x0D, addr); }

/* ---- the weapon -------------------------------------------------------------------------------------------- */
#define s_w (*mm6_wget_current())                       /* (mm6_wget.c keeps it across savestates) */
static const char *wname(void) { return s_w.name ? s_w.name : ""; }
static const char *xname(void) { return s_w.extra_name; }
static uint8_t tile_of(char c)
{
    if (c >= 'A' && c <= 'Z') return (uint8_t)c;         /* the font is ASCII */
    if (c >= '0' && c <= '9') return (uint8_t)(T_DIGIT + c - '0');
    if (c == '-') return T_DASH;
    if (c == '.') return T_DOT;
    return T_SPACE;
}
/* a name in one or two lines of at most 14: over 14 it breaks at its last space that fits, Quick-style */
static int split(const char *s, char out[2][16])
{
    size_t n = strlen(s);
    memset(out, 0, 2 * 16);
    if (n <= 14) { memcpy(out[0], s, n); return 1; }
    size_t at = 0;
    for (size_t i = 1; i <= 14; ++i) if (s[i] == ' ') at = i;
    if (at && n - at <= 14) {
        memcpy(out[0], s, at);
        out[1][0] = '-';
        memcpy(out[1] + 1, s + at + 1, n - at - 1);
    } else {
        memcpy(out[0], s, 14);
        memcpy(out[1], s + 14, n - 14 > 14 ? 14 : n - 14);
    }
    return 2;
}
/* the marker's middle: MM2's own letter for its eight, the digit of ITEM-n, else the initial */
static uint8_t marker(int weapon, const char *s)
{
    if (s == s_w.name && weapon >= 1 && weapon <= 8) return d(A_LETTERS + (unsigned)weapon - 1);
    size_t n = strlen(s);
    if (n == 6 && !strncmp(s, "ITEM-", 5)) return tile_of(s[5]);
    return n ? tile_of(s[0]) : T_SPACE;
}
static int has_digit(const char *s) { for (; s && *s; ++s) if (*s >= '0' && *s <= '9') return 1; return 0; }

/* ---- MM2's routines ---------------------------------------------------------------------------------------- */
static int chr_group(unsigned group)                     /* chr_ram_bank_load (0F:C644), into the shadow */
{
    unsigned t_count, t_start, t_page, t_pages, t_bank;
    {
        uint8_t c[0x26];
        for (unsigned i = 0; i < sizeof c; ++i) c[i] = rom(0x0F, A_CHR_LOAD + i);
        if (c[3] != 0xBD || c[8] != 0xBD || c[0x19] != 0xBD || c[0x1E] != 0xBD || c[0x23] != 0xBD) return 0;
        t_count = (unsigned)(c[5] << 8 | c[4]); t_start = (unsigned)(c[10] << 8 | c[9]);
        t_page = (unsigned)(c[0x1B] << 8 | c[0x1A]); t_pages = (unsigned)(c[0x20] << 8 | c[0x1F]);
        t_bank = (unsigned)(c[0x25] << 8 | c[0x24]);
    }
    unsigned n = rom(0x0F, t_count + group), e = rom(0x0F, t_start + group), at = 0;
    for (unsigned k = 0; k < n; ++k, ++e) {
        unsigned bank = rom(0x0F, t_bank + e), page = rom(0x0F, t_page + e), pages = rom(0x0F, t_pages + e);
        if (bank > 0x0E) return 0;
        for (unsigned i = 0; i < pages * 256u && at < 0x2000; ++i) S.chr[at++] = rom(bank, (page << 8) + i);
    }
    return 1;
}
static void layout(void)                                 /* metatile_column_render_loop, bank $05 $8F40 */
{
    static const uint8_t quad[4][2] = {{0, 0}, {2, 0}, {0, 2}, {2, 2}};
    for (unsigned i = 0; i < 64; ++i) {
        uint8_t m = rom(0x05, A_LAYOUT + i);
        unsigned c = i >> 3, r = i & 7;
        S.nt[0x3C0 + r * 8 + c] = rom(0x05, A_META_ATTR + m);
        uint8_t blk[4][4];
        for (int k = 0; k < 4; ++k) {
            uint8_t t = (uint8_t)(rom(0x05, A_META + m * 4u + (unsigned)k) << 2);
            blk[quad[k][0]][quad[k][1]] = t; blk[quad[k][0] + 1][quad[k][1]] = (uint8_t)(t + 1);
            blk[quad[k][0]][quad[k][1] + 1] = (uint8_t)(t + 2); blk[quad[k][0] + 1][quad[k][1] + 1] = (uint8_t)(t + 3);
        }
        for (unsigned y = 0; y < (r == 7 ? 2u : 4u); ++y)
            for (unsigned x = 0; x < 4; ++x) S.nt[(r * 4 + y) * 32 + c * 4 + x] = blk[y][x];
    }
}
static int player(void)                                  /* ending_player_render, ent_type 6: sprite block 6 */
{
    const unsigned a = A_DRAW;
    if (rom(9, a) != 0xA4 || rom(9, a + 2) != 0xB9 || rom(9, a + 7) != 0xB9) return 0;
    const unsigned lo = (unsigned)(rom(9, a + 3) | rom(9, a + 4) << 8), hi = (unsigned)(rom(9, a + 8) | rom(9, a + 9) << 8);
    const unsigned blk = (unsigned)(rom(9, lo + 6) | rom(9, hi + 6) << 8);
    if (blk < 0x8000 || blk >= 0xC000) return 0;
    const unsigned n = rom(9, blk);
    for (unsigned i = 0; i < n * 4 && i < 256; ++i) S.oam[i] = rom(9, blk + 1 + i);
    return 1;
}
static void put(uint16_t a, uint8_t t)                   /* col_update: one tile of NT $2400 */
{
    S.nt[a & 0x3FF] = t;
    S.dirty_nt = 1;
}
static void colours(uint8_t light, uint8_t dark)         /* palette_sprite +2 / +3 and +$0A / +$0B */
{
    S.pal[0x12] = S.pal[0x1A] = light;
    S.pal[0x13] = S.pal[0x1B] = dark;
}
static void normal(uint8_t *light, uint8_t *dark)        /* pair 0, or Proto Man's */
{
    if (s_w.proto) { *light = s_w.own_light; *dark = s_w.own_dark; return; }
    *light = d(A_WPAL); *dark = d(A_WPAL + 1);
}
static uint8_t target(unsigned i)                        /* the fade's target for sprite colour $10 + i */
{
    uint8_t v = d(A_PAL + 0x30 + i);
    if (s_w.proto && (i == 2 || i == 0x0A)) { uint8_t l, k; normal(&l, &k); v = l; }
    if (s_w.proto && (i == 3 || i == 0x0B)) { uint8_t l, k; normal(&l, &k); v = k; }
    return v;
}
static void fade_step(void)                              /* palette_inc_range X $1B..$10, Y $3B..$30 */
{
    for (unsigned i = 0; i < 12; ++i) {
        uint8_t c = S.pal[0x10 + i], t = target(i);
        if (c == 0x0F) S.pal[0x10 + i] = t & 0x0F;
        else if ((uint8_t)(c + 0x10) <= t) S.pal[0x10 + i] = (uint8_t)(c + 0x10);
    }
}
static void words(const char *ja, int from) { mm6_words_watch(S.addr - 0x2400, S.cells, S.ncell, T_SPACE, ja, from); }   /* (NULL: not in Japanese) */
static void rec_rom(unsigned n)                          /* a text record of MM2's own */
{
    const unsigned a = A_RECORDS + 16 * n;
    S.addr = (uint16_t)(d(a) << 8 | d(a + 1));
    S.ncell = 14;
    for (unsigned i = 0; i < 14; ++i) S.cells[i] = d(a + 2 + i);
    words(mm6_tr(n == REC_GET ? "GET EQUIPPED" : "WITH"), 2);
}
static void rec_line(unsigned row, const char *s, const char *ja)        /* a record of the remix: from column 11, 14 cells (15 long) */
{
    size_t n = strlen(s), lead = n <= 13 ? 2 : 1;
    S.addr = (uint16_t)(0x2400 + row * 32 + REC_COL);
    S.ncell = (uint8_t)(lead + n < 14 ? 14 : lead + n);
    for (unsigned i = 0; i < S.ncell; ++i) S.cells[i] = i < lead || i >= lead + n ? T_SPACE : tile_of(s[i - lead]);
    words(ja, ja && mm6_lang_cells(ja, 0) > 12 ? 1 : 2);
}

/* ---- the script: one call = MM2's work up to its next wait_for_vblank_0D ------------------------------------ */
#define YIELD_(n) do { S.pc = (n) + 1; return; case (n) + 1:; } while (0)
#define YIELD() YIELD_(__COUNTER__)              /* (__COUNTER__: several in one macro) */
#define WAIT8() do { YIELD(); } while (S.fc & 7)        /* weapon_get_wait_frame */
#define TYPE() do {                                                              \
        for (S.k = 0; S.k < S.ncell; ++S.k) { WAIT8(); put((uint16_t)(S.addr + S.k), S.cells[S.k]); } \
        YIELD();                                                                 \
    } while (0)                                                                  /* weapon_get_text_upload */
#define MARK(mid) do {                                                           \
        WAIT8(); put(0x24CD, T_DASH);                                            \
        WAIT8(); put(0x24CE, (mid));                                             \
        WAIT8(); put(0x24CF, T_DASH);                                            \
        YIELD();                                                                 \
    } while (0)                                                                  /* weapon_get_draw_name / _draw_weapon */

static void step(void)
{
    char l[2][16], x[2][16];
    const char *xs = xname();
    const int nl = split(wname(), l), nx = xs ? split(xs, x) : 0;
    const int inline_extra = nx == 1 && nl == 1 && strlen(x[0]) + 4 <= 14;
    uint8_t a, b;
    switch (S.pc) {
    case 0:
        S.rendering = 0;
        chr_group(3); chr_group(6);
        layout();
        S.dirty_chr = S.dirty_nt = 1;
        for (unsigned i = 0; i < 32; ++i) S.pal[i] = d(A_PAL + i);   /* init_scroll_and_palette */
        if (has_digit(wname()) || has_digit(xs)) S.pal[6] = S.pal[7] = 0x0F;   /* (MM2's item path) */
        memset(S.oam, 0xF8, sizeof S.oam);
        for (S.k = 1; S.k < BUILD_BLACK; ++S.k) YIELD();          /* the build, rendering off */
        S.rendering = 1;
        S.fc = FC0;
        memset(S.pal + 0x10, 0x0F, 16);                            /* weapon_get_clear_pal */
        player();
        for (S.gc = 5;;) {                                         /* weapon_get_fade_loop */
            if (!(S.fc & 7)) { fade_step(); if (--S.gc == 0) break; }
            YIELD();
        }
        MARK(marker(s_w.weapon, wname()));
        rec_rom(REC_GET); TYPE();
        rec_rom(REC_WITH); TYPE();
        rec_line(ROW_NAME, l[0], s_w.ja); TYPE();
        if (nl > 1) { rec_line(ROW_NAME2, l[1], s_w.ja ? "" : NULL); TYPE(); }
        if (inline_extra) {                                        /* the second thing, one more line: "AND ITEM-1" (issue 140) */
            static char and_ja[64];
            char and_[20];
            snprintf(and_, sizeof and_, "AND %.14s", x[0]);
            snprintf(and_ja, sizeof and_ja, "%s %s", mm6_tr("AND"), s_w.extra_ja ? s_w.extra_ja : "");
            rec_line(ROW_NAME2, and_, s_w.extra_ja ? and_ja : NULL); TYPE();
        }
        for (S.gc = FLIP; S.gc; --S.gc) {                          /* weapon_get_name_blink */
            if (S.gc & 1) colours(s_w.light, s_w.dark); else { normal(&a, &b); colours(a, b); }
            YIELD();
        }
        if (nx && !inline_extra) {                                 /* a second page, as MM2's item path ends */
            mm6_words_clear();
            for (S.k = 0; S.k < 10; ++S.k) {                       /* weapon_get_clear_nt: a row a frame */
                for (unsigned c = 0; c < 15; ++c) put((uint16_t)(0x24CB + 32 * S.k + c), T_CLEAR);
                YIELD();
            }
            MARK(marker(s_w.extra, xs));
            rec_rom(REC_GET); TYPE();
            rec_rom(REC_WITH); TYPE();
            rec_line(ROW_NAME, x[0], s_w.extra_ja); TYPE();
            if (nx > 1) { rec_line(ROW_NAME2, x[1], s_w.extra_ja ? "" : NULL); TYPE(); }
            for (S.gc = FLIP2; S.gc; --S.gc) {                     /* weapon_get_show_loop */
                if (S.gc & 1) colours(s_w.extra_light, s_w.extra_dark); else colours(s_w.light, s_w.dark);
                YIELD();
            }
        }
        for (S.k = 0; S.k < HOLD; ++S.k) YIELD();                 /* (no menu) */
        S.fin = 1;
        for (;;) YIELD();
    default:
        return;
    }
}
static const uint32_t W2_FINGERPRINT = (uint32_t)__LINE__ << 16 ^ (uint32_t)__COUNTER__ << 8 ^ (uint32_t)sizeof(Wget2);   /* the script's yields */

/* wait_for_vblank_0D's NMI work, into MM6's shadows */
static void present(void)
{
    for (int i = 0; i < 256; ++i) W(0x0200 + i, S.oam[i]);
    for (int i = 0; i < 32; ++i) W(0x0360 + i, S.pal[i]);
    W(0x46, 1);
    W(0x48, 0);
    W(0x47, 0);                                          /* MM6's own nametable uploads are dropped */
    W(M_F7, 0); W(M_SX, 0); W(M_SY, 0); W(M_F8, 0); W(M_F4, 0); W(M_F9, 0); W(M_FA, 0);
    W(M_FC, 0x90);                                       /* MM2's PPUCTRL: BG $1000, sprites $0000 */
    W(M_FB, 0);                                          /* vertical mirroring: NT $2000 = CIRAM $000 */
    W(M_FD, S.rendering ? 0x1E : 0);
    if (S.rendering) S.fc++;
    S.frames++;
}
static void upload(void)
{
    if (S.dirty_chr) for (unsigned a = 0; a < 0x2000; ++a) cyc_mod_chr_poke((uint16_t)a, S.chr[a]);
    if (S.dirty_nt) cyc_mod_ciram_upload(0, S.nt, sizeof S.nt);
    S.dirty_chr = S.dirty_nt = 0;
}

/* ---- the look's interface (mm6_wget.h) ---------------------------------------------------------------------- */
int mm6_wget2_begin(const MM6Wget *w)
{
    (void)w;
    if (!mm6_crossover_has_mm2() || !mm6_crossover_mm2() || cyc_mod_isolated()) return 0;
    memset(&S, 0, sizeof S);
    S.run = 1;
    if (dbg()) fprintf(stderr, "[wget2] begins: %s%s%s\n", wname(), xname() ? " + " : "", xname() ? xname() : "");
    return 1;
}
int mm6_wget2_frame(void)
{
    if (!S.run || cyc_mod_isolated()) return 1;
    step();
    present();
    upload();
    if (dbg() > 1 && !(S.frames % 20))
        fprintf(stderr, "[wget2] frame %u: f %u pc %u fc %02X gc %02X k %u fin %u spal %02X %02X %02X %02X\n", (unsigned)cyc_ring_frame,
                S.frames, S.pc, S.fc, S.gc, S.k, S.fin, S.pal[0x10], S.pal[0x11], S.pal[0x12], S.pal[0x13]);
    return S.fin;
}
void mm6_wget2_backdrop(MM6WgetBackdrop *b)
{
    memcpy(b->chr, S.chr + 0x1000, sizeof b->chr);       /* BG $1000 */
    memcpy(b->nt, S.nt, sizeof b->nt);
    memcpy(b->pal, S.pal, sizeof b->pal);
    b->dx = PIC_X - 0xA0;                                 /* MM6's Mega Man (x $A0) where the big one stood */
    b->dy = 0;
    /* mm6_wget.c sends the backdrop from the demo's second frame on, into the half MM6's sprites leave free; in its
     * first frame MM6's PPUCTRL is back and may take its BG from $0000, MM2's sprite half: the BG tiles there too */
    for (unsigned a = 0; a < 0x1000; ++a) cyc_mod_chr_poke((uint16_t)a, S.chr[0x1000 + a]);
    if (dbg()) fprintf(stderr, "[wget2] backdrop after %u frames\n", S.frames);
    S.run = 0;
}
void mm6_wget2_end(void) { memset(&S, 0, sizeof S); }

/* ---- savestate ---------------------------------------------------------------------------------------------- */
typedef struct { uint32_t fp; Wget2 s; } Saved;
static int ss_get(uint8_t *out, int cap)
{
    if (!S.run) return 0;
    if (cap < (int)sizeof(Saved)) return -1;
    Saved v = {W2_FINGERPRINT, S};
    memcpy(out, &v, sizeof v);
    return (int)sizeof v;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    uint32_t fp;
    if (!in || len != (int)sizeof(Saved)) return 0;
    memcpy(&fp, in, sizeof fp);
    return fp == W2_FINGERPRINT;
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (len) { Saved v; memcpy(&v, in, sizeof v); S = v.s; S.dirty_chr = S.dirty_nt = 1; }
    else memset(&S, 0, sizeof S);
    return 1;
}
NES_MOD_CONSTRUCTOR(register_mm6_wget2)
{
    nes_mod_register_savestate_hook("mm6.wget2", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.wget2", ss_valid);
}
