/* [MM10] Sheep Man's stage: its enemies and gimmicks (read five times by mm6_enemies9x.c: mm6_e10_all.h). */
#ifdef E10_ENUM
       T_BOONE10,
#endif
#ifdef E10_ROWS
    /* Sheep Man's stage (mm6_e10_sheep.h) */
    {M10(0x01050800u), T_BOONE10, 16, 16, 0x20, "MM10 appearing block", 0x7F, 0, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},   /* (01050800-3: type_of) */
#endif
#ifdef E10_CASES
    case T_BOONE10: return ai_boone10;
#endif
#ifdef E10_TICK
    case 4: tick_sheep(k); break;
#endif
#ifdef E10_CODE
/* The blocks that vanish (CYBER_SPEACE_SET 01050D00-3D; class $802F9880, init $800D932C). 33 sets, each a group of coloured blocks of
 * the map (and the hazards among them) with one to five trigger boxes on their tops ($803005D8; the cells: k_cyber in
 * mm6_crossover9.c). Mega Man standing on one ($800D9264: on the ground, his feet within 4 px of the box) starts it, for good, with
 * sound $B9. 90 frames ($8067ACA8, the same on every difficulty), n left: the whole set blinks white every d frames (n % d == 0), d =
 * n / 10 - 1 but at least 3, and all the last 5 ($800D974C); then it is gone, all at once, and the wall behind shows. It stays gone,
 * whatever scrolls, until he dies ($800D9668). MM10 has an object a set; here their cells are switch cells of the terrain and this
 * runs them from the stage's tick.
 * Stage RAM: CY_N sets that are on their way: the set + 1, the frames left. */
enum { CY_FRAMES = 90, CY_N = 6 };
static int cyber_lit(int n) { const int d = n / 10 - 1 > 3 ? n / 10 - 1 : 3; return n < 5 || n % d == 0; }
/* the set's cells in the two pages that can be in view: op 0 as they are, 1 white, 2 gone, 3 are any still there? */
static int cyber_cells(int k, int set, int op)
{
    const int s = mm6x_x9_stage(k), page = R(0x57);
    int any = 0;
    for (int p = page; p < page + 2 && p < mm6_crossover_pages(k); ++p)
        for (int i = 16; i < 240; ++i) {
            const int x = p * 256 + (i & 15) * 16, y = i & 0xF0;
            int on = 0;
            const int c = mm6_crossover_cell_at(k, x, y, M10_SW_CYBER + set, &on);
            if (c < 0 || on) continue;
            uint8_t t[4], pal;
            const int a = mm6x9_cell(s, p, i & 15, i >> 4, t, &pal);
            any = 1;
            if (op == 2) mm6_crossover_switch(k, c);
            else if (op < 2 && a & 1) en_put_cell(x, y, op ? mm6x10_cyber_flash(a == M9_SPIKE) : t, pal);   /* (not the shadow under it) */
        }
    return any;
}
static void cyber_tick(int k)
{
    uint8_t *m = sram();
    const int s = mm6x_x9_stage(k);
    if (!pl_alive()) {                                   /* all of them back: their $0340 bits, not drawn before the restart */
        for (int i = 0; i < 2 * CY_N; ++i) m[i] = 0;
        for (int p = 0; p < mm6_crossover_pages(k); ++p)
            for (int i = 16; i < 240; ++i) {
                if (mm6x9_switch(s, p, i & 15, i >> 4) < M10_SW_CYBER) continue;
                const int id = mm6_crossover_switch_id(k, p, i & 15, i >> 4);
                if (id >= 0) W(0x340 + (id >> 3), R(0x340 + (id >> 3)) & ~(1 << (id & 7)));
            }
        return;
    }
    for (int i = 0; i < CY_N; ++i) {
        uint8_t *e = &m[2 * i];
        if (!e[0]) continue;
        const int set = e[0] - 1, was = e[1] < CY_FRAMES && cyber_lit(e[1]);
        if (!e[1]) { cyber_cells(k, set, 0); cyber_cells(k, set, 2); mm6_crossover_switch_group(k, M10_SW_CYBER + set); e[0] = 0; continue; }
        const int lit = cyber_lit(--e[1]);
        if (lit != was) cyber_cells(k, set, lit);
    }
    if (R(O_TYPE) == 3 || R(0x94) > 2 || R(O_YPAGE) || R(0x58)) return;   /* (the beam;) not on the ground; a room change */
    int x, y; en_player_pos(&x, &y);
    for (int i = 0; mm6x10_cyber(i); ++i) {
        const Mm10Cyber *c = mm6x10_cyber(i);
        const int p = mm6x9_page_of(s, c->x0 >> 4, c->y / 14), x0 = p * 256 + (c->x0 & 15) * 16, x1 = x0 + (c->x1 - c->x0) * 16;
        if (p < 0 || abs(y + HEAD - (c->y % 14 + 1) * 16) > 4 || x + 8 <= x0 + 4 || x - 8 >= x1 - 4) continue;
        int f = -1, busy = 0;
        for (int q = 0; q < CY_N; ++q) { if (m[2 * q] == c->set + 1) busy = 1; else if (!m[2 * q]) f = q; }
        if (busy || f < 0 || mm6x_group_on(k, M10_SW_CYBER + c->set)) continue;
        m[2 * f] = (uint8_t)(c->set + 1); m[2 * f + 1] = CY_FRAMES;
        SND10(SE10_CYBER);
        if (en_trace()) fprintf(stderr, "[sheep] set %02X stepped on\n", c->set);
    }
}
static void tick_sheep(int k)
{
    if (s_st[mm6x_x9_stage(k)].ok) cyber_tick(k);
}

static void ai_boone10(Obj *o) { o->fate = 2; }
#endif
