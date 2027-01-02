/* [MM7] Spring Man's stage (spring), from Rockman 7 FC: its enemies, its rooms' machinery and Spring Man. Sections as mm6_e7.h's, read with them
 * (mm6_e7_all.h). What the demake's program does and where: tools/crossover/mm7/STAGE_spring.md. */
#ifdef E7_ENUM
       T_SP_COIL7, T_SP_COILN7, T_SP_BYON7, T_SP_PBLOCK7, T_SP_TOM7, T_SP_EB7, T_SP_PROP7, T_SP_GABY7, T_SP_SPRING7, T_SP_THING7,
#endif
#ifdef E7_MASTERS
    {MM6X_X9_MM7 + 1, T_SP_SPRING7, 72, 19, {0}, {0}, {0}, {0}, {0}, 0, 14,
     {{22, 1}, {11, 8}, {4, 1}, {5, 1}, {4, 1}, {5, 1}, {4, 1}, {5, 1}, {6, 8}, {11, 1}, {2, 1}, {12, 1}, {13, 1}, {14, 1}}},
#endif
#ifdef E7_MATES
    {MM6X_X9_MM7 + 1, T_SP_THING7},
#endif
#ifdef E7_ROWS
    {M7(0x5000u), T_SP_COIL7, 16, 16, 0, "MM7 coil", 0x7F, 0, 0, {0, 0, 0, 0}, 0, 0, -1, 0},
    {M7(0x5100u), T_SP_COILN7, 14, 40, 0, "MM7 hopping coil", 3, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x5200u), T_SP_BYON7, 48, 16, 0, "MM7 spring block", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x5300u), T_SP_PBLOCK7, 24, 24, 0, "MM7 glove block", 0x7F, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x5400u), T_SP_TOM7, 40, 40, 0, "MM7 somersaulting toy", 5, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x5500u), T_SP_EB7, 16, 16, 0, "MM7 energy balancer", 0x7F, 0, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x5600u), T_SP_PROP7, 20, 24, 0, "MM7 propeller bomber (blue)", 2, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x5E00u), T_SP_SPRING7, 18, 38, 0, "Spring Man", 28, 4, -19, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x5F00u), T_SP_THING7, 16, 16, 0, "Spring Man's coils and fists", 28, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x5700u), T_SP_GABY7, 16, 12, 0, "MM7 spinning spike (red)", 1, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
#endif
#ifdef E7_CASES
    case T_SP_COIL7: return sp_ai_coil7;
    case T_SP_COILN7: return sp_ai_coiln7;
    case T_SP_BYON7: return sp_ai_byon7;
    case T_SP_PBLOCK7: return sp_ai_pblock7;
    case T_SP_TOM7: return sp_ai_tom7;
    case T_SP_EB7: return sp_ai_eb7;
    case T_SP_PROP7: return ai_prop7;
    case T_SP_GABY7: return ai_gaby7;
    case T_SP_SPRING7: return sp_ai_boss7;
    case T_SP_THING7: return sp_ai_thing7;
#endif
#ifdef E7_PICS
    {T_SP_COIL7, "coil1", 16, 32, 0, 10, 8, 16, 0, 2}, {T_SP_COIL7, "coil2", 32, 16, 0, 10, 16, 8, 0, 2},
    {T_SP_COILN7, "coiln", 32, 48, 0, 10, 16, 28, 1, 12},
    {T_SP_BYON7, "byon_block", 48, 48, 0, 12, 24, 24, 0, 4},
    {T_SP_PBLOCK7, "pblock_x", 96, 48, 0, 12, 28, 24, 1, 12}, {T_SP_PBLOCK7, "pblock_y", 48, 96, 0, 12, 24, 68, 1, 12},
    {T_SP_PBLOCK7, "stg_spring", 32, 16, 27, 1, 16, 8, 0, 12},
    /* (each picture about the middle of the box it has: sp_tombox7) */
    {T_SP_TOM7, "tom_daddy", 64, 80, 0, 2, 24, 34, 1, 12}, {T_SP_TOM7, "tom_daddy", 64, 80, 2, 2, 36, 27, 1, 12}, {T_SP_TOM7, "tom_daddy", 64, 80, 4, 4, 40, 27, 1, 12},
    {T_SP_TOM7, "tom_daddy", 64, 80, 8, 1, 8, 23, 1, 12}, {T_SP_TOM7, "tom_daddy", 64, 80, 9, 1, 18, 27, 1, 12}, {T_SP_TOM7, "tom_daddy", 64, 80, 10, 3, 24, 35, 1, 12},
    {T_SP_TOM7, "tom_daddy", 64, 80, 13, 3, 18, 27, 1, 12}, {T_SP_TOM7, "tom_daddy", 64, 80, 16, 1, 24, 41, 1, 12}, {T_SP_TOM7, "tom_daddy", 64, 80, 17, 3, 24, 46, 1, 12},
    {T_SP_TOM7, "tom_daddy", 64, 80, 20, 2, 40, 47, 1, 12}, {T_SP_TOM7, "tom_daddy", 64, 80, 22, 10, 40, 55, 1, 12}, {T_SP_TOM7, "tom_daddy", 64, 80, 32, 6, 40, 19, 1, 12},
    {T_SP_TOM7, "tom_daddy", 64, 80, 38, 1, 40, 30, 1, 12}, {T_SP_TOM7, "tom_daddy", 64, 80, 39, 1, 40, 39, 1, 12},
    {T_SP_EB7, "item", 16, 16, 12, 2, 8, 8, 0, 8},
    {T_SP_PROP7, "tpropellern_b", 32, 32, 0, 8, 16, 17, 1, 12}, {T_SP_PROP7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_SP_GABY7, "sgabyoru_d", 32, 16, 0, 4, 16, 10, 1, 12}, {T_SP_GABY7, "kemuri", 8, 8, 0, 3, 4, 4, 1, 2},
    {T_SP_SPRING7, "springman", 48, 48, 0, 39, 24, 28, 1, 12}, {T_SP_SPRING7, "damage", 32, 32, 0, 1, 16, 16, 0, 8},
    {T_SP_THING7, "springman_coil", 32, 32, 0, 3, 16, 22, 0, 4}, {T_SP_THING7, "springman_punch", 32, 32, 0, 3, 16, 16, 1, 12},
#endif
#ifdef E7_COLS
    {T_SP_COILN7, {{0x0F, 0x30, 0x27}, {0x0F, 0x30, 0x33}}}, {T_SP_BYON7, {{0x0F, 0x30, 0x16}, {0}}}, {T_SP_PBLOCK7, {{0x0F, 0x30, 0x16}, {0x0F, 0x30, 0x2C}}},
    {T_SP_TOM7, {{0x0F, 0x30, 0x16}, {0x0F, 0x30, 0x33}}}, {T_SP_EB7, {{0}, {0x0F, 0x30, 0x2C}}}, {T_SP_PROP7, {{0x0F, 0x30, 0x16}, {0x0F, 0x30, 0x2C}}},
    {T_SP_GABY7, {{0x0F, 0x30, 0x16}, {0x0F, 0x30, 0x33}}}, {T_SP_SPRING7, {{0x0F, 0x30, 0x34}, {0x0F, 0x30, 0x15}}}, {T_SP_THING7, {{0x0F, 0x30, 0x34}, {0x0F, 0x30, 0x15}}},
#endif
#ifdef E7_HOW
    {T_SP_TOM7, BIG7}, {T_SP_PBLOCK7, BIG7}, {T_SP_SPRING7, BIG7 | LATE7}, {T_SP_THING7, BIG7 | LATE7},
#endif
#ifdef E7_AS
    {T_SP_COIL7, 0x13, 0xFF},                            /* (its shade, near the wall's colour; a palette of its own for that is not to be had) */
    {T_SP_EB7, 0x1C, 0x2C}, {T_SP_PBLOCK7, 0x10, 0x30}, {T_SP_PBLOCK7, 0x17, 0x16},   /* (the pillar's grey and brown) */
    {T_SP_SPRING7, 0x37, 0x34},                          /* (the two bulbs on his chest) */
#endif
#ifdef E7_PARS
static int sp_par_side7(const char *a, int room)         /* Up 1, Down 2, Right 3, Left 4; + 8: it opens the way (",true") */
{
    (void)room;
    return (*a == 'U' ? 1 : *a == 'D' ? 2 : *a == 'R' ? 3 : 4) | (strstr(a, ",true") ? 8 : 0);
}
static int sp_par_over7(const char *a, int room) { (void)room; return *a == 'R'; }   /* Reverse: on the ceiling */
#endif
#ifdef E7_SPAWN
    {"coiln", M7(0x5100u), 0, 16, 28, NULL, 2}, {"byon_block", M7(0x5200u), 0, 24, 24, NULL, 2}, {"pblock", M7(0x5300u), 0, 20, 20, sp_par_side7, 2},
    {"tom_daddy", M7(0x5400u), 0, 24, 35, sp_par_over7, 2}, {"eb", M7(0x5500u), 0, 8, 8, NULL, 2},
    {"tpropellern", M7(0x5600u), 8, 16, 17, NULL, 2}, {"sgabyoru", M7(0x5700u), 5, 16, 10, NULL, 2},
#endif
#ifdef E7_MORE
    /* (one coil a room, for its pictures' tiles only: they are background, sp_dress7, and MM6's list has room for 128 things) */
    {1, 0, M7(0x5000u), 160, 128}, {1, 1, M7(0x5000u), 128, 128}, {1, 5, M7(0x5000u), 128, 128}, {1, 6, M7(0x5000u), 128, 128}, {1, 7, M7(0x5000u), 128, 128},
    {1, 8, M7(0x5000u), 128, 128}, {1, 11, M7(0x5000u), 128, 128}, {1, 16, M7(0x5000u), 128, 128}, {1, 17, M7(0x5000u), 128, 128}, {1, 20, M7(0x5000u), 128, 128},
    {1, 23, M7(0x5000u), 128, 128}, {1, 27, M7(0x5000u), 128, 128},
#endif
#ifdef E7_CYCLES
    {1, "spring_stg1"}, {1, "spring_stg2"},
#endif
#ifdef E7_TERRAIN
/* The coils (330 single ones, up to 24 in a row) are background while they rest: sp_dress7 puts them into the stage's map as chips of their own, the
 * cell's chip with the coil's resting picture over it, four a direction from the picture's new last row on. He bounces on them, and they move as
 * sprites, in sp_coils7 (E7_CODE_OWN). The pillar before the room at the side (pages 27, 26) is wall there too, a switch cell. */
enum { SP_UP = 1, SP_DOWN, SP_RIGHT, SP_LEFT };
enum { SP_PILX = 176, SP_PILY = 30 };                    /* the pillar's cell in the map: 2 x 4 */
static const Rm7Map *s_spmap; static uint16_t s_spwas[16], s_sppil[4][2];
static int sp_num7(const char **p) { char *e; const long v = strtol(*p, &e, 10); *p = *e == ',' ? e + 1 : e; return (int)v; }
static int sp_dress7(Rm7Map *m)
{
    int w1, h1, w2, h2, in = 0, n[4] = {0};
    const uint8_t *c1 = mm6_rm7_sheet("coil1", &w1, &h1), *c2 = mm6_rm7_sheet("coil2", &w2, &h2);
    const char *end, *p = mm6_rm7_text(1, &end);
    const int base = m->ph;
    if (!c1 || !c2 || !p || w1 < 80 || h1 < 64 || w2 < 64 || h2 < 80) return 0;
    uint8_t *pic = realloc(m->pic, (size_t)(m->ph + 16) * 256);
    if (!pic) return 0;
    m->pic = pic; m->ph += 16;
    memset(pic + base * 256, 0xFF, 16 * 256);
    for (; p < end; p += strlen(p) + 1) {
        if (*p == '<') { in = !strcmp(p, "<spring>"); continue; }
        if (!in || strncmp(p, "coil", 4) || (p[4] != '1' && p[4] != '2') || p[5] != ',') continue;
        const char *a = p + 6;
        const int x = sp_num7(&a), y = sp_num7(&a), side = p[4] == '2', dir = side ? (*a == 'R' ? SP_RIGHT : SP_LEFT) : *a == 'U' ? SP_UP : SP_DOWN;
        while (*a && *a != ',') ++a;
        for (int i = 0, k = atoi(a + (*a == ',')); i < k; ++i) {
            const int X = side ? x : x + i, Y = side ? y + i : y;
            if (X >= m->w || Y >= m->h) return 0;
            uint16_t *c = &m->chip[0][Y * m->w + X];
            int q = 0;
            if (*c >= base) continue;                    /* (two rows that meet) */
            while (q < n[dir - 1] && s_spwas[(dir - 1) * 4 + q] != *c) ++q;
            if (q == 4) return 0;
            const int chip = base + (dir - 1) * 4 + q;
            if (q == n[dir - 1]) {
                s_spwas[(dir - 1) * 4 + n[dir - 1]++] = *c;
                for (int j = 0; j < 256; ++j) {
                    const int u = j & 15, v = j >> 4;
                    const uint8_t t = dir == SP_UP ? c1[(16 + v) * w1 + u] : dir == SP_DOWN ? c1[(32 + v) * w1 + u] : dir == SP_RIGHT ? c2[v * w2 + u] : c2[v * w2 + 48 + u];
                    pic[(chip >> 4) * 4096 + v * 256 + (chip & 15) * 16 + u] = t != 255 ? t & 0x3F : *c >> 4 < base / 16 ? pic[(*c >> 4) * 4096 + v * 256 + (*c & 15) * 16 + u] : 255;
                }
            }
            *c = (uint16_t)chip;
        }
    }
    for (int j = 0; j < 4; ++j) for (int i = 0; i < 2; ++i) {
        const int at = (SP_PILY + j) * m->w + SP_PILX + i;
        s_sppil[j][i] = m->chip[0][at]; m->chip[0][at] = (uint16_t)(0x36 + i); m->hit[at] = RM7_WALL;
    }
    s_spmap = m;
    return 1;
}
static int sp_change7(int p, int x, int y, int *chip, uint16_t *attr)
{
    const Rm7Map *m = s_spmap;
    const int X = k_route[MM7 + 1].at[p].x * 16 + x, Y = k_route[MM7 + 1].at[p].y * ROOM_ROWS + y - 1;
    if (!m || y < 1 || y > ROOM_ROWS) return 0;
    const int c = m->chip[0][Y * m->w + X] - (m->ph - 16);
    *attr = M9_AIR;
    if (c >= 0 && c < 16) { *chip = s_spwas[c]; return -1; }
    if (X >= SP_PILX && X < SP_PILX + 2 && Y >= SP_PILY && Y < SP_PILY + 4) { *chip = s_sppil[Y - SP_PILY][X - SP_PILX]; return M10_SW_EXIT; }
    return 0;
}
#endif
#ifdef E7_CHANGES
    [1] = sp_change7,
#endif
#ifdef E7_CODE_OWN
/* ---- the coils ------------------------------------------------------------------
 * (TCoil1 $4AAF44, TCoil2 $4AB220.) Where he touches one is read in the map (sp_dress7), at the points the demake tries ($460708): his feet, his head, his
 * sides. A touched one moves for 39 frames as a sprite; as long its cell shows what is behind it. ram7: 0-31 those that move, four bytes each
 * (its page + 1, 0 none; its cell; the frames), 32-38 sp_mark7's, 40 the pillar is away; a player's own, 48: how hard a coil pushes him, 1/8 px, one less a frame, 49: sp_launch7's speed until
 * he is off. */
enum { SP7 = MM6X_X9_MM7 + 1, SPR_NCOIL = 8, SPR_AT = 32, SPR_FILL = 38, SPR_PILLAR = 40, SPR_BOSS = 41, SPO_PUSH = OWN7, SPO_OFF };
enum { SP_UP = 1, SP_DOWN, SP_RIGHT, SP_LEFT, SP_COIL_T = 39 };
typedef struct { int x, y, air, slide, v; } SpHim7;      /* v: his speed, + down, 1/256 px */
static int sp_him7(SpHim7 *h)                            /* 0: none of this touches him now */
{
    const int st = R(0x94);                              /* (3 slides, 4 on a ladder, 7 in the air) */
    if (!pl_alive() || R(O_TYPE) == 3 || st == 4 || R(0x58) || R(O_YPAGE) || mm6_controls_hurt()) return 0;
    en_player_pos(&h->x, &h->y);
    h->air = st == 7; h->slide = st == 3; h->v = (int16_t)(R(O_VX) << 8 | R(O_VXSUB));
    return 1;
}
/* off with speed v (1/16 px a frame, + down; one gravity less than there: MM6 adds it before the move). The 11 is a digit with which letting go of A does not cut the rise short (swim7_1); MM6 leaves the ground
 * with a digit of its own (38:80EA), so sp_touch7 puts the speed right a frame later. */
static void sp_speed7(int u) { W(O_VX, (uint8_t)(u >> 8)); W(O_VXSUB, (uint8_t)u); }
static void sp_launch7(int v) { W(0x94, 7); sp_speed7(v * 16 + 11); ram7()[SPO_OFF] = (uint8_t)v; }
/* each player, with his own part of ram7 there (as `each` has it): for what throws him from an object's code */
#define SP_EACH7 MM6_EACH_PLAYER for (int in_ = (own_swap7(), 1); in_; in_ = (own_swap7(), 0))
static int sp_solid7(int k, int x, int y) { const int t = en_tile(k, x, y); return en_solid(t) || t == 15; }
static int sp_coil_at7(int x, int y)                     /* which way the coil at that place pushes, 0: there is none */
{
    int gx, gy;
    const Rm7Map *m = mm6_rm7_map(1);
    if (!m || x < 0 || y < 16 || y >= 240 || !mm6x9_grid(SP7, x >> 8, &gx, &gy)) return 0;
    const int c = m->chip[0][(gy * 14 + (y >> 4) - 1) * m->w + gx * 16 + (x >> 4 & 15)] - (m->ph - 16);
    return c >= 0 && c < 16 ? c / 4 + 1 : 0;
}
static int sp_coil_look7(int x, int y) { mm6_tall_at(&x, &y); return sp_coil_at7(x, y); }
static void sp_coil_cell7(const uint8_t *c, int rest)    /* its cell in the background: at rest, or without it */
{
    uint8_t t[4], pal = 0;
    const int p = c[0] - 1, x = c[1] & 15, y = c[1] >> 4;
    if (rest) { if (mm6x9_cell(SP7, p, x, y, t, &pal) < 0) return; }
    else { const int v = mm6x7_bare(SP7, p, x, y, t); if (v < 0) return; pal = (uint8_t)v; }
    if (mm6_tall_on()) { int wx = p * 256 + x * 16, wy = y * 16; mm6_tall_from(&wx, &wy); en_put_cell(wx, wy, t, pal); }
    else en_put_cell(p * 256 + x * 16, y * 16, t, pal);
}
static void sp_coil_go7(int k, int x, int y, int dir)    /* the coil at (x, y) begins to move */
{
    static const int8_t at[4][2] = {{8, 0}, {8, 16}, {16, 8}, {0, 8}};
    const int wx = x, wy = y;
    mm6_tall_at(&x, &y);
    const uint8_t p = (uint8_t)((x >> 8) + 1), cell = (uint8_t)((y & 0xF0) | (x >> 4 & 15));
    uint8_t *m = ram7();
    int i = 0;
    while (i < SPR_NCOIL && !(m[i * 4] == p && m[i * 4 + 1] == cell)) ++i;
    if (i < SPR_NCOIL) { m[i * 4 + 2] = 0; return; }
    for (i = 0; i < SPR_NCOIL && m[i * 4]; ++i) {}
    const int s = i < SPR_NCOIL ? en_spawn(k, T_SP_COIL7, (wx & ~15) + at[dir - 1][0], (wy & ~15) + at[dir - 1][1], 0) : -1;
    if (s < 0) return;                                   /* (it stays at rest to the eye) */
    W(O_PHASE + s, 1); W(O_AUX + s, i);
    m[i * 4] = p; m[i * 4 + 1] = cell; m[i * 4 + 2] = 0;
}
static void sp_ai_coil7(Obj *o)
{
    static const uint8_t f[9] = {1, 2, 3, 1, 4, 1, 0, 1, 0}, end[9] = {3, 8, 11, 14, 19, 24, 29, 34, SP_COIL_T};
    const uint8_t *c = ram7() + (o->aux & 63) * 4;
    const int dir = o->phase == 1 && o->aux < SPR_NCOIL && c[0] ? sp_coil_at7((c[0] - 1) * 256 + (c[1] & 15) * 16, c[1] & 0xF0) : 0;
    int i = 0;
    harmless(o); o->right = 0;
    if (!dir) { o->fate = 2; o->hidden = 1; return; }    /* (one of the stage's list: there only for its pictures' tiles) */
    while (i < 8 && c[2] >= end[i]) ++i;
    en_hold(o, dir == SP_UP ? f[i] : dir == SP_DOWN ? 5 + f[i] : 10 + 2 * f[i] + (dir == SP_LEFT));
}
static void sp_coils7(int k)                             /* once a frame */
{
    uint8_t *m = ram7();
    const M4Layout *L = mm6x9_layout(SP7);
    if (R(0x58)) return;
    for (int i = 0; L && i < SPR_NCOIL; ++i) {
        uint8_t *c = m + i * 4;
        if (!c[0]) continue;
        if (L->section[c[0] - 1] != L->section[R(0x57) < L->pages ? R(0x57) : 0] && !mm6_tall_same(SP7, c[0] - 1, R(0x57))) { c[0] = 0; continue; }   /* (another room: MM6 draws it anew) */
        if (++c[2] >= SP_COIL_T) { sp_coil_cell7(c, 1); c[0] = 0; } else sp_coil_cell7(c, 0);
    }
    (void)k;
}
static int sp_held7(int k);                              /* mm6_b7_spring.h */
static void sp_touch7(int k)                             /* one player's frame, after MM6 has moved him */
{
    uint8_t *own = ram7() + SPO_PUSH;
    SpHim7 h;
    int push = (int8_t)*own, dir = 0;
    if (sp_held7(k)) { own[0] = own[1] = 0; return; }
    const int off = (int8_t)own[1];
    if (off && !pl_alive()) own[1] = 0;
    else if (off && (R(O_VX) << 8 | R(O_VXSUB)) != ((off * 16 + 11) & 0xFFFF)) { own[1] = 0; if (R(0x94) == 7) sp_speed7(off * 16 + 11 + 0x40); }
    if (!sp_him7(&h)) { *own = 0; return; }
    if (push) {
        if (abs(push) >= 32 && h.air) { const int v = h.v - 0x40; W(O_VX, (uint8_t)(v >> 8)); W(O_VXSUB, (uint8_t)v); }   /* ($48FB01: as long it holds him up) */
        en_push_player(k, push * 32); push -= push > 0 ? 1 : -1;
        en_player_pos(&h.x, &h.y);
    }
    if (duel7()) { *own = (uint8_t)push; return; }       /* (Wily 4: no coils in the walls) */
    static const int8_t ys[3][3] = {{-10, 1, 11}, {-16, -4, 5}, {-4, 3, 11}};
    const int8_t *y3 = ys[h.air ? 1 : h.slide ? 2 : 0];
    for (int i = 0; i < 3 && !dir; ++i) {                /* its sides ($4AB2E0, $4AB224) */
        const int xl = h.x - 9, xr = h.x + 8, y = h.y + y3[i];   /* (as near as MM6 lets him to a wall) */
        if (push <= 0 && sp_coil_look7(xl, y) == SP_RIGHT) { dir = SP_RIGHT; sp_coil_go7(k, xl, y, dir); }
        else if (push >= 0 && sp_coil_look7(xr, y) == SP_LEFT) { dir = SP_LEFT; sp_coil_go7(k, xr, y, dir); }
    }
    if (dir) {
        const int a = mm6_coop_held() & 0x80;
        push = dir == SP_RIGHT ? 40 : -40;
        if (h.slide) W(0x94, 0);
        if (a || h.air) sp_launch7(a ? -60 : 52);
        SFX7(coil1, 0x3B);
        *own = (uint8_t)push;
        return;
    }
    *own = (uint8_t)push;
    const int foot = h.y + (h.air ? 6 : 12), head = h.y - (h.air ? 17 : h.slide ? 5 : 11);
    for (int i = 0; i < 2; ++i) if ((!h.air || h.v <= 0) && sp_coil_look7(h.x - 6 + 11 * i, head) == SP_DOWN) { dir = SP_DOWN; sp_coil_go7(k, h.x - 6 + 11 * i, head, dir); }
    if (dir) { sp_launch7(76); SFX7(coil1, 0x3B); return; }   /* ($4AAF50) */
    for (int i = 0; i < 2; ++i) if ((!h.air || h.v >= 0) && sp_coil_look7(h.x - 6 + 11 * i, foot) == SP_UP) { dir = SP_UP; sp_coil_go7(k, h.x - 6 + 11 * i, foot, dir); }
    if (!dir) return;
    /* ($4AAFCC: from 5 px down in the coil with 20/4 or, A held, 30/4: 47 and 111 px over its top. The cell is wall, here he starts on it) */
    sp_launch7(mm6_coop_held() & 0x80 ? -122 : -81);
    SFX7(coil1, 0x3B);
}
/* the big room (pages 17-29) and the tall one (5-7) go on upwards without a ladder: with the coils' help */
static int sp_up7(int s) { const int p = R(O_XPAGE); (void)s; return p == 6 || p == 7 || (p >= 17 && p <= 25); }
/* MM6 changes rooms up and down with the picture at a page's edge, and to the page that the object on the screen tells. In the big room he goes at any place: the pages
 * are his own, taken from the frame before (32: the picture's page, its x; each player's page + 1, his x), and the picture goes on between the two it is between (3E:D7AF,
 * D7EC, D829, D86E, which then add or take 1). After it the list of the stage's things (3A:8120) goes on from the picture's left edge, moving right: MM6 has it go on from a
 * page's edge, and with the picture between two pages nothing of what stands in it would come, the next ways up and down among it (38: 1 a change begins, 2 it runs, 3 it is over). */
/* MM6 shows the two pages one over the other while rooms change across ($A000 = 1), side by side while they change up and down (0), and fills only the first: with the
 * picture between two pages the second shows too, so it is kept the same as the first, which is what stands there in the end. */
static void sp_twin7(void)
{
    size_t len;
    const uint8_t *c = cyc_ppu_ciram(&len);
    if (c && len >= 0x800 && R(0x56)) cyc_mod_ciram_upload(0x400, c, 0x400);
}
static void sp_mark7(void)
{
    uint8_t *m = ram7() + SPR_AT, *f = ram7() + SPR_FILL;
    m[0] = R(0x57); m[1] = R(0x56);
    MM6_EACH_PLAYER { const int i = 2 + 2 * (mm6_coop_seat() & 1); m[i] = (uint8_t)(R(O_XPAGE) + 1); m[i + 1] = R(O_X); }
    if (*f == 1 && R(0x58)) *f = 2;
    if (*f == 1 || *f == 2) sp_twin7();
    if (*f < 2 || R(0x58)) return;
    if (*f == 2) { *f = 3; return; }                     /* (the change's last frame: he still moves, and the picture with him) */
    *f = 0;
    const int left = (R(0x57) << 8 | R(0x56)) + 8, i = mm6_crossover_list_from(mm6_crossover_current(), left >> 8, left & 255);
    if (i >= 0) { W(0x0649, i); W(0x064A, i); W(0x70, 1); }
}
/* The camera at the left end of a row of the big room. MM6 stops there when the last scroll object that came into the picture says so ($71); with more of them in this room (build_layout)
 * that is not always the row's first: the camera 36 px into the row and back again, and it went on to the page with the number before, the right end of another row. He fell out of that
 * picture and died (F9 report 18ff65). So it never goes further than the row's first page; on page 27 page 26 is beside it only at the room's top (mm6_tall_held). Stage7.cam's number */
static int sp_cam7(int s)
{
    const int p = R(0x57), at = R(0x56), x = R(O_X), by = (uint8_t)(R(0x9F) - x);   /* (38:8C09: so far to the left since the last time, 8 px at most, when he is left of the middle) */
    const M4Layout *L = mm6x9_layout(s);
    if (!L || p < 17 || p > 29 || R(0x58) || R(0x59) || !by || by >= 128 || (uint8_t)(x - at) >= 128) return 0;
    if (L->section[p - 1] == L->section[p] && !(p == 27 && mm6_tall_on() && !mm6_tall_end(1))) return 0;
    return (by > 8 ? 8 : by) <= at ? 0 : -1 - at;
}
static int sp_room7(uint16_t a)
{
    const int k = mm6_crossover_current();
    if (cyc_mod_isolated() || k < 0 || mm6x_x9_stage(k) != SP7) return 0;
    const uint8_t *m = ram7() + SPR_AT, *w = m + 2 + 2 * (mm6_coop_seat() & 1);
    const M4Layout *L = mm6x9_layout(SP7);
    const int p = w[0] - 1 + (R(O_X) - w[1] < -128) - (R(O_X) - w[1] > 128), c = m[0] + (R(0x56) - m[1] < -128) - (R(0x56) - m[1] > 128);
    const int step = a == 0xD7AF || a == 0xD829 ? 1 : -1;
    int gx, gy, q;
    if (!L || p < 17 || p > 29 || !mm6x9_grid(SP7, p, &gx, &gy) || (q = mm6x9_page_of(SP7, gx, gy + (a >= 0xD829 ? -1 : 1))) < 0) return 0;
    int cam = q + c - p;
    if (cam < 0 || cam >= L->pages || L->section[cam] != L->section[q]) { cam = q; W(0x56, 0); W(0xF7, 0); }
    W(O_XPAGE, q - step); W(0x57, cam - step); ram7()[SPR_FILL] = 1;
    mm6_crossover_part(cam);
    sp_twin7();
    return 0;
}
__attribute__((constructor)) static void sp_register7(void)
{
    static const struct { const char *id; uint16_t addr; } h[] = {
        {"mm6.mm7.room-down-next", 0xD7AF}, {"mm6.mm7.room-down-back", 0xD7EC}, {"mm6.mm7.room-up-next", 0xD829}, {"mm6.mm7.room-up-back", 0xD86E}};
    for (int i = 0; i < 4; ++i)
        if (!nes_mod_register_function_entry_plugin(h[i].id, h[i].addr, sp_room7) || !nes_mod_set_function_hook_enabled(h[i].id, 1))
            fprintf(stderr, "[mm7] hook %s not registered\n", h[i].id);
}
/* spring_stg1 runs in rooms 0-2, 10 and 11, spring_stg2 in room 3 ($4D8FB5, $4D1988) */
static int sp_glow7(int s, int n, int page, unsigned t) { (void)s; (void)t; return (n ? page >= 8 && page <= 10 : page <= 7 || page >= 32) ? -2 : -1; }

/* ---- the enemies ----------------------------------------------------------------
 * phase: the step of the demake's picture list + 1, timer: the frames of that step. */
/* The coil that hops (TCoiln $4AB4DC): sits 10 frames, then hops at 1 1/2 px a frame, 84 px and 50 px high by turns; walls turn it round. aux: its hops */
static void sp_ai_coiln7(Obj *o)
{
    static const uint8_t f[11] = {0, 1, 2, 3, 4, 5, 4, 6, 7, 8, 9}, t[11] = {10, 3, 3, 3, 3, 3, 0, 3, 0, 3, 3};
    if (!o->phase) { o->phase = 1; o->timer = 0; o->aux = 0; o->vy = 0; en_face_player(o); }
    box(o, 1, 2, 14, 40);
    if (en_take_hits(o) == 2) return;
    int step = o->phase - 1;
    if (!step) {
        if (o->timer == 5 && !(o->aux & 1)) en_face_player(o);
        if (o->timer == 9) { SFX7(coil1, 0x3B); o->aux = (o->aux + 1) & 1; }
    } else if (f[step] < 8) {
        const int d = o->right ? 6 : -7;
        o->x += o->right ? 0x180 : -0x180;
        if (solid7(o, d, -13) || solid7(o, d, 3) || solid7(o, d, 17)) { o->x = (((px(o->x) + d) & ~15) + (o->right ? -6 : 23)) * 256; o->right = !o->right; }
        o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
        if (!o->vy) { step = 7; o->timer = 0; }
        else if (o->vy > 0 && (solid7(o, -6, 19) || solid7(o, 5, 19))) { o->y = (((px(o->y) + 19) & ~15) - 19) * 256; o->vy = o->aux ? -26 * 64 : -20 * 64; step = 9; o->timer = 0; }
        else if (o->vy < 0 && (solid7(o, -6, -28) || solid7(o, 5, -28))) { step = 7; o->timer = 0; o->y = (((px(o->y) - 28) & ~15) + 44) * 256; o->vy = -o->vy; SFX7(coil1, 0x3B); }
    }
    en_hold(o, f[step]);
    if (t[step] && ++o->timer >= t[step]) { o->timer = 0; step = step == 10 ? 0 : step + 1; }
    o->phase = step + 1;
}
/* The springy block (TByonBlock $4ACA24): throws him up, or down when he comes from below. Nothing hurts it. timer: 1-30 thrown up, 31-60 down */
static void sp_ai_byon7(Obj *o)
{
    static const uint8_t f[10] = {1, 2, 3, 4, 5, 3, 1, 2, 1, 3};
    harmless(o); o->right = 0;
    SP_EACH7 {
        SpHim7 h;
        if (!sp_him7(&h)) continue;
        const int dx = h.x - px(o->x), foot = h.y + (h.air ? 6 : 12) - px(o->y), head = h.y - (h.air ? 17 : h.slide ? 5 : 11) - px(o->y);
        if (dx < -29 || dx > 29) continue;               /* (his points 6 px left and 5 right of his middle in its 48 px) */
        if (head >= -8 && head < 8 && (!h.air || h.v <= 0)) { sp_launch7(76); o->timer = 31; SFX7(coil1, 0x3B); }
        else if (foot >= -8 && foot < 8 && (!h.air || h.v >= 0)) { sp_launch7(mm6_coop_held() & 0x80 ? -124 : -84); o->timer = 1; SFX7(coil1, 0x3B); }
    }
    en_hold(o, !o->timer ? 0 : f[(o->timer - 1) % 30 / 3] + (o->timer > 30 ? 6 : 0));
    if (o->timer && ++o->timer == 31) o->timer = 0;
    if (o->timer > 60) o->timer = 0;
}
/* The block with the glove (TPBlock $4AD36C): solid, rests 180 frames, shakes, and strikes 56 px far the way it looks (2 bars). Whoever stood on it at rest
 * and leaves it, falling or jumping, turns it a quarter. The one with ",true" pushes the pillar out of the way when it strikes left ($4AD5A6).
 * phase: the step + 1; aux: bits 0-1 its way (0 up, 1 down, 2 right, 3 left), 2 and 3 which player stood on it, 4 ",true". Children: the glove (its hitbox), and
 * the pillar's four parts. */
enum { SPB_GLOVE = 0x90, SPB_PILLAR };
static void sp_ai_pblock7(Obj *o)
{
    static const uint8_t f[23] = {0, 1, 2, 0, 1, 2, 0, 1, 3, 0, 4, 5, 6, 7, 8, 9, 7, 8, 9, 7, 6, 5, 4}, t[23] = {0, 5, 5, 5, 5, 5, 5, 5, 5, 5, 3, 3, 3, 3, 5, 5, 5, 5, 30, 5, 5, 5, 5};
    static const uint8_t reach[10] = {0, 0, 0, 0, 0, 5, 24, 41, 57, 57};
    static const uint8_t cw[4] = {2, 3, 1, 0}, ccw[4] = {3, 2, 0, 1};
    if (o->phase == SPB_PILLAR) {
        harmless(o); o->right = 0; en_hold(o, run7(T_SP_PBLOCK7, "stg_spring"));
        o->x -= 4 * 256;
        if (px(o->x) < CAM_X - 24 || ++o->timer > 100) { o->fate = 2; o->hidden = 1; }
        return;
    }
    if (o->phase == SPB_GLOVE) {
        const int up = o->aux, step = R(O_PHASE + up) - 1;
        o->hidden = 1; o->right = 0;
        if (en_slot_kind(up) != T_SP_PBLOCK7 || step < 11 || step > 21) { o->fate = 2; return; }
        const int way = R(O_AUX + up) & 3, l = reach[f[step]], d = 11 + l / 2;
        o->x = en_get_x(up) + (way == 2 ? d : way == 3 ? -d : 0) * 256; o->y = en_get_y(up) + (way == 1 ? d : way == 0 ? -d : 0) * 256;
        box(o, 6, 2, way < 2 ? 16 : l, way < 2 ? l : 16);
        W(O_INBOX + o->slot, 0);
        return;
    }
    if (!o->phase) {
        const int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        o->aux = ((param(o, i) & 7) - 1) | (param(o, i) & 8) << 1; o->phase = 1; o->timer = 0;
    }
    int step = o->phase - 1, way = o->aux & 3;
    solid_box(o, 0x50, 24, 24);
    W(O_INBOX + o->slot, 0);
    if (step) o->aux &= ~12;
    MM6_EACH_PLAYER {
        SpHim7 h;
        const int bit = 4 << (mm6_coop_seat() & 1);
        if (step || !sp_him7(&h)) continue;
        if (!h.air) { if (abs(h.x - px(o->x)) <= 19 && abs(h.y + 24 - px(o->y)) <= 3) o->aux |= bit; continue; }
        if (!(o->aux & bit)) continue;
        const int right = (R(O_FLAGS) & 0x40) != 0, turn = h.v < 0 ? !right : right;   /* ($4AD3C9: falling the way he looks, jumping the other) */
        step = turn == (way == 0 || way == 2) ? 30 : 32;
        o->timer = 0; o->aux &= ~12; SFX7(etyakuti, 0x26);
    }
    if (step >= 30) {
        if (o->timer == 6) { way = (step == 30) == (way == 0 || way == 2) ? cw[way] : ccw[way]; o->aux = (o->aux & ~3) | way; step = 0; o->timer = 0; }
        else ++o->timer;
    } else if (!step) { if (++o->timer >= 180) { o->timer = 0; step = 1; } }
    else {
        if (step == 11 && !o->timer) { const int s = child(o, px(o->x), px(o->y), 0, SPB_GLOVE); if (s >= 0) W(O_AUX + s, o->slot); }
        if (step == 12 && o->timer == 1) SFX7(byon, 0x3B);
        if (o->aux & 16 && way == 3 && step == 13 && !o->timer && !ram7()[SPR_PILLAR]) {
            ram7()[SPR_PILLAR] = 1; mm6_crossover_switch_group(o->stage, M10_SW_EXIT); SFX7(eq, 0x26);
            int x = px(o->x), y = px(o->y);
            mm6_tall_at(&x, &y);
            for (int i = 0; i < 4; ++i) { int px_ = (x & ~255) + 16, py = 48 + 8 + 16 * i; mm6_tall_from(&px_, &py); child(o, px_, py, 0, SPB_PILLAR); }
        }
    }
    en_hold(o, (way < 2 ? 12 : 0) + (step >= 30 ? 10 + (step > 30) : f[step]));
    o->right = way != 3; o->up = way == 1;
    if (step && step < 30 && ++o->timer >= t[step]) { o->timer = 0; step = step == 22 ? 0 : step + 1; }
    o->phase = step + 1;
}
/* The toy that somersaults along the floor or the ceiling (TTomDaddy $4ABB40): over its hands and feet, 32 px a round; it turns at walls and edges, climbs down
 * steps of 32 px, and one on the ceiling lets go over him. Its picture is 64 x 80, its box another in each (table $4AC734): the object's
 * place is the middle of that box, sp_tom_mid7 says where that is in the picture. aux: 1 on the ceiling. */
static const uint8_t k_sp_tombox7[13][4] = {{0, 22, 47, 47}, {24, 8, 47, 47}, {32, 8, 47, 47}, {0, 0, 15, 47}, {0, 8, 35, 47}, {0, 24, 47, 47}, {1, 22, 47, 62}, {1, 21, 47, 72},
    {32, 16, 47, 79}, {32, 32, 47, 79}, {32, 0, 47, 39}, {32, 0, 47, 61}, {32, 0, 47, 79}};
static const uint8_t k_sp_tomcase7[40] = {0, 0, 1, 1, 2, 2, 2, 2, 3, 4, 5, 5, 5, 4, 4, 4, 6, 7, 7, 7, 8, 8, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 10, 10, 10, 10, 10, 10, 11, 12};
static void sp_tom_mid7(int f, int right, int over, int *x, int *y)
{
    const uint8_t *b = k_sp_tombox7[k_sp_tomcase7[f]];
    *x = (b[0] + b[2] + 1) / 2; *y = (b[1] + b[3] + 1) / 2;
    if (!right) *x = 64 - *x;
    if (over) *y = 80 - *y;
}
enum { SPT_TURN = 20, SPT_DOWN = 32, SPT_CLIMB = 40, SPT_DROP = 49, SPT_FALL = 62 };
static void sp_ai_tom7(Obj *o)
{
    static const int8_t f[63] = {8, 9, 10, 11, 12, 11, -10, -1, -1, 0, 1, 2, 3, 4, 5, 6, 5, 4, -1, -1, 9, 13, 14, 13, 9, 13, 14, 13, 9, 15, -1, -1,
        16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 25, -1, -1, 32, 33, 34, 33, 32, 33, 34, 33, 32, 35, 36, 37, 38, 39};
    int mx, my, x, y, step = o->phase - 1, over = o->aux & 1;
    if (!o->phase) {
        const int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        x = px(o->x) - 24; y = px(o->y) - 35; over = param(o, i) & 1;
        if (over) y -= 32;
        o->right = player_x() - 16 >= x;
        if (!o->right) x -= 48;
        o->aux = over; o->timer = 0; o->vy = 0; step = 0;
    } else {
        /* the place is the middle of the picture shown last: the next one only after that (it was the next one's, so he never got on, and rose 4 px a round:
         * F9 report da2ef4) */
        sp_tom_mid7(f[step], o->right, over, &mx, &my); x = px(o->x) - mx; y = px(o->y) - my;
        if (step != SPT_FALL && ++o->timer >= (step == SPT_TURN || step == SPT_TURN + 9 ? 30 : 4)) { o->timer = 0; ++step; if (step < 63 && f[step] == -10) step = 9; }
    }
    if (o->phase) {
        const uint8_t *b = k_sp_tombox7[k_sp_tomcase7[f[step]]];
        box(o, 1, 4, b[2] - b[0] + 1, b[3] - b[1] + 1);
        if (en_take_hits(o) == 2) return;
    } else harmless(o);
#define SPT_OPEN(dx, dy) !SPT_SOLID(dx, dy)
#define SPT_SOLID(dx, dy) sp_solid7(o->stage, x + (dx), y + (over ? 79 - (dy) : (dy)))
    const int t = f[step] < 0 ? 1 : step == SPT_TURN || step == SPT_TURN + 9 ? 30 : step == SPT_FALL ? 0 : 4, last = o->timer == t - 1, ahead = o->right ? 35 : 28;
    if (step == 1 && last && (SPT_SOLID(ahead, 16) || SPT_SOLID(ahead, 40) || (SPT_OPEN(ahead, 60) && (SPT_SOLID(ahead, 70) || SPT_OPEN(ahead, 88))))) { step = SPT_TURN; o->timer = 0; }
    else if (step == 2 && last && SPT_OPEN(ahead, 60) && SPT_OPEN(ahead, 70) && SPT_SOLID(ahead, 88)) { step = SPT_DOWN; o->timer = 0; }
    else if ((step == 3 || step == 34) && !o->timer) { SFX7(etyakuti, 0x26); }
    else if (step == SPT_TURN + 9 && last) { step = 12; o->timer = 0; x += o->right ? -16 : 16; o->right = !o->right; }
    else if (step == 17 && last) { step = 0; o->timer = 0; x += o->right ? 32 : -32; }
    else if (step == 46 && last) { step = 13; o->timer = 0; y += over ? -32 : 32; }
    else if (step == 13 && last && over && !sp_solid7(o->stage, x + (o->right ? 40 : 24), y + 111) && pl_alive() && abs(player_x() - (x + (o->right ? 40 : 24))) <= 16) {
        step = SPT_DROP; o->timer = 0; y += 32; over = 0; o->vy = 0;
    } else if (step == SPT_FALL - 1 && o->timer == 1) SFX7(byon, 0x3B);
    if (step == SPT_FALL) {                              /* (vy: 1/256 px; aux bits 1-7: the part of a px it has fallen) */
        int part = (o->aux & 0xFE) + o->vy;
        if (o->vy < 28 * 64) o->vy += 64;
        y += part >> 8; o->aux = part & 0xFE;
        if (sp_solid7(o->stage, x + (o->right ? 40 : 24), y + 80)) { y = ((y + 80) & ~15) - 80; o->vy = 0; step = 37; o->timer = 0; o->aux = 0; }
        else if (y > (mm6_tall_on() ? 288 : 240)) { o->fate = 2; o->hidden = 1; return; }
    }
    o->aux = (o->aux & 0xFE) | over;
    sp_tom_mid7(f[step], o->right, over, &mx, &my);
    o->x = (x + mx) * 256; o->y = (y + my) * 256; o->up = over;
    en_hold(o, f[step]);
    { const uint8_t *b = k_sp_tombox7[k_sp_tomcase7[f[step]]]; box(o, 1, 4, b[2] - b[0] + 1, b[3] - b[1] + 1); }
    o->phase = step + 1;
#undef SPT_OPEN
#undef SPT_SOLID
}
/* The Energy Balancer (TEB $45F0BC) in the room at the side: MM6's own, as the shop sells it. It is not there for one who has it. */
static void sp_ai_eb7(Obj *o)
{
    harmless(o); o->right = 0;
    if (mm6_shop_has(MM6_SHOP_BALANCER)) { o->fate = 2; o->hidden = 1; return; }
    en_hold(o, R(0xF3) / 10 & 1);
    MM6_EACH_PLAYER if (pl_alive() && touches_player(o, 16, 16)) { mm6_shop_give(MM6_SHOP_BALANCER); SFX7(oneup, 0x2D); o->fate = 2; o->hidden = 1; }
}
#include "mm6_b7_spring.h"
static void sp_tick7(int k, int s)
{
    (void)s;
    if (mm6_coop_leading()) return;
    sp_mark7();
    sp_coils7(k);
}
static void sp_each7(int k, int s) { (void)s; sp_touch7(k); }
#endif
#ifdef E7_STAGES
    [1] = {.tick = sp_tick7, .each = sp_each7, .up = sp_up7, .cam = sp_cam7, .glow = sp_glow7, .draw = sp_draw7, .intro = sp_intro7, .duel1 = sp_each7},
#endif
