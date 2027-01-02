/* [MM7] Wily 2 (wily2), from Rockman 7 FC: its machines, its rooms' rules and its bosses (mm6_b7_super.h: Forte joined with Gospel, page 10; mm6_b7_kame.h: the
 * turtle, page 23). Sections as mm6_e7.h's, read with them (mm6_e7_all.h). What the demake's program does and where: tools/crossover/mm7/STAGE_wily2.md. */
#ifdef E7_ENUM
       T_W2_FIRE7, T_W2_COIL7, T_W2_SUPER7, T_W2_SGOS7, T_W2_SSHOT7, T_W2_KAME7, T_W2_KPART7, T_W2_KMINI7,
#endif
#ifdef E7_MATES
    {MM6X_X9_MM7 + 9, T_W2_SGOS7}, {MM6X_X9_MM7 + 9, T_W2_SSHOT7}, {MM6X_X9_MM7 + 9, T_W2_KPART7}, {MM6X_X9_MM7 + 9, T_W2_KMINI7},
#endif
#ifdef E7_ROWS
    {M7(0x22000u), T_W2_FIRE7, 20, 20, 0, "MM7 fire blocks' fires (Wily 2)", 0x7F, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x22100u), T_W2_COIL7, 32, 16, 0, "MM7 coil in a wall (Wily 2)", 0x7F, 0, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x22200u), T_W2_SUPER7, 16, 26, 0, "MM7 Super Forte", 0x7F, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x22300u), T_W2_SGOS7, 48, 32, 0, "MM7 Gospel (Wily 2)", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x22400u), T_W2_SSHOT7, 14, 11, 0, "MM7 Super Forte's shots", 0x7F, 6, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x22500u), T_W2_KAME7, 16, 28, 0, "MM7 turtle", 0x7F, 4, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x22600u), T_W2_KPART7, 14, 23, 0, "MM7 turtle's jets and fires", 0x7F, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x22700u), T_W2_KMINI7, 24, 16, 0, "MM7 small turtle", 3, 3, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
#endif
#ifdef E7_CASES
    case T_W2_FIRE7: return ai_w2_fire7;
    case T_W2_COIL7: return ai_w2_coil7;
    case T_W2_SUPER7: return ai_w2_super7;
    case T_W2_SGOS7: return ai_w2_sgos7;
    case T_W2_SSHOT7: return ai_w2_sshot7;
    case T_W2_KAME7: return ai_w2_kame7;
    case T_W2_KPART7: return ai_w2_kpart7;
    case T_W2_KMINI7: return ai_w2_kmini7;
#endif
#ifdef E7_PICS
    /* (the fires themselves are background; frozen they are sprites: upright 8 to 64 px, then lying) */
    {T_W2_FIRE7, "firebar_i", 32, 8, 0, 1, 16, 4, 0, 8}, {T_W2_FIRE7, "firebar_i", 32, 16, 0, 1, 16, 8, 0, 8}, {T_W2_FIRE7, "firebar_i", 32, 32, 0, 1, 16, 16, 0, 8}, {T_W2_FIRE7, "firebar_i", 32, 64, 0, 1, 16, 32, 0, 8},
    {T_W2_FIRE7, "firebar_a", 8, 32, 31, 1, 4, 16, 1, 8}, {T_W2_FIRE7, "firebar_a", 16, 32, 15, 1, 8, 16, 1, 8}, {T_W2_FIRE7, "firebar_a", 32, 32, 7, 1, 16, 16, 1, 8}, {T_W2_FIRE7, "firebar_a", 64, 32, 3, 1, 32, 16, 1, 8},
    {T_W2_COIL7, "coil2_a", 32, 16, 0, 10, 16, 8, 0, 8},
    {T_W2_SUPER7, "superforte", 48, 48, 0, 8, 24, 35, 1, 12}, {T_W2_SUPER7, "superforte", 48, 48, 9, 3, 24, 35, 1, 12}, {T_W2_SUPER7, "superforte", 48, 48, 15, 12, 24, 35, 1, 12},
    {T_W2_SUPER7, "superforte", 48, 48, 28, 1, 24, 35, 1, 12}, {T_W2_SUPER7, "superforte", 48, 48, 57, 8, 24, 35, 1, 12}, {T_W2_SUPER7, "damage", 32, 32, 0, 1, 16, 19, 0, 4},
    /* [RIVAL] the same thirty-three of Mega Man, who puts on the Super Adapter (SF_RIVAL7 on) */
    {T_W2_SUPER7, "rockman", 32, 32, 0, 3, 16, 19, 1, BLUE7 | 10}, {T_W2_SUPER7, "rockman", 32, 32, 13, 1, 16, 19, 1, BLUE7 | 10}, {T_W2_SUPER7, "rockman", 32, 32, 19, 1, 16, 19, 1, BLUE7 | 10}, {T_W2_SUPER7, "rockman", 32, 32, 19, 1, 16, 19, 1, BLUE7 | 10},
    {T_W2_SUPER7, "rockman", 32, 32, 472, 2, 16, 19, 1, RED7 | 6}, {T_W2_SUPER7, "rockman", 32, 32, 475, 2, 16, 19, 1, RED7 | 6}, {T_W2_SUPER7, "rockman", 32, 32, 581, 1, 16, 19, 1, RED7 | 6}, {T_W2_SUPER7, "rockman", 32, 32, 580, 3, 16, 19, 1, RED7 | 6},
    {T_W2_SUPER7, "rockman", 32, 32, 481, 1, 16, 19, 1, RED7 | 6}, {T_W2_SUPER7, "rockman", 32, 32, 487, 1, 16, 19, 1, RED7 | 6}, {T_W2_SUPER7, "rockman", 32, 32, 486, 1, 16, 19, 1, RED7 | 6}, {T_W2_SUPER7, "rockman", 32, 32, 553, 1, 16, 19, 1, RED7 | 6},
    {T_W2_SUPER7, "rockman", 32, 32, 559, 1, 16, 19, 1, RED7 | 6}, {T_W2_SUPER7, "rockman", 32, 32, 558, 1, 16, 19, 1, RED7 | 6}, {T_W2_SUPER7, "rockman", 32, 32, 493, 1, 16, 19, 1, RED7 | 6}, {T_W2_SUPER7, "rockman", 32, 32, 499, 1, 16, 19, 1, RED7 | 6},
    {T_W2_SUPER7, "rockman", 32, 32, 498, 1, 16, 19, 1, RED7 | 6}, {T_W2_SUPER7, "rockman", 32, 32, 571, 1, 16, 19, 1, RED7 | 6}, {T_W2_SUPER7, "rock_warp", 32, 32, 3, 3, 16, 19, 1, RED7 | 6}, {T_W2_SUPER7, "rival_worn", 32, 32, 5, 5, 16, 19, 1, RED7 | 6},
    {T_W2_SUPER7, "damage", 32, 32, 0, 1, 16, 19, 0, RED7 | 2},
    {T_W2_SGOS7, "gospel", 48, 32, 0, 5, 24, 16, 1, 4}, {T_W2_SGOS7, "gospel", 48, 32, 6, 6, 24, 16, 1, 4},
    /* ... Rush (SG_RIVAL7), then his shots and his arm (SS_RIVAL7) */
    {T_W2_SGOS7, "rush", 32, 32, 3, 1, 16, 16, 1, RED7 | 6}, {T_W2_SGOS7, "rush", 32, 32, 3, 1, 16, 16, 1, RED7 | 6}, {T_W2_SGOS7, "rush", 32, 32, 3, 1, 16, 16, 1, RED7 | 6}, {T_W2_SGOS7, "rush", 32, 32, 3, 1, 16, 16, 1, RED7 | 6},
    {T_W2_SGOS7, "rush", 32, 32, 6, 1, 16, 16, 1, RED7 | 6}, {T_W2_SGOS7, "rush", 32, 32, 9, 1, 16, 16, 1, RED7 | 6}, {T_W2_SGOS7, "rush", 32, 32, 10, 1, 16, 16, 1, RED7 | 6}, {T_W2_SGOS7, "rush", 32, 32, 11, 1, 16, 16, 1, RED7 | 6},
    {T_W2_SGOS7, "rush", 32, 32, 0, 3, 16, 16, 1, RED7 | 6},
    {T_W2_SSHOT7, "forte_buster", 32, 32, 0, 6, 16, 16, 1, 4}, {T_W2_SSHOT7, "forte_buster", 32, 32, 10, 1, 16, 16, 1, 4}, {T_W2_SSHOT7, "superforte", 48, 48, 33, 3, 31, 33, 1, 12}, {T_W2_SSHOT7, "thiun", 32, 32, 0, 3, 16, 16, 0, 4},
    {T_W2_SSHOT7, "buster_b", 32, 32, 0, 6, 16, 16, 1, RED7 | 6}, {T_W2_SSHOT7, "buster_b", 32, 32, 10, 1, 16, 16, 1, RED7 | 6}, {T_W2_SSHOT7, "superarm", 32, 32, 0, 3, 18, 19, 1, RED7 | 6}, {T_W2_SSHOT7, "thiun", 32, 32, 0, 3, 16, 16, 0, RED7 | 2},
    /* (of the turtle what is not green, from its head's middle; its jets from its body's; the small ones, then what E7_MADE cuts off them) */
    {T_W2_KAME7, "kame", 128, 80, 0, 11, 104, 56, 1, 8}, {T_W2_KAME7, "kame", 128, 80, 14, 1, 104, 56, 1, 8},
    {T_W2_KPART7, "kame_fire", 32, 32, 0, 4, 16, 18, 0, 8}, {T_W2_KPART7, "kame_jet1", 64, 64, 0, 3, 23, -23, 0, 2}, {T_W2_KPART7, "kame_jet2", 64, 32, 0, 3, 85, -7, 1, 2}, {T_W2_KPART7, "thiun", 32, 32, 0, 3, 16, 16, 0, 4}, {T_W2_KPART7, "rockman_fire", 32, 32, 0, 3, 16, 19, 1, 10},
    {T_W2_KMINI7, "kame_mini", 32, 32, 0, 4, 16, 24, 1, 4}, {T_W2_KMINI7, "kame_mini", 32, 32, 5, 5, 16, 24, 1, 4},
    {T_W2_KMINI7, "kame_mini", 32, 32, 0, 3, 16, 24, 1, 4}, {T_W2_KMINI7, "kame_mini", 32, 32, 0, 3, 16, 24, 1, 4}, {T_W2_KMINI7, "kame_mini", 32, 32, 0, 3, 16, 24, 1, 4},
    {T_W2_KMINI7, "kame_mini", 32, 32, 0, 3, 16, 24, 1, 4}, {T_W2_KMINI7, "kame_mini", 32, 32, 0, 3, 16, 24, 1, 4}, {T_W2_KMINI7, "kame_mini", 32, 32, 0, 3, 16, 24, 1, 4},
    {T_W2_KMINI7, "kame_mini", 32, 32, 5, 5, 16, 24, 1, 4}, {T_W2_KMINI7, "kame_mini", 32, 32, 5, 5, 16, 24, 1, 4}, {T_W2_KMINI7, "kame_mini", 32, 32, 5, 5, 16, 24, 1, 4},
#endif
#ifdef E7_COLS
    {T_W2_FIRE7, {{0x0F, 0x30, 0x16}, {0x0F, 0x30, 0x21}}}, {T_W2_COIL7, {{0}, {0x0F, 0x30, 0x1B}}},
    {T_W2_SUPER7, {{0x0F, 0x13, 0x30}, {0x0F, 0x27, 0x37}}}, {T_W2_SGOS7, {{0x0F, 0x13, 0x30}, {0}}}, {T_W2_SSHOT7, {{0x0F, 0x13, 0x30}, {0x0F, 0x27, 0x37}}},
    {T_W2_KAME7, {{0}, {0x16, 0x27, 0x20}}}, {T_W2_KPART7, {{0x0F, 0x30, 0x2B}, {0x16, 0x27, 0x20}}}, {T_W2_KMINI7, {{0x0F, 0x30, 0x2B}, {0}}},
#endif
#ifdef E7_HOW
    {T_W2_SUPER7, BIG7}, {T_W2_SGOS7, BIG7}, {T_W2_SSHOT7, BIG7}, {T_W2_KAME7, BIG7 | ONLY7}, {T_W2_KPART7, BIG7}, {T_W2_KMINI7, BIG7},
#endif
#ifdef E7_AS
    {T_W2_SUPER7, 0x12, 0x11},
    {T_W2_KAME7, 0x30, 0x20},                            /* (its white too: ONLY7 leaves $30 out) */
    {T_W2_KMINI7, 0x0C, 0x0F},                           /* (a dot) */
#endif
#ifdef E7_MADE
    if (type == T_W2_KMINI7) for (int i = 0; i < 33; ++i) {   /* what of a small turtle is out of the shell (24, 16, 8 px, going left, then going right) or not yet in the ground */
        Mm2Frame *f = &s_frame[first + 9 + i];
        const int side = i / 9, keep = i < 18 ? 24 - 8 * (i / 3 % 3) : 24 - 8 * ((i - 18) / 5);
        int n = 0;
        for (int q = 0; q < f->n; ++q) {
            const unsigned at = f->spr - MM6_EN9X_SBASE;
            const Mm2Spr p = s_spr[at + (unsigned)q];
            if (side > 1 ? p.y + 33 > keep : side ? p.x < 16 - keep : p.x + 24 > keep) continue;
            s_spr[at + (unsigned)n] = p; s_sg[at + (unsigned)n] = s_sg[at + (unsigned)q]; ++n;
        }
        f->n = (uint8_t)n;
    }
#endif
#ifdef E7_MORE                                           /* (one a page, for its pictures' tiles; the fires' does their work) */
    {9, 15, M7(0x22000u), 128, 128}, {9, 16, M7(0x22000u), 128, 128}, {9, 17, M7(0x22000u), 128, 128}, {9, 20, M7(0x22000u), 128, 128}, {9, 13, M7(0x22100u), 128, 128}, {9, 10, M7(0x22200u), 200, 128}, {9, 23, M7(0x22500u), 200, 128},
#endif
#ifdef E7_CYCLES
    {9, "wily2_1"}, {9, "wily2_2"},
#endif
#if defined E7_TERRAIN || defined E7_CODE_OWN            /* (one for the map, one for the objects) */
/* The fire blocks (TFireBlock $47A31C): page and cell there, which way the fire goes, its two waits by turns, how far it is at the start */
enum { W2F_UP, W2F_DOWN, W2F_RIGHT, W2F_LEFT, W2_BLOCKS7 = 20, W2_FIRST17 = 8, W2_FIRST20 = 16 };
static const struct { uint8_t page, x, y, dir, w[2]; int8_t at; } k_w2_block7[W2_BLOCKS7] = {
    {16, 5, 10, W2F_RIGHT, {60, 60}, 0}, {16, 9, 8, W2F_LEFT, {60, 80}, -30}, {16, 5, 6, W2F_RIGHT, {60, 80}, -70}, {16, 13, 7, W2F_UP, {60, 60}, -90},
    {16, 9, 4, W2F_LEFT, {60, 80}, -40}, {16, 1, 4, W2F_UP, {60, 80}, 0}, {16, 6, 1, W2F_RIGHT, {60, 60}, 40}, {16, 11, 0, W2F_DOWN, {60, 60}, 80},
    {17, 13, 11, W2F_LEFT, {60, 60}, 0}, {17, 13, 6, W2F_UP, {60, 60}, 5}, {17, 1, 7, W2F_UP, {60, 60}, 10}, {17, 9, 9, W2F_RIGHT, {60, 60}, 30},
    {17, 4, 10, W2F_UP, {60, 60}, -30}, {17, 9, 4, W2F_UP, {60, 60}, 60}, {17, 7, 4, W2F_DOWN, {60, 60}, 40}, {17, 5, 4, W2F_UP, {60, 60}, 20},
    {20, 4, 8, W2F_UP, {60, 60}, 0}, {20, 10, 7, W2F_UP, {60, 60}, -20}, {20, 8, 5, W2F_UP, {60, 60}, -40}, {20, 3, 3, W2F_RIGHT, {60, 60}, -60}};
/* The coils in the walls of page 13 (coil2, $4AB224): 13 to the right in column 1, 10 to the left in column 14 */
static int w2_coil_at7(int page, int x, int y) { return page != 13 || y < 0 ? 0 : x == 1 && y < 13 ? 1 : x == 14 && y < 10 ? 2 : 0; }   /* (y: rows of the room) */
enum { W2W_BLOCK = 1, W2W_LIGHTS = 32 };                 /* whose step a cell shows (w2_step7): 1 + a block; the lamps of Forte's room, which go out with him */
#endif
#ifdef E7_TERRAIN
static int w2_cell7(int x, int y, int chip, int f, uint8_t px[16][16], uint8_t *who)
{
    static const char *const sheet[4] = {"fireblock_g1", "fireblock_g2", "fireblock_g3", "fireblock_g4"};
    const Rm7Map *m = mm6_rm7_map(9);
    const int gx = x >> 4, gy = y / ROOM_ROWS, cx = x & 15, cy = y % ROOM_ROWS;
    const int page = gx == 8 && gy == 4 ? 16 : gx == 8 && gy == 3 ? 17 : gx == 9 && gy == 1 ? 20 : gx == 7 && gy == 6 ? 13 : gx == 5 && gy == 7 ? 10
                     : (gx == 8 && gy == 2) || (gx == 9 && !gy) ? (cy == ROOM_ROWS - 1 ? 0 : -1) : -1;   /* (0: the floor over a room with fires, which is seen there) */
    int w = 0, h = 0;
    if (!m || page < 0) return 0;
    if (page == 10) {
        const int n = mm6_rm7_steps(m, x, y, RM7_BOTH);
        if (n < 2) return 0;
        mm6_rm7_cell(m, x, y, f, RM7_BOTH, px);
        *who = W2W_LIGHTS;
        return n;
    }
    if (page == 13) {                                    /* the coils at rest; bare: the wall without them */
        const int side = w2_coil_at7(page, cx, cy);
        const uint8_t *p = mm6_rm7_sheet("coil2_a", &w, &h);
        if (!side) return 0;
        for (int i = 0; p && w >= 64 && chip < OWN7C && i < 256; ++i) { const uint8_t v = p[(i >> 4) * w + (side == 1 ? 0 : 48) + (i & 15)]; if (v != 255) px[i >> 4][i & 15] = v; }
        return 1;
    }
    /* The rooms with the fires need a colour row for them: the bright green of their floors is the pipes' green here */
    for (int i = 0; i < 256; ++i) {
        uint8_t *v = &px[i >> 4][i & 15];
        const int c = (*v & 15) >= 13 ? 0x0F : *v & 0x3F;
        if (*v != 255) *v = c == 0x0A ? 0x0B : c == 0x19 || c == 0x06 ? 0x1B : (uint8_t)c;
    }
    for (int i = 0; i < W2_BLOCKS7; ++i) {
        const int dx = cx - k_w2_block7[i].x, dy = cy - k_w2_block7[i].y;
        if (k_w2_block7[i].page != page || dx < 0 || dx > 1 || dy < 0 || dy > 1) continue;
        const uint8_t *p = mm6_rm7_sheet(sheet[k_w2_block7[i].dir], &w, &h);
        for (int j = 0; p && w >= 192 && h >= 32 && j < 256; ++j) {
            const uint8_t v = p[(dy * 16 + (j >> 4)) * w + (f + 1) * 32 + dx * 16 + (j & 15)];
            px[j >> 4][j & 15] = v == 255 ? 0x0F : v;
        }
        *who = (uint8_t)(W2W_BLOCK + i);
        return 5;
    }
    return 1;
}
/* The ladder of page 17 hangs two cells lower than there. The demake's leap goes on under a ceiling: from the block at its right (cells 5-10) he slides along under it for the 19
 * frames to the ladder. MM6's ends where he bumps his head: he passed 22 px under it. Now that block and the one at the left wall both lead to it. */
static int w2_dress7(Rm7Map *m)
{
    const int at = (3 * ROOM_ROWS + 1) * m->w + 8 * 16 + 2;
    if (m->w < 9 * 16 || m->h < 4 * ROOM_ROWS || m->hit[at] != RM7_LADDER) return 0;
    for (int i = 1; i <= 2; ++i) { m->hit[at + i * m->w] = RM7_LADDER; m->chip[0][at + i * m->w] = m->chip[0][at]; m->chip[1][at + i * m->w] = m->chip[1][at]; }
    return 1;
}
static int w2_change7(int p, int x, int y, int *chip, uint16_t *attr)
{
    if (!w2_coil_at7(p, x, y - 1)) return 0;
    *chip = OWN7C; *attr = M9_WALL;
    return -1;
}
#endif
#ifdef E7_CELLS
    [9] = w2_cell7,
#endif
#ifdef E7_CHANGES
    [9] = w2_change7,
#endif
#ifdef E7_CODE_OWN
enum { W27 = MM6X_X9_MM7 + 9 };
/* ---- the stage's memory: ram7() 0-47 ---- */
enum { W2_DONE, W2_ROOM,                                 /* Forte is beaten; the page he is on + 1 */
       W2_FREE, W2_COLD = W2_FREE, W2_ICE = W2_COLD + 8, W2_COIL = W2_ICE + 8, W2_FREE_END = W2_COIL + 8,   /* each room's own: how often a fire was frozen, how long yet; the coils that move (cell + 1, frames) */
       W2_SCENE = W2_FREE_END, W2_NEXT, W2_TEXT, W2_CHARS, W2_TT, W2_SHAKE, W2_LIFT, W2_FADE,                /* the players are held (W2S_*), what they pressed, the words; a quake; the lift stands; a new room gets light */
       W2_COMMON_END };
enum { W2_STANDX = 40, W2_FORTEP = 10, W2_KAMEP = 23 };
_Static_assert(W2_COMMON_END <= OWN7, "Wily 2: memory");
#define W2(n) (ram7()[n])
/* One player: pages 15-17 are one tall room (mm6_tall.h), whose fires burn all at once: numbers 0-15 of the list, with the room of the memory's coils and of what the bosses keep
 * for the last 16 bytes. They are drawn into the picture itself then (w2_over7). */
static int w2_tall7(void) { return mm6_tall_on() && mm6_tall_same(MM6X_X9_MM7 + 9, R(0x57), 17); }
static uint8_t *w2_cold7(int j) { return ram7() + (j < 8 ? W2_COLD + j : W2_COIL + j - 8); }
static uint8_t *w2_ice7(int j) { return ram7() + (j < 8 ? W2_ICE + j : W2_COMMON_END + j - 8); }
static int w2_room7(int page) { return (w2_tall7() ? 17 : page) + 1; }   /* W2_ROOM on that page */
static int w2_first7(int page) { return w2_tall7() ? 0 : page == 17 ? W2_FIRST17 : page == 20 ? W2_FIRST20 : 0; }
static int w2_count7(int page) { return w2_tall7() ? 16 : page == 16 || page == 17 ? 8 : page == 20 ? 4 : 0; }

/* ---- pictures in the background -------------------------------------------------
 * The fires, the words and the turtle are too much for sprites. w2_want7 says what the page shall show, w2_paint7 draws that into s_w2can7 (the page, a value 0-3 a
 * px, W2_NOTHING none) and makes its tiles, in the slots no tile of the page has, the most alike as one where there are too few; w2_sent7 writes what differs from what is
 * there. All of it comes from ram7 and the objects anew each frame, so a rewind or a loaded state needs no more (as mm6_b7_slash_king.h). The pages stand still. */
enum { W2_NOTHING = -1, W2_KEYS7 = 12 };
typedef struct { int k[W2_KEYS7]; } W2Key7;              /* k[0]: what, 0 nothing; k[1]: the page */
enum { W2K_NONE, W2K_FIRE, W2K_WORDS, W2K_KAME };
static struct { W2Key7 key; uint64_t used[4], lent[4]; int n; uint8_t on[15][16], cell[15][16][4], tile[256][16], slot[256]; } s_w2pic7;   /* (made out of the key alone) */
static int8_t s_w2can7[240][256];
static void w2_blit7(const char *sheet, int sx, int sy, int w, int h, int x, int y, int turn, int (*val)(uint8_t v))   /* turn: 1 left for right, 2 upside down; val: a colour's value */
{
    int W = 0, H = 0;
    const uint8_t *p = mm6_rm7_sheet(sheet, &W, &H);
    if (!p || sx < 0 || sy < 0 || sx + w > W || sy + h > H) return;
    for (int j = 0; j < h; ++j) for (int i = 0; i < w; ++i) {
        const int X = x + (turn & 1 ? w - 1 - i : i), Y = y + (turn & 2 ? h - 1 - j : j);
        const uint8_t v = p[(sy + j) * W + sx + i];
        if (v == 255 || X < 0 || X > 255 || Y < 0 || Y > 239) continue;
        s_w2can7[Y][X] = (int8_t)val(v);
    }
}
static int w2_burn7(int i, int *len);
static int sf_flash7(int page);
static int km_flash7(int page);
static void w2_kame_want7(W2Key7 *q);
static void w2_kame_paint7(const W2Key7 *q);
static const uint8_t k_kame_col7[3] = {0x0B, 0x1B, 0x2B};
static const uint8_t *w2_kame_colours7(void);
/* Forte's words ($4B5F08, $4B6BE5) */
static const char *const k_w2_talk7[3][3] = {
    {"I'VE BEEN WAITING FOR YOU!", "I MISJUDGED YOU. THIS TIME", "MY FULL POWER WINS!!"}, {"COME! TREBLE!!", "", ""}, {"WHY......", "WHY CAN I NOT BEAT", "MEGA MAN......"}};
static int w2_letters7(int n) { return all7(k_w2_talk7[n - 1], 3); }
static int w2_letter7(char c) { return c >= 'A' && c <= 'O' ? 65 + c - 'A' : c >= 'P' && c <= 'Z' ? 80 + c - 'P' : c == '.' ? 91 : c == '\'' ? 92 : c == ',' ? 50 : c == '!' ? 196 : -1; }
static W2Key7 w2_want7(int page)
{
    W2Key7 q;
    memset(&q, 0, sizeof q);
    q.k[1] = page;
    if (w2_tall7()) return q;
    if (w2_count7(page) && W2(W2_ROOM) == page + 1) {
        for (int j = 0; j < w2_count7(page); ++j) {
            int len;
            w2_burn7(w2_first7(page) + j, &len);
            if (W2(W2_ICE + j)) len = 0;
            q.k[3 + j / 4] |= (len + 7) / 8 << 8 * (j % 4);
            if (len) q.k[0] = W2K_FIRE;
        }
        q.k[2] = room_time7() % 15 / 5;
    } else if (page == 10 && W2(W2_TEXT)) { q.k[0] = W2K_WORDS; q.k[2] = W2(W2_TEXT); q.k[3] = W2(W2_CHARS); }
    else if (page == 23) w2_kame_want7(&q);
    return q;
}
static int w2_white7(uint8_t v) { return (v & 0x3F) == 0x30 || (v & 0x3F) == 0x20 ? 1 : 0; }
static int w2_flame7(uint8_t v) { return (v & 0x3F) == 0x16 ? 1 : 2; }
static void w2_paint7(const W2Key7 *q)
{
    memset(s_w2can7, W2_NOTHING, sizeof s_w2can7);
    if (q->k[0] == W2K_FIRE) {
        for (int j = 0; j < w2_count7(q->k[1]); ++j) {
            const int i = w2_first7(q->k[1]) + j, len = (q->k[3 + j / 4] >> 8 * (j % 4) & 15) * 8, x = k_w2_block7[i].x * 16, y = k_w2_block7[i].y * 16 + 16, d = k_w2_block7[i].dir, f = q->k[2];
            if (!len) continue;                          /* (of the picture the first `len` px from its point: it comes out of the block) */
            if (d == W2F_UP) w2_blit7("firebar", f * 32, 0, 32, len, x, y - len, 0, w2_flame7);
            else if (d == W2F_DOWN) w2_blit7("firebar", f * 32, 0, 32, len, x, y + 32, 2, w2_flame7);
            else if (d == W2F_RIGHT) w2_blit7("firebar_a", f * 64 + 64 - len, 0, len, 32, x + 32, y, 0, w2_flame7);
            else w2_blit7("firebar_a", f * 64 + 64 - len, 0, len, 32, x - len, y, 1, w2_flame7);
        }
    } else if (q->k[0] == W2K_WORDS) {
        for (int y = 0; y < 80; ++y) memset(s_w2can7[y], 0, 256);
        if (q->k[2] < 4 && !own7(k_w2_talk7[q->k[2] - 1], 3)) for (int l = 0, n = q->k[3]; l < 3; ++l)
            for (const char *s = k_w2_talk7[q->k[2] - 1][l], *p = s; *p && n > 0; ++p, --n) {
                const int g = w2_letter7(*p);
                if (g >= 0) w2_blit7("text", g % 16 * 8, g / 16 * 8, 8, 8, 40 + 8 * (int)(p - s), 24 + 16 * l, 0, w2_white7);
            }
    } else w2_kame_paint7(q);
}
static const uint8_t *w2_colours7(const W2Key7 *q)
{
    static const uint8_t fire[3] = {0x16, 0x27, 0x1B}, words[3] = {0x30, 0x30, 0x30};
    return q->k[0] == W2K_FIRE ? fire : q->k[0] == W2K_WORDS ? words : w2_kame_colours7();
}
static int w2_row7(int s, int page) { int row = 3; while (row && mm6x9_row_own(s, page, row)) --row; return row; }   /* the colour row the page does not use */
static void w2_tiles7(int k, int s, const W2Key7 *q, int most)
{
    static uint8_t t[960][16];
    static uint16_t of[960], num[960], to[960], far_[960][960];
    uint8_t nr[960];
    const uint8_t *body = q->k[0] == W2K_KAME ? k_kame_col7 : w2_colours7(q);                                            /* (not the white of its flash: that is not in the key) */
    const int page = q->k[1];
    int n = 1, left;
    memset(s_w2pic7.on, 0, sizeof s_w2pic7.on); memset(t[0], 0, 16); memset(num, 0, sizeof num);
    w2_paint7(q);
    for (int r = 0; r < 15; ++r) for (int c = 0; c < 16; ++c) {
        uint8_t tile[4], pal;
        int any = 0;
        for (int i = 0; i < 256 && !any; ++i) any = s_w2can7[r * 16 + (i >> 4)][c * 16 + (i & 15)] != W2_NOTHING;
        if (!any || mm6x9_cell(s, page, c, r, tile, &pal) < 0) continue;
        s_w2pic7.on[r][c] = 1;
        for (int e = 0; e < 4; ++e) {
            const uint8_t *bg = mm6x7_tile(k, page * 256 + c * 16 + (e & 1) * 8, tile[e]), *row = mm6x9_page_palette(s, page) + pal * 4;
            uint8_t b[16] = {0};
            for (int i = 0; i < 64; ++i) {
                const int x = i & 7, y = i >> 3;
                int v = s_w2can7[r * 16 + (e >> 1) * 8 + y][c * 16 + (e & 1) * 8 + x];
                if (v < 0) {                             /* what is behind it, in its colours */
                    const int g = bg ? (bg[y] >> (7 - x) & 1) | (bg[y + 8] >> (7 - x) & 1) << 1 : 0;
                    v = g ? near_body(row[g], body) : 0;
                }
                b[y] |= (uint8_t)((v & 1) << (7 - x)); b[y + 8] |= (uint8_t)((v >> 1) << (7 - x));
            }
            int i = 0;
            while (i < n && memcmp(t[i], b, 16)) ++i;
            if (i == n) memcpy(t[n++], b, 16);
            of[(r * 16 + c) * 4 + e] = (uint16_t)i; ++num[i];
        }
    }
    for (int a = 0; a < n; ++a) to[a] = (uint16_t)a;
    if (n - 1 > most) for (int a = 0; a < n; ++a) for (int b = 0; b < a; ++b) far_[a][b] = far_[b][a] = (uint16_t)king_far7(t[a], t[b]);
    for (left = n - 1; left > most; --left) {            /* (the empty one, 0, is the page's too) */
        unsigned least = ~0u; int from = 0, into = 0;
        for (int a = 1; a < n; ++a) for (int b = 0; to[a] == a && b < n; ++b) {
            const unsigned d = (unsigned)far_[a][b] * num[a];
            if (a != b && to[b] == b && d < least) { least = d; from = a; into = b; }
        }
        for (int a = 0; a < n; ++a) if (to[a] == from) to[a] = (uint16_t)into;
        num[into] = (uint16_t)(num[into] + num[from]);
    }
    s_w2pic7.n = 0; nr[0] = 0;
    for (int a = 1; a < n; ++a) if (to[a] == a && s_w2pic7.n < 255) { nr[a] = (uint8_t)++s_w2pic7.n; memcpy(s_w2pic7.tile[s_w2pic7.n], t[a], 16); }
    for (int r = 0; r < 15; ++r) for (int c = 0; c < 16; ++c) for (int e = 0; s_w2pic7.on[r][c] && e < 4; ++e) s_w2pic7.cell[r][c][e] = nr[to[of[(r * 16 + c) * 4 + e]]];
    if (getenv("MM6_E7_TRACE")) fprintf(stderr, "[wily2] picture %d of page %d: %d tiles in %d slots\n", q->k[0], page, n - 1, most);
}
static void w2_fit7(int k, int s, const W2Key7 *q)       /* s_w2pic7 is q's picture */
{
    uint64_t used[4];
    int n = 0;
    mm6x7_used(k, q->k[1] * 256, q->k[1] * 256 + 255, used);
    if (q->k[0] == W2K_WORDS) {                          /* (that page needs nearly all: what only the rows behind the words have is free, and nothing under them moves) */
        memset(used, 0, sizeof used);
        for (int r = 5; r < 16; ++r) for (int c = 0; c < 16; ++c) {
            uint8_t t[4];
            if (mm6x9_cell(s, q->k[1], c, r, t, NULL) >= 0) for (int e = 0; e < 4; ++e) used[t[e] >> 6] |= 1ull << (t[e] & 63);
        }
    }
    if (!memcmp(q, &s_w2pic7.key, sizeof *q) && !memcmp(used, s_w2pic7.used, sizeof used)) return;
    memset(s_w2pic7.lent, 0, sizeof s_w2pic7.lent);
    for (int i = 1; i < 256; ++i) if (!(used[i >> 6] >> (i & 63) & 1)) s_w2pic7.slot[++n] = (uint8_t)i;
    w2_tiles7(k, s, q, n);
    s_w2pic7.slot[0] = 0;
    for (int i = 1; i <= s_w2pic7.n; ++i) s_w2pic7.lent[s_w2pic7.slot[i] >> 6] |= 1ull << (s_w2pic7.slot[i] & 63);
    s_w2pic7.key = *q; memcpy(s_w2pic7.used, used, sizeof used);
}
/* From page 9 to Forte's room and from there on the two rooms have far more tiles than the console: while the picture moves the next room is black (the tiles are the old room's yet),
 * then it gets light. In: the page that comes, 0 none */
static int w2_next7(void) { const int p = R(0x57); return R(0x56) && (p == W2_FORTEP - 1 || p == W2_FORTEP) ? p + 1 : 0; }
static int w2_dark7(int s, int page) { (void)s; return page == R(0x57) && !R(0x56) ? (W2(W2_FADE) + 3) / 4 : 0; }
static int w2_black7(int k)                              /* 1: that room is on its way, and black */
{
    static const uint64_t none[4];
    static const uint8_t empty[4];
    size_t nl = 0;
    const uint8_t *nt = cyc_ppu_ciram(&nl);
    if (!w2_next7()) return 0;
    if (!nt || nl < 0x800) return 1;
    mm6x7_lend(k, none);                                 /* (nothing is lent, but the wide picture asks w2_shown7 too) */
    const unsigned base = (unsigned)(R(0xFA) & 1) * 0x400u, gone = (R(0x56) + 4u) >> 3;   /* (the nametable is as wide as the picture: the columns that are gone at the left are that room's) */
    for (unsigned at = 0; at < 0x3C0; ++at) if ((at & 31) < gone && nt[base + at]) cyc_mod_ciram_upload(base + at, empty, 1);
    return 1;
}
static void w2_sent7(int k, int s)                       /* after each upload of MM6's */
{
    if (w2_black7(k)) return;
    size_t len = 0, nl = 0;
    const uint8_t *chr = cyc_chr_ram(&len), *nt = cyc_ppu_ciram(&nl);
    const int page = R(0x57), moves = R(0x58) || R(0x56);
    if (!chr || len < 0x1000 || !nt || nl < 0x800) return;
    const W2Key7 q = w2_want7(page);
    const int on = q.k[0] && !moves;
    if (!on && !mm6x7_lent() && !(W2(W2_FADE) && !moves)) return;
    if (moves && !R(0x58)) { mm6x7_lend(k, NULL); return; }
    if (on) {
        w2_fit7(k, s, &q);
        mm6x7_lend(k, s_w2pic7.lent);
        for (int i = 1; i <= s_w2pic7.n; ++i) {
            const unsigned at = s_w2pic7.slot[i] * 16u;
            if (memcmp(chr + at, s_w2pic7.tile[i], 16)) for (unsigned b = 0; b < 16; ++b) cyc_mod_chr_poke((uint16_t)(at + b), s_w2pic7.tile[i][b]);
        }
    }
    const unsigned base = (unsigned)(R(0xFA) & 1) * 0x400u;
    const int row = w2_row7(s, page);
    for (int r = 0; r < 15; ++r) for (int c = 0; c < 16; ++c) {
        uint8_t t[4], pal;
        const int mine = on && s_w2pic7.on[r][c];
        if (mine) { for (int e = 0; e < 4; ++e) t[e] = s_w2pic7.slot[s_w2pic7.cell[r][c][e]]; pal = (uint8_t)row; }
        else if (mm6x9_cell(s, page, c, r, t, &pal) < 0) continue;
        const unsigned at = base + (unsigned)(r * 64 + c * 2), a = base + 0x3C0 + (unsigned)(r >> 1) * 8 + (unsigned)(c >> 1), sh = (unsigned)((r & 1) * 4 + (c & 1) * 2);
        for (unsigned e = 0; e < 4; ++e) if (nt[at + (e >> 1) * 32 + (e & 1)] != t[e]) cyc_mod_ciram_upload(at + (e >> 1) * 32 + (e & 1), t + e, 1);
        const uint8_t v = (uint8_t)((nt[a] & ~(3u << sh)) | (unsigned)pal << sh);
        if (v != nt[a]) cyc_mod_ciram_upload(a, &v, 1);
    }
    if (!on) mm6x7_lend(k, NULL);
}
/* what a cell of the map shows now (mm6_en9x_cell) */
static int w2_shown7(int s, int page, int x16, int y16, uint8_t t[4], uint8_t *pal)
{
    if (page && page == w2_next7()) { memset(t, 0, 4); *pal = 0; return 2; }
    if (page != R(0x57) || R(0x58) || R(0x56) || !mm6x7_lent() || s_w2pic7.key.k[1] != page || !s_w2pic7.key.k[0] || y16 < 0 || y16 > 14 || !s_w2pic7.on[y16][x16]) return 0;
    for (int e = 0; e < 4; ++e) t[e] = s_w2pic7.slot[s_w2pic7.cell[y16][x16][e]];
    *pal = (uint8_t)w2_row7(s, page);
    return 2;
}
static void w2_draw7(int k, int s)                       /* its colours */
{
    const int page = R(0x57), row = w2_row7(s, page);
    (void)k;
    if (R(0x58)) return;
    if (sf_flash7(page) || km_flash7(page)) {
        static const uint8_t white[3] = {0x30, 0x30, 0x30};
        mm6x9_lend_rows(page, 15);
        for (int r = 0; r < 4; ++r) put_colours(0x0361 + 4 * r, white);
        return;
    }
    const W2Key7 q = w2_want7(page);
    if (!q.k[0]) return;
    mm6x9_lend_rows(page, 1u << row);
    put_colours(0x0361 + 4 * row, w2_colours7(&q));
}

/* ---- the fire blocks ------------------------------------------------------------
 * $47A31C, from his coming into the room: 108 frames after its wait the fire comes out, 4 px a frame, as far as 64, stays for 30 and goes back; then the other wait. len: how far; gives
 * its window: 0 to 2 one after another, 3 all, 4 all bright (cells f of w2_cell7). Frozen by the Freeze Cracker ($47A9B4) all that stands still for 180 frames, hurts nobody, and he
 * can stand on it. */
static int w2_burn7(int i, int *len)
{
    const int j = i - w2_first7(k_w2_block7[i].page), here = W2(W2_ROOM) == w2_room7(k_w2_block7[i].page);
    int t = k_w2_block7[i].at + (here ? room_time7() - 180 * *w2_cold7(j) + *w2_ice7(j) : 0), half = 0;
    const int all[2] = {k_w2_block7[i].w[0] + 170, k_w2_block7[i].w[1] + 170};
    if (t > 0) t %= all[0] + all[1];
    if (t >= all[0]) { t -= all[0]; half = 1; }
    const int u = t - k_w2_block7[i].w[half];
    *len = u < 108 ? 0 : u < 124 ? 4 * (u - 107) : u < 154 ? 64 : 64 - 4 * (u - 153);
    return u < 0 ? 0 : u < 90 ? u / 30 : u < 108 ? 3 + (u - 90) % 6 / 3 : 3;
}
/* where a fire hurts (screen px, its edges in): 0 not at all */
static int w2_flame_at7(int i, int len, int *x0, int *y0, int *x1, int *y1)
{
    const int x = k_w2_block7[i].x * 16, y = tall_y7(k_w2_block7[i].page, k_w2_block7[i].y * 16 + 16), d = k_w2_block7[i].dir;
    if (len <= 9) return 0;
    *x0 = d == W2F_RIGHT ? x + 20 : d == W2F_LEFT ? x + 13 - len : x + 6; *x1 = d == W2F_RIGHT ? x + 23 + len : d == W2F_LEFT ? x - 1 : x + 25;
    *y0 = d == W2F_UP ? y + 13 - len : d == W2F_DOWN ? y + 32 : y + 1; *y1 = d == W2F_UP ? y - 1 : d == W2F_DOWN ? y + 19 + len : y + 30;
    return 1;
}
enum { W2P_WATCH, W2P_ICE };
/* The page's one object hurts who is in a fire (at his place, so that MM6 does the rest) and takes the Freeze Cracker's splinters there; a frozen fire is one more. */
static void ai_w2_fire7(Obj *o)
{
    static const int8_t part[4] = {8, 16, 32, 64};
    const int page = px(o->x) >> 8, first = w2_first7(page), n = w2_count7(page), v = R(O_INBOX + o->slot);
    int len, x0, y0, x1, y1;
    W(O_INBOX + o->slot, 0); o->cls = 0; o->right = 0; o->up = 0; o->flash = 0;
    if (o->phase == W2P_ICE) {
        const int i = o->aux & 31, left = *w2_ice7(i - first), d = k_w2_block7[i].dir;
        if (!left || !n || W2(W2_ROOM) != w2_room7(page)) { o->fate = 2; o->hidden = 1; return; }
        w2_burn7(i, &len);
        int q = 3;
        while (q && part[q] > len) --q;
        const int l = part[q], x = page * 256 + k_w2_block7[i].x * 16, y = tall_y7(k_w2_block7[i].page, k_w2_block7[i].y * 16 + 16);
        const int lies = d >= W2F_RIGHT, solid = w2_flame_at7(i, len, &x0, &y0, &x1, &y1);
        o->hidden = left < 30 && left % 4 < 2;
        o->x = (d == W2F_RIGHT ? x + 32 + l / 2 : d == W2F_LEFT ? x - l / 2 : x + 16) * 256; o->y = (d == W2F_UP ? y - l / 2 : d == W2F_DOWN ? y + 32 + l / 2 : y + 16) * 256;
        o->right = d == W2F_RIGHT; o->up = d == W2F_DOWN; en_hold(o, q + 4 * lies);
        if (solid) { const uint8_t right = o->right; solid_box(o, 0x50, x1 - x0 + 1, y1 - y0 + 1); o->right = right; }
        return;
    }
    o->hidden = 1; en_hold(o, 0);
    if (!n || R(0x58) || W2(W2_ROOM) != w2_room7(page)) return;
    const int hit = o->aux;
    o->aux = 0;
    if (hit && hit7(v, 2) && !*w2_ice7(hit - 1)) {
        const int s = child(o, px(o->x), px(o->y), 0, W2P_ICE);
        if (s >= 0) { W(O_AUX + s, first + hit - 1); ++*w2_cold7(hit - 1); *w2_ice7(hit - 1) = 180; SFX7(icemake, 0x27); }
    }
    for (int j = 0; j < n; ++j) {
        w2_burn7(first + j, &len);
        if (len == 4 && !*w2_ice7(j) && abs(tall_y7(k_w2_block7[first + j].page, k_w2_block7[first + j].y * 16 + 16) - 112) < 160) SFX7(fire, 0x31);
        if (*w2_ice7(j) || !w2_flame_at7(first + j, len, &x0, &y0, &x1, &y1)) continue;
        x0 += page * 256; x1 += page * 256;
        MM6_EACH_PLAYER {
            int x, y;
            en_player_pos(&x, &y);
            if (o->cls || !pl_alive() || R(0xA2) || R(O_YPAGE) || x + 7 < x0 || x - 7 > x1 || y + 11 < y0 || y - 9 > y1) continue;
            o->x = x * 256; o->y = y * 256; shot_box(o, 4, 8, 8);
        }
        for (int i = 1; i < FIRST_SLOT && !o->cls && hit7(0xE1, 2); ++i) {
            const int x = px(en_get_x(i)), y = px(en_get_y(i));
            if (!R(O_TYPE + i) || !R(O_CLASS + i) || x + 6 < x0 || x - 6 > x1 || y + 6 < y0 || y - 6 > y1) continue;
            o->x = x * 256; o->y = y * 256; box(o, 1, 4, 24, 24); o->aux = j + 1;
        }
    }
}

/* the tall room's fires, the picture's pixels (their own colours: no tiles and no colour row to share) */
static void w2_over7(int s, void (*put)(int page, int x, int y, int colour))
{
    (void)s;
    if (!w2_tall7() || W2(W2_ROOM) != w2_room7(17)) return;
    const int f = room_time7() % 15 / 5;
    for (int i = 0; i < 16; ++i) {
        const int d = k_w2_block7[i].dir, up = d == W2F_UP || d == W2F_DOWN, x = k_w2_block7[i].x * 16, y = k_w2_block7[i].y * 16 + 16;
        int len, w, h;
        const uint8_t *p = mm6_rm7_sheet(up ? "firebar" : "firebar_a", &w, &h);
        w2_burn7(i, &len);
        len = (len + 7) & ~7;
        if (*w2_ice7(i) || !p || !len || w < (up ? 96 : 192) || h < (up ? 64 : 32)) continue;
        for (int a = 0; a < len; ++a) for (int b = 0; b < 32; ++b) {   /* a: from its point */
            const uint8_t v = up ? p[a * w + f * 32 + b] : p[b * w + f * 64 + 64 - len + a];
            if (v == 255) continue;
            const int X = d == W2F_RIGHT ? x + 32 + a : d == W2F_LEFT ? x - 1 - a : x + b, Y = d == W2F_UP ? y - len + a : d == W2F_DOWN ? y + 32 + len - 1 - a : y + b;
            put(k_w2_block7[i].page, X, Y, w2_flame7(v) == 1 ? 0x16 : 0x27);   /* (as w2_colours7) */
        }
    }
}

/* ---- the coils in the walls ($4AB224, $4AB2E0; Spring Man's, mm6_e7_spring.h, in other colours): background at rest, a sprite while they move ---- */
enum { W2_NCOIL = 4, W2_COIL_T = 39 };
static void w2_coil_cell7(int cell, int rest)
{
    uint8_t t[4], pal = 0;
    if (rest) { if (mm6x9_cell(W27, 13, cell & 15, cell >> 4, t, &pal) < 0) return; }
    else { const int v = mm6x7_bare(W27, 13, cell & 15, cell >> 4, t); if (v < 0) return; pal = (uint8_t)v; }
    en_put_cell(13 * 256 + (cell & 15) * 16, cell & 0xF0, t, pal);
}
static void w2_coil_go7(int k, int side, int y)
{
    const int cell = (y & 0xF0) | (side == 1 ? 1 : 14);
    uint8_t *m = ram7() + W2_COIL;
    int i = 0;
    while (i < W2_NCOIL && m[i * 2] != cell) ++i;
    if (i < W2_NCOIL) { m[i * 2 + 1] = 0; return; }
    for (i = 0; i < W2_NCOIL && m[i * 2]; ++i) {}
    const int s = i < W2_NCOIL ? en_spawn(k, T_W2_COIL7, 13 * 256 + (side == 1 ? 32 : 224), (y & ~15) + 8, 0) : -1;
    if (s < 0) return;                                   /* (it stays at rest to the eye) */
    W(O_PHASE + s, 1); W(O_AUX + s, i);
    m[i * 2] = (uint8_t)cell; m[i * 2 + 1] = 0;
}
static void ai_w2_coil7(Obj *o)
{
    static const uint8_t f[9] = {1, 2, 3, 1, 4, 1, 0, 1, 0}, end[9] = {3, 8, 11, 14, 19, 24, 29, 34, W2_COIL_T};
    const uint8_t *c = ram7() + W2_COIL + (o->aux & 3) * 2;
    int i = 0;
    harmless(o); o->right = 0;
    if (o->phase != 1 || !c[0]) { o->fate = 2; o->hidden = 1; return; }   /* (the list's: there only for its pictures' tiles) */
    while (i < 8 && c[1] >= end[i]) ++i;
    en_hold(o, 2 * f[i] + ((c[0] & 15) != 1));
}
static void w2_coils7(void)                              /* once a frame */
{
    uint8_t *m = ram7() + W2_COIL;
    if (R(0x58)) return;
    for (int i = 0; i < W2_NCOIL; ++i, m += 2) {
        if (!m[0]) continue;
        if (++m[1] >= W2_COIL_T) { w2_coil_cell7(m[0], 1); m[0] = 0; } else w2_coil_cell7(m[0], 0);
    }
}
static int w2_wall7(int x, int y) { return y < 16 || y >= 240 || x >> 8 != 13 ? 0 : w2_coil_at7(13, x >> 4 & 15, (y >> 4) - 1); }
static void w2_touch7(int k)                             /* one player's frame, after MM6 has moved him (sp_touch7's sides) */
{
    uint8_t *own = ram7() + SPO_PUSH;
    SpHim7 h;
    int push = (int8_t)own[0], side = 0;
    const int off = (int8_t)own[1];
    if (R(O_XPAGE) != 13) { own[0] = own[1] = 0; return; }
    if (off && !pl_alive()) own[1] = 0;
    else if (off && (R(O_VX) << 8 | R(O_VXSUB)) != ((off * 16 + 11) & 0xFFFF)) { own[1] = 0; if (R(0x94) == 7) sp_speed7(off * 16 + 11 + 0x40); }
    if (!sp_him7(&h)) { own[0] = 0; return; }
    if (push) {
        if (abs(push) >= 32 && h.air) { const int v = h.v - 0x40; W(O_VX, (uint8_t)(v >> 8)); W(O_VXSUB, (uint8_t)v); }   /* ($48FB01: as long it holds him up) */
        en_push_player(k, push * 32); push -= push > 0 ? 1 : -1;
        en_player_pos(&h.x, &h.y);
    }
    static const int8_t ys[3][3] = {{-10, 1, 11}, {-16, -4, 5}, {-4, 3, 11}};
    const int8_t *y3 = ys[h.air ? 1 : h.slide ? 2 : 0];
    for (int i = 0; i < 3 && !side; ++i) {
        const int xl = h.x - 9, xr = h.x + 8, y = h.y + y3[i];
        if (push <= 0 && w2_wall7(xl, y) == 1) { side = 1; w2_coil_go7(k, 1, y); }
        else if (push >= 0 && w2_wall7(xr, y) == 2) { side = 2; w2_coil_go7(k, 2, y); }
    }
    if (side) {
        const int a = mm6_coop_held() & 0x80;
        push = side == 1 ? 40 : -40;
        if (h.slide) W(0x94, 0);
        if (a || h.air) sp_launch7(a ? -60 : 52);
        SFX7(coil1, 0x3B);
    }
    own[0] = (uint8_t)push;
}

/* The belts take the frogs along while they sit ($463904: 0.4 px a frame; nothing else in the demake: its other things there only walk or fly) .
 * There one goes on till it hangs in the air beside the belt; here it stays on its end */
static void w2_frogs7(void)
{
    const Rm7Map *m = mm6_rm7_map(9);
    for (int i = FIRST_SLOT; m && i <= LAST_SLOT; ++i) {
        int gx, gy, way = 0;
        if (en_slot_kind(i) != T_CS_KERONA7 || R(O_PHASE + i) != 1 || R(O_YPAGE + i)) continue;
        int32_t x = en_get_x(i);
        const int y = px(en_get_y(i)) + 8;
        for (int e = 0; e < 2 && !way; ++e) {
            const int X = px(x) + (e ? -13 : 9);
            if (y < 16 || y >= 240 || !mm6x9_grid(W27, X >> 8, &gx, &gy)) continue;
            const int c = m->chip[1][(gy * 14 + (y >> 4) - 1) * m->w + gx * 16 + (X >> 4 & 15)];
            way = c == 718 ? -1 : c == 719 ? 1 : 0;
        }
        if (!way) continue;
        x += way * 102;
        for (int dy = -20; dy <= -4; dy += 16) { const int t = en_tile(mm6_crossover_current(), px(x) + (way > 0 ? 12 : -13), y + dy - 0); if (en_solid(t)) way = 0; }
        if (!way || !en_solid(en_tile(mm6_crossover_current(), px(x), y))) continue;
        W(O_XPAGE + i, x >> 16); W(O_X + i, x >> 8); W(O_XSUB + i, x);
    }
}

/* ---- scenes: the players are held ---- */
enum { W2S_NONE, W2S_STAND, W2S_WALK, W2S_FREE };        /* held; walking on to x W2_STANDX; their last frame */
static void w2_held7(void)                               /* a player in a scene. It counts only when it is written before he moves: from the object (two players: from w2_each7) */
{
    const int s = W2(W2_SCENE);
    if (!s || !pl_alive()) return;
    W2(W2_NEXT) |= (mm6_coop_down() & 0xC0 ? 1 : 0) | (mm6_coop_held() & 0xC0 ? 2 : 0);
    if (s == W2S_FREE) { held_input(1); return; }
    const int held = s == W2S_WALK && R(O_X) < W2_STANDX ? 1 : 0;
    W(0x40, held); W(0x41, 0); W(0x42, 0); W(0x43, 0); W(0x99, held & 15); W(0x9A, 0); W(0x9E, 0);
    mm6_coop_pad(held, 0);
}
static int w2_say7(int n, int fast)                      /* text n (1-3), a letter in 5 frames (fast: 3 times as many), quicker while a button is held; then 180 frames or a button. 1: over */
{
    uint8_t *m = ram7();
    const int next = m[W2_NEXT], all = w2_letters7(n);
    m[W2_NEXT] = 0;
    if (mm6_bass_guest()) return 1;                      /* (Proto Man and Bass have no stories) */
    if (m[W2_TEXT] != n) { m[W2_TEXT] = (uint8_t)n; m[W2_CHARS] = m[W2_TT] = 0; return 0; }
    show7(k_w2_talk7[n - 1], 3, m[W2_CHARS], 40, 24, 0x30, 0);
    if (m[W2_CHARS] < all) {
        int c = m[W2_CHARS];
        if (next & 2) c += 2; else if (++m[W2_TT] >= (fast ? 2 : 5)) { ++c; m[W2_TT] = 0; }
        m[W2_CHARS] = (uint8_t)(c > all ? all : c);
        if (c >= all) m[W2_TT] = 0;
        return 0;
    }
    if (++m[W2_TT] < 180 && !(next & 1)) return 0;
    m[W2_TEXT] = 0;
    return 1;
}
static void w2_quake7(int frames) { W2(W2_SHAKE) = (uint8_t)frames; }
static int w2_dir7(const Obj *o) { return o->right ? 1 : -1; }
static void w2_boom7(const Obj *o, int x, int y) { const int s = child(o, x, y, 0, C7_BOOM); if (s >= 0) { W(O_TIMER + s, 0); W(O_AUX + s, 0); } SFX7(explosion, 0x27); }
#include "mm6_b7_super.h"
#include "mm6_b7_kame.h"

/* ---- the stage's rules ---- */
static int w2_step7(int who, unsigned t)
{
    int len;
    if (who == W2W_LIGHTS) return W2(W2_LIFT) ? 0 : (int)(t / 10 % 2);   /* ($4B6D86) */
    return who >= W2W_BLOCK && who < W2W_BLOCK + W2_BLOCKS7 ? w2_burn7(who - W2W_BLOCK, &len) : 0;
}
/* wily2_1 runs in rooms 0-5 and from 8 on, wily2_2 in Forte's and the one behind it ($4D925B) */
static int w2_glow7(int s, int n, int page, unsigned t) { (void)s; (void)t; return (page == 10 || page == 11) == (n == 1) ? -2 : -1; }
static void w2_tick7(int k, int s)
{
    uint8_t *m = ram7();
    (void)s;
    if (mm6_coop_leading()) return;
    if (m[W2_ROOM] != w2_room7(R(O_XPAGE)) && !R(0x58)) {
        if (w2_tall7() || m[W2_ROOM] == 18) memset(m + W2_COMMON_END, 0, 8);
        m[W2_ROOM] = (uint8_t)w2_room7(R(O_XPAGE)); memset(m + W2_FREE, 0, W2_FREE_END - W2_FREE);
        if (R(O_XPAGE) != W2_FORTEP && R(O_XPAGE) != W2_KAMEP) m[W2_SCENE] = m[W2_TEXT] = 0;
    }
    if (w2_next7()) m[W2_FADE] = 12; else if (m[W2_FADE] && !R(0x58)) --m[W2_FADE];
    if (m[W2_SHAKE]) { --m[W2_SHAKE]; W(SHAKE_X, m[W2_SHAKE] && R(0xF3) & 2 ? 1 : 0); }
    if (w2_count7(R(O_XPAGE))) for (int j = 0; j < w2_count7(R(O_XPAGE)); ++j) if (*w2_ice7(j) && !R(0x58)) --*w2_ice7(j);
    if (R(O_XPAGE) == 13) w2_coils7();
    w2_frogs7();
    w2_super_tick7(k);
    w2_kame_tick7(k);
}
/* Pages 15-17 are one room there, three screens high, and the picture goes up with him (scene 10). Here page 16 is left without a ladder: from its highest block (cells 11, 12), whose
 * top is the picture's, he leaps into the next room. Not from the one to the left of it (6, 7): from there he has to get onto that first, over the picture's top; but with more than a
 * leap (Rush, Bass's second one) from anywhere. */
static int w2_up7(int s)
{
    (void)s;
    if (R(O_XPAGE) != 16 || R(0x94) != 7 || !(R(O_VX) & 0x80)) return 0;
    return R(O_X) >= 168 || (!R(O_Y) && R(O_VX) <= 0xFB);   /* (MM6 holds him at y 0) */
}
static void w2_each7(int k, int s)
{
    (void)s;
    w2_touch7(k);
    w2_super_each7();
    if (mm6_coop_ready()) w2_held7();
}
#endif
#ifdef E7_STAGES
    [9] = {.tick = w2_tick7, .each = w2_each7, .up = w2_up7, .sent = w2_sent7, .cell = w2_shown7, .glow = w2_glow7, .step = w2_step7, .draw = w2_draw7, .dark = w2_dark7, .over = w2_over7},
#endif
