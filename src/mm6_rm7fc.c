/* [MM7] Reads Rockman 7 FC's own files (mm6_rm7fc.h).
 *
 * - stg/NAME.dat (little-endian): u32 4000, width and height in px; then for the cells of 16 px, row by row: u16 chip of layer 0,
 *   the same of layer 1, a byte per cell: 0 air, 1 water, 2 spikes, 3 ladder, 15 solid. Rooms are 16 x 14 cells.
 * - image/stg_NAME.bmp: the chips, 16 a row; 8 bit, a palette index is an NES colour (index & $3F; low digit D-F black), those
 *   from $80 on the same colours again for the cycles, 255 transparent.
 * - stg/scenedata.dat, stg/enemydata.dat: text (Shift-JIS, CR LF), every byte ^ $13.
 * - pc/NAME.pc: text, a palette cycle: its frames, then a line per colour with what it becomes. */
#include "mm6_rm7fc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* (its zlib reader, for this file alone) */
#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_NO_STDIO
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "stb_image.h"
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

static const char *const k_stage[] = {"burst", "spring", "freeze", "slash", "cloud", "junk", "turbo", "shade", "wily1", "wily2", "wily3", "wily4"};
enum { NSTAGE = sizeof k_stage / sizeof k_stage[0] };

static char *s_text[2]; static size_t s_len[2];
static Rm7Map s_map[NSTAGE];

static unsigned le16(const uint8_t *p) { return p[0] | (unsigned)p[1] << 8; }
static uint32_t le32(const uint8_t *p) { return le16(p) | (uint32_t)le16(p + 2) << 16; }

uint8_t *mm6_rm7_file(const char *name, size_t *size)
{
    for (int i = 0; i < mm6_rm7_nfiles; ++i) {
        if (strcmp(mm6_rm7_files[i].name, name)) continue;
        const uint32_t n = mm6_rm7_files[i].size;
        uint8_t *d = malloc(n + 1u);
        if (d && stbi_zlib_decode_buffer((char *)d, (int)n, (const char *)mm6_rm7_pack + mm6_rm7_files[i].at, (int)mm6_rm7_files[i].packed) == (int)n) {
            d[n] = 0;
            if (size) *size = n;
            return d;
        }
        free(d);
        break;
    }
    fprintf(stderr, "[crossover] Rockman 7 FC's %s is not in this program\n", name);
    return NULL;
}

/* ---- the texts -------------------------------------------------------------- */
static void load(void);
const char *mm6_rm7_text(int scenes, const char **end)
{
    load();
    if (end) *end = s_text[!!scenes] ? s_text[!!scenes] + s_len[!!scenes] : NULL;
    return s_text[!!scenes];
}
static int load_text(int i)
{
    size_t n;
    uint8_t *d = mm6_rm7_file(i ? "stg/scenedata.dat" : "stg/enemydata.dat", &n);
    if (!d) return 0;
    for (size_t k = 0; k < n; ++k) { d[k] ^= 0x13; if (d[k] == '\r' || d[k] == '\n') d[k] = 0; }
    d[n] = 0;
    free(s_text[i]); s_text[i] = (char *)d; s_len[i] = n;
    return 1;
}
static const char *next_line(const char *p, const char *end) { while (p < end && *p) ++p; while (p < end && !*p) ++p; return p < end ? p : NULL; }

/* ---- a stage's map ---------------------------------------------------------- */
static int picture(const char *name, uint8_t **px, int *w, int *h)
{
    size_t n;
    uint8_t *d = mm6_rm7_file(name, &n);
    int ok = 0;
    if (d && n > 54 && d[0] == 'B' && d[1] == 'M' && le16(d + 28) == 8 && !le32(d + 30)) {
        const uint32_t at = le32(d + 10);
        const int W = (int)le32(d + 18), H = (int)le32(d + 22), pitch = (W + 3) & ~3;
        if (W > 0 && W <= 4096 && H > 0 && H <= 4096 && at + (size_t)pitch * (size_t)H <= n && (*px = malloc((size_t)W * (size_t)H))) {
            for (int y = 0; y < H; ++y) memcpy(*px + (size_t)y * (size_t)W, d + at + (size_t)(H - 1 - y) * (size_t)pitch, (size_t)W);
            *w = W; *h = H; ok = 1;
        }
    }
    free(d);
    return ok;
}
static void anims(Rm7Map *m)                             /* "[ChipAnim]": $chip,$first,$second ... */
{
    char tag[24];
    const char *end, *p = mm6_rm7_text(1, &end);
    snprintf(tag, sizeof tag, "<%s>", m->name);
    while (p && strcmp(p, tag)) p = next_line(p, end);
    while (p && strcmp(p, "[ChipAnim]") && *p != '*') p = next_line(p, end);
    if (p && *p == '*') { p = next_line(p, end); while (p && strcmp(p, "[ChipAnim]") && *p != '*') p = next_line(p, end); }
    for (p = p ? next_line(p, end) : NULL; p && *p == '$' && m->nanim < RM7_ANIMS; p = next_line(p, end)) {
        int k = -1;
        for (const char *q = p; q && k < RM7_FRAMES - 1; ++k) {
            char *stop;
            const unsigned long v = strtoul(q + (*q == '$'), &stop, 16);
            if (stop == q + (*q == '$') || v > 0xFFFE) break;
            if (k < 0) m->anim[m->nanim].chip = (uint16_t)v;
            m->anim[m->nanim].to[k + 1] = (uint16_t)v;
            q = *stop == ',' ? stop + 1 : NULL;
        }
        if (k > 0) m->anim[m->nanim++].n = (uint16_t)(k + 1);
    }
}
static int load_map(int i)
{
    Rm7Map *m = &s_map[i];
    char name[64];
    size_t n;
    snprintf(name, sizeof name, "stg/%s.dat", k_stage[i]);
    uint8_t *d = mm6_rm7_file(name, &n);
    const size_t w = d && n > 12 ? le32(d + 4) / 16 : 0, h = w ? le32(d + 8) / 16 : 0, c = w * h;
    if (!c || w > 1024 || h > 1024 || n != 12 + 5 * c) { free(d); return 0; }
    m->name = k_stage[i]; m->w = (int)w; m->h = (int)h; m->nanim = 0;
    m->chip[0] = malloc(4 * c); m->chip[1] = m->chip[0] + c; m->hit = malloc(c);
    for (size_t k = 0; k < 2 * c; ++k) m->chip[0][k] = (uint16_t)le16(d + 12 + 2 * k);
    memcpy(m->hit, d + 12 + 4 * c, c);
    /* A hollow whose floor is only the first line under the picture: there one stands on it, here he would be a page further down. Its last row gets the floor
     * (columns x0 to x1 of row y as those from (fx, fy) on) */
    static const struct { uint8_t map; uint16_t x0, x1, y, fx, fy; } k_low[] = {{9, 29, 33, 181, 37, 181}, {11, 70, 77, 27, 70, 28}};
    for (size_t q = 0; q < sizeof k_low / sizeof k_low[0]; ++q)
        for (int x = k_low[q].x0; k_low[q].map == i && x <= k_low[q].x1; ++x) {
            const size_t to = (size_t)k_low[q].y * w + (size_t)x, of = (size_t)k_low[q].fy * w + (size_t)(k_low[q].fx + x - k_low[q].x0);
            m->chip[0][to] = m->chip[0][of]; m->chip[1][to] = m->chip[1][of]; m->hit[to] = m->hit[of];
        }
    free(d);
    snprintf(name, sizeof name, "image/stg_%s.bmp", k_stage[i]);
    if (!picture(name, &m->pic, &m->pw, &m->ph) || m->pw != 256) { free(m->chip[0]); free(m->hit); free(m->pic); memset(m, 0, sizeof *m); return 0; }
    anims(m);
    return 1;
}
const Rm7Map *mm6_rm7_map(int stage) { load(); return stage >= 0 && stage < NSTAGE && s_map[stage].w ? &s_map[stage] : NULL; }

static int anim_of(const Rm7Map *m, unsigned chip) { for (int i = 0; i < m->nanim; ++i) if (m->anim[i].chip == chip) return i; return -1; }
int mm6_rm7_steps(const Rm7Map *m, int x, int y, int chip)
{
    int n = 1;
    if (chip >= 0) { const int a = anim_of(m, (unsigned)chip); return a < 0 ? 1 : m->anim[a].n; }
    for (int l = 0; l < (chip == RM7_BOTH ? 2 : 1); ++l) { const int a = anim_of(m, m->chip[l][y * m->w + x]); if (a >= 0 && m->anim[a].n > n) n = m->anim[a].n; }
    return n;
}
void mm6_rm7_cell(const Rm7Map *m, int x, int y, int frame, int chip, uint8_t px[16][16])
{
    memset(px, 0x0F, 256);
    for (int l = 0; l < (chip == RM7_BOTH ? 2 : 1); ++l) {
        unsigned c = chip >= 0 ? (unsigned)chip : m->chip[l][y * m->w + x];
        const int a = anim_of(m, c);
        if (a >= 0) c = m->anim[a].to[frame % m->anim[a].n];
        if ((int)(c >> 4) >= m->ph / 16) continue;       /* (none: $FFFF, or past the picture) */
        const uint8_t *p = m->pic + (c >> 4) * 16u * 256u + (c & 15) * 16u;
        for (int j = 0; j < 16; ++j)
            for (int i = 0; i < 16; ++i) {
                const uint8_t v = p[j * 256 + i];
                if (v == 255) continue;
                px[j][i] = v == 0x2D || v == 0x3D ? 0x00 : v < 0x80 && (v & 15) >= 13 ? 0x0F : v;   /* (2D and 3D are greys: Turbo Man's) */
            }
    }
}

/* ---- pictures ----------------------------------------------------------------- */
const uint8_t *mm6_rm7_sheet(const char *name, int *w, int *h)
{
    static struct { char name[40]; uint8_t *px; int w, h; } got[256];
    int i = 0;
    while (i < 256 && got[i].name[0] && strcmp(got[i].name, name)) ++i;
    if (i == 256) return NULL;
    if (!got[i].name[0]) {
        char file[64];
        snprintf(got[i].name, sizeof got[i].name, "%s", name);
        snprintf(file, sizeof file, "image/%s.bmp", name);
        if (!picture(file, &got[i].px, &got[i].w, &got[i].h)) got[i].px = NULL;
    }
    *w = got[i].w; *h = got[i].h;
    return got[i].px;
}

/* ---- palette cycles ----------------------------------------------------------- */
int mm6_rm7_cycle(const char *name, Rm7Cycle *c)
{
    char file[64];
    size_t n;
    snprintf(file, sizeof file, "pc/%s.pc", name);
    uint8_t *d = mm6_rm7_file(file, &n);
    memset(c, 0, sizeof *c);
    if (!d) return 0;
    char *p = (char *)d;
    c->frames = (int)strtol(p, &p, 10);
    while (c->rows < RM7_CYCROWS) {
        while (*p == '\r' || *p == '\n' || *p == ' ') ++p;
        int k = 0;
        while (*p >= '0' && *p <= '9' && k < RM7_CYCSTEPS) { c->c[c->rows][k++] = (uint8_t)strtol(p, &p, 10); if (*p == ',') ++p; }
        if (!k) break;
        if (k > c->n) c->n = k;
        for (; k < RM7_CYCSTEPS; ++k) c->c[c->rows][k] = c->c[c->rows][k - 1];   /* (a shorter line: its last one stays) */
        ++c->rows;
    }
    free(d);
    return c->rows > 0;                                  /* (no frames: a stage's rules set the step) */
}

/* ---- at the first use --------------------------------------------------------- */
static void load(void)
{
    static int done;
    if (done) return;
    done = 1;
    if (!load_text(0) || !load_text(1)) return;
    for (int i = 0; i < NSTAGE; ++i) load_map(i);
}
