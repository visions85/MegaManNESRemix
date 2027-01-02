/* [MM7] Slash Man's stage (slash), from Rockman 7 FC: its enemies, its rooms' machinery and Slash Man. Sections as mm6_e7.h's, read with them
 * (mm6_e7_all.h). What the demake's program does and where: tools/crossover/mm7/STAGE_slash.md. */
#ifdef E7_ENUM
       T_SL_LOG7, T_SL_STEGO7, T_SL_STEGA7, T_SL_TEKU7, T_SL_HIVE7, T_SL_BEE7, T_SL_EGG7, T_SL_GABY7, T_SLASH7, T_SL_BLADE7, T_SL_KING7, T_SL_KINGX7, T_SL_JAIL7,
#endif
#ifdef E7_MASTERS
    {MM6X_X9_MM7 + 3, T_SLASH7, 72, 15, {0}, {0}, {0}, {0}, {0}, 0, 15, {{0, 1}, {4, 4}, {1, 4}, {4, 60}, {3, 5}, {2, 5}, {9, 5}, {8, 5}, {7, 5}, {6, 5}, {5, 5}, {6, 5}, {2, 30}, {3, 7}, {4, 1}}},
#endif
#ifdef E7_MATES
    {MM6X_X9_MM7 + 3, T_SL_BEE7}, {MM6X_X9_MM7 + 3, T_SL_STEGA7}, {MM6X_X9_MM7 + 3, T_SL_BLADE7}, {MM6X_X9_MM7 + 3, T_SL_KING7}, {MM6X_X9_MM7 + 3, T_SL_KINGX7},
#endif
#ifdef E7_ROWS
    {M7(0x7000u), T_SL_LOG7, 32, 16, 0, "MM7 log", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x7100u), T_SL_STEGO7, 52, 44, 0, "MM7 stegosaur", 24, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x7180u), T_SL_STEGA7, 14, 14, 0, "MM7 stegosaur's arms", 1, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x7200u), T_SL_TEKU7, 32, 16, 0, "MM7 long neck", 0x7F, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x7300u), T_SL_HIVE7, 20, 22, 0, "MM7 beehive", 2, 2, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x7400u), T_SL_BEE7, 14, 14, 0, "MM7 bee", 1, 2, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x7500u), T_SL_EGG7, 16, 15, 0, "MM7 egg", 2, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x7600u), T_SL_GABY7, 16, 12, 0, "MM7 spinning spike (brown)", 1, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x7700u), T_SLASH7, 20, 30, 0, "Slash Man", 28, 4, -15, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x7780u), T_SL_BLADE7, 16, 16, 0, "MM7 claws and slime", 1, 2, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x7800u), T_SL_KING7, 48, 48, 0, "MM7 T. rex", 32, 3, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x7880u), T_SL_KINGX7, 24, 20, 0, "MM7 T. rex's fire", 1, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x7900u), T_SL_JAIL7, 64, 48, 0, "MM7 cage", 0x7F, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
#endif
#ifdef E7_CASES
    case T_SL_LOG7: return ai_sl_log7;
    case T_SL_STEGO7: return ai_sl_stego7;
    case T_SL_STEGA7: return ai_sl_stega7;
    case T_SL_TEKU7: return ai_sl_teku7;
    case T_SL_HIVE7: return ai_sl_hive7;
    case T_SL_BEE7: return ai_sl_bee7;
    case T_SL_EGG7: return ai_sl_egg7;
    case T_SL_GABY7: return ai_sl_gaby7;
    case T_SLASH7: return ai_slash7;
    case T_SL_BLADE7: return ai_sl_blade7;
    case T_SL_KING7: return ai_sl_king7;
    case T_SL_KINGX7: return ai_sl_kingx7;
    case T_SL_JAIL7: return ai_sl_jail7;
#endif
#ifdef E7_PICS
    {T_SL_LOG7, "maruta", 48, 16, 0, 1, 24, 22, 0, 4}, {T_SL_LOG7, "maruta", 48, 16, 3, 1, 24, 20, 0, 4}, {T_SL_LOG7, "maruta", 48, 16, 6, 1, 24, 18, 0, 4},
    {T_SL_LOG7, "maruta", 48, 16, 9, 1, 24, 16, 0, 4}, {T_SL_LOG7, "maruta", 48, 16, 12, 1, 24, 14, 0, 4}, {T_SL_LOG7, "maruta", 48, 16, 15, 1, 24, 12, 0, 4},
    {T_SL_LOG7, "maruta", 48, 16, 0, 18, 24, 10, 0, 4},
    {T_SL_STEGO7, "sutegorasu", 96, 48, 0, 36, 61, 25, 1, 4}, {T_SL_STEGA7, "sutegorasu_at", 32, 32, 0, 40, 16, 16, 1, 4}, {T_SL_STEGA7, "bomb", 64, 64, 0, 16, 32, 32, 0, 2},
    /* (at its back, which he rides on) */
    {T_SL_TEKU7, "tekunodon", 112, 80, 0, 1, 56, 57, 1, 12}, {T_SL_TEKU7, "tekunodon", 112, 80, 1, 1, 56, 57, 1, 12},
    {T_SL_TEKU7, "tekunodon", 112, 80, 2, 1, 56, 45, 1, 12}, {T_SL_TEKU7, "tekunodon", 112, 80, 3, 1, 56, 37, 1, 12},
    {T_SL_TEKU7, "tekunodon", 112, 80, 4, 1, 56, 37, 1, 12}, {T_SL_TEKU7, "tekunodon", 112, 80, 5, 1, 56, 37, 1, 12},
    {T_SL_TEKU7, "tekunodon", 112, 80, 6, 1, 56, 32, 1, 12}, {T_SL_TEKU7, "tekunodon", 112, 80, 7, 1, 56, 33, 1, 12},
    {T_SL_TEKU7, "tekunodon", 112, 80, 8, 1, 56, 34, 1, 12}, {T_SL_TEKU7, "tekunodon", 112, 80, 9, 1, 56, 32, 1, 12},
    {T_SL_TEKU7, "tekunodon", 112, 80, 10, 1, 56, 33, 1, 12}, {T_SL_TEKU7, "tekunodon", 112, 80, 11, 1, 56, 34, 1, 12},
    {T_SL_TEKU7, "tekunodon", 112, 80, 12, 1, 56, 57, 1, 12}, {T_SL_TEKU7, "tekunodon", 112, 80, 13, 1, 56, 25, 1, 12},
    {T_SL_TEKU7, "tekunodon", 112, 80, 14, 1, 56, 29, 1, 12}, {T_SL_TEKU7, "tekunodon", 112, 80, 15, 1, 56, 57, 1, 12},
    {T_SL_TEKU7, "tekunodon", 112, 80, 16, 1, 56, 45, 1, 12}, {T_SL_TEKU7, "tekunodon", 112, 80, 17, 1, 56, 9, 1, 12},
    {T_SL_TEKU7, "tekunodon", 112, 80, 18, 1, 56, 32, 1, 12}, {T_SL_TEKU7, "tekunodon", 112, 80, 19, 1, 56, 33, 1, 12},
    {T_SL_TEKU7, "tekunodon", 112, 80, 20, 1, 56, 34, 1, 12}, {T_SL_TEKU7, "tekunodon", 112, 80, 21, 1, 56, 32, 1, 12},
    {T_SL_TEKU7, "tekunodon", 112, 80, 22, 1, 56, 33, 1, 12}, {T_SL_TEKU7, "tekunodon", 112, 80, 23, 1, 56, 34, 1, 12},
    {T_SL_HIVE7, "hive", 48, 32, 0, 6, 23, 12, 0, 10}, {T_SL_BEE7, "bee", 32, 32, 0, 4, 16, 13, 1, 10},
    {T_SL_EGG7, "tamagodon", 32, 32, 0, 24, 15, 23, 1, 12},
    {T_SL_GABY7, "sgabyoru_e", 32, 16, 0, 4, 16, 10, 1, 12}, {T_SL_GABY7, "kemuri", 8, 8, 0, 3, 4, 4, 1, 2},
    {T_SLASH7, "slashman", 64, 48, 0, 30, 24, 32, 1, 12}, {T_SLASH7, "damage", 32, 32, 0, 1, 16, 16, 0, 4},
    {T_SL_BLADE7, "slashman_claw", 64, 32, 0, 5, 32, 16, 1, 2}, {T_SL_BLADE7, "slashman_beto", 32, 32, 0, 12, 16, 16, 0, 10},
    {T_SL_BLADE7, "buster", 32, 32, 11, 1, 16, 16, 0, 10}, {T_SL_BLADE7, "kemuri", 8, 8, 0, 3, 4, 4, 0, 2},
    /* (its lamps, from its head) */
    {T_SL_KING7, "king", 104, 80, 1, 1, 72, 50, 0, 8}, {T_SL_KING7, "king", 104, 80, 3, 1, 72, 44, 0, 8}, {T_SL_KING7, "king", 104, 80, 5, 1, 72, 43, 0, 8},
    {T_SL_KING7, "king", 104, 80, 7, 1, 72, 43, 0, 8}, {T_SL_KING7, "king", 104, 80, 9, 1, 72, 42, 0, 8}, {T_SL_KING7, "king", 104, 80, 21, 1, 72, 50, 0, 8},
    {T_SL_KING7, "king", 104, 80, 23, 1, 72, 44, 0, 8}, {T_SL_KING7, "king", 104, 80, 25, 1, 72, 43, 0, 8}, {T_SL_KING7, "king", 104, 80, 27, 1, 72, 43, 0, 8},
    {T_SL_KING7, "king", 104, 80, 29, 1, 72, 42, 0, 8},
    {T_SL_KINGX7, "king_fire", 32, 32, 0, 9, 16, 16, 0, 4}, {T_SL_KINGX7, "king_at", 32, 32, 0, 3, 16, 16, 0, 8},
    {T_SL_JAIL7, "beat_jail", 32, 32, 0, 8, 16, 16, 0, 10}, {T_SL_JAIL7, "beat", 32, 32, 0, 4, 16, 16, 1, 10}, {T_SL_JAIL7, "jail", 64, 48, 0, 1, 32, 24, 0, 4},
    {T_SL_JAIL7, "jail_link", 8, 8, 0, 1, 4, 4, 0, 4},
#endif
#ifdef E7_COLS
    {T_SL_LOG7, {{0x0F, 0x30, 0x17}, {0}}}, {T_SL_STEGO7, {{0x0F, 0x30, 0x29}, {0}}}, {T_SL_STEGA7, {{0x0F, 0x30, 0x29}, {0}}}, {T_SL_TEKU7, {{0x0F, 0x30, 0x29}, {0x0F, 0x30, 0x27}}},
    {T_SL_HIVE7, {{0}, {0x0F, 0x05, 0x26}}}, {T_SL_BEE7, {{0}, {0x0F, 0x05, 0x26}}}, {T_SL_EGG7, {{0x0F, 0x11, 0x28}, {0x0F, 0x2B, 0x28}}},
    {T_SL_GABY7, {{0x0F, 0x30, 0x17}, {0x0F, 0x30, 0x29}}}, {T_SLASH7, {{0x0F, 0x30, 0x1A}, {0x0F, 0x05, 0x26}}}, {T_SL_BLADE7, {{0}, {0x0F, 0x05, 0x26}}},
    {T_SL_KING7, {{0}, {0x1A, 0x2A, 0x30}}}, {T_SL_KINGX7, {{0x05, 0x26, 0x30}, {0x1A, 0x2A, 0x30}}},
    {T_SL_JAIL7, {{0x0F, 0x33, 0x30}, {0x0F, 0x11, 0x2C}}},
#endif
#ifdef E7_HOW
    {T_SL_STEGO7, BIG7 | TWICE7 | EVEN7}, {T_SL_STEGA7, BIG7}, {T_SL_TEKU7, BIG7 | TWICE7 | EVEN7},
    {T_SLASH7, BIG7 | LATE7}, {T_SL_BLADE7, BIG7 | LATE7}, {T_SL_KING7, BIG7 | ONLY7}, {T_SL_KINGX7, BIG7},
#endif
#ifdef E7_KEEP
    {T_SL_STEGO7, 48}, {T_SL_TEKU7, 112}, {T_SL_EGG7, 24}, {T_SL_KING7, 255}, {T_SL_KINGX7, 24}, {T_SL_JAIL7, 255},
#endif
#ifdef E7_AS
    {T_SLASH7, 0x37, 0x30}, {T_SL_KINGX7, 0x06, 0x05}, {T_SL_JAIL7, 0x00, 0x33}, {T_SL_EGG7, 0x30, 0x28},                             /* (its eyes) */
#endif
#ifdef E7_PARS
#endif
#ifdef E7_SPAWN
    {"maruta", M7(0x7000u), 0, 24, 10, par_num7, 4}, {"sutegorasu", M7(0x7100u), 0, 61, 25, NULL, 4}, {"tekunodon", M7(0x7200u), 0, 56, 57, NULL, 4},
    {"jail", M7(0x7900u), 0, 32, 56, NULL, 4}, {"hive", M7(0x7300u), 0, 23, 12, NULL, 4}, {"tamagodon", M7(0x7500u), 0, 15, 23, NULL, 4}, {"sgabyoru", M7(0x7600u), 0, 16, 10, par_left7, 4},
#endif
#ifdef E7_MORE
#endif
#ifdef E7_CYCLES
    {3, "taki"}, {3, "king_appear"},
#endif
#ifdef E7_BASE
    {3, 14 * 16 + 7, 28, 17 * 16 - 1, 41, 0x92},         /* (the sky the T. rex's class draws there, TKingBack $481184) */
#endif
#ifdef E7_TERRAIN
/* the ladder behind the last tree: seen and climbed once that has burnt (mm6_b7_slash_tree.h) */
static int slash_change7(int p, int x, int y, int *chip, uint16_t *attr)
{
    if (x != 10 || !((p == 26 && y >= 1 && y <= 6) || (p == 27 && (y == 13 || y == 14)))) return 0;
    *chip = RM7_BOTH; *attr = p == 27 && y == 13 ? M9_LTOP : M9_LADDER;
    return M10_SW_EXIT;
}
#endif
#ifdef E7_CHANGES
    [3] = slash_change7,
#endif
#ifdef E7_CODE_OWN
enum { SLASH7 = MM6X_X9_MM7 + 3 };
/* a frame's fall in quarter px: v, one more each frame, 28 at most ($3C + $34 of nearly everything here) */
static void sl_drop7(Obj *o) { o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64; }
static int sl_cell7(int v) { return v & ~15; }

/* The log in the waterfall (TMaruta 47ED9C): comes up over its edge (steps 0-5, 6 frames each), turns, and falls with the water (v / 8 px a
 * frame, v to 24) far under the room; then again. He stands on it: while it comes up it goes back at once; else it turns 3 times as fast. All
 * run by the room's clock, so that those of a waterfall keep their order (their argument: 30 frames each).
 * phase: the step + 1, OFF7 under the screen; aux: the height of its place; vx: 1 it turned once, 2 he stands on it; vy: v */
enum { ML7_TURNED = 1, ML7_ON = 2, ML7_OFF = 40 };
static int sl_log_fall7(Obj *o)                          /* a frame of it: the 1/256 px it falls */
{
    int s = o->phase - 1;
    if (++o->timer - 128 >= (s >= 20 ? 2 : 6)) { o->timer = 128; if (s == 17) { s = 6; o->vx |= ML7_TURNED; } else if (s == 24) s = 0; else ++s; }
    o->phase = s + 1;
    if ((s < 12 || s > 18) && !(o->vx & ML7_TURNED)) return 0;
    const int d = o->vy * 32;
    if (o->vy < 24) ++o->vy;
    return d;
}
static void sl_log_run7(Obj *o)
{
    if (o->phase == ML7_OFF) {                           /* (224 px further, 3 a frame) */
        if (++o->timer < 75) return;
        o->phase = 1; o->timer = 128; o->vx = o->vy = 0; o->y = o->aux * 256;
        return;
    }
    const int d = sl_log_fall7(o), s = o->phase - 1;
    if (d || o->vx & ML7_TURNED || s >= 12) { o->y += d; if (s < 20) { if (px(o->y) > 240) { o->phase = ML7_OFF; o->timer = 0; o->y = 240 * 256; } return; } }
    o->y = (o->aux + (s < 6 ? 2 * (6 - s) : s >= 20 ? 2 * (s - 19) : 0)) * 256;
}
static void ai_sl_log7(Obj *o)
{
    if (!o->phase) {
        const int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        o->aux = px(o->y); o->phase = 1; o->vx = o->vy = 0;
        int late = 30 * param(o, i) - room_time7();
        for (o->timer = 128 - (late > 0 ? late : 0); late < 0; ++late) sl_log_run7(o);
    }
    const int32_t x0 = o->x, y0 = o->y;
    const int ride = en_oneway(o), s = o->phase - 1;
    o->right = 0; o->hitbox = (uint8_t)en_hitbox(32, 16);
    if (ride && !(o->vx & ML7_ON)) {
        o->vx |= ML7_ON;
        if (s < 6) { o->phase = (s ? 25 - s : 0) + 1; o->timer = 128; SFX7(waterin, 0x22); }
    }
    if (!ride) o->vx &= ~ML7_ON;
    else if (s < 9 && !(o->vx & ML7_TURNED)) for (int i = 0; i < 2; ++i) if (o->timer < 128 + 5) ++o->timer;
    sl_log_run7(o);
    const int n = o->phase - 1;
    o->hidden = o->phase == ML7_OFF;
    if (o->hidden) { o->cls = 0; return; }
    en_hold(o, n < 6 ? n : n >= 20 ? 25 - n : 6 + (n - 6) % 6 * 3 + (n < 12 ? 1 : 2));
    en_carry(o, ride, x0, y0);
}

/* The stegosaur (TSutegorasu 47DB24): four rounds of steps forward, 15 px each, the ground shaking under it; then its weapons: with him in
 * front the three cutters of its back, else a missile, and one more; then it turns round and does that again. Its head (a child that is not
 * seen) is all that can be hurt. phase: the step + 1; aux: the rounds, bit 7 it is to turn, bit 6 it has made a step */
enum { SG7_TURN = 0x80, SG7_WALKED = 0x40, SG7_HEAD = 0x90, SG7_CUTTER = 0x10 };
static int owned7(int type, int phase) { return type == T_SL_STEGO7 && phase == SG7_HEAD; }   /* (mm6_en9x_owned: the picture's edge took the head away and left the rest, which nothing hurts) */
static const uint8_t k_sl_stego7[58][2] = {              /* cell, frames */
    {0, 12}, {1, 8}, {2, 8}, {3, 8}, {4, 8}, {5, 8}, {0, 1}, {0, 1}, {0, 1}, {0, 1},
    {6, 8}, {7, 8}, {8, 8}, {7, 8}, {6, 8}, {12, 8}, {13, 8}, {14, 8}, {13, 8}, {12, 8}, {18, 8}, {19, 8}, {20, 8}, {19, 8}, {18, 8},
    {9, 8}, {10, 8}, {11, 8}, {16, 8}, {17, 8},
    {0, 24}, {26, 8}, {30, 8}, {31, 8}, {32, 8}, {33, 8}, {34, 8}, {35, 16}, {34, 8}, {33, 8}, {32, 8}, {31, 30}, {30, 8}, {24, 8}, {25, 8}, {26, 8}, {0, 24},
    {0, 1}, {0, 1}, {0, 1}, {0, 8}, {16, 8}, {17, 8}, {16, 8}, {0, 16}, {16, 8}, {17, 8}, {16, 8},
};
static void sl_stego_part7(const Obj *o, int n)          /* cutter n (1-3), or the missile (4) */
{
    static const int8_t at[4][2] = {{19, 0}, {15, -5}, {9, -13}, {20, -7}};
    const int r = o->right ? 1 : -1, s = child_as(o, T_SL_STEGA7, px(o->x) + at[n - 1][0] * r, px(o->y) + at[n - 1][1], o->right, SG7_CUTTER + n);
    if (s >= 0 && n == 4) W(O_AUX + s, o->right ? 9 : 27);
    if (n == 4) SFX7(boostmini, 0x3C); else if (n == 1) SFX7(spin, 0x2B);
}
static void sl_stego_attack7(Obj *o)
{
    const int front = o->right ? player_x() > px(o->x) - 13 : player_x() < px(o->x) + 14;
    o->phase = (front ? 10 : 50) + 1; o->timer = 0; o->aux &= SG7_TURN;
    sl_stego_part7(o, front ? 1 : 4);
}
static int sl_cos7(int d) { return d % 2 ? (mm6_cos7(5 * (d - 1)) + mm6_cos7(5 * (d + 1))) * 257 / 512 : mm6_cos7(5 * d); }   /* d: in 5 degrees */
/* a missile's or cutter's frame */
static void ai_sl_stega7(Obj *o)
{
    if (child7(o)) return;
    const int at = run7(T_SL_STEGA7, "sutegorasu_at"), n = o->phase - SG7_CUTTER, r = o->right ? 1 : -1;
    if (n == 4) {                                        /* 47E7DC: 2 px a frame, for 240 frames 10 degrees nearer to him every third; aux: where to, in 5 degrees */
        static const uint8_t cell[8] = {8, 7, 6, 27, 28, 29, 26, 9};
        int x, y; en_player_pos(&x, &y);
        if (!o->timer) o->hp = 1;
        box(o, 1, 2, 11, 11);
        if (en_take_hits(o) == 2) { o->fate = 5; SFX7(explosion, 0x27); return; }
        o->vx = 2 * sl_cos7(o->aux); o->vy = -2 * sl_cos7(o->aux + 54);
        if (o->timer < 240 && ++o->timer % 3 == 0) {
            const int side = (o->vx * (y - px(o->y)) - o->vy * (x - px(o->x))) / 256;
            o->aux = (o->aux + (side > 0 ? 70 : 2)) % 72;
        }
        o->right = 1; en_hold(o, at + cell[((o->aux * 5 + 22) / 45) % 8] + (R(0xF3) / 5 % 2) * 10);
        en_move_free(o);
        return;
    }
    static const uint8_t v[3][3] = {{6, 48, 154}, {7, 64, 102}, {9, 80, 51}};   /* half its box; how it leaves: up (1/16 px a frame), forward (1/64) */
    const int half = v[n - 1][0], t = R(0xF3) / 2 % 4;
    box(o, 6, 3, 2 * half, 2 * half);
    W(O_INBOX + o->slot, 0);
    if (o->aux == 0) {                                   /* 47E480: 20 frames there, turning; off; 20 frames where it comes down; and it rolls away */
        en_hold(o, at + 2 + n + 10 * t);
        if (++o->timer >= 20) { o->aux = 1; o->timer = 0; o->vx = v[n - 1][2] * 4 * r; o->vy = -(int)v[n - 1][1] * 16; }
        return;
    }
    en_hold(o, at + n - 1 + 10 * t);
    if (o->aux == 2) { if (++o->timer >= 20) { o->aux = 3; o->vx = 0; } return; }
    if (o->aux == 3) { o->x += o->vx; if (abs(o->vx) < 0x400) o->vx += 0x20 * r; }
    else if (!solid7(o, r * half, 0)) o->x += o->vx;
    if (o->aux == 3 && solid7(o, r * half, 0)) { SFX7(explosion, 0x27); o->fate = 5; return; }
    sl_drop7(o);
    if (px(o->y) > 236) { o->fate = 2; return; }
    if (o->vy > 0 && (solid7(o, -half, half) || solid7(o, half, half))) {
        o->y = (sl_cell7(px(o->y) + half) - half) * 256; o->vy = 0;
        if (o->aux == 1) { o->aux = 2; o->timer = 0; if (n == 3) mm6_music7_sfx_stop(SE7_spin); }
    }
}
static void ai_sl_stego7(Obj *o)
{
    if (o->phase == SG7_HEAD) {
        const int up = o->aux;
        if (en_slot_kind(up) != T_SL_STEGO7 || !R(O_PHASE + up) || R(O_PHASE + up) >= C7_SHOT) { o->fate = 2; o->hidden = 1; return; }
        o->right = R(O_FLAGS + up) >> 6 & 1; o->x = en_get_x(up) + (o->right ? 27 : -27) * 256; o->y = en_get_y(up) + 11 * 256; o->hidden = 1;
        box(o, 1, 2, 16, 14);
        if (!o->timer) { o->timer = 1; o->hp = 24; }
        const int hit = en_take_hits(o);
        if (hit) W(O_FLAGS + up, R(O_FLAGS + up) | 1);   /* (it blinks with it) */
        if (hit == 2) { o->fate = 2; W(O_HP + up, 0); }
        return;
    }
    if (!o->phase) {
        en_face_player(o); o->phase = 1; o->timer = 0; o->aux = 2 | SG7_TURN; o->hp = 24;
        settle7(o, 23);
        const int s = child(o, px(o->x), px(o->y), 0, SG7_HEAD);
        if (s >= 0) W(O_AUX + s, o->slot);
    }
    W(O_INBOX + o->slot, 0);
    box(o, 6, 2, 52, 44);
    int s = o->phase - 1;
    const int t = o->timer, last = t == k_sl_stego7[s][1] - 1, quake = s == 5 ? t - 1 : s == 0 && o->aux & SG7_WALKED ? t + 7 : -1;
    if (quake >= 0 && quake <= 16) W(SHAKE_X, quake < 16 && quake & 2);
    if (!o->hp) { W(SHAKE_X, 0); child_as(o, T_SL_STEGA7, px(o->x), px(o->y), 0, C7_BOOM); SFX7(d6s2, 0x27); o->fate = 1; return; }
    if (s == 5 && t == 1) SFX7(eq, 0x26);
    if (s < 5 && last) o->x += o->right ? 0x300 : -0x300;
    if (s == 37 && t == 1) o->right = !o->right;
    if (s == 55 && t == 1) sl_stego_part7(o, 4);
    en_hold(o, k_sl_stego7[s][0] + (R(0xF3) & 1 ? 36 : 0));
    ++o->timer;
    if (!last) return;
    o->timer = 0;
    if (s == 0 && (o->aux & 0x3F) >= 4) { o->aux = SG7_TURN; sl_stego_attack7(o); return; }
    if (s == 14) sl_stego_part7(o, 2);
    if (s == 19) sl_stego_part7(o, 3);
    if (s == 46) { o->aux = 0; sl_stego_attack7(o); return; }
    if (s == 29 || s == 57) { o->phase = o->aux & SG7_TURN ? 31 : 1; o->aux &= SG7_TURN; return; }
    if (s == 5) { o->phase = 1; o->aux = (o->aux + 1) | SG7_WALKED; return; }
    o->phase = s + 2;
}

/* The long neck (TTekunodon 47F1E8): nothing hurts it, it hurts nobody; he rides on its back. After 60 frames with him it gets up, and runs, 1.8 px
 * a frame: jumps where the ground ends, ducks under what is over its back, turns at a wall. Shots bounce off its side (a child that is not seen).
 * The object is its back: k_sl_back7 px (and 9) under the picture's top. phase: the step + 1; aux: px it should be higher (see below) */
static const uint8_t k_sl_back7[24] = {48, 48, 36, 28, 28, 28, 23, 24, 25, 23, 24, 25, 48, 16, 20, 48, 36, 36, 23, 24, 25, 23, 24, 25};
static const uint8_t k_sl_teku7[36][2] = {               /* cell, frames (0: until something happens) */
    {0, 0}, {1, 10}, {2, 10}, {3, 10}, {4, 10}, {5, 0}, {5, 0}, {5, 0}, {5, 0}, {5, 0}, {6, 6}, {7, 6}, {8, 6}, {9, 6}, {10, 6}, {11, 6}, {5, 0}, {5, 0}, {5, 0}, {5, 0},
    {12, 10}, {13, 30}, {14, 0}, {15, 10}, {16, 10}, {5, 20}, {5, 0}, {5, 0}, {5, 0}, {5, 0}, {18, 6}, {19, 6}, {20, 6}, {21, 6}, {22, 6}, {23, 6}};
enum { TK7_SIDE = 0x90 };
static void ai_sl_teku7(Obj *o)
{
    if (o->phase == TK7_SIDE) {
        const int up = o->aux;
        if (en_slot_kind(up) != T_SL_TEKU7 || !R(O_PHASE + up) || R(O_PHASE + up) >= C7_SHOT) { o->fate = 2; o->hidden = 1; return; }
        o->x = en_get_x(up); o->y = en_get_y(up) + 9 * 256; o->hidden = 1; W(O_INBOX + o->slot, 0);
        o->cls = CLS_DEFLECT; o->hitbox = (uint8_t)en_hitbox(24, 20);
        return;
    }
    if (!o->phase) {
        const int n = child(o, px(o->x), px(o->y), 0, TK7_SIDE);
        if (n >= 0) W(O_AUX + n, o->slot);
        o->phase = 1; o->timer = 0; o->right = 1; settle7(o, 15);
    }
    const int32_t x0 = o->x, y0 = o->y;
    const int ride = en_oneway(o), r = o->right ? 1 : -1, front = 14 * r;
    int s = o->phase - 1, top = o->y - (o->aux + k_sl_back7[k_sl_teku7[s][0]] + 9) * 256;   /* the picture's, in 1/256 px */
    #define TOP7(d) ((top >> 8) + (d) - px(o->y))        /* (so far under it, for solid7) */
    if (s == 0) { if (ride && ++o->timer > 60) { s = 1; o->timer = 0; } }
    else if (s == 5) { if (++o->timer > 60) { s = 10; o->timer = 0; } }
    else {
        if (!o->timer && (s == 12 || s == 15 || s == 32 || s == 35)) SFX7(tec, 0x26);
        if ((s >= 10 && s < 16) || s >= 30) {
            o->x += 461 * r;
            if (open7(o, front, TOP7(80))) { s = 20; o->timer = 0; o->vy = -20 * 64; }
            else if (s < 16) {
                if (solid7(o, front + 24 * r, -19) && open7(o, front + 24 * r, -3)) s += 20;
                else if (solid7(o, front + 4 * r, TOP7(48))) { o->right = !o->right; o->x += 3 * 256 * r; }
            } else if (open7(o, front + 8 * r, -19) && open7(o, front + 24 * r, -19)) s -= 20;
        } else if (s >= 20 && s < 23) {
            if (open7(o, front, TOP7(16)) && open7(o, front, TOP7(48))) o->x += 461 * r;
            top += o->vy; if (o->vy < 20 * 64) o->vy += 64;
            if (o->vy > 0 && solid7(o, 0, TOP7(63))) { SFX7(tec, 0x26); top = (sl_cell7((top >> 8) + 63) - 72) * 256; s = 23; o->timer = 0; }
        }
        if (k_sl_teku7[s][1] && ++o->timer >= k_sl_teku7[s][1]) { o->timer = 0; s = s == 15 || s == 25 ? 10 : s == 35 ? 30 : s + 1; }
    }
    #undef TOP7
    o->phase = s + 1;
    const int c = k_sl_teku7[s][0];
    o->y = top + (k_sl_back7[c] + 9) * 256;
    o->aux = (uint8_t)(o->y < 4 * 256 ? 4 - (o->y >> 8) : 0);   /* (the jump off the high pillar goes over the picture's top, where MM6 takes things away: it stays at y 4) */
    o->y += o->aux * 256;
    o->hitbox = (uint8_t)en_hitbox(26, 16);
    en_hold(o, c + (R(0xF3) & 1 ? 24 : 0));
    en_carry(o, ride, x0, y0);
}

/* x and y for a flight to (dx, dy) at `speed` */
static void sl_aim7(int dx, int dy, int speed, int *vx, int *vy)
{
    int d = 1;
    while (d * d < dx * dx + dy * dy) ++d;
    *vx = dx * speed / d; *vy = dy * speed / d;
}
static int sl_bees7(void) { int n = 0; for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) n += en_slot_kind(i) == T_SL_BEE7; return n; }
static int sl_burnt7(int page, int x16, int y16);         /* the trees: that cell has burnt */
static void sl_bee_out7(const Obj *o, int x, int y, int right)
{
    const int s = child_as(o, T_SL_BEE7, px(o->x) + x, px(o->y) + y, right, 1);
    if (s >= 0) W(O_AUX + s, o->slot);
}
/* The hive (THive 481880): a bee every 60 frames while there are fewer than two; shot, it shakes, and four come out. When its tree has burnt it waits
 * 30 frames, falls and hops once. */
enum { HV7_REST = 1, HV7_SHAKE, HV7_LOOSE, HV7_FALL, HV7_HOP };
static void ai_sl_hive7(Obj *o)
{
    static const uint8_t f[8] = {1, 2, 1, 0, 3, 4, 3, 0};
    const int burnt = sl_burnt7(px(o->x) >> 8, (px(o->x) + 1) >> 4 & 15, (px(o->y) - 4) >> 4);
    o->right = 0;
    if (!o->phase) { if (burnt) { o->fate = 2; return; } o->phase = HV7_REST; }
    if (o->phase < HV7_LOOSE && burnt) { o->phase = HV7_LOOSE; o->timer = 0; o->vy = 0; }
    if (o->phase >= HV7_LOOSE) {
        harmless(o); en_hold(o, 5); o->hidden = R(0xF3) >> 1 & 1;
        if (o->phase == HV7_LOOSE) { if (++o->timer > 30) o->phase = HV7_FALL; return; }
        sl_drop7(o);
        if (o->phase == HV7_FALL && solid7(o, 1, 11)) { o->y = (sl_cell7(px(o->y) + 11) - 11) * 256; o->vy = -12 * 64; o->phase = HV7_HOP; }
        return;
    }
    box(o, 1, 2, 20, 22);
    const int hit = en_take_hits(o);
    if (hit == 2) return;
    if (hit) { SFX7(byon, 0x3B); if (o->phase == HV7_REST) { o->phase = HV7_SHAKE; o->timer = 0; } }
    if (o->phase == HV7_SHAKE) {
        en_hold(o, f[o->timer / 4 % 8]);
        if (++o->timer < 76) return;
        o->phase = HV7_REST; o->timer = 0;
        if (sl_bees7() >= 10) return;
        SFX7(byon, 0x3B);
        sl_bee_out7(o, -7, 9, 0); sl_bee_out7(o, -11, 13, 0); sl_bee_out7(o, 9, 9, 1); sl_bee_out7(o, 13, 13, 1);
        return;
    }
    en_hold(o, 0);
    if (!o->timer && sl_bees7() >= 2) return;
    if (++o->timer <= 60) return;
    o->timer = 0;
    if (sl_bees7() >= 2) return;
    SFX7(byon, 0x3B);
    if (player_x() < px(o->x) + 1) sl_bee_out7(o, -7, 9, 0); else sl_bee_out7(o, 9, 9, 1);
}
/* A bee (TBee 481F0C): with him on its side of the hive 20 frames at him, 2.6 px a frame, then round and round, 20 px, 5.4 degrees a frame; else round at
 * once. aux: its hive; when that is loose, it drops. vx while it circles: where (65536 a turn, clockwise from the right) */
enum { BE7_WAIT = 2, BE7_FLY, BE7_ROUND, BE7_DROP, BE7_DOWN };
static void ai_sl_bee7(Obj *o)
{
    static const uint8_t f[4] = {0, 1, 2, 1};
    if (o->phase == 1) {
        const int d = player_x() - px(o->x), to = o->right ? d > 0 : d < 0;
        o->phase = to ? BE7_WAIT : BE7_ROUND; o->timer = to ? rnd(o) % 10 : 0; o->vx = (int16_t)0xC000;
    }
    if (o->phase < BE7_DROP && en_slot_kind(o->aux) == T_SL_HIVE7 && R(O_PHASE + o->aux) >= HV7_LOOSE) { o->phase = BE7_DROP; o->timer = 0; o->vy = 0; }
    if (o->phase >= BE7_DROP) {
        harmless(o); en_hold(o, 3); o->hidden = R(0xF3) >> 1 & 1;
        if (o->phase == BE7_DROP) { if (++o->timer > 20) o->phase = BE7_DOWN; } else sl_drop7(o);
        return;
    }
    box(o, 1, 2, 14, 14); en_hold(o, f[R(0xF3) / 3 & 3]);
    if (en_take_hits(o) == 2) return;
    if (o->phase == BE7_WAIT) { if (--o->timer < 0) { o->phase = BE7_FLY; o->timer = 0; } return; }
    if (o->phase == BE7_FLY) {
        int x, y, vx, vy; en_player_pos(&x, &y);
        if (++o->timer >= 20) { o->phase = BE7_ROUND; o->vx = 0x4000; return; }
        sl_aim7(x - px(o->x), y - 3 - px(o->y), 666, &vx, &vy);
        o->x += vx; o->y += vy;
        return;
    }
    const int a = (uint16_t)o->vx;
    o->x -= sin256(a) * 483 / 256; o->y += sin256((a + 0x4000) & 0xFFFF) * 483 / 256;
    o->vx = (int16_t)(a + 983); o->right = (int16_t)o->vx < 0;
}

/* The egg (TTamagodon 48263C): wobbles twice when he is within 85 px; within 64, or shot, twice again, loses three bits of its shell and hatches: hops
 * out, runs 2 px a frame, turns at walls, falls over edges and jumps at him when he is less than 33 px ahead. phase: the step + 1; aux: the wobbles,
 * bit 7 the second time */
enum { EG7_PIECE = 0x90, EG7_LAST = 0x80 };
static void sl_shell7(const Obj *o, int cell, int x, int y, int vx, int vy)
{
    const int s = child(o, px(o->x) + x, px(o->y) + y, 1, EG7_PIECE);
    if (s >= 0) { W(O_AUX + s, cell); en_set_speed(s, vx * 64, vy * 64); }
}
static void ai_sl_egg7(Obj *o)
{
    static const uint8_t f[31][2] = {{0, 0}, {0, 8}, {1, 8}, {0, 8}, {2, 8}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {3, 8}, {4, 8}, {5, 8}, {6, 8}, {5, 8},
        {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {13, 5}, {12, 0}, {14, 30}, {15, 8}, {18, 8}, {19, 8}, {20, 8}, {21, 8}, {12, 0}, {12, 0}};
    if (o->phase == EG7_PIECE) { harmless(o); en_hold(o, o->aux); o->x += o->vx; sl_drop7(o); return; }
    if (!o->phase) { o->phase = 1; o->timer = 0; o->aux = 0; o->right = 1; o->hp = 2; settle7(o, 8); }
    box(o, 1, 2, 16, 16);
    int s = o->phase - 1;
    const int d = player_x() - px(o->x) - 1, r = o->right ? 1 : -1;
    if (s < 21) {                                        /* (still shut: a hit only wakes it) */
        const uint8_t v = R(O_INBOX + o->slot);
        W(O_INBOX + o->slot, 0);
        const int hit = v && v != 0x20 && v != 0x30 && v != 0x40;
        if (hit) { o->flash = 1; SFX7(athit, 0x35); }
        if (s < 11 && !(o->aux & EG7_LAST) && (hit || (pl_alive() && abs(d) <= 64))) { s = 1; o->timer = 0; o->aux = EG7_LAST; }
        else if (s == 0) { if (!o->aux && abs(d) <= 85) s = 1; }
        else if (s < 5 && (o->aux & 3) == 2) { o->timer = 0; s = o->aux & EG7_LAST ? 11 : 0; }
        if (o->timer == 1 && s >= 11 && s <= 13) sl_shell7(o, 7, s == 11 ? 2 : s == 12 ? 5 : -1, s == 13 ? 0 : 2, s == 12 ? 3 : -3, 0);
        if (s == 15 && o->timer == 7) {
            SFX7(bubble, 0x3B); s = 21; o->timer = 0; o->vy = -6 * 64; o->right = d >= -1;
            sl_shell7(o, 11, 0, 0, -3, -10); sl_shell7(o, 10, 0, 0, 0, -10); sl_shell7(o, 8, 0, 0, 3, -10); sl_shell7(o, 9, 0, 0, 3, -10);
        }
    } else {
        if (en_take_hits(o) == 2) return;
        if (s < 23) {
            sl_drop7(o);
            if (o->vy > 0 && solid7(o, 1, 8)) { o->y = (sl_cell7(px(o->y) + 8) - 8) * 256; o->vy = 0; s = 23; o->timer = 0; }
        } else if (s == 30) {
            o->x += 0x200 * r;
            if (solid7(o, r > 0 ? 11 : -9, -8) || solid7(o, r > 0 ? 11 : -9, 7)) o->x -= 0x200 * r;
            sl_drop7(o);
            if (o->vy > 0 && (solid7(o, -7, 8) || solid7(o, 9, 8))) { o->y = (sl_cell7(px(o->y) + 8) - 8) * 256; o->vy = 0; s = 25; o->timer = 0; }
        } else if (open7(o, -7, 8) && open7(o, 9, 8)) {
            sl_drop7(o);
            if (solid7(o, 1, 8)) { o->y = (sl_cell7(px(o->y) + 8) - 8) * 256; o->vy = 0; }
        } else {
            o->x += 0x200 * r; o->vy = 0;
            const int e = (player_x() - px(o->x) - 1) * r;
            if (e > 0 && e <= 32 && pl_alive()) { o->vy = -14 * 64; s = 30; o->timer = 0; }
            else if (solid7(o, r > 0 ? 9 : -7, -7)) o->right = !o->right;
        }
    }
    en_hold(o, f[s][0]);
    if (f[s][1] && ++o->timer >= f[s][1]) {
        o->timer = 0;
        if (s == 4) { s = 1; ++o->aux; } else s = s == 28 ? 25 : s + 1;
    }
    o->phase = s + 1;
}

/* the spinning spike, here brown, and it starts to the side its place says */
static void ai_sl_gaby7(Obj *o)
{
    const int i = o->phase ? -1 : placed(o), right = i >= 0 && param(o, i) == P7_RIGHT;
    ai_gaby7(o);
    if (right) o->right = 1;
}

#include "mm6_b7_slash.h"
#include "mm6_b7_slash_king.h"
#include "mm6_b7_slash_jail.h"
#include "mm6_b7_slash_tree.h"
static void slash_sprites7(int k, int s) { (void)k; (void)s; slash_draw7(); }
/* 0 taki, the waterfalls: only in the first room (the boss room's girders have the same colours); 1 king_appear, the sky: in 20 frames black, while
 * the T. rex is there */
static int slash_glow7(int s, int n, int page, unsigned t)
{
    const int sky = ram7()[K7_SKY];
    (void)s; (void)t;
    if (!n) return page < 7 ? -2 : -1;
    return page < 19 || page > 22 || !sky ? -1 : sky < 10 ? 0 : sky < 20 ? 1 : 2;
}
/* a shot of fire: the trees, and Slash Man's slime on the floor */
static void slash_fire7(int s, int x, int y)
{
    if (!duel7()) tr_light7(s, x, y);
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i)
        if (en_slot_kind(i) == T_SL_BLADE7 && R(O_PHASE + i) == SX7_PUDDLE && abs(px(en_get_x(i)) - x) < 20 && abs(px(en_get_y(i)) - y) < 14) W(O_PHASE + i, SX7_BURN);
}
static void slash_flames7(int s)                         /* (MM6's Flame Blast; the other games' fire: mm6_cells_melt) */
{
    for (int i = 1; i < 8; ++i) if (R(O_TYPE + i) == 0x84 && !R(O_YPAGE + i)) slash_fire7(s, R(O_XPAGE + i) << 8 | R(O_X + i), R(O_Y + i));
}
static void slash_tick7(int k, int s)
{
    king_tick7(k); king_colours7(s);
    slash_flames7(s);
    tr_tick7(k, s);
}
static void slash_duel7(int k, int s) { (void)k; slash_flames7(s); }
static void slash_sent7(int k, int s) { if (R(0x57) >= 23 && R(0x57) <= 28) tr_draw7(k, s); else king_draw7(k, s); }
static int slash_cell7(int s, int page, int x16, int y16, uint8_t t[4], uint8_t *pal) { return page == 28 ? jl_cell7(page, x16, y16, t, pal) : page > 22 ? tr_cell7(s, page, x16, y16, t, pal) : king_over7(s, page * 16 + x16, y16, t, pal); }
static void slash_each7(int k, int s) { (void)k; (void)s; king_each7(); }
#endif
#ifdef E7_STAGES
    [3] = {slash_tick7, slash_each7, .sent = slash_sent7, .cell = slash_cell7, .fire = slash_fire7, .cam = slash_cam7, .side = slash_side7, .glow = slash_glow7, .draw = slash_sprites7, .intro = slash_in7, .duel = slash_duel7},
#endif
