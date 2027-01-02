/* Leaving a stage by the window SELECT opens (mm6_retry.c): STAGE SELECT, RETRY STAGE, SAVE AND QUIT (mm6_exit.h). Until
 * 2027-01-01 the pause menu had an EXIT STAGE entry, which was the first of these.
 *
 * mm6_exit_leave() sets $F0 = 2, which ends MM6's play loop after the frame (3E:CD63): the music stops, the picture fades out. At
 * 3E:CD84 (the result dispatch), before the castles' own hooks, mm6.exit.left takes over:
 * STAGE SELECT: what the castles and runs have pending is dropped (mm6_*_leave), and mm6.exit.result goes to CD41, the stage
 *   select (return address $CD40 pushed, as mm6_ending2.c does at CDC0): no death, no lives lost, no password / continue screen,
 *   no weapon get, no beaten bit. The select opens on the stage's game page (Wily stages and refights: MM2).
 * SAVE AND QUIT: the same, but at CD41 mm6_post.c takes MM6 out to the title (mm6_post_quit).
 * RETRY STAGE: $F0 = 3, as a game over, so that every castle and refight chooses the stage it starts again with; at 3F:F2B4 (the
 *   CONTINUE / RETRY screen) mm6_exit_retry_screen() goes on to CD49, the stage from its start. MM6's lives ($A9 = 2 behind that
 *   screen) stay as they are, and the statistics count no game over (they look at $F0 when the play loop ends: 2).
 *
 * Progress. MM2's Wily castle (mm6_wily2.c) keeps the Wily stage reached in save v9 and the hub's
 * capsules (save v10); the centre cell enters that stage again (Wily 5 with all eight capsules
 * done: its gate room). MM6's fortresses: MM6 keeps the fortress stage only in $51 (3F:F0F2 skips
 * the select into the castle map while $51 & 8); here the fortress stage reached ($51 8-15, taken
 * at every stage load 3E:CDC3) is kept (savestate, save v10) and $51 = 0 on leaving, so the select
 * shows; MM6's centre cell (A = $08 at 3F:F18A) then enters that stage through its castle map.
 * Wily 3's refight capsule room keeps the capsules done in MM6's map-change bitmap ($0348-$034B, set by
 * 39:8F42 after a refight win; CE58 clears $0340-$035F on every new stage): they are kept (save v11) and
 * put back when Wily 3 loads again; MM6's ending and a new game forget them.
 * Weapon energy of a castle / fortress stage left this way, or started again, is kept as it was and put back when the
 * same stage loads again (weapons owned since then keep their energy).
 *
 * State: savestate record "mm6.exit" (no NES RAM claimed). */
#include "mm6_exit.h"
#include "mm6_megal.h"   /* [MG] */
#include "mm6_stats.h"
#include "mm6_post.h"
#include "mm6_crossover.h"
#include "mm6_crossover9.h"
#include "mm6_save.h"
#include "mm6_select.h"
#include "mm6_weapons.h"
#include "mm6_wily2.h"
#include "mm6_wily3.h"
#include "mm6_wily4.h"
#include "mm6_wily1.h"
#include "mm6_wily9.h"
#include "mm6_wily7.h"
#include "mm6_wily10.h"   /* [MM10] */
#include "mm6_spec10.h"
#include "mm6_end9.h"   /* [MM9] */
#include "mm6_end10.h"
#include "mm6_endnes.h"  /* [EN] */
#include "mm6_endsup.h"
#include "mm6_wily5.h"   /* [S5] */
#include "mm6_hub.h"   /* [HUB] */
#include "mm6_wily5h.h"   /* [H5] */
#include "mm6_proto.h"
#include "cyc_core.h"
#include "cyc_mod.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))

#define WPN_N 49
#define WILY5 MM6X_WILY5
#define NO_STAGE 0xFF        /* stage codes: crossover k (below MM6_CODE) or MM6_CODE | MM6 $51 */
#define MM6_CODE 0xE0        /* [MM10] (its stages are 131 up: bit 7 alone no longer tells them apart) */
#define IS_MM6(code) (((code) & 0xF0) == MM6_CODE)
#define CAPS_STAGE 0x0E      /* MM6's Wily 3 ($51): the refight capsule room (page 8) */
#define CAPS_AT 0x0348       /* its capsules' bits in MM6's map-change bitmap $0340-$035F */
#define CAPS_N 4
#define CAPS_OPEN 0x034C     /* $FF: the exit (MM6 sets it when $0348-$034B are all $FF, 39:8F74) */

static struct {
    uint8_t version;
    uint8_t how;             /* MM6_LEAVE_*, while leaving */
    uint8_t spare1;          /* (the pause menu's entry, until 2027-01-01) */
    uint8_t leaving;         /* 1 wanted ($F0 set), 2 on its way (CD84), until the next stage or the select */
    uint8_t spare2[4];
    uint8_t fort;            /* MM6 fortress stage reached ($51 8-15), 0 none */
    uint8_t stage;           /* the stage being left */
    uint8_t snap;            /* stage code of the energy snapshot, NO_STAGE none */
    uint8_t mm6[9];          /* $0689-$0691 */
    uint8_t xw[WPN_N];       /* crossover weapons 1-49 */
    uint8_t caps[CAPS_N];    /* MM6 Wily 3's capsule-room bits ($0348-$034B) as left, put back once on entry */
    uint8_t xw9[8];          /* [MM9] weapons 50 (version 3), 51-57 (version 4) */
} M;
#define SS_VERSION 4
#define SS_V1_SIZE (sizeof M - 8 - CAPS_N)
#define SS_V2_SIZE (sizeof M - 8)
#define SS_V3_SIZE (sizeof M - 7)
_Static_assert(offsetof(__typeof__(M), xw9) == SS_V2_SIZE, "xw9 is last");

static int s_on;

int mm6_exit_ready(void) { return s_on && !M.leaving; }

/* continue at addr (a return address addr - 1 pushed; the hook then returns 1 = RTS) */
static void go(uint16_t addr)
{
    CycModRegs r;
    cyc_mod_regs(&r);
    uint8_t s = (uint8_t)(r.s - 2);
    W(0x0100 + (uint8_t)(s + 1), (uint8_t)(addr - 1));
    W(0x0100 + (uint8_t)(s + 2), (uint8_t)((addr - 1) >> 8));
    r.s = s;
    cyc_mod_set_regs(&r);
}
/* ---- leaving -------------------------------------------------------------------------- */
static int code_now(void)
{
    int k = mm6_crossover_current();
    if (k >= 0 && R(0x51) == 0) return mm6_wily2_refight() >= 0 ? WILY5 : mm6_wily5h_refight() >= 0 ? MM6X_WILY5X_FIRST + 2 : k;   /* a refight: Wily 5; [H5] MM5's: Wily 3 */
    return MM6_CODE | (R(0x51) & 0x0F);
}
/* a stage whose progress is kept (MM2 Wily stage, MM6 fortress): energy snapshot */
static int kept(int code) { return IS_MM6(code) ? (code & 8) != 0 : mm6x_is_wily2(code) || mm6x_is_wily3(code) || mm6x_is_wily1(code) || mm6x_is_mm5x(code); }   /* [S3] MM3 Wily too; [S1] MM1's (energy carries over there); [S5] MM5's castle (as MM5) */

static void keep_energy(int code)
{
    uint8_t e[WPN_N + 8];
    M.snap = (uint8_t)code;
    for (int i = 0; i < 9; ++i) M.mm6[i] = R(0x0689 + i);
    mm6_weapons_energies(e, WPN_N + 8);
    memcpy(M.xw, e, WPN_N); memcpy(M.xw9, e + WPN_N, 8);
}
void mm6_exit_leave(int how)
{
    static const char *const k_how[] = {"STAGE SELECT", "RETRY STAGE", "SAVE AND QUIT"};
    if (!mm6_exit_ready() || how < 0 || how > MM6_LEAVE_QUIT) return;
    M.leaving = 1; M.how = (uint8_t)how;
    if (how != MM6_LEAVE_RETRY) mm6_stats_add(STAT_EXITS, 1);
    W(0xF0, 2);                                                     /* the play loop ends after this frame */
    fprintf(stderr, "[exit] %s\n", k_how[how]);
}
/* 3E:CD84, before every other hook there: the screen is black */
static int on_left(uint16_t addr)
{
    (void)addr;
    if (!s_on || cyc_mod_isolated() || M.leaving != 1) return 0;
    M.leaving = 2;
    M.stage = (uint8_t)code_now();
    if (M.how == MM6_LEAVE_RETRY) {
        if (kept(M.stage)) keep_energy(M.stage);
        W(0xF0, 3);
        return 0;
    }
    mm6_wily2_leave();                                              /* no chain, refight or map pending */
    mm6_wily3_leave();                                              /* [S3] */
    mm6_wily4_leave();                                              /* [S4] (MM4's castle: energy refilled on entry, not kept) */
    mm6_wily1_leave();                                              /* [S1] */
    mm6_wily5_leave();                                              /* [S5] (castle progress and W3's refights stay) */
    mm6_wily9_leave();                                              /* [MM9] its castle */
    mm6_spec10_leave();
    mm6_wily10_leave();                                             /* [MM10] its castle */
    mm6_wily7_leave();                                              /* [MM7] its castle */
    mm6_endnes_leave();                                             /* [EN] */
    mm6_end10_leave();
    mm6_end9_leave();                                               /* [E9] Endless Attack: the run ends, its count kept */
    mm6_hub_leave();                                                /* [HUB] (the select shows the room's page) */
    return 0;
}
/* 3F:F2B4 (JSR from 3E:CD8A), the CONTINUE / RETRY screen: none for a RETRY from the window; 1: the hook's RTS is taken */
int mm6_exit_retry_screen(void)
{
    if (!s_on || cyc_mod_isolated() || M.leaving != 2 || M.how != MM6_LEAVE_RETRY) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    r.s = (uint8_t)(r.s + 2);                                       /* (the JSR's) */
    cyc_mod_set_regs(&r);
    M.leaving = 0;
    W(0xF0, 0);
    fprintf(stderr, "[exit] the stage again, from its start\n");
    go(0xCD49);
    return 1;
}

/* 3E:CD84 (LDA $F0 after the play loop, the screen faded out) */
static int on_result(uint16_t addr)
{
    (void)addr;
    if (!s_on || cyc_mod_isolated()) return 0;
    mm6x7_lend_over();
    if (M.leaving != 2 || M.how == MM6_LEAVE_RETRY) {
        if (mm6_megal_result()) return 0;                           /* [MG] its card comes ($F0 = 4) */
        const int en = mm6_endnes_result();                         /* [EN] MM1-6's Endless: first, its stages are the others' */
        if (en) return en == 2;
        int hub = mm6_hub_result();                                 /* [HUB] the rematch room's teleports */
        if (hub == 2) {                                             /* its exit: back to the select, the room's page */
            W(0x51, 0);
            mm6_select_show_game(mm6_hub_take_left() ? MM6_SPECIAL_PAGE : 6);
            W(0xF0, 0);
            W(0x48, 0x50);
            go(0xCD41);
            return 1;
        }
        if (hub) return 0;                                          /* a stage loads ($F0 = 2) */
        const int e10 = mm6_end10_result(), e9 = e10 ? 0 : mm6_end9_result();   /* [E10] */
        if (e10 == 2 || e9 == 2) return 0;                          /* [ES] another game's stage loads ($F0 = 2) */
        if (e10 || e9) return 1;                            /* [E9] Endless Attack: a teleporter, or the run ends */
        if (mm6_wily9_result()) return 1;                           /* [MM9] its castle */
        if (mm6_spec10_result()) return 1;                          /* [MM10] its special stages */
        if (mm6_wily10_result()) return 1;                          /* [MM10] its castle */
        if (mm6_wily7_result()) return 1;                           /* [MM7] its castle */
        if (mm6_wily5_result()) return 1;                           /* [S5] MM5's castle flow (no hooks of its own) */
        return mm6_wily1_result();                                  /* [S1] MM1's castle flow (no hooks of its own) */
    }
    M.leaving = 0;
    int code = M.stage;
    if (M.how == MM6_LEAVE_QUIT) mm6_post_quit();
    if (mm6_megal_run()) {                                          /* [MG] a run: nothing of its stage is kept here */
        if (mm6_megal_exit_stage()) return 0;                       /* over: its card */
        fprintf(stderr, "[exit] left the Megalopolis -> stage select\n");
        go(0xCD41);
        return 1;
    }
    const int endless = mm6_endnes_take_left();                     /* [EN] a run: nothing of its stage is kept */
    if (kept(code) && !endless) keep_energy(code);
    if (IS_MM6(code)) {
        if (code & 8) {                                             /* else $51 stays (MM6 stage) */
            W(0x51, 0);
            if (!endless) M.fort = (uint8_t)(code & 0x0F);
            if (!endless) for (int i = 0; i < CAPS_N; ++i) M.caps[i] = M.fort == CAPS_STAGE ? R(CAPS_AT + i) : 0;
        }
        mm6_select_show_game(6);
    } else {
        W(0x51, 0);
        mm6_select_show_game(mm6x_is_end9(code) || mm6x_is_end10(code) ? MM6_ENDLESS_PAGE : mm6x_is_spec10(code) || mm6x_is_spec9(code) ? MM6_SPECIAL_PAGE : mm6x_game_of(code));   /* [MM9] */
    }
    if (endless) mm6_select_show_game(MM6_ENDLESS_PAGE);
    if (mm6_hub_take_left()) mm6_select_show_game(MM6_SPECIAL_PAGE);   /* [HUB] left the room or a rematch */
    W(0xF0, 0);
    W(0x48, 0x50);                                                  /* CA3D's faded-out level */
    mm6_save_write();
    if (IS_MM6(code)) fprintf(stderr, "[exit] left MM6 stage $%02X -> stage select\n", code & 0x0F);
    else fprintf(stderr, "[exit] left crossover stage %d -> stage select\n", code);
    go(0xCD41);                                                     /* MM6's stage select */
    return 1;
}
/* Wily 3 loads (3E:CDC3, after CE58 cleared $0340-$035F on a new stage): the capsules done when it was
 * left by EXIT STAGE (or saved) go back, once, with the exit as MM6 opens it after the 8th (39:8F74);
 * later loads (a death: CD4C keeps them; a game over: CD49 clears them, as MM6 does) keep MM6's own. */
static void restore_caps(void)
{
    int any = 0, all = 1;
    for (int i = 0; i < CAPS_N; ++i) { any |= M.caps[i]; all &= M.caps[i] == 0xFF; }
    if (!any) return;
    for (int i = 0; i < CAPS_N; ++i) W(CAPS_AT + i, R(CAPS_AT + i) | M.caps[i]);
    if (all) W(CAPS_OPEN, 0xFF);
    fprintf(stderr, "[exit] MM6 Wily 3: capsules %02X %02X %02X %02X put back\n", M.caps[0], M.caps[1], M.caps[2], M.caps[3]);
    memset(M.caps, 0, sizeof M.caps);
}
/* 3E:CDC3, a stage loads ($51; after CE58 on a new stage) */
static int on_stage_begin(uint16_t addr)
{
    (void)addr;
    if (!s_on || cyc_mod_isolated()) return 0;
    M.leaving = 0;
    mm6_controls_rearm(MM6_REARM_NONE);                             /* before the teleporters' own, below */
    mm6_megal_stage_begin();                                        /* [MG] before all: its $51 */
    mm6_endnes_stage_begin();                                       /* [EN] first: its page and $51 */
    mm6_wily1_stage_begin();                                        /* [S1] first: puts $51 back after MM1's intro */
    mm6_wily5_stage_begin();                                        /* [S5] puts $51 back after C5's scene */
    mm6_wily9_stage_begin();                                        /* [MM9] */
    mm6_spec10_stage_begin();
    mm6_wily10_stage_begin();                                       /* [MM10] */
    mm6_wily7_stage_begin();                                        /* [MM7] */
    mm6_end10_stage_begin();                                        /* [E10] */
    mm6_end9_stage_begin();                                         /* [E9] */
    mm6_hub_stage_begin();                                          /* [HUB] the dark capsules */
    mm6_stats_stage_begin();                                        /* [ST] */
    /* 3A:8250 sets the object cursors at the load, facing left ($70 = 2, as last scrolled) by the next page's first
     * object: none on the last page (a teleporter into a boss room), and the whole stage's objects would come */
    if (mm6_crossover_current() >= 0) W(0x70, 1);
    if (mm6_endnes_run() || mm6_megal_run()) return 0;              /* [EN] [MG] nothing reached, no energy put back */
    if (R(0x51) & 8) M.fort = R(0x51);
    if (R(0x51) == CAPS_STAGE) restore_caps();
    int code = code_now();
    /* Wily 5 from its start with all eight capsules done (entered again after EXIT STAGE, or from
     * the save): its hub has nothing left, the restart is the gate room (as after the 8th win) */
    if (code == WILY5 && R(0x0684) == 0 && mm6_wily2_hub_done() == 0xFF && mm6_wily2_refight() < 0) W(0x0684, 1);
    if (M.snap == NO_STAGE || code != M.snap) return 0;
    for (int i = 0; i < 9; ++i)
        if (M.mm6[i] != 0x80 && R(0x0689 + i) != 0x80) W(0x0689 + i, M.mm6[i]);
    uint8_t e[WPN_N + 8];
    memcpy(e, M.xw, WPN_N); memcpy(e + WPN_N, M.xw9, 8);
    mm6_weapons_set_energies(e, WPN_N + 8);
    M.snap = NO_STAGE;
    fprintf(stderr, "[exit] %s %d entered again: energy as left\n", IS_MM6(code) ? "MM6 stage" : "crossover stage", IS_MM6(code) ? code & 0x0F : code);
    return 0;
}

/* 3E:D1F3 (LDA #$3B / JSR CB91 / JMP 3B:876E): MM6's ending, entered from Wily's last scene
 * (39:918E) and running to its JMP RESET (3B:8B60). The game is beaten: the fortress stage
 * reached is forgotten (and saved), so CONTINUE afterwards starts the fortresses at Mr. X 1. */
static int on_ending(uint16_t addr)
{
    (void)addr;
    if (!s_on || cyc_mod_isolated()) return 0;
    if (mm6_megal_ending()) return 1;                               /* [MG] a stage of the run: won */
    fprintf(stderr, "[exit] MM6 ending ($51 $%02X): fortress progress cleared\n", R(0x51));
    M.fort = 0;
    memset(M.caps, 0, sizeof M.caps);
    if (IS_MM6(M.snap)) M.snap = NO_STAGE;
    mm6_endsup_mm6_ending();                                        /* [ES] completed: its Endless opens */
    mm6_save_write();
    return 0;
}
int mm6_exit_fortress_choice(int a)
{
    return s_on && a == 8 && M.fort >= 8 && M.fort <= 15 ? M.fort : a;
}
uint8_t mm6_exit_fortress(void) { return M.fort; }
void mm6_exit_set_fortress(uint8_t b)
{
    M.fort = b >= 8 && b <= 15 ? b : 0;
    M.snap = NO_STAGE;
    memset(M.caps, 0, sizeof M.caps);
}
void mm6_exit_caps(uint8_t out[4]) { memcpy(out, M.caps, CAPS_N); }
void mm6_exit_set_caps(const uint8_t in[4]) { memcpy(M.caps, in, CAPS_N); }

/* ---- savestate ----------------------------------------------------------------------- */
static int ss_get(uint8_t *out, int cap)
{
    if (cap < (int)sizeof M) return -1;
    M.version = SS_VERSION;
    memcpy(out, &M, sizeof M);
    return (int)sizeof M;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    return in && ((len == (int)sizeof M && in[0] == SS_VERSION) || (len == (int)SS_V1_SIZE && in[0] == 1) || (len == (int)SS_V2_SIZE && in[0] == 2) || (len == (int)SS_V3_SIZE && in[0] == 3)) && in[1] <= 2 && in[2] <= 1 && in[3] <= 2 && in[4] <= 2;
}
static void reset(void) { memset(&M, 0, sizeof M); M.snap = NO_STAGE; M.stage = NO_STAGE; }
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    reset();
    if (len) memcpy(&M, in, (size_t)len);                          /* version 1: no capsules */
    if (len && len < (int)sizeof M) memset(M.xw9 + (len == (int)SS_V3_SIZE), 0x80, 8u - (len == (int)SS_V3_SIZE));
    M.version = SS_VERSION;
    return 1;
}

static const char *const k_hooks[] = {"mm6.exit.left", "mm6.exit.result", "mm6.exit.stage-begin", "mm6.exit.ending"};
void mm6_exit_enable(int on)
{
    s_on = on != 0;
    reset();
    for (unsigned i = 0; i < sizeof k_hooks / sizeof k_hooks[0]; ++i) nes_mod_set_function_hook_enabled(k_hooks[i], s_on);
}
void mm6_exit_register_first(void) { nes_mod_register_function_entry_plugin("mm6.exit.left", 0xCD84, on_left); }
void mm6_exit_register(void)
{
    reset();
    nes_mod_register_function_entry_plugin("mm6.exit.result", 0xCD84, on_result);
    nes_mod_register_function_entry_plugin("mm6.exit.stage-begin", 0xCDC3, on_stage_begin);
    nes_mod_register_function_entry_plugin("mm6.exit.ending", 0xD1F3, on_ending);
    nes_mod_register_savestate_hook("mm6.exit", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.exit", ss_valid);
}
