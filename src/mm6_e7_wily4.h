/* [MM7] Wily 4 (wily4), from Rockman 7 FC: its machines, its rooms' rules and its boss. Sections as mm6_e7.h's, read with them (mm6_e7_all.h). What
 * the demake's program does and where: tools/crossover/mm7/STAGE_wily4.md. (The eight rematches: mm6_wily7h.c.) */
#ifdef E7_ENUM
       T_W4_MACH7, T_W4_MINI7, T_W4_CAPS7, T_W4_SHOT7, T_W4_WILY7,
#endif
#ifdef E7_MATES
    {MM6X_X9_MM7 + 11, T_W4_MINI7}, {MM6X_X9_MM7 + 11, T_W4_CAPS7}, {MM6X_X9_MM7 + 11, T_W4_SHOT7}, {MM6X_X9_MM7 + 11, T_W4_WILY7}, {MM6X_X9_MM7 + 11, T_FZSHOT7},
#endif
#ifdef E7_ROWS
    {M7(0x24000u), T_W4_MACH7, 21, 38, 0, "MM7 Wily Machine", 0x7F, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x24100u), T_W4_MINI7, 21, 23, 0, "MM7 Wily Machine's small ones", 0x7F, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x24200u), T_W4_CAPS7, 37, 48, 0, "MM7 Wily Capsule", 0x7F, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x24300u), T_W4_SHOT7, 16, 16, 0, "MM7 Wily Capsule's shots", 0x7F, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x24400u), T_W4_WILY7, 16, 16, 0, "MM7 Wily's end", 0x7F, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
#endif
#ifdef E7_CASES
    case T_W4_MACH7: return ai_w4_mach7;
    case T_W4_MINI7: return ai_w4_mini7;
    case T_W4_CAPS7: return ai_w4_caps7;
    case T_W4_SHOT7: return ai_w4_shot7;
    case T_W4_WILY7: return ai_w4_wily7;
#endif
#ifdef E7_PICS                                           /* (machine and capsule themselves are background: w4_sent7) */
    {T_W4_MACH7, "wface", 32, 32, 0, 6, 11, 19, 1, 2}, {T_W4_MACH7, "wmachine", 96, 48, 0, 1, 53, 83, 1, 8},
    {T_W4_MINI7, "wmini", 48, 48, 0, 10, 24, 36, 1, 12}, {T_W4_MINI7, "wgas", 32, 32, 0, 5, 16, 16, 1, 2},
    {T_W4_CAPS7, "thiun", 32, 32, 0, 1, 16, 16, 0, 2},   /* (never seen; every kind has one) */
    {T_W4_SHOT7, "wattack", 32, 32, 0, 9, 16, 16, 0, 14}, {T_W4_SHOT7, "rockman_fire", 32, 32, 0, 3, 16, 19, 1, 10},
    {T_W4_WILY7, "wily_junk3", 16, 16, 0, 5, 8, 8, 0, 4},
    {T_W4_WILY7, "gospel", 48, 32, 0, 4, 24, 16, 1, 4}, {T_W4_WILY7, "gospel", 48, 32, 9, 3, 24, 16, 1, 4},
    {T_W4_WILY7, "wily1forte", 48, 48, 0, 3, 24, 24, 1, 8}, {T_W4_WILY7, "wily1forte", 48, 48, 5, 1, 24, 24, 1, 14},
    /* [RIVAL] Rush in Treble's place when one plays Bass (WL_RUSH on), in the order of Treble's: he stands, and crouches where Treble roars; the beam, its two steps */
    {T_W4_WILY7, "rush", 32, 32, 3, 1, 16, 16, 1, RED7 | 6}, {T_W4_WILY7, "rush", 32, 32, 3, 1, 16, 16, 1, RED7 | 6}, {T_W4_WILY7, "rush", 32, 32, 3, 1, 16, 16, 1, RED7 | 6}, {T_W4_WILY7, "rush", 32, 32, 6, 1, 16, 16, 1, RED7 | 6},
    {T_W4_WILY7, "rush", 32, 32, 0, 3, 16, 16, 1, RED7 | 6},
#endif
#ifdef E7_COLS
    {T_W4_MACH7, {{0x0F, 0x30, 0x21}, {0x27, 0x30, 0x16}}}, {T_W4_MINI7, {{0x0F, 0x30, 0x21}, {0x27, 0x30, 0x16}}}, {T_W4_CAPS7, {{0x0F, 0x30, 0x21}, {0x27, 0x30, 0x16}}},
    {T_W4_SHOT7, {{0x0F, 0x30, 0x21}, {0x27, 0x30, 0x16}}}, {T_W4_WILY7, {{0x0F, 0x30, 0x13}, {0x0F, 0x30, 0x27}}},
#endif
#ifdef E7_HOW
    {T_W4_MACH7, BIG7 | LATE7 | ONLY7}, {T_W4_MINI7, BIG7 | LATE7}, {T_W4_CAPS7, BIG7 | LATE7}, {T_W4_SHOT7, BIG7 | LATE7}, {T_W4_WILY7, BIG7 | LATE7},
#endif
#ifdef E7_AS
    {T_W4_MACH7, 0x0F, 0xFF}, {T_W4_MACH7, 0x16, 0xFF}, {T_W4_MACH7, 0x06, 0xFF}, {T_W4_MACH7, 0x36, 0x27}, {T_W4_MINI7, 0x36, 0x30}, {T_W4_WILY7, 0x03, 0x13},
#endif
#ifdef E7_KEEP
    {T_W4_MACH7, 250}, {T_W4_MINI7, 120}, {T_W4_CAPS7, 120}, {T_W4_SHOT7, 60}, {T_W4_WILY7, 60},
#endif
#ifdef E7_MORE
    {11, 15, M7(0x24000u), 168, 120},                    /* the machine ($4D6B79's scene 11) */
#endif
#ifdef E7_CYCLES
    {11, "wily4"},
#endif
#ifdef E7_CODE_OWN
enum { W47 = MM6X_X9_MM7 + 11 };
#include "mm6_b7_machine.h"
#include "mm6_b7_capsule.h"
/* the lamps' colours ($4D910F): started again and again in scene 1, the capsules' room, and there backwards ($4CC844: 60 down to 0). In the rematches' rooms
 * it stands at its first step: the walls of Slash Man's, Cloud Man's and Turbo Man's have the same colour numbers */
static int w4_glow7(int s, int n, int page, unsigned t)
{
    (void)s; (void)n;
    const int left = 59 - (int)(t % 60);
    return page == 3 ? (left > 0 ? (left - 1) / 10 : 0) : -1;
}
static void w4_tick7(int k, int s)
{
    uint8_t *m = ram7();
    (void)k; (void)s;
    if (mm6_coop_leading() || (m[W4_WHO] != W4_MACHINE && m[W4_WHO] != W4_CAPSULE)) return;
    if (m[W4_HELD] == WH_LAST) m[W4_HELD] = WH_FREE;
    if (m[W4_LIGHT]) --m[W4_LIGHT];
    if (m[W4_WHO] == W4_CAPSULE && m[W4_RING] && ++m[W4_RING] > 250) m[W4_RING] = 0;
    w4_quake7();
}
static void w4_each7(int k, int s) { (void)k; (void)s; if (mm6_coop_ready()) w4_listen7(); }
static const uint8_t (*w4_palette7(void))[3]
{
    static const uint8_t mach[3][3] = {{0x30, 0x11, 0x21}, {0x30, 0x16, 0x21}, {0x11, 0x16, 0x06}}, caps[3][3] = {{0x30, 0x21, 0x16}, {0x30, 0x21, 0x37}, {0x30, 0x27, 0x37}},
        end_[3][3] = {{0x30, 0x37, 0x0F}, {0x30, 0x13, 0x0F}, {0x30, 0x37, 0x13}};
    return ram7()[W4_WHO] == W4_MACHINE ? mach : wc_phase7() >= CPS_OUT ? end_ : caps;
}
static int w4_mine7(void) { return R(0x57) == W4_PAGE && (ram7()[W4_WHO] == W4_MACHINE || ram7()[W4_WHO] == W4_CAPSULE); }
static int w4_busy7(void) { return cyc_mod_isolated() || R(0x51) || R(0x0698) || (R(O_TYPE + 0x16) != 0x80 && R(O_TYPE) != 3 && R(O_TYPE) != 4); }
static void w4_sent7(int k, int s)                       /* machine and capsule themselves */
{
    const uint8_t *m = ram7();
    if (!w4_mine7()) { if (mm6x7_lent()) { if (R(0x57) == W4_PAGE) w4_clear7(k, s); else mm6x7_lend(k, NULL); } return; }
    if (w4_busy7()) return;
    memset(s_w4px, 0, sizeof s_w4px); s_w4ex = mm6_edge_picture(k);
    int any = m[W4_WHO] == W4_MACHINE ? wm_put7() : wc_put7();
    if (m[W4_WHO] == W4_CAPSULE && m[W4_RING]) { w4_ring7(); any = 1; }
    if (any) w4_show7(k, s, w4_palette7()); else w4_clear7(k, s);
}
static void w4_draw7(int k, int s)                       /* their colours, with the sprites */
{
    const uint8_t *m = ram7();
    (void)k;
    if (!w4_mine7() || w4_busy7()) return;
    w4_colours7(s, w4_palette7(), m[W4_WHO] == W4_MACHINE ? m[WMV_ + WMV_N] : wc_white7());
    if (wc_phase7() >= CPS_OUT) {                        /* (the room has the fights' colours) */
        static const uint8_t end[2][3] = {{0x0F, 0x30, 0x13}, {0x0F, 0x30, 0x27}};
        for (int r = 0; r < 2; ++r) put_colours(0x0379 + 4 * r, end[r]);
        for (int o = FIRST_SLOT; rival7() && o <= LAST_SLOT; ++o) if (en_slot_kind(o) == T_W4_WILY7 && R(O_PHASE + o) == WL_TREBLE) put_colours(0x0379, k_rival7[1]);   /* [RIVAL] Rush */
    }
    if (!(m[W4_LIGHT] & 2) && !m[W4_ALARM]) return;
    static const uint8_t k_red7[6] = {0x0F, 0x05, 0x15, 0x25, 0x15, 0x05};
    const int light = m[W4_LIGHT] & 2;                   /* $4CC878: everything behind them white, 2 frames of 4. alert.pc: black turns red and back */
    for (int i = 0; i < 16; ++i) if (light || !(i & 3)) W(0x0360 + i, light ? 0x30 : k_red7[(m[W4_ALARM] - 1) % 6]);
    W(0x0370, R(0x0360)); W(0x46, 1);
    mm6x9_lend_rows(W4_PAGE, 0x1F);
}
#endif
#ifdef E7_STAGES
    [11] = {w4_tick7, w4_each7, .glow = w4_glow7, .draw = w4_draw7, .sent = w4_sent7},
#endif
