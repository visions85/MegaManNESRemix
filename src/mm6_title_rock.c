/* [ROCK] The ROCKMAN titles. All pictures come from the player's own six Japanese games (mm6_lang.c finds them): mm6_title_rock_data.h only
 * says where in them a title's cells lie.
 *
 * The logo is the same drawing in Rockman 2-6. The number covers its N in all but Rockman 3, so the N's right side comes from there. The
 * number itself is cut away along the subtitle. With an English one the wedge is Rockman 5's: his subtitle stands clear of it. */
#include "mm6_title_rock.h"
#include "mm6_title_rock_data.h"
#include "mm6_lang.h"
#include "mm6_versions.h"
#include "mm6_scene9_int.h"
#include "cyc_mod.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { H = MM6_ROCK_ROWS * 8, LOGO_COL = 2, N_X = 176, N_Y = 24, SUB_Y = 37, SUB_RIGHT = 200 };   /* y from row 6 on */
typedef uint8_t Pic[H][256];

static const uint8_t *rom(int game)                          /* its data behind the header; NULL not there */
{
    static uint8_t *s_data[7];
    static char s_of[7][64];                                 /* (which file it was: the tail of its path) */
    static size_t s_size[7];
    static const uint32_t k_least[7] = {0, 0x20000, 0x40000, 0x60000, 0x60000, 0x80000, 0x80000};
    const char *path = mm6_lang_rom(game);
    if (!path) return NULL;
    const size_t len = strlen(path);
    const char *tail = path + (len > 63 ? len - 63 : 0);
    if (!s_data[game] || strcmp(tail, s_of[game])) {
        free(s_data[game]);
        s_data[game] = mm6_rom_read(path, &s_size[game], NULL);
        snprintf(s_of[game], sizeof s_of[game], "%s", tail);
    }
    return s_data[game] && s_size[game] >= k_least[game] + 16 ? s_data[game] + 16 : NULL;
}
const uint8_t *mm6_rock_rom(int game) { return game >= 1 && game <= 6 ? rom(game) : NULL; }
int mm6_rock_on(void) { return mm6_lang_rockman(); }

/* ---- words ---- */
static int mm6_rock_line(int x, int y) { return x < 0 || y < 0 || x >= FAMI_W || y >= FAMI_H ? 0 : k_fami[y][x / 4] >> (x % 4 * 2) & 3; }
/* The subtitle in English, as issue 76 gives it. up: the line above it, for the two that are too long for one (0: this game has none) */
enum { SUB_LINE = 9 };
static int mm6_rock_subtitle(int game, int up, uint8_t dots[8][256])
{
    static const struct { int game; const char *s, *up; } k_sub[] = {
        {2, "THE MYSTERY OF DR. WILY", ""}, {3, "THE END OF DR. WILY!?", ""}, {4, "A NEW AMBITION!!", ""}, {5, "BLUES' TRAP!?", ""},
        {6, "BATTLE IN HISTORY!!", "THE GREATEST"}, {7, "FATEFUL SHOWDOWN!", ""}, {9, "REVIVAL OF AMBITION!!", ""}, {10, "OUTER SPACE!!", "THREAT FROM"}};
    static const char k_mark[] = ".- ?!  ':,";                /* Mega Man 6's letters, from $25 */
    size_t size = 0;
    const uint8_t *prg = cyc_mod_prg_data(&size);
    int x = 0;
    memset(dots, 0, 8 * 256);
    if (!prg || size < 0x21400u) return 0;
    for (size_t i = 0; i < sizeof k_sub / sizeof *k_sub; ++i) {
        if (k_sub[i].game != game) continue;
        for (const char *s = up ? k_sub[i].up : k_sub[i].s; *s && x < 248; ++s, x += 8) {      /* a cell each: letters that come again are the same tiles */
            const char *m = strchr(k_mark, *s);
            const uint8_t *g = prg + 0x21000u + (unsigned)(*s >= 'A' && *s <= 'Z' ? 0x0B + *s - 'A' : m ? 0x25 + (int)(m - k_mark) : 0) * 16u;
            if (*s == ' ') continue;
            for (int y = 0; y < 8; ++y) for (int u = 0; u < 8; ++u) dots[y][x + u] = (g[y] | g[8 + y]) >> (7 - u) & 1;
        }
    }
    return x;
}

/* ---- Rockman 2-6 ---- */
static const struct { const RockRun *run; int n; } k_run[7] = {
#define RUNS(g) [g] = {k_rock##g, sizeof k_rock##g / sizeof *k_rock##g}
    RUNS(2), RUNS(3), RUNS(4), RUNS(5), RUNS(6)
};
static int cells(int game, Pic p)
{
    const uint8_t *d = rom(game);
    memset(p, 0, sizeof(Pic));
    if (!d) return 0;
    for (int i = 0; i < k_run[game].n; ++i) {
        const RockRun *r = &k_run[game].run[i];
        for (int k = 0; k < r->n * 64; ++k) {
            const uint8_t *t = d + r->at + k / 64 * 16;
            const int u = k & 7, v = k >> 3 & 7;
            p[(r->row - MM6_ROCK_ROW) * 8 + v][(LOGO_COL + r->col + k / 64) * 8 + u] = (uint8_t)((t[v] >> (7 - u) & 1) | (t[8 + v] >> (7 - u) & 1) << 1);
        }
    }
    return 1;
}
static int picture(int game, int line_x, int line_y, Pic out)
{
    static const uint8_t k_end[7] = {0, 0, 180, 186, 191, 194, 195};   /* where the subtitle ends and the number begins */
    static Pic own, third;
    const int japanese = mm6_lang() == MM6_LANG_JAPANESE;
    if (!cells(japanese ? game : 5, own) || !cells(3, third)) return 0;
    memset(out, 0, sizeof(Pic));
    for (int y = 0; y < 48; ++y) {
        const int end = y < N_Y ? N_X : game == 4 && y < 30 ? 178 : k_end[game];
        for (int x = 0; x < end; ++x) {
            if (!own[y][x]) continue;
            if (y < 31 || x < 96) out[y][x] = own[y][x];      /* the logo and its wedge */
            else if (japanese) out[game == 5 ? y - 3 : y][x] = own[y][x];   /* (Rockman 5's stands lower: clear of the line below) */
        }
        if (y >= N_Y) continue;
        int e = 199 - y / 4;
        while (e >= N_X && (third[y][e] == 0 || third[y][e] == 3)) --e;
        for (int x = N_X; x <= e; ++x) out[y][x] = third[y][x];
    }
    for (int up = 1; up >= 0 && !japanese; --up) {
        uint8_t s[8][256];
        const int w = mm6_rock_subtitle(game, up, s);
        for (int pass = 0; pass < 2; ++pass)                  /* over the wedge's tip, with a dark edge there */
            for (int y = 0; y < 8; ++y) for (int x = 0; x < w; ++x) {
                uint8_t *at = &out[SUB_Y - up * SUB_LINE + y][SUB_RIGHT - w + x];
                if (!s[y][x]) continue;
                if (pass) *at = 1; else for (int d = 0; d < 9; ++d) at[(d / 3 - 1) * 256 + d % 3 - 1] = 0;
            }
    }
    for (int y = 0; y < FAMI_H; ++y) for (int x = 0; x < FAMI_W; ++x) if (mm6_rock_line(x, y)) out[line_y + y][line_x + x] = (uint8_t)mm6_rock_line(x, y);
    return 1;
}
const Mm6Rock *mm6_rock_title(int game, const uint8_t used[256], uint8_t blank)
{
    static const uint8_t k_pal[7][9] = {{0}, {0},
        {0x11, 0x2C, 0x15, 0x30, 0x2C, 0x15, 0x15, 0x20, 0x06}, {0x11, 0x2C, 0x16, 0x20, 0x2C, 0x16, 0x16, 0x20, 0x06}, {0x11, 0x2C, 0x16, 0x20, 0x2C, 0x16, 0x26, 0x20, 0x16},
        {0x11, 0x21, 0x16, 0x30, 0x21, 0x16, 0x26, 0x20, 0x16}, {0x11, 0x21, 0x16, 0x30, 0x21, 0x16, 0x26, 0x20, 0x16}};   /* each game's own; the last three: NES REMIX's */
    static Mm6Rock s_rock;
    static uint8_t s_used[256];
    static int s_game, s_lang, s_blank;
    static Pic pic;
    if (game < 2 || game > 6 || !mm6_rock_on()) return NULL;
    if (s_game == game && s_lang == mm6_lang() && s_blank == blank && !memcmp(s_used, used, 256)) return &s_rock;
    s_game = 0;
    static const uint8_t k_line[][2] = {{29, 49}, {29, 48}, {28, 48}, {30, 48}, {27, 48}, {31, 48}, {26, 48}, {25, 48}, {24, 48}};   /* where the last line may stand: as many of its tiles alike as it takes */
    unsigned at = 0;
again:
    if (!picture(game, k_line[at][0], k_line[at][1], pic)) { fprintf(stderr, "[rock] Rockman %d's title cannot be read\n", game); return NULL; }
    memset(&s_rock, 0, sizeof s_rock);
    memset(s_rock.nt, blank, sizeof s_rock.nt);
    int next = 0;
    for (int r = 0; r < MM6_ROCK_ROWS; ++r) for (int c = 0; c < 32; ++c) {
        uint8_t t[16] = {0}, any = 0;
        for (int y = 0; y < 8; ++y) for (int x = 0; x < 8; ++x) {
            const int v = pic[r * 8 + y][c * 8 + x];
            any |= (uint8_t)v;
            t[y] |= (uint8_t)((v & 1) << (7 - x)); t[8 + y] |= (uint8_t)((v >> 1) << (7 - x));
        }
        if (!any) continue;
        int k = 0;
        while (k < s_rock.n && memcmp(s_rock.chr[k], t, 16)) ++k;
        if (k == s_rock.n) {
            while (next < 256 && (used[next] || next == blank)) ++next;
            if (next == 256 && ++at < sizeof k_line / sizeof *k_line) goto again;
            if (next == 256) { fprintf(stderr, "[rock] Rockman %d's title: no room for its tiles\n", game); return NULL; }
            memcpy(s_rock.chr[k], t, 16);
            s_rock.tile[k] = (uint8_t)next++;
            ++s_rock.n;
        }
        s_rock.nt[r][c] = s_rock.tile[k];
    }
    memcpy(s_rock.a, k_pal[game], 3); memcpy(s_rock.b, k_pal[game] + 3, 3); memcpy(s_rock.c, k_pal[game] + 6, 3);
    s_game = game; s_lang = mm6_lang(); s_blank = blank;
    memcpy(s_used, used, 256);
    if (getenv("MM6_TITLE_DEBUG")) fprintf(stderr, "[rock] Rockman %d: %d tiles\n", game, s_rock.n);
    return &s_rock;
}
uint8_t mm6_rock_attr(unsigned at, uint8_t old, const uint8_t pal[3])
{
    const unsigned row = at / 8;
    if (row == 1) return (uint8_t)((old & 0x0F) | pal[0] * 0x50);
    if (row == 2) return (uint8_t)(pal[1] * 0x55);
    if (row == 3) return (uint8_t)((old & 0xF0) | pal[2] * 0x05);
    return old;
}

const Mm6Rock *mm6_rock_draw(int game, const uint8_t *nt, uint8_t blank, void (*write)(uint16_t at, uint8_t v), const uint8_t pal[3], int words, int to)
{
    static const uint8_t k_keep[7][2] = {{0}, {0}, {0xA0, 0xFF}, {0x0A, 0x24}, {0x01, 0x23}, {0x01, 0x29}, {0, 0}};   /* the menu's letters (Mega Man 6's stand there by now, and every tile counts) */
    uint8_t used[256] = {0};
#define NUMBER(r, c) ((r) < 18 && (c) >= 12 && (c) < 20)
    if (game < 2 || game > 6 || !nt) return NULL;
    for (int t = k_keep[game][0]; t <= k_keep[game][1]; ++t) used[t] = 1;
    for (int r = MM6_ROCK_ROW + MM6_ROCK_ROWS; r < 30; ++r) for (int c = 0; c < 32; ++c) if (!NUMBER(r, c)) used[nt[r * 32 + c]] = 1;
    const Mm6Rock *k = mm6_rock_title(game, used, blank);
    if (!k) return NULL;
    uint8_t attr[64];
    memcpy(attr, nt + 0x3C0, 64);                            /* (write changes it under us) */
    for (int i = 0; i < k->n; ++i) for (int b = 0; b < 16; ++b) write((uint16_t)((game == 2 ? 0x1000 : 0) + k->tile[i] * 16 + b), k->chr[i][b]);
    for (int r = 0; r < 18; ++r) for (int c = 0; c < 32; ++c) {
        const int in = r - MM6_ROCK_ROW;
        if (in >= 0 && in < MM6_ROCK_ROWS) write((uint16_t)(0x2000 + r * 32 + c), k->nt[in][c]);
        else if (in < 0 || NUMBER(r, c)) write((uint16_t)(0x2000 + r * 32 + c), blank);
    }
#undef NUMBER
    for (unsigned a = 0; a < 64; ++a) {
        uint8_t v = mm6_rock_attr(a, attr[a], pal);
        if (words >= 0 && a >= 24) for (int s = a < 32 ? 4 : 0; s < 8; s += 2) if ((v >> s & 3) == words) v = (uint8_t)((v & ~(3 << s)) | to << s);
        if (v != attr[a]) write((uint16_t)(0x23C0 + a), v);
    }
    return k;
}

/* ---- Rockman 7, 9 and 10 ---- lines and columns as in their files */
typedef struct { uint8_t until, x; } Cut;                    /* from column x on black, down to line until */
typedef struct { uint8_t up, line_x, line_y, sub_y, right, fill0, fill1, left, edge, slope; const Cut *cut; } Look;   /* fill: the wedge's lines under the Japanese subtitle, right to edge - slope/2 a line */
static const Cut k_cut7[] = {{40, 188}, {48, 199}, {49, 216}, {50, 213}, {51, 208}, {52, 203}, {84, 199}, {0, 0}},
    k_cut9[] = {{32, 200}, {33, 210}, {34, 207}, {35, 204}, {36, 201}, {46, 201}, {72, 196}, {0, 0}},
    k_cut10[] = {{35, 150}, {41, 183}, {42, 198}, {43, 192}, {44, 188}, {45, 182}, {48, 179}, {52, 178}, {53, 170}, {56, 169}, {62, 167}, {68, 165}, {72, 163}, {0, 0}};
static const Look *look(int game)
{
    static const Look k7 = {12, 31, 74, 74, 200, 68, 84, 70, 112, 12, k_cut7}, k9 = {14, 25, 57, 61, 194, 51, 66, 0, 0, 0, k_cut9}, k10 = {20, 13, 56, 67, 176, 60, 72, 35, 99, 11, k_cut10};
    return game == 7 ? &k7 : game == 9 ? &k9 : &k10;
}
int mm6_rock_up(int game) { return look(game)->up; }
void mm6_rock_finish(int game, int dx, int line_dx, const uint16_t ink[4], uint16_t wedge, uint16_t white)
{
    const Look *k = look(game);
    for (int y = 0, i = 0; k->cut[i].until; ++i) { mm6_s9_black(k->cut[i].x + dx, y - k->up, 256 + (dx < 0 ? dx : 0), k->cut[i].until - k->up); y = k->cut[i].until; }
    if (mm6_lang() != MM6_LANG_JAPANESE) {
        static uint8_t s[8][256];
        const uint16_t c[4] = {0, 0, 0, white};
        if (k->left) for (int y = k->fill0; y < k->fill1; ++y) {   /* the Japanese one lay on the wedge */
            const int e = k->edge - (y - k->fill0) * k->slope / 2;
            if (e > k->left) mm6_s9_fill(k->left + (game == 10 ? y - 62 : 0) + dx, y - k->up, e + dx, y - k->up + 1, wedge);
            mm6_s9_black((e > k->left ? e : game == 10 ? 0 : k->left) + dx, y - k->up, 256 + (dx < 0 ? dx : 0), y - k->up + 1);
        }
        for (int up = 1; up >= 0; --up) for (int pass = 0, w = mm6_rock_subtitle(game, up, s); pass < 9; ++pass) for (int x = 0; x < w; x += 8) {
            const int d = (pass + 5) % 9;                    /* the dark edge first, the letters (d 4) last */
            uint8_t t[16];
            for (int y = 0; y < 8; ++y) { t[y] = 0; for (int u = 0; u < 8; ++u) t[y] |= (uint8_t)(s[y][x + u] << (7 - u)); t[8 + y] = d == 4 ? t[y] : 0; }
            mm6_s9_nes_tile(t, k->right - w + x + d % 3 - 1 + dx, k->sub_y - k->up - up * SUB_LINE + d / 3 - 1, c);
        }
    }
    for (int r = 0; r < 2; ++r) for (int x = 0; x < FAMI_W; x += 8) {
        uint8_t t[16] = {0};
        for (int y = 0; y < 8; ++y) for (int u = 0; u < 8; ++u) { const int v = mm6_rock_line(x + u, r * 8 + y); t[y] |= (uint8_t)((v & 1) << (7 - u)); t[8 + y] |= (uint8_t)((v >> 1) << (7 - u)); }
        mm6_s9_nes_tile(t, k->line_x + x + line_dx, k->line_y + r * 8, ink);
    }
}

/* ---- Rockman 1 ---- (its title routine at 7:$F970: bank 4's tables) */
const Mm6Rock1 *mm6_rock1_page(void)
{
    enum { CHR = 0x8D20, PAL = 0x8CD0, ATTR = 0x8EC7, HI = 0x8ECF, LO = 0x8EDF, LEN = 0x8EEF, BAR_LO = 0x8EFF, BAR = 0x8F03, FACE_X = 0x8F07, FACE_Y = 0x8F12,
           BLANK = 0x80, UP = 2, LINE_ROW = 12, X = 68, FIRST = 0xAE };
    static Mm6Rock1 p;
    const uint8_t *d = rom(1);
    if (!d || !mm6_rock_on()) return NULL;
#define B(bank, a) d[(bank) * 0x4000u + ((unsigned)(a) & 0x3FFFu)]
    static uint8_t nt[0x400];
    unsigned a = 0;
    memset(&p, 0, sizeof p);
    for (unsigned r = 0, n = B(4, CHR); r < n; ++r) {
        const uint8_t ref = B(4, CHR + 1 + 2 * r), pages = B(4, CHR + 2 + 2 * r);
        for (unsigned i = 0; i < pages * 256u && a < 0x2000; ++i) p.chr[a++] = B(ref & 3, ((unsigned)(ref & 0xFC) << 6) + i);
    }
    for (unsigned i = 0; i < 32; ++i) p.pal[i] = B(4, PAL + i);
    memset(nt, BLANK, 0x3C0);
    for (unsigned x = 0; x < 64; ++x) nt[0x3C0 + x] = B(4, ATTR + 7 - x / 8);
    uint8_t y = 0;
    for (int x = 15; x >= 0; --x) {                          /* the logo and him: runs of tiles in order */
        unsigned at = ((unsigned)B(4, HI + x) << 8 | B(4, LO + x)) & 0x3FF;
        for (unsigned n = B(4, LEN + x); n && at < 0x3C0; --n) nt[at++] = y++;
        if (y == 0x80) y = 0xDA;
    }
    for (unsigned x = 0; x < 4; ++x) for (unsigned i = 0; i < 11; ++i) nt[(0x200 | B(4, BAR_LO + x)) + i] = B(4, BAR + x);
    /* FAMICOM REMIX under the logo; its colours: orange, white, the wedge's red */
    static const uint8_t k_to[4] = {0, 1, 3, 2};
    unsigned tile = FIRST;
    for (unsigned r = 0; r < 2; ++r) for (unsigned c = X / 8; c <= (X + FAMI_W) / 8; ++c) {
        uint8_t t[16] = {0}, any = 0;
        for (int v = 0; v < 8; ++v) for (int u = 0; u < 8; ++u) {
            const int k = k_to[mm6_rock_line((int)(c * 8) + u - X, (int)(r * 8) + v)];
            any |= (uint8_t)k;
            t[v] |= (uint8_t)((k & 1) << (7 - u)); t[8 + v] |= (uint8_t)((k >> 1) << (7 - u));
        }
        if (!any) continue;
        unsigned k = FIRST;
        while (k < tile && memcmp(p.chr + 0x1000 + k * 16, t, 16)) ++k;
        if (k == tile) { ++tile; if (tile == 0xC8) ++tile; if (k == 0xC8 || k >= 0xDA) return NULL; memcpy(p.chr + 0x1000 + k * 16, t, 16); }
        nt[(LINE_ROW + r) * 32 + c] = (uint8_t)k;
    }
#define QUAD(row, col, v) do { uint8_t *q = &nt[0x3C0 + (row) / 4 * 8 + (col) / 4]; const int s = ((row) & 2) * 2 + ((col) & 2); *q = (uint8_t)((*q & ~(3 << s)) | (v) << s); } while (0)
    for (unsigned c = 0; c < 32; c += 2) QUAD(LINE_ROW, c, 1);
    /* all of it two rows up, or the menu had no room */
    memset(p.nt, BLANK, 0x3C0);
    memcpy(p.nt, nt + UP * 32, (23 - UP) * 32);
    memset(p.nt + 0x3C0, 0xFF, 64);                          /* the words' colours below him */
    memcpy(nt, p.nt, 0x3C0);
    for (unsigned r = 0; r < 22; r += 2) for (unsigned c = 0; c < 32; c += 2) {
        const unsigned from = r + UP, v = nt[0x3C0 + from / 4 * 8 + c / 4] >> ((from & 2) * 2 + (c & 2)) & 3;
        uint8_t *q = &p.nt[0x3C0 + r / 4 * 8 + c / 4];
        const int s = (int)((r & 2) * 2 + (c & 2));
        *q = (uint8_t)((*q & ~(3 << s)) | (int)(v << s));
    }
    for (int i = 0; i < 11; ++i) {                           /* his face: sprites */
        uint8_t *o = p.oam + i * 4;
        o[0] = (uint8_t)(B(4, FACE_Y + i) - UP * 8); o[1] = (uint8_t)i; o[2] = 1; o[3] = B(4, FACE_X + i);
    }
#undef QUAD
#undef B
    return &p;
}
