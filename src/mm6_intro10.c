/* [MM10] Mega Man 10's screen before a boss stage, in place of MM6's "boss show".
 *
 * Data: the player's own MM10 (WiiWare, USA): st_start.bin (the picture: a 64x28 map of 4bpp tiles, then one-line maps, 1-8 the
 * bosses' names; the stripes' colours) and the masters' sprite sets $4C-$53 (obj_dat.bin / obj_fnt.bin).
 *
 * MM10 (task $8004B7E8, steps at $802EA970; the boss object $800EFE28 / $800F0104 / $800F0264):
 * - fade in 16 frames; meanwhile the bands slide in, 8 px a frame: lines 0-63 and 160-223 from the right, 64-159 from the left;
 *   so do the eight masters' silhouettes, from the right, to x 36 / 96 / 156 / 216 of the upper and lower band;
 * - when the bands stand, the boss flickers between silhouette and colours (4 frames, then 6, 8 ... for 40), waits 10, crouches 8
 *   and jumps to the middle (vx * 252/256, vy + $40 a frame; both by his place in the row);
 * - he lands: the stripes light up (colours 1-3 of BG palette 1 take five steps of 10 frames, a master's own of 46, then the last
 *   three again and again), his pose, and his name in white, a letter in 8 frames; 96 + 150 frames later it fades out.
 *
 * Here everything follows from the clock t: the boss's part is played again from the start in each frame. The silhouettes are
 * black, so they are drawn into the background (four in a row would be more than 8 sprites on a line), and so is the black of the
 * boss's own picture. MM10's picture is 224 lines
 * high: 16 lines lower here, so that the stripes' rows are whole attribute rows. */
#include "mm6_intro10.h"
#include "mm6_enemies9x.h"
#include "mm6_select.h"
#include "mm6_shop.h"
#include "mm6_weapons.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { FILE_SIZE = 5524, TILES = 24, TOP = 16, LINES = 224, MAP_W = 64 };
enum { T_GO = 64, T_NAME_LEN = 96, T_HOLD = 150, NAME_COL = 10, NAME_LEN = 12, NAME_LINE = 17 * 8, SET0 = MM6_EN9X_SET10 | 0x4C };
#define FNV 0x87C33DE8u
/* stage (select order) -> which of the eight (his set, his map, his step); -1 not looked up yet */
static const int8_t k_who[8] = {0, -1, -1, -1, -1, -1, -1, -1};
static const uint8_t k_place[8] = {0, 1, 3, 2, 4, 5, 6, 7};                          /* $8067AFA0: his place in the rows */
static const int16_t k_jump[8][2] = {{0x300, -0x400}, {0x100, -0x400}, {-0x100, -0x400}, {-0x2C0, -0x400},     /* $80306A10, by place */
    {0x340, -0x700}, {0x140, -0x700}, {-0xC0, -0x700}, {-0x300, -0x700}};
static const int16_t k_mid[8] = {-0x1000, 0, 0, 0, 0, 0, 0, 0};                      /* $803069F0: his air picture's origin */
static uint8_t *s_file;
static const uint8_t *s_map, *s_tiles, *s_pals, *s_names[8], *s_cyc;

static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static unsigned be16(const uint8_t *p) { return (unsigned)(p[0] << 8 | p[1]); }

int mm6_intro10_load(const char *dir)
{
    char path[1100];
    if (snprintf(path, sizeof path, "%s/st_start.bin", dir) >= (int)sizeof path) return 0;
    FILE *f = fopen(path, "rb");
    uint8_t *d = f ? malloc(FILE_SIZE) : NULL;
    int ok = d && fread(d, 1, FILE_SIZE, f) == FILE_SIZE && fgetc(f) == EOF;
    if (f) fclose(f);
    uint32_t h = 2166136261u;
    for (int i = 0; ok && i < FILE_SIZE; ++i) h = (h ^ d[i]) * 16777619u;
    if (!ok || h != FNV) {
        free(d);
        fprintf(stderr, "[intro10] %s is missing or not Mega Man 10 (USA, WiiWare)'s: MM6's boss screen\n", path);
        return 0;
    }
    free(s_file);                                            /* (the file is known: its offsets need no check) */
    s_file = d;
    const uint8_t *tiles = d + (be32(d + 4) >> 1), *maps = d + (be32(d + 8) >> 1);
    s_tiles = tiles + 20; s_pals = s_tiles + TILES * 32;
    s_map = maps + be32(maps) + 8;
    for (int i = 0; i < 8; ++i) s_names[i] = maps + be32(maps + 4 * (i + 1)) + 8;
    s_cyc = d + (be32(d + 16) >> 1) + 8;                     /* 46 steps of three colours: black, then five for each master */
    return 1;
}
static int who(int stage) { return stage >= 0 && stage < 8 ? k_who[stage] : -1; }
int mm6_intro10_ready(int stage)
{
    uint32_t n;
    return s_file && who(stage) >= 0 && mm6_en9x_part(0, SET0 + (unsigned)who(stage), &n) && mm6_en9x_part(1, SET0 + (unsigned)who(stage), &n);
}

/* ---- the boss: his steps as MM10's, played from frame 0 to t --------------------------------------- */
typedef struct { int x, y, motion, since, land; } Boss;     /* x, y 24.8; since: the frame his motion began; land: the frame he stood, -1 not yet */
static Boss play(int w, int t)
{
    const int p = k_place[w];
    Boss b = {(292 + 60 * (p & 3)) << 8, ((p >> 2) * 144 + 58) << 8, 4, 0, -1};
    int step = 0, wait = 0, left = 0, len = 0, vx = 0, vy = 0;
    for (int f = 0; f <= t; ++f) {
        const int was = b.motion;
        if (f <= 32) { b.x = (292 + 60 * (p & 3) - 8 * (f < 32 ? f : 32)) << 8; continue; }
        if (f < T_GO) continue;
        switch (step) {
        case 0: wait = 40; left = 1; len = 4; step = 1; /* fall through */
        case 1:
            if (!--left) {
                if (b.motion == 4) b.motion = 0; else { b.motion = 4; len += 2; }
                left = len;
            }
            if (wait) --wait; else if (b.motion == 0) { step = 2; wait = 10; }
            break;
        case 2: if (wait) --wait; else step = 3; break;
        case 3: b.motion = 2; wait = 8; step = 4; /* fall through */
        case 4:
            if (--wait) break;
            b.y += k_mid[w]; vx = k_jump[p][0]; vy = k_jump[p][1]; b.motion = 1; step = 5; /* fall through */
        case 5:
            vx = vx * 252 / 256; vy += 0x40;
            b.x += vx; b.y += vy;
            if (vy > 0 && b.y > 0x8000 + k_mid[w]) { b.y = 0x8000 + k_mid[w]; step = 6; }
            break;
        case 6: b.y = 0x8000; b.motion = 2; b.land = f; wait = 9; step = 7; break;
        case 7: if (!--wait) { b.motion = 3; step = 8; } break;
        default: break;
        }
        if (b.motion != was) b.since = f;
    }
    return b;
}
static int land(int w)
{
    static int s_land[8];
    if (!s_land[w]) s_land[w] = play(w, 400).land;
    return s_land[w];
}
int mm6_intro10_end(void) { int most = 0; for (int i = 0; i < 8; ++i) if (k_who[i] >= 0 && land(k_who[i]) > most) most = land(k_who[i]); return most + 2 + T_NAME_LEN + T_HOLD; }
int mm6_intro10_boss(int stage, int t, unsigned *set, int *frame, int *x, int *y, int *flip)
{
    const int w = who(stage);
    if (w < 0) return 0;
    const Boss b = play(w, t);
    if (b.motion == 4) return 0;
    *set = SET0 + (unsigned)w; *frame = mm6_shop_motion_frame(*set, b.motion, t - b.since);
    *x = b.x >> 8; *y = (b.y >> 8) + TOP; *flip = !(k_place[w] & 2);
    return 1;
}

/* ---- the background ----------------------------------------------------------------------------- */
static int tile_dot(unsigned t, int x, int y) { return t < TILES ? s_tiles[t * 32 + (unsigned)(y * 4 + x / 2)] >> (x & 1 ? 4 : 0) & 3 : 0; }
/* a frame of master w in black: all of it, or only what is black in his colours (his sprites leave that out) */
static void silhouette(int w, int frame, int x0, int y0, int flip, int all, uint8_t (*dot)[256])
{
    Mm6Spr9 sp[64];
    uint32_t size;
    const unsigned set = SET0 + (unsigned)w;
    const uint8_t *f = mm6_en9x_part(1, set, &size);
    const int n = f ? mm6_shop_frame_sprites(set, frame, sp, 64) : 0;
    const uint32_t pal = f && size >= 20 ? 20 + be16(f + 4) * 8u : 0;
    for (int i = 0; i < n && pal + 32 <= size; ++i) {
        const uint32_t src = 20 + (uint32_t)sp[i].tile * 32;
        if (src + 32 > size) continue;
        for (int y = 0; y < 8; ++y)
            for (int x = 0; x < 8; ++x) {
                const int sx = sp[i].flip & 0x40 ? 7 - x : x, sy = sp[i].flip & 0x80 ? 7 - y : y;
                const unsigned c = f[src + (unsigned)(sy * 4 + sx / 2)] >> (sx & 1 ? 4 : 0) & 15;
                if (!c || (!all && mm6_select_mm9_color(be16(f + pal + 2 * c)) != 0x0F)) continue;
                const int dx = sp[i].x + x, px = flip ? x0 - 1 - dx : x0 + dx, py = y0 + sp[i].y + y + TOP;
                if (px >= 0 && px < 256 && py >= 0 && py < 240) dot[py][px] = 0;
            }
    }
}
void mm6_intro10_picture(int stage, int t, uint8_t (*dot)[256], uint8_t band[15])
{
    const int in = 8 * t < 255 ? 255 - 8 * t : 0, w = who(stage), l = land(w);
    memset(dot, 0, 240 * 256);
    memset(band, 0, 15);
    for (int y = 0; y < LINES; ++y) {
        const uint8_t *row = s_map + 2 * (y / 8 * MAP_W);
        const int mid = y >= 64 && y < 160;
        if (row[1] & 1) band[(y + TOP) / 16] = 1;
        for (int x = 0; x < 256; ++x) {
            const int c = (mid ? x + in : x - in) & (MAP_W * 8 - 1);
            dot[y + TOP][x] = (uint8_t)tile_dot(be16(row + 2 * (c >> 3)) >> 6, c & 7, y & 7);
        }
    }
    const int letters = t > l ? (t - l - 1) / 8 + 1 : 0;
    for (int i = 0; i < letters && i < NAME_LEN; ++i)
        for (int y = 0; y < 8; ++y)
            for (int x = 0; x < 8; ++x) dot[NAME_LINE + TOP + y][(NAME_COL + i) * 8 + x] = (uint8_t)tile_dot(be16(s_names[w] + 2 * (NAME_COL + i)) >> 6, x, y);
    for (int i = 0; i < 8; ++i) {
        const int p = k_place[i];
        if (i == w) {
            const Boss b = play(w, t ? t - 1 : 0);           /* (his sprites are on the screen a frame after the background) */
            silhouette(w, mm6_shop_motion_frame(SET0 + (unsigned)w, b.motion, t - 1 - b.since), b.x >> 8, b.y >> 8, !(p & 2), b.motion == 4, dot);
        } else if (!(mm6_weapons_mm10() >> i & 1))           /* (a beaten master's place is empty) */
            silhouette(i, mm6_shop_motion_frame(SET0 + (unsigned)i, 4, 0), 292 + 60 * (p & 3) - 8 * (t < 32 ? t : 32), (p >> 2) * 144 + 58, !(p & 2), 1, dot);
    }
}
int mm6_intro10_bg_colors(int stage, int t, uint8_t out[16])
{
    const int on = t - land(who(stage)), n = on > 0 ? on / 10 : 0, step = n < 6 ? n : 3 + (n - 3) % 3;   /* (steps 0-5, then 3-5: section 4's first list, Blade Man's) */
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            out[4 * r + c] = !c ? 0x0F : mm6_select_mm9_color(be16(r & 1 ? s_cyc + 2 * (3 * step + c - 1) : s_pals + 2 * c));
    return on >= 0 && on % 10 == 0;
}
