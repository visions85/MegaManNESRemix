/* mm6_versions.c - which game a file is, whatever its header, release or place (user, 2026-12-26: "people are having issues with
 * getting their roms recognized ... maybe we should add support for other versions").
 *
 * A game that is nearly the USA one is put back to the USA bytes as it is read (mm6_versions.inc, written by
 * tools/crossover/versions/versions.py): nothing behind this file knows other versions, and an online match sees the same data on both
 * computers. The NES releases of Europe and Japan have their data at other places; they are only named. */
#include "mm6_versions.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "mm6_versions.inc"

#define COUNT(a) (sizeof(a) / sizeof *(a))
enum { NES_MAX = 0x400000, WII_MAX = 0x1800000, DEPTH = 6, LOOKS = 20000, NAME = 24 };
static uint32_t fnv_more(uint32_t h, const uint8_t *p, size_t n) { while (n--) h = (h ^ *p++) * 16777619u; return h; }
static uint32_t fnv(const uint8_t *p, size_t n) { return fnv_more(2166136261u, p, n); }
static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }

static uint8_t *read_part(const char *path, uint32_t at, uint32_t n)
{
    FILE *f = fopen(path, "rb");
    uint8_t *d = f && n ? malloc(n) : NULL;
    if (d && (fseek(f, (long)at, SEEK_SET) || fread(d, 1, n, f) != n)) { free(d); d = NULL; }
    if (f) fclose(f);
    return d;
}

/* ---- back to the USA bytes ------------------------------------------------ */
static int fix_for(size_t size, uint32_t h)
{
    for (size_t i = 0; i < COUNT(k_fix); ++i) if (k_fix[i].from_size == size && k_fix[i].from == h) return (int)i;
    return -1;
}
static uint32_t leb(const uint8_t **p) { uint32_t v = 0; for (int s = 0;; s += 7) { const uint8_t b = *(*p)++; v |= (uint32_t)(b & 127) << s; if (b < 128) return v; } }
static uint8_t *fixed(int i, const uint8_t *from)      /* (from has the entry's size and hash: the delta fits it) */
{
    uint8_t *to = malloc(k_fix[i].size);
    const uint8_t *p = k_delta + k_fix[i].delta;
    for (uint32_t a = 0, b = 0; to && b < k_fix[i].size;) {
        const uint32_t copy = leb(&p), drop = leb(&p), add = leb(&p);
        if (a + copy > k_fix[i].from_size || b + copy + add > k_fix[i].size) { free(to); return NULL; }
        memcpy(to + b, from + a, copy); a += copy + drop; b += copy;
        memcpy(to + b, p, add); p += add; b += add;
    }
    if (to && fnv(to, k_fix[i].size) != k_fix[i].fnv) { free(to); to = NULL; }
    return to;
}

/* ---- Mega Man 1-6 --------------------------------------------------------- */
static int packed(const uint8_t *d, size_t n) { return n >= 6 && (!memcmp(d, "PK\3\4", 4) || !memcmp(d, "7z\xBC\xAF\x27\x1C", 6) || !memcmp(d, "Rar!", 4)); }
/* the data of a known game at the start of d; more may follow (padding, the PlayChoice-10's own program) */
static int known(const uint8_t *d, size_t n, Mm6RomFact *fact, int *base, int *fix)
{
    static const uint32_t k_size[] = {0x20000, 0x40000, 0x60000, 0x80000};
    uint32_t h = 2166136261u, at = 0;
    for (size_t s = 0; s < COUNT(k_size) && k_size[s] <= n; ++s) {
        h = fnv_more(h, d + at, k_size[s] - at); at = k_size[s];
        for (size_t i = 0; i < COUNT(k_base); ++i)
            if (k_base[i].size == at && k_base[i].fnv == h) { *fact = (Mm6RomFact){MM6_ROM_USA, k_base[i].game, "", 0}; *base = (int)i; *fix = -1; return 1; }
        const int f = fix_for(at, h);
        for (size_t i = 0; f >= 0 && i < COUNT(k_base); ++i)
            if (k_base[i].size == k_fix[f].size && k_base[i].fnv == k_fix[f].fnv) { *fact = (Mm6RomFact){MM6_ROM_USA, k_fix[f].game, k_fix[f].label, 0}; *base = (int)i; *fix = f; return 1; }
        for (size_t i = 0; i < COUNT(k_other); ++i)
            if (k_other[i].size == at && k_other[i].fnv == h) { *fact = (Mm6RomFact){MM6_ROM_OTHER, k_other[i].game, k_other[i].label, 0}; return 0; }
    }
    return 0;
}
uint8_t *mm6_rom_read(const char *path, size_t *size, Mm6RomFact *fact)
{
    Mm6RomFact none;
    if (!fact) fact = &none;
    *fact = (Mm6RomFact){MM6_ROM_UNKNOWN, 0, "", 0};
    *size = 0;
    FILE *f = fopen(path, "rb");
    long n = f && !fseek(f, 0, SEEK_END) ? ftell(f) : -1;
    uint8_t *d = n > 0 && n <= NES_MAX ? malloc((size_t)n) : NULL;
    if (d && (fseek(f, 0, SEEK_SET) || fread(d, 1, (size_t)n, f) != (size_t)n)) { free(d); d = NULL; }
    if (f) fclose(f);
    if (!d) return NULL;
    *size = (size_t)n;
    if (packed(d, (size_t)n)) { fact->kind = MM6_ROM_PACKED; return d; }
    /* behind the header, behind a trainer too, or from the start: a file without a header */
    const int head = n > 16 && !memcmp(d, "NES\x1a", 4);
    const size_t at[2] = {head ? 16 : 0, head && d[6] & 4 ? 16 + 512 : 0};
    for (int i = 0, base, fix; i < 2; ++i) {
        if ((i && !at[i]) || at[i] >= (size_t)n || !known(d + at[i], (size_t)n - at[i], fact, &base, &fix)) continue;
        const uint32_t len = k_base[base].size;
        uint8_t *image = calloc(1, 16 + (size_t)len), *data = fix < 0 ? NULL : fixed(fix, d + at[i]);
        if (!image || (fix >= 0 && !data)) { free(image); free(data); free(d); *size = 0; return NULL; }
        memcpy(image, k_base[base].head, 8);
        memcpy(image + 16, data ? data : d + at[i], len);
        fact->plain = (size_t)n == 16 + (size_t)len && !memcmp(image, d, (size_t)n);
        free(data); free(d);
        *size = 16 + (size_t)len;
        return image;
    }
    return d;
}
uint8_t *mm6_rom_payload(const char *path, int game, size_t size)
{
    size_t n;
    Mm6RomFact fact;
    uint8_t *d = mm6_rom_read(path, &n, &fact);
    if (!d || fact.kind != MM6_ROM_USA || fact.game != game || n != 16 + size) { free(d); return NULL; }
    memmove(d, d + 16, size);
    return d;
}

/* ---- Mega Man 9 and 10 ---------------------------------------------------- */
typedef struct { uint16_t file; int16_t fix; uint32_t at, size, h; } Entry;   /* size, h: as it lies there; fix: its line of k_fix, -1 none */
typedef struct { char **file; Entry *e; int files, n, cap, looks, archives, stages, wads, zips, crypts; } Index;
static Index s_ix[2];
static Index *ix_of(int game) { return &s_ix[game == 10]; }

static int ends(const char *s, const char *with)
{
    const size_t n = strlen(s), k = strlen(with);
    if (n <= k) return 0;
    for (size_t i = 0; i < k; ++i) { char c = s[n - k + i]; if (c >= 'A' && c <= 'Z') c = (char)(c + 32); if (c != with[i]) return 0; }
    return 1;
}
static int data_name(const char *s) { return ends(s, ".bin") || ends(s, ".brsar"); }   /* everything the remix reads */
static int stage_name(const char *s) { return strlen(s) == 8 && (s[0] | 32) == 's' && (s[1] | 32) == 't' && (s[2] == '0' || s[2] == '1') && ends(s, ".bin"); }
static int content_name(const char *s)                  /* "0000000d", "0000000d.app", "02_0000000d.app": a content of the Wii shop */
{
    size_t n = strlen(s);
    if (ends(s, ".app")) n -= 4;
    if (n == 11 && s[2] == '_') { s += 3; n -= 3; }
    if (n != 8) return 0;
    for (int i = 0; i < 8; ++i) if (!strchr("0123456789abcdefABCDEF", s[i])) return 0;
    return 1;
}
static int keep_path(Index *x, const char *path)
{
    if (x->files >= 0xFFFF) return -1;
    char **more = realloc(x->file, (size_t)(x->files + 1) * sizeof *more);
    if (!more) return -1;
    x->file = more;
    if (!(x->file[x->files] = malloc(strlen(path) + 1))) return -1;
    strcpy(x->file[x->files], path);
    return x->files++;
}
static void add(Index *x, int file, const char *name, uint32_t at, const uint8_t *d, uint32_t size)
{
    const uint32_t h = fnv(d, size);
    x->stages += stage_name(name);
    for (int i = 0; i < x->n; ++i) if (x->e[i].h == h && x->e[i].size == size) return;   /* (the same file, unpacked and in its archive) */
    if (x->n == x->cap) {
        Entry *more = realloc(x->e, (size_t)(x->cap + 256) * sizeof *more);
        if (!more) return;
        x->e = more; x->cap += 256;
    }
    x->e[x->n++] = (Entry){(uint16_t)file, (int16_t)fix_for(size, h), at, size, h};
}
/* a U8 archive: the root node's place, then 12-byte nodes (1 folder / 0 file and the name's place; data; size), then the names */
static void archive(Index *x, const char *path, const uint8_t *d, uint32_t n)
{
    const uint32_t root = be32(d + 4), nodes = root <= n && n - root >= 12 ? be32(d + root + 8) : 0;
    int file = -1;
    if (!nodes || nodes > 4096 || nodes * 12 > n - root) return;
    ++x->archives;
    const uint32_t names = root + nodes * 12;
    for (uint32_t i = 1; i < nodes; ++i) {
        const uint8_t *q = d + root + i * 12;
        const uint32_t s = be32(q) & 0xFFFFFF, at = be32(q + 4), size = be32(q + 8);
        if (q[0] || s >= n - names || at > n || size > n - at || !size) continue;
        char name[NAME];
        uint32_t c = 0;
        while (c < NAME - 1 && names + s + c < n && d[names + s + c]) { name[c] = (char)d[names + s + c]; ++c; }
        name[c] = 0;
        if (!data_name(name)) continue;
        if (file < 0 && (file = keep_path(x, path)) < 0) return;
        add(x, file, name, at, d + at, size);
    }
}
static void look(void *ctx, const char *path, const char *name, uint32_t size)
{
    Index *x = ctx;
    uint8_t head[8] = {0};
    FILE *f = size >= 32 ? fopen(path, "rb") : NULL;
    const int got = f && fread(head, 1, 8, f) == 8;
    if (f) fclose(f);
    if (!got) return;
    const int u8 = be32(head) == 0x55AA382D;
    if (be32(head) == 0x20 && (!memcmp(head + 4, "Is", 2) || !memcmp(head + 4, "ib", 2))) { ++x->wads; return; }
    if (packed(head, 8)) { ++x->zips; return; }
    if (!u8 && !data_name(name)) { x->crypts += content_name(name); return; }
    uint8_t *d = size <= WII_MAX ? read_part(path, 0, size) : NULL;
    if (!d) return;
    if (u8) archive(x, path, d, size);
    else { const int file = keep_path(x, path); if (file >= 0) add(x, file, name, 0, d, size); }
    free(d);
}
void mm6_files_walk(const char *dir, int depth, int *looks, void (*file)(void *, const char *, const char *, uint32_t), void *ctx)
{
    DIR *d = opendir(dir);
    struct dirent *e;
    while (d && *looks < LOOKS && (e = readdir(d))) {
        char path[1100];
        struct stat st;
        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
        ++*looks;
        if (snprintf(path, sizeof path, "%s/%s", dir, e->d_name) >= (int)sizeof path || stat(path, &st)) continue;
        if (S_ISDIR(st.st_mode)) { if (depth < DEPTH) mm6_files_walk(path, depth + 1, looks, file, ctx); }
        else if (S_ISREG(st.st_mode) && st.st_size > 0 && st.st_size < 0x7FFFFFFF) file(ctx, path, e->d_name, (uint32_t)st.st_size);
    }
    if (d) closedir(d);
}
static void search(Index *x, const char *dir) { mm6_files_walk(dir, 0, &x->looks, look, x); }
static const Entry *entry(const Index *x, uint32_t size, uint32_t h)
{
    for (int i = 0; i < x->n; ++i) {
        const Entry *e = &x->e[i];
        if ((e->fix < 0 ? e->h : k_fix[e->fix].fnv) == h && (!size || (e->fix < 0 ? e->size : k_fix[e->fix].size) == size)) return e;
    }
    return NULL;
}
void mm6_wii_close(int game)
{
    Index *x = ix_of(game);
    for (int i = 0; i < x->files; ++i) free(x->file[i]);
    free(x->file); free(x->e);
    memset(x, 0, sizeof *x);
}
static const uint32_t k_own[2] = {0x39A71F3Fu, 0xAB30C019u};          /* wsc_nrm.bin, the enemies' places: in the game itself */
static const uint32_t k_dlc[2][4] = {{0xD96BAF13u, 0x0C19F672u, 0x397DC1B2u, 0x3DEAD8C0u}, {0x8397E37Eu, 0x439D3EE1u, 0xA45FE976u, 0x6AAAB8C9u}};   /* one file of each download */
static int all_dlc(int game) { for (int i = 0; i < 4; ++i) if (!entry(ix_of(game), 0, k_dlc[game == 10][i])) return 0; return 1; }
void mm6_wii_open(int game, const char *dir)
{
    /* the downloads may also lie in a folder "dlc" beside the one named, or beside that one's; or in "NAME (DLC)" */
    static const char *const k_beside[] = {"/../dlc", "/../../dlc", " (DLC)"};
    Index *x = ix_of(game);
    mm6_wii_close(game);
    search(x, dir);
    if (!entry(x, 0, k_own[game == 10])) return;
    size_t len = strlen(dir);
    while (len > 1 && (dir[len - 1] == '/' || dir[len - 1] == '\\')) --len;
    for (size_t i = 0; i < COUNT(k_beside) && !all_dlc(game); ++i) {
        char path[1100];
        if (snprintf(path, sizeof path, "%.*s%s", (int)len, dir, k_beside[i]) < (int)sizeof path) search(x, path);
    }
}
uint8_t *mm6_wii_file(int game, uint32_t size, uint32_t h, uint32_t *got)
{
    const Index *x = ix_of(game);
    const Entry *e = entry(x, size, h);
    uint8_t *d = e ? read_part(x->file[e->file], e->at, e->size) : NULL;
    if (!d || fnv(d, e->size) != e->h) { free(d); return NULL; }        /* (it changed since the search) */
    if (e->fix >= 0) { uint8_t *to = fixed(e->fix, d); free(d); d = to; }
    if (d && got) *got = e->fix < 0 ? e->size : k_fix[e->fix].size;
    return d;
}
int mm6_wii_found(int game)
{
    const Index *x = ix_of(game);
    if (entry(x, 0, k_own[game == 10])) return MM6_WII_PART;
    if (entry(x, 0, k_own[game != 10])) return MM6_WII_SWAPPED;
    if (x->stages) return MM6_WII_PART;
    if (x->wads) return MM6_WII_WAD;
    if (x->zips) return MM6_WII_ZIP;
    if (x->crypts > 2 && !x->archives) return MM6_WII_CRYPT;            /* (unpacked, two of a game's contents are no archives) */
    return x->looks >= LOOKS ? MM6_WII_HUGE : MM6_WII_NOTHING;
}
