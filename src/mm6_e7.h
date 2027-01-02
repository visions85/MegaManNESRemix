/* [MM7] Mega Man 7's stages, from Rockman 7 FC (mm6_rm7fc.h): what moves in them. Read several times by mm6_enemies9x.c, as mm6_e10_all.h:
 * E7_ENUM (T_ numbers), E7_ROWS (k_type entries), E7_CASES (which AI a T_ has), E7_CODE. Addresses are rm7fc.exe's; its pictures' x, y are
 * their top left corners, and it runs 60 frames a second as MM6 does. Its Mega Man's y is 19 over MM6's (a 32 px picture, the feet at 31).
 * This file: the machinery, and Burst Man's stage. The others have a file each (mm6_e7_all.h), with the same sections. */
#ifdef E7_ENUM
       T_BTANK7, T_CBOMB7, T_DCANON7, T_GABY7, T_GABY7A, T_PROP7, T_MINE7, T_MINE7A, T_FISH7, T_MET7, T_BBLOCK7, T_KERON7, T_FORCE7, T_FX7, T_CRAB7, T_CSHOT7,
       T_BURST7, T_BWRAP7,
#include "mm6_e7_all.h"
#endif
#ifdef E7_MASTERS                                        /* k_master: just who and where, and the entrance (its colours: k_col7); MM6 steps it once in 4 frames */
    {MM6X_X9_MM7, T_BURST7, 72, 15, {0}, {0}, {0}, {0}, {0}, 0, 7, {{16, 1}, {15, 5}, {0, 12}, {1, 2}, {2, 2}, {3, 1}, {4, 1}}},
#include "mm6_e7_all.h"
#endif
#ifdef E7_MATES
    {MM6X_X9_MM7, T_BWRAP7}, {MM6X_X9_MM7, T_CSHOT7}, {MM6X_X9_MM7, T_FX7},   /* (the crab's shots and its air: without them here it never fired, an F9 report) */
#include "mm6_e7_all.h"
#endif
#ifdef E7_ROWS                                           /* (ids: M7(k_spawn7's number); rows 2 and 3: k_col7) */
    {M7(0x0100u), T_BTANK7, 20, 15, 0, "MM7 tank", 4, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x0200u), T_CBOMB7, 20, 20, 0, "MM7 countdown bomb", 0x7F, 0, 0, {0, 0, 0, 0}, 0, 0, -1, 0},
    {M7(0x0300u), T_DCANON7, 18, 17, 0, "MM7 ceiling cannon", 2, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x0400u), T_GABY7, 16, 12, 0, "MM7 spinning spike", 1, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x0500u), T_GABY7A, 16, 12, 0, "MM7 spinning spike (green)", 1, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x0600u), T_PROP7, 20, 24, 0, "MM7 propeller bomber", 2, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x0700u), T_MINE7, 20, 22, 0, "MM7 floating mine", 3, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x0800u), T_MINE7A, 20, 22, 0, "MM7 floating mine (yellow)", 3, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x0900u), T_FISH7, 22, 17, 0, "MM7 fish", 1, 2, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x0A00u), T_MET7, 18, 18, 0, "MM7 diving Met", 1, 1, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x0B00u), T_BBLOCK7, 16, 16, 0, "MM7 appearing block", 0x7F, 0, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x0C00u), T_KERON7, 22, 26, 0, "MM7 frog", 3, 1, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x0D00u), T_FORCE7, 44, 28, 0, "MM7 somersaulter", 4, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x0E00u), T_FX7, 8, 8, 0, "MM7 splash and bubbles", 0x7F, 0, 0, {0, 0, 0, 0}, 0, 0, -1, 0},
    {M7(0x0F00u), T_CRAB7, 58, 47, 0, "MM7 crab", 54, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x1000u), T_CSHOT7, 28, 28, 0, "MM7 crab's shots", 2, 3, 0, {0, 0, 0, 0}, 0, 0, -1, 0},
    {M7(0x2000u), T_BURST7, 16, 32, 0, "Burst Man", 28, 4, -15, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x2100u), T_BWRAP7, 16, 16, 0, "MM7 Danger Wraps", 28, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
#include "mm6_e7_all.h"
#endif
#ifdef E7_CASES
    case T_BTANK7: return ai_btank7;
    case T_CBOMB7: return ai_cbomb7;
    case T_DCANON7: return ai_dcanon7;
    case T_GABY7: case T_GABY7A: return ai_gaby7;
    case T_PROP7: return ai_prop7;
    case T_MINE7: case T_MINE7A: return ai_mine7;
    case T_FISH7: return ai_fish7;
    case T_MET7: return ai_met7;
    case T_BBLOCK7: return ai_bblock7;
    case T_KERON7: return ai_keron7;
    case T_FORCE7: return ai_force7;
    case T_FX7: return ai_fx7;
    case T_CRAB7: return ai_crab7;
    case T_CSHOT7: return ai_cshot7;
    case T_BURST7: return ai_burst7;
    case T_BWRAP7: return ai_bwrap7;
#include "mm6_e7_all.h"
#endif
#ifdef E7_MAKE
/* ---- the pictures ------------------------------------------------------------
 * A kind's frames, one run of cells after another: the cell's point at the object's place (ox, oy; an enemy's: the middle of its box), and
 * whether it is turned round (the sheets look right, MM6's objects left). `rows` says which NES palettes a picture has, 2: MM6's own
 * (black, white, skin), 4 and 8 the room's two (k_col7); with all three (14) the first is only for what the others have not;
 * 1: these lie on the pictures of the entry before (as many, as large), the two are one run; BLUE7, RED7: instead of the kind's own row the rival's
 * (k_rival7), and they have no say in EXTRA COLOURS: what the row shows is right. */
enum { BLUE7 = 16, RED7 = 32 };
static const struct { uint16_t type; const char *sheet; uint8_t w, h; uint16_t first; uint8_t n, ox, oy, turn, rows; } k_pic7[] = {
    {T_BTANK7, "btank", 48, 48, 0, 6, 24, 22, 1, 12},
    {T_CBOMB7, "cbomb", 32, 32, 0, 24, 16, 16, 0, 2}, {T_CBOMB7, "bomb", 64, 64, 0, 16, 32, 32, 0, 2},
    {T_DCANON7, "dcanon", 32, 32, 0, 4, 16, 9, 0, 12}, {T_DCANON7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_GABY7, "sgabyoru", 32, 16, 0, 4, 16, 10, 1, 12}, {T_GABY7, "kemuri", 8, 8, 0, 3, 4, 4, 1, 2},
    {T_GABY7A, "sgabyoru_a", 32, 16, 0, 4, 16, 10, 1, 12}, {T_GABY7A, "kemuri", 8, 8, 0, 3, 4, 4, 1, 2},
    {T_PROP7, "tpropellern", 32, 32, 0, 8, 16, 17, 1, 12}, {T_PROP7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_MINE7, "cfn24", 32, 32, 0, 4, 16, 16, 0, 12}, {T_MINE7, "bomb", 64, 64, 0, 16, 32, 32, 0, 2},
    {T_MINE7A, "cfn24_a", 32, 32, 0, 4, 16, 16, 0, 12}, {T_MINE7A, "bomb", 64, 64, 0, 16, 32, 32, 0, 2},
    {T_FISH7, "kintotto", 32, 32, 0, 5, 16, 17, 1, 8},
    {T_MET7, "mettoru", 32, 32, 0, 6, 16, 16, 1, 4}, {T_MET7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_BBLOCK7, "bblock", 16, 24, 0, 5, 8, 8, 0, 8},
    {T_KERON7, "keron", 32, 32, 0, 2, 16, 24, 1, 4}, {T_KERON7, "keron", 32, 32, 2, 1, 16, 18, 1, 4},
    {T_FORCE7, "pforce", 48, 48, 0, 5, 24, 33, 1, 4},
    {T_FX7, "sibuki", 32, 32, 0, 4, 16, 16, 0, 2}, {T_FX7, "awa", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_CRAB7, "kanigansu", 105, 70, 0, 20, 54, 36, 1, 12}, {T_CSHOT7, "kanitama", 32, 32, 0, 16, 16, 16, 0, 2},
    {T_BURST7, "burstman", 48, 48, 0, 23, 24, 28, 1, 12}, {T_BURST7, "damage", 32, 32, 0, 1, 16, 16, 0, 8},
    {T_BWRAP7, "dwrap", 32, 32, 0, 11, 16, 16, 0, 12}, {T_BWRAP7, "burstman", 48, 48, 23, 1, 24, 24, 0, 8}, {T_BWRAP7, "burstman", 48, 48, 21, 1, 24, 24, 0, 8},
    {T_BWRAP7, "kanitama", 32, 32, 11, 1, 16, 16, 0, 2}, {T_BWRAP7, "bomb", 64, 64, 0, 16, 32, 32, 0, 2},
#define E7_PICS
#include "mm6_e7_all.h"
#undef E7_PICS
};
static const struct { uint16_t type; uint8_t c[2][3]; } k_col7[] = {   /* rows 2 and 3 */
    {T_BTANK7, {{0x0F, 0x30, 0x26}, {0x0F, 0x30, 0x2C}}}, {T_DCANON7, {{0x0F, 0x1A, 0x39}, {0x0F, 0x30, 0x26}}},
    {T_GABY7, {{0x0F, 0x30, 0x26}, {0x0F, 0x30, 0x11}}}, {T_GABY7A, {{0x0F, 0x30, 0x26}, {0x0F, 0x30, 0x2A}}},
    {T_PROP7, {{0x0F, 0x30, 0x26}, {0x0F, 0x30, 0x11}}},
    {T_MINE7, {{0x0F, 0x30, 0x22}, {0x0F, 0x30, 0x16}}}, {T_MINE7A, {{0x0F, 0x30, 0x27}, {0x0F, 0x30, 0x16}}},
    {T_FISH7, {{0}, {0x0F, 0x30, 0x16}}}, {T_MET7, {{0x0F, 0x30, 0x27}, {0}}}, {T_BBLOCK7, {{0}, {0x0F, 0x30, 0x2A}}},
    {T_KERON7, {{0x0F, 0x30, 0x2A}, {0}}}, {T_FORCE7, {{0x0F, 0x30, 0x15}, {0}}},
    {T_CRAB7, {{0x0F, 0x30, 0x23}, {0x0F, 0x30, 0x28}}},  /* (red, 5, $15 and $26: crab_colours7) */
    {T_BURST7, {{0x0F, 0x11, 0x27}, {0x0F, 0x30, 0x27}}}, {T_BWRAP7, {{0x0F, 0x11, 0x27}, {0x0F, 0x30, 0x27}}},
#define E7_COLS
#include "mm6_e7_all.h"
#undef E7_COLS
};
/* what is special about a kind's pictures. LATE7: only in the last room, with a list of tiles of its own; BIG7: more tiles than a kind may have (MAXID),
 * numbered in the stage at once, as the masters'; TWICE7: more sprites than the console has: each picture once from either end (the second
 * run of the same length after the first), to be shown by turns, so that it flickers and nothing stays away; EVEN7: cut on a grid, the one of the
 * 64 with the fewest tiles its kind has not yet (a large machine most of which stands still: half the tiles for a few more sprites); HERE7: only in
 * the console's own picture, not in a wide one's sides (a machine of the room's); KEEP7(px): kept that far outside the picture (the others are gone
 * at its edge); ONLY7: what of its pictures has the colours of its rows, white not, and nothing else (the rest is drawn in the background) */
#define KEEP7(px) ((px) << 8)
enum { BIG7 = 1, LATE7 = 2, TWICE7 = 4, EVEN7 = 8, HERE7 = 16, ONLY7 = 32, FAR7 = KEEP7(48), FARTHER7 = KEEP7(250) };
static const struct { uint16_t type, how; } k_how7[] = {
    {T_CRAB7, BIG7 | TWICE7}, {T_BURST7, BIG7 | LATE7}, {T_BWRAP7, BIG7 | LATE7},
#define E7_HOW
#include "mm6_e7_all.h"
#undef E7_HOW
};static int how7(int type) { for (unsigned i = 0; i < sizeof k_how7 / sizeof k_how7[0]; ++i) if (k_how7[i].type == type) return k_how7[i].how; return 0; }
/* a colour of its pictures that is drawn as another (a palette has only three); 0xFF: not at all */
static const struct { uint16_t type; uint8_t from, to; } k_as7[] = {
    {T_BWRAP7, 0x18, 0x27},                              /* (one dot) */
    {T_CRAB7, 0x05, 0x0F}, {T_CRAB7, 0x15, 0x23}, {T_CRAB7, 0x26, 0x28},
#define E7_AS
#include "mm6_e7_all.h"
#undef E7_AS
};
/* how far outside the console's picture a kind is kept, px (mm6_en9x_margin; the others as MM6's: gone at the edge) */
static const struct { uint16_t type; uint8_t px; } k_keep7[] = {
#define E7_KEEP
#include "mm6_e7_all.h"
#undef E7_KEEP
    {0, 0}};
/* [RIVAL] Mega Man and Super Mega Man, who fight Bass (rival7, mm6_e7_castle.h): their suit; the face is in MM6's own row */
static const uint8_t k_rival7[2][3] = {{0x0F, 0x11, 0x2C}, {0x0F, 0x16, 0x30}};
static int s_rival7;                                     /* 1 + the one whose pictures are being made */
static const uint8_t *col7(int type, int row)            /* row 1-3 */
{
    static const uint8_t own[3] = {0x0F, 0x30, 0x37};
    if (s_rival7 && row > 1) return k_rival7[s_rival7 - 1];
    for (unsigned i = 0; row > 1 && i < sizeof k_col7 / sizeof k_col7[0]; ++i) if (k_col7[i].type == type) return k_col7[i].c[row - 2];
    return own;
}
/* the sprites of layer `row` in v (0 none, else row << 2 | value): bands of 8 lines from -gy on, each from its first column on as few as it takes */
enum { MAX7 = 128 };
static int cut7(const uint8_t *v, int w, int h, int row, int gy, int16_t (*at)[2])
{
    int n = 0;
    for (int y0 = -gy; y0 < h; y0 += 8)
        for (int x = 0; x < w; ++x) {
            int any = 0;
            for (int y = y0 < 0 ? 0 : y0; y < y0 + 8 && y < h; ++y) any |= v[y * w + x] >> 2 == row;
            if (!any) continue;
            if (n < MAX7) { at[n][0] = (int16_t)x; at[n][1] = (int16_t)y0; }
            ++n; x += 7;
        }
    return n;
}
static int least7(const uint8_t *v, int w, int h, int row, int16_t (*at)[2])
{
    int best = 0, n = 1 << 20;
    for (int gy = 0; gy < 8; ++gy) { const int m = cut7(v, w, h, row, gy, at); if (m < n) { n = m; best = gy; } }
    return cut7(v, w, h, row, best, at);
}
/* EVEN7's cut on the grid (gx, gy): va, vb the values in the first palette and the second; into v and at as below. The tiles nobody has made yet + the sprites */
static int even7(const uint8_t *va, const uint8_t *vb, int w, int h, int gx, int gy, const int use[2], uint8_t *v, int16_t (*at)[MAX7][2], int num[2])
{
    int cost = 0;
    num[0] = num[1] = 0;
    for (int Y = -gy; Y < h; Y += 8) for (int X = -gx; X < w; X += 8) {
        int na = 0, nb = 0, all = 0;
        #define EACH7 for (int y = Y < 0 ? 0 : Y; y < Y + 8 && y < h; ++y) for (int x = X < 0 ? 0 : X; x < X + 8 && x < w; ++x)
        EACH7 { const int i = y * w + x; na += va[i] != 0; nb += vb[i] != 0; all += va[i] || vb[i]; }
        for (int l = all && na == all ? 0 : all && nb == all ? 1 : na >= nb ? 0 : 1, more = 1; all && more; l = !l) {
            uint8_t b[16] = {0};
            int n = 0;
            const int first = na != all && nb != all && l == (na >= nb ? 0 : 1);
            EACH7 {
                const int i = y * w + x, c = l ? vb[i] : va[i];
                if (!c || (na != all && nb != all && !first && (l ? va[i] : vb[i]))) continue;
                ++n; v[i] = (uint8_t)(use[l] << 2 | c);
                b[y - Y] |= (uint8_t)((c & 1) << (7 - (x - X))); b[8 + y - Y] |= (uint8_t)((c >> 1) << (7 - (x - X)));
            }
            more = first;
            if (!n) continue;
            if (num[l] == MAX7) return 1 << 20;
            at[l][num[l]][0] = (int16_t)X; at[l][num[l]++][1] = (int16_t)Y;
            uint32_t k = 2166136261u;                    /* (as add_tile) */
            for (int i = 0; i < 16; ++i) k = (k ^ b[i]) * 16777619u;
            int id = s_chr_first[(k ^ k >> 15) & 4095];
            while (id >= 0 && memcmp(s_chr + id * 16, b, 16)) id = s_chr_next[id];
            cost += 1 + (id < 0);
        }
        #undef EACH7
    }
    return cost;
}
/* A picture as the kind's next frame. px: NES colours, 255 nothing. Colours both palettes have go with the first one's sprites, or with the second's
 * where those are there anyhow; whichever way round takes fewer sprites. */
static int late7(int type) { return (how7(type) & LATE7) != 0; }
static int big7(int type) { return (how7(type) & BIG7) != 0; }
static int far7(int type)                                /* how far outside the console's picture a kind is kept, px, 0: gone at its edge */
{
    for (unsigned i = 0; i < sizeof k_keep7 / sizeof k_keep7[0]; ++i) if (k_keep7[i].type == type) return k_keep7[i].px;
    return how7(type) >> 8;
}
static int frame7(int s, int type, const uint8_t *px, int w, int h, int ox, int oy, int rows, uint16_t ids[MAXID], int *nid)
{
    static uint8_t v[2][128 * 128], as[128 * 128];       /* as: the colour of a pixel that k_as7 changes, + 1, 0 as it is */
    static int16_t at3[MAX7][2];
    const int r3 = (rows & 14) == 14, first = r3 ? 2 : 1;    /* (a third palette's sprites: row 1) */
    int num[2][2] = {{0}}, use[2] = {0, 0}, nr = 0, n3 = 0;
    static int16_t at[2][2][MAX7][2];
    if (w * h > 128 * 128 || s_nf == MAXF) return 0;
    memset(as, 0, sizeof as);
    for (int r = first; r < 4; ++r) if (rows >> r & 1 && nr < 2) use[nr++] = r;
    if (nr == 1) use[1] = 0;
    for (int way = 0; way < nr; ++way) {
        const int a = use[way], b = use[!way];
        const uint8_t *ca = col7(type, a), *cb = b ? col7(type, b) : NULL;
        static uint8_t also[128 * 128];                  /* its value in the other palette too, + 1 */
        for (int i = 0; i < w * h; ++i) {
            int c = px[i] == 255 ? -1 : (px[i] & 15) >= 13 ? 0x0F : (px[i] & 0x3F) == 0x20 ? 0x30 : px[i] & 0x3F;
            for (unsigned k = 0; c >= 0 && k < sizeof k_as7 / sizeof k_as7[0]; ++k) if (k_as7[k].type == type && k_as7[k].from == (px[i] == 0x3D ? 0x3D : c) && !(s_rival7 && (memchr(ca, c, 3) || (cb && memchr(cb, c, 3))))) {   /* ([RIVAL] only what he has no colour for) */
                if (k_as7[k].to != k_as7[k].from && !(c == 0x28 && k_as7[k].to == 0x27)) as[i] = (uint8_t)(c + 1); c = k_as7[k].to == 0xFF ? -1 : k_as7[k].to; break; }   /* ($3D, a light grey: black, but where it is named; $28 as $27 is the same gold, not another colour: own7_) */
            int va = 0, vb = 0;
            for (int k = 0; c >= 0 && k < 3; ++k) { if (ca[k] == c) va = k + 1; if (cb && cb[k] == c) vb = k + 1; }
            if ((how7(type) & ONLY7) && (!va || c == 0x30)) { c = -1; va = 0; }
            int vt = 0;
            for (int k = 0; r3 && c >= 0 && !va && !vb && k < 3; ++k) if (col7(type, 1)[k] == c) vt = k + 1;
            if (vt) { v[way][i] = (uint8_t)(1 << 2 | vt); also[i] = 0; continue; }
            if (c >= 0 && !va && !vb) { if (getenv("MM6X_DEBUG")) fprintf(stderr, "[enemies9x] MM7 kind %d: colour %02X at %d, %d is in none of its palettes\n", type, c, i % w, i / w); return 0; }
            v[way][i] = (uint8_t)(vb && !va ? b << 2 | vb : 0);
            also[i] = (uint8_t)(va | vb << 2);
        }
        num[way][1] = b ? least7(v[way], w, h, b, at[way][1]) : 0;   /* what only the second has; the common colours under its sprites */
        if (num[way][1] > MAX7) return 0;
        for (int q = 0; q < num[way][1]; ++q)
            for (int y = 0; y < 8; ++y) for (int x = 0; x < 8; ++x) {
                const int X = at[way][1][q][0] + x, Y = at[way][1][q][1] + y;
                if (X < w && Y >= 0 && Y < h && also[Y * w + X] >> 2) v[way][Y * w + X] = (uint8_t)(b << 2 | also[Y * w + X] >> 2);
            }
        for (int i = 0; i < w * h; ++i) if (also[i] && !v[way][i]) v[way][i] = (uint8_t)(a << 2 | (also[i] & 3));
        num[way][0] = least7(v[way], w, h, a, at[way][0]);
        if (num[way][0] > MAX7) return 0;
    }
    int way = nr == 2 && num[1][0] + num[1][1] < num[0][0] + num[0][1];
    if (how7(type) & EVEN7) {
        static uint8_t va[128 * 128], vb[128 * 128];
        int best = 1 << 20, g = 0;
        for (int i = 0; i < w * h; ++i) {
            const int c = v[0][i] ? col7(type, v[0][i] >> 2)[(v[0][i] & 3) - 1] : -1;
            va[i] = vb[i] = 0;
            for (int k = 0; c >= 0 && k < 3; ++k) { if (col7(type, use[0])[k] == c) va[i] = (uint8_t)(k + 1); if (use[1] && col7(type, use[1])[k] == c) vb[i] = (uint8_t)(k + 1); }
        }
        way = 0;
        for (int q = 0; q < 65; ++q) {                   /* (the last time the best again) */
            const int d = even7(va, vb, w, h, q < 64 ? q & 7 : g & 7, q < 64 ? q >> 3 : g >> 3, use, v[0], at[0], num[0]);
            if (d < best) { best = d; g = q; }
        }
        if (best == 1 << 20) return 0;
    }
    if (r3 && (n3 = least7(v[way], w, h, 1, at3)) > MAX7) return 0;
    Mm2Frame *fr = &s_frame[s_nf++];
    fr->spr = MM6_EN9X_SBASE + s_ns; fr->n = 0; fr->dur = 8;
    for (int l = 0; l < nr + r3; ++l) {
        const int row = l == 2 ? 1 : l ? use[!way] : use[way];
        static const uint8_t same[4] = {0, 1, 2, 3};
        for (int q = 0; q < (l == 2 ? n3 : num[way][l]); ++q) {
            uint8_t t[32] = {0}, own[64] = {0};
            int more = 0;
            const int16_t *xy = l == 2 ? at3[q] : at[way][l][q];
            const int X = xy[0], Y = xy[1];
            if (Y - oy - 1 < -128) continue;             /* (too far up for a sprite's offset: a chain's first link) */
            for (int y = 0; y < 8; ++y) for (int x = 0; x < 8; ++x) {
                const uint8_t c = X + x >= 0 && X + x < w && Y + y >= 0 && Y + y < h ? v[way][(Y + y) * w + X + x] : 0;
                if (c >> 2 == row) t[y * 4 + x / 2] |= (uint8_t)((4 * row + (c & 3)) << (x & 1 ? 4 : 0));
                const int was = c >> 2 == row || (!c && X + x >= 0 && X + x < w && Y + y >= 0 && Y + y < h) ? as[(Y + y) * w + X + x] : 0;
                if (c >> 2 == row) own[y * 8 + x] = (uint8_t)(TRUE_HUE | (was ? was - 1 : col7(type, row)[(c & 3) - 1]));
                else if (was) own[y * 8 + x] = (uint8_t)(TRUE_HUE | (was - 1));   /* (EXTRA COLOURS: k_as7's other colours, and what it leaves out) */
                more |= was;
            }
            const int id = add_tile(t, same, row);
            int j = 0;
            if (id == -1) continue;
            if (id < 0 || s_ns == MAXS) return 0;
            if (big7(type)) { if ((j = place_tile(s, id)) < 0) return 0; }
            else {
                while (j < *nid && ids[j] != id) ++j;
                if (j == MAXID) return 0;
                if (j == *nid) ids[(*nid)++] = (uint16_t)id;
            }
            s_sg[s_ns] = s_rival7 ? 0 : 1u << row | (more ? true_tile(own) << 4 : 0);   /* (its colours: col7 of that row) */
            Mm2Spr *o = &s_spr[s_ns++];
            o->x = (int8_t)(X - ox); o->y = (int8_t)(Y - oy - 1);   /* (sprites are shown a line under their y) */
            o->chr = (uint8_t)j; o->attr = (uint8_t)(row | num_attr((unsigned)j)); fr->n++;
        }
    }
    return 1;
}
static int is_e7(uint32_t id) { return (id & 0xF0000000u) == M7(0); }
static int e7_make_(int s, int t, uint16_t ids[MAXID], int *nid)
{
    static uint8_t px[128 * 128];
    const int type = k_type[t].type;
    int n = 0;
    for (unsigned i = 0; i < sizeof k_pic7 / sizeof k_pic7[0]; ++i) if (k_pic7[i].type == type && !(k_pic7[i].rows & 1)) n += k_pic7[i].n;
    const int first = (int)s_nf, twice = (how7(type) & TWICE7) != 0;
    const int m = master_of(type), nin = m >= 0 ? k_master[m].nintro : 0;
    if (!n || s_na + 2 > MAXK || !new_kind(s, t, (twice ? 2 * n : n) + nin)) return 0;
    s_late7 = late7(type);
    for (unsigned i = 0; i < sizeof k_pic7 / sizeof k_pic7[0]; ++i) {
        if (k_pic7[i].type != type || k_pic7[i].rows & 1) continue;
        int W = 0, H = 0;
        const int w = k_pic7[i].w, h = k_pic7[i].h;
        const uint8_t *pic = mm6_rm7_sheet(k_pic7[i].sheet, &W, &H);
        if (!pic || w > W) return 0;
        for (int c = k_pic7[i].first; c < k_pic7[i].first + k_pic7[i].n; ++c) {
            const int x0 = c % (W / w) * w, y0 = c / (W / w) * h;
            if (y0 + h > H) return 0;
            for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) px[y * w + (k_pic7[i].turn ? w - 1 - x : x)] = pic[(y0 + y) * W + x0 + x];
            for (unsigned j = i + 1; j < sizeof k_pic7 / sizeof k_pic7[0] && k_pic7[j].type == type && k_pic7[j].rows & 1; ++j) {   /* what lies on it */
                int W2 = 0, H2 = 0;
                const uint8_t *on = mm6_rm7_sheet(k_pic7[j].sheet, &W2, &H2);
                const int e = k_pic7[j].first + c - k_pic7[i].first;
                if (!on || k_pic7[j].w != w || k_pic7[j].h != h || w > W2 || (e / (W2 / w) + 1) * h > H2) return 0;
                for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
                    const uint8_t v = on[(e / (W2 / w) * h + y) * W2 + e % (W2 / w) * w + x];
                    if (v != 255) px[y * w + (k_pic7[i].turn ? w - 1 - x : x)] = v;
                }
            }
            s_rival7 = k_pic7[i].rows & RED7 ? 2 : k_pic7[i].rows & BLUE7 ? 1 : 0;
            const int ok = frame7(s, type, px, w, h, k_pic7[i].turn ? w - k_pic7[i].ox : k_pic7[i].ox, k_pic7[i].oy, k_pic7[i].rows, ids, nid);
            s_rival7 = 0;
            if (!ok) return 0;
        }
    }
    for (int i = 0; twice && i < n; ++i) {
        const Mm2Frame *of = &s_frame[first + i];
        if (s_nf == MAXF || s_ns + of->n > MAXS) return 0;
        Mm2Frame *fr = &s_frame[s_nf++];
        *fr = *of; fr->spr = MM6_EN9X_SBASE + s_ns;
        for (int q = of->n; q-- > 0; ) { s_sg[s_ns] = s_sg[of->spr - MM6_EN9X_SBASE + (unsigned)q]; s_spr[s_ns++] = s_spr[of->spr - MM6_EN9X_SBASE + (unsigned)q]; }
    }
#define E7_MADE                                          /* a stage's own: frames put together from the ones before them (statements) */
#include "mm6_e7_all.h"
#undef E7_MADE
    if (nin) {                                           /* a Robot Master: his entrance is the second animation */
        if (s_nf + (unsigned)nin > MAXF) return 0;
        for (int i = 0; i < nin; ++i) { s_frame[s_nf] = s_frame[first + k_master[m].intro[i].pic]; s_frame[s_nf++].dur = k_master[m].intro[i].dur; }
        Mm2Anim *a = &s_anim[s_na++];
        a[-1].n = (uint8_t)n; a->id = 1; a->first = (uint8_t)n; a->n = (uint8_t)nin;
        s_kind[s_nk - 1].nanims = 2;
    }
    return 1;
}
static int e7_make(int s, int t, uint16_t ids[MAXID], int *nid) { const int ok = e7_make_(s, t, ids, nid); s_late7 = 0; return ok; }
/* the first frame of a kind's run of pictures out of a sheet */
static int run7(int type, const char *sheet)
{
    for (unsigned i = 0, n = 0; i < sizeof k_pic7 / sizeof k_pic7[0]; ++i) {
        if (k_pic7[i].type != type) continue;
        if (!strcmp(k_pic7[i].sheet, sheet)) return (int)n;
        if (!(k_pic7[i].rows & 1)) n += k_pic7[i].n;
    }
    return 0;
}

/* ---- who is placed where (stg/scenedata.dat) -----------------------------------
 * A stage's part is <name> to </name>, its rooms "*n"; under [Enemy] a line is NAME,X,Y and what the kind takes; X and Y are cells, "a+b" and
 * "a-b" with b px more or less. They are the picture's top left corner. As a placement list in MM9's form (wsc_nrm.bin), in the numbers of
 * the box's middle. */
enum { P7_NONE, P7_UP, P7_LEFT, P7_RIGHT };
/* par: what the rest of the line says, as the low byte of its id (param() in its AI gives it back); -1: it is not placed */
static int par_cbomb7(const char *a, int room) { (void)room; return strstr(a, "cbLeft") ? P7_LEFT : strstr(a, "cbRight") ? P7_RIGHT : P7_UP; }
static int par_left7(const char *a, int room) { (void)room; return strstr(a, "dLeft") ? P7_LEFT : strstr(a, "dRight") ? P7_RIGHT : P7_NONE; }   /* cdLeft, cdRight */
static int par_face7(const char *a, int room) { (void)room; return strncmp(a, "cdRight", 7) ? P7_LEFT : P7_RIGHT; }   /* $4598DC: all else is left */
static int par_num7(const char *a, int room) { (void)room; return atoi(a) & 255; }   /* (a number up to 255) */
#define E7_PARS
#include "mm6_e7_all.h"
#undef E7_PARS
static const struct { const char *name; uint32_t id; uint8_t room; int8_t x, y; int (*par)(const char *rest, int room); int8_t i7; } k_spawn7[] = {   /* room: 1 + the only room it is meant for; x, y: from the corner to the object's place; i7: 1 + the only stage. The first that fits */
#define E7_SPAWN
#include "mm6_e7_all.h"
#undef E7_SPAWN
    {"btank", M7(0x0100u), 0, 24, 22, par_face7}, {"cbomb", M7(0x0200u), 0, 16, 16, par_cbomb7}, {"dcanon", M7(0x0300u), 0, 16, 9},
    {"sgabyoru", M7(0x0500u), 10, 16, 10, par_face7, 1}, {"sgabyoru", M7(0x0400u), 0, 16, 10, par_face7}, {"tpropellern", M7(0x0600u), 0, 16, 17},
    {"cfn24", M7(0x0800u), 13, 16, 16, NULL, 1}, {"cfn24", M7(0x0700u), 0, 16, 16}, {"kintotto", M7(0x0900u), 0, 16, 17}, {"mettoru", M7(0x0A00u), 0, 16, 22},
    {"bblock", M7(0x0B00u), 0, 8, 8}, {"keron", M7(0x0C00u), 0, 16, 24, par_face7}, {"pforce", M7(0x0D00u), 0, 24, 33, par_face7}, {"kanigansu", M7(0x0F00u), 0, 51, 36},
    {"oneup", 0x02060004u, 0, 8, 8}, {"ecan", 0x02060005u, 0, 8, 8}, {"hpbig", 0x02060001u, 0, 8, 8}, {"hpsmall", 0x02060000u, 0, 8, 8}, {"wpbig", 0x02060003u, 0, 8, 8},
};/* what the lists do not place but the stage's code makes, or places elsewhere: page of the route, and the object's place there */
static const struct { uint8_t i7, page; uint32_t id; uint8_t x, y; } k_more7[] = {
#define E7_MORE
#include "mm6_e7_all.h"
#undef E7_MORE
    {0xFF, 0, 0, 0, 0}};
static uint8_t *s_list7[MM6X_MM7_STAGES]; static uint32_t s_len7[MM6X_MM7_STAGES];
static void put32(uint8_t *p, uint32_t v) { p[0] = (uint8_t)(v >> 24); p[1] = (uint8_t)(v >> 16); p[2] = (uint8_t)(v >> 8); p[3] = (uint8_t)v; }
static int num7(const char **p)                          /* a cell number with its px, in px */
{
    char *e;
    long v = strtol(*p, &e, 10) * 16;
    if (*e == '+' || *e == '-') v += strtol(e, &e, 10);
    *p = *e == ',' ? e + 1 : e;
    return (int)v;
}
static const uint8_t *list7(int i7, uint32_t *len)
{
    enum { MOST = 160 };
    static const char *const name[] = {"burst", "spring", "freeze", "slash", "cloud", "junk", "turbo", "shade", "wily1", "wily2", "wily3", "wily4"};
    struct { uint32_t id; int x, y; } at[MOST];
    uint32_t id[96]; int n = 0, nid = 0;
    if (i7 < 0 || i7 >= (int)(sizeof name / sizeof name[0])) return NULL;
    if (s_list7[i7]) { *len = s_len7[i7]; return s_list7[i7]; }
    const char *end, *p = mm6_rm7_text(1, &end);
    int in = 0, enemies = 0, room = -1;
    for (; p && p < end; p += strlen(p) + 1) {
        const size_t k = strlen(name[i7]);
        if (*p == '<') { in = !strncmp(p + 1, name[i7], k) && p[1 + k] == '>'; continue; }
        if (!in) continue;
        if (*p == '*') { room = atoi(p + 1); enemies = 0; continue; }
        if (*p == '[') { enemies = !strcmp(p, "[Enemy]"); continue; }
        for (unsigned q = 0; enemies && q < sizeof k_spawn7 / sizeof k_spawn7[0]; ++q) {
            const size_t l = strlen(k_spawn7[q].name);
            if (strncmp(p, k_spawn7[q].name, l) || p[l] != ',' || (k_spawn7[q].room && k_spawn7[q].room != room + 1) || (k_spawn7[q].i7 && k_spawn7[q].i7 != i7 + 1)) continue;
            const char *a = p + l + 1;
            int x[3], y[3], m = 0, par = 0;
            const int block = k_spawn7[q].id == M7(0x0B00u);   /* (three of them, the phase they begin in, a delay) */
            do { x[m] = num7(&a); y[m] = num7(&a); ++m; } while (block && m < 3);
            if (block) { par = num7(&a) / 16 << 2; par |= num7(&a) / 16 > 60 ? 16 : 0; }
            else if (k_spawn7[q].par) par = k_spawn7[q].par(a, room);
            if (par < 0) break;
            for (int i = 0; i < m && n < MOST; ++i) {
                at[n].id = k_spawn7[q].id + (uint32_t)(par + i); at[n].x = x[i] + k_spawn7[q].x; at[n].y = y[i] + k_spawn7[q].y;
                int j = 0;                               /* (some stand in two rooms' lists, in one of them out of its sight) */
                while (j < n && (at[j].id != at[n].id || at[j].x != at[n].x || at[j].y != at[n].y)) ++j;
                n += j == n;
            }
            break;
        }
    }
    for (int i = 0; k_more7[i].i7 != 0xFF && n < MOST; ++i) {
        int gx, gy;
        if (k_more7[i].i7 != i7 || !mm6x9_grid(MM6X_X9_MM7 + i7, k_more7[i].page, &gx, &gy)) continue;
        at[n].id = k_more7[i].id; at[n].x = gx * 256 + k_more7[i].x; at[n].y = gy * 224 + k_more7[i].y - 16; ++n;
    }
    for (int i = 0; i < n; ++i) { int k = 0; while (k < nid && id[k] != at[i].id) ++k; if (k == nid && nid < 96) id[nid++] = at[i].id; }
    const uint32_t from = 16u + 12u * (uint32_t)nid, size = from + 8u * (uint32_t)n;
    uint8_t *d = calloc(size + 8, 1);
    if (!d) return NULL;
    put32(d, (uint32_t)nid); put32(d + 4, from); put32(d + 8, size);
    for (int i = 0; i < nid; ++i) put32(d + 16 + 12 * i, id[i]);
    for (int i = 0; i < n; ++i) {
        int k = 0;
        while (k < nid && id[k] != at[i].id) ++k;
        put32(d + from + 8 * i, (uint32_t)at[i].x); put32(d + from + 8 * i + 4, (uint32_t)at[i].y << 16 | (uint32_t)k);
    }
    s_list7[i7] = d; s_len7[i7] = size;
    *len = size;
    return d;
}
#endif
#ifdef E7_CODE
enum { BURST7 = MM6X_X9_MM7, WILY37 = BURST7 + 10 };   /* (Wily 3 has the crab, its room and the liquid once more: mm6_e7_wily3.h) */
/* stage RAM. L7: the liquid's room (0 none), its y, bits 0-1 a quarter px, bit 7 it rises; P7 the purple; SW7: a player's own: he floats, his speed */
enum { L7_ROOM, L7_Y, L7_SUB, P7_TIME, SW7_ON, SW7_V, SW7_VF, SW7_PUSH, SW7_END, R7_PAGE = SW7_END, R7_TIME, R7_TIMEH, CR7_SHUT };   /* R7: the frames since he came into the room with first page R7_PAGE - 1 */
/* A stage's own memory, in every save state, all 0 at its start and at a restart: 0-47 the game's, 48-63 a player's own (the other's are there
 * while `each` runs for them). Burst Man's is in sram(). */
enum { OWN7 = 48, OWN7_END = 64, EDDIE7 = OWN7_END, RAM7 = 72 };   /* EDDIE7: his item was taken, he comes no more */
static uint8_t s_ram7[RAM7];
static uint8_t *ram7(void) { return s_ram7; }
/* A speech in the language in use (mm6_lang.c). Its English letters are the stage's own cells, the same in every cartridge; other words are painted
 * over the picture (mm6_words_say), and the cells stay without letters (own7). all7: how many letters it has */
static int own7(const char *const *s, int lines) { for (int i = 0; i < lines; ++i) if (strcmp(mm6_tr(s[i]), s[i])) return 1; return 0; }
static int all7(const char *const *s, int lines) { int n = 0; for (int i = 0; i < lines; ++i) n += mm6_lang_cells(mm6_tr(s[i]), 0); return n; }
static void show7(const char *const *s, int lines, int n, int x, int y, int ink, int box)
{
    if (!own7(s, lines)) return;
    for (int i = 0; i < lines; ++i) { const char *t = mm6_tr(s[i]); mm6_words_say(x, y + 16 * i, t, n, ink, box); n -= mm6_lang_cells(t, 0); }
}
/* What is a player's own there, his swimming and OWN7 on: the second player's stand here, and change places with the first's while he is the one looked at (before and
 * after). Not mm6_coop_bytes, which has one place for all: two lists of bytes would mix. */
static uint8_t s_own7[SW7_END - SW7_ON + OWN7_END - OWN7];
static void own_swap7(void)
{
    if (!mm6_coop_ready() || mm6_coop_seat() != 1) return;
    for (int i = 0; i < (int)sizeof s_own7; ++i) {
        uint8_t *const at = i < SW7_END - SW7_ON ? sram() + SW7_ON + i : s_ram7 + OWN7 + i - (SW7_END - SW7_ON), v = *at;
        *at = s_own7[i]; s_own7[i] = v;
    }
}
static int duel7(void) { return mm6_wily7h_guest() >= 0; }   /* a Robot Master is fought again in Wily 4: his stage's code runs, his room is another */
static int last7(int s) { const M4Layout *L = mm6x9_layout(s); return duel7() || (L && R(O_XPAGE) == L->pages - 1); }   /* he is in stage s's Robot Master's room */
static int room_time7(void) { return sram()[R7_TIME] | sram()[R7_TIMEH] << 8; }
/* that hit (what lay in O_INBOX) was by Mega Man 7's weapon i: 0 Danger Wrap, 1 Wild Coil, 2 Freeze Cracker, 3 Slash Claw, 4 Thunder Bolt, 5 Junk Shield,
 * 6 Scorch Wheel, 7 Noise Crush. QA: MM6_E7_HIT=i: every hit is that one's */
static int tall_y7(int page, int y) { int x = page << 8; mm6_tall_from(&x, &y); return y; }   /* y of that page as the objects have it: in a tall room (mm6_tall.h) its window's */
static int hit7(int v, int i)
{
    static int qa = -2;
    if (qa == -2) { const char *e = getenv("MM6_E7_HIT"); qa = e && *e ? atoi(e) : -1; }
    return v && (qa >= 0 ? qa == i : v >> 4 == 0xE && mm6_weapons_selected() == MM6_WEAPONS_MM7_FIRST + i);
}
static int wrap7_hit(int v) { return hit7(v, 0); }
enum { L7_REST = 192, L7_WAY = 112, HIS7 = 19 };
static int crab_page7(int s) { return s == BURST7 ? 13 : s == WILY37 ? 29 : -1; }
/* the rooms with the liquid that rises and falls ($4D0A5C: 8 and 12), + 1; the shaft over the crab's room is full */
static int liquid_room7(int s, int p) { return s != BURST7 ? 0 : p >= 15 && p <= 17 ? 1 : p >= 23 && p <= 27 ? 2 : 0; }
static int shaft7(int s, int p)                          /* 1 full to its top; 2 the liquid ends at SHAFT7_TOP there ($4D118F: 792) */
{
    if (!sram()[P7_TIME]) return 0;
    return s == BURST7 ? p == 13 || p == 14 : s != WILY37 || p < 29 || p > 33 ? 0 : p < 33 ? 1 : 2;
}
enum { SHAFT7_TOP = 792 - 3 * 224 + 16 };
int mm6_e7_liquid(int s) { return s >= MM6X_X9_MM7 && sram()[L7_ROOM] ? sram()[L7_Y] : L7_REST; }
int mm6_e7_purple(int s) { return s == BURST7 || s == WILY37 ? sram()[P7_TIME] : 0; }
/* $4D0AB0: 112 px up and down again without a rest, slower at both ends */
static void liquid7_tick(int s)
{
    uint8_t *m = sram();
    const int room = liquid_room7(s, R(O_XPAGE));
    if (mm6_coop_leading()) return;
    if (room != m[L7_ROOM]) { m[L7_ROOM] = (uint8_t)room; m[L7_Y] = L7_REST; m[L7_SUB] = 0x80; return; }
    if (!room || R(0x58)) return;
    int y = m[L7_Y] * 4 + (m[L7_SUB] & 3), up = m[L7_SUB] >> 7;
    const int d = L7_REST - (y >> 2);
    if (up) { if (d >= L7_WAY) up = 0; else y -= d < 16 || d >= 96 ? 1 : 2; }
    else if (d <= 0) up = 1;
    else y += d > 96 || d <= 16 ? 1 : 2;
    m[L7_Y] = (uint8_t)(y >> 2); m[L7_SUB] = (uint8_t)((y & 3) | up << 7);
}
/* Mega Man in it ($48FAE7, $48F362): it lifts him, 1/4 px a frame more up to 1 px, and holds him at its surface; there he can jump. MM6 has moved
 * him and added its gravity when this runs. A speed whose fraction is 0 is standing to MM6 (38:8441). */
static void swim7_1(int k, int s)
{
    uint8_t *m = sram();
    const int p = R(O_XPAGE), st = R(0x94), x = p << 8 | R(O_X), shaft = shaft7(s, p);
    if ((!shaft && !liquid_room7(s, p)) || !pl_alive() || R(O_TYPE) == 3 || st == 4) { m[SW7_ON] = 0; return; }   /* (3: the beam; 4: a ladder) */
    if (R(0x58) || R(O_YPAGE)) return;
    const int tall = shaft && mm6_tall_on();             /* (one room: the liquid ends in its top page, or over it) */
    const int top = tall ? tall_y7(s == BURST7 ? 14 : 33, s == BURST7 ? -64 : SHAFT7_TOP) : shaft == 2 ? SHAFT7_TOP : shaft ? -64 : mm6_e7_liquid(s), y = R(O_Y) - HIS7;
    int v = (int16_t)(m[SW7_V] << 8 | m[SW7_VF]);
    if (!m[SW7_ON]) {
        if (y < top) return;
        m[SW7_ON] = 1; v = (int16_t)(R(O_VX) << 8 | R(O_VXSUB)) - 0x40;   /* (his y speed is there, the frame's gravity in it) */
        if (shaft != 1) SFX7(waterin, 0x22);
    }
    mm6_bass_landed();                                   /* (he is in the air for good here, and a dash's speed stayed with him) */
    if (st <= 2) { v = 0; if (y > top) W(O_Y, R(O_Y) - 1); }          /* off the floor */
    if (y <= top + 1 && v <= 0) {
        if (mm6_coop_down() & 0x80) { m[SW7_ON] = 0; W(0x94, 7); W(O_VX, 0xFB); W(O_VXSUB, 0x0C); return; }   /* (MM6's own jump) */
        const int to = top + HIS7, foot = to + HEAD, head = to - HEAD;
        if (foot < 240 && (en_solid(en_tile(k, x - 7, foot)) || en_solid(en_tile(k, x + 7, foot)))) { m[SW7_ON] = 0; return; }
        if (to > R(O_Y) || !(en_solid(en_tile(k, x - 7, head)) || en_solid(en_tile(k, x + 7, head)))) { W(O_Y, to); W(O_YSUB, 0x80); }
        v = -1;
    } else { v -= v > 0 ? 0x50 : 0x40; if (v < -0x100) v = -0x100; }   /* (sinking, $40 there; but there his feet are tried 8 px higher in the air) */
    v = (v & ~15) | 11;                                  /* (a digit with a 4 in it: letting go of A cuts a rise short, 38:845F) */
    W(O_VX, (uint8_t)(v >> 8)); W(O_VXSUB, (uint8_t)v);
    m[SW7_V] = (uint8_t)(v >> 8); m[SW7_VF] = (uint8_t)v;
}
static int up_free7(int s);                              /* mm6_e7.h's end: a stage's own */
static int up7(int s) { return mm6_tall_end(1) && !R(O_YPAGE) && R(O_Y) < 8 && R(0x94) != 4 && pl_alive() && (shaft7(s, R(O_XPAGE)) == 1 || up_free7(s)); }
static int up7_left(int s) { return mm6_tall_end(1) && !R(O_YPAGE) && R(O_Y) < 8 && R(0x94) != 4 && pl_alive() && up_free7(s); }   /* (to an earlier page) */
static int own_cam7(int s, int p) { return s == MM6X_X9_MM7 + 1 && p >= 17 && p <= 29 && p != 27; }   /* (mm6_e7_spring.h changes rooms between two pages: sp_room7) */
/* The shutter into the crab's room ($4D6B79) and, once it is beaten, the spikes over it ($4D0F63) */
static void crab_room7(int k, int s)
{
    uint8_t *m = sram();
    const int b = crab_page7(s), p = R(O_XPAGE), x = R(O_X), y = R(O_Y);
    if (b < 0 || mm6_coop_leading()) return;
    if (m[P7_TIME]) {
        if (m[P7_TIME] < 60) ++m[P7_TIME];
        if (!mm6x_group_on(k, M10_SW_EXIT)) mm6_crossover_switch_group(k, M10_SW_EXIT);
    } else if (m[MINI_DONE]) m[P7_TIME] = 1;
    if (!pl_alive() || R(O_YPAGE) || R(0x58) || R(0xF9) || (p != b && p != b - 1)) return;
    if (!s_st[s].ok && p == b && x > 0x60) m[MINI_DONE] = 1;   /* (no enemies: nothing to beat) */
    if (p == b && x >= 0x20 && !m[MINI_DONE]) m[CR7_SHUT] = 1;   /* (in with the crab: it stays shut) */
    const int near = (p < b ? x >= 0xD0 : x < 0x20 && !m[CR7_SHUT]) && abs(y - 184) <= 56;
    mini_gate(k, b - 1, b, 0, 9, near && !(p == b && x >= 0x20), 0);
}
/* ---- the enemies ---------------------------------------------------------------
 * (Rockman 7 FC's numbers; classes TBTank .. TPForce.) Rooms run at 60 frames a second; hp in buster hits; damage in bars of 28. Placed at the
 * box's middle (k_pic7, k_spawn7). Their shots, blasts and pieces are children of the same kind, told by their phase. */
enum { C7_SHOT = 0x80, C7_BLAST, C7_PUFF, C7_BOMB, C7_BLADES, C7_BOOM, C7_TRACKS };
static int mm6_cos7(int deg)                              /* cos * 256, exact for the machines playing together */
{
    static const uint16_t c[10] = {256, 252, 241, 222, 196, 165, 128, 88, 44, 0};   /* every 10 degrees */
    deg = ((deg % 360) + 360) % 360;
    if (deg > 180) deg = 360 - deg;
    return deg <= 90 ? c[deg / 10] : -c[(180 - deg) / 10];
}
static int solid7(const Obj *o, int x, int y) { const int t = en_tile(o->stage, px(o->x) + x, px(o->y) + y); return en_solid(t) || t == 15; }   /* (15: spikes) */
static int open7(const Obj *o, int x, int y) { return !solid7(o, x, y); }
static int faces7(const Obj *o) { const int i = placed(o); return i >= 0 && param(o, i) == P7_RIGHT; }   /* the way it is placed (par_face7); before it moves */
/* A scene turns him: his picture ($03B7) and MM6's own word for it ($03CE: 1 right, 2 left), which it only compares with the side that is held. The picture
 * alone, and he walked backwards from there on (an F9 report, Turbo Man's truck). Not in a slide, which goes where $03CE says. */
static void face7(int right)
{
    if (R(0x94) == 3) return;
    W(O_FLAGS, right ? R(O_FLAGS) | 0x40 : R(O_FLAGS) & ~0x40); W(O_AUX, right ? 1 : 2);
}
static int his_y7(void) { int x, y; en_player_pos(&x, &y); return y - HIS7; }
static int room_right7(const Obj *o)                     /* the right end of its room */
{
    const M4Layout *L = mm6x9_layout(mm6x_x9_stage(o->stage));
    int p = px(o->x) >> 8;
    while (L && p + 1 < L->pages && L->section[p + 1] == L->section[p]) ++p;
    return (p + 1) * 256;
}
static void settle7(Obj *o, int foot)                    /* down onto the floor */
{
    for (int i = 0; i < 240 && px(o->y) + foot < 240 && open7(o, 0, foot); ++i) o->y += 256;
    while (px(o->y) > 16 && solid7(o, 0, foot - 1)) o->y -= 256;
}
static int shot7(const Obj *o, int x, int y, int vx, int vy, int damage)
{
    const int s = child(o, px(o->x) + x, px(o->y) + y, 0, C7_SHOT);
    if (s >= 0) { en_set_speed(s, vx, vy); W(O_AUX + s, damage); }
    return s;
}
/* (several at once: the others with shot7, for they have one sound together, 499E9C. Three of it at once were three times as loud: F9 report 080231) */
static int shoot7(const Obj *o, int x, int y, int vx, int vy, int damage) { SFX7(generalea, 0x23); return shot7(o, x, y, vx, vy, damage); }
static void blast7(Obj *o, int damage) { o->phase = C7_BLAST; o->timer = 0; o->aux = damage; o->fate = 0; o->vx = o->vy = 0; SFX7(d6s2, 0x27); }
static void puff7(const Obj *o, int x, int y) { child(o, px(o->x) + x, px(o->y) + y, o->right, C7_PUFF); }
static int child7(Obj *o)                                /* 1: it was one */
{
    const int type = o->kd->type;
    if (o->phase < C7_SHOT || o->phase > C7_BOOM) return 0;
    switch (o->phase) {
    case C7_SHOT: shot_box(o, o->aux, 8, 8); en_hold(o, run7(type, "generalea")); en_move_free(o); break;
    case C7_BLAST: case C7_BOOM:                         /* (the latter just to be seen) */
        if (o->aux && o->phase == C7_BLAST) shot_box(o, o->aux, 42, 42); else harmless(o);
        o->right = 0; en_hold(o, run7(type, "bomb") + o->timer);
        if (++o->timer > 16) { o->fate = 2; o->hidden = 1; }
        break;
    case C7_PUFF: harmless(o); en_hold(o, run7(type, "kemuri") + o->timer / 4); if (++o->timer > 12) { o->fate = 2; o->hidden = 1; } break;
    case C7_BOMB:                                        /* (the propeller robot's) */
        shot_box(o, 2, 6, 12); en_hold(o, 4 + o->timer / 10); o->timer = (o->timer + 1) % 20;
        o->y += o->vy; if (o->vy < 0x380) o->vy += 0x20;
        if (o->aux || solid7(o, 0, 4)) { SFX7(explosion, 0x27); o->fate = 5; }
        else if (touches_player(o, 6, 12)) o->aux = 1;
        break;
    default:                                             /* its propeller, off and away */
        harmless(o); en_hold(o, 6 + (R(0xF3) >> 2 & 1)); o->y += o->vy; if (o->vy > -0x600) o->vy -= 0x40;
    }
    return 1;
}

/* The tank (460D9C): drives to and fro at 1 px a frame, 30 frames' rest before it turns. Two to shoot at: the rider, and the tracks with 4 hp of
 * their own (a child that is not seen); without them the rider flies off (2 hp) and swoops, 67 px down and up again. vy: the height it left at. */
enum { BT_INIT, BT_DRIVE, BT_TURN, BT_RISE, BT_WAIT, BT_SWOOP };
static void ai_btank7(Obj *o)
{
    if (o->phase == C7_TRACKS) {
        const int up = o->aux;
        if (en_slot_kind(up) != T_BTANK7 || R(O_PHASE + up) < BT_DRIVE || R(O_PHASE + up) > BT_TURN) { o->fate = 2; o->hidden = 1; return; }
        o->x = en_get_x(up); o->y = en_get_y(up) + 17 * 256; o->hidden = 1; o->right = 0;
        box(o, 1, 2, 20, 18);
        if (!o->timer) { o->timer = 1; o->hp = 4; }
        const int hit = en_take_hits(o);
        if (hit) W(O_FLAGS + up, R(O_FLAGS + up) | 1);   /* (it blinks with them) */
        if (hit == 2) { o->fate = 2; W(O_PHASE + up, BT_RISE); W(O_TIMER + up, 0); W(O_VYSUB + up, R(O_Y + up)); W(O_VY + up, 0); W(O_HP + up, 2); SFX7(thiun, 0x27); }
        return;
    }
    const int tick = R(0xF3) >> 2 & 3;
    box(o, 1, 2, 20, 15);
    if (en_take_hits(o) == 2) return;
    if (o->phase == BT_INIT) {
        const int s = child(o, px(o->x), px(o->y) + 17, 0, C7_TRACKS);
        if (s >= 0) W(O_AUX + s, o->slot);
        o->right = faces7(o); o->phase = BT_DRIVE;
    }
    switch (o->phase) {
    case BT_DRIVE: {
        o->x += o->right ? 256 : -256; o->timer = (o->timer + 1) % 10; en_hold(o, o->timer / 5);
        const int d = o->right ? 11 : -12;
        if (open7(o, d, 10) == open7(o, d, 25) || (o->right && px(o->x) + 14 > room_right7(o))) { o->phase = BT_TURN; o->timer = 0; }
        break;
    }
    case BT_TURN: if (++o->timer >= 30) { o->right = !o->right; o->phase = BT_DRIVE; o->timer = 0; } break;
    case BT_RISE: en_face_player(o); en_hold(o, 2 + tick); o->y -= 256; if (px(o->y) < o->vy - 48) { o->phase = BT_WAIT; o->timer = 0; } break;
    case BT_WAIT:
        en_face_player(o); en_hold(o, 2 + tick);
        if (++o->timer < 60) break;
        o->phase = BT_SWOOP; o->timer = 0; o->vx = (player_x() + (o->right ? 48 : -48) - 16 + 24 - px(o->x)) * 256 / 72;
        break;
    default:
        en_face_player(o); en_hold(o, 2 + tick); o->x += o->vx; o->y += (36 - o->timer) * 256 / 10;
        if (++o->timer >= 73) { o->phase = BT_RISE; o->timer = 0; }
    }
}

/* The countdown bomb (4610CF): solid, nothing hurts it; its button, on the side of its kind, starts it: 3, 2, 1, 0, a blast after 80 frames. For
 * the first ten it is drawn 4 px pushed in. */
static void ai_cbomb7(Obj *o)
{
    if (child7(o)) return;
    const int ride = en_rider(o), side = o->aux & 3, cell = side == P7_LEFT ? 0 : side == P7_UP ? 8 : 16;
    if (!o->phase) { const int i = placed(o); if (i < 0) { o->fate = 2; return; } o->aux = param(o, i); o->phase = 1; o->timer = 0; en_hold(o, o->aux == P7_LEFT ? 0 : o->aux == P7_UP ? 8 : 16); }
    W(O_INBOX + o->slot, 0);
    if (side == P7_UP) solid_box(o, 0x50, 16, 22); else solid_box(o, 0x50, 22, 16);
    if (o->phase == 1) {
        const int pad = R(0x40) & 3;                     /* (1 right, 2 left) */
        int x, y, on = side == P7_UP && ride;
        en_player_pos(&x, &y);
        const int d = x - px(o->x);
        if (side == P7_LEFT) on = pad == 1 && d < 0 && d >= -22 && abs(y - px(o->y)) < 8 + HEAD;
        if (side == P7_RIGHT) on = pad == 2 && d > 0 && d <= 22 && abs(y - px(o->y)) < 8 + HEAD;
        en_hold(o, cell);
        if (!on || !pl_alive()) return;
        o->phase = 2; o->timer = 0;
    }
    static const uint8_t f[][2] = {{1, 15}, {5, 20}, {2, 35}, {5, 40}, {3, 55}, {5, 60}, {4, 75}, {7, 77}, {5, 79}, {5, 255}};
    const int t = o->timer++, in = t == 0 ? 4 * 256 : t == 10 ? -4 * 256 : 0;
    const int32_t y0 = o->y;
    int i = 0;
    while (t >= f[i][1]) ++i;
    en_hold(o, cell + f[i][0]);
    if (side == P7_UP) o->y += in; else o->x += side == P7_LEFT ? in : -in;
    if (ride && side == P7_UP) en_carry(o, 1, o->x, y0);
    if (t % 20 == 0 && t < 80) SFX7(countdown, 0x31);
    if (t >= 80) blast7(o, 2);
}

/* The cannon under the ceiling (461664): out after 67 frames, then rounds of 134 with two shots, slanting ones and level ones by turns */
static void ai_dcanon7(Obj *o)
{
    static const uint8_t f[][2] = {{2, 23}, {3, 30}, {2, 37}, {3, 44}, {2, 134}};
    if (child7(o)) return;
    o->right = 0; box(o, 1, 3, 18, 17);
    if (en_take_hits(o) == 2) return;
    if (!o->phase) { en_hold(o, o->timer >= 60); if (++o->timer >= 67) { o->phase = 1; o->timer = 0; } return; }
    int i = 0;
    while (o->timer >= f[i][1]) ++i;
    en_hold(o, f[i][0]);
    const int second = o->timer == 124;
    if (o->timer == 64 || second) shoot7(o, second ? 10 : -9, 4, (o->aux ? 0x180 : 0x110) * (second ? 1 : -1), o->aux ? 0 : 0x110, 2);
    if (++o->timer >= 134) { o->timer = 0; o->aux = !o->aux; }
}

/* The spinning spike on the floor (461AB7): 3/4 px a frame, 2 where he stands at its height; turns at walls, edges and ladders, slow after 60
 * frames. A shot stops it for 60; only the Danger Wrap breaks it. */
enum { GB_RUN = 1, GB_WAIT, GB_HELD, GB7_FAST = 1 };
static void ai_gaby7(Obj *o)
{
    if (child7(o)) return;
    const uint8_t v = R(O_INBOX + o->slot);
    if (!o->phase) {
        o->phase = GB_RUN; o->right = faces7(o); settle7(o, 6);
        if (open7(o, 0, 6)) { o->fate = 2; o->hidden = 1; return; }   /* (no ground in sight: Junk Man's shaft, under his lifts) */
    }
    box(o, 6, 2, 16, 12);
    W(O_INBOX + o->slot, 0);
    if (v && v != 0x20 && v != 0x30 && v != 0x40) {
        if (wrap7_hit(v)) { SOUND(0x35); o->fate = 1; return; }
        o->phase = GB_HELD; o->timer = 0; o->vy = 0;
    }
    if (o->phase == GB_HELD) { en_hold(o, 0); if (++o->timer >= 60) { o->phase = GB_RUN; o->timer = 0; } return; }
    const int fast = abs(his_y7() - (px(o->y) - 10)) <= 16 && pl_alive(), d = o->right ? 6 : -7;
    if (fast && !(o->aux & GB7_FAST)) puff7(o, (o->right ? -20 : 20) * (o->phase == GB_WAIT ? -1 : 1), 2);
    o->aux = fast ? GB7_FAST : 0;
    if (o->phase == GB_WAIT) {
        en_hold(o, R(0xF3) / 3 & 3);
        if (!fast && ++o->timer < 60) return;
        o->right = !o->right; o->phase = GB_RUN; o->timer = 0;
        return;
    }
    o->x += (fast ? 0x200 : 0xC0) * (o->right ? 1 : -1);
    o->timer = (o->timer + 1) % 12; en_hold(o, o->timer / 3);
    const int ahead = en_tile(o->stage, px(o->x) + d, px(o->y) - 2), under = en_tile(o->stage, px(o->x) + d, px(o->y) + 6);
    if (open7(o, d, -2) == open7(o, d, 6) || ahead == 4 || under == 4 || under == 3) { o->phase = GB_WAIT; o->timer = 0; }
}

/* The propeller robot (461FC4): 120 frames up and down (24 px under its place to where that takes it), three shots at him, again; where he is right under
 * it, two bombs. vy: 1/48 px; aux the height of its place; timer the round, vx + 1 the bombs' time. */
static void ai_prop7(Obj *o)
{
    if (child7(o)) return;
    if (!o->phase) { o->phase = 1; o->aux = mm6_tall_keep(px(o->y)); o->vx = o->vy = 0; en_face_player(o); }
    box(o, 1, 2, 20, 24);
    if (en_take_hits(o) == 2) { child(o, px(o->x), px(o->y), o->right, C7_BLADES); return; }
    const int d = player_x() - px(o->x), y = his_y7() - (px(o->y) - 17), r = o->right ? 1 : -1;
    if (o->vx) {
        en_hold(o, 2 + (o->vx >> 2 & 1));
        if (o->vx == 21 || o->vx == 71) {
            const int s = child(o, px(o->x) + (o->vx == 21 ? (o->right ? -7 : -11) : (o->right ? 10 : 5)), px(o->y) + 15, o->right, C7_BOMB);
            (void)s;
        }
        if (++o->vx > 120) o->vx = 0;
        return;
    }
    en_hold(o, R(0xF3) >> 2 & 1);
    if (o->timer < 120) {
        if (abs(d) <= 16 && y > 0 && !(R(0xF3) & 31) && pl_alive()) { o->vx = 1; return; }
        o->y += o->vy * 256 / 48; o->vy += px(o->y) < mm6_tall_kept(px(o->y), o->aux) + 24 ? 1 : -1;
        if (!(o->timer & 31)) en_face_player(o);
    } else if (o->timer == 120 || o->timer == 150 || o->timer == 180) {
        if (abs(y) >= 64) shoot7(o, r * 8, 15, o->right ? 0x83 : -0x83, 0x169, 2);
        else if (abs(y) >= 32) shoot7(o, r * 10, 10, r * 0x110, 0x110, 2);
        else shoot7(o, r * 13, 1, r * 0x180, 0, 2);
    }
    if (o->timer < 100 && rnd(o) % 10 == 0) o->timer += 5;
    if (++o->timer >= 210) o->timer = 0;
}

/* The mine (462594): 32 px down and up again at 3/4 px a frame; on the liquid that rises and falls it rides as soon as that is no higher. It
 * goes off when he touches it or it is shot. aux: bit 0 up, 1 rides, 2 touched; timer the height of its place. */
static void ai_mine7(Obj *o)
{
    if (child7(o)) return;
    const int s = mm6x_x9_stage(o->stage);
    if (!o->phase) { o->phase = 1; o->timer = mm6_tall_keep(px(o->y)); o->aux = 0; }
    if (o->aux & 4) { blast7(o, 0); return; }
    o->right = 0; box(o, 1, 3, 20, 22);
    if (en_take_hits(o) == 2) { blast7(o, 2); return; }
    if (pl_alive() && touches_player(o, 20, 22)) o->aux |= 4;
    const int c = R(0xF3) / 10 % 6;
    en_hold(o, c < 4 ? c : 6 - c);
    if (liquid_room7(s, px(o->x) >> 8)) {
        const int top = mm6_e7_liquid(s);
        if (top >= px(o->y) - 16) o->aux |= 2;
        if (o->aux & 2) { o->y = (top + 16) * 256; return; }
    }
    o->y += o->aux & 1 ? -0xC0 : 0xC0;
    const int at = mm6_tall_kept(px(o->y), o->timer);
    if (!(o->aux & 1) && px(o->y) >= at + 32) o->aux |= 1;
    else if (o->aux & 1 && px(o->y) <= at) o->aux &= ~1;
}

/* The fish (462780): swims 256 px to the left and then right for good, up and down over 64 px; where the liquid moves it stays and leaps out of it,
 * and is worn out after 20 leaps. aux the height of its place (or the leaps); vx the frames */
static void ai_fish7(Obj *o)
{
    const int s = mm6x_x9_stage(o->stage), hops = liquid_room7(s, px(o->x) >> 8);
    if (!o->phase) { o->phase = 1; o->aux = hops ? 0 : mm6_tall_keep(px(o->y)); o->vx = o->vy = 0; o->right = 0; }
    box(o, 1, 2, 22, 17);
    if (en_take_hits(o) == 2) return;
    o->timer = (o->timer + 1) % 130;
    const int i = o->timer / 10;
    en_hold(o, i == 12 ? 4 : i & 1 ? 1 : i & 2);
    if (hops) {
        o->y += o->vy; if (o->vy < 0x400) o->vy += 0x40;
        if (mm6_e7_liquid(s) <= px(o->y) - 17) { o->vy = -0x400; if (++o->aux >= 20) { o->aux = 0; o->fate = 1; } }
        return;
    }
    o->x += o->right ? 0xC0 : -0xC0;
    if (!o->right && ++o->vx >= 342) o->right = 1;
    o->y += o->vy * 256 / 48; o->vy += px(o->y) < mm6_tall_kept(px(o->y), o->aux) + 32 ? 1 : -1;
}

/* The Met that dives (4629DC): shut until he is within 112 px and 60 frames are over; then twice: feet out, a leap of 69 px; in the first a shot ahead.
 * It sinks slowly ($200 at most). Where the liquid moves, only in it. aux: the round, bit 7 on the ground */
enum { MT_HIDE = 1, MT_OPEN, MT_FEET, MT_LEAP, MT_AIR, MT_SHUT };
static void ai_met7(Obj *o)
{
    if (child7(o)) return;
    const int s = mm6x_x9_stage(o->stage), hops = liquid_room7(s, px(o->x) >> 8), top = mm6_e7_liquid(s);
    const int wet = !hops || top <= px(o->y) - 16;
    if (!o->phase) { o->phase = MT_HIDE; o->timer = 0; o->aux = 0; o->vy = 0; }
    box(o, o->phase == MT_HIDE ? 6 : 1, 1, 18, 18);
    if (en_take_hits(o) == 2) return;
    o->y += o->vy;
    if (hops && o->vy < 0 && px(o->y) - 16 < top) o->y = (top + 16) * 256;
    if (o->vy >= 0 && solid7(o, 0, 10)) { o->y = (((px(o->y) + 10) & ~15) - 10) * 256; o->vy = 0; o->aux |= 0x80; }
    else { if (o->vy < 0 && solid7(o, 0, -10)) o->vy = 0; o->aux &= 0x7F; if (o->vy < 0x200) o->vy += 0x40; }
    const int t = ++o->timer;
    switch (o->phase) {
    case MT_HIDE:
        en_hold(o, 0); en_face_player(o);
        if (!(o->aux & 0x80)) { o->timer = 0; break; }
        if (t > 60) o->timer = 61;
        if (t > 60 && abs(player_x() - px(o->x)) <= 112 && pl_alive()) { o->phase = MT_OPEN; o->timer = 0; o->aux &= 0x80; }
        break;
    case MT_OPEN: en_hold(o, t <= 7 ? 1 : 2); if (t >= 14) { o->phase = MT_FEET; o->timer = 0; } break;
    case MT_FEET: en_hold(o, 3); if (t >= 7) { o->phase = MT_LEAP; o->timer = 0; } break;
    case MT_LEAP: case MT_AIR:
        en_hold(o, o->phase == MT_LEAP ? 4 : 5);
        if (o->phase == MT_LEAP && t == 1 && wet) o->vy = -0x600;
        if (o->phase == MT_AIR && t == 1 && wet && !(o->aux & 0x7F)) shoot7(o, o->right ? 8 : -8, -7, o->right ? 0x180 : -0x180, 0, 1);
        if (wet && !(o->right ? solid7(o, 9, 0) : solid7(o, -8, 0))) o->x += o->right ? 256 : -256;
        if (o->phase == MT_LEAP) { if (t >= 7) { o->phase = MT_AIR; o->timer = 0; } break; }
        if (t < 21) break;
        o->timer = 0; ++o->aux; o->phase = (o->aux & 0x7F) >= 2 ? MT_SHUT : MT_FEET;
        break;
    default: en_hold(o, t <= 7 ? 2 : 1); if (t >= 14) { o->phase = MT_HIDE; o->timer = 0; o->aux &= 0x80; }
    }
}

/* The blocks that come and go, three to a place (462FC8): from its room's start a delay, then a round of four times 60 frames; each stands for two of
 * them. aux: its number, bits 2-3 the phase the round begins in, bit 4 a delay of 180 instead of 60 */
static void ai_bblock7(Obj *o)
{
    if (!o->phase) { const int i = placed(o); if (i < 0) { o->fate = 2; return; } o->aux = param(o, i); o->phase = 1; }
    const int t = room_time7() - (o->aux & 16 ? 180 : 60), q = t < 0 ? 0 : t / 60 + (o->aux >> 2 & 3), age = ((q - (o->aux & 3)) & 3) * 60 + t % 60;
    W(O_INBOX + o->slot, 0);
    o->hidden = t < 0 || age >= 120 || age > t;
    if (o->hidden) { o->cls = 0; return; }
    solid_box(o, 0x50, 16, 16);
    if (age == 1 && px(o->x) > CAM_X - 8 && px(o->x) < CAM_X + 264) SFX7(block, 0x3B);
    en_hold(o, age >= 20 ? 4 : age / 5);
}

/* The frog (463A9A): sits 95 frames, croaking, then leaps 60 px high at him, 1 px a frame; walls turn it round. Its place is the box's middle, 6 px higher
 * in the air (k_pic7). */
static void ai_keron7(Obj *o)
{
    if (!o->phase) { o->phase = 1; o->timer = 0; o->right = faces7(o); settle7(o, 8); }
    if (o->phase == 1) {
        box(o, 1, 1, 22, 16);
        if (en_take_hits(o) == 2) return;
        const int t = o->timer++;
        en_hold(o, t >= 60 && (t - 60) / 7 % 2 == 0);
        if (!solid7(o, 10, 8) && !solid7(o, -11, 8)) { o->phase = 2; o->y -= 6 * 256; o->vy = 0; return; }   /* (its ground went; as wide as it lands, or it hopped at every edge) */
        if (t < 95) return;
        en_face_player(o); o->phase = 2; o->y -= 6 * 256; o->vy = -24 * 256 / 5;
        return;
    }
    box(o, 1, 1, 24, 26); en_hold(o, 2);
    if (en_take_hits(o) == 2) return;
    o->x += o->right ? 256 : -256;
    if (o->right ? solid7(o, 12, -14) || solid7(o, 12, 2) : solid7(o, -13, -14) || solid7(o, -13, 2)) { o->right = !o->right; o->x += o->right ? 256 : -256; }
    o->y += o->vy; o->vy += 0x33; if (o->vy > 0x400) o->vy = 0x400;
    if (o->vy < 0) { if (solid7(o, 10, -14) || solid7(o, -11, -14)) o->vy = 0; }
    else if (solid7(o, 10, 13) || solid7(o, -11, 13)) {
        o->y = (((px(o->y) + 13) & ~15) - 14 + 6) * 256;
        o->phase = 1; o->timer = 0; SFX7(etyakuti, 0x26);
    }
}

/* The somersaulter (463EBF): over its other foot, 28 px every 25 frames */
static void ai_force7(Obj *o)
{
    if (!o->phase) { o->phase = 1; o->timer = 0; o->right = faces7(o); settle7(o, 15); }
    box(o, 1, 2, 44, 28);
    if (en_take_hits(o) == 2) return;
    en_hold(o, o->timer / 5);
    if (o->timer == 15) {
        const int d = o->right ? 6 : -7;
        o->x += o->right ? 28 * 256 : -28 * 256;
        o->aux = solid7(o, d, -8) || (open7(o, d, -13) && open7(o, d, 15));
    }
    if (o->timer == 20) SFX7(etyakuti, 0x26);
    if (++o->timer < 25) return;
    o->timer = 0;
    if (o->aux) { o->right = !o->right; o->aux = 0; }
}

/* A splash where the liquid's surface is (48BF64), a bubble (48C0D8): it sways up at 1 1/2 px a frame as far as there is water. phase 1, 2 */
static void ai_fx7(Obj *o)
{
    harmless(o); o->right = 0;
    const int s = mm6x_x9_stage(o->stage);
    if (o->phase == 1) {
        if (liquid_room7(s, px(o->x) >> 8)) o->y = (mm6_e7_liquid(s) - 4 + 16 - 16) * 256;
        en_hold(o, o->timer / 10); if (++o->timer > 40) { o->fate = 2; o->hidden = 1; }
        return;
    }
    if (o->phase != 2) { o->fate = 2; o->hidden = 1; return; }
    en_hold(o, 4); o->y -= 0x180; o->x += ++o->timer / 5 & 1 ? -0x4D : 0x4D;
    const int room = liquid_room7(s, px(o->x) >> 8);
    if (room ? px(o->y) < mm6_e7_liquid(s) : en_tile(o->stage, px(o->x), px(o->y)) != 8) { o->fate = 2; o->hidden = 1; }
}

/* QA: MM6_E7_TRACE=1: every frame what stands in the enemies' slots (its number in k_type, phase, timer, aux, hp, place and frame) */
static void trace7(void)
{
    static int on = -1;
    if (on < 0) { const char *e = getenv("MM6_E7_TRACE"); on = e && *e == '1'; }
    if (!on || R(0x58)) return;
    fprintf(stderr, "[e7] room %d lq %d", room_time7(), sram()[L7_Y]);
    for (int i = 8; i <= 0x15; ++i) {
        const int t = en_slot_kind(i);
        const char *name = "?";
        for (int q = 0; q < NTYPE; ++q) if (k_type[q].type == t) name = k_type[q].name;
        if (t >= 0) fprintf(stderr, " | %d:%.14s p%02X t%d a%02X h%d v%d %d,%d", i, name, R(O_PHASE + i), R(O_TIMER + i), R(O_AUX + i), R(O_HP + i),
                            (int8_t)R(O_VY + i), R(O_XPAGE + i) << 8 | R(O_X + i), R(O_Y + i));
    }
    fprintf(stderr, "\n");
}
/* The crab (TKanigansu, 464838): from its place 48 px forward at 0.3 px a frame, three claw shots, back again, three big bubbles; with half its
 * strength gone it mostly rushes instead: red, nothing hurts it, up 12 px, a rest, 4 px a frame into the wall, and a leap back. Behind it he
 * makes it hurry home. Beaten it blinks for 240 frames; then the liquid takes him up (crab_room7). timer: the state's frames, aux: bit 7 back,
 * bits 0-5 the walk's picture step; CR7_HOT: how it is coloured (1-3 white, 4 red). */
enum { KC_WALK = 1, KC_CLAW, KC_BUBBLES, KC_RISE, KC_REST, KC_RUSH, KC_WALL, KC_LEAP, KC_BEATEN, KC_DROP = 0x80, KC_BOOM };
enum { CR7_HOT = CR7_SHUT + 1, CR7_BLINK };
static int home7(const Obj *o, int *x, int *y)           /* its place in the stage's list */
{
    const int s = mm6x_x9_stage(o->stage);
    for (int i = 0; i < s_st[s].def.nobj; ++i)
        if (s_st[s].obj[i].type == o->kd->type) { *x = s_st[s].obj[i].screen << 8 | s_st[s].obj[i].x; *y = s_st[s].obj[i].y; mm6_tall_from(x, y); return 1; }
    return 0;
}
static void crab_colours7(int hot)
{
    static const uint8_t c[3][2][3] = {{{0x0F, 0x30, 0x23}, {0x0F, 0x30, 0x28}}, {{0x0F, 0x30, 0x30}, {0x0F, 0x30, 0x30}}, {{0x05, 0x30, 0x15}, {0x05, 0x30, 0x26}}};
    const int i = hot == 4 ? 2 : hot ? 1 : 0;
    put_colours(0x0379, c[i][0]); put_colours(0x037D, c[i][1]);
}
static int cshot7(Obj *o, int x, int y, int deg, int speed, int phase)   /* (x, y from its middle) */
{
    const int s = child_as(o, T_CSHOT7, px(o->x) + x, px(o->y) + y, 0, phase);
    if (s >= 0) en_set_speed(s, speed * mm6_cos7(deg) / 256, -speed * mm6_cos7(deg - 90) / 256);
    return s;
}
static void crab_attack7(Obj *o, int phase)              /* at either end of its walk: with less than half its strength mostly the rush */
{
    o->phase = o->hp < 27 && rnd(o) % 5 ? KC_RISE : phase;
    o->timer = 0;
}
static void crab_hold7(Obj *o, int f) { en_hold(o, f + 20 * (R(0xF3) & 1)); }   /* (e7_make) */
static void ai_crab7(Obj *o)
{
    uint8_t *m = sram();
    int hx = 0, hy = 0;
    if (o->phase == KC_DROP) { harmless(o); o->hidden = 1; o->fate = 1; return; }
    if (!home7(o, &hx, &hy) || (!o->phase && m[MINI_DONE])) { o->fate = 2; return; }
    if (!o->phase) { o->phase = KC_WALK; o->timer = 0; o->aux = 0; m[CR7_HOT] = 0; }
    o->right = 0;
    if (o->phase == KC_BEATEN) {
        harmless(o); crab_hold7(o, 13);
        o->hidden = m[CR7_BLINK] / 3 & 1; m[CR7_BLINK] = (uint8_t)((m[CR7_BLINK] + 1) % 6);
        if (o->timer % 25 == 0 && o->timer <= 200) {
            child_as(o, T_CBOMB7, px(o->x) - 51 + (R(0xE3) * 52 >> 8) + 32, px(o->y) - 36 + (R(0xE4) * 35 >> 8) + 32, 0, C7_BOOM);
            SFX7(d6s2, 0x27);
        }
        if (++o->timer >= 240) { m[MINI_DONE] = 1; o->fate = 2; }
        crab_colours7(0);
        return;
    }
    const int page = hx >> 8;
    if (R(0x57) != page || R(0x56) || R(0x58)) { crab_hold7(o, 0); harmless(o); return; }   /* (he is on his way in) */
    const int rush = o->phase >= KC_RISE && o->phase <= KC_RUSH, x7 = px(o->x), t = o->timer;
    box(o, rush ? 6 : 1, o->phase >= KC_RISE ? 4 : 2, 58, 47);
    const int hit = en_take_hits(o);
    if (hit == 2) {
        o->fate = 0; o->hp = 1; o->phase = KC_BEATEN; o->timer = 0; m[CR7_BLINK] = 0; m[CR7_HOT] = 0; harmless(o);
        child(o, px(o->x), px(o->y), 0, KC_DROP);
        return;
    }
    if (hit && !rush) m[CR7_HOT] = 3;
    else if (m[CR7_HOT] && m[CR7_HOT] < 4) --m[CR7_HOT];
    if (rush) m[CR7_HOT] = 4; else if (m[CR7_HOT] == 4) m[CR7_HOT] = 0;
    crab_colours7(m[CR7_HOT]);
    if (room_time7() % 80 == 0) child_as(o, T_FX7, px(o->x) - (room_time7() % 160 ? 21 : -9) + 4, px(o->y) - 2, 0, 2);
    ++o->timer;
    switch (o->phase) {
    case KC_WALK: {
        const int behind = pl_alive() && player_x() > x7 - 19 && x7 < hx;
        int step = o->aux & 63;
        if (behind) { o->x += 0xC0; o->aux &= 0x3F; if (px(o->x) >= hx) o->x = hx * 256; step += 2; }
        else if (o->aux & 0x80) { o->x += 0x4D; ++step; if (px(o->x) >= hx) { o->x = hx * 256; crab_attack7(o, KC_BUBBLES); } }
        else { o->x -= 0x4D; ++step; if (px(o->x) < hx - 48) crab_attack7(o, KC_CLAW); }
        o->aux = (o->aux & 0x80) | step % 48; crab_hold7(o, step % 48 / 6);
        break;
    }
    case KC_CLAW:
        if (t == 20 || t == 50 || t == 80) {
            int x, y; en_player_pos(&x, &y);
            const int up = y < px(o->y) - 17;
            crab_hold7(o, up ? 9 : 8); o->vx = up;
            if (up) cshot7(o, -20, -18, 150, 0x380, 2); else cshot7(o, -28, 2, 180, 0x380, 1);
            SFX7(minishot, 0x23);
        } else crab_hold7(o, t < 20 ? 8 : o->vx ? 9 : 8);
        if (t >= 100) { o->phase = KC_WALK; o->timer = 0; o->aux = 0x80; }
        break;
    case KC_BUBBLES:
        crab_hold7(o, t < 6 ? 10 : 11);
        if (t == 30 || t == 37 || t == 44) { const int n = (t - 30) / 7; cshot7(o, -19, -20 + 18 * n, 160 + 10 * n, 0x200, 3); }
        if (t >= 60) { o->phase = KC_WALK; o->timer = 0; o->aux = 0; }
        break;
    case KC_RISE: crab_hold7(o, 15); o->y -= 0x66; if (t >= 29) { o->phase = KC_REST; o->timer = 0; } break;
    case KC_REST: crab_hold7(o, 16); if (t == 5) SFX7(boost, 0x3C); if (t >= 29) { o->phase = KC_RUSH; o->timer = 0; } break;
    case KC_RUSH:
        crab_hold7(o, 17 + t / 6 % 3); o->x -= 0x400;
        if (px(o->x) - 35 >= page * 256 + 4 && !solid7(o, -35, -1)) break;
        o->phase = KC_WALL; o->timer = 0; o->vy = -0x100; SFX7(eq, 0x26);
        break;
    case KC_WALL:
        crab_hold7(o, 12);
        W(SHAKE_X, t < 45 && t & 2);
        if (px(o->y) < hy) { o->x += 0x80; o->y += o->vy; o->vy += 0x10; if (px(o->y) >= hy) o->y = hy * 256; }
        if (t >= 89) { o->phase = KC_LEAP; o->timer = 0; o->vy = -0x200; W(SHAKE_X, 0); }
        break;
    default:
        crab_hold7(o, 13); o->x += 0x233; o->y += o->vy; o->vy += 0x10;
        if (px(o->x) >= hx) { o->x = hx * 256; o->y = hy * 256; o->phase = KC_WALK; o->timer = 0; o->aux = 0; }
    }
}
/* phase 1 / 2 its claw shots, 3 a big bubble (two small ones come out of it), 4 a big one at a wall, 5 a small one, 6 that at a wall */
static void ai_cshot7(Obj *o)
{
    const int f = o->timer / 7 % 3, hurt = o->phase == 3 || o->phase == 5;
    ++o->timer; o->right = 0;
    if (o->phase < 3) { shot_box(o, 4, o->phase == 1 ? 28 : 26, o->phase == 1 ? 12 : 17); en_hold(o, o->phase - 1 + (o->timer / 5 & 1) * 14); en_move_free(o); return; }
    if (hurt) {
        if (o->timer == 1) o->hp = o->phase == 3 ? 2 : 1;
        box(o, 1, o->phase == 3 ? 3 : 2, o->phase == 3 ? 28 : 12, o->phase == 3 ? 28 : 12);
        if (en_take_hits(o) == 2) {
            if (o->phase == 3) { cshot7(o, 0, 0, 170, 0x200, 5); cshot7(o, 0, 0, 190, 0x200, 5); }
            o->fate = 2; o->hidden = 1;
            return;
        }
        en_hold(o, (o->phase == 3 ? 2 : 7) + f);
        if (o->phase == 3 ? solid7(o, -14, -14) : solid7(o, 0, 0)) { ++o->phase; o->timer = 0; o->vx = o->vy = 0; harmless(o); return; }
        en_move_free(o);
        return;
    }
    harmless(o); en_hold(o, (o->phase == 4 ? 5 : 10) + (o->timer > 3));
    if (o->timer < 6) return;
    if (o->phase == 4) for (int i = 0; i < 2; ++i) cshot7(o, 0, 0, 280 + 10 * (rnd(o) & 3), 0x200, 5);
    o->fate = 2; o->hidden = 1;
}

#include "mm6_b7_burst.h"
/* ---- a stage's own rules ------------------------------------------------------- */
typedef struct {
    void (*tick)(int k, int s);                          /* once a frame, for the game (not again for the second player) */
    void (*each)(int k, int s);                          /* once a frame for each player */
    int (*up)(int s);                                    /* he leaves the room at the top without a ladder: 1 the way goes up there */
    int (*glow)(int s, int n, int page, unsigned t);     /* how far cycle n of the stage (k_cycle7's, mm6_stage7.h) is on that page, -1 it rests (NULL: they all run by the clock) */
    int (*step)(int who, unsigned t);                    /* which step its cells' own pictures `who` show (mm6_stage7.h: E7_CELLS) */
    void (*draw)(int k, int s);                          /* the sprite pass, before the objects */
    void (*late)(int k, int s);                          /* ... after them, where there is room */
    int (*intro)(int k, int *pic);                       /* the Robot Master's own entrance (mm6_en7x_intro) */
    int (*dark)(int s, int page);                        /* how many steps darker the background is on that page ($10 each) */
    int (*cam)(int s);                                   /* px the camera has to go on to the right now, -1 it stays, -2 to -9 to the left (1 to 8 px), 0 as it likes */
    int (*side)(void);                                   /* mm6_en9x_boss_side */
    void (*sent)(int k, int s);                          /* the NMI has sent all it had: for what is drawn into the background */
    int (*cell)(int s, int page, int x16, int y16, uint8_t t[4], uint8_t *pal);   /* what a cell of the map shows now, where that is not the map's: 1, 2 when nothing of it is in front of him, 0 as the map */
    void (*over)(int s, void (*px)(int page, int x, int y, int colour));   /* a tall room's picture: what is drawn over its background, a px of a page in an NES colour each */
    void (*fire)(int s, int x, int y);                   /* a shot of fire is at x, y */
    void (*duel)(int k, int s);                          /* its Robot Master is fought again in Wily 4: his room's rules, once a frame for the game ... */
    void (*duel1)(int k, int s);                         /* ... and for each player (tick and each are not called there) */
} Stage7;
#define E7_CODE_OWN
#include "mm6_e7_all.h"
#undef E7_CODE_OWN
static void burst_tick7(int k, int s) { liquid7_tick(s); crab_room7(k, s); }
static void burst_each7(int k, int s) { swim7_1(k, s); burst_room7_1(k, s); }
static void burst_sprites7(int k, int s) { (void)k; burst_draw7(s); }
static const Stage7 k_stage7[MM6X_MM7_STAGES] = {
    [0] = {burst_tick7, burst_each7, .draw = burst_sprites7, .intro = burst_intro7, .duel1 = burst_room7_1},
#define E7_STAGES
#include "mm6_e7_all.h"
#undef E7_STAGES
};
static const Stage7 *stage7(int s) { return is7(s) ? &k_stage7[s - MM6X_X9_MM7] : &k_stage7[MM6X_MM7_STAGES - 1]; }
static int up_free7(int s) { return is7(s) && stage7(s)->up && stage7(s)->up(s); }
int mm6_e7_glow(int s, int n, int page, unsigned t) { return is7(s) && stage7(s)->glow ? stage7(s)->glow(s, n, page, t) : -2; }
int mm6_en7x_intro(int k, int *pic) { const int s = mm6x_x9_stage(k); return is7(s) && stage7(s)->intro ? stage7(s)->intro(k, pic) : 0; }
int mm6_e7_step(int s, int who, unsigned t) { const int f = is7(s) && stage7(s)->step ? stage7(s)->step(who, t) : 0; return f < 0 ? 0 : f; }
int mm6_e7_dark(int s, int page) { return is7(s) && stage7(s)->dark ? stage7(s)->dark(s, page) : 0; }
/* The picture in a page with a way up or down: MM6 changes rooms only while the picture stands at a page's edge (up), or leaves it where it is
 * (down), so he hung at a ladder's end or came out with half the picture missing. On such a ladder's end, or in the fall, the camera runs to
 * the edge of his page, and he waits for it at the picture's. (> 0 px to the right, -1 - px to the left) */
static int ways_cam7(int s)
{
    const int p = R(O_XPAGE), k = mm6_crossover_current(), y = R(O_Y), pose = R(0x94), ways = own_cam7(s, p) ? 0 : mm6x7_ways(s, p);
    if (!mm6_tall_end(1) && !mm6_tall_end(0)) return 0;
    if (!ways || (R(0x57) != p && R(0x57) + 1 != p) || R(0x58) || R(O_YPAGE) || !pl_alive()) return 0;
    const int to_left = R(0x57) == p, left = to_left ? R(0x56) : 256 - R(0x56);
    int n = 3;
    if (pose == 4 && ways & 1 && y < 0x78) { if (y < 0x10 && left) W(O_Y, 0x10); }
    else if (pose == 4 && ways & 2 && y >= 0x90) { if (y > 0xD8 && left) W(O_Y, 0xD8); }
    else if (pose == 7 && ways & 2 && y >= 144 && !(R(O_VX) & 0x80)) {
        const int x = p << 8 | R(O_X);
        for (int b = y + HEAD; b < 240; b += 8) if (en_solid(en_tile(k, x - 7, b)) || en_solid(en_tile(k, x + 7, b))) return 0;
        if (y > 0xDC && left) W(O_Y, 0xDC);
        n = 8;
    } else return 0;
    if (n > left) n = left;
    return to_left ? -1 - n : n;                         /* (there already: held) */
}
static int e7_cam(int s)
{
    const int c = is7(s) && stage7(s)->cam ? stage7(s)->cam(s) : 0;
    return c || !is7(s) ? c : ways_cam7(s);
}
void mm6_en9x_sent(int k) { const int s = mm6x_x9_stage(k); if (is7(s) && stage7(s)->sent) stage7(s)->sent(k, s); }
int mm6_en9x_cell(int k, int page, int x16, int y16, uint8_t t[4], uint8_t *pal)
{
    uint8_t t_[4], pal_;
    const int s = mm6x_x9_stage(k);
    return is7(s) && stage7(s)->cell ? stage7(s)->cell(s, page, x16, y16, t ? t : t_, pal ? pal : &pal_) : 0;
}
void mm6_en9x_fire(int x, int y) { const int s = mm6x_x9_stage(duel7() ? mm6_wily7h_guest() : mm6_crossover_current()); if (is7(s) && stage7(s)->fire) stage7(s)->fire(s, x, y); }
static int e7_side(int k) { const int s = mm6x_x9_stage(k); return is7(s) && stage7(s)->side ? stage7(s)->side() : 0; }
void mm6_en7x_late(int k) { if (mm6_crossover_menu()) return; if (duel7()) k = mm6_wily7h_guest(); const int s = mm6x_x9_stage(k); if (mm6_en9x_ready(k) && stage7(s)->late) stage7(s)->late(k, s); }
/* a rematch begins: nothing of the stage before, nor of the last fight, is left */
void mm6_en7x_fresh(void) { memset(sram(), 0, EN_STAGE_RAM); memset(s_ram7, 0, sizeof s_ram7); memset(s_own7, 0, sizeof s_own7); }
int mm6_en7x_over(int k, void (*px)(int page, int x, int y, int colour)) { const int s = mm6x_x9_stage(k); if (!is7(s) || !stage7(s)->over) return 0; stage7(s)->over(s, px); return 1; }
static void e7_draw(int k, int s) { if (stage7(s)->draw) stage7(s)->draw(k, s); seized_draw7(); }
/* He goes through a boss door: the far half of its shutter is open (each frame: MM6 draws that column from the map as it comes in). MM6 shuts it when the
 * picture stands */
static void far_shut7(int s)
{
    const int p = R(0x57) + 1;
    uint8_t t[4];
    if (!R(0x56) && (R(O_XPAGE) != p - 1 || R(O_X) < 0xE0)) return;
    for (int y = 1; y < 15; ++y) {
        const int pal = mm6x7_far_shut(s, p, 0, y) ? mm6x7_bare(s, p, 0, y, t) : -1;
        if (pal >= 0) en_put_cell(p * 256, y * 16, t, pal);
    }
}
static void e7_tick(int k, int s)
{
    trace7();
    if (!en_player_placed()) {                           /* a restart */
        mm6_crossover_unswitch_group(k, M10_SW_EXIT); mm6_crossover_unswitch_group(k, M9_SW_SHUT);
        memset(sram(), 0, EN_STAGE_RAM); memset(s_ram7, 0, sizeof s_ram7); memset(s_own7, 0, sizeof s_own7);
        return;
    }
    if (!mm6_coop_leading()) {                           /* the room's clock (a round of the blocks is 240 frames, their delays 180 at most) */
        uint8_t *m = sram();
        const M4Layout *L = mm6x9_layout(s);
        int p = R(O_XPAGE), t = room_time7();
        if (mm6_tall_base(s, p) != p || mm6_tall_same(s, p, p)) p = mm6_tall_base(s, p);   /* (one room, whatever the row) */
        else while (L && p && p < L->pages && L->section[p - 1] == L->section[p]) --p;
        if (m[R7_PAGE] != p + 1) { m[R7_PAGE] = (uint8_t)(p + 1); t = 0; }
        else if (!R(0x58) && ++t >= 240 * 200) t -= 240 * 100;
        m[R7_TIME] = (uint8_t)t; m[R7_TIMEH] = (uint8_t)(t >> 8);
    }
    far_shut7(s);
    if (stage7(s)->tick) stage7(s)->tick(k, s);
    if (stage7(s)->each) MM6_EACH_PLAYER (own_swap7(), stage7(s)->each(k, s), own_swap7());
    if (!duel7()) return;
    k = mm6_wily7h_guest(); s = mm6x_x9_stage(k);
    if (!mm6_en9x_ready(k)) return;
    if (stage7(s)->duel && !mm6_coop_leading()) stage7(s)->duel(k, s);
    if (stage7(s)->duel1) MM6_EACH_PLAYER (own_swap7(), stage7(s)->duel1(k, s), own_swap7());
}
#endif
