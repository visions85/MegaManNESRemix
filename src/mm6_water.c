/* MM6's water effects on crossover stages: the air bubble (type $40) Mega Man
 * breathes out under water and the splash (type $72) when he enters or leaves it.
 *
 * Both draw from sprite bank $20 with tiles $B0-$BF (bubble $B0, splash $B1-$B6,
 * $B9-$BF; 20:$BA32 / $BA37), which MM6 has only where its own water stages load
 * object gfx set 8 (PRG bank 4, $8000 + 16 * tile). A crossover stage keeps its
 * enemies' tiles at $A0-$FF, so those sprites showed an enemy's pieces.
 *
 * Fix, on crossover stages only: around MM6's sprite pass (3F:E1E1 .. E27A / E283)
 * the OAM entries each bubble / splash object writes (3F:E2A9, one call per object,
 * $8C = the next OAM byte) are noted; after the pass each water tile they use gets
 * a tile id in $A0-$FF that no other sprite uses this frame or the two before (a
 * frame's OAM reaches the screen up to two frames later), MM6's graphic is poked
 * there and the entries are retargeted. An id goes back to its previous contents
 * GAP frames after its last use, unless something else (a room's tile upload)
 * wrote it meanwhile; one that is written over all the time is given up for another.
 * [MM9], [MM10] and [MM7] stages give their enemies' tiles a place only when the sprites are sent (mm6_en9x_dma): that says which
 * places are on the screen, and leaves the ones taken here alone. State: savestate record "mm6.water".
 * Star Man's stage (MM5) is no water: its cells are MM6's only for the low gravity (mm5_cell_type), and MM5 has neither
 * bubbles nor a splash there (1B:96E5): 38:89DC, which makes the bubble, and 38:89BA, the splash, do nothing (issue 67). */
#include "mm6_water.h"
#include "mm6_crossover.h"
#include "mm6_enemies9x.h"
#include "mm6_proto.h"
#include "cyc_core.h"
#include "cyc_mod.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
enum { T_BUBBLE = 0x40, T_SPLASH = 0x72, TILE0 = 0xB0, NTILE = 16, GFX_BANK = 4, GAP = 3, FREE0 = 0xA0, AVOID = 0x80, LOST = 4 };

/* held[id]: frames left before id goes back (0 = not ours; more than GAP + 1: written over in the last ones; AVOID + n: another's, not to be tried for n frames); orig: its contents then;
 * map[t]: the id water tile TILE0 + t has (0 = none) */
typedef struct {
    uint8_t held[256 - FREE0], orig[256 - FREE0][16], map[NTILE];
    uint8_t used1[32], used2[32];      /* tiles other sprites used one / two frames ago (bit sets) */
} State;
static State s;

static int s_on, s_pass, s_pend = -1, s_start, s_n;
static uint8_t s_ent[64];              /* OAM offsets of water sprites this frame */

static int on_stage(void) { return R(0x51) == 0 && mm6_crossover_current() >= 0; }
static const uint8_t *chr_at(unsigned id)
{
    size_t len = 0;
    const uint8_t *c = cyc_chr_ram(&len);
    return c && len >= 0x2000 ? c + 0x1000 + 16 * id : NULL;
}
static void mm6_tile(unsigned t, uint8_t out[16])
{
    for (unsigned i = 0; i < 16; ++i) out[i] = (uint8_t)mm6_controls_prg(GFX_BANK, 0x8000 + 16 * (TILE0 + t) + i);
}
static void poke(unsigned id, const uint8_t b[16])
{
    for (unsigned i = 0; i < 16; ++i) cyc_mod_chr_poke((uint16_t)(0x1000 + 16 * id + i), b[i]);
}
static int ours(unsigned id)                             /* does it hold what we put there? */
{
    const uint8_t *c = chr_at(id);
    for (unsigned t = 0; c && t < NTILE; ++t) { uint8_t g[16]; mm6_tile(t, g); if (!memcmp(c, g, 16)) return 1; }
    return 0;
}
/* give id back (if it still does) */
static void release(unsigned id)
{
    unsigned k = id - FREE0;
    if (ours(id)) poke(id, s.orig[k]);
    s.held[k] = 0;
    for (unsigned t = 0; t < NTILE; ++t) if (s.map[t] == id) s.map[t] = 0;
}
/* A boss that writes the whole sprite page every frame (mm6_boss3d.c) leaves the ids in use here alone; src: the id's own tile,
 * put there when it goes back. */
int mm6_water_keeps(int id, const uint8_t *src)
{
    if (id < FREE0 || id > 0xFF || !s.held[id - FREE0] || s.held[id - FREE0] >= AVOID) return 0;
    memcpy(s.orig[id - FREE0], src, 16);
    return 1;
}
static void release_all(void)
{
    for (unsigned id = FREE0; id < 256; ++id) if (s.held[id - FREE0] && s.held[id - FREE0] < AVOID) release(id); else s.held[id - FREE0] = 0;
    memset(s.used1, 0, sizeof s.used1); memset(s.used2, 0, sizeof s.used2);
}

static void close_obj(int end)
{
    if (s_pend < 0) return;
    for (int i = s_start; i < end && s_n < 64; i += 4)
        if ((R(0x0201 + i) & 0xF0) == TILE0 && R(0x0200 + i) < 0xF0) s_ent[s_n++] = (uint8_t)i;
    s_pend = -1;
}

static void finish(void)
{
    uint8_t used[32] = {0}, mine[64] = {0}, need[NTILE] = {0};
    const int x9 = mm6x_is_x9(mm6_crossover_current());   /* there an enemy's sprite says which tile, its place comes when it is sent (mm6_en9x_dma) */
    for (int i = 0; i < s_n; ++i) { mine[s_ent[i] >> 2] = 1; need[R(0x0201 + s_ent[i]) - TILE0] = 1; }
    for (int i = 0; i < 64; ++i)
        if (!mine[i] && R(0x0200 + 4 * i) < 0xF0 && !(x9 && R(0x0202 + 4 * i) & 0x1C)) { unsigned t = R(0x0201 + 4 * i); used[t >> 3] |= (uint8_t)(1u << (t & 7)); }
    uint8_t lost[NTILE] = {0};
    for (unsigned t = 0; t < NTILE; ++t) {                /* an id written over in LOST frames in a row while it was ours: its tile's
                                                           * owner writes it all the time, shown or not (a boss's, mm6_enemies.c),
                                                           * so another one */
        unsigned id = s.map[t];
        if (!need[t] || !id || !s.held[id - FREE0] || s.held[id - FREE0] >= AVOID) continue;
        const uint8_t *c = chr_at(id);
        uint8_t g[16]; mm6_tile(t, g);
        if (!c || !memcmp(c, g, 16)) continue;
        lost[t] = (uint8_t)(s.held[id - FREE0] > GAP + 1 ? s.held[id - FREE0] - GAP : 1);
        if (lost[t] < LOST) continue;
        s.held[id - FREE0] = 0xFF; s.map[t] = 0; lost[t] = 0;
    }
    #define BUSY(id) (((used[(id) >> 3] | s.used1[(id) >> 3] | s.used2[(id) >> 3]) >> ((id) & 7) & 1) || (x9 && mm6_en9x_shows(id) && !(s.held[(id) - FREE0] && ours(id))))
    uint8_t taken[256 - FREE0] = {0};
    for (unsigned t = 0; t < NTILE; ++t)                  /* keep an id that is still free */
        if (need[t] && s.map[t] && !BUSY(s.map[t])) taken[s.map[t] - FREE0] = 1;
        else if (need[t] && s.map[t]) { unsigned id = s.map[t]; s.map[t] = 0; if (s.held[id - FREE0]) release(id); }
    for (unsigned t = 0; t < NTILE; ++t) {
        if (!need[t] || s.map[t]) continue;
        for (int id = 0xFF; id >= FREE0 && !s.map[t]; --id)
            if (!BUSY(id) && !taken[id - FREE0] && !s.held[id - FREE0]) s.map[t] = (uint8_t)id;
        if (s.map[t]) taken[s.map[t] - FREE0] = 1;
    }
    #undef BUSY
    for (unsigned t = 0; t < NTILE; ++t) {
        if (!need[t] || !s.map[t]) continue;
        unsigned id = s.map[t], k = id - FREE0;
        const uint8_t *c = chr_at(id);
        uint8_t g[16]; mm6_tile(t, g);
        if (c && memcmp(c, g, 16)) { memcpy(s.orig[k], c, 16); poke(id, g); }   /* (a room upload since: its tile is the one to give back) */
        s.held[k] = (uint8_t)(GAP + 1 + lost[t]);
    }
    for (unsigned id = FREE0; id < 256; ++id) {           /* ids no water sprite used this frame */
        unsigned k = id - FREE0, in_use = 0;
        for (unsigned t = 0; t < NTILE; ++t) in_use |= need[t] && s.map[t] == id;
        if (s.held[k] >= AVOID) { if (--s.held[k] < AVOID) s.held[k] = 0; continue; }
        if (!s.held[k] || in_use) continue;
        if (s.held[k] > GAP + 1) s.held[k] = GAP + 1;
        if (!--s.held[k]) release(id);                    /* (kept meanwhile: its sprites may still be on their way) */
    }
    for (int i = 0; i < s_n; ++i) {
        unsigned t = R(0x0201 + s_ent[i]) - TILE0;
        if (s.map[t]) W(0x0201 + s_ent[i], s.map[t]);
        else W(0x0200 + s_ent[i], 0xF8);                  /* no free id: hidden rather than wrong */
    }
    memcpy(s.used2, s.used1, sizeof used); memcpy(s.used1, used, sizeof used);
}

/* The lists of sprites the wide view and the second player's picture are made from (mm6_sprites.c, mm6_coop.c) come from
 * passes of their own, which still say TILE0 + t: the 16 bytes of a bubble's or splash's tile; NULL: another sprite. */
const uint8_t *mm6_water_tile(int slot, int tile)
{
    static uint8_t g[16];
    if (!s_on || (tile & 0xF0) != TILE0 || slot < 0 || slot >= 0x17 || !on_stage()) return NULL;
    unsigned t = R(0x03A0 + slot);
    if (t != T_BUBBLE && t != T_SPLASH) return NULL;
    mm6_tile((unsigned)tile - TILE0, g);
    return g;
}

/* 3F:E1E1: MM6's sprite pass starts */
static int on_pass(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    s_pass = 0; s_pend = -1; s_n = 0;
    if (!on_stage()) { release_all(); return 0; }
    s_pass = 1;
    return 0;
}
/* 3F:E2A9: one object's sprites, X = its slot, from OAM byte $8C */
static int on_obj(uint16_t addr)
{
    (void)addr;
    if (!s_pass || cyc_mod_isolated()) return 0;
    close_obj(R(0x8C));
    CycModRegs r; cyc_mod_regs(&r);
    unsigned t = r.x < 0x17 ? R(0x03A0 + r.x) : 0;
    if (t == T_BUBBLE || t == T_SPLASH) { s_pend = r.x; s_start = R(0x8C); }
    return 0;
}
/* 3F:E27A (pass done) / E283 (the OAM filled up: $8C is 0) */
static int on_done(uint16_t addr)
{
    if (!s_pass || cyc_mod_isolated()) return 0;
    int end = R(0x8C);
    close_obj(addr == 0xE283 && !end && s_start ? 256 : end);   /* (from 0 to 0: a first object that drew nothing, not a full OAM) */
    s_pass = 0;
    finish();
    return 0;
}

/* A pass a frame's end cuts in two (a slow frame) goes on after it: its place is state too. */
typedef struct { int16_t on, pend, start, n; uint8_t ent[64]; } Pass;
static int ss_get(uint8_t *out, int cap)
{
    if (cap < 2 + (int)(sizeof s + sizeof(Pass))) return -1;
    out[0] = 'W'; out[1] = 2;
    memcpy(out + 2, &s, sizeof s);
    Pass q = {0, -1, 0, 0, {0}};
    if (s_pass) { q.on = 1; q.pend = (int16_t)s_pend; if (s_pend >= 0) q.start = (int16_t)s_start; q.n = (int16_t)s_n; memcpy(q.ent, s_ent, (size_t)s_n); }
    memcpy(out + 2 + sizeof s, &q, sizeof q);
    return 2 + (int)(sizeof s + sizeof q);
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len < 2 + (int)sizeof s || in[0] != 'W' || in[1] < 1 || in[1] > 2) return 0;
    if (len != 2 + (int)(sizeof s + (in[1] == 2 ? sizeof(Pass) : 0))) return 0;
    const State *p = (const State *)(in + 2);
    for (unsigned t = 0; t < NTILE; ++t) if (p->map[t] && p->map[t] < FREE0) return 0;
    if (in[1] == 2) {
        Pass q; memcpy(&q, in + 2 + sizeof s, sizeof q);
        if (q.n < 0 || q.n > 64 || q.pend < -1 || q.pend > 0x16 || q.start < 0 || q.start > 255) return 0;
    }
    return 1;
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    memset(&s, 0, sizeof s);
    if (len) memcpy(&s, in + 2, sizeof s);
    s_pass = 0; s_pend = -1; s_n = 0;
    if (len && in[1] == 2) {
        Pass q; memcpy(&q, in + 2 + sizeof s, sizeof q);
        s_pass = q.on != 0; s_pend = q.pend; s_start = q.start; s_n = q.n; memcpy(s_ent, q.ent, sizeof s_ent);
    }
    return 1;
}

static int on_make(uint16_t addr)
{
    (void)addr;
    return !cyc_mod_isolated() && R(0x51) == 0 && mm6x_mm5_stage(mm6_crossover_current()) == 4;
}

static const char *const k_hooks[] = {"mm6.water.pass", "mm6.water.obj", "mm6.water.done", "mm6.water.full", "mm6.water.bubble", "mm6.water.splash"};
void mm6_water_enable(int on)
{
    s_on = on != 0;
    memset(&s, 0, sizeof s);
    s_pass = 0; s_pend = -1; s_n = 0;
    for (unsigned i = 0; i < sizeof k_hooks / sizeof k_hooks[0]; ++i) nes_mod_set_function_hook_enabled(k_hooks[i], s_on);
}
void mm6_water_register(void)
{
    nes_mod_register_function_entry_plugin("mm6.water.pass", 0xE1E1, on_pass);
    nes_mod_register_function_entry_plugin("mm6.water.obj", 0xE2A9, on_obj);
    nes_mod_register_function_entry_plugin("mm6.water.done", 0xE27A, on_done);
    nes_mod_register_function_entry_plugin("mm6.water.full", 0xE283, on_done);
    nes_mod_register_function_entry_plugin("mm6.water.bubble", 0x89DC, on_make);
    nes_mod_register_function_entry_plugin("mm6.water.splash", 0x89BA, on_make);
    nes_mod_register_savestate_hook("mm6.water", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.water", ss_valid);
    for (unsigned i = 0; i < sizeof k_hooks / sizeof k_hooks[0]; ++i) nes_mod_set_function_hook_enabled(k_hooks[i], 0);
}
