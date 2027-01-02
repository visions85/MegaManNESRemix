/* [WIDE] The sides of the screens that are no stage: titles, stories, the select, the shop, a boss's introduction, endings. The
 * games made them for 256 pixels, and the wide picture had black bars beside them. Drawing only: nothing in play reads it.
 *
 * Only the background goes on, never a sprite: a figure would stand there twice. Line by line:
 *  - a line that scrolls goes on as the nametables have it (a landscape in an ending, the names under it);
 *  - a page's outermost column of tiles is repeated (more of them where the pattern is wider): stripes, walls, one colour. What
 *    has no more than a tile's height of lines there on the whole page is no pattern: a cursor, the tip of a figure;
 *  - in a scene the lines between two empty ones are one picture. Where its edges are plain they go on as a page's do; else it
 *    goes on from its other edge, if the two fit together, or mirrored. Words are not repeated, nor figures cut by the edges.
 * MM3's select page has a pattern of 5 x 4 tiles, which its portraits cut: it is put together from what is seen of it. MM7's is two blocks
 * of 16 px in turn, the first two of its picture. */
#include "mm6_sides.h"
#include "mm6_intro9.h"
#include "mm6_wget.h"
#include "mm6_sellook.h"
#include "mm6_select.h"
#include "cyc_core.h"
#include "cyc_render.h"
#include "cyc_ring.h"
#include <string.h>

enum { H = 240, PROBE = 128, STILL = 8, EDGE = 24, SMALL = 8 };

/* ---- the nametables ---- */
typedef struct { int tile, palette; } Cell;
static Cell cell_at(int x, int v)                              /* x 0-511, v 0-479 */
{
    const int sy = v % 240, nt = 0x2000 | ((x >> 8 & 1) << 10) | ((v / 240 & 1) << 11);
    x &= 255;
    const int a = cyc_render_nametable((uint16_t)(nt + 0x3C0 + (sy / 32) * 8 + x / 32));
    const Cell c = {cyc_render_nametable((uint16_t)(nt + (sy / 8) * 32 + x / 8)), a >> ((sy & 16 ? 4 : 0) + (x & 16 ? 2 : 0)) & 3};
    return c;
}
static uint32_t dot(int y, Cell c, int col, int row)
{
    const int a = cyc_render_line_bg_table(y) + c.tile * 16 + row;
    const int v = (cyc_render_chr((uint16_t)a) >> (7 - col) & 1) | (cyc_render_chr((uint16_t)(a + 8)) >> (7 - col) & 1) << 1;
    return cyc_render_color(v ? c.palette * 4 + v : 0);
}
static uint32_t nt_dot(int y, int nx)                          /* the background at a place of the screen, or beside it */
{
    const int x = (cyc_render_line_scroll_x(y) + nx) & 511, v = cyc_render_line_scroll_y(y);
    return dot(y, cell_at(x, v), x & 7, v % 240 & 7);
}
/* The tiles, tables and colours are the frame's last: a line that was drawn with others is not to be had from here. */
static int nt_true(int y, const uint32_t *line)
{
    int same = 0;
    for (int x = 12; x < 256; x += 8) same += nt_dot(y, x) == line[x];
    return same >= 29;                                         /* (of 31) */
}
static int nt_line(int y, const uint32_t *line) { return (cyc_render_line_mask(y) & 8) && nt_true(y, line); }

/* ---- MM3's page ---- (seen above and below its portraits: beside them their frames repeat too) */
static uint8_t s_pat_tile[4][5], s_pat_pal[4][5];
static int pattern(void)
{
    int least = 99;
    for (int r = 0; r < 4; ++r) for (int c = 0; c < 5; ++c) {
        int best = 0, n = 0;
        uint8_t seen[64];
        Cell cells[64];
        for (int row = r; row < 30; row += 4) if (row < 3 || row > 26) for (int col = c; col < 32; col += 5) cells[n++] = cell_at(col * 8, row * 8);
        memset(seen, 0, sizeof seen);
        for (int i = 0; i < n; ++i) for (int k = 0; k < n; ++k) seen[i] = (uint8_t)(seen[i] + (cells[i].tile == cells[k].tile && cells[i].palette == cells[k].palette));
        for (int i = 1; i < n; ++i) if (seen[i] > seen[best]) best = i;
        if (seen[best] < least) least = seen[best];
        s_pat_tile[r][c] = (uint8_t)cells[best].tile; s_pat_pal[r][c] = (uint8_t)cells[best].palette;
    }
    return least >= 3;
}

/* ---- a boss's introduction ----
 * Its machine is whole: it ends at both of the picture's edges, and nothing of it goes on. It stands in the dark, and columns
 * like the two behind it stand in a row at its sides, further off. */
enum { COLUMN = 16, APART = 40, FIRST = 24 };
static int machine(void)
{
    static const uint8_t k_cells[][3] = {{0, 1, 0x28}, {1, 1, 0x29}, {30, 1, 0x28}, {31, 1, 0x29}, {0, 11, 0x3C}, {31, 11, 0x3D},   /* column, row, tile */
                                         {0, 19, 0x7F}, {31, 19, 0xA8}, {0, 23, 0x90}, {31, 23, 0xA2}, {0, 27, 0xA5}, {31, 27, 0x5B}};
    for (unsigned i = 0; i < sizeof k_cells / sizeof *k_cells; ++i)
        if (cell_at(k_cells[i][0] * 8, k_cells[i][1] * 8).tile != k_cells[i][2]) return 0;
    return 1;
}
/* the column's line at y: as it is seen above, between and under the machine's parts, and its shaft where they hide it */
static int column_line(int y) { return y >= 16 && y < 88 ? 104 + (y & 7) : y >= 152 && y < 224 ? 104 + (y & 7) : y; }

/* ---- the lines ---- */
static uint32_t s_line[H][256];                                /* the background, whole (the console hides its first 8 px) */
static uint8_t s_solid[H], s_plain[H];                         /* bit 0 the left edge, bit 1 the right one */
static uint8_t s_black[H];                                     /* the same bits: nothing goes on there */
static int s_period[H][2];
static uint8_t s_from[H][2];                                    /* the line whose edge goes on */

static int same(const uint32_t *p, int n) { for (int i = 1; i < n; ++i) if (p[i] != p[0]) return 0; return 1; }
/* How far in from an edge a pattern of p pixels holds. */
static int holds(const uint32_t *line, int right, int p)
{
    int n = p;
    while (n < 256 && (right ? line[255 - n] == line[255 - n + p] : line[n] == line[n - p])) ++n;
    return n;
}
static int alike(int y, int from, int right) { const int x = right ? 256 - EDGE : 0; return !memcmp(s_line[y] + x, s_line[from] + x, EDGE * sizeof(uint32_t)); }
/* What repeats at an edge: a tile, or two where that holds further in. A wider pattern is one only if most of the page has it (the
 * names under the select's portraits stand at equal distances too); beside a box, which hides it, it is the same line of the
 * pattern above or below that goes on. */
static void edge(int right)
{
    int votes[9] = {0}, wide = 3, tall = 0;
    for (int y = 0; y < H; ++y) {
        const int one = holds(s_line[y], right, 8), two = holds(s_line[y], right, 16);
        s_period[y][right] = two >= 32 && two > one + 8 ? 16 : 8;
        s_from[y][right] = (uint8_t)y;
        if (one >= EDGE || two >= 48) s_plain[y] |= (uint8_t)(1 << right);
        for (int k = 3; k <= 8; ++k) if (holds(s_line[y], right, k * 8) >= k * 24 && one < k * 16 && two < k * 16) { ++votes[k]; break; }
    }
    for (int k = 4; k <= 8; ++k) if (votes[k] > votes[wide]) wide = k;
    if (votes[wide] < 64) return;
    for (int v = 8; v <= 64 && !tall; v += 8) {
        int n = 0;
        for (int y = v; y < H; ++y) n += alike(y, y - v, right);
        if (n * 20 >= (H - v) * 17) tall = v;
    }
    uint8_t whole[H];
    for (int y = 0; y < H; ++y) whole[y] = holds(s_line[y], right, wide * 8) >= wide * 24;
    for (int y = 0; y < H; ++y) {
        int from = whole[y] ? y : -1;
        for (int k = tall; tall && from < 0 && k < H; k += tall) {
            if (y >= k && whole[y - k] && alike(y, y - k, right)) from = y - k;
            else if (y + k < H && whole[y + k] && alike(y, y + k, right)) from = y + k;
        }
        if (from < 0) continue;
        s_period[y][right] = wide * 8; s_from[y][right] = (uint8_t)from;
        s_plain[y] |= (uint8_t)(1 << right);
    }
}
static int scrolls(int y)                                      /* (its scroll passes 0 as well; a jump to the other page is no scroll) */
{
    static int was[H], steps[H];
    static uint32_t moved[H];
    const int x = cyc_render_line_scroll_x(y), by = (x - was[y]) & 511;
    const uint32_t now = (uint32_t)cyc_ring_frame, since = now - moved[y];
    if (by) {
        steps[y] = by <= 16 || by >= 512 - 16 ? (since < STILL ? steps[y] + 1 : 1) : 0;
        was[y] = x; moved[y] = now;
    }
    return (x & 255) || (steps[y] > 1 && now - moved[y] < STILL);
}
/* two colours, and one of them all along both edges: words */
static int words(int from, int to)
{
    const uint32_t back = s_line[from][0];
    uint32_t ink = back;
    for (int y = from; y < to; ++y) for (int x = 0; x < 256; ++x) {
        const uint32_t c = s_line[y][x];
        if (c == back) continue;
        if (x < 8 || x >= 248 || (ink != back && c != ink)) return 0;
        ink = c;
    }
    return 1;
}
/* figures before black, cut by the picture's edges: its first line is mostly empty */
static int figures(int from)
{
    int black = 0;
    for (int x = 0; x < 256; ++x) black += s_line[from][x] == 0xFF000000u;
    return black >= 112 && s_line[from][0] == 0xFF000000u && s_line[from][255] == 0xFF000000u;
}
/* A row of words on black that runs through an edge (a text that glides by): black goes on, not its last letter. */
static void ticker(int from, int to)
{
    int black = 0;
    uint32_t ink = 0;
    if (to - from > 8) return;
    for (int y = from; y < to; ++y) for (int x = 0; x < 256; ++x) {
        const uint32_t c = s_line[y][x];
        if (c == 0xFF000000u) { ++black; continue; }
        if (ink && c != ink) return;
        ink = c;
    }
    if (black * 2 < (to - from) * 256) return;
    for (int right = 0; right < 2; ++right) {
        int cut = 0;
        for (int y = from; y < to; ++y) cut |= !(s_plain[y] >> right & 1);
        for (int y = from; cut && y < to; ++y) s_black[y] |= (uint8_t)(1 << right);
    }
}
/* A figure that only just reaches a page's outermost column (the moon of MM6's title): black goes on, not its tip. */
static void tips(const uint8_t *from_nt)
{
    for (int right = 0; right < 2; ++right) {
        int n = 0;
        for (int y = 0; y < H; ++y) n += !same(s_line[y] + (right ? 248 : 0), 8);
        if (n > SMALL) continue;
        for (int y = 0; n && y < H; ++y)
            if (!same(s_line[y] + (right ? 248 : 0), 8) && !from_nt[y] && !(s_plain[y] >> right & 1) && s_line[y][right ? 255 : 0] == 0xFF000000u)
                s_black[y] |= (uint8_t)(1 << right);
    }
}
/* lines from..to of a scene are one picture: 0 its edges are plain, 1 it goes on from its other edge, 2 mirrored, 3 the same but
 * soon lost in the dark (nobody is to stand there twice). What ends before the outermost tiles is not cut: black goes on (a title's logo) */
static int joint(int from, int to)
{
    int seam = 0, inside = 0, plain = 1, whole = 1;
    for (int y = from; y < to; ++y) {
        const uint32_t *p = s_line[y];
        plain &= s_plain[y] == 3;
        whole &= p[0] == 0xFF000000u && p[255] == p[0] && same(p, 8) && same(p + 248, 8);
        seam += p[0] != p[255];
        inside += (p[0] != p[1]) + (p[254] != p[255]);
    }
    return plain || whole || words(from, to) ? 0 : figures(from) ? 3 : seam * 2 <= inside + 4 ? 1 : 2;
}
static uint32_t beside(const uint32_t *line, int x, int how, const int *per)
{
    if (how == 1) return line[x & 255];
    if (how == 3) {
        const uint32_t d = (uint32_t)(x < 0 ? -1 - x : x - 256), left = d < 24 ? 4 - d / 6 : 0, c = line[x < 0 ? d & 255 : 255 - (d & 255)];
        return 0xFF000000u | (c >> 16 & 255) * left / 5 << 16 | (c >> 8 & 255) * left / 5 << 8 | (c & 255) * left / 5;
    }
    if (how == 2) { const int k = x & 511; return line[k < 256 ? k : 511 - k]; }
    if (x < 0) { const int p = per[0]; return line[((x % p) + p) % p]; }
    return line[256 - per[1] + (x - 256) % per[1]];
}

void mm6_sides_paint(uint32_t *out, int width, int origin, const uint32_t *bg, int kind, int ppu, uint8_t *opaque)
{
    if (!out || !bg || width <= 256 || origin < 0 || origin + 256 > width) return;
    if (ppu && mm6_wget10_sides(out, width, origin, bg, opaque)) return;
    const int look3 = ppu && mm6_sellook_page() == 3 && pattern(), look7 = ppu && mm6_sellook_page() == MM6_MM7_PAGE;
    uint8_t from_nt[H], how[H], hides[H], empty[H];
    int left_out = 0;
    memset(from_nt, 0, sizeof from_nt);
    memset(how, 0, sizeof how);
    for (int y = 0; y < H; ++y) {
        uint32_t *line = s_line[y];
        memcpy(line, bg + y * 256, sizeof s_line[y]);
        const int moves = ppu && scrolls(y), hidden = ppu && (cyc_render_line_mask(y) & 10) == 8;
        const int known = (moves || hidden) && nt_line(y, line);
        if (hidden) for (int x = 0; x < 8; ++x) line[x] = known ? nt_dot(y, x) : line[x + 8];
        hides[y] = (uint8_t)hidden;
        empty[y] = (uint8_t)(hidden && !moves && line[0] == 0xFF000000u && same(line, 8) && !(line[8] == line[0] && same(line + 8, 8)));
        left_out += empty[y];
        from_nt[y] = (uint8_t)(moves && known);
    }
    for (int y = 0; y < H; ++y) {
        uint32_t *line = s_line[y];
        if (hides[y]) {
            if (empty[y] && left_out > SMALL) memcpy(line, line + 8, 8 * sizeof *line);      /* (a page may have left it empty: MM5's select; not beside a cursor) */
            for (int x = 0; x < 8; ++x) {                      /* (a sprite may stand over it) */
                uint32_t *o = out + y * width + origin + x;
                const int b7 = mm6_intro9_beside7(x, y);      /* (its boss comes in over these columns: his black too) */
                if (b7 >= 0) *o = cyc_render_color(b7);
                else if (*o == 0xFF000000u || *o == bg[y * 256 + x]) *o = line[x];
            }
        }
        s_solid[y] = (uint8_t)(same(line, PROBE) && same(line + 256 - PROBE, PROBE));
        s_plain[y] = s_black[y] = 0;
    }
    edge(0); edge(1);
    for (int y = 0; y < H;) {
        int to = y + 1;
        if (!s_solid[y] && !from_nt[y]) {
            while (to < H && !s_solid[to] && !from_nt[to]) ++to;
            if (kind == MM6_SIDES_SCENE) memset(how + y, joint(y, to), (size_t)(to - y));
            else ticker(y, to);
        }
        y = to;
    }
    if (kind == MM6_SIDES_PAGE) tips(from_nt);
    if (ppu && machine()) {
        for (int y = 0; y < H; ++y) for (int x = -origin; x < width - origin; ++x) {
            if (x == 0) x = 256;
            if (x >= width - origin) break;
            const int at = (x < 0 ? -1 - x : x - 256) - FIRST, in = at >= 0 && at % APART < COLUMN;
            const uint32_t c = in ? s_line[column_line(y)][x < 0 ? COLUMN - 1 - at % APART : at % APART] : 0;
            out[y * width + origin + x] = 0xFF000000u | ((c >> 1 & 0x7F7F7F) + (c >> 3 & 0x1F1F1F));     /* (5/8 as bright) */
            if (opaque) opaque[y * width + origin + x] = in;
        }
        return;
    }
    const int get6 = ppu && mm6_wget_game() == 6;             /* MM6's weapon-get screen: its big Mega Man is background and glides by its scroll. Nothing comes after him: the
                                                               * nametable has him a second time, without the face, which is a sprite (F9 report 074810) */
    for (int y = 0; y < H; ++y) {
        uint32_t *o = out + y * width;
        for (int x = -origin; x < width - origin; ++x) {
            if (x == 0) x = 256;
            if (x >= width - origin) break;
            const int beside7 = ppu ? mm6_intro9_beside7(x, y) : -1;
            if (look3 && (cyc_render_line_mask(y) & 8)) {
                const int col = (x + 5 * 8 * 32) >> 3, r = y >> 3 & 3, c = col % 5;
                const Cell t = {s_pat_tile[r][c], s_pat_pal[r][c]};
                o[origin + x] = dot(y, t, x & 7, y & 7);
            } else if (beside7 >= 0) o[origin + x] = cyc_render_color(beside7);
            else if (look7 && (cyc_render_line_mask(y) & 8)) {
                o[origin + x] = dot(y, cell_at(((x >> 4) + (y >> 4) & 1) * 16 + (x & 15), y & 15), x & 7, y & 7);
            } else if (get6 && from_nt[y]) o[origin + x] = s_line[y][x < 0 ? 0 : 255];
            else if (s_black[y] >> (x > 0) & 1) o[origin + x] = 0xFF000000u;
            else o[origin + x] = from_nt[y] ? nt_dot(y, x) : beside(s_line[how[y] ? y : s_from[y][x > 0]], x, how[y], s_period[y]);
            if (opaque) opaque[y * width + origin + x] = o[origin + x] != cyc_render_color(0);
        }
    }
}
