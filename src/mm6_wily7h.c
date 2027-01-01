/* [MM7] Mega Man 7's Wily 4: the capsules and the rematches (mm6_wily7.h; made after mm6_wily10h.c).
 *
 * Numbers are Rockman 7 FC's (scenedata.txt wily4, TCapsule $4BD1FC, TStageClear $487858). Page 2's capsule leads to page 3, whose
 * eight lead to the Robot Masters. Once one is beaten again a large life falls (TBoss.Destroy $465488); when it is taken he beams
 * away, 15 frames later, and down to that capsule, which is closed from then on (its other picture: w4_change7, mm6_e7_castle.h);
 * after the eighth to page 12, the way down to the last fight. A death starts again on page 3 or 12; what is won is kept (save
 * version 33). QA: MM6_WILY7_MASK=hex rematches won, once; MM6_WILY7_REFIGHT_HP=n their energy; MM6_WILY7_TRACE=1. */
#include "mm6_wily7.h"
#include "mm6_coop.h"
#include "mm6_proto.h"
#include "mm6_wily9h.h"   /* mm6_wily9h_intro */
#include "mm6_crossover.h"
#include "mm6_enemies.h"
#include "mm6_enemies9x.h"  /* mm6_en7x_fresh */
#include "mm6_crossover4.h"  /* mm6x_group_on */
#include "mm6_enemies_ai.h"
#include "mm6_music7.h"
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
#define W4 (MM6X_WILY7_FIRST + 3)
enum { NONE = 0xFF, NGATE = 9, ROW = 16 };                /* ROW: our rooms have a row more at the top */
enum { ST_NONE, ST_LAND, ST_FIGHT, ST_FALL, ST_ITEM, ST_WAIT, ST_OUT };   /* a rematch: he lands, the fight, the life falls, is taken, he beams away */

/* the capsules: page, the middle of its foot; its room (page) and where he stands there (feet); 0-7 the Robot Masters', by stage slot (Burst, Spring, Freeze, Slash, Cloud, Junk, Turbo, Shade) */
static const struct { uint8_t at, x, y, page, tx, ty; } k_gate[NGATE] = {
    {3, 224, 192, 11, 48, 192}, {3, 112, 192, 9, 48, 192}, {3, 32, 64, 4, 48, 192}, {3, 224, 64, 5, 48, 192},
    {3, 224, 128, 7, 96, 192}, {3, 32, 128, 6, 48, 192}, {3, 32, 192, 8, 48, 192}, {3, 144, 192, 10, 48, 192}, {2, 208, 192, 3, 128, 144}};
enum { OUT_X = 128, OUT_Y = 64 };                         /* where he comes down on page 12 */

static struct {
    uint8_t version, live;
    uint8_t gate;                                        /* the capsule he took, NONE */
    uint8_t st;
    uint8_t land, lx, ly, hp;                            /* a warp: where he lands, his energy (bit 7: set) */
    uint8_t body;                                        /* the Robot Master has been out */
    uint8_t bpage, bx, by;                               /* where the Robot Master was */
    uint8_t slot;                                        /* the life's object slot */
    uint8_t wait;                                        /* frames */
} S;
#define SS_VERSION 2
static int s_on, s_guest = -1;
#define TR(...) do { if (getenv("MM6_WILY7_TRACE")) fprintf(stderr, "[wily7h] " __VA_ARGS__); } while (0)

int mm6_wily7h_open(int i)
{
    return i >= 0 && i < 8 ? !(mm6_wily7_refights() >> i & 1) && mm6_crossover_stage_ready(MM6X_MM7_FIRST + i) : i == 8;
}
int mm6_wily7h_landing(void) { return S.live && S.land; }
int mm6_wily7h_guest(void)
{
    return s_on && S.live && S.gate < 8 && S.st >= ST_FIGHT && R(0x51) == 0 && mm6_crossover_current() == W4 ? MM6X_MM7_FIRST + S.gate : -1;
}
int mm6_wily7h_guest_page(void) { const int g = mm6_wily7h_guest(); return g < 0 ? -1 : mm6_crossover_pages(g) - 1; }
void mm6_wily7h_leave(void) { memset(&S, 0, sizeof S); S.gate = NONE; }
void mm6_wily7h_result(void) { S.live = 0; }
void mm6_wily7h_loaded(int warped)
{
    if (!warped) mm6_wily7h_leave(); else mm6_controls_rearm(MM6_REARM_IN);
    S.live = 1; S.body = 0;
    static int qa = 0;
    const char *e = qa ? NULL : getenv("MM6_WILY7_MASK");
    qa = 1;
    if (e) mm6_wily7_set_refights((uint8_t)strtoul(e, NULL, 16));
    TR("Wily 4 loads: capsule %d, rematch %d, won %02X\n", S.gate == NONE ? -1 : S.gate, S.st, mm6_wily7_refights());
}

static void guest(void)                                  /* the stage slot's boss bytes and the enemies' banks: his */
{
    const int g = mm6_wily7h_guest();
    if (g == s_guest) return;
    if (g >= 0 || mm6_crossover_current() == W4) { mm6_crossover_guest_boss(g); mm6_enemies_choose(g >= 0 ? g : W4); }
    s_guest = g;
}
static void take_energy(void) { S.hp = (uint8_t)(0x80 | mm6_coop_warp()); }   /* before he beams away: afterwards his object is gone and its energy is FF */
static void warp(int page, int x, int feet)              /* (take_energy first) */
{
    S.land = 1; S.lx = (uint8_t)x; S.ly = (uint8_t)(feet + ROW - 12 - 9);
    mm6_wily7_warp(W4, page);
}
int mm6_wily7h_risen(void)                               /* back to his capsule; after the eighth on */
{
    if (S.gate >= 8 || S.st != ST_OUT) return 0;
    S.st = ST_NONE;
    if (mm6_wily7_refights() == 0xFF) warp(MM6_WILY7H_OUT, OUT_X, OUT_Y);
    else warp(MM6_WILY7H_HUB, k_gate[S.gate].x, k_gate[S.gate].y);
    S.gate = NONE;
    return 1;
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
        guest(); mm6_en7x_fresh(); mm6_wily9h_intro(); SOUND(0x0C);
        en_reload_room();                                /* (the intro object brought Blizzard Man's colours) */
        TR("rematch with stage %d's\n", mm6_wily7h_guest());
        break;
    case ST_FIGHT:
        if (t8 && t8 != 0x93) {
            const char *e = getenv("MM6_WILY7_REFIGHT_HP");
            if (!S.body && e) W_(0x03E5 + 8, atoi(e));
            S.body = 1; S.bpage = R(0x046F + 8); S.bx = R(0x0486 + 8); S.by = R(0x04CB + 8);
        } else if (!t8 && S.body && player_free()) {
            mm6_wily7_set_refights((uint8_t)(mm6_wily7_refights() | 1u << S.gate));
            mm6_save_write();
            fprintf(stderr, "[wily7h] rematch %d won: %02X\n", S.gate, mm6_wily7_refights());
            W_(0x0642, 0);
            S.st = ST_FALL;
        }
        break;
    case ST_FALL: {
        const int s = mm6_wily9h_drop_life(S.bpage, S.bx, S.by);
        if (s < 0) break;                                /* (no object free: next frame) */
        S.slot = (uint8_t)s; S.st = ST_ITEM;
        break; }
    case ST_ITEM:
        if (R(0x03A0 + S.slot) == 0x39) break;
        S.st = ST_WAIT; S.wait = 15;
        break;
    case ST_WAIT:
        if (S.wait) --S.wait;
        if (S.wait || !player_free() || R(0x94) == 7) break;   /* (standing first) */
        S.st = ST_OUT; take_energy(); mm6_wily7_beam_out();
        break;
    case ST_OUT: mm6_beam_keep(); break;
    default: break;
    }
}
static int touch(void)                                   /* this player in a capsule: 1 */
{
    const int at = R(0x046F);
    if (at < MM6_WILY7H_LAMP || at > MM6_WILY7H_HUB || at != R(0x57) || !player_free() || !grounded()) return 0;
    for (int i = 0; i < NGATE; ++i) {
        const int dx = R(0x0486) - k_gate[i].x, dy = R(0x04CB) + 12 - (k_gate[i].y + ROW);
        if (k_gate[i].at != at || !mm6_wily7h_open(i) || abs(dx) > 4 || dy < -8 || dy > 24) continue;
        S.gate = (uint8_t)i; S.st = i < 8 ? ST_LAND : ST_NONE;
        TR("capsule %d\n", i);
        take_energy();
        warp(k_gate[i].page, k_gate[i].tx, k_gate[i].ty);
        return 1;
    }
    return 0;
}
static void close_them(void)                             /* the capsules of those that are beaten */
{
    for (int i = 0; i < 8; ++i)
        if (mm6_wily7_refights() >> i & 1 && !mm6x_group_on(W4, W4_SW_CAPS7 + i)) mm6_crossover_switch_group(W4, W4_SW_CAPS7 + i);
}
void mm6_wily7h_frame(void)
{
    if (!s_on || cyc_mod_isolated()) return;
    guest();
    if (!S.live || mm6_crossover_current() != W4 || R(0x51) != 0 || R(0xF0) != 0) return;
    close_them();
    if (R(0x046F) >= MM6_WILY7H_HUB) W_(0x0684, mm6_wily7_refights() == 0xFF ? MM6_WILY7H_OUT : MM6_WILY7H_HUB);   /* the restarts */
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
    if (R(0x56) == 0 && !S.land) mm6_coop_touch(touch);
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
    mm6_wily7h_leave();
    if (len) memcpy(&S, in, sizeof S);
    s_guest = -2;                                        /* (host policy: set again next frame) */
    return 1;
}
void mm6_wily7h_enable(int on) { s_on = on; mm6_wily7h_leave(); }
void mm6_wily7h_register(void)
{
    nes_mod_register_savestate_hook("mm6.wily7h", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.wily7h", ss_valid);
}
