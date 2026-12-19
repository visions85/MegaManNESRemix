/* [MM9] Objects of the Mega Man 9 stages (crossover 76-83). So far Concrete Man's moving blocks and items.
 *
 * The data: three more of the player's own MM9 (WiiWare, USA) files, beside the stage files, checked by FNV.
 * Only ids, offsets and numbers are in this source. All big-endian:
 * - wsc_nrm.bin, part = stage number (st01 = 1): u32 spawn count, u32 offset of the spawns, u32 their end, ...;
 *   at 16 the 12-byte types (u32 type id first); a spawn is four u16: 0, x, y (stage px), type index;
 * - obj_dat.bin, part = sprite set: u32 offset of the layouts and of the motions, both from the part's start + 4.
 *   Layouts: per frame u16 offset (from the layouts), u8 sprites, u8 0; a sprite is u16 tile, u8 size ($00 8x8,
 *   $11 32x16; others not met yet), u8 attribute, s8 x, s8 y of its top left from the object, the front one first.
 *   Motions: per motion u16 offset, u8 0, u8 last step; a step is u8 frame, u8 ticks;
 * - obj_fnt.bin, part = sprite set: 20-byte header (u16 at 4 = tile bytes / 8), 4bpp tiles, one RGB565 palette.
 *   The tiles draw with colours 13-15 (NES colours 1-3).
 * MM9's stage rooms are 14 rows, MM6's pages 15: a room sits one row down (mm6_crossover9.c), so do its objects.
 *
 * Moving blocks (type ids $01050400 UP_BLOCK, $01050401 DOWN_BLOCK; DOL: definition $8027F888, states $800CBCB8 /
 * $800CBE84, sprite sets $19 / $1A): solid, still until stood on; then the block dips 3 px for 8 frames, snaps
 * back and leaves upwards / downwards at 1.5 px/f, +$20/256 a frame up to $5C0/256, through the terrain, and is
 * gone 8 px outside the view (MM6 spawns it again when its place scrolls back in). The light blinks while it waits
 * and while it moves (frames 0 and 1, 8 ticks each), not while it dips. MM9 sets the block 1 px lower than its
 * placement; MM6 draws every sprite 1 px low, so that is left out. MM9's sounds ($38 / $39) are not here yet.
 * State: phase (below), timer = the dip, aux = the light's tick, vy; all in the object's RAM. */
#include "mm6_enemies9x.h"
#include "mm6_crossover.h"
#include "mm6_crossover9.h"
#include "mm6_select.h"
#include "mm6_shop.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NST MM6X_MM9_STAGES
enum { T_UP = 1, T_DOWN = 2 };                          /* our kind numbers (Mm2Kind.type) */
enum { MAXK = 32, MAXF = 256, MAXS = 2048, MAXT = 1024, MAXO = 96, MAXR = 24, MAXC = 1024 };
static const struct { uint32_t id; uint8_t type, w, h, set; const char *name; } k_type[] = {
    {0x01050400u, T_UP, 32, 16, 0x19, "MM9 up block"},
    {0x01050401u, T_DOWN, 32, 16, 0x1A, "MM9 down block"},
};
#define NTYPE ((int)(sizeof k_type / sizeof k_type[0]))
/* Items (type ids $020600xx) are MM6's own pickups: our type number is $E0 + xx. The screws ($07 / $08) are E-tank
 * objects of their own kinds (mm6_tanks.c, mm6_shop.c), there when the shop is. */
enum { T_ITEM = 0xE0 };
int mm6_en9x_item(uint8_t type)
{
    switch (type) {
    case T_ITEM + 0: return 0x38;                       /* small / large life */
    case T_ITEM + 1: return 0x39;
    case T_ITEM + 3: return 0x4A;                       /* large weapon energy */
    case T_ITEM + 4: return 0x37;                       /* 1-UP */
    case T_ITEM + 7: case T_ITEM + 8: return mm6_shop_loaded() ? 0x1D : -1;
    default: return -1;
    }
}

/* ---- the files ------------------------------------------------------------ */
enum { F_WSC, F_DAT, F_FNT, NFILE };
static const struct { const char *name; uint32_t size, fnv; } k_file[NFILE] = {
    {"wsc_nrm.bin", 24604, 0x39a71f3fu}, {"obj_dat.bin", 87320, 0x0d524783u}, {"obj_fnt.bin", 344864, 0x662cf3fcu}};
static uint8_t *s_file[NFILE];

static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static unsigned be16(const uint8_t *p) { return (unsigned)p[0] << 8 | p[1]; }

int mm6_en9x_load(const char *dir)
{
    for (int i = 0; i < NFILE; ++i) {
        char path[1100];
        uint32_t n = k_file[i].size, h = 2166136261u;
        if (snprintf(path, sizeof path, "%s/%s", dir, k_file[i].name) >= (int)sizeof path) return 0;
        FILE *f = fopen(path, "rb");
        uint8_t *d = f ? malloc(n) : NULL;
        int ok = d && fread(d, 1, n, f) == n && fgetc(f) == EOF;
        if (f) fclose(f);
        for (uint32_t b = 0; ok && b < n; ++b) h = (h ^ d[b]) * 16777619u;
        if (!ok || h != k_file[i].fnv) {
            free(d);
            fprintf(stderr, "[crossover] %s is missing or not Mega Man 9 (USA, WiiWare)'s: its stages have no objects\n", path);
            return 0;
        }
        free(s_file[i]);
        s_file[i] = d;
    }
    return 1;
}
/* part i of file f: its data, *len its length */
static const uint8_t *part(int f, unsigned i, uint32_t *len)
{
    const uint8_t *d = s_file[f];
    uint32_t size = k_file[f].size;
    if (!d || i >= be32(d) || 4 + 4 * (i + 2) > size) return NULL;
    uint32_t a = be32(d + 4 + 4 * i) >> 1, b = be32(d + 8 + 4 * i) >> 1;
    if (a > b || b > size) return NULL;
    *len = b - a;
    return d + a;
}

const uint8_t *mm6_en9x_part(int fnt, unsigned set, uint32_t *len) { return part(fnt ? F_FNT : F_DAT, set, len); }

/* ---- the built data --------------------------------------------------------- */
static Mm2Kind s_kind[MAXK];
static Mm2Frame s_frame[MAXF];
static Mm2Spr s_spr[MAXS];
static Mm2Anim s_anim[MAXK];
static Mm2Tile s_tile[MAXT];
static uint8_t s_chr[MAXC * 16];
static unsigned s_nk, s_nf, s_ns, s_na, s_nt, s_nc;
static struct {
    Mm2Stage def;
    Mm2Obj obj[MAXO];
    Mm2Room room[MAXR];
    uint16_t kind[30];
    uint8_t ok;
} s_st[NST];

int mm6_en9x_ready(int k) { return mm6x_is_mm9(k) && s_st[mm6x_mm9_stage(k)].ok; }
const Mm2Stage *mm6_en9x_stage(int k) { return &s_st[mm6x_mm9_stage(k)].def; }
const Mm2Obj *mm6_en9x_obj(int k, unsigned i) { return &s_st[mm6x_mm9_stage(k)].obj[i]; }
const Mm2Room *mm6_en9x_room(int k, unsigned r) { return &s_st[mm6x_mm9_stage(k)].room[r]; }
unsigned mm6_en9x_stage_kind(int k, unsigned i) { return s_st[mm6x_mm9_stage(k)].kind[i]; }
const Mm2Kind *mm6_en9x_kind(unsigned i) { return i - MM6_EN9X_KBASE < s_nk ? &s_kind[i - MM6_EN9X_KBASE] : NULL; }
const Mm2Frame *mm6_en9x_frame(unsigned i) { return i - MM6_EN9X_FBASE < s_nf ? &s_frame[i - MM6_EN9X_FBASE] : NULL; }
const Mm2Spr *mm6_en9x_spr(unsigned i) { return i - MM6_EN9X_SBASE < s_ns ? &s_spr[i - MM6_EN9X_SBASE] : NULL; }
const Mm2Anim *mm6_en9x_anim(unsigned i) { return i - MM6_EN9X_ABASE < s_na ? &s_anim[i - MM6_EN9X_ABASE] : NULL; }
const Mm2Tile *mm6_en9x_tile(unsigned i) { return i - MM6_EN9X_TBASE < s_nt ? &s_tile[i - MM6_EN9X_TBASE] : NULL; }
const uint8_t *mm6_en9x_chr(void) { return s_chr; }

/* sprite tile t (4bpp) as an NES tile; its index, or -1 */
static int add_tile(const uint8_t *t)
{
    uint8_t b[16];
    for (int y = 0; y < 8; ++y) {
        unsigned lo = 0, hi = 0;
        for (int x = 0; x < 8; ++x) {
            unsigned c = t[y * 4 + x / 2] >> (x & 1 ? 0 : 4) & 15;
            if (c && c < 13) return -1;
            if (c) c -= 12;
            lo = lo << 1 | (c & 1); hi = hi << 1 | c >> 1;
        }
        b[y] = (uint8_t)lo; b[y + 8] = (uint8_t)hi;
    }
    for (unsigned i = 0; i < s_nc; ++i) if (!memcmp(s_chr + i * 16, b, 16)) return (int)i;
    if (s_nc == MAXC) return -1;
    memcpy(s_chr + s_nc * 16, b, 16);
    return (int)s_nc++;
}

/* The kind of k_type[t]: every frame of its sprite set. Sprites get attribute row 2 + r; a tile's id is $A0 + its
 * place in the stage's list ids[] (*nid long). 0 = not decoded. */
static int make_kind(int s, int t, int r, uint16_t ids[96], int *nid)
{
    uint32_t nd, nf;
    const uint8_t *d = part(F_DAT, k_type[t].set, &nd), *f = part(F_FNT, k_type[t].set, &nf);
    if (!d || !f || nd < 8 || nf < 20 || s_nk == MAXK) return 0;
    uint32_t lay = be32(d) + 4, tiles = be16(f + 4) * 8u;
    if (lay + 4 > nd || 20 + tiles > nf) return 0;
    Mm2Kind *kd = &s_kind[s_nk];
    memset(kd, 0, sizeof *kd);
    kd->type = k_type[t].type; kd->game = 9; kd->name = k_type[t].name; kd->hp = 0x7F;
    kd->hit_w = k_type[t].w; kd->hit_h = k_type[t].h;
    kd->frame = (uint16_t)(MM6_EN9X_FBASE + s_nf); kd->anim = (uint16_t)(MM6_EN9X_ABASE + s_na); kd->nanims = 1;
    unsigned frames = be16(d + lay) / 4;
    if (!frames || frames > 64 || lay + 4 * frames > nd) return 0;
    for (unsigned i = 0; i < frames; ++i) {
        const uint8_t *e = d + lay + 4 * i;
        uint32_t at = lay + be16(e);
        if (at + 6u * e[2] > nd || s_nf == MAXF) return 0;
        Mm2Frame *fr = &s_frame[s_nf++];
        fr->spr = MM6_EN9X_SBASE + s_ns; fr->n = 0; fr->dur = 8;
        for (unsigned q = 0; q < e[2]; ++q) {
            const uint8_t *sp = d + at + 6 * q;
            int cols = sp[2] == 0x11 ? 4 : 1, rows = sp[2] == 0x11 ? 2 : 1;
            if ((sp[2] && sp[2] != 0x11) || sp[3]) return 0;
            for (int c = 0; c < cols * rows; ++c) {
                uint32_t src = (be16(sp) + (unsigned)c) * 32u;
                int id = src + 32 > tiles ? -1 : add_tile(f + 20 + src), j = 0;
                if (id < 0 || s_ns == MAXS) return 0;
                while (j < *nid && ids[j] != id) ++j;
                if (j == 96) return 0;
                if (j == *nid) ids[(*nid)++] = (uint16_t)id;
                Mm2Spr *o = &s_spr[s_ns++];
                o->x = (int8_t)((int8_t)sp[4] + c % cols * 8); o->y = (int8_t)((int8_t)sp[5] + c / cols * 8);
                o->chr = (uint8_t)(0xA0 + j); o->attr = (uint8_t)(2 + r);
                fr->n++;
            }
        }
    }
    kd->frames = (uint8_t)frames;
    Mm2Anim *a = &s_anim[s_na++];
    a->id = 0; a->first = 0; a->n = kd->frames;
    s_st[s].kind[s_st[s].def.nkinds++] = (uint16_t)(MM6_EN9X_KBASE + s_nk++);
    return 1;
}
static int set_colours(int t, uint8_t c[3])
{
    uint32_t n;
    const uint8_t *f = part(F_FNT, k_type[t].set, &n);
    uint32_t pal = f && n >= 20 ? 20 + be16(f + 4) * 8u : 0;
    if (!pal || pal + 32 > n) return 0;
    for (int i = 0; i < 3; ++i) {
        unsigned v = be16(f + pal + 2 * (13 + i));
        c[i] = mm6_select_nes_color((int)(v >> 11) * 255 / 31, (int)(v >> 5 & 63) * 255 / 63, (int)(v & 31) * 255 / 31);
    }
    return 1;
}

static int build(int s)
{
    const M4Layout *L = mm6x9_layout(s);
    memset(&s_st[s], 0, sizeof s_st[s]);
    Mm2Stage *g = &s_st[s].def;
    static const char *const names[NST] = {"magma", "hornet", "galaxy", "tornado", "jewel", "splash", "plug", "concrete"};
    g->name = names[s];
    uint32_t n;
    const uint8_t *w = part(F_WSC, (unsigned)s + 1, &n);
    if (!L || !w || n < 16) return 0;
    uint32_t p = be32(w + 4), end = be32(w + 8);
    if (p < 16 || p > end || end > n) return 0;
    int row[NTYPE], nid = 0, nrow = 0;
    uint8_t pal[2][3];
    uint16_t ids[96];
    for (int t = 0; t < NTYPE; ++t) row[t] = -1;
    for (; p + 8 <= end; p += 8) {
        unsigned x = be16(w + p + 2), y = be16(w + p + 4), ty = be16(w + p + 6);
        if (16 + 12 * (ty + 1) > be32(w + 4)) continue;
        int t = 0, page = mm6x9_page_of(s, (int)(x >> 8), (int)(y / 224));
        uint32_t id = be32(w + 16 + 12 * ty);
        while (t < NTYPE && k_type[t].id != id) ++t;
        if (page < 0) continue;                          /* a room off the route */
        if (id >> 8 == 0x020600u && id % 256 < 16 && mm6_en9x_item((uint8_t)(T_ITEM + id % 256)) >= 0) {
            if (g->nobj == MAXO) return 0;
            Mm2Obj *o = &s_st[s].obj[g->nobj++];         /* MM6 draws it: no kind, no room */
            o->screen = (uint8_t)page; o->x = (uint8_t)x; o->y = (uint8_t)(y % 224 + 16); o->type = (uint8_t)(T_ITEM + id % 256);
            continue;
        }
        if (t == NTYPE) continue;                        /* not here yet */
        if (row[t] < 0) {                                /* a kind's colours: sprite row 2 or 3 */
            uint8_t c[3];
            int r = 0;
            if (!set_colours(t, c)) return 0;
            while (r < nrow && memcmp(pal[r], c, 3)) ++r;
            if (r == 2) return 0;
            if (r == nrow) memcpy(pal[nrow++], c, 3);
            row[t] = r;
            if (!make_kind(s, t, r, ids, &nid)) return 0;
        }
        if (g->nobj == MAXO) return 0;
        Mm2Obj *o = &s_st[s].obj[g->nobj++];
        o->screen = (uint8_t)page; o->x = (uint8_t)x; o->y = (uint8_t)(y % 224 + 16); o->type = k_type[t].type;
        /* a room (sprite tiles and colours) for each section that has one */
        int r = 0, f = page, l = page;
        while (f > 0 && L->section[f - 1] == L->section[page]) --f;
        while (l + 1 < L->pages && L->section[l + 1] == L->section[page]) ++l;
        while (r < g->nrooms && s_st[s].room[r].first != f) ++r;
        if (r == MAXR) return 0;
        if (r == g->nrooms) { s_st[s].room[r].first = (uint8_t)f; s_st[s].room[r].last = (uint8_t)l; ++g->nrooms; }
    }
    if (!g->nobj || s_nt + (unsigned)nid > MAXT) return 0;
    for (int i = 0; i < nid; ++i) { s_tile[s_nt + (unsigned)i].tile = (uint8_t)(0xA0 + i); s_tile[s_nt + (unsigned)i].off = ids[i] * 16u; }
    for (int r = 0; r < g->nrooms; ++r) {
        Mm2Room *rm = &s_st[s].room[r];
        rm->tiles = (uint16_t)(MM6_EN9X_TBASE + s_nt); rm->ntiles = (uint16_t)nid;
        for (int i = 0; i < 2; ++i) memcpy(rm->pal[i], pal[i < nrow ? i : 0], 3);
    }
    s_nt += (unsigned)nid;
    if (getenv("MM6X_DEBUG")) fprintf(stderr, "[enemies9x] %s: %u rooms, %u objects, %u kinds, %d sprite tiles\n", g->name, g->nrooms, g->nobj, g->nkinds, nid);
    return 1;
}
int mm6_en9x_build(void)
{
    int n = 0;
    s_nk = s_nf = s_ns = s_na = s_nt = s_nc = 0;
    for (int s = 0; s < NST; ++s) {
        s_st[s].ok = 0;
        if (!s_file[F_WSC] || !s_file[F_DAT] || !s_file[F_FNT] || !mm6x9_layout(s)) continue;
        s_st[s].ok = (uint8_t)build(s);
        if (s_st[s].ok) ++n;
        else fprintf(stderr, "[enemies9x] MM9 stage %d: objects not decoded\n", s + 1);
    }
    return n;
}

/* ---- moving blocks ----------------------------------------------------------- */
enum { B_WAIT, B_PRESS, B_DIP, B_START, B_MOVE };
#define HEAD 12                                          /* Mega Man's half height (MM6 hitbox $00) */
static void ai_block(Obj *o)
{
    int up = o->kd->type == T_UP, ride = en_rider(o);
    int32_t x0 = o->x, y0 = o->y;
    W(O_INBOX + o->slot, 0);
    o->cls = 0x50; o->hitbox = (uint8_t)en_hitbox(32, 16); o->right = 0; o->hidden = 0;
    switch (o->phase) {
    case B_WAIT:
        o->aux = (o->aux + 1) & 15;
        if (ride) o->phase = B_PRESS;
        break;
    case B_PRESS:
        o->y += 0x300; o->timer = 8; o->phase = B_DIP;   /* fall through: MM9 counts this frame */
        /* fallthrough */
    case B_DIP:
        if (o->timer) { --o->timer; break; }
        o->y -= 0x300; o->phase = B_START;
        break;
    case B_START:
        o->vy = up ? -0x180 : 0x180; o->phase = B_MOVE;
        /* fallthrough */
    default:
        o->aux = (o->aux + 1) & 15;
        o->y += o->vy;
        o->vy += up ? -0x20 : 0x20;
        if (o->vy < -0x5C0) o->vy = -0x5C0;
        if (o->vy > 0x5C0) o->vy = 0x5C0;
        if (px(o->y) <= 8 || px(o->y) >= 0xF8) o->fate = 2;
        break;
    }
    en_hold(o, o->aux >> 3);
    if (ride && o->y < y0) {                             /* a ceiling over the rider: the block goes on without him */
        int x, y; en_player_pos(&x, &y);
        int top = y - HEAD + px(o->y) - px(y0);
        if (top < 0 || en_solid(en_tile(o->stage, x - 6, top)) || en_solid(en_tile(o->stage, x + 6, top))) ride = 0;
    }
    en_carry(o, ride, x0, y0);
}
AiFn mm6_ai9(uint8_t type) { return type == T_UP || type == T_DOWN ? ai_block : NULL; }
