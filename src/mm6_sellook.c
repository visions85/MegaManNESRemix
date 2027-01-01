/* [SL] The host of the stage-select looks (mm6_sellook.h): one game's own select screen per page, over MM6's.
 *
 * When mm6_select.c draws a page that has a look (MM1-MM5, MM9 with the player's ROM / files), the look builds its
 * picture (the whole pattern memory, nametable $2000 and 32 colours, as that game's select has them) and it is
 * uploaded at once. Every frame's end (after MM6's own select frame, before the next OAM DMA) the look puts its
 * sprites (its boss overlays, its cursor on MM6's cursor cell $04/$05, its centre picture) into OAM, with the page
 * arrows, and its colours into MM6's palette buffer $0360 (MM6's NMI takes $48 off them: MM6's fades darken the
 * look). MM6's own sprites (its cursor, its face) are never seen. When another page without a look is drawn (MM6's,
 * the room's) MM6's graphics come back: the pattern memory as MM6 built its select (kept when the select was
 * built), its nametable and colours (mm6_select.c's copy).
 *
 * Choosing a stage: A / START on a playable cell is held back (mm6_select.c on_input asks mm6_sellook_choose)
 * while the look plays its game's own effect (MM2's flashes, MM5's crumbling rails ...), then handed to MM6 as if
 * pressed then; MM6's choice and its fade-out follow, which the look still shows until black.
 *
 * MM6's select sounds ($32 the cursor, $38 / $33 the choice) are not heard under a look (mm6_music.c asks
 * mm6_sellook_mute); the look's game's own sounds play instead.
 *
 * QA: MM6_SELLOOK_OFF=1 (every page MM6's frame, as before), MM6_SELLOOK_DEBUG=1.
 * State: savestate record "mm6.sellook" (MM6's pattern memory as kept, the page shown, the effect's frame). */
#include "mm6_sellook.h"
#include "mm6_lang.h"
#include "mm6_words.h"
#include "mm6_select.h"
#include "mm6_keep.h"
#include "mm6_music.h"
#include "mm6_music7.h"
#include "mm6_music9.h"
#include "mm6_music10.h"
#include "mm6_shop.h"
#include "cyc_core.h"
#include "cyc_mod.h"
#include "cyc_ring.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
enum { M_FC = 0xFC, PAL = 0x0360, PAL_DIRTY = 0x46, FADE = 0x48, OAM = 0x0200, NEW = 0x42, COL = 0x04, ROW = 0x05 };
enum { C_NONE, C_PLAY, C_RELEASE, C_OUT };              /* the choice: its effect, the press handed back, MM6's fade */

static struct {
    uint8_t magic[4];
    uint8_t up;                         /* the page whose look is on screen (0 none) */
    uint8_t have6, ctrl6;               /* MM6's pattern memory kept; its PPUCTRL */
    uint8_t choosing, press, cell;      /* C_*, the press held back, the cell chosen */
    uint8_t last_cell, last_page;       /* for the look's move sound */
    uint32_t t, ct;                     /* frames since the page's draw / since the choice */
    SelState st;                        /* what the page shows (the picture is built again from it after a load) */
    char names[9][12];
    uint8_t chr6[0x2000];               /* MM6's select graphics */
} L;
static SelPic s_pic;
SelKeep mm6_selkeep = {-1, 0, UINT32_MAX, 1, {0}};
static int s_menu_top = -1, s_menu_bottom, s_menu_arrow = -1, s_menu_x = 48;
static struct { int16_t x, y; int32_t on; } s_mark[2];              /* on: 1 an outline, 2 the trophy */   /* (mm6_select.c redraws it after a load) */                    /* the look's picture (a pure function of L.st and the ROMs) */
static int s_on;
static int dbg(void) { static int d = -1; if (d < 0) d = getenv("MM6_SELLOOK_DEBUG") != NULL; return d; }

static const SelLook *look_of(int page)
{
    switch (page) {
    case 1: return &mm6_sellook1;
    case 2: return &mm6_sellook2;
    case 3: return &mm6_sellook3;
    case 4: return &mm6_sellook4;
    case 5: return &mm6_sellook5;
    case MM6_MM7_PAGE: return &mm6_sellook7;      /* [MM7] */
    case 9: return &mm6_sellook9;
    case 10: return &mm6_sellook10;               /* [MM10] */
    default: return NULL;
    }
}

/* ---- helpers for the looks ---------------------------------------------------------------------------------- */
void mm6_sellook_text(SelPic *p, int row, int col, const char *s)
{
    int c, mark;
    for (s = mm6_tr(s); (c = mm6_lang_next(&s, &mark)) != 0; ++col) {
        if (col < 0 || col > 31 || row < 0 || row > 29) continue;
        if (c < 128) c = mm6_lang_wide(c, p->font[c] != 0);
        const uint8_t t = c < 128 ? p->font[c] : 0;
        p->nt[row * 32 + col] = c == ' ' || !t ? p->blank : t;
        p->word[row * 32 + col] = (uint16_t)(c < 128 ? 0 : c); p->mark[row * 32 + col] = (uint8_t)mark;
    }
}
void mm6_sellook_text_centred(SelPic *p, int row, int centre, const char *s)
{
    s = mm6_tr(s);
    mm6_sellook_text(p, row, centre - mm6_lang_cells(s, 0) / 2, s);
}
int mm6_sellook_title(SelPic *p, int row, int centre, int page)
{
    char t[16];
    snprintf(t, sizeof t, "MEGA MAN %d", page);
    for (const char *c = mm6_tr(t); *c; ++c) if (*c > ' ' && !p->font[(unsigned char)*c]) return 0;
    mm6_sellook_text_centred(p, row, centre, t);
    return 1;
}

/* ---- sounds: each game's own --------------------------------------------------------------------------------- */
static void sfx(int page, uint8_t id)
{
    if (!id) return;
    switch (page) {
    case 1: mm6_music_mm1_scene(id); break;
    case 2: mm6_music_mm2(id); break;
    case 3: mm6_music_mm3_scene(id); break;
    case 4: mm6_music_mm4_scene(id); break;
    case 5: mm6_music_mm5_scene(id); break;
    case MM6_MM7_PAGE: (void)mm6_music7_sfx(id - 1); break;   /* [MM7] (its effects count from 0) */
    case 9: (void)mm6_music9_sfx(id); break;
    case 10: if (!mm6_music10_sfx(id)) (void)mm6_music9_sfx(id == SE10_CURSOR ? SE9_CURSOR : SE9_SELECT); break;   /* ([MM10] MM9's stand in without MM10's) */
    default: break;
    }
}

static void arrow_tile(uint8_t *chr, uint8_t tile, int left);
static void mark_tiles(uint8_t *chr, uint8_t tile);

/* ---- the picture --------------------------------------------------------------------------------------------- */
static int build(const SelState *s)
{
    const SelLook *lk = look_of(s->page);
    if (!lk || !lk->build) return 0;
    memset(&s_pic, 0, sizeof s_pic);
    if (!lk->build(&s_pic, s)) return 0;
    uint8_t letter[256] = {0};
    for (int c = 'A'; c <= 'Z'; ++c) if (s_pic.font[c]) letter[s_pic.font[c]] = (uint8_t)c;
    mm6_words_names(s_pic.nt, 3, 30, letter, s_pic.blank, s_pic.word, s_pic.mark);
    if (s_pic.arrow_tile) { arrow_tile(s_pic.chr, s_pic.arrow_tile, 1); arrow_tile(s_pic.chr, (uint8_t)(s_pic.arrow_tile + 1), 0); }
    if (s_pic.mark_tile) mark_tiles(s_pic.chr, s_pic.mark_tile);
    const char *dump = getenv("MM6_SELLOOK_DUMP");      /* QA: the picture (CHR, nametable, colours) to DIR/lookN.bin */
    if (dump && *dump) {
        char path[512];
        snprintf(path, sizeof path, "%s/look%d.bin", dump, s->page);
        FILE *f = fopen(path, "wb");
        if (f) { fwrite(s_pic.chr, 1, sizeof s_pic.chr, f); fwrite(s_pic.nt, 1, sizeof s_pic.nt, f); fwrite(s_pic.pal, 1, sizeof s_pic.pal, f); fclose(f); }
    }
    return 1;
}
static void words(void)                                 /* the picture's letters without tiles */
{
    const unsigned table = s_pic.ctrl & 0x10 ? 0x1000u : 0u;
    const int ink = mm6_words_ink(s_pic.chr + table + s_pic.font['A'] * 16u, s_pic.chr + table + s_pic.blank * 16u);
    mm6_words_wipe(0, 0x3C0);
    for (int i = 0; i < 0x3C0; ++i) if (s_pic.word[i]) mm6_words_letter(i, s_pic.word[i], s_pic.mark[i], s_pic.nt[i], ink);
}
static void upload(void)
{
    for (unsigned a = 0; a < 0x2000; ++a) cyc_mod_chr_poke((uint16_t)a, s_pic.chr[a]);
    cyc_mod_ciram_upload(0, s_pic.nt, sizeof s_pic.nt);
    words();
    for (int i = 0; i < 32; ++i) W(PAL + i, s_pic.pal[i]);
    W(PAL_DIRTY, 1);
}
static void give_back(const uint8_t *mm6_nt, const uint8_t *mm6_pal)
{
    if (L.have6) for (unsigned a = 0; a < 0x2000; ++a) cyc_mod_chr_poke((uint16_t)a, L.chr6[a]);
    if (mm6_nt) { cyc_mod_ciram_upload(0, mm6_nt, 0x400); mm6_words_wipe(0, 0x3C0); }
    if (mm6_pal) { for (int i = 0; i < 32; ++i) W(PAL + i, mm6_pal[i]); W(PAL_DIRTY, 1); }
    W(M_FC, (R(M_FC) & ~0x18) | (L.ctrl6 & 0x18));
    if (dbg()) fprintf(stderr, "[sellook] frame %u: MM6's graphics back\n", (unsigned)cyc_ring_frame);
}

int mm6_sellook_draw(int page, const SelState *s, const uint8_t *mm6_nt, const uint8_t *mm6_pal)
{
    if (s_on && !cyc_mod_isolated() && L.have6 && look_of(page)) {
        L.st = *s;
        for (int c = 0; c < 9; ++c) {
            snprintf(L.names[c], sizeof L.names[c], "%s", s->name[c] ? s->name[c] : "");
            L.st.name[c] = L.names[c];
        }
        if (build(&L.st)) {
            upload();
            if (L.up != page) { L.t = 0; L.last_cell = 0xFF; }
            L.up = (uint8_t)page;
            L.last_page = (uint8_t)page;
            if (dbg()) fprintf(stderr, "[sellook] frame %u: page %d in its own look\n", (unsigned)cyc_ring_frame, page);
            return 1;
        }
    }
    if (L.up) { give_back(mm6_nt, mm6_pal); L.up = 0; }
    return 0;
}
int mm6_sellook_up(void) { return s_on && L.up; }
int mm6_sellook_page(void) { return mm6_sellook_up() ? L.up : 0; }

void mm6_sellook_snapshot(void)
{
    if (L.up) return;                                   /* (MM6's are kept already) */
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    if (!chr || len < sizeof L.chr6) return;
    memcpy(L.chr6, chr, sizeof L.chr6);
    L.ctrl6 = R(M_FC);
    L.have6 = 1;
}
void mm6_sellook_ready(void)
{
    mm6_sellook_menu(-1, 0, 0, -1);
    if (L.up && L.have6) {                              /* a look is up (Proto Man's SELECT redraws the select): MM6 loads only
                                                           part of its graphics again, the rest must be its own, not the look's */
        for (unsigned a = 0; a < 0x2000; ++a) cyc_mod_chr_poke((uint16_t)a, L.chr6[a]);
        W(M_FC, (R(M_FC) & ~0x18) | (L.ctrl6 & 0x18));
    }
    L.up = 0; L.have6 = 0; L.choosing = C_NONE;         /* MM6 builds its select again: its graphics are loaded anew */
}

/* ---- the choice ---------------------------------------------------------------------------------------------- */
int mm6_sellook_choose(uint8_t press)
{
    if (!mm6_sellook_up() || L.choosing != C_NONE) return 0;
    const SelLook *lk = look_of(L.up);
    L.press = press; L.cell = (uint8_t)(R(ROW) * 3 + R(COL)); L.ct = 0;
    L.choosing = lk && lk->choose ? C_PLAY : C_RELEASE;
    if (lk) sfx(L.up, lk->choose_sfx);
    if (dbg()) fprintf(stderr, "[sellook] frame %u: cell %d chosen, MM%d's effect\n", (unsigned)cyc_ring_frame, L.cell, L.up);
    return 1;
}
int mm6_sellook_input(uint8_t *press)
{
    if (!mm6_sellook_up()) return 0;
    if (L.choosing == C_PLAY) { *press = 0; return 1; }
    if (L.choosing == C_RELEASE) {
        *press = L.press; L.choosing = C_OUT;
        if (dbg()) fprintf(stderr, "[sellook] frame %u: the press handed to MM6\n", (unsigned)cyc_ring_frame);
        return 1;
    }
    if (L.choosing == C_OUT) { *press = 0; return 1; }
    return 0;
}

/* ---- the centre cell ----------------------------------------------------------------------------------------- */
int mm6_sellook_icon_spot(int *x, int *y)
{
    if (!mm6_sellook_up()) return 0;
    *x = s_pic.icon_x; *y = s_pic.icon_y;
    return 1;
}
int mm6_sellook_level(void)
{
    const int f = R(FADE) >> 4;
    return f >= 4 ? 0 : 4 - f;
}
uint8_t mm6_sellook_black(void) { return mm6_sellook_up() ? s_pic.black : 0; }
uint8_t mm6_sellook_font(char c)
{
    if (!mm6_sellook_up() || (unsigned char)c >= 128) return 0;
    return c == ' ' ? s_pic.blank : s_pic.font[(unsigned char)c];
}
void mm6_sellook_menu(int top, int bottom, int arrow_x, int arrow_y)
{
    s_menu_top = top; s_menu_bottom = bottom; s_menu_x = arrow_x; s_menu_arrow = arrow_y;
    if (top < 0) memset(s_mark, 0, sizeof s_mark);
}
void mm6_sellook_menu_mark(int i, int x, int y, int done)
{
    if (!s_mark[i].on && s_pic.mark_tile) {              /* the menu opens: a state from before the marks came without their tiles and colours */
        const unsigned at = (s_pic.ctrl & 0x08 ? 0x1000u : 0u) + s_pic.mark_tile * 16u;
        for (unsigned b = at; b < at + 6 * 16; ++b) cyc_mod_chr_poke((uint16_t)b, s_pic.chr[b]);
        for (int c = 0x11 + 4 * s_pic.mark_attr; c < 0x14 + 4 * s_pic.mark_attr; ++c) W(PAL + c, s_pic.pal[c]);
        W(PAL_DIRTY, 1);
    }
    s_mark[i].x = (int16_t)x; s_mark[i].y = (int16_t)y; s_mark[i].on = done ? 2 : 1;
}
/* MM1's empty cells: the cursor MM6 moved onto one goes on the same way, or back to where it came from */
static int skip_empty(const SelLook *lk, int cell)
{
    if (cell < 0 || cell > 8 || !(lk->empty >> cell & 1)) return cell;
    if (L.last_cell > 8) { W(ROW, 1); W(COL, 1); return 4; }   /* (the page just came: the centre) */
    const int r = cell / 3, c = cell % 3, lr = L.last_cell / 3, lc = L.last_cell % 3;
    int to = L.last_cell;
    const int dc = c - lc, dr = r - lr;
    if (dc && !dr) { const int nc = c + dc; if (nc >= 0 && nc <= 2 && !(lk->empty >> (r * 3 + nc) & 1)) to = r * 3 + nc; }
    else if (dr && !dc) { const int nr = (r + dr + 3) % 3; if (!(lk->empty >> (nr * 3 + c) & 1)) to = nr * 3 + c; }
    W(ROW, to / 3); W(COL, to % 3);
    return to;
}
int mm6_sellook_mute(uint8_t id) { return mm6_sellook_up() && (id == 0x32 || id == 0x38 || id == 0x33); }

/* ---- every frame --------------------------------------------------------------------------------------------- */
static void arrow_tile(uint8_t *chr, uint8_t tile, int left)   /* as mm6_select.c's: an arrow with a shadow down-right */
{
    static const uint8_t k_right[8] = {0x40, 0x60, 0x70, 0x78, 0x70, 0x60, 0x40, 0x00};
    uint8_t w[8];
    for (int r = 0; r < 8; ++r) {
        w[r] = k_right[r];
        if (left) { uint8_t m = 0; for (int b = 0; b < 8; ++b) if (k_right[r] >> b & 1) m |= (uint8_t)(0x80 >> b); w[r] = (uint8_t)(m >> 1); }
    }
    const unsigned base = (s_pic.ctrl & 0x08 ? 0x1000u : 0u) + tile * 16u;
    const int fg = s_pic.arrow_fg ? s_pic.arrow_fg : 2, sh = s_pic.arrow_shadow;
    for (int r = 0; r < 8; ++r) {
        const uint8_t shadow = sh ? (uint8_t)((r ? w[r - 1] >> 1 : 0) & ~w[r]) : 0;
        uint8_t lo = 0, hi = 0;
        if (fg & 1) lo |= w[r];
        if (fg & 2) hi |= w[r];
        if (sh & 1) lo |= shadow;
        if (sh & 2) hi |= shadow;
        chr[base + r] = lo; chr[base + 8 + r] = hi;
    }
}
/* a trophy, and its outline (one half of it: the other is the same turned over), from `tile` on: 6 sprite tiles */
static void mark_tiles(uint8_t *chr, uint8_t tile)
{
    static const char *const k_cup[16] = {
        "................", "...3333333333...", "...3122222223...", ".33312222222333.",
        ".3.3122222223.3.", ".3.3122222223.3.", ".33312222222333.", "...3122222223...",
        "....31222223....", ".....322223.....", "......3223......", "......3223......",
        ".....312223.....", "....31222223....", "....33333333....", "................"};
    static const char *const k_empty[16] = {
        "................", "...3333333333...", "...3........3...", ".333........333.",
        ".3.3........3.3.", ".3.3........3.3.", ".333........333.", "...3........3...",
        "....3......3....", ".....3....3.....", "......3..3......", "......3..3......",
        ".....3....3.....", "....3......3....", "....33333333....", "................"};
    const unsigned base = (s_pic.ctrl & 0x08 ? 0x1000u : 0u) + tile * 16u;
    for (int t = 0; t < 6; ++t)
        for (int y = 0; y < 8; ++y) {
            const char *row = (t < 4 ? k_cup : k_empty)[(t < 4 ? t / 2 : t - 4) * 8 + y] + (t < 4 ? t % 2 * 8 : 0);
            uint8_t lo = 0, hi = 0;
            for (int x = 0; x < 8; ++x) { const int c = row[x] == '.' ? 0 : row[x] - '0'; lo = (uint8_t)(lo << 1 | (c & 1)); hi = (uint8_t)(hi << 1 | c >> 1); }
            chr[base + 16u * (unsigned)t + (unsigned)y] = lo; chr[base + 16u * (unsigned)t + 8u + (unsigned)y] = hi;
        }
}
static int marks(uint8_t *oam, int n)
{
    for (int i = 0; i < 2; ++i) {
        if (!s_mark[i].on || !s_pic.mark_tile || n > 58) continue;
        for (int q = 0; q < 4; ++q) {
            uint8_t *o = oam + 4 * n++;
            o[0] = (uint8_t)(s_mark[i].y + q / 2 * 8 - 1); o[3] = (uint8_t)(s_mark[i].x + q % 2 * 8);
            o[1] = (uint8_t)(s_pic.mark_tile + (s_mark[i].on == 2 ? q : 4 + q / 2));
            o[2] = (uint8_t)(s_pic.mark_attr | (s_mark[i].on == 1 && q % 2 ? 0x40 : 0));
        }
    }
    return n;
}
void mm6_sellook_frame_end(void)
{
    if (!mm6_sellook_up() || cyc_mod_isolated() || mm6_shop_is_open()) return;
    const SelLook *lk = look_of(L.up);
    if (!lk) return;
    if (mm6_select_icon()) s_pic.dirty = 1;               /* MM6 put Mr. X's icon into this page's centre */
    uint8_t oam[256], pal[32];
    memset(oam, 0xF8, sizeof oam);
    memcpy(pal, s_pic.pal, sizeof pal);
    int cell = R(ROW) * 3 + R(COL);
    if (L.choosing == C_NONE) cell = skip_empty(lk, cell);
    int n = 0;
    if (L.choosing == C_PLAY || L.choosing == C_OUT) {
        if (lk->choose && L.choosing == C_PLAY) {
            if (!lk->choose(&s_pic, &L.st, L.cell, L.ct, oam, &n, pal)) L.choosing = C_RELEASE;
        } else if (lk->choose) (void)lk->choose(&s_pic, &L.st, L.cell, L.ct, oam, &n, pal);   /* (its last picture) */
        if (L.choosing != C_OUT) L.ct++;
        if (s_pic.dirty) { cyc_mod_ciram_upload(0, s_pic.nt, sizeof s_pic.nt); s_pic.dirty = 0; }
    } else {
        n = lk->sprites ? lk->sprites(&s_pic, &L.st, cell >= 0 && cell < 9 ? cell : -1, L.t, oam, pal) : 0;
        if (n > 62) n = 62;
        if (s_pic.dirty) { cyc_mod_ciram_upload(0, s_pic.nt, sizeof s_pic.nt); s_pic.dirty = 0; }
        if (s_menu_top >= 0) {                           /* the version menu's box: nothing of the page over it */
            int k = 0;
            for (int i = 0; i < n; ++i) {
                const int y = oam[4 * i];
                if (y > s_menu_top - 9 && y < s_menu_bottom) continue;
                memmove(oam + 4 * k++, oam + 4 * i, 4);
            }
            n = k;
            for (int i = n; i < 64; ++i) oam[4 * i] = 0xF8;
            if (s_menu_arrow >= 0 && s_pic.arrow_tile && n < 62) {
                uint8_t *o = oam + 4 * n++;
                o[0] = (uint8_t)(s_menu_arrow - 1); o[1] = (uint8_t)(s_pic.arrow_tile + 1); o[2] = s_pic.arrow_attr; o[3] = (uint8_t)(s_menu_x + (R(0xF3) >> 4 & 1));
            }
            n = marks(oam, n);
        }
        if (L.choosing == C_NONE && L.t && cell != L.last_cell && L.up == L.last_page) sfx(L.up, lk->move_sfx);
        if (s_pic.arrow_tile) {                          /* the page arrows (the pages wrap: both always) */
            const int nudge = (R(0xF3) >> 4) & 1;
            const uint8_t y = (uint8_t)((s_pic.arrow_y ? s_pic.arrow_y : 16) - 1);
            uint8_t *o = oam + 4 * n;
            o[0] = y; o[1] = s_pic.arrow_tile; o[2] = s_pic.arrow_attr; o[3] = (uint8_t)(64 - nudge);
            o[4] = y; o[5] = (uint8_t)(s_pic.arrow_tile + 1); o[6] = s_pic.arrow_attr; o[7] = (uint8_t)(184 + nudge);
            n += 2;
        }
    }
    L.last_cell = (uint8_t)cell; L.last_page = L.up;
    for (int i = 0; i < 256; ++i) W(OAM + i, oam[i]);
    int dirty = 0;
    for (int i = 0; i < 32; ++i) if (R(PAL + i) != pal[i]) { W(PAL + i, pal[i]); dirty = 1; }
    if (dirty) W(PAL_DIRTY, 1);
    W(M_FC, (R(M_FC) & ~0x18) | (s_pic.ctrl & 0x18));
    L.t++;
    if (L.choosing == C_OUT && R(FADE) >= 0x40) {        /* MM6's fade-out is black: the next screen is MM6's */
        if (L.have6) for (unsigned a = 0; a < 0x2000; ++a) cyc_mod_chr_poke((uint16_t)a, L.chr6[a]);   /* (its graphics, should it not load its own) */
        W(M_FC, (R(M_FC) & ~0x18) | (L.ctrl6 & 0x18));
        L.up = 0; L.choosing = C_NONE;
        if (dbg()) fprintf(stderr, "[sellook] frame %u: the select is over\n", (unsigned)cyc_ring_frame);
    }
}

/* ---- savestate ----------------------------------------------------------------------------------------------- */
static int ss_get(uint8_t *out, int cap)
{
    if (cap < (int)sizeof L) return -1;
    memcpy(L.magic, "M6LK", 4);
    static __typeof__(L) w;                            /* without st.name: they are addresses, other ones in every process, */
    w = L; memset(w.st.name, 0, sizeof w.st.name);     /* and an online match compares the states (ss_set sets them again) */
    memcpy(out, &w, sizeof w);
    return (int)sizeof w;
}
static int ss_valid(const uint8_t *in, int len) { return !len || (len == (int)sizeof L && !memcmp(in, "M6LK", 4)); }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    memset(&L, 0, sizeof L);
    if (!len) return 1;
    memcpy(&L, in, sizeof L);
    for (int c = 0; c < 9; ++c) L.st.name[c] = L.names[c];
    const SelKeep k = mm6_selkeep;                     /* (its record may have been loaded before this one) */
    if (L.up && !build(&L.st)) L.up = 0;               /* (the PPU holds the picture already) */
    mm6_selkeep = k;
    return 1;
}

void mm6_sellook_enable(int on)
{
    s_on = on && !(getenv("MM6_SELLOOK_OFF") && *getenv("MM6_SELLOOK_OFF"));
    if (!s_on) memset(&L, 0, sizeof L);
}
void mm6_sellook_register(void)
{
    MM6_KEEP("sellook", mm6_selkeep);
    MM6_KEEP("sellook.menu-top", s_menu_top); MM6_KEEP("sellook.menu-bottom", s_menu_bottom); MM6_KEEP("sellook.menu-arrow", s_menu_arrow);
    MM6_KEEP("sellook.menu-x", s_menu_x); MM6_KEEP("sellook.menu-marks", s_mark);
    nes_mod_register_savestate_hook("mm6.sellook", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.sellook", ss_valid);
}
