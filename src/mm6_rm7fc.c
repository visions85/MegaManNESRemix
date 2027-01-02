/* [MM7] Reads Rockman 7 FC's own files (mm6_rm7fc.h).
 *
 * - stg/NAME.dat (little-endian): u32 4000, width and height in px; then for the cells of 16 px, row by row: u16 chip of layer 0,
 *   the same of layer 1, a byte per cell: 0 air, 1 water, 2 spikes, 3 ladder, 15 solid. Rooms are 16 x 14 cells.
 * - image/stg_NAME.bmp: the chips, 16 a row; 8 bit, a palette index is an NES colour (index & $3F; low digit D-F black), those
 *   from $80 on the same colours again for the cycles, 255 transparent.
 * - stg/scenedata.dat, stg/enemydata.dat: text (Shift-JIS, CR LF), every byte ^ $13.
 * - pc/NAME.pc: text, a palette cycle: its frames, then a line per colour with what it becomes. */
#include "mm6_rm7fc.h"
#include "mm6_net.h"
#include "mm6_versions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* (its inflate, for this file alone) */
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

int mm6_inflate(const uint8_t *in, size_t n, uint8_t *out, size_t size)
{
    return n < 0x40000000 && size < 0x40000000 && stbi_zlib_decode_noheader_buffer((char *)out, (int)size, (const char *)in, (int)n) == (int)size;
}
static unsigned le16(const uint8_t *p) { return p[0] | (unsigned)p[1] << 8; }
static uint32_t le32(const uint8_t *p) { return le16(p) | (uint32_t)le16(p + 2) << 16; }

/* ---- the player's files ------------------------------------------------------ */
static const struct { const char *name; uint32_t size, fnv; } k_file[] = {
#include "mm6_rm7fc.inc"
};
enum { NFILE = sizeof k_file / sizeof k_file[0] };
static uint8_t *s_data[NFILE];                           /* each with a 0 behind it */
static int s_have, s_packed, s_looks;

int mm6_rm7_ready(void) { return s_have == NFILE; }
static int wanted(uint32_t size) { for (int i = 0; i < NFILE; ++i) if (k_file[i].size == size && !s_data[i]) return 1; return 0; }
static void take(const uint8_t *d, uint32_t size)        /* (two names may hold the same) */
{
    uint32_t h = 2166136261u;
    for (uint32_t k = 0; k < size; ++k) h = (h ^ d[k]) * 16777619u;
    for (int i = 0; i < NFILE; ++i) {
        if (k_file[i].size != size || k_file[i].fnv != h || s_data[i] || !(s_data[i] = malloc(size + 1u))) continue;
        memcpy(s_data[i], d, size); s_data[i][size] = 0;
        ++s_have;
    }
}
static uint8_t *part(FILE *f, uint32_t at, uint32_t n)
{
    uint8_t *d = at < 0x7FFFFFFF && n && n < 0x4000000 ? malloc(n) : NULL;
    if (d && (fseek(f, (long)at, SEEK_SET) || fread(d, 1, n, f) != n)) { free(d); d = NULL; }
    return d;
}
/* A .zip: the end record (22 bytes, then a comment) names the list, 46 bytes and the names for each file, that the place of its own record */
static void zip(FILE *f, uint32_t size)
{
    const uint32_t tail = size < 0xFFFF + 22 ? size : 0xFFFF + 22;
    uint8_t *e = tail >= 22 ? part(f, size - tail, tail) : NULL, *list = NULL;
    uint32_t n = 0;
    for (uint32_t k = e ? tail - 22 + 1 : 0; k-- > 0;)
        if (le32(e + k) == 0x06054B50u) { n = le32(e + k + 12); list = part(f, le32(e + k + 16), n); break; }
    free(e);
    for (uint32_t p = 0; list && p + 46 <= n && le32(list + p) == 0x02014B50u; p += 46 + le16(list + p + 28) + le16(list + p + 30) + le16(list + p + 32)) {
        const unsigned how = le16(list + p + 10);
        const uint32_t in = le32(list + p + 20), out = le32(list + p + 24), at = le32(list + p + 42);
        if ((how && how != 8) || le16(list + p + 8) & 1 || !wanted(out) || (!how && in != out)) continue;
        uint8_t *head = part(f, at, 30), *raw = head && le32(head) == 0x04034B50u ? part(f, at + 30 + le16(head + 26) + le16(head + 28), in) : NULL;
        uint8_t *d = raw && how ? malloc(out) : NULL;
        if (raw && !how) take(raw, out);
        else if (d && stbi_zlib_decode_noheader_buffer((char *)d, (int)out, (const char *)raw, (int)in) == (int)out) take(d, out);
        free(head); free(raw); free(d);
    }
    free(list);
}
static void look(void *ctx, const char *path, const char *name, uint32_t size)
{
    uint8_t head[8] = {0};
    (void)ctx; (void)name;
    FILE *f = mm6_rm7_ready() ? NULL : fopen(path, "rb");
    if (!f) return;
    if (fread(head, 1, sizeof head, f) == sizeof head && !memcmp(head, "PK\3\4", 4)) zip(f, size);
    else if (!memcmp(head, "7z\xBC\xAF", 4) || !memcmp(head, "Rar!", 4) || !memcmp(head + 2, "-lh", 3)) ++s_packed;
    else if (wanted(size)) { uint8_t *d = part(f, 0, size); if (d) take(d, size); free(d); }
    fclose(f);
}
int mm6_rm7_set_dir(const char *dir)
{
    for (int i = 0; i < NFILE; ++i) { free(s_data[i]); s_data[i] = NULL; }
    s_have = s_packed = s_looks = 0;
    mm6_files_walk(dir, 0, &s_looks, look, NULL);
    if (mm6_rm7_ready()) {
        uint32_t h = 2166136261u;
        for (int i = 0; i < NFILE; ++i) h = (h ^ k_file[i].fnv) * 16777619u;
        mm6_net_file(h);
        return 1;
    }
    fprintf(stderr, "[crossover] %d of Rockman 7 FC's %d files are in %s\n", s_have, NFILE, dir);
    for (int i = 0, told = 0; s_have && i < NFILE && told < 8; ++i) if (!s_data[i]) { fprintf(stderr, "[crossover]   missing or changed: %s\n", k_file[i].name); ++told; }
    return 0;
}
int mm6_rm7_found(void) { return s_have ? RM7_PART : s_packed ? RM7_PACKED : s_looks >= 20000 ? RM7_HUGE : RM7_NOTHING; }

uint8_t *mm6_rm7_file(const char *name, size_t *size)
{
    if (!mm6_rm7_ready()) return NULL;
    for (int i = 0; i < NFILE; ++i) {
        if (strcmp(k_file[i].name, name)) continue;
        uint8_t *d = malloc(k_file[i].size + 1u);
        if (!d) return NULL;
        memcpy(d, s_data[i], k_file[i].size + 1u);
        if (size) *size = k_file[i].size;
        return d;
    }
    fprintf(stderr, "[crossover] Rockman 7 FC's %s is not in the list (tools/crossover/mm7/files.py)\n", name);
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
enum { SHEETS = NFILE + 16 };                            /* (no picture is without a place) */
static uint8_t *cut(const uint8_t *p, int pitch, int x, int y, int w, int h)
{
    uint8_t *d = malloc((size_t)w * (size_t)h);
    for (int j = 0; d && j < h; ++j) memcpy(d + j * w, p + (y + j) * pitch + x, (size_t)w);
    return d;
}
/* The pictures the remix puts together from its own: a pose out of rockman.bmp, one link of the chain, the ice half of the fire bars; the robot on its
 * tyres as the game draws it ($478D3C): cells of 32 x 80, in rows with 3, 2 and 1 tyres (the part's middle picture, 14 px apart), its pictures 0-2;
 * Beat behind the cage's bars, then the same with him turned round; Mega Man beaten (rival_worn). 0: NAME is none of them */
static int made(const char *name, uint8_t **px, int *w, int *h)
{
    static const struct { const char *name, *of; int x, y, w, h; } k_cut[] = {
        {"rockman_ice", "rockman", 224, 1984, 64, 32}, {"rockman_fire", "rockman", 224, 2016, 96, 32}, {"jail_link", "jail_chain", 4, 3, 8, 8}, {"firebar_i", "firebar", 0, 64, 96, 64}};
    static const char *const k_tyre[][2] = {{"twheel_3", "twheel"}, {"twheel_a_3", "twheel_a"}, {"twheel_b_3", "twheel_b"}};
    int W, H, W2, H2;
    *px = NULL;
    for (size_t i = 0; i < sizeof k_cut / sizeof k_cut[0]; ++i) {
        if (strcmp(k_cut[i].name, name)) continue;
        const uint8_t *p = mm6_rm7_sheet(k_cut[i].of, &W, &H);
        *w = k_cut[i].w; *h = k_cut[i].h;
        if (p && k_cut[i].x + *w <= W && k_cut[i].y + *h <= H) *px = cut(p, W, k_cut[i].x, k_cut[i].y, *w, *h);
        return 1;
    }
    for (size_t i = 0; i < sizeof k_tyre / sizeof k_tyre[0]; ++i) {
        if (strcmp(k_tyre[i][0], name)) continue;
        const uint8_t *p = mm6_rm7_sheet(k_tyre[i][1], &W, &H), *tyre = mm6_rm7_sheet("twheel_part", &W2, &H2);
        *w = 96; *h = 240;
        if (!p || !tyre || W != 96 || H < 32 || W2 != 96 || H2 != 16 || !(*px = malloc(96 * 240))) return 1;
        memset(*px, 255, 96 * 240);
        for (int r = 0; r < 3; ++r) {
            for (int y = 0; y < 32; ++y) memcpy(*px + (r * 80 + y) * 96, p + y * 96, 96);
            for (int k = 0; k < 3 - r; ++k)
                for (int y = 0; y < 16; ++y)
                    for (int x = 0; x < 96; ++x) { const uint8_t v = tyre[y * 96 + 32 + x % 32]; if (v != 255) (*px)[(r * 80 + 24 + 14 * k + y) * 96 + x] = v; }
        }
        return 1;
    }
    if (!strcmp(name, "rival_worn")) {                   /* Mega Man beaten by Bass (mm6_b7_forte.h, _super.h): he stands, his eyes shut by turns, with the steam and the sweat (colour $20) of Bass beaten; then the same in the Super Adapter */
        static const struct { const char *of; int cols, cell, stands; } k[2] = {{"wily1forte", 5, 45, 13}, {"superforte", 6, 60, 481}};
        const uint8_t *r = mm6_rm7_sheet("rockman", &W, &H);
        *w = 320; *h = 32;
        if (!r || W != 384 || H < 41 * 32 || !(*px = malloc(320 * 32))) return 1;
        for (int i = 0; i < 10; ++i) {
            const uint8_t *b = mm6_rm7_sheet(k[i / 5].of, &W2, &H2);
            const int c = k[i / 5].cell + i % 5, m = k[i / 5].stands + (i % 5 == 2 || i % 5 == 3), bx = c % k[i / 5].cols * 48 + 8, by = c / k[i / 5].cols * 48 + 16;
            if (!b || W2 != k[i / 5].cols * 48 || by + 32 > H2) { free(*px); *px = NULL; return 1; }
            for (int y = 0; y < 32; ++y) for (int x = 0; x < 32; ++x) (*px)[y * 320 + i * 32 + x] = b[(by + y) * W2 + bx + x] == 0x20 ? 0x30 : r[(m / 12 * 32 + y) * W + m % 12 * 32 + x];
        }
        return 1;
    }
    if (strcmp(name, "beat_jail")) return 0;
    const uint8_t *p = mm6_rm7_sheet("beat", &W, &H), *jail = mm6_rm7_sheet("jail", &W2, &H2);
    *w = 256; *h = 32;
    if (!p || !jail || W != 128 || H != 32 || W2 != 64 || H2 != 48 || !(*px = malloc(256 * 32))) return 1;
    for (int y = 0; y < 32; ++y)
        for (int x = 0; x < 256; ++x) {
            const int c = x / 32 % 4, i = x % 32;
            (*px)[y * 256 + x] = jail[(8 + y) * 64 + 16 + i] == 255 ? p[y * 128 + c * 32 + (x < 128 ? i : 31 - i)] : 255;
        }
    return 1;
}
const uint8_t *mm6_rm7_sheet(const char *name, int *w, int *h)
{
    static struct { char name[40]; uint8_t *px; int w, h; } got[SHEETS];
    int i = 0;
    if (!mm6_rm7_ready()) return NULL;
    while (i < SHEETS && got[i].name[0] && strcmp(got[i].name, name)) ++i;
    if (i == SHEETS) return NULL;
    if (!got[i].name[0]) {
        char file[64];
        snprintf(got[i].name, sizeof got[i].name, "%s", name);
        snprintf(file, sizeof file, "image/%s.bmp", name);
        /* (made() asks for others here, into places of their own: this one has its name already) */
        if (!made(name, &got[i].px, &got[i].w, &got[i].h) && !picture(file, &got[i].px, &got[i].w, &got[i].h)) got[i].px = NULL;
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
    if (done || !mm6_rm7_ready()) return;
    done = 1;
    if (!load_text(0) || !load_text(1)) return;
    for (int i = 0; i < NSTAGE; ++i) load_map(i);
}
