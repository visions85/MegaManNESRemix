/* [MM7] Slash Man's stage: the five trees that burn (TTree $481290, TTreeFire $4813E0; mm6_e7_slash.h takes this in). The leaves are the map's front
 * layer. A shot of fire with its middle on a leaf lights it: the leaf is gone at once, a flame is there for 36 frames, and from its second round the
 * flame goes on to the leaves over it (16 frames), at its right (17), under it (18) and at its left (19). Of a crown's last three rows the two columns
 * in the middle leave the trunk's end. Behind the last tree is a ladder up to the room with the cage.
 * What is kept is where each tree was lit and since when (ram7, whole again after a restart); all else follows from it. The flames and the trunks' ends
 * are tiles in slots no column on the screen has (as the T. rex, mm6x7_lend): flames as sprites would be more than a hundred. */
enum { TR7_AT = 22, TR7_SINCE = 27, TR7_N = 5 };         /* ram7: (x | y << 4) in the tree's box; 0 whole, else 2 frames a step + 1 (255: long ago) */
enum { TR7_FLAMES = 0, TR7_STUMPS = 12, TR7_LADDER = 36, TR7_LADDER2 = 40, TR7_TILES = 44 };
static const struct { int16_t x; uint8_t y, w, h, lit; } k_tree7[TR7_N] = {{289, 14, 8, 8, 14}, {298, 14, 8, 8, 14}, {307, 14, 8, 6, 14}, {316, 8, 8, 15, 8}, {325, 12, 8, 10, 14}};   /* cells of the map; lit: from this row on a shot lights it */
enum { TR7_ALL = TR7_TILES + JLC_TILES };               /* (and the cage's, mm6_b7_slash_jail.h) */
static struct { int on; uint8_t slot[TR7_ALL], same[TR7_ALL], tile[TR7_ALL][16]; } s_tree7;   /* (made from the sheets and the camera's place alone) */

/* the map's cell of a page's, and back */
static int tr_at7(int s, int page, int x16, int y16, int *cx, int *cy)
{
    int gx, gy;
    if (y16 < 0 || y16 > 14 || page < 24 || page > 27 || !mm6x9_grid(s, page, &gx, &gy)) return 0;
    y16 += !y16;                                         /* (the row over the page is as its first) */
    *cx = gx * 16 + x16; *cy = gy * 14 + y16 - 1;
    return 1;
}
static int tr_chip7(int cx, int cy, int layer)
{
    const Rm7Map *m = mm6_rm7_map(3);
    return !m || cx < 0 || cy < 0 || cx >= m->w || cy >= m->h ? RM7_NONE : m->chip[layer][cy * m->w + cx];
}
static int tr_leaf7(int cx, int cy) { const int c = tr_chip7(cx, cy, 1); return c != RM7_NONE && c != 355 && c != 356 && (c & 15) < 9; }
static int tr_of7(int cx, int cy)
{
    for (int n = 0; n < TR7_N; ++n) if (cx >= k_tree7[n].x && cx < k_tree7[n].x + k_tree7[n].w && cy >= k_tree7[n].y && cy < k_tree7[n].y + k_tree7[n].h) return tr_leaf7(cx, cy) ? n : -1;
    return -1;
}
/* how many frames after the tree was lit at `at` the fire comes to a leaf; big: never */
static int tr_way7(int n, int at, int cx, int cy)
{
    static struct { int key; int16_t t[8 * 15]; } way[TR7_N];
    const int w = k_tree7[n].w, h = k_tree7[n].h;
    if (way[n].key != at + 1) {
        for (int i = 0; i < w * h; ++i) way[n].t[i] = 30000;
        way[n].t[(at >> 4) * w + (at & 15)] = 0;
        for (int more = 1; more;) {
            more = 0;
            for (int i = 0; i < w * h; ++i) {
                static const int8_t to[4][2] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
                for (int d = 0; way[n].t[i] < 30000 && d < 4; ++d) {
                    const int x = i % w + to[d][0], y = i / w + to[d][1];
                    if (x < 0 || y < 0 || x >= w || y >= h || !tr_leaf7(k_tree7[n].x + x, k_tree7[n].y + y) || way[n].t[y * w + x] <= way[n].t[i] + 16 + d) continue;
                    way[n].t[y * w + x] = (int16_t)(way[n].t[i] + 16 + d); more = 1;
                }
            }
        }
        way[n].key = at + 1;
    }
    return way[n].t[(cy - k_tree7[n].y) * w + cx - k_tree7[n].x];
}
/* frames since that leaf began to burn; -1: it has not, or it is none */
static int tr_age7(int cx, int cy)
{
    const int n = tr_of7(cx, cy), since = n < 0 ? 0 : ram7()[TR7_SINCE + n];
    if (!since) return -1;
    const int t = tr_way7(n, ram7()[TR7_AT + n], cx, cy);
    return t >= 30000 ? -1 : since == 255 ? 999 : (since - 1) * 2 >= t ? (since - 1) * 2 - t : -1;
}
static int sl_burnt7(int page, int x16, int y16) { int cx, cy; return tr_at7(MM6X_X9_MM7 + 3, page, x16, y16, &cx, &cy) && tr_age7(cx, cy) >= 0; }
static int tr_burning7(void) { int n = 0; for (int i = 0; i < TR7_N; ++i) n |= ram7()[TR7_SINCE + i]; return n; }
/* fire at x, y (world px) */
static void tr_light7(int s, int x, int y)
{
    int cx, cy;
    if (x < 0 || y < 0 || y >= 240 || !tr_at7(s, x >> 8, x >> 4 & 15, y >> 4, &cx, &cy)) return;
    const int n = tr_of7(cx, cy);
    if (n < 0 || ram7()[TR7_SINCE + n] || cy < k_tree7[n].lit) return;
    ram7()[TR7_AT + n] = (uint8_t)((cx - k_tree7[n].x) | (cy - k_tree7[n].y) << 4); ram7()[TR7_SINCE + n] = 1;
    SFX7(fire, 0x2D);
    if (en_trace()) fprintf(stderr, "[tree7] %d lit at %d,%d\n", n, cx, cy);
}
static void tr_tick7(int k, int s)
{
    if (mm6_coop_leading() || !tr_burning7()) return;
    int up = 1, going = 0;
    for (int n = 0; n < TR7_N; ++n) {
        uint8_t *t = &ram7()[TR7_SINCE + n];
        if (*t && *t < 255) { if (R(0xF3) & 1) ++*t; going |= *t < 180; }
    }
    if (going && !(R(0xF3) & 15) && R(0x57) >= 23 && R(0x57) <= 27) SFX7(fire, 0x2D);
    for (int y = 12; y < 20; ++y) up &= tr_age7(330, y) >= 0;
    if (up && s_st[s].ok && !mm6x_group_on(k, M10_SW_EXIT)) mm6_crossover_switch_group(k, M10_SW_EXIT);   /* the ladder can be climbed */
}

/* ---- its pictures ---- */
static void tr_make7(void)
{
    static const uint16_t stump[6] = {281, 282, 297, 298, 313, 314};
    const Rm7Map *m = mm6_rm7_map(3);
    int fw = 0, fh = 0;
    const uint8_t *fire = mm6_rm7_sheet("king_fire", &fw, &fh);
    memset(s_tree7.tile, 0, sizeof s_tree7.tile);
    for (int i = 0; i < TR7_TILES; ++i) for (int q = 0; q < 64; ++q) {
        const int cell = i / 4, x = (i & 1) * 8 + (q & 7), y = (i >> 1 & 1) * 8 + (q >> 3);
        int v = 3;                                       /* the sky: colour 3 in each row of these pages; row 0: black, $16, $30; row 3 of page 27: black, $30, $33 */
        if (i < TR7_STUMPS) {
            const int p = fire && fw >= 96 && fh >= 64 ? fire[(32 + 8 + y) * fw + cell * 32 + 8 + x] : 255;
            if (p != 255) v = (p & 0x3F) == 0x26 ? 1 : 0;
        } else {
            const unsigned c = i < TR7_LADDER ? stump[cell - 3] : 47;
            const int p = m && (int)(c >> 4) < m->ph / 16 ? m->pic[((c >> 4) * 16u + (unsigned)y) * 256u + (c & 15) * 16u + (unsigned)x] : 255, col = p & 0x3F;
            if (p != 255 && col != 0x12) v = i >= TR7_LADDER2 ? (col == 0x20 || col == 0x30 ? 1 : col == 0x33 ? 2 : 0) : col == 0x16 ? 1 : col == 0x20 || col == 0x30 || col == 0x33 ? 2 : 0;
        }
        s_tree7.tile[i][q >> 3] |= (uint8_t)((v & 1) << (7 - (q & 7))); s_tree7.tile[i][8 + (q >> 3)] |= (uint8_t)((v >> 1) << (7 - (q & 7)));
    }
    jl_make7(s_tree7.tile + TR7_TILES);
    for (int i = 0; i < TR7_ALL; ++i) { int j = i < TR7_TILES ? 0 : TR7_TILES; while (memcmp(s_tree7.tile[i], s_tree7.tile[j], 16)) ++j; s_tree7.same[i] = (uint8_t)j; }
    s_tree7.on = 1;
}
/* what a cell of pages 24-27 shows once it has burnt: 1, 2 when nothing of it is in front of him any more; 0: as in the map */
static int tr_cell7(int s, int page, int x16, int y16, uint8_t t[4], uint8_t *pal)
{
    int cx, cy, at;
    if (!tr_burning7() || !s_tree7.on || !tr_at7(s, page, x16, y16, &cx, &cy)) return 0;
    const int age = tr_age7(cx, cy), c = tr_chip7(cx, cy, 1), back = tr_chip7(cx, cy, 0);
    if (age < 0) return 0;
    if (age < 36) at = TR7_FLAMES + age / 4 % 3 * 4;
    else if ((c == 307 || c == 308 || c == 323 || c == 324 || c == 339 || c == 340) && tr_chip7(cx, cy + 7, 1) == RM7_NONE) at = TR7_STUMPS + ((c >> 4) - 19) * 8 + (c & 1 ? 0 : 4);
    else if (back == 47) at = page == 27 ? TR7_LADDER2 : TR7_LADDER;
    else return mm6x9_cell(s, back == 8 ? 27 : 24, back == 8 ? 7 : 9, back == 8 ? 13 : 1, t, pal) < 0 ? 0 : 2;   /* (the pipe's middle, or the sky) */
    for (int i = 0; i < 4; ++i) t[i] = s_tree7.slot[at + i];
    *pal = at == TR7_LADDER2 ? 3 : 0;
    return at >= TR7_LADDER ? 2 : 1;
}
static int jl_cell7(int page, int x16, int y16, uint8_t t[4], uint8_t *pal)
{
    if (page != 28 || !jl_here7(page) || !s_tree7.on || x16 < JLC_X || x16 > JLC_X + 3 || y16 < JLC_Y || y16 > JLC_Y + 2) return 0;
    for (int i = 0; i < 4; ++i) t[i] = s_tree7.slot[TR7_TILES + ((y16 - JLC_Y) * 2 + (i >> 1)) * 8 + (x16 - JLC_X) * 2 + (i & 1)];
    *pal = 3;
    return 1;
}
/* parts: the 8-px columns of it that are the camera's (bits 0, 1), 4 its colours */
static void tr_put7(unsigned base, int x16, int y16, const uint8_t t[4], int pal, int parts)
{
    const uint8_t *nt = cyc_ppu_ciram(&(size_t){0});
    const unsigned at = base + (unsigned)(y16 * 64 + x16 * 2), c = base + 0x3C0 + (unsigned)((y16 >> 1) * 8 + (x16 >> 1)), sh = (unsigned)((y16 & 1) * 4 + (x16 & 1) * 2);
    for (unsigned h = 0; h < 2; ++h) {
        if (!(parts >> h & 1)) continue;
        if (nt[at + h] != t[h]) cyc_mod_ciram_upload(at + h, t + h, 1);
        if (nt[at + 32 + h] != t[h + 2]) cyc_mod_ciram_upload(at + 32 + h, t + h + 2, 1);
    }
    const uint8_t v = (uint8_t)((nt[c] & ~(3u << sh)) | (unsigned)pal << sh);
    if (parts & 4 && v != nt[c]) cyc_mod_ciram_upload(c, &v, 1);
}
/* The nametable is as wide as the picture: of a cell that is half out at the left, that half's place is the new column's at the right edge already.
 * Burnt leaves were put there all the same, and every second column of the next trees was sky (seen in F9 report 20270101-171828-ed6aab). */
/* To the left MM6 brings a column in 4 px late. Until then the last one of the right edge, just out of the picture, has its place: a burnt leaf takes it. */
static int tr_parts7(int x)
{
    const int cam = R(0x57) << 8 | R(0x56), w = (x & ~15) >> 3, q = (cam + 4) >> 3;
    return en_cell_parts(x) | (cam & 4 ? (w == q) | (w + 1 == q) << 1 : 0);
}
/* after each upload of MM6's (king_draw7 has the other pages) */
enum { CAGE_CAM7 = 27 * 256 + 80 };                      /* (the cage comes into the picture 8 px on) */
static void tr_draw7(int k, int s)
{
    const int page = R(0x57), cam = page << 8 | R(0x56), turns = R(0x58) != 0;
    size_t len = 0, nl = 0;
    const uint8_t *chr = cyc_chr_ram(&len), *nt = cyc_ppu_ciram(&nl);
    if (!chr || len < 0x1000 || !nt || nl < 0x800) return;
    const int burnt = page >= 23 && page <= 27 && tr_burning7(), hangs = jl_here7(page), cage = hangs && cam > CAGE_CAM7;
    if ((page == 27 || page == 28) && !hangs && !turns)    /* the wall behind it again */
        for (int c = 0; c < 12; ++c) {
            const int x = 28 * 256 + (JLC_X + (c & 3)) * 16, r = JLC_Y + (c >> 2);
            uint8_t t[4], pal;
            if (x > cam - 8 && x <= cam + 248 && mm6x9_cell(s, 28, x >> 4 & 15, r, t, &pal) >= 0) tr_put7((unsigned)(R(0xFA) & 1) * 0x400u, x >> 4 & 15, r, t, pal, en_cell_parts(x));
        }
    if (!burnt && !cage) { if (mm6x7_lent()) mm6x7_lend(k, NULL); return; }
    if (!s_tree7.on) tr_make7();
    uint64_t used[4], lent[4] = {0};
    if (page < 26 || page > 27 || cam > 27 * 256 + 8) mm6x7_used(k, cam - 16, cam + 256 + 24, used);
    else mm6x7_used(k, 26 * 256 - 16, (cam < 27 * 256 ? 27 * 256 : cam) + 256 + 24, used);   /* (from one to the other both are on the screen: the same slots for the two; further on the ladder and the cage need them, they were black) */
    int n = 0;
    const int first = burnt ? 0 : TR7_TILES, last = cage ? TR7_ALL : TR7_TILES;
    for (int i = first; i < last; ++i) {
        if (s_tree7.same[i] < i) { s_tree7.slot[i] = s_tree7.slot[s_tree7.same[i]]; continue; }
        while (++n < 256 && used[n >> 6] >> (n & 63) & 1);
        s_tree7.slot[i] = (uint8_t)(n < 256 ? n : 0);
        if (n < 256) lent[n >> 6] |= 1ull << (n & 63);
    }
    if (en_trace() && n > 255) fprintf(stderr, "[tree7] page %d: %d slots too few\n", page, n - 255);
    mm6x7_lend(k, lent);
    for (int i = first; i < last; ++i) {
        const unsigned at = s_tree7.slot[i] * 16u;
        if (at && s_tree7.same[i] == i && memcmp(chr + at, s_tree7.tile[i], 16)) for (unsigned b = 0; b < 16; ++b) cyc_mod_chr_poke((uint16_t)(at + b), s_tree7.tile[i][b]);
    }
    /* From page to page up or down each of the two tables has one page's rows: there what the map had, or what was put here before, is changed. */
    for (int p = turns ? 26 : page; p <= (turns ? 27 : page + 1); ++p) for (int c = 0; c < 256; ++c) {
        uint8_t t[4], was[4], pal, pal0;
        const int x = p * 256 + (c & 15) * 16, r = c >> 4;
        if ((!turns && (x <= cam - 8 || x > cam + 248)) || mm6x9_cell(s, p, c & 15, r, was, &pal0) < 0) continue;
        memcpy(t, was, 4); pal = pal0;
        if (!tr_cell7(s, p, c & 15, r, t, &pal) && !jl_cell7(p, c & 15, r, t, &pal)) continue;
        if (!turns) { tr_put7((unsigned)(R(0xFA) & 1) * 0x400u, c & 15, r, t, pal, tr_parts7(x)); continue; }
        for (unsigned b = 0; b < 0x800; b += 0x400) {
            const uint8_t *a = nt + b + r * 64 + (c & 15) * 2;
            int own = 1;
            for (int i = 0; i < 4; ++i) { const int v = a[(i & 1) + (i >> 1) * 32]; own &= lent[v >> 6] >> (v & 63) & 1; }
            if (own || (a[0] == was[0] && a[1] == was[1] && a[32] == was[2] && a[33] == was[3])) tr_put7(b, c & 15, r, t, pal, 7);
        }
    }
}
