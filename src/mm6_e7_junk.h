/* [MM7] Junk Man's stage (junk), from Rockman 7 FC: its enemies, its rooms' machinery and Junk Man. Sections as mm6_e7.h's, read with them
 * (mm6_e7_all.h). What the demake's program does and where: tools/crossover/mm7/STAGE_junk.md. */
#ifdef E7_ENUM
       T_JK_METR7, T_JK_METH7, T_JK_ROACH7, T_JK_NEST7, T_JK_NESTA7, T_JK_SCRAP7, T_JK_STONE7, T_JK_DCA7, T_JK_DCC7, T_JK_DCF7, T_JK_PROPA7, T_JK_GABY7,
       T_JK_LIFT7, T_JK_DYN7, T_JK_MAG7, T_JK_CRUSH7, T_JK_CRUSHA7, T_JK_RIDE7, T_JK_JUNK7, T_JK_DUST7,
#endif
#ifdef E7_MASTERS                                        /* (he comes by jb_intro7; here is what is left: his pose) */
    {MM6X_X9_MM7 + 5, T_JK_JUNK7, 72, 15, {0}, {0}, {0}, {0}, {0}, 0, 5, {{0, 1}, {0, 10}, {1, 12}, {2, 1}, {3, 1}}},
#endif
#ifdef E7_MATES
    {MM6X_X9_MM7 + 5, T_JK_DUST7},
#endif
#ifdef E7_ROWS
    /* (from 0x19000 on: the 16 numbers of a stage are not enough) */
    {M7(0x9000u), T_JK_METR7, 18, 20, 0, "MM7 running Met", 1, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x9100u), T_JK_METH7, 17, 16, 0, "MM7 flying Met", 1, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x9200u), T_JK_ROACH7, 24, 10, 0, "MM7 roach", 1, 2, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x9300u), T_JK_NEST7, 30, 26, 0, "MM7 roaches' nest", 4, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x9400u), T_JK_NESTA7, 30, 26, 0, "MM7 roaches' nest (green)", 4, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x9500u), T_JK_SCRAP7, 24, 22, 0, "MM7 scrap over the lava", 1, 0, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x9600u), T_JK_STONE7, 16, 16, 0, "MM7 lava turned to stone", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x19000u), T_JK_DCA7, 18, 17, 0, "MM7 ceiling cannon (blue)", 2, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x19100u), T_JK_DCC7, 18, 17, 0, "MM7 ceiling cannon (purple)", 2, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x19200u), T_JK_DCF7, 18, 17, 0, "MM7 ceiling cannon (cyan)", 2, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x19300u), T_JK_PROPA7, 20, 24, 0, "MM7 propeller bomber (yellow)", 2, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x19400u), T_JK_GABY7, 16, 12, 0, "MM7 spinning spike (the shaft's)", 1, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x9700u), T_JK_LIFT7, 32, 28, 0, "MM7 shaft lift", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x9800u), T_JK_DYN7, 30, 24, 0, "MM7 dynamo", 0x7F, 0, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x9900u), T_JK_MAG7, 22, 28, 0, "MM7 crane magnet", 1, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x9A00u), T_JK_CRUSH7, 20, 16, 0, "MM7 scrap snake", 8, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x9B00u), T_JK_CRUSHA7, 20, 16, 0, "MM7 scrap snake (violet)", 8, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x9C00u), T_JK_RIDE7, 24, 11, 0, "MM7 propeller ride", 1, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x9D00u), T_JK_JUNK7, 20, 38, 0, "Junk Man", 28, 4, -15, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x9E00u), T_JK_DUST7, 16, 16, 0, "MM7 Junk Man's scrap", 36, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
#endif
#ifdef E7_CASES
    case T_JK_METR7: return ai_jk_metr7;
    case T_JK_METH7: return ai_jk_meth7;
    case T_JK_ROACH7: return ai_jk_roach7;
    case T_JK_NEST7: case T_JK_NESTA7: return ai_jk_nest7;
    case T_JK_SCRAP7: return ai_jk_scrap7;
    case T_JK_STONE7: return ai_jk_stone7;
    case T_JK_DCA7: case T_JK_DCC7: case T_JK_DCF7: return ai_dcanon7;
    case T_JK_PROPA7: return ai_prop7;
    case T_JK_GABY7: return ai_jk_gaby7;
    case T_JK_LIFT7: return ai_jk_lift7;
    case T_JK_DYN7: return ai_jk_dyn7;
    case T_JK_MAG7: return ai_jk_mag7;
    case T_JK_CRUSH7: case T_JK_CRUSHA7: return ai_jk_crush7;
    case T_JK_RIDE7: return ai_jk_ride7;
    case T_JK_JUNK7: return ai_jk_junk7;
    case T_JK_DUST7: return ai_jk_dust7;
#endif
#ifdef E7_PICS
    {T_JK_METR7, "mettoru_run", 32, 32, 0, 8, 16, 22, 1, 4}, {T_JK_METR7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_JK_METH7, "mettoru_heli", 32, 32, 0, 2, 16, 18, 1, 4}, {T_JK_METH7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    /* (its place: the middle of the box it has in that pose) */
    {T_JK_ROACH7, "gokkiro-ti", 32, 32, 0, 5, 16, 27, 1, 10}, {T_JK_ROACH7, "gokkiro-ti", 32, 32, 5, 2, 22, 10, 1, 10}, {T_JK_ROACH7, "gokkiro-ti", 32, 32, 7, 5, 26, 16, 1, 10},
    {T_JK_ROACH7, "gokkiro-ti", 32, 32, 12, 2, 21, 22, 1, 10}, {T_JK_ROACH7, "gokkiro-ti", 32, 32, 14, 3, 16, 17, 1, 10}, {T_JK_ROACH7, "gokkiro-ti", 32, 32, 17, 2, 16, 9, 1, 10},
    {T_JK_NEST7, "gokisu", 32, 32, 0, 3, 16, 18, 0, 12}, {T_JK_NESTA7, "gokisu_a", 32, 32, 0, 3, 16, 18, 0, 12},
    {T_JK_SCRAP7, "junklava", 32, 32, 0, 1, 16, 15, 0, 8}, {T_JK_SCRAP7, "ra_junk_s", 16, 16, 2, 7, 8, 8, 0, 8},
    {T_JK_STONE7, "vlava1", 16, 16, 17, 1, 8, 8, 0, 4},
    {T_JK_DCA7, "dcanon_a", 32, 32, 0, 4, 16, 9, 0, 12}, {T_JK_DCA7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_JK_DCC7, "dcanon_c", 32, 32, 0, 4, 16, 9, 0, 12}, {T_JK_DCC7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_JK_DCF7, "dcanon_f", 32, 32, 0, 4, 16, 9, 0, 12}, {T_JK_DCF7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_JK_PROPA7, "tpropellern_a", 32, 32, 0, 8, 16, 17, 1, 12}, {T_JK_PROPA7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_JK_GABY7, "sgabyoru", 32, 16, 0, 4, 16, 10, 1, 6}, {T_JK_GABY7, "kemuri", 8, 8, 0, 3, 4, 4, 1, 2},
    {T_JK_LIFT7, "lift_small", 32, 32, 0, 4, 16, 19, 0, 4}, {T_JK_LIFT7, "lift_big", 32, 56, 0, 4, 16, 19, 0, 4},
    {T_JK_DYN7, "dynamo", 48, 40, 0, 6, 24, 28, 0, 8},
    {T_JK_MAG7, "magnet", 32, 48, 0, 8, 16, 16, 0, 12}, {T_JK_MAG7, "magnet_dust", 16, 32, 0, 1, 8, 17, 0, 8}, {T_JK_MAG7, "magnet_dust", 16, 16, 1, 1, 8, 7, 0, 8},
    {T_JK_CRUSH7, "dcrasher", 32, 32, 0, 18, 16, 16, 1, 12}, {T_JK_CRUSHA7, "dcrasher_a", 32, 32, 0, 18, 16, 16, 1, 12},
    {T_JK_RIDE7, "propelleride", 32, 32, 0, 6, 16, 16, 0, 12}, {T_JK_RIDE7, "propelleride", 32, 32, 6, 2, 16, 10, 0, 12}, {T_JK_RIDE7, "junklava", 32, 32, 0, 2, 16, 13, 0, 8},
    {T_JK_JUNK7, "junkman", 64, 64, 0, 21, 24, 49, 1, 6}, {T_JK_JUNK7, "damage", 32, 32, 0, 1, 16, 16, 0, 8},
    {T_JK_DUST7, "junk_dust1", 48, 48, 0, 7, 24, 24, 0, 4}, {T_JK_DUST7, "junk_dust2", 16, 16, 0, 9, 8, 8, 0, 4},
#endif
#ifdef E7_COLS
    {T_JK_METR7, {{0x0F, 0x30, 0x27}, {0}}}, {T_JK_METH7, {{0x0F, 0x30, 0x27}, {0}}}, {T_JK_ROACH7, {{0}, {0x0F, 0x06, 0x10}}},
    {T_JK_NEST7, {{0x0F, 0x30, 0x27}, {0x0F, 0x06, 0x10}}}, {T_JK_NESTA7, {{0x0F, 0x29, 0x38}, {0x0F, 0x06, 0x10}}},
    {T_JK_SCRAP7, {{0}, {0x0F, 0x30, 0x33}}}, {T_JK_STONE7, {{0x13, 0x30, 0x33}, {0}}},
    {T_JK_DCA7, {{0x0F, 0x30, 0x26}, {0x0F, 0x30, 0x11}}}, {T_JK_DCC7, {{0x0F, 0x30, 0x23}, {0x0F, 0x30, 0x27}}}, {T_JK_DCF7, {{0x0F, 0x30, 0x26}, {0x0F, 0x30, 0x2C}}},
    {T_JK_PROPA7, {{0x0F, 0x30, 0x27}, {0x0F, 0x06, 0x10}}}, {T_JK_GABY7, {{0x16, 0x26, 0x30}, {0}}},
    {T_JK_LIFT7, {{0x16, 0x26, 0x30}, {0}}}, {T_JK_DYN7, {{0}, {0x10, 0x22, 0x30}}}, {T_JK_MAG7, {{0x0F, 0x30, 0x16}, {0x10, 0x22, 0x30}}},
    {T_JK_CRUSH7, {{0x0F, 0x30, 0x16}, {0x10, 0x22, 0x30}}}, {T_JK_CRUSHA7, {{0x0F, 0x30, 0x16}, {0x0F, 0x30, 0x33}}}, {T_JK_RIDE7, {{0x0F, 0x30, 0x16}, {0x0F, 0x30, 0x33}}},
    {T_JK_JUNK7, {{0x0F, 0x00, 0x30}, {0x0F, 0x30, 0x27}}}, {T_JK_DUST7, {{0x0F, 0x00, 0x30}, {0}}},
#endif
#ifdef E7_HOW
    {T_JK_ROACH7, BIG7}, {T_JK_LIFT7, BIG7}, {T_JK_DYN7, BIG7}, {T_JK_MAG7, BIG7}, {T_JK_CRUSH7, BIG7}, {T_JK_CRUSHA7, BIG7},
    {T_JK_JUNK7, BIG7 | LATE7}, {T_JK_DUST7, BIG7 | LATE7},
#endif
#ifdef E7_AS
    {T_JK_NESTA7, 0x30, 0x38}, {T_JK_SCRAP7, 0x32, 0x33}, {T_JK_SCRAP7, 0x00, 0x33}, {T_JK_GABY7, 0x11, 0x0F}, {T_JK_STONE7, 0x36, 0x30},
#endif
#ifdef E7_PARS
static int jk_par_roach7(const char *a, int room) { (void)room; return (strstr(a, "cgReverse") ? 1 : 0) | (strstr(a, "cdLeft") ? 2 : 0); }
static int jk_par_fall7(const char *a, int room) { (void)a; return room == 4 ? 3 : 4; }   /* (its number in k_jk_lava7) */
static int jk_par_ride7(const char *a, int room) { (void)room; return atoi(a) & 255; }        /* (its way, degrees) */
static int jk_par_mag7(const char *a, int room) { (void)room; return strstr(a, "cdLeft") != NULL; }
#endif
#ifdef E7_SPAWN
    {"mettoru_run", M7(0x9000u), 0, 16, 23, par_left7, 6}, {"gokkiro-ti", M7(0x9200u), 0, 16, 16, jk_par_roach7, 6}, {"gokisu", M7(0x9400u), 2, 16, 18, NULL, 6}, {"gokisu", M7(0x9300u), 0, 16, 18, NULL, 6},
    {"junklava", M7(0x9500u), 0, 16, 15, NULL, 6}, {"vlava1", M7(0x9600u), 0, 24, 8, jk_par_fall7, 6}, {"vlava2", M7(0x9600u), 0, 8, 8, jk_par_fall7, 6},
    {"dcanon", M7(0x19000u), 9, 16, 9, NULL, 6}, {"dcanon", M7(0x19100u), 16, 16, 9, NULL, 6}, {"dcanon", M7(0x19200u), 10, 16, 9, NULL, 6},
    {"tpropellern", M7(0x19300u), 1, 16, 17, NULL, 6}, {"sgabyoru", M7(0x19400u), 0, 16, 10, NULL, 6},
    {"dynamo", M7(0x9800u), 0, 24, 28, NULL, 6}, {"magnet", M7(0x9900u), 0, 16, 16, jk_par_mag7, 6}, {"dcrasher", M7(0x9A00u), 14, 16, 0, NULL, 6}, {"dcrasher", M7(0x9B00u), 15, 16, 0, NULL, 6},   /* (its pit is at the very bottom: placed 16 px over it, or it would be the next page's) */
    {"propelleride", M7(0x9C00u), 0, 16, 16, jk_par_ride7, 6}, {"rj", 0x02060003u, 0, 8, 8, NULL, 6},   /* (the Rush Jet: he has MM6's; big weapon energy) */
#endif
#ifdef E7_MORE
    {5, 5, M7(0x9100u), 128, 128}, {5, 14, M7(0x9100u), 128, 128},   /* (who lets the flying Mets down on the lifts) */
    {5, 18, M7(0x9700u), 128, 128}, {5, 19, M7(0x9700u), 128, 128}, {5, 20, M7(0x9700u), 128, 128}, {5, 21, M7(0x9700u), 128, 128}, {5, 22, M7(0x9700u), 128, 128},   /* (who shows the shaft's lifts) */
#endif
#ifdef E7_CYCLES
    {5, "junk"},
#endif
#if defined E7_TERRAIN || defined E7_CODE_OWN
/* The lava (THLava 49A3C8, TVLava1 49AAD0, TVLava2 49AE98): in the map's empty cells, as the background's (the demake draws it as an enemy): x, y the cell of its
 * left upper end, w and h cells; a fall's column is its right (vert 1) or left one (2, turned round), its foot is broader. It kills; ice makes stone of it. */
static const struct { uint8_t p, vert; int16_t x, y; uint8_t w, h; } k_jk_lava7[] = {
    {7, 0, 97, 111, 3, 1}, {7, 0, 105, 111, 3, 1}, {8, 0, 122, 105, 2, 1}, {8, 1, 115, 105, 2, 7}, {9, 2, 121, 120, 3, 6},
    {10, 0, 128, 125, 4, 1}, {10, 0, 138, 125, 4, 1}, {11, 0, 146, 125, 12, 1},
};
enum { JK_NLAVA7 = sizeof k_jk_lava7 / sizeof k_jk_lava7[0], JK_SW_LAVA7 = 0x60, JK_BREAK7 = 90 };
/* who counts a cell's steps (Tile7.who): the lava's stone + its number, the two lifts' shafts, the chains */
enum { JK_BY_STONE7 = 1, JK_BY_DOWN7 = 20, JK_BY_UP7, JK_BY_CHAIN7 };
/* the lava with cell (x, y), -1 none; *solid: it is stone when it is frozen (the middle of a fall breaks) */
static int jk_lava_at7(int x, int y, int *solid)
{
    for (int i = 0; i < JK_NLAVA7; ++i) {
        const int c = x - k_jk_lava7[i].x, r = y - k_jk_lava7[i].y, h = k_jk_lava7[i].h;
        if (c < 0 || r < 0 || c >= k_jk_lava7[i].w || r >= h) continue;
        if (k_jk_lava7[i].vert && r < h - 1 && c != (k_jk_lava7[i].vert == 1)) return -1;
        *solid = !k_jk_lava7[i].vert || r == h - 1 || (k_jk_lava7[i].vert == 1 && r < 2);
        return i;
    }
    return -1;
}
#endif
#ifdef E7_TERRAIN
static int jk_change7(int p, int x, int y, int *chip, uint16_t *attr)
{
    /* the lifts' shutters (sdShatter: 4D6519) */
    if (y >= 9 && y < 13 && ((x == 15 && (p == 4 || p == 5 || p == 13 || p == 14)) || (x == 0 && (p == 5 || p == 6 || p == 14 || p == 15)))) { *chip = RM7_BACK; *attr = M9_AIR; return M9_SW_SHUT; }
    if (y < 1 || y > 14) return 0;
    int solid = 0;
    const int i = jk_lava_at7(k_route[MM7 + 5].at[p].x * 16 + x, k_route[MM7 + 5].at[p].y * 14 + y - 1, &solid);
    if (i < 0 || k_jk_lava7[i].p != p) return 0;
    *chip = OWN7C; *attr = solid ? 4 : M9_AIR;           /* (4: stone) */
    return JK_SW_LAVA7 + i;
}
/* cell (col, row) of a lava sheet over the map's. Its colours $16, $28, $37 are drawn as the girders' $15, $27, $30 (four palettes are all there is), stone's $36 as $30 */
static void jk_lay7(uint8_t px[16][16], const uint8_t *pic, int W, int col, int row, int turn)
{
    for (int y = 0; y < 16; ++y) for (int x = 0; x < 16; ++x) {
        const uint8_t v = pic[(row * 16 + y) * W + col * 16 + (turn ? 15 - x : x)];
        if (v != 255) px[y][x] = v == 0x16 ? 0x15 : v == 0x28 ? 0x27 : v == 0x37 || v == 0x36 ? 0x30 : v;
    }
}
static int jk_cell7(const Rm7Map *m, int cx, int cy, int turned, uint8_t px[RM7_FRAMES][16][16], uint8_t *by, uint16_t *attr)
{
    int solid = 0, W = 0, H = 0;
    const int i = jk_lava_at7(cx, cy, &solid), at = cy * m->w + cx;
    if (i >= 0) {
        const int vert = k_jk_lava7[i].vert, c = cx - k_jk_lava7[i].x, r = cy - k_jk_lava7[i].y, h = k_jk_lava7[i].h, foot = vert && r == h - 1;
        const uint8_t *pic = mm6_rm7_sheet(vert ? "vlava1" : "hlava", &W, &H);
        const int n = !turned ? 3 : vert ? 2 : 1;
        if (!pic || W < (vert ? 160 : 64) || H < (vert ? 48 : 64)) return 0;
        for (int f = 0; f < n; ++f) {
            const int look = turned ? 3 + f : f;
            mm6_rm7_cell(m, cx, cy, 0, RM7_BOTH, px[f]);
            if (!vert) jk_lay7(px[f], pic, W, c & 3, look, 0);
            else if (foot) jk_lay7(px[f], pic, W, 2 * look + (vert == 1 ? c : !c), 2, vert == 2);
            else if (!turned) jk_lay7(px[f], pic, W, 2 * look + 1, vert == 1 && !r ? 0 : 1, vert == 2);
            else if (!r && vert == 1) jk_lay7(px[f], pic, W, 2 * look + 1, 0, 0);
            else if (r == (vert == 1)) jk_lay7(px[f], pic, W, 2 * look + 1, 1, vert == 2);
        }                                                /* (the rest of a frozen fall: sprites, JK_STONE7) */
        *by = turned && vert ? (uint8_t)(JK_BY_STONE7 + i) : 0;
        *attr = vert && r > 1 && !foot ? M9_AIR : M9_SPIKE;   /* (4: spikes to the demake; the falls' middles: jk_each7) */
        return n;
    }
    if (m->chip[0][at] != RM7_NONE || (m->chip[1][at] != RM7_NONE)) return 0;
    if ((cy / 14 == 7 && (cx / 16 == 4 || cx / 16 == 11))) {   /* the lifts' shaft goes by (499B0C): image/elevator, a px a frame */
        const uint8_t *pic = mm6_rm7_sheet("elevator", &W, &H);
        int any = 0;
        if (!pic || W < 256 || H < 32) return 0;
        for (int f = 0; f < 16; ++f) for (int y = 0; y < 16; ++y) for (int x = 0; x < 16; ++x) { const uint8_t v = pic[((y + f) & 15) * W + (cx & 15) * 16 + x]; px[f][y][x] = v == 255 ? 0x0F : v; any |= (px[f][y][x] & 15) < 13; }
        *by = cx / 16 == 4 ? JK_BY_DOWN7 : JK_BY_UP7;
        return any ? 16 : 0;
    }
    if (cy >= 15 && cy < 25)                             /* the magnets' chains (49FC20): 8 px beside the cells */
        for (int c = 0; c < 3; ++c) {
            static const int16_t k[3] = {145, 155, 171};
            if (cx != k[c] && cx != k[c] + 1) continue;
            const uint8_t *pic = mm6_rm7_sheet("chain", &W, &H);
            if (!pic || W < 16 || H < 16) return 0;
            for (int f = 0; f < 16; ++f) {
                mm6_rm7_cell(m, cx, cy, 0, RM7_BOTH, px[f]);
                for (int y = 0; y < 16; ++y) for (int x = 0; x < 16; ++x) {
                    const int sx = x + (cx - k[c]) * 16 - 8;
                    if (sx >= 0 && sx < 16 && pic[((y + f) & 15) * W + sx] != 255) px[f][y][x] = pic[((y + f) & 15) * W + sx];
                }
            }
            *by = JK_BY_CHAIN7;
            return 16;
        }
    return 0;
}
static int jk_own7(int x, int y, int chip, int f, uint8_t px[16][16], uint8_t *who)
{
    static uint8_t all[RM7_FRAMES][16][16], by; static uint16_t attr; static int at = -1, n;
    const Rm7Map *m = mm6_rm7_map(5);
    if (!m) return 0;
    if (at != ((y * m->w + x) << 1 | (chip >= OWN7C))) { by = 0; attr = attr7(m, x, y); n = jk_cell7(m, x, y, chip >= OWN7C, all, &by, &attr); at = (y * m->w + x) << 1 | (chip >= OWN7C); }
    if (n) { memcpy(px, all[f], sizeof all[f]); *who = by; s_attr7 = attr; }
    return n;
}
#endif
#ifdef E7_CHANGES
    [5] = jk_change7,
#endif
#ifdef E7_CELLS
    [5] = jk_own7,
#endif
#ifdef E7_CODE_OWN
/* The stage's bytes (ram7): JK_LAVA + n: that lava's stone: its frames + 1, 0 it is molten; JK_CHAIN: the chains' way, 1/4 px; JK_POWER: the shaft's dynamo:
 * 0 off, 1 the left lifts go down, 2 up; JK_STILL: 1 the magnets' dynamo is off; JK_ON: 0 at the start and at a restart; JK_WAY, 2 bytes: how far down the left
 * lifts have gone; JK_LIFT: who stands on one or has just jumped: its number + 1, for JK_AIR frames more; JK_PAGE: the shaft's page that was last; JK_SPIKES: 1 the
 * spikes on the lifts are gone */
enum { JK_ON7, JK_LAVA7, JK_CHAIN7 = JK_LAVA7 + JK_NLAVA7, JK_POWER7, JK_STILL7, JK_WAY7, JK_LIFT7 = JK_WAY7 + 2, JK_AIR7, JK_PAGE7, JK_SPIKES7, JK_END7 };
_Static_assert(JK_END7 <= OWN7, "Junk Man's stage: its bytes");
enum { JK_RIDE7 = 660 };
static int jk_here7(void) { return pl_alive() && R(O_TYPE) != 3 && !R(O_YPAGE); }     /* (3: he comes with the beam) */
static int jk_step7(int by, unsigned t_)
{
    (void)t_;
    if (by == JK_BY_CHAIN7) return ram7()[JK_CHAIN7] >> 2 & 15;
    if (by >= JK_BY_DOWN7) { const int t = room_time7() < JK_RIDE7 ? room_time7() : JK_RIDE7; return (by == JK_BY_DOWN7 ? t : -t) & 15; }
    return ram7()[JK_LAVA7 + by - JK_BY_STONE7] > JK_BREAK7;
}
/* The colours that glow (4D8EC3): of 240 frames lit in 0-15, 48-50, 54-56 and 72-111 */
static int jk_glow7(int s, int n, int page, unsigned t)
{
    (void)s; (void)n; (void)page;
    t %= 240;
    return !(t < 16 || (t >= 48 && t < 51) || (t >= 54 && t < 57) || (t >= 72 && t < 112));
}
/* ---- the enemies ---- */
enum { JK_SOLID7 = 0x90, JK_HITS7, JK_BIT7, JK_FLY7, JK_LAID7, JK_GONE7 };   /* phases of what goes with a kind: its solid part, the part that is shot at, a bit of scrap, one of the things let loose; scrap on a ride; shot */
static int32_t jk_snap7(int v, int at) { return ((v & ~15) + at) * 256; }
/* The Met that runs (499CA0): shut 60 frames and until he is within 112 px, then open (15 frames), three shots, 48 to 79 px at 1 1/2 px a frame, shut (5). aux: the
 * frames to run */
enum { JK_MR_HIDE7 = 1, JK_MR_OPEN7, JK_MR_RUN7, JK_MR_SHUT7 };
static void ai_jk_metr7(Obj *o)
{
    if (child7(o)) return;
    if (!o->phase) { o->phase = JK_MR_HIDE7; o->timer = 0; o->vy = 0; en_face_player(o); }
    box(o, o->phase == JK_MR_HIDE7 ? 6 : 1, 2, 18, 20);
    if (en_take_hits(o) == 2) return;
    const int ground = solid7(o, -8, 9) || solid7(o, 8, 9);
    if (!ground || o->vy < 0) { o->y += o->vy; if (o->vy < 0x600) o->vy += 0x40; }
    if (solid7(o, -8, 9) || solid7(o, 8, 9)) { o->y = jk_snap7(px(o->y) + 9, -9); o->vy = 0; }
    const int t = o->timer++;
    switch (o->phase) {
    case JK_MR_HIDE7:
        en_hold(o, 0);
        if (t > 60) o->timer = 61;
        if (t <= 60 || !ground || abs(player_x() - px(o->x)) >= 112 || !pl_alive()) break;
        o->phase = JK_MR_OPEN7; o->timer = 0; o->aux = 32 + rnd(o) % 22; en_face_player(o);
        break;
    case JK_MR_OPEN7:
        en_hold(o, 1 + t / 5);
        if (t == 10) for (int i = -1; i < 2; ++i) (i < 0 ? shoot7 : shot7)(o, 0, -6, (o->right ? 2 : -2) * (i ? 0xB5 : 0x100), i * 0x16A, 1);
        if (t >= 14) { o->phase = JK_MR_RUN7; o->timer = 0; }
        break;
    case JK_MR_RUN7:
        en_hold(o, 4 + t / 10 % 2);
        if (!ground) { --o->timer; break; }
        o->x += o->right ? 0x180 : -0x180;
        if (o->right ? solid7(o, 8, -6) : solid7(o, -9, -6)) o->x = o->right ? jk_snap7(px(o->x) + 8, -8) : jk_snap7(px(o->x) - 9, 25);
        if (t >= o->aux) { o->phase = JK_MR_SHUT7; o->timer = 0; }
        break;
    default: en_hold(o, 7); if (t >= 4) { o->phase = JK_MR_HIDE7; o->timer = 0; }
    }
}

/* The flying Mets (49B5E8): one every 60 frames of a lift's ride, ten of them, from over the screen somewhere in its middle: 1 px a frame, after 80 px 30 frames' rest
 * and two shots slanting down. The first (phase 1) is not seen and lets them go. */
static void ai_jk_meth7(Obj *o)
{
    if (child7(o)) return;
    if (o->phase != JK_FLY7) {
        harmless(o); o->hidden = 1; o->phase = 1;
        const int t = room_time7(), p = px(o->x) & ~255;
        if (R(0x58) || t % 60 != 1 || t > 541 || R(0x57) != p >> 8) return;
        child(o, p + 32 + (rnd(o) % 12) * 16, 2, 0, JK_FLY7);
        return;
    }
    o->hidden = 0; box(o, 1, 2, 17, 16); en_face_player(o); en_hold(o, R(0xF3) >> 2 & 1);
    if (en_take_hits(o) == 2) return;
    const int t = o->timer;
    if (t < 255) ++o->timer;
    if (t == 110) { shoot7(o, -7, 9, -0x16A, 0x16A, 1); shot7(o, 7, 9, 0x16A, 0x16A, 1); }
    if (t < 80 || t >= 110) o->y += 256;
    if (px(o->y) > 246) { o->fate = 2; o->hidden = 1; }
}

/* The roach (49BE48): sits 20 frames, runs 40 at 1 1/2 px a frame, on floors, walls and ceilings, round the corners between them; now and then it flies off, or drops
 * and bounces twice. phase JK_RO_*; aux: JK_RO_WALL on a wall, JK_RO_CEIL under a ceiling (on a wall: on its way down), JK_RO_RISE it flies straight and up. */
enum { JK_RO_SIT7 = 1, JK_RO_RUN7, JK_RO_GLIDE7, JK_RO_FALL7, JK_RO_CORNER7 };
enum { JK_RO_WALL7 = 1, JK_RO_CEIL7 = 2, JK_RO_RISE7 = 4 };
static void jk_ro_at7(const Obj *o, int *x, int *y)         /* its picture's corner, in px from its place */
{
    static const uint8_t at[6][2] = {{16, 27}, {26, 16}, {16, 17}, {16, 9}, {21, 22}, {22, 10}};
    const int wall = o->aux & JK_RO_WALL7, i = o->phase <= JK_RO_RUN7 ? wall : o->phase == JK_RO_GLIDE7 ? 2 : o->phase == JK_RO_FALL7 ? 3 : 4 + wall;
    *x = -(o->right ? at[i][0] : 32 - at[i][0]);
    *y = -(o->aux & JK_RO_CEIL7 && i != 2 && i != 3 ? 32 - at[i][1] : at[i][1]);
}
static void jk_ro_set7(Obj *o, int phase, int aux, int right, int32_t x, int32_t y)   /* (x, y: the corner's) */
{
    int dx, dy;
    o->phase = phase; o->aux = aux; o->right = right; o->timer = 0;
    if (phase == JK_RO_GLIDE7) { o->vx = abs(player_x() - (x >> 8) - 16) > 85 ? 0x240 : 0x200; o->vy = -40; if (rnd(o) & 1) o->aux |= JK_RO_RISE7; }
    if (phase == JK_RO_FALL7) { o->vy = 0; o->vx = 0; }
    jk_ro_at7(o, &dx, &dy); o->x = x - dx * 256; o->y = y - dy * 256;
}
static int jk_air7(const Obj *o, int x, int y) { const int t = en_tile(o->stage, x, y); return !t || t == 8; }
static int jk_rock7(const Obj *o, int x, int y) { const int t = en_tile(o->stage, x, y); return (en_solid(t) && t != 3) || t == 15; }
static void ai_jk_roach7(Obj *o)
{
    int dx, dy;
    if (!o->phase) {
        const int i = placed(o), v = i < 0 ? 0 : param(o, i);
        jk_ro_set7(o, JK_RO_SIT7, v & 1 ? JK_RO_CEIL7 : 0, !(v & 2), o->x - 16 * 256, o->y - 16 * 256);
    }
    jk_ro_at7(o, &dx, &dy);
    int32_t X = o->x + dx * 256, Y = o->y + dy * 256;
    const int wall = o->aux & JK_RO_WALL7, ceil = o->aux & JK_RO_CEIL7, r = o->right, t = o->timer++;
    static const uint8_t w[6] = {24, 12, 28, 26, 16, 20}, h[6] = {10, 24, 16, 16, 20, 16};
    const int i = o->phase <= JK_RO_RUN7 ? wall : o->phase == JK_RO_GLIDE7 ? 2 : o->phase == JK_RO_FALL7 ? 3 : 4 + wall;
    box(o, 1, 2, w[i], h[i]);
    if (en_take_hits(o) == 2) return;
    o->up = ceil && i != 2 && i != 3;
    if (o->phase <= JK_RO_GLIDE7) SFX7(gokkiroti, 0);
#define PXX (X >> 8)
#define PXY (Y >> 8)
    switch (o->phase) {
    case JK_RO_SIT7: {
        en_hold(o, 7 * wall + t / 5 % 2);
        if (t < 19) break;
        int face = r, up = ceil;
        const int his = player_x() - 16 > PXX;
        if (rnd(o) & 1) { if (!wall) face = his; else up = his_y7() > PXY ? JK_RO_CEIL7 : 0; }
        const int next = rnd(o) >> 3 & 3;
        if (!next && (wall || up)) { jk_ro_set7(o, JK_RO_FALL7, 0, face, X, Y); break; }
        if (next != 1) { jk_ro_set7(o, JK_RO_RUN7, wall | (next ? up : 0), face, X, Y); break; }
        jk_ro_set7(o, JK_RO_GLIDE7, 0, wall ? !face : his, X, Y);
        if (!wall && up) { o->aux &= ~JK_RO_RISE7; o->vy = 0; }
        break;
    }
    case JK_RO_RUN7:
        en_hold(o, 7 * wall + 2 + t / 5 % 3);
        if (!wall) {
            X += r ? 0x180 : -0x180; o->x += r ? 0x180 : -0x180;
            const int x = PXX + (r ? 26 : 5);
            if (jk_rock7(o, x, PXY + (ceil ? 7 : 24))) { jk_ro_set7(o, JK_RO_CORNER7, JK_RO_WALL7 | ceil, r, jk_snap7(x, r ? -31 : 15), Y); break; }
            if (jk_air7(o, x, PXY + (ceil ? -1 : 32))) { jk_ro_set7(o, ceil && rnd(o) & 1 ? JK_RO_FALL7 : JK_RO_GLIDE7, 0, r, X, Y); break; }
        } else {
            Y += ceil ? 0x180 : -0x180; o->y += ceil ? 0x180 : -0x180;
            const int x = PXX + (r ? 32 : -1), in = PXX + (r ? 24 : 7);
            if (!ceil && jk_rock7(o, in, PXY + 5)) { jk_ro_set7(o, JK_RO_CORNER7, 0, r, X, jk_snap7(PXY + 5, 16)); break; }
            if (ceil && jk_rock7(o, in, PXY + 26)) { jk_ro_set7(o, JK_RO_CORNER7, JK_RO_CEIL7, r, X, jk_snap7(PXY + 26, -31)); break; }
            if (jk_air7(o, x, PXY + 5) || jk_air7(o, x, PXY + 26)) { jk_ro_set7(o, JK_RO_FALL7, 0, r, X, Y); break; }
        }
        if (t >= 39) jk_ro_set7(o, JK_RO_SIT7, o->aux, r, X, Y);
        break;
    case JK_RO_CORNER7:
        en_hold(o, (wall ? 5 : 12) + (t >= 5));
        if (t < 10) break;
        if (wall) jk_ro_set7(o, JK_RO_SIT7, JK_RO_WALL7 | ceil, r, X, Y); else jk_ro_set7(o, JK_RO_SIT7, ceil ^ JK_RO_CEIL7, !r, X, Y);
        break;
    case JK_RO_FALL7:
        en_hold(o, 17 + t / 5 % 2);
        Y += o->vy * 64; o->y += o->vy * 64; if (o->vy < 28) ++o->vy;
        if (o->vy < 0 || !jk_rock7(o, PXX + 16, PXY + 16)) break;
        if (o->vx < 2) { o->vy = o->vx ? -7 : -14; ++o->vx; jk_ro_at7(o, &dx, &dy); o->y = jk_snap7(PXY + 16, -16) - dy * 256; }
        else jk_ro_set7(o, JK_RO_SIT7, 0, r, X, jk_snap7(PXY + 16, -31));
        break;
    default: {
        static const uint8_t f[4] = {14, 15, 16, 15};
        en_hold(o, f[t / 2 % 4]);
        const int32_t vx = r ? o->vx : -o->vx, vy = o->aux & JK_RO_RISE7 ? -0x40 : o->vy * 32 / 3;
        X += vx; o->x += vx; Y += vy; o->y += vy;
        if (!(o->aux & JK_RO_RISE7) && o->vy < 40) ++o->vy;
        if (jk_rock7(o, PXX + (r ? 28 : 3), PXY + 16)) jk_ro_set7(o, JK_RO_SIT7, JK_RO_WALL7, r, jk_snap7(PXX + (r ? 28 : 3), r ? -31 : 16), Y);
        else if (jk_rock7(o, PXX + 16, PXY + 24)) jk_ro_set7(o, JK_RO_SIT7, 0, r, X, jk_snap7(PXY + 24, -31));
        else if (jk_rock7(o, PXX + 16, PXY + 11)) jk_ro_set7(o, JK_RO_SIT7, JK_RO_CEIL7, r, X, jk_snap7(PXY + 11, 15));
        else if (PXY < -40) { o->fate = 2; o->hidden = 1; }
    }
    }
#undef PXX
#undef PXY
}
static int jk_alive7(int type) { int n = 0; for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) n += en_slot_kind(i) == type; return n; }
/* a part that goes with what is in slot `aux`: it is where that is (+ dx, dy); 0: that is gone, and so is this */
static int jk_part7(Obj *o, int dx, int dy)
{
    const int up = o->aux;
    if (en_slot_kind(up) != o->kd->type || R(O_PHASE + up) >= JK_SOLID7 || !R(O_PHASE + up)) { o->fate = 2; o->hidden = 1; o->cls = 0; return 0; }
    o->x = en_get_x(up) + dx * 256; o->y = en_get_y(up) + dy * 256; o->hidden = 1;
    return 1;
}
static void jk_with_part7(const Obj *o, int phase) { const int s = child(o, px(o->x), px(o->y), 0, phase); if (s >= 0) W(O_AUX + s, o->slot); }

/* The roaches' nest (49CE1C): solid (30 px wide; MM6's box of 32 held him in the 16 px beside it, so 24; shots only, class $A: with 1 and no damage he flinched on it); every 120 frames, where at most one of them lives, it shakes and one comes out. Broken (4 hits): up to two fly out. */
static void ai_jk_nest7(Obj *o)
{
    if (o->phase == JK_SOLID7) { W(O_INBOX + o->slot, 0); if (jk_part7(o, 0, 2)) solid_box(o, 0x50, 24, 24); return; }
    if (!o->phase) { o->phase = 1; o->timer = 0; jk_with_part7(o, JK_SOLID7); }
    o->right = 0; box(o, 0xA, 0, 30, 26);
    const int x = px(o->x), y = px(o->y), n = jk_alive7(T_JK_ROACH7);
    if (en_take_hits(o) == 2) {
        for (int i = n; i < 2; ++i) {                    /* one each way, slowly */
            const int s = child_as(o, T_JK_ROACH7, x, y - 1, i == 1, JK_RO_GLIDE7);
            if (s >= 0) { en_set_speed(s, 0x40, -40); W(O_AUX + s, 0); }
        }
        return;
    }
    const int t = o->timer++, in = t - 120;
    en_hold(o, in < 0 ? 0 : in / 10 % 2 ? 2 : 1);
    if (in == 0 && n > 1) { o->timer = 0; en_hold(o, 0); }
    if (in == 30) child_as(o, T_JK_ROACH7, x, y + 9, player_x() > x, JK_RO_SIT7);
    if (in >= 39) o->timer = 0;
}

/* The lava with px x in its pool, -1 none; its page's left edge is a page's */
static int jk_pool7(int x)
{
    for (int i = 0; i < JK_NLAVA7; ++i) {
        const int x0 = k_jk_lava7[i].p * 256 + (k_jk_lava7[i].x & 15) * 16;
        if (!k_jk_lava7[i].vert && x >= x0 && x < x0 + k_jk_lava7[i].w * 16) return i;
    }
    return -1;
}
/* Scrap over the lava (49D098): 120 frames under the ceiling, then it falls (v/4, 7 px at most); on lava it floats and sinks 1/5 px a frame, on stone it breaks.
 * Once it has sunk it is up there again; shot (once) it is gone. aux: its place in the list */
enum { JK_SC_WAIT7 = 1, JK_SC_FALL7, JK_SC_FLOAT7 };
static void ai_jk_scrap7(Obj *o)
{
    if (o->phase == JK_BIT7) {                           /* (4C782E) */
        harmless(o); en_hold(o, 1 + o->aux); o->y += o->vy; o->x += o->vx; if (o->vy < 0x700) o->vy += 0x40;
        if (px(o->y) > 240) { o->fate = 2; o->hidden = 1; }
        return;
    }
    if (o->phase == JK_HITS7) {
        if (!jk_part7(o, 0, 0)) return;
        box(o, 0xA, 0, 26, 24);
        if (R(O_PHASE + o->aux) == JK_SC_WAIT7) { W(O_INBOX + o->slot, 0); o->cls = 0; return; }
        if (!o->timer) { o->timer = 1; o->hp = 1; }
        const int up = o->aux;
        if (en_take_hits(o) == 2) { o->fate = 5; W(O_PHASE + up, JK_FLY7); }
        return;
    }
    if (o->phase == JK_FLY7) { o->fate = 2; o->hidden = 1; return; }
    const int ride = en_rider(o), pool = jk_pool7(px(o->x));
    const int32_t x0 = o->x, y0 = o->y;
    if (!o->phase) { const int i = placed(o); if (i < 0) { o->fate = 2; return; } o->aux = i; o->phase = JK_SC_WAIT7; o->timer = 0; o->vy = 0; jk_with_part7(o, JK_HITS7); }
    W(O_INBOX + o->slot, 0); solid_box(o, 0x50, 24, 22); en_hold(o, 0);
    if (o->phase == JK_SC_WAIT7) { if (++o->timer >= 120) { o->phase = JK_SC_FALL7; o->vy = 0; } return; }
    const int stone = pool >= 0 && ram7()[JK_LAVA7 + pool];
    if (o->phase == JK_SC_FALL7) {
        o->y += o->vy; if (o->vy < 0x700) o->vy += 0x40;
        if (px(o->y) >= 215) { o->phase = JK_SC_FLOAT7; o->y = 215 * 256; }
    } else o->y += 0x33;
    if (o->phase == JK_SC_FLOAT7 && stone) {
        for (int q = 0; q < 2; ++q) { const int s = child(o, px(o->x) + (q ? 6 : -6), px(o->y) - 4, 0, JK_BIT7); if (s >= 0) { en_set_speed(s, q ? 0x60 : -0x60, -0x140 - (rnd(o) & 3) * 0x40); W(O_AUX + s, rnd(o) % 7); } }
        SFX7(athit, 0x27); o->fate = 5;
        return;
    }
    if (px(o->y) >= 252) { const Mm2Obj *at = &s_st[mm6x_x9_stage(o->stage)].obj[o->aux]; o->x = (at->screen << 8 | at->x) * 256; o->y = at->y * 256; o->phase = JK_SC_WAIT7; o->timer = 0; o->vy = 0; return; }
    en_carry(o, ride, x0, y0);
}

/* A frozen fall's middle (49AAD0): four pieces of stone in the background's place; after 90 frames it breaks from the top down. The placed one waits for the ice; aux of a
 * piece: the lava's number, bits 4-6 its row */
static void ai_jk_stone7(Obj *o)
{
    harmless(o);
    if (o->phase == JK_FLY7) {
        const int n = o->aux & 15, t = ram7()[JK_LAVA7 + n] - 1 - JK_BREAK7, row = o->aux >> 4;
        en_hold(o, 0); o->right = k_jk_lava7[n].vert == 2;
        o->hidden = t >= 0 && (R(0xF3) & 3) >= 2;
        if (ram7()[JK_LAVA7 + n] == 0 || (t >= 0 && t / 8 + 1 > row)) { o->fate = 2; o->hidden = 1; }
        return;
    }
    o->hidden = 1;
    const int i = placed(o), n = i < 0 ? 0 : param(o, i);
    if (i < 0 || n >= JK_NLAVA7) { o->fate = 2; return; }
    if (!ram7()[JK_LAVA7 + n]) { o->phase = 1; return; }
    if (o->phase == 2) return;
    o->phase = 2;
    const int first = k_jk_lava7[n].vert == 1 ? 2 : 1, x = k_jk_lava7[n].p * 256 + (k_jk_lava7[n].x & 15) * 16 + (k_jk_lava7[n].vert == 1 ? 24 : 8);
    for (int r = first; r < first + 4; ++r) { const int s = child(o, x, (k_jk_lava7[n].y % 14 + 1 + r) * 16 + 8, k_jk_lava7[n].vert == 2, JK_FLY7); if (s >= 0) W(O_AUX + s, n | r << 4); }
}

/* a shot in that box that is ice, or electric: its slot, else -1. Ice: the Freeze Cracker (49A440), and what freezes MM1's pillars (mm6_gimmick1.c): Ice Slasher, Concrete
 * Shot, Chill Spike, and MM6's Blizzard Attack. Electric: the Thunder Bolt (49E698), Spark Shock, Thunder Beam, Thunder Wool */
static int jk_shot7(int electric, int x0, int y0, int x1, int y1)
{
    static const uint8_t k[2][4] = {{MM6_WEAPONS_MM7_FIRST + 2, 45, 50, 60}, {MM6_WEAPONS_MM7_FIRST + 4, 15, 48, 62}};
    static int qa = -2;
    if (qa == -2) { const char *e = getenv("MM6_E7_HIT"); qa = e && *e ? atoi(e) : -1; }
    for (int i = 0; i < 4; ++i) {
        const int by = k[electric][i] == 50 ? 8 : 0;     /* (the Concrete Shot stops at the lava's edge and is a block from then on) */
        const int s = mm6_wpn_shot_in(k[electric][i], x0 - by, y0 - by, x1 + by, y1);
        if (s >= 0) { mm6_wpn_shot_end(s); return s; }
    }
    if (qa != (electric ? 4 : 2) && (electric || mm6_weapons_selected() || R(0x0699) != 3)) return -1;
    for (int s = 1; s < 8; ++s) { const int x = R(O_XPAGE + s) << 8 | R(O_X + s), y = R(O_Y + s); if (R(O_TYPE + s) && !R(O_YPAGE + s) && x > x0 - 4 && x < x1 + 4 && y > y0 - 4 && y < y1) return s; }
    return -1;
}

/* The spinning spike of the shaft (461A9C) goes to and fro on its lift; they all go when the dynamo starts (49E339) */
static void ai_jk_gaby7(Obj *o)
{
    if (child7(o)) return;
    const uint8_t v = R(O_INBOX + o->slot), *m = ram7();
    if (m[JK_SPIKES7]) { if (o->phase) { SFX7(athit, 0x27); o->fate = 1; } else { o->fate = 2; o->hidden = 1; } return; }
    if (!o->phase) { o->phase = GB_RUN; o->right = 0; }
    box(o, 6, 2, 16, 12);
    W(O_INBOX + o->slot, 0);
    if (v && v != 0x20 && v != 0x30 && v != 0x40) {
        if (wrap7_hit(v)) { SOUND(0x35); o->fate = 1; return; }
        o->phase = GB_HELD; o->timer = 0;
    }
    if (o->phase == GB_HELD) { en_hold(o, 0); if (++o->timer >= 60) { o->phase = GB_RUN; o->timer = 0; } return; }
    const int fast = abs(his_y7() - (px(o->y) - 10)) <= 16 && pl_alive(), x = px(o->x) & 255, left = x < 112 ? 80 : 144;
    if (fast && !(o->aux & GB7_FAST)) puff7(o, (o->right ? -20 : 20) * (o->phase == GB_WAIT ? -1 : 1), 2);
    o->aux = fast ? GB7_FAST : 0;
    if (o->phase == GB_WAIT) {
        en_hold(o, R(0xF3) / 3 & 3);
        if (!fast && ++o->timer < 60) return;
        o->right = !o->right; o->phase = GB_RUN; o->timer = 0;
        return;
    }
    o->x += (fast ? 0x200 : 0xC0) * (o->right ? 1 : -1);
    o->timer = (o->timer + 1) % 12; en_hold(o, o->timer / 3);
    if (o->right ? x + 7 > left + 31 : x - 8 < left) { o->phase = GB_WAIT; o->timer = 0; }
}

/* The shaft's lifts (TLiftSmall 49D800, TLiftBig 49DC70): 1 px a frame, the left ones the other way than the right; out of the room (448-1568) at one end they come in at the
 * other. MM6 has a screen a page: a lift is where the way gone (JK_WAY) puts it, on whatever page that is; the placed object (one a page) makes those in view.
 * Number 6 is the big one's lower half (unseen). At the picture's upper and lower edge, where MM6 keeps no object, jk_liftpics7 draws them. */
static const struct { uint8_t left, big; int16_t y; } k_jk_lift7[6] = {{0, 0, 1408}, {1, 0, 1248}, {0, 0, 1088}, {1, 0, 848}, {0, 0, 848}, {1, 1, 576}};   /* (x: 80 or 144) */
enum { JK_ROUND7 = 1120 + 64 };
static int jk_lift_y7(int n, int page)                   /* its upper end on that page, the objects' px */
{
    const int way = ram7()[JK_WAY7] << 8 | ram7()[JK_WAY7 + 1], y = k_jk_lift7[n].y - 384 + (k_jk_lift7[n].left ? way : -way);
    return tall_y7(page, (y % JK_ROUND7 + JK_ROUND7) % JK_ROUND7 + 384 - (24 - page) * 224 + 16);
}
static int jk_lift_c7(int n, int page) { return n == 6 ? jk_lift_y7(5, page) + 40 : jk_lift_y7(n, page) + 19; }   /* (its middle; of the big one, that of a half) */
static int jk_lift_in7(int n, int page) { const int y = jk_lift_c7(n, page); return y >= 2 && y <= 246; }
static int jk_lift_cell7(int n)
{
    const uint8_t *m = ram7();
    const int way = m[JK_WAY7] << 8 | m[JK_WAY7 + 1];
    return 4 * k_jk_lift7[n].big + (m[JK_POWER7] ? (m[JK_POWER7] == 1 ? way : JK_ROUND7 - way) / 10 % 4 : 0);
}
static void ai_jk_lift7(Obj *o)
{
    uint8_t *m = ram7();
    const int p = px(o->x) >> 8, n = o->aux;
    if (o->phase != JK_FLY7) {
        harmless(o); o->hidden = 1; o->phase = 1;
        if (R(0x58) || m[JK_PAGE7] != p) return;
        for (int i = 0; i < 7; ++i) {
            int there = !jk_lift_in7(i, p);
            for (int q = FIRST_SLOT; q <= LAST_SLOT && !there; ++q) there = en_slot_kind(q) == T_JK_LIFT7 && R(O_PHASE + q) == JK_FLY7 && R(O_AUX + q) == i;
            if (there) continue;
            const int s = child(o, p * 256 + (k_jk_lift7[i % 6 + i / 6 * 5].left ? 96 : 160), jk_lift_c7(i, p), 0, JK_FLY7);
            if (s >= 0) W(O_AUX + s, i);
        }
        return;
    }
    const int ride = en_rider(o);
    const int32_t x0 = o->x, y0 = o->y;
    W(O_INBOX + o->slot, 0);
    if (!jk_lift_in7(n, p)) { o->fate = 2; o->hidden = 1; o->cls = 0; return; }
    o->y = jk_lift_c7(n, p) * 256;
    solid_box(o, 0x50, n >= 5 ? 36 : 32, 32);
    if (n == 6) { o->hidden = 1; return; }
    o->hidden = 0; en_hold(o, jk_lift_cell7(n));
    if (ride) { m[JK_LIFT7] = (uint8_t)(n + 1); m[JK_AIR7] = 30; }
    en_carry(o, ride, x0, y0);
}
/* for each player: a lift goes up with him into a ceiling, or comes down on him (49D8B8, 49DA10) */
static void jk_crush7(void)
{
    int x, y; en_player_pos(&x, &y);
    if (!ram7()[JK_POWER7] || !jk_here7()) return;
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) {
        if (en_slot_kind(i) != T_JK_LIFT7 || R(O_PHASE + i) != JK_FLY7 || R(O_AUX + i) == 6) continue;
        const int n = R(O_AUX + i), k = mm6_crossover_current(), top = jk_lift_y7(n, R(O_XPAGE)), foot = top + (k_jk_lift7[n].big ? 56 : 32), down = (ram7()[JK_POWER7] == 1) == k_jk_lift7[n].left;
        if (abs((x & 255) - (k_jk_lift7[n].left ? 96 : 160)) > 20) continue;
        const int on = abs(y + HEAD - top - 3) <= 3 && R(0x94) != 7;
        if ((on && !down && y > 28 && en_solid(en_tile(k, x, y - 11))) || (down && y > foot - 8 && y - HEAD < foot - 2 && R(0x94) != 7 && en_solid(en_tile(k, x, y + HEAD + 2)))) W(O_HP, 0x80);
    }
}
/* the shaft's frame: the way goes on; from one page to the next the lift he is on comes along under his feet (two players; for one the shaft is one tall room, whose
 * lifts are made here: the placed ones are not always in view) */
static void jk_shaft7(int k)
{
    uint8_t *m = ram7();
    const int p = R(O_XPAGE);
    if (R(0x58) || !pl_alive() || R(O_TYPE) == 3) return;
    if (p < 18 || p > 22) { m[JK_POWER7] = m[JK_WAY7] = m[JK_WAY7 + 1] = m[JK_LIFT7] = m[JK_PAGE7] = m[JK_SPIKES7] = 0; return; }
    int way = m[JK_WAY7] << 8 | m[JK_WAY7 + 1];
    if (m[JK_PAGE7] && mm6_tall_on()) m[JK_PAGE7] = (uint8_t)p;
    if (m[JK_PAGE7] != p) {
        const int n = m[JK_LIFT7] - 1;
        if (R(O_YPAGE) || (m[JK_PAGE7] && (p > m[JK_PAGE7] ? R(O_Y) < 0xB0 : R(O_Y) > 0x50))) return;   /* (still changing) */
        if (n >= 0 && m[JK_PAGE7] && m[JK_POWER7]) {
            const int off = R(O_Y) + HEAD - 3 - jk_lift_y7(n, p);
            if (abs(off) < 80) way = (way + (k_jk_lift7[n].left ? off : -off) + JK_ROUND7) % JK_ROUND7;
        }
        m[JK_PAGE7] = (uint8_t)p;
    } else if (m[JK_POWER7]) way = (way + (m[JK_POWER7] == 1 ? 1 : JK_ROUND7 - 1)) % JK_ROUND7;
    m[JK_WAY7] = (uint8_t)(way >> 8); m[JK_WAY7 + 1] = (uint8_t)way;
    if (m[JK_AIR7]) --m[JK_AIR7]; else m[JK_LIFT7] = 0;
    if (m[JK_POWER7]) { m[JK_SPIKES7] = 1; SFX7(lift, 0); }
    for (int i = 0; mm6_tall_on() && i < 7; ++i) {
        int there = !jk_lift_in7(i, p);
        for (int q = FIRST_SLOT; q <= LAST_SLOT && !there; ++q) there = en_slot_kind(q) == T_JK_LIFT7 && R(O_PHASE + q) == JK_FLY7 && R(O_AUX + q) == i;
        if (there) continue;
        const int s = en_spawn(k, T_JK_LIFT7, p * 256 + (k_jk_lift7[i % 6 + i / 6 * 5].left ? 96 : 160), jk_lift_c7(i, p), 0);
        if (s >= 0) { W(O_PHASE + s, JK_FLY7); W(O_AUX + s, i); }
    }
}
static int jk_up7(int s) { (void)s; return ram7()[JK_POWER7] && ram7()[JK_LIFT7] && R(O_XPAGE) >= 18 && R(O_XPAGE) < 22; }

/* The dynamos (49E110): electricity makes them spark for 40 frames, then they run, or stop. The shaft's stands still at first and moves the lifts: a bolt going right sends the
 * left ones down. The other runs at first: the chains, the magnets and their scrap. phase 2: it sparks; aux: which way the bolt went */
static void ai_jk_dyn7(Obj *o)
{
    uint8_t *m = ram7();
    const int shaft = px(o->x) >> 8 == 18, on = shaft ? m[JK_POWER7] != 0 : !m[JK_STILL7], x = px(o->x), y = px(o->y);
    static const uint8_t f[4] = {3, 4, 5, 4};
    harmless(o); o->right = 0;
    if (o->phase == 2) {
        en_hold(o, 1 + (o->timer >> 1 & 1));
        if (++o->timer < 40) return;
        if (shaft) m[JK_POWER7] = on ? 0 : o->aux ? 1 : 2; else m[JK_STILL7] = on;
        o->phase = 1;
        return;
    }
    o->phase = 1; en_hold(o, on ? f[R(0xF3) / 5 & 3] : 0);
    const int s = jk_shot7(1, x - 15, y - 12, x + 15, y + 12);
    if (s >= 0) { o->phase = 2; o->timer = 0; o->aux = px(en_get_x(s)) < x; SFX7(athit, 0x27); }
}

/* The crane magnets (49FE84): 76.8 px to the side and back at 0.6 px a frame while the dynamo runs (timer: 128 frames each way). At the far end one lets go of its scrap and new
 * scrap comes up the chain near its place; back home it draws that to it. aux: bit 7 it goes left first. How it lifts Mega Man: jk_pull7.
 * The scrap (4A04D8), JK_FLY: up at 3/4 px a frame, he can stand on it (vx 0; 3: the magnet has forgotten it); vx 1 drawn to the magnet, two bits fall off; 2 it falls;
 * 4 a ceiling over him: 2 bars and it is behind him. aux: the magnet's slot */
static int32_t jk_mag_off7(int t) { return (t < 128 ? t : 256 - t) * 154; }
static int jk_drawn7(int slot)                           /* does that magnet hold a player who stands or hangs under it? (49FE84) */
{
    int x, y; en_player_pos(&x, &y);
    const int dx = x - px(en_get_x(slot)), dy = y - px(en_get_y(slot)) + 16 - 19;
    return R(0x94) == 7 && jk_here7() && !ram7()[JK_STILL7] && abs(dx) <= 20 && dy >= 32 && dy <= 64;
}
static int jk_dc_in7(Obj *o);
static void ai_jk_mag7(Obj *o)
{
    const uint8_t *m = ram7();
    const int scrap = run7(T_JK_MAG7, "magnet_dust");
    if (o->phase == JK_BIT7) { shot_box(o, 1, 8, 8); en_hold(o, scrap + 1); o->y += o->vy; if (o->vy < 0x600) o->vy += 0x40; if (px(o->y) > 244) { o->fate = 2; o->hidden = 1; } return; }
    if (o->phase == JK_HITS7) {
        const int up = o->aux;
        if (en_slot_kind(up) != T_JK_MAG7 || R(O_PHASE + up) != JK_FLY7) { o->fate = 2; o->hidden = 1; o->cls = 0; return; }
        o->x = en_get_x(up); o->y = en_get_y(up); o->hidden = 1; box(o, 0xA, 0, 16, 32);
        if (en_take_hits(o) == 2) { o->fate = 5; W(O_PHASE + up, JK_GONE7); }
        return;
    }
    if (o->phase == JK_GONE7) { o->fate = 2; o->hidden = 1; o->cls = 0; return; }
    if (o->phase == JK_FLY7) {
        const int up = o->aux, mine = en_slot_kind(up) == T_JK_MAG7 && R(O_PHASE + up) == 1, ride = en_rider(o), t = mine ? R(O_TIMER + up) : 1;
        const int32_t x0 = o->x, y0 = o->y;
        W(O_INBOX + o->slot, 0); en_hold(o, scrap);
        if (!o->vx && mine && !t && !ride && !m[JK_STILL7]) { o->vx = 1; o->timer = 0; }
        if (!o->vx && mine && t == 128 && px(o->y) < 230) o->vx = 3;
        if (o->vx == 1 && (!mine || t == 128 || m[JK_STILL7])) { o->vx = 2; o->vy = 0; }
        if (o->vx == 1) {
            const int32_t tx = en_get_x(up), ty = en_get_y(up) + 33 * 256;
            harmless(o);
            if (abs(tx - o->x) <= 320) o->x = tx; else o->x += tx > o->x ? 320 : -320;
            if (o->y > ty) o->y -= 154;
            if (++o->timer == 50 || o->timer == 90) { const int s = child(o, px(o->x), px(o->y) - 10, 0, JK_BIT7); if (s >= 0) en_set_speed(s, 0, 0); }
        } else if (o->vx == 2) { harmless(o); o->y += o->vy; if (o->vy < 0x700) o->vy += 0x40; }
        else {
            solid_box(o, 0x50, 16, 32);
            if (!m[JK_STILL7]) o->y -= 192;
            if (o->vx == 4) { if (++o->timer < 30) shot_box(o, 2, 14, 32); else harmless(o); }
            else if (ride && solid7(o, player_x() - px(o->x), -16 - HEAD - 15) && px(o->y) > 40) { o->vx = 4; o->timer = 0; }
            else en_carry(o, ride, x0, y0);
        }
        { int l, r; en_sides(&l, &r); o->hidden = px(o->x) <= CAM_X + 5 - l || px(o->x) >= CAM_X + 254 + r; if (o->hidden) o->cls = 0; }   /* (with its magnet out of the picture) */
        if (px(o->y) < 2 || px(o->y) > 250) { o->fate = 2; o->hidden = 1; }
        return;
    }
    const int left = o->aux >> 7;
    if (!o->phase) { const int i = placed(o); o->phase = 1; o->timer = 0; o->aux = i >= 0 && param(o, i) ? 0x80 : 0; o->vx = px(o->x); }   /* (vx: its place) */
    solid_box(o, 0x50, 24, 32); o->hidden = 0;
    int busy = 0;
    if (!m[JK_STILL7]) {
        ++o->timer;
        o->x = o->vx * 256 + (left ? -jk_mag_off7(o->timer) : jk_mag_off7(o->timer));
        if (o->timer == 128 && !jk_dc_in7(o)) {
            const int s = child(o, px(o->x) + (left ? 77 + 48 : -77 - 32) - 8, 241, 0, JK_FLY7);
            if (s >= 0) { W(O_AUX + s, o->slot); const int h = child(o, px(o->x), 241, 0, JK_HITS7); if (h >= 0) W(O_AUX + h, s); }
        }
        for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) busy |= en_slot_kind(i) == T_JK_MAG7 && R(O_PHASE + i) == JK_FLY7 && R(O_AUX + i) == o->slot && R(O_VX + i) == 0 && R(O_VXSUB + i) == 1;
        MM6_EACH_PLAYER busy |= jk_drawn7(o->slot);
    }
    if (jk_dc_in7(o)) {                                  /* (as the rides: unseen, not gone) */
        int l, r; en_sides(&l, &r);
        o->hidden = 1; o->cls = 0;
        if (o->vx + 100 < CAM_X - l || o->vx - 100 > CAM_X + 256 + r) o->fate = 2;
        return;
    }
    en_hold(o, m[JK_STILL7] ? 0 : busy ? 6 + (R(0xF3) / 5 & 1) : 1 + R(0xF3) / 5 % 5);
}
/* for each player: in the air under a magnet he is drawn up to it, and it takes him along if he holds its way */
static void jk_pull7(int k)
{
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) {
        if (en_slot_kind(i) != T_JK_MAG7 || R(O_PHASE + i) != 1 || !jk_drawn7(i)) continue;
        int x, y; en_player_pos(&x, &y);
        const int hold = px(en_get_y(i)) + 35, dx = x - px(en_get_x(i)), t = R(O_TIMER + i), right = (t < 128) == !(R(O_AUX + i) >> 7);
        const int to = y - 1 > hold ? y - 1 : hold;
        if (to > y || !en_solid(en_tile(k, x, to - HEAD - 1))) W(O_Y, to);
        W(O_VX, 0); W(O_VXSUB, 0x20);                    /* (not 0: that is standing, to MM6) */
        int push = dx < -1 ? 256 : dx > -1 ? -256 : 0;
        if (mm6_coop_held() & (right ? 1 : 2)) push += right ? 154 : -154;
        if (push) en_push_player(k, push);
        return;
    }
}

/* The scrap snake (TDCrasher 49EC94), in pits: a head and thirteen pieces, 12 px apart. vx: the frames of its phase.
 *   LEAP over the pit, 108 px wide and 46 high, the pieces the same way 20 frames apart; then, where he is within 96 px of its height, LOOK
 *   LOOK (nothing hits it, it hurts nobody): its eye comes up 38 px, looks round and at him, 50 frames, down again
 *   OUT slantwise to his side at 1 1/2 px a frame with six pieces, HALT 60 frames, BACK at half that speed; then as after LEAP
 * Head: 8 hits, 4 bars; a piece: 3 bars, and shots bounce off (one part, JK_HITS, where it matters most). Beaten, its pieces burst one after another. */
enum { JK_DC_LEAP7 = 1, JK_DC_LOOK7, JK_DC_OUT7, JK_DC_HALT7, JK_DC_BACK7 };
static int32_t jk_dc_arc7(int u) { return (int32_t)(u * (u - 1) / 2 - 90 * u) * 256 / 90; }
/* piece i (-1: the head) of a snake in that phase, t frames on, r: to the right; x, y: from its pit's place, 8.8. Returns its cell, -1 none */
static int jk_dc_at7(int phase, int t, int r, int i, int32_t *x, int32_t *y)
{
    const int w = r ? 1 : -1;
    if (phase == JK_DC_LEAP7) {
        const int u = t - 20 * (i + 1), far_ = u * 154 < 112 * 256 ? u * 154 : 112 * 256;
        if (u < 0 || u > 185) return -1;
        *x = (r ? 0 : 104 * 256) + w * far_; *y = jk_dc_arc7(u);
        return i < 0 ? 6 + !(t / 7 & 1) : i == 12 ? 5 : 0;
    }
    if (phase < JK_DC_OUT7 || i > 5) return -1;
    const int out = phase == JK_DC_OUT7 ? t : 56, back = phase == JK_DC_BACK7 ? t : 0, age = (phase == JK_DC_OUT7 ? t : 56 + t) - 8 * (i + 1);
    if (age < 0) return -1;
    *x = 48 * 256 + w * (out * 384 - back * 192 - 12 * 256 * (i + 1)); *y = -16 * 256 - out * 218 + back * 109 + 6 * 256 * (i + 1);
    if (i < 0) return phase == JK_DC_OUT7 ? 6 + !(t / 7 & 1) : 7;
    if (*y >= 16 * 256) return -1;
    if (phase != JK_DC_BACK7) return age < 30 ? age / 6 : 0;
    const int in = (*y + 32 * 256) / 109;
    return in > 0 ? 4 - in % 30 / 6 : 0;
}
/* MM6 takes away what leaves the picture; its head and tail do, and come back: it waits at the edge. 1: it is out */
static int jk_dc_in7(Obj *o)
{
    int l, r; en_sides(&l, &r);
    const int x = px(o->x), y = px(o->y), x0 = CAM_X + 5 - l, x1 = CAM_X + 254 + r;
    if (x < x0) o->x = x0 * 256; else if (x > x1) o->x = x1 * 256;
    if (y > 246) o->y = 246 * 256;
    return x < x0 || x > x1 || y > 246;
}
static void jk_dc_go7(Obj *o, int phase) { o->phase = phase; o->vx = 0; }
static void ai_jk_crush7(Obj *o)
{
    if (o->phase == JK_LAID7) { o->hidden = 1; harmless(o); if (o->timer++) o->fate = 5; return; }   /* (a piece bursts) */
    const Mm2Obj *at = o->phase == JK_HITS7 ? NULL : place_of(o, o->aux);
    if (o->phase == JK_BIT7) {                           /* what is left of it: vy: the phase, aux: its place, timer: its time */
        harmless(o); o->hidden = 1;
        if (++o->timer % 10 == 0) {
            int32_t x, y;
            if (jk_dc_at7(o->vy, o->vx, o->right, o->timer / 10 - 1, &x, &y) >= 0) { child(o, (at->screen << 8 | at->x) + (int)(x >> 8), (at->y + 16) + (int)(y >> 8), 0, JK_LAID7); SFX7(explosion, 0x27); }
        }
        if (o->timer > 70) o->fate = 2;
        return;
    }
    if (o->phase == JK_HITS7) {                          /* the piece a shot is at, or the one nearest to him */
        const int up = o->aux, ph = R(O_PHASE + up);
        o->hidden = 1; W(O_INBOX + o->slot, 0);
        if (en_slot_kind(up) != o->kd->type || ph > JK_DC_BACK7 || !ph) { o->fate = 2; o->cls = 0; return; }
        const Mm2Obj *a = place_of(o, R(O_AUX + up));
        const int t = R(O_VX + up) << 8 | R(O_VXSUB + up), hx = player_x(), hy = his_y7() + 19;
        int best = 1 << 20, l, r;
        en_sides(&l, &r);
        for (int i = 0; i < 13; ++i) {
            int32_t x, y;
            if (jk_dc_at7(ph, t, R(O_FLAGS + up) >> 6 & 1, i, &x, &y) < 0) continue;
            const int cx = (a->screen << 8 | a->x) + (int)(x >> 8), cy = a->y + 16 + (int)(y >> 8);
            int d = abs(cx - hx) + abs(cy - hy);
            for (int s = 1; s < 8 && d > 24; ++s) if (R(O_TYPE + s) && R(O_CLASS + s) && !R(O_YPAGE + s) && abs(px(en_get_x(s)) - cx) < 18 && abs(R(O_Y + s) - cy) < 14) d = 24;
            if (cy < 246 && cx > CAM_X + 4 - l && cx < CAM_X + 250 + r && d < best) { best = d; o->x = cx * 256; o->y = cy * 256; }
        }
        if (best < 1 << 20) box(o, 6, 3, 16, 18); else { o->cls = 0; jk_dc_in7(o); }
        return;
    }
    if (!o->phase) {
        const int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        o->aux = i; at = place_of(o, i); o->right = 1; jk_dc_go7(o, JK_DC_LEAP7); jk_with_part7(o, JK_HITS7);
    }
    const int t = ++o->vx, near = abs(his_y7() - at->y) <= 96, X = at->screen << 8 | at->x;
    int32_t x = 0, y = 0;
    if (o->phase == JK_DC_LOOK7) {
        static const uint8_t look[9] = {13, 14, 13, 12, 15, 16, 17, 16, 15};
        harmless(o); o->hidden = 0;
        if (t < 123) o->timer = player_x() > X + 48;     /* (who it looks at: 49F10E) */
        const int r = o->timer, u = t - 123, stop = r ? 198 : 193;
        const int cell = t <= 38 ? 12 : u < 0 ? look[(t - 38) / 5 % 9] : r ? (u < 5 ? 12 : u < 15 || u >= 25 ? 13 : 10) : u < 10 || u >= 20 ? 16 : 11;
        o->right = 1; en_hold(o, cell);
        x = 48 * 256; y = -(t <= 38 ? t : t <= stop ? 38 : 38 - (t - stop)) * 256;
        o->x = X * 256 + x; o->y = (at->y + 16) * 256 + y;
        if (y > 0) { o->right = r; jk_dc_go7(o, JK_DC_OUT7); }
        return;
    }
    const int cell = jk_dc_at7(o->phase, t, o->right, -1, &x, &y);
    o->hidden = cell < 0;
    if (cell >= 0) { en_hold(o, cell); o->x = X * 256 + x; o->y = (at->y + 16) * 256 + y; }
    if (X + 150 < CAM_X || X - 40 > CAM_X + 256) { int l, r; en_sides(&l, &r); if (X + 150 < CAM_X - l || X - 40 > CAM_X + 256 + r) { o->fate = 2; return; } }   /* (its pit is out of sight) */
    if (jk_dc_in7(o)) o->hidden = 1;
    if (o->hidden) harmless(o); else box(o, 1, 4, 20, 16);
    if (o->phase <= JK_DC_OUT7 && o->phase != JK_DC_LOOK7) SFX7(dcrasherloop, 0);
    if (!o->hidden && en_take_hits(o) == 2) {
        const int s = child(o, X, (at->y + 16), o->right, JK_BIT7);
        if (s >= 0) { W(O_AUX + s, o->aux); W(O_VX + s, t >> 8); W(O_VXSUB + s, t); W(O_VY + s, 0); W(O_VYSUB + s, o->phase); }
        SFX7(explosion, 0x27);
        return;
    }
    if (o->phase == JK_DC_LEAP7 && t > 441) { o->right = 1; jk_dc_go7(o, near ? JK_DC_LOOK7 : JK_DC_LEAP7); o->timer = 0; }
    else if (o->phase == JK_DC_OUT7 && t >= 56) jk_dc_go7(o, JK_DC_HALT7);
    else if (o->phase == JK_DC_HALT7 && t >= 60) jk_dc_go7(o, JK_DC_BACK7);
    else if (o->phase == JK_DC_BACK7 && t >= 150) { jk_dc_go7(o, near ? JK_DC_LOOK7 : JK_DC_LEAP7); o->timer = 0; }
}
/* a picture of a kind of the stage, straight into the sprites (behind what is in front: on_part9); right: as the sheet has it */
static void jk_put7(int s, int type, int cell, int x, int y, int right)
{
    for (int i = 0; i < s_st[s].def.nkinds; ++i) {
        const Mm2Kind *kd = &s_kind[s_st[s].kind[i] - MM6_EN9X_KBASE];
        if (kd->type != type) continue;
        const Mm2Frame *fr = &s_frame[kd->frame - MM6_EN9X_FBASE + cell];
        for (unsigned q = 0; q < fr->n && R(0x8C) < 0xFC; ++q) {
            const Mm2Spr *p = &s_spr[fr->spr - MM6_EN9X_SBASE + q];
            const int o = R(0x8C), sx = x + (right ? -8 - p->x : p->x), sy = y + p->y;
            if (sx < 0 || sx > 255 || sy < 0 || sy > 239) continue;
            W(0x0200 + o, sy); W(0x0201 + o, p->chr); W(0x0202 + o, (p->attr ^ (right ? 0x40 : 0)) | (mm6x9_front(CAM_X + sx, sy + 1) ? 0x20 : 0)); W(0x0203 + o, sx);
            W(0x8C, o + 4);
        }
        return;
    }
}
#include "mm6_b7_junk.h"
static void jk_liftpics7(int s)
{
    const int p = R(O_XPAGE);
    if (p < 18 || p > 22 || R(0x58) || ram7()[JK_PAGE7] != p) return;
    for (int n = 0; n < 6; ++n) {
        const int top = jk_lift_y7(n, p) - mm6_tall_low();
        if (top > (k_jk_lift7[n].big ? -52 : -28) && top < 236 && !jk_lift_in7(n, p)) jk_put7(s, T_JK_LIFT7, jk_lift_cell7(n), k_jk_lift7[n].left ? 96 : 160, top + 19, 0);
    }
}
/* what is drawn here by hand comes before the objects in every other frame, after them in the rest, as MM6's own objects do: a line shows eight */
static void jk_parts7(int s)
{
    jb_parts7(s); jk_liftpics7(s);
    for (int q = FIRST_SLOT; q <= LAST_SLOT; ++q) {
        const int type = en_slot_kind(q), ph = R(O_PHASE + q), tail = ph == JK_BIT7;
        if ((type != T_JK_CRUSH7 && type != T_JK_CRUSHA7) || !ph || (ph > JK_DC_BACK7 && !tail)) continue;
        const Mm2Obj *at = &s_st[s].obj[R(O_AUX + q)];
        const int t = R(O_VX + q) << 8 | R(O_VXSUB + q);
        for (int j = 0; j < 13; ++j) {
            const int i = R(0xF3) & 1 ? j : 12 - j;      /* (from either end by turns: more than a line can show) */
            int32_t x, y;
            if (tail && i < R(O_TIMER + q) / 10) continue;
            const int cell = jk_dc_at7(tail ? R(O_VYSUB + q) : ph, t, R(O_FLAGS + q) >> 6 & 1, i, &x, &y);
            if (cell >= 0) jk_put7(s, type, cell, (at->screen << 8 | at->x) + (int)(x >> 8) - CAM_X, (at->y + 16) + (int)(y >> 8), 1);
        }
    }
}
static void jk_draw7(int k, int s) { (void)k; jb_draw7(s); if (R(0xF3) & 1) jk_parts7(s); }
static void jk_late7(int k, int s) { (void)k; if (!(R(0xF3) & 1)) jk_parts7(s); }

/* The propeller rides (4A09C4), by the room's clock, a round of 480 frames: 101 px their way (the argument, degrees), 120 frames there, back, 120 frames at home. With somebody
 * or scrap on it, it sinks 6 px in its picture (0 loaded). The scrap (4A0F28; TPropDustGen 4A1434): from over the screen, onto a ride; there two shots every 120 frames,
 * 1 1/2 px a frame (4A125C). It is shot once. aux: the ride's place; scrap: the ride's slot; a part: the scrap's */
static const int16_t k_jk_fall7[2][6] = {{3344, 3410, 3536, 3600, 3664, 3792}, {3408, 3536, 3664, 3792, 0, 0}};
static void jk_dusts7(int k)
{
    const int t = room_time7() % 480, p = R(O_XPAGE);
    if (p < 27 || p > 30 || R(0x58) || (t != 120 && t != 360)) return;
    for (int i = 0; i < 6; ++i) {
        const int x = k_jk_fall7[t == 360][i] - 208 * 16 + 28 * 256 + 16;
        int free_ = k_jk_fall7[t == 360][i] && x > CAM_X - 24 && x < CAM_X + 280, some = 0;
        for (int q = FIRST_SLOT; q <= LAST_SLOT && free_; ++q) {
            if (en_slot_kind(q) != T_JK_RIDE7 || (R(O_PHASE + q) != JK_FLY7 && R(O_PHASE + q) != JK_LAID7)) continue;
            some = 1; if (abs(px(en_get_x(q)) - x) <= 2) free_ = 0;
        }
        if (some && abs(player_x() - x) <= 32) free_ = 0;
        if (!free_) continue;
        const int s = en_spawn(k, T_JK_RIDE7, x, 14, 0);
        if (s < 0) return;
        W(O_PHASE + s, JK_FLY7);
        const int h = en_spawn(k, T_JK_RIDE7, x, 14, 0);
        if (h >= 0) { W(O_PHASE + h, JK_HITS7); W(O_AUX + h, s); }
    }
}
static void ai_jk_ride7(Obj *o)
{
    const int scrap = run7(T_JK_RIDE7, "junklava");
    if (o->phase == JK_GONE7) { o->fate = 2; o->hidden = 1; o->cls = 0; return; }
    if (o->phase == JK_BIT7) {                           /* (aux: the frames) */
        shot_box(o, 1, 8, 8); en_hold(o, scrap + 1); o->x += o->vx;
        if (o->timer++ % 5 == 0) o->y += o->timer % 10 == 1 ? 256 : -256;
        return;
    }
    if (o->phase == JK_HITS7) {
        const int up = o->aux, ph = R(O_PHASE + up);
        if (en_slot_kind(up) != T_JK_RIDE7 || (ph != JK_FLY7 && ph != JK_LAID7)) { o->fate = 2; o->hidden = 1; o->cls = 0; return; }
        o->x = en_get_x(up); o->y = en_get_y(up); o->hidden = 1; box(o, 0xA, 0, 26, 24);
        if (en_take_hits(o) == 2) { o->fate = 5; W(O_PHASE + up, JK_GONE7); }
        return;
    }
    if (o->phase == JK_FLY7 || o->phase == JK_LAID7) {
        const int ride = en_rider(o);
        const int32_t x0 = o->x, y0 = o->y;
        W(O_INBOX + o->slot, 0); en_hold(o, scrap); o->right = 0; o->hidden = 0;
        solid_box(o, 0x50, 24, 20);
        if (o->phase == JK_LAID7) {
            const int up = o->aux;
            if (en_slot_kind(up) != T_JK_RIDE7 || R(O_PHASE + up) != 1) { o->fate = 2; o->hidden = 1; o->cls = 0; return; }
            o->x = en_get_x(up); o->y = en_get_y(up) - 19 * 256;
            if (px(o->x) <= CAM_X + 5 || px(o->x) >= CAM_X + 254) { int l, r; en_sides(&l, &r); if (px(o->x) <= CAM_X + 5 - l || px(o->x) >= CAM_X + 254 + r) { o->hidden = 1; o->cls = 0; return; } }   /* (its ride is out) */
            if (++o->timer >= 120) {
                o->timer = 0; SFX7(generalea, 0x25);
                for (int i = -1; i < 2; i += 2) { const int s = child(o, px(o->x), px(o->y) + 3, 0, JK_BIT7); if (s >= 0) en_set_speed(s, 384 * i, 0); }
            }
        } else {
            o->y += o->vy; if (o->vy < 0x700) o->vy += 0x40;
            for (int q = FIRST_SLOT; q <= LAST_SLOT; ++q)
                if (en_slot_kind(q) == T_JK_RIDE7 && R(O_PHASE + q) == 1 && abs(px(en_get_x(q)) - px(o->x)) <= 2 && px(en_get_y(q)) - 19 <= px(o->y)) { o->phase = JK_LAID7; o->aux = q; o->timer = 0; SFX7(junkhit, 0x26); break; }
            if (px(o->y) > 250) { o->fate = 2; o->hidden = 1; }
        }
        en_carry(o, ride, x0, y0);
        return;
    }
    if (!o->phase) { const int i = placed(o); if (i < 0) { o->fate = 2; return; } o->aux = i; o->phase = 1; }
    const Mm2Obj *at = place_of(o, o->aux);
    const int t = room_time7() % 480, u = t < 120 ? t : t < 240 ? 120 : t < 360 ? 360 - t : 0, a = param(o, o->aux), f = t % 120, ride = en_rider(o);
    const int32_t x0 = o->x, y0 = o->y;
    int full = ride;
    for (int q = FIRST_SLOT; q <= LAST_SLOT; ++q) full |= en_slot_kind(q) == T_JK_RIDE7 && R(O_PHASE + q) == JK_LAID7 && R(O_AUX + q) == o->slot;
    W(O_INBOX + o->slot, 0); solid_box(o, 0x50, 34, 12);   /* (24 wide there; he runs 1.4 px a frame there, 1.3 here: 6 px short from the 2nd to the 3rd of page 29) */
    o->x = (at->screen << 8 | at->x) * 256 + u * mm6_cos7(a) * 27 / 32; o->y = at->y * 256 - u * mm6_cos7(a - 90) * 27 / 32;
    if (jk_dc_in7(o)) {                                  /* (out of the picture it goes on, unseen: MM6 would take it away for good) */
        const int X = at->screen << 8 | at->x; int l, r; en_sides(&l, &r);
        o->hidden = 1; o->cls = 0;
        if (X + 130 < CAM_X - l || X - 130 > CAM_X + 256 + r) o->fate = 2;
        return;
    }
    o->hidden = 0;
    en_hold(o, (full ? 6 : f < 108 ? 0 : f < 112 || f >= 116 ? 2 : 4) + f % 6 / 3);
    en_carry(o, ride, x0, y0);
}

/* ---- the rooms ---- */
/* for each player: his ice on the lava, the falls on him */
static void jk_lava_each7(int k)
{
    uint8_t *m = ram7();
    int x, y; en_player_pos(&x, &y);
    if (R(0x58)) return;
    for (int i = 0; i < JK_NLAVA7; ++i) {
        const int vert = k_jk_lava7[i].vert, x0 = k_jk_lava7[i].p * 256 + (k_jk_lava7[i].x & 15) * 16 + (vert == 1 ? 16 : 0), x1 = x0 + (vert ? 16 : k_jk_lava7[i].w * 16);
        const int y0 = (k_jk_lava7[i].y % 14 + 1) * 16, y1 = y0 + k_jk_lava7[i].h * 16;
        if (m[JK_LAVA7 + i] || x1 < CAM_X - 32 || x0 > CAM_X + 288) continue;
        if (jk_shot7(0, x0, y0 - 2, x1, y1) >= 0) { m[JK_LAVA7 + i] = 1; mm6_crossover_switch_group(k, JK_SW_LAVA7 + i); continue; }
        if (vert && jk_here7() && x + 7 > x0 && x - 7 < x1 && y + HEAD > y0 && y - HEAD < y1) W(O_HP, 0x80);   /* MM6 runs his death */
    }
}
/* the stone's time; the lava is back once he has been out of its room for 40 frames (the demake makes its rooms anew) */
static void jk_lava7(int k, int s)
{
    static const uint8_t stone[3] = {0x13, 0x30, 0x33}, nest[3] = {0x0F, 0x30, 0x27};
    const M4Layout *L = mm6x9_layout(s);
    uint8_t *m = ram7();
    const int p = R(O_XPAGE);
    for (int i = 0; i < JK_NLAVA7; ++i) {
        uint8_t *t = &m[JK_LAVA7 + i];
        if (!*t || R(0x58)) continue;
        if (*t < 200) ++*t;
        if (*t == JK_BREAK7 + 1 && k_jk_lava7[i].vert) SFX7(icebreak, 0x27);
        if (k_jk_lava7[i].vert == 1 && p == k_jk_lava7[i].p) put_colours(0x0379, *t < JK_BREAK7 + 50 ? stone : nest);   /* (the nest beside it has that row there) */
        if (room_time7() == 40 && L && p < L->pages && L->section[p] != L->section[k_jk_lava7[i].p]) { *t = 0; mm6_crossover_unswitch_group(k, JK_SW_LAVA7 + i); }
    }
}
/* The lifts (499B0C, 4D6519): 660 frames' ride with its shutters shut, then the way out opens */
static void jk_lifts7(int k)
{
    const int p = R(O_XPAGE), x = R(O_X), t = room_time7(), high = abs(R(O_Y) - 184) <= 56;
    if (!pl_alive() || R(O_YPAGE) || R(0x58) || R(0xF9)) return;
    for (int lift = 5; lift <= 14; lift += 9) {
        if (p == lift - 1 || p == lift) mini_gate(k, lift - 1, lift, 0, 9, high && (p < lift ? x >= 0xD0 : x < 0x20), 0);
        if (p == lift || p == lift + 1) mini_gate(k, lift, lift + 1, 0, 9, high && (p == lift ? x >= 0xD0 && t >= JK_RIDE7 : x < 0x20), 0);
        if (p != lift) continue;
        if (t == 1) SFX7(elevstart, 0x3C);
        if (t >= 120 && t < 570) SFX7(elevloop, 0);
        if (t == 570) SFX7(elevend, 0x26);
    }
}
static void jk_tick7(int k, int s)
{
    uint8_t *m = ram7();
    if (mm6_coop_leading()) return;
    if (!m[JK_ON7]) { m[JK_ON7] = 1; for (int i = 0; i < JK_NLAVA7; ++i) mm6_crossover_unswitch_group(k, JK_SW_LAVA7 + i); }
    if (!R(0x58) && !m[JK_STILL7]) m[JK_CHAIN7] += 3;
    jk_lava7(k, s);
    jk_lifts7(k);
    jk_shaft7(k);
    jk_dusts7(k);
    jb_tick7();
    if (R(O_XPAGE) < 23 || R(O_XPAGE) > 26) { if (!R(0x58)) m[JK_STILL7] = 0; } else if (!m[JK_STILL7] && pl_alive()) SFX7(lift, 0);
}
static void jk_duel7(int k, int s) { (void)k; (void)s; jb_tick7(); }
static void jk_duel1_7(int k, int s) { (void)s; jb_each7(k); }
static void jk_each7(int k, int s) { (void)s; jk_lava_each7(k); jk_crush7(); jk_pull7(k); jb_each7(k); }
#endif
#ifdef E7_STAGES
    [5] = {jk_tick7, jk_each7, .up = jk_up7, .glow = jk_glow7, .draw = jk_draw7, .late = jk_late7, .step = jk_step7, .intro = jb_intro7, .duel = jk_duel7, .duel1 = jk_duel1_7},
#endif
