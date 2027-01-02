/* [MM7] Wily 1 (wily1), from Rockman 7 FC: its machines, its rooms' rules and its boss. Sections as mm6_e7.h's, read with them (mm6_e7_all.h). What
 * the demake's program does and where: tools/crossover/mm7/STAGE_wily1.md. Bass (22) and Guts Man's machine (27): mm6_b7_forte.h, mm6_b7_guts.h. */
#ifdef E7_ENUM
       T_W1_KAI7, T_W1_KAIA7, T_W1_FORTE7, T_W1_FSHOT7, T_W1_GUTS7, T_W1_ROCK7,
#endif
#ifdef E7_MATES
    {MM6X_X9_MM7 + 8, T_W1_FSHOT7}, {MM6X_X9_MM7 + 8, T_W1_ROCK7},
#endif
#ifdef E7_ROWS
    {M7(0x21000u), T_W1_KAI7, 28, 16, 0, "MM7 rail lift", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x21100u), T_W1_KAIA7, 28, 16, 0, "MM7 rail lift (the shaft's)", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x21200u), T_W1_FORTE7, 24, 26, 0, "MM7 Bass (Wily 1)", 0x7F, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x21300u), T_W1_FSHOT7, 15, 6, 0, "MM7 Bass's shot", 0x7F, 2, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x21400u), T_W1_GUTS7, 16, 16, 0, "MM7 Guts Man's machine", 0x7F, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x21500u), T_W1_ROCK7, 44, 48, 0, "MM7 Guts Man's rock", 0x7F, 4, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
#endif
#ifdef E7_CASES
    case T_W1_KAI7: case T_W1_KAIA7: return ai_w1_kai7;
    case T_W1_FORTE7: return ai_w1_forte7;
    case T_W1_FSHOT7: return ai_w1_fshot7;
    case T_W1_GUTS7: return ai_w1_guts7;
    case T_W1_ROCK7: return ai_w1_rock7;
#endif
#ifdef E7_PICS
    {T_W1_KAI7, "kaiten", 32, 32, 0, 18, 16, 12, 0, 4}, {T_W1_KAIA7, "kaiten_a", 32, 32, 0, 18, 16, 12, 0, 4},
    {T_W1_FORTE7, "wily1forte", 48, 48, 0, 3, 24, 35, 1, 12}, {T_W1_FORTE7, "wily1forte", 48, 48, 5, 3, 24, 35, 1, 12}, {T_W1_FORTE7, "wily1forte", 48, 48, 10, 3, 24, 35, 1, 12},
    {T_W1_FORTE7, "wily1forte", 48, 48, 45, 5, 24, 35, 1, 12}, {T_W1_FORTE7, "damage", 32, 32, 0, 1, 16, 19, 0, 4},
    /* [RIVAL] the same fifteen of Mega Man (WF_RIVAL7 on) */
    {T_W1_FORTE7, "rockman", 32, 32, 0, 3, 16, 19, 1, BLUE7 | 6}, {T_W1_FORTE7, "rockman", 32, 32, 13, 1, 16, 19, 1, BLUE7 | 6}, {T_W1_FORTE7, "rockman", 32, 32, 19, 1, 16, 19, 1, BLUE7 | 6}, {T_W1_FORTE7, "rockman", 32, 32, 18, 1, 16, 19, 1, BLUE7 | 6},
    {T_W1_FORTE7, "rockman", 32, 32, 25, 1, 16, 19, 1, BLUE7 | 6}, {T_W1_FORTE7, "rockman", 32, 32, 31, 1, 16, 19, 1, BLUE7 | 6}, {T_W1_FORTE7, "rockman", 32, 32, 30, 1, 16, 19, 1, BLUE7 | 6},
    {T_W1_FORTE7, "rival_worn", 32, 32, 0, 5, 16, 19, 1, BLUE7 | 6}, {T_W1_FORTE7, "damage", 32, 32, 0, 1, 16, 19, 0, BLUE7 | 2},
    {T_W1_FSHOT7, "forte_buster", 32, 32, 0, 6, 16, 16, 1, 8}, {T_W1_FSHOT7, "forte_buster", 32, 32, 10, 1, 16, 16, 1, 8},
    {T_W1_FSHOT7, "buster", 32, 32, 0, 6, 16, 16, 1, BLUE7 | 6}, {T_W1_FSHOT7, "buster", 32, 32, 10, 1, 16, 16, 1, BLUE7 | 6},
    {T_W1_GUTS7, "gutsman", 64, 80, 0, 24, 40, 40, 1, 14}, {T_W1_GUTS7, "gutsman", 64, 80, 26, 2, 40, 40, 1, 14}, {T_W1_GUTS7, "damage", 32, 32, 0, 1, 8, 16, 0, 2},
    {T_W1_ROCK7, "gutsman_rock", 48, 48, 0, 1, 24, 24, 0, 8}, {T_W1_ROCK7, "gutsman_rock", 16, 16, 3, 2, 8, 8, 0, 8}, {T_W1_ROCK7, "gutsman_rock", 16, 16, 8, 2, 8, 8, 0, 8},
    {T_W1_ROCK7, "gutsman_rock", 16, 16, 13, 2, 8, 8, 0, 8},
#endif
#ifdef E7_COLS
    {T_W1_KAI7, {{0x0F, 0x30, 0x26}, {0}}}, {T_W1_KAIA7, {{0x0F, 0x30, 0x27}, {0}}},
    {T_W1_FORTE7, {{0x0F, 0x30, 0x27}, {0x0F, 0x37, 0x13}}}, {T_W1_FSHOT7, {{0}, {0x0F, 0x37, 0x13}}},
    {T_W1_GUTS7, {{0x0F, 0x15, 0x26}, {0x0F, 0x10, 0x30}}}, {T_W1_ROCK7, {{0}, {0x0F, 0x10, 0x30}}},
#endif
#ifdef E7_HOW
    {T_W1_KAI7, BIG7 | FAR7}, {T_W1_KAIA7, BIG7 | FAR7}, {T_W1_FORTE7, BIG7}, {T_W1_FSHOT7, BIG7}, {T_W1_GUTS7, BIG7 | LATE7 | TWICE7}, {T_W1_ROCK7, BIG7 | LATE7 | TWICE7},
#endif
#ifdef E7_AS
    {T_W1_FORTE7, 0x0B, 0x0F}, {T_W1_FORTE7, 0x12, 0x11}, {T_W1_FSHOT7, 0x30, 0x37}, {T_W1_GUTS7, 0x33, 0x37},   /* (a few dots) */
#endif
#ifdef E7_SPAWN                                          /* (these only bring the pictures into their rooms: w1_rails7 makes the lifts) */
    {"kaiten", M7(0x21100u), 5, 16, 12, NULL, 9}, {"kaiten", M7(0x21000u), 0, 16, 12, NULL, 9},
#endif
#ifdef E7_MORE                                           /* (the list has both bosses at 0,0) */
    {8, 22, M7(0x21200u), 216, 100}, {8, 27, M7(0x21400u), 216, 100},
#endif
#ifdef E7_CYCLES
    {8, "wily1"},
#endif
#if defined E7_TERRAIN || defined E7_CODE_OWN
enum { W1_FORTE7 = 22, W1_GUTS7 = 27, W1_SW_ROOF7 = 0x60 };   /* the pages of the two fights; the switch groups of the ceiling's rows 3-5 */
#endif
#ifdef E7_TERRAIN
/* The shutters at both ends of Bass's room (sdShatter) */
/* and Guts Man's ceiling, which comes down up to three rows: solid there (what it looks like: w1_cell7) */
static int w1_change7(int p, int x, int y, int *chip, uint16_t *attr)
{
    if (y >= 9 && y < 13 && ((x == 15 && (p == W1_FORTE7 - 1 || p == W1_FORTE7)) || (x == 0 && (p == W1_FORTE7 || p == W1_FORTE7 + 1)))) { *chip = RM7_BACK; *attr = M9_AIR; return M9_SW_SHUT; }
    if (p == W1_GUTS7 && y >= 3 && y <= 5 && x > 0 && x < 15) { *chip = 317; *attr = M9_WALL; return W1_SW_ROOF7 + y - 3; }
    return 0;
}
#endif
#ifdef E7_CHANGES
    [8] = w1_change7,
#endif
#ifdef E7_CODE_OWN
enum { W17 = MM6X_X9_MM7 + 8 };
/* ---- the stage's memory: ram7() 0-47 ---- */
enum { W1_LIGHT7, W1_DARK7, W1_CLOCK7, W1_CLOCKM7, W1_CLOCKH7, W1_SCENE7, W1_PAGE7, W1_RIDE7, W1_RIDET7, W1_OUT7, W1_DROPS7,
       W1_TEXT7, W1_CHARS7, W1_TT7, W1_NEXT7, W1_FN7, W1_FV7, W1_FWAY7, W1_FCHARGE7, W1_FSHOOT7, W1_FCOOL7, W1_FLAND7, W1_FEND7,
       W1_SHAKE7 = W1_FEND7, W1_WHITE7, W1_GHOLD7, W1_GSEAT7, W1_GY7, W1_GRAM7, W1_GHIGH7, W1_GEND7, W1_END7 = W1_GEND7 };   /* (W1_TEXT7 on: Bass's, W1_SHAKE7 on: Guts Man's) */
_Static_assert(W1_END7 <= OWN7, "Wily 1");

/* ---- the lifts on rails (TKaiten 4B0744, 4B0244) --------------------------------
 * Fourteen, each on one of nine closed ways, a letter 16 px, 1 px a frame; where the rail is dotted (chip 510 in the map's front layer) it turns over, again and
 * again, and nobody can stand on it. All begin with the scene. MM6 has a screen a page and forgets what is out of sight: a lift is where the room's clock (W1_CLOCK7)
 * puts it, and w1_rails7 makes those in view. */
typedef struct { uint8_t scene, x, y, way, at; } Rail7;  /* the demake's cells (its corner is 8 px left of them and 7 up), the way's number and its first letter, 1 on */
static const Rail7 k_w1_rail7[] = {
    {1, 104, 30, 0, 1}, {1, 113, 31, 1, 1}, {1, 121, 35, 1, 13}, {4, 194, 45, 2, 1}, {4, 200, 51, 2, 19}, {4, 202, 51, 3, 1}, {4, 213, 46, 4, 6}, {4, 219, 50, 4, 24},
    {4, 232, 48, 5, 9}, {4, 236, 48, 6, 19}, {5, 252, 29, 7, 16}, {5, 243, 37, 7, 35}, {5, 244, 28, 7, 55}, {5, 250, 24, 8, 9}};
static const char *const k_w1_way7[] = {"rrrrrddddddddllllluuuuuuuu", "rrrrrrrrddddlllllllluuuu", "rrrrdddrrrrrddllldddlllllluuuuuuuu", "rrrrrrrrrrrddllllllllllluu",
    "rrrrrruurrrrrrrddddddllllllllllllluuuu", "rrrrddddddddlllluuuuuuuu", "rrrrddddddlllluuuuuu", "rrrrrrrrddddddddddddddddllllllllluuuuurrrrrruuuullllluuuuuuu", "rrdddddddddlluuuuuuuuu"};
enum { W1_RAILS7 = sizeof k_w1_rail7 / sizeof k_w1_rail7[0], W1_LIFT7 = 1 };
static int w1_scene7(int p) { return p <= 8 ? 1 : p >= 15 && p <= 18 ? 4 : p == 19 || p == 20 ? 5 : 0; }   /* 1 + the demake's scene with lifts on that page */
static int32_t w1_clock7(void) { const uint8_t *m = ram7(); return m[W1_CLOCK7] | m[W1_CLOCKM7] << 8 | (int32_t)m[W1_CLOCKH7] << 16; }
static void w1_set_clock7(int32_t t) { uint8_t *m = ram7(); if (t < 0) t = 0; m[W1_CLOCK7] = (uint8_t)t; m[W1_CLOCKM7] = (uint8_t)(t >> 8); m[W1_CLOCKH7] = (uint8_t)(t >> 16); }
static int w1_dotted7(int x, int y)                      /* the rail there, in the demake's px */
{
    const Rm7Map *m = mm6_rm7_map(8);
    return m && m->chip[1][(y >> 4) * m->w + (x >> 4)] == 510;
}
/* lift n at time t: the middle of what he stands on, page p's px; turned: the frames since it began to turn over, -1 it does not. Gives the way it goes */
static int w1_rail_at7(int n, int32_t t, int p, int *x, int *y, int *turned)
{
    const Rail7 *r = &k_w1_rail7[n];
    const char *way = k_w1_way7[r->way];
    const int len = (int)strlen(way);
    int X = r->x * 16 + 8, Y = r->y * 16 + 9, gx = 0, gy = 0, i = r->at - 1, d = (int)(t % (16 * len));   /* (the picture's middle) */
#define WAY7(n) const char c = way[i % len]; const int by = (n); X += ((c == 'r') - (c == 'l')) * by; Y += ((c == 'd') - (c == 'u')) * by
    for (; d >= 16; d -= 16, ++i) { WAY7(16); }
    { WAY7(d); }
    if (!mm6x9_grid(W17, p, &gx, &gy)) gx = p;
    *x = p * 256 + X - gx * 256; *y = tall_y7(p, Y - 4 - gy * 224 + 16);
    const int go = way[i % len];
    for (*turned = -1, i += len; *turned < 16 * len && w1_dotted7(X, Y); ++*turned) {   /* (back along the way) */
        if (!d) { d = 16; if (--i < 0) i += len; }
        --d; { WAY7(-1); }
    }
#undef WAY7
    return go;
}
static int w1_kai_type7(int n) { return k_w1_rail7[n].scene == 5 ? T_W1_KAIA7 : T_W1_KAI7; }
static int w1_kai_cell7(int turned, int on)
{
    static const uint8_t turn[8] = {2, 4, 6, 8, 10, 12, 14, 0};
    return (turned >= 0 ? turn[turned / 3 % 8] : on ? 16 : 0) + R(0xF3) % 20 / 10;
}
static void ai_w1_kai7(Obj *o)
{
    uint8_t *m = ram7();
    const int n = o->aux, p = R(O_XPAGE), ride = en_rider(o);
    const int32_t x0 = o->x, y0 = o->y;
    int x, y, turned;
    W(O_INBOX + o->slot, 0); o->right = 0;
    if (o->phase != W1_LIFT7 || n >= W1_RAILS7 || k_w1_rail7[n].scene != w1_scene7(p)) { o->fate = 2; o->hidden = 1; o->cls = 0; return; }
    if (R(0x58)) return;
    (void)w1_rail_at7(n, w1_clock7(), p, &x, &y, &turned);
    if (y < 2 || y > 246) { o->fate = 2; o->hidden = 1; o->cls = 0; return; }   /* (w1_draw7 shows what still is to be seen of it) */
    o->x = x * 256; o->y = y * 256; o->hidden = 0;
    const int on = ride && turned < 0;
    en_hold(o, w1_kai_cell7(turned, on));
    if (turned >= 0) { o->cls = 0; o->timer = 0; return; }
    solid_box(o, 0x50, 28, 16);
    if (!on) { o->timer = 0; return; }
    if (!o->timer) { o->timer = 1; SFX7(etyakuti, 0x26); }
    m[W1_DARK7] = 1; m[W1_RIDE7] = (uint8_t)(n + 1); m[W1_RIDET7] = 30;
    if (abs((int)(o->x - x0)) <= 512 && abs((int)(o->y - y0)) <= 512) en_carry(o, 1, x0, y0);
}
/* once a frame: the clock of the room; the lifts in view are there. In the shaft (pages 19 and 20) he rides from one screen to the next: then the clock is put right
 * so that the lift is under his feet again */
static void w1_rails7(int k)
{
    uint8_t *m = ram7();
    const int p = R(O_XPAGE), scene = w1_scene7(p);
    int l, r;
    if (R(0x58) || !pl_alive() || R(O_TYPE) == 3) return;
    if (scene != m[W1_SCENE7]) { m[W1_SCENE7] = (uint8_t)scene; m[W1_PAGE7] = (uint8_t)p; m[W1_RIDE7] = 0; w1_set_clock7(0); }
    if (!scene) return;
    if (p != m[W1_PAGE7] && scene == 5 && !mm6_tall_on()) {
        const int n = m[W1_RIDE7] - 1;
        if (R(O_YPAGE) || (p > m[W1_PAGE7] ? R(O_Y) < 0xB0 : R(O_Y) > 0x50)) return;   /* (still changing) */
        if (n >= 0) {
            int x, y, turned;
            const int go = w1_rail_at7(n, w1_clock7(), p, &x, &y, &turned), off = R(O_Y) + HEAD + 8 - y;
            if (abs(off) < 48 && (go == 'u' || go == 'd')) w1_set_clock7(w1_clock7() + (go == 'u' ? -off : off));
        }
    } else w1_set_clock7(w1_clock7() + 1);
    m[W1_PAGE7] = (uint8_t)p;
    if (m[W1_RIDET7]) --m[W1_RIDET7]; else m[W1_RIDE7] = 0;
    en_sides(&l, &r);
    for (int n = 0; n < W1_RAILS7; ++n) {
        int x, y, turned, there = 0;
        if (k_w1_rail7[n].scene != scene) continue;
        (void)w1_rail_at7(n, w1_clock7(), p, &x, &y, &turned);
        if (x < CAM_X - l - 40 || x > CAM_X + 256 + r + 40 || y < 2 || y > 246) continue;
        for (int q = FIRST_SLOT; q <= LAST_SLOT && !there; ++q) there = en_slot_kind(q) == w1_kai_type7(n) && R(O_PHASE + q) == W1_LIFT7 && R(O_AUX + q) == n;
        if (there) continue;
        const int s = en_spawn(k, (unsigned)w1_kai_type7(n), x, y, 0);
        if (s >= 0) { W(O_PHASE + s, W1_LIFT7); W(O_AUX + s, n); }
    }
}
static int w1_up7(int s) { (void)s; return R(O_XPAGE) == 19 && ram7()[W1_RIDE7]; }
/* those whose middle is past the picture's upper or lower edge, where MM6 keeps no object */
static void w1_draw7(int k, int s)
{
    const int p = R(O_XPAGE);
    (void)k;
    if (ram7()[W1_WHITE7]) {                             /* Guts Man's end (4CC878): 16 frames all is white */
        for (int i = 0; i < 16; ++i) W(0x0360 + i, 0x30);
        W(0x0370, 0x30); W(0x46, 1);
    }
    if (w1_scene7(p) != 5 || R(0x58) || ram7()[W1_PAGE7] != p) return;
    for (int n = 0; n < W1_RAILS7; ++n) {
        int x, y, turned;
        if (k_w1_rail7[n].scene != 5) continue;
        (void)w1_rail_at7(n, w1_clock7(), p, &x, &y, &turned);
        if ((y < 2 && y > -20) || (y > 246 && y < 252)) jk_put7(s, w1_kai_type7(n), w1_kai_cell7(turned, 0), x - CAM_X, y - mm6_tall_low(), 0);
    }
}

/* ---- the lights (pc/wily1.pc) ----------------------------------------------------
 * They go out while somebody rides on a lift or stands on one of these plates (TPanel 4B0DC0: nothing is to be seen of one), in 15 frames, and come back in 8 */
static const uint8_t k_w1_plate7[][3] = {                /* cells of the map: x, y, how many */
    {137, 23, 5}, {142, 21, 6}, {148, 26, 3}, {154, 25, 6}, {160, 27, 4}, {164, 24, 3}, {167, 26, 4}, {174, 26, 12}, {176, 18, 3}, {179, 20, 7},
    {201, 46, 3}, {216, 52, 10}, {243, 51, 3}, {251, 40, 1}, {253, 40, 1}, {245, 31, 3}, {242, 18, 4}};
static void w1_plate_each7(void)
{
    int gx, gy, x, y;
    if (!pl_alive() || R(0x58) || R(O_YPAGE) || R(0x94) == 7 || R(0x94) == 4 || !mm6x9_grid(W17, R(O_XPAGE), &gx, &gy)) return;
    en_player_pos(&x, &y);
    mm6_tall_at(&x, &y);
    if (!mm6x9_grid(W17, x >> 8, &gx, &gy)) return;
    x = (x & 255) + gx * 256; y = y + HEAD - 16 + gy * 224;
    for (unsigned i = 0; i < sizeof k_w1_plate7 / sizeof k_w1_plate7[0]; ++i)
        if (abs(y - k_w1_plate7[i][1] * 16) <= 4 && x >= k_w1_plate7[i][0] * 16 - 4 && x < (k_w1_plate7[i][0] + k_w1_plate7[i][2]) * 16 + 4) ram7()[W1_DARK7] = 1;
}
static void w1_lights7(void)
{
    uint8_t *m = ram7();
    if (m[W1_DARK7]) { if (m[W1_LIGHT7] < 15) ++m[W1_LIGHT7]; } else m[W1_LIGHT7] = (uint8_t)(m[W1_LIGHT7] > 2 ? m[W1_LIGHT7] - 2 : 0);
    m[W1_DARK7] = 0;
}
static int w1_glow7(int s, int n, int page, unsigned t) { (void)s; (void)n; (void)page; (void)t; const int l = ram7()[W1_LIGHT7] / 5; return l > 2 ? 2 : l; }

/* ---- what is drawn over the map: Bass's words, Guts Man's ceiling ------------------
 * As Slash Man's trees (mm6_b7_slash_tree.h): the letters are tiles in slots the screen has free. What Bass says: up to 24 letters a line */
#define W1_TALK7 {{"SO WE MEET AGAIN...", "WILY MAY FEAR YOU. BUT", "I ALONE AM ENOUGH!"}, {"PREPARE YOURSELF.", "MEGA MAN!!", ""}, {"DRAT!", "I WITHDRAW FOR TODAY!!", ""}}
enum { W1_LETTERS7 = 32 };
static struct { uint8_t n, tile[W1_LETTERS7][16], slot[W1_LETTERS7]; char c[W1_LETTERS7]; } s_w1words7;   /* (made once from text.bmp, the slots anew each frame; 0: black) */
static int w1_letter7(char c) { return c >= 'A' && c <= 'O' ? 65 + c - 'A' : c >= 'P' && c <= 'Z' ? 80 + c - 'P' : c == '.' ? 91 : c == '!' ? 196 : -1; }   /* its place in text.bmp */
static int w1_glyph7(char c) { int i = s_w1words7.n; while (i > 0 && s_w1words7.c[i] != c) --i; return i; }
static void w1_letters7(void)
{
    static const char *const talk[3][3] = W1_TALK7;
    int w = 0, h = 0;
    const uint8_t *t = mm6_rm7_sheet("text", &w, &h);
    for (int l = 0; l < 9; ++l) for (const char *q = talk[l / 3][l % 3]; *q; ++q) {
        const int g = w1_letter7(*q);
        if (g < 0 || w1_glyph7(*q) || s_w1words7.n == W1_LETTERS7 - 1) continue;
        const int i = ++s_w1words7.n;
        s_w1words7.c[i] = *q;
        for (int j = 0; j < 64 && t && w == 128 && h > g / 16 * 8 + 7; ++j)   /* (white is colour 2 of that page's first row) */
            if (t[(g / 16 * 8 + (j >> 3)) * w + g % 16 * 8 + (j & 7)] == 0x30) s_w1words7.tile[i][8 + (j >> 3)] |= (uint8_t)(0x80 >> (j & 7));
    }
}
/* The box is black over the lines 0-63 of Bass's room (4B1424). The ceiling (sub_4B38DC): its two rows of chips, W1_DROPS7 rows further down */
static int w1_cell7(int s, int page, int x16, int y16, uint8_t t[4], uint8_t *pal)
{
    static const char *const talk[3][3] = W1_TALK7;
    const uint8_t *m = ram7();
    const int n = m[W1_TEXT7], down = m[W1_DROPS7];
    if (page == W1_GUTS7 && down && x16 > 0 && x16 < 15 && y16 > 1 && y16 <= down + 2) return mm6x9_cell(s, page, x16, y16 < down + 2 ? 1 : 2, t, pal) < 0 ? 0 : 2;
    if (page != W1_FORTE7 || !n || y16 > 4) return 0;
    memset(t, 0, 4); *pal = 0;
    if (n > 3 || y16 < 1 || y16 > 3 || x16 < 3 || own7(talk[n - 1], 3)) return 2;
    int at = (x16 - 3) * 2, left = m[W1_CHARS7];
    const char *q = talk[n - 1][y16 - 1];
    for (int l = 0; l < y16 - 1; ++l) left -= (int)strlen(talk[n - 1][l]);
    for (int i = 0; i < 2; ++i, ++at) if (at < left && at < (int)strlen(q)) t[2 + i] = s_w1words7.slot[w1_glyph7(q[at])];
    return 2;
}
static void w1_sent7(int k, int s)                       /* after each upload of MM6's */
{
    const int page = R(0x57), words = page == W1_FORTE7 && ram7()[W1_TEXT7];
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len);
    uint64_t used[4], lent[4] = {0};
    if (!chr || len < 0x1000 || R(0x58)) return;
    if ((page != W1_FORTE7 && page != W1_GUTS7) || R(0x56)) { if (mm6x7_lent()) mm6x7_lend(k, NULL); return; }
    if (words) {
        int n = 0;
        if (!s_w1words7.n) w1_letters7();
        mm6x7_used(k, page * 256 - 16, page * 256 + 256 + 24, used);
        for (int i = 1; i <= s_w1words7.n; ++i) {
            while (++n < 256 && used[n >> 6] >> (n & 63) & 1);
            s_w1words7.slot[i] = (uint8_t)(n < 256 ? n : 0);
            if (n < 256) lent[n >> 6] |= 1ull << (n & 63);
        }
        if (en_trace() && n > 255) fprintf(stderr, "[wily1] page %d: no slots left\n", page);
    }
    if (words || (page == W1_GUTS7 && ram7()[W1_DROPS7])) mm6x7_lend(k, lent); else if (mm6x7_lent()) mm6x7_lend(k, NULL);
    for (int i = 1; words && i <= s_w1words7.n; ++i) {
        const unsigned at = s_w1words7.slot[i] * 16u;
        if (at && memcmp(chr + at, s_w1words7.tile[i], 16)) for (unsigned b = 0; b < 16; ++b) cyc_mod_chr_poke((uint16_t)(at + b), s_w1words7.tile[i][b]);
    }
    for (int c = 0; c < 6 * 16; ++c) {                   /* (that far down either comes; what is not of it: as the map has it) */
        uint8_t t[4], pal;
        if (page == W1_GUTS7 && !ram7()[W1_DROPS7]) break;
        if (w1_cell7(s, page, c & 15, c >> 4, t, &pal) || (page == W1_FORTE7 && c < 5 * 16 && mm6x9_cell(s, page, c & 15, c >> 4, t, &pal) >= 0)) tr_put7((unsigned)(R(0xFA) & 1) * 0x400u, c & 15, c >> 4, t, pal, 7);
    }
}
#include "mm6_b7_forte.h"
#include "mm6_b7_guts.h"
/* ---- the stage's rules ----------------------------------------------------------- */
/* Bass's room: its left shutter shuts behind him, the right one opens when Bass is gone (game.fb_C34, 4B1F01) */
static void w1_gates7(int k, int s)
{
    const int p = R(O_XPAGE), x = R(O_X), high = abs(R(O_Y) - 184) <= 56;
    if (!s_st[s].ok) ram7()[W1_OUT7] = 1;                /* (no enemies: nothing to beat) */
    if (!pl_alive() || R(O_YPAGE) || R(0x58) || R(0xF9)) return;
    if (p == W1_FORTE7 - 1 || p == W1_FORTE7) mini_gate(k, W1_FORTE7 - 1, W1_FORTE7, 0, 9, high && (p < W1_FORTE7 ? x >= 0xD0 : x < 0x18), 0);
    if (p == W1_FORTE7 || p == W1_FORTE7 + 1) mini_gate(k, W1_FORTE7, W1_FORTE7 + 1, 0, 9, high && (p == W1_FORTE7 ? x >= 0xD0 && ram7()[W1_OUT7] : x < 0x18), 0);
}
static void w1_tick7(int k, int s)
{
    if (mm6_coop_leading()) return;
    for (int i = 0; i < 3; ++i) if (ram7()[W1_DROPS7] <= i && mm6x_group_on(k, W1_SW_ROOF7 + i)) mm6_crossover_unswitch_group(k, W1_SW_ROOF7 + i);
    if (ram7()[W1_SHAKE7]) {                             /* (two frames each) */
        if (R(0xF3) & 1) --ram7()[W1_SHAKE7];
        W(SHAKE_Y, ram7()[W1_SHAKE7] & 1);
    }
    if (ram7()[W1_WHITE7]) --ram7()[W1_WHITE7];
    w1_lights7(); w1_rails7(k); w1_gates7(k, s);
}
/* Bass's shutter shuts behind him, he does not stay in it: a few pixels on (else its cells are open and no wall for Bass) */
static void w1_enter7(void)
{
    if (R(O_XPAGE) != W1_FORTE7 || R(O_YPAGE) || R(0x58) || R(0xF9) || !pl_alive() || ram7()[W1_OUT7] || CAM_X != W1_FORTE7 * 256) return;
    if (R(O_X) < 0x18) W(O_X, R(O_X) + 1);
}
static void w1_each7(int k, int s) { (void)s; w1_enter7(); cl_wind7(k); w1_plate_each7(); w1_next7(); w1_guts_each7(); }
#endif
#ifdef E7_STAGES
    [8] = {.tick = w1_tick7, .each = w1_each7, .up = w1_up7, .glow = w1_glow7, .cell = w1_cell7, .sent = w1_sent7, .draw = w1_draw7},
#endif
