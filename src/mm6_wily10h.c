/* [MM10] Mega Man 10's Wily 4: the teleporters and the rematches (mm6_wily10.h; made after mm6_wily10h.c).
 *
 * Numbers are MM10's (DOL: class 5 index $17, record $8030D8E0, code $8011A4D8-$8011AA88; links $802F02A0, by the lamp's place).
 * Page 5's lamp leads to page 6, whose eight lead to the Robot Masters (lamp i = stage slot i: rooms $8030B538 on). The way back
 * is the life the beaten one leaves (as MM9's): to his teleporter, whose light is out from then on; after the eighth to page 7
 * ($80093298), whose teleporter leads to the last fight. A death starts again on page 6 or 7; what is won is kept (save version 24).
 * QA: MM6_WILY10_MASK=hex rematches won, once; MM6_WILY10_REFIGHT_HP=n their energy; MM6_WILY10_TRACE=1. */
#include "mm6_wily10.h"
#include "mm6_coop.h"
#include "mm6_proto.h"
#include "mm6_wily9h.h"   /* mm6_wily9h_intro */
#include "mm6_crossover.h"
#include "mm6_enemies.h"
#include "mm6_enemies_ai.h"
#include "mm6_save.h"
#include "cyc_mod.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#undef R
#undef W
#define R(a) cyc_mod_peek((uint16_t)(a))
#define W_(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define W W_
#define W4 (MM6X_WILY10_FIRST + 3)
enum { NONE = 0xFF, NGATE = 10, ROW = 16 };               /* ROW: our rooms have a row more at the top */
enum { ST_NONE, ST_LAND, ST_FIGHT, ST_FALL, ST_ITEM };   /* a rematch: he lands, the fight, the rings, the life */

/* the teleporters: page, place, their room (page) and where he stands there (feet); 0-7 the Robot Masters' */
static const struct { uint8_t at, x, y, page, tx, ty; } k_gate[NGATE] = {
    {6, 32, 64, 14, 32, 192}, {6, 224, 192, 13, 32, 192}, {6, 32, 128, 9, 32, 192}, {6, 224, 128, 12, 32, 192}, {6, 224, 64, 11, 32, 192},
    {6, 128, 192, 10, 32, 192}, {6, 32, 192, 8, 32, 192}, {6, 128, 64, 15, 32, 160}, {7, 128, 128, 16, 32, 192}, {5, 128, 160, 6, 128, 144}};

static struct {
    uint8_t version, live;
    uint8_t gate;                                        /* the teleporter he took, NONE */
    uint8_t st;
    uint8_t land, lx, ly, hp;                            /* a warp: where he lands, his energy (bit 7: set) */
    uint8_t body, bpage, bx, by;                         /* the Robot Master has been out; his last place */
    uint8_t slot, wait;                                  /* the life's slot; frames */
} S;
#define SS_VERSION 1
static int s_on, s_guest = -1;
#define TR(...) do { if (getenv("MM6_WILY10_TRACE")) fprintf(stderr, "[wily10h] " __VA_ARGS__); } while (0)

static int open_(int i)
{
    const uint8_t m = mm6_wily10_refights();
    return i < 8 ? !(m >> i & 1) && mm6_crossover_stage_ready(MM6X_MM10_FIRST + i) : i == 8 ? m == 0xFF : 1;
}
int mm6_wily10h_gate(int page, int x, int y)
{
    for (int i = 0; i < NGATE; ++i) if (k_gate[i].at == page && k_gate[i].x == (x & ~15) && k_gate[i].y == (y & ~15)) return open_(i);
    return 0;
}
int mm6_wily10h_landing(void) { return S.live && S.land; }
int mm6_wily10h_guest(void)
{
    return s_on && S.live && S.gate < 8 && S.st >= ST_FIGHT && R(0x51) == 0 && mm6_crossover_current() == W4 ? MM6X_MM10_FIRST + S.gate : -1;
}
int mm6_wily10h_guest_page(void) { const int g = mm6_wily10h_guest(); return g < 0 ? -1 : mm6_crossover_pages(g) - 1; }
void mm6_wily10h_leave(void) { memset(&S, 0, sizeof S); S.gate = NONE; }
void mm6_wily10h_result(void) { S.live = 0; }
void mm6_wily10h_loaded(int warped)
{
    if (!warped) mm6_wily10h_leave(); else mm6_controls_rearm(MM6_REARM_IN);
    S.live = 1; S.body = 0;
    static int qa = 0;
    const char *e = qa ? NULL : getenv("MM6_WILY10_MASK");
    qa = 1;
    if (e) mm6_wily10_set_refights((uint8_t)strtoul(e, NULL, 16));
    TR("Wily 4 loads: teleporter %d, rematch %d, won %02X\n", S.gate == NONE ? -1 : S.gate, S.st, mm6_wily10_refights());
}

static void guest(void)                                  /* the stage slot's boss bytes and the enemies' banks: his */
{
    const int g = mm6_wily10h_guest();
    if (g == s_guest) return;
    if (g >= 0 || mm6_crossover_current() == W4) { mm6_crossover_guest_boss(g); mm6_enemies_choose(g >= 0 ? g : W4); }
    s_guest = g;
}
static void warp(int page, int x, int feet)
{
    S.land = 1; S.lx = (uint8_t)x; S.ly = (uint8_t)(feet + ROW - 12 - 9); S.hp = (uint8_t)(0x80 | mm6_coop_warp());
    mm6_wily10_warp(W4, page);
}
/* MM6's large life $39 where he was beaten: its slot, -1 none free */
static int drop_life(void)
{
    size_t n = 0;
    const uint8_t *img = cyc_mod_prg_data(&n);
    const unsigned t = 0x39;
    int s = 0x15;
    while (s >= 1 && R(0x03A0 + s)) --s;
    if (!img || n < 0x74600u || s < 1) return -1;
    W_(0x03A0 + s, t);
    W_(0x042A + s, img[0x742C9 + t]); W_(0x0413 + s, img[0x743C9 + t]); W_(0x0441 + s, img[0x744C9 + t]);
    W_(0x0458 + s, img[0x745C9 + (t >> 4)]);
    W_(0x03B7 + s, 1); W_(0x03FC + s, 0xFF); W_(0x03E5 + s, 0xFF);
    static const uint16_t clr[] = {0x05DF, 0x05F6, 0x060D, 0x0624, 0x0583, 0x056C, 0x04B4, 0x05B1, 0x05C8, 0x049D, 0x04E2};
    for (unsigned c = 0; c < sizeof clr / sizeof clr[0]; ++c) W_(clr[c] + s, 0);
    W_(0x046F + s, S.bpage); W_(0x0486 + s, S.bx < 24 ? 24 : S.bx > 232 ? 232 : S.bx); W_(0x04CB + s, S.by);
    return s;
}
static int player_free(void)
{
    const int hp = R(0x03E5);
    return R(0x03A0) == 0x04 && R(0x0441) == 0x38 && R(0x04B4) == 0 && !(hp & 0x80);
}
static int grounded(void) { return R(0x94) <= 2 && R(0x05C8) == 0 && R(0x05B1) == 0; }
static void rematch(void)
{
    const int t8 = R(0x03A8);
    switch (S.st) {
    case ST_LAND:
        if (S.land || !player_free() || !grounded()) { S.wait = 0; return; }
        if (++S.wait < 8 || (S.wait < 60 && !mm6_wily9h_seen())) return;   /* (MM6's intro stops him in the frame it begins: until he stands he is not drawn) */
        S.wait = 0; S.st = ST_FIGHT;
        guest(); mm6_wily9h_intro(); SOUND(0x0C);
        TR("rematch with stage %d's\n", mm6_wily10h_guest());
        break;
    case ST_FIGHT:
        if (t8 && t8 != 0x93) {
            const char *e = getenv("MM6_WILY10_REFIGHT_HP");
            if (!S.body && e) W_(0x03E5 + 8, atoi(e));
            S.body = 1; S.bpage = R(0x046F + 8); S.bx = R(0x0486 + 8); S.by = R(0x04CB + 8);
        } else if (!t8 && S.body && player_free()) {
            mm6_wily10_set_refights((uint8_t)(mm6_wily10_refights() | 1u << S.gate));
            mm6_save_write();
            fprintf(stderr, "[wily10h] rematch %d won: %02X\n", S.gate, mm6_wily10_refights());
            W_(0x0642, 0);
            S.st = ST_FALL; S.wait = 120;                /* (the rings are seen out) */
        }
        break;
    case ST_FALL: {
        if (S.wait && --S.wait) break;
        const int s = drop_life();
        if (s < 0) break;                                /* (no object free: next frame) */
        S.slot = (uint8_t)s; S.st = ST_ITEM;
        break; }
    case ST_ITEM:
        if (R(0x03A0 + S.slot) == 0x39 || !player_free()) break;
        S.st = ST_NONE;
        if (mm6_wily10_refights() == 0xFF) warp(MM6_WILY10H_OUT, k_gate[S.gate].x, k_gate[S.gate].y);
        else warp(MM6_WILY10H_HUB, k_gate[S.gate].x, k_gate[S.gate].y);
        break;
    default: break;
    }
}
static int touch(void)                                   /* this player at a teleporter: 1 */
{
    const int at = R(0x046F);
    if (at < MM6_WILY10H_LAMP || at > MM6_WILY10H_OUT || at != R(0x57) || !player_free() || !grounded()) return 0;
    for (int i = 0; i < NGATE; ++i) {
        const int dx = R(0x0486) - k_gate[i].x, dy = R(0x04CB) + 12 - (k_gate[i].y + ROW);
        if (k_gate[i].at != at || !open_(i) || abs(dx) > 1 || dy < -8 || dy > 24) continue;
        S.gate = (uint8_t)i; S.st = i < 8 ? ST_LAND : ST_NONE;
        TR("teleporter %d\n", i);
        warp(k_gate[i].page, k_gate[i].tx, k_gate[i].ty);
        return 1;
    }
    return 0;
}
void mm6_wily10h_frame(void)
{
    if (!s_on || cyc_mod_isolated()) return;
    guest();
    if (!S.live || mm6_crossover_current() != W4 || R(0x51) != 0 || R(0xF0) != 0) return;
    if (R(0x046F) >= MM6_WILY10H_HUB) W_(0x0684, mm6_wily10_refights() == 0xFF ? MM6_WILY10H_OUT : MM6_WILY10H_HUB);   /* the restarts */
    if (S.land && R(0x03A0) == 0x03) {                   /* READY cut to its last frame, the beam 9 px above his place */
        const unsigned c = (unsigned)R(0x0413) << 8 | R(0x042A);
        if (S.hp & 0x80) W_(0x03E5, S.hp & 0x7F);
        if (R(0x0486) != S.lx) { W_(0x0486, S.lx); W_(0x9F, S.lx); }
        if (c == 0x8DFD && R(0x05B1) > 1) W_(0x05B1, 1);
        else if (c != 0x8DFD && c != 0x8DE2 && R(0x04CB) <= 0x30 && R(0x04CB) < S.ly) W_(0x04CB, S.ly);
        return;
    }
    if (S.land && R(0x03A0) == 0x04) { if (S.hp & 0x80) W_(0x03E5, S.hp & 0x7F); S.land = S.hp = 0; }
    if (S.gate < 8 && S.st) { rematch(); return; }
    if (S.live && R(0x56) == 0 && !S.land) mm6_coop_touch(touch);
}

static int ss_get(uint8_t *out, int cap)
{
    if (cap < (int)sizeof S) return -1;
    S.version = SS_VERSION;
    memcpy(out, &S, sizeof S);
    return (int)sizeof S;
}
static int ss_valid(const uint8_t *in, int len) { return !len || (in && len == (int)sizeof S && in[0] == SS_VERSION); }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    mm6_wily10h_leave();
    if (len) memcpy(&S, in, sizeof S);
    s_guest = -2;                                        /* (host policy: set again next frame) */
    return 1;
}
void mm6_wily10h_enable(int on) { s_on = on; mm6_wily10h_leave(); }
void mm6_wily10h_register(void)
{
    nes_mod_register_savestate_hook("mm6.wily10h", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.wily10h", ss_valid);
}
