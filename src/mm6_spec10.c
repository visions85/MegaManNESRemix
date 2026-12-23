/* [MM10] The flow around Mega Man 10's special stages: mm6_spec10.h. Made like mm6_wily10.c, without its map and chain. */
#include "mm6_spec10.h"
#include "mm6_bosses.h"
#include "mm6_crossover.h"
#include "mm6_crossover9.h"
#include "mm6_save.h"
#include "mm6_select.h"
#include "mm6_weapons.h"
#include "cyc_mod.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W_(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define SS_VERSION 1
static struct {
    uint8_t version, live;                               /* live: one of them is loaded and playing */
    uint16_t down, frames;                               /* down: frames left until the clear (0 none) */
} S;
static int s_on;
static int cur(void) { return mm6_crossover_current(); }

void mm6_spec10_leave(void) { S.live = 0; S.down = S.frames = 0; }
void mm6_spec10_boss_down(int k, int hold)
{
    if (!s_on || k != cur() || !mm6x_is_spec10(k) || S.down) return;
    S.down = (uint16_t)(hold < 1 ? 1 : hold);
    fprintf(stderr, "[spec10] stage %d: boss down\n", k);
}
static void go(uint16_t addr)                            /* the hook's RTS goes to addr (as mm6_wily10.c) */
{
    CycModRegs r;
    cyc_mod_regs(&r);
    const uint8_t s = (uint8_t)(r.s - 2);
    W_(0x0100 + (uint8_t)(s + 1), addr - 1);
    W_(0x0100 + (uint8_t)(s + 2), (addr - 1) >> 8);
    r.s = s;
    cyc_mod_set_regs(&r);
}
int mm6_spec10_result(void)
{
    const int k = cur();
    if (!s_on || k < 0 || R(0x51) != 0 || !mm6x_is_spec10(k)) return 0;
    const int down = S.live == 2;                        /* cleared by the frame below: MM6 has not come by its own way */
    S.live = 0; S.down = 0;
    if (R(0xF0) != 1 || !down) return 0;
    mm6_bosses_set_specials(mm6_bosses_specials() | 2 << (k - MM6X_SPEC10_FIRST));
    mm6_save_write();
    mm6_select_show_game(MM6_SPEC10_PAGE);
    if (mm6_weapons_name(mm6_bosses_weapon(k))) {        /* on with MM6's own way (CDA6): the weapon-get screen, the next one, the select */
        mm6_weapons_grant(mm6_bosses_weapon(k));
        return 0;
    }
    W_(0xF0, 0); W_(0x48, 0x50);                         /* CA3D's faded-out level */
    go(0xCD41);
    return 1;
}
void mm6_spec10_stage_begin(void)
{
    const int k = cur();
    S.live = (uint8_t)(s_on && k >= 0 && mm6x_is_spec10(k) && R(0x51) == 0);
    S.down = S.frames = 0;
    if (S.live && k == MM6X_SPEC10_FIRST) W_(0x0642, 0);   /* he died in the boss fight: no boss door to draw (as mm6_wily10.c) */
}
void mm6_spec10_frame(void)
{
    static const uint8_t start[MM6X_SPEC10_STAGES] = {0x80, 0x38, 0x68};   /* MM10's start places: (384, 608), (304, 848), (352, 832), the column's middle */
    if (!s_on || cyc_mod_isolated() || S.live != 1) return;
    const int k = cur();
    if (k < 0 || !mm6x_is_spec10(k) || R(0x51) != 0 || R(0xF0) != 0) return;
    if (S.frames < 0xFFFF) ++S.frames;
    if (R(0x03A0) == 3 && !R(0x0684) && !R(0x046F) && !R(0x56)) {
        const int x = start[k - MM6X_SPEC10_FIRST];
        if (R(0x0486) != x) { W_(0x0486, x); W_(0x9F, x); }
    }
    static int clear_at = -1;
    if (clear_at < 0) { const char *e = getenv("MM6_SPEC10_CLEAR"); clear_at = e ? atoi(e) : 0; }
    if ((S.down && !--S.down) || (clear_at > 0 && S.frames == clear_at)) { W_(0xF0, 1); S.live = 2; }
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
    memset(&S, 0, sizeof S);
    if (len) memcpy(&S, in, sizeof S);
    return 1;
}
void mm6_spec10_enable(int on) { s_on = on; mm6_spec10_leave(); }
void mm6_spec10_register(void)
{
    nes_mod_register_savestate_hook("mm6.spec10", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.spec10", ss_valid);
}
