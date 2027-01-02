/* [MM7] Cloud Man's stage (cloud), from Rockman 7 FC: its enemies, its rooms' machinery and Cloud Man. Sections as mm6_e7.h's, read with them
 * (mm6_e7_all.h). What the demake's program does and where: tools/crossover/mm7/STAGE_cloud.md. */
#ifdef E7_ENUM
       T_CL_KOGO7, T_CL_TERU7, T_CL_KUMO7, T_CL_PIPI7, T_CL_FAN7, T_CL_SPARK7, T_CL_FLOOR7, T_CL_PROTO7, T_CL_FORCE7, T_CL_RAIN7, T_CL_STORM7,
       T_CL_CLOUD7, T_CL_BOLT7,
#endif
#ifdef E7_MASTERS                                        /* (his own entrance: cl_intro7; these are its end and his pose) */
    {MM6X_X9_MM7 + 4, T_CL_CLOUD7, 72, 23, {0}, {0}, {0}, {0}, {0}, 0, 5, {{9, 1}, {9, 2}, {9, 6}, {9, 8}, {9, 1}}},
#endif
#ifdef E7_MATES
    {MM6X_X9_MM7 + 4, T_CL_RAIN7}, {MM6X_X9_MM7 + 4, T_CL_STORM7}, {MM6X_X9_MM7 + 4, T_CL_BOLT7}, {MM6X_X9_MM7 + 4, T_CL_FLOOR7},
#endif
#ifdef E7_ROWS
    {M7(0x8000u), T_CL_KOGO7, 15, 20, 0, "MM7 thunder acorn", 2, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x8100u), T_CL_TERU7, 15, 31, 0, "MM7 weather doll", 0x7F, 1, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x8200u), T_CL_KUMO7, 24, 16, 0, "MM7 cloud lift", 0x7F, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x8300u), T_CL_PIPI7, 24, 38, 0, "MM7 egg bird", 2, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x8400u), T_CL_FAN7, 36, 42, 0, "MM7 fan robot", 8, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x8500u), T_CL_SPARK7, 16, 16, 0, "MM7 sparks", 0x7F, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x8600u), T_CL_FLOOR7, 48, 16, 0, "MM7 falling floor", 0x7F, 0, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x8700u), T_CL_PROTO7, 16, 24, 0, "Proto Man", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x8800u), T_CL_FORCE7, 44, 28, 0, "MM7 somersaulter (orange)", 4, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x8900u), T_CL_RAIN7, 8, 8, 0, "MM7 rain and snow", 0x7F, 0, 0, {0, 0, 0, 0}, 0, 0, -1, 0},
    {M7(0x8A00u), T_CL_STORM7, 8, 8, 0, "MM7 storm", 0x7F, 0, 0, {0, 0, 0, 0}, 0, 0, -1, 0},
    {M7(0x8B00u), T_CL_CLOUD7, 16, 32, 0, "Cloud Man", 28, 4, -23, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x8C00u), T_CL_BOLT7, 14, 32, 0, "MM7 lightning", 0x7F, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
#endif
#ifdef E7_CASES
    case T_CL_KOGO7: return ai_cl_kogo7;
    case T_CL_TERU7: return ai_cl_teru7;
    case T_CL_KUMO7: return ai_cl_kumo7;
    case T_CL_PIPI7: return ai_cl_pipi7;
    case T_CL_FAN7: return ai_cl_fan7;
    case T_CL_SPARK7: return ai_cl_spark7;
    case T_CL_FLOOR7: return ai_cl_floor7;
    case T_CL_PROTO7: return ai_cl_proto7;
    case T_CL_FORCE7: return ai_force7;
    case T_CL_RAIN7: case T_CL_STORM7: return ai_cl_rain7;
    case T_CL_CLOUD7: return ai_cl_cloud7;
    case T_CL_BOLT7: return ai_cl_bolt7;
#endif
/* The bolt's pictures: its head, a piece of its tail, room for the head with one to three pieces and for two and three pieces alone (E7_MADE) */
#define CL_BOLT_PICS(t, rows) {t, "kogorou", 32, 32, 10, 1, 16, 16, 0, rows}, {t, "kogorou", 32, 16, 16, 1, 16, 8, 0, rows}, \
    {t, "kogorou", 32, 16, 16, 1, 16, 8, 0, rows}, {t, "kogorou", 32, 16, 16, 1, 16, 8, 0, rows}, {t, "kogorou", 32, 16, 16, 1, 16, 8, 0, rows}, \
    {t, "kogorou", 32, 16, 16, 1, 16, 8, 0, rows}, {t, "kogorou", 32, 16, 16, 1, 16, 8, 0, rows}
/* The weather's: rain 0-2 and snow 3-6 as they are, room for the whole screen's and for a side's */
#define CL_RAIN_PICS(t) {t, "weather", 32, 32, 0, 7, 0, 0, 0, 2}, {t, "weather", 32, 32, 0, 7, 0, 0, 0, 2}, {t, "weather", 32, 32, 0, 7, 0, 0, 0, 2}
#ifdef E7_PICS
    {T_CL_KOGO7, "kogorou", 32, 32, 0, 10, 16, 17, 0, 12}, CL_BOLT_PICS(T_CL_KOGO7, 8),
    {T_CL_TERU7, "teruteru", 32, 32, 0, 25, 15, 15, 1, 12},
    {T_CL_KUMO7, "kumo", 32, 32, 0, 2, 16, 14, 0, 6}, {T_CL_KUMO7, "kumo", 32, 32, 4, 2, 16, 14, 0, 12}, {T_CL_KUMO7, "kumo", 32, 32, 6, 2, 16, 14, 0, 4},
    {T_CL_KUMO7, "kumo", 32, 32, 8, 4, 16, 14, 0, 12}, {T_CL_KUMO7, "kumo", 16, 16, 4, 1, 8, 8, 0, 8}, {T_CL_KUMO7, "kumo", 16, 16, 5, 1, 8, 8, 0, 8},
    {T_CL_PIPI7, "derapipi", 32, 48, 0, 2, 16, 23, 1, 6}, {T_CL_PIPI7, "derapipi", 32, 48, 2, 4, 16, 12, 1, 4}, {T_CL_PIPI7, "dera_egg", 32, 32, 0, 1, 16, 16, 0, 2},
    {T_CL_PIPI7, "dera_egg", 16, 32, 2, 2, 8, 16, 0, 2}, {T_CL_PIPI7, "dera_small", 16, 16, 0, 4, 8, 8, 1, 4},
    {T_CL_FAN7, "bohuu", 48, 48, 0, 8, 24, 26, 1, 4},
    {T_CL_SPARK7, "cloud_biribiri", 32, 64, 0, 4, 16, 32, 1, 12},
    {T_CL_FLOOR7, "cloudasiba", 48, 16, 0, 1, 24, 8, 0, 8},
    {T_CL_PROTO7, "blues", 32, 32, 0, 4, 16, 16, 1, 6},
    {T_CL_FORCE7, "pforce_a", 48, 48, 0, 5, 24, 33, 1, 4},
    CL_RAIN_PICS(T_CL_RAIN7), CL_RAIN_PICS(T_CL_STORM7),
    {T_CL_CLOUD7, "cloudman", 48, 48, 0, 12, 24, 25, 1, 14}, {T_CL_CLOUD7, "cloudman", 48, 48, 12, 1, 24, 25, 1, 10}, {T_CL_CLOUD7, "cloudman", 48, 48, 13, 4, 24, 25, 1, 14}, {T_CL_CLOUD7, "damage", 32, 32, 0, 1, 16, 16, 0, 8},
    CL_BOLT_PICS(T_CL_BOLT7, 4), {T_CL_BOLT7, "cloud_thunder", 32, 32, 0, 36, 16, 16, 1, 6},
#endif
#ifdef E7_COLS
    {T_CL_KOGO7, {{0x0F, 0x30, 0x23}, {0x0F, 0x30, 0x27}}}, {T_CL_TERU7, {{0x0F, 0x30, 0x23}, {0x0F, 0x30, 0x27}}},
    {T_CL_KUMO7, {{0x0F, 0x30, 0x26}, {0x0F, 0x30, 0x11}}}, {T_CL_PIPI7, {{0x0F, 0x30, 0x14}, {0}}}, {T_CL_FAN7, {{0x0F, 0x30, 0x15}, {0}}},
    {T_CL_SPARK7, {{0x0F, 0x30, 0x27}, {0x0F, 0x30, 0x2C}}}, {T_CL_FLOOR7, {{0}, {0x0F, 0x30, 0x22}}}, {T_CL_PROTO7, {{0x0F, 0x05, 0x10}, {0}}},
    {T_CL_FORCE7, {{0x0F, 0x30, 0x27}, {0}}},
    {T_CL_CLOUD7, {{0x0F, 0x30, 0x27}, {0x0F, 0x30, 0x22}}}, {T_CL_BOLT7, {{0x0F, 0x30, 0x27}, {0}}},
#endif
#ifdef E7_HOW
    {T_CL_TERU7, BIG7}, {T_CL_FAN7, BIG7}, {T_CL_KUMO7, BIG7 | FARTHER7}, {T_CL_RAIN7, FARTHER7}, {T_CL_STORM7, BIG7 | LATE7 | FARTHER7},
    {T_CL_CLOUD7, BIG7 | LATE7}, {T_CL_BOLT7, BIG7 | LATE7}, {T_CL_FLOOR7, BIG7 | LATE7},
#endif
#ifdef E7_AS
    {T_CL_KUMO7, 0x23, 0x26}, {T_CL_KUMO7, 0x21, 0x11}, {T_CL_RAIN7, 0x32, 0x30}, {T_CL_STORM7, 0x32, 0x30},
#endif
#ifdef E7_MADE
    if (type == T_CL_KOGO7 || type == T_CL_BOLT7) {      /* the bolt, from its middle */
        Mm2Frame *f = &s_frame[first + (type == T_CL_KOGO7 ? 10 : 0)];
        for (int i = 2; i < 7; ++i) {                    /* 2-4: the head and i - 1 pieces over it; 5, 6: two and three pieces */
            const int head = i < 5, pieces = head ? i - 1 : i - 3;
            f[i].spr = MM6_EN9X_SBASE + s_ns; f[i].n = 0;
            for (int j = head ? 0 : 1; j <= pieces; ++j) {
                const Mm2Frame *from = &f[j ? 1 : 0];
                const int dy = head ? 8 * pieces - (j ? 8 + 16 * j : 0) : 16 * j - 8 * pieces - 8;
                for (int q = 0; q < from->n; ++q) {
                    if (s_ns == MAXS) return 0;
                    s_spr[s_ns] = s_spr[from->spr - MM6_EN9X_SBASE + (unsigned)q]; s_sg[s_ns] = s_sg[from->spr - MM6_EN9X_SBASE + (unsigned)q];
                    s_spr[s_ns].y = (int8_t)(s_spr[s_ns].y + dy); ++s_ns; f[i].n++;
                }
            }
        }
    }
    if (type == T_CL_RAIN7 || type == T_CL_STORM7) {     /* The demake lays its 32 x 32 picture over the whole screen; here one piece of it in each of some cells */
        Mm2Frame *f = &s_frame[first];
        for (int i = 7; i < 21; ++i) {
            const int side = i >= 14, pic = (i - 7) % 7, step = pic < 3 ? pic : pic - 3;
            const Mm2Frame *from = &f[pic];
            f[i].spr = MM6_EN9X_SBASE + s_ns; f[i].n = 0;
            for (int r = 0; r < 7 && from->n; ++r)
                for (int j = 0; j < (side ? 2 : 4); ++j) {
                    const int c = side ? (r + j * 2 + step) % 3 : (r * 3 + j * 2 + step) & 7, q = (r + j * 2) % from->n;
                    if (s_ns == MAXS) return 0;
                    s_sg[s_ns] = s_sg[from->spr - MM6_EN9X_SBASE + (unsigned)q];
                    Mm2Spr *o = &s_spr[s_ns++];
                    *o = s_spr[from->spr - MM6_EN9X_SBASE + (unsigned)q];
                    o->x = (int8_t)(o->x + c * 32 - (side ? 48 : 128)); o->y = (int8_t)(o->y + r * 32 - 112); f[i].n++;
                }
        }
    }
#endif
#ifdef E7_PARS
static int cl_teru_par7(const char *a, int room) { (void)room; return strstr(a, "Rain") != NULL; }
static int cl_kumo_par7(const char *a, int room)         /* the size of its ring up and down, 64 or 72 (4), and the angle it begins at (450: 1, 1800: 2; in 1/10 degrees) */
{
    int v[3] = {64, 64, 0};
    (void)room;
    for (int i = 0; i < 3 && *a; ++i) { v[i] = atoi(a); while (*a && *a != ',') ++a; if (*a) ++a; }
    return (v[1] > 64 ? 4 : 0) | (v[2] == 450 ? 1 : v[2] == 1800 ? 2 : 0);
}
#endif
#ifdef E7_SPAWN                                          /* (kogorou waits under the screen: a line of the room's last row is its place in the list) */
    {"kogorou", M7(0x8000u), 0, 16, -8, par_num7, 5}, {"teruteru", M7(0x8100u), 0, 15, 15, cl_teru_par7, 5}, {"kumo", M7(0x8200u), 0, 16, 14, cl_kumo_par7, 5},
    {"derapipi", M7(0x8300u), 0, 16, 23, NULL, 5}, {"bohuu", M7(0x8400u), 0, 24, 26, NULL, 5}, {"biribiri", M7(0x8500u), 0, 16, 32, par_left7, 5},
    {"cloudblues", M7(0x8700u), 0, 16, 16, NULL, 5}, {"pforce", M7(0x8800u), 0, 24, 33, NULL, 5},
#endif
#ifdef E7_MORE
#endif
#ifdef E7_CYCLES
    {4, "teruteru"}, {4, "cloudman"},
#endif
/* What Proto Man says, at most 26 letters a line (the demake's: "It's been a while. Let me tell you something good. / Special weapons are not only for
 * enemies: used in certain places they do all sorts of things.") */
#define CL_TALK7 {{"IT'S BEEN A WHILE.", "LET ME TELL YOU A TRICK.", ""}, {"SPECIAL WEAPONS ARE NOT", "JUST FOR ENEMIES. TRY", "THEM IN OTHER PLACES."}}
#if defined E7_TERRAIN || defined E7_CODE_OWN
enum { CL_SW_FLOOR7 = 13, CL_SW_TALK7 = 14 };              /* switch groups (9 is not free: SW_SHUT3): the floor's left end is there; Proto Man's words */
enum { CL_GLASS7 = 128, CL_LINE7 = 26, CL_WORDS7 = 192, CL_TALKX7 = 48 };   /* steps' names (Tile7.who): 1 + a glass cell, CL_WORDS7 + a cell of the talk's */
/* The glass of the clouds (layer 1, rooms 3 and 4: pages 16 to 21): cell n of it, 0 no more. Always the same */
static int cl_glass7(int n, int *x, int *y)
{
    static uint16_t at[CL_GLASS7][2]; static int num = -1;
    if (num < 0) {
        const Rm7Map *m = mm6_rm7_map(4);
        num = 0;
        for (int cy = 0; m && cy < m->h; ++cy)
            for (int cx = 0; cx < m->w && num < CL_GLASS7 - 1; ++cx) {
                const unsigned c = m->chip[1][cy * m->w + cx];
                if (c == 0x1C || (c >= 0x8A && c <= 0x8F)) { at[num][0] = (uint16_t)cx; at[num][1] = (uint16_t)cy; ++num; }
            }
    }
    if (n >= num) return 0;
    *x = at[n][0]; *y = at[n][1];
    return 1;
}
#endif
#ifdef E7_TERRAIN
enum { CL_OWNC7 = 0x7F00, CL_ENDC7 = CL_OWNC7 + 64 };    /* (OWN7C) a cell of the talk's; the floor's left end */
/* The floor's left end in his room (three cells: the demake's TCloudAsiba stands there); the top of Proto Man's room, where his words are */
static int cl_change7(int p, int x, int y, int *chip, uint16_t *attr)
{
    const Rm7Map *m = mm6_rm7_map(4);
    if (p == 33 && y == 13 && x >= 1 && x <= 3) { *chip = CL_ENDC7; *attr = M9_WALL; return CL_SW_FLOOR7; }
    if (p == 25 && y >= 1 && y <= 4 && m) { *chip = CL_OWNC7 + (y - 1) * 16 + x; *attr = attr7(m, 18 * 16 + x, y - 1); return CL_SW_TALK7; }
    return 0;
}
static int cl_letter7(char c)                            /* its place in text.bmp */
{
    return c >= 'A' && c <= 'O' ? 65 + c - 'A' : c >= 'P' && c <= 'Z' ? 80 + c - 'P' : c == '.' ? 91 : c == '\'' ? 92 : -1;
}
static int cl_cell7(int x, int y, int chip, int f, uint8_t px[16][16], uint8_t *who)
{
    static const char *const talk[2][3] = CL_TALK7;
    const Rm7Map *m = mm6_rm7_map(4);
    int gx, gy;
    if (!m) return 0;
    if (chip == CL_ENDC7) { mm6_rm7_cell(m, x, y, 0, RM7_BOTH, px); return 1; }   /* (as the map has it) */
    if (chip >= CL_OWNC7) {                              /* the talk's: black, the first of its two letters, both; for either text */
        const int l = (chip - CL_OWNC7) >> 4, at = ((chip & 15) * 16 - CL_TALKX7) / 8;
        int w = 0, h = 0, any = 0;
        const uint8_t *t = mm6_rm7_sheet("text", &w, &h);
        for (int i = 0; i < 256; ++i) px[i >> 4][i & 15] = 0x0F;
        for (int k = 0; k < 4 && l < 3 && at >= 0 && t && w == 128; ++k) {
            const char *s = talk[k >> 1][l];
            const int i = at + (k & 1), g = i < (int)strlen(s) ? cl_letter7(s[i]) : -1;
            if (g < 0) continue;
            any = 1;
            if (!f || (f - 1) >> 1 != k >> 1 || (k & 1) > ((f - 1) & 1)) continue;
            for (int j = 0; j < 64; ++j) if (t[(g / 16 * 8 + (j >> 3)) * w + g % 16 * 8 + (j & 7)] == 0x30) px[8 + (j >> 3)][(k & 1) * 8 + (j & 7)] = 0x30;
        }
        *who = (uint8_t)(any ? CL_WORDS7 + chip - CL_OWNC7 : 0);
        return any ? 5 : 1;
    }
    if (chip != RM7_BOTH) return 0;
    if (y == 12 && x >= 401 && x <= 403) { mm6_rm7_cell(m, x, y, 0, 0x1BB, px); return 1; }   /* (gone: sky) */
    for (int n = 0; cl_glass7(n, &gx, &gy); ++n) {
        if (gx != x || gy != y) continue;
        const int c = m->chip[1][y * m->w + x];
        *who = (uint8_t)(n + 1);                         /* 0 not to be seen, 1 near him, 2 in the snow */
        mm6_rm7_cell(m, x, y, 0, !f ? RM7_BACK : f == 2 && c >= 0x8A ? c + 16 : RM7_BOTH, px);
        return 3;
    }
    return 0;
}
#endif
#ifdef E7_CELLS
    [4] = cl_cell7,
#endif
#ifdef E7_CHANGES
    [4] = cl_change7,
#endif
#ifdef E7_CODE_OWN
/* ---- the stage's memory: ram7() 0-47 ---- */
enum { CL_SKY7, CL_WIND7, CL_WET7, CL_FLASH7, CL_ROOM7, CL_TALKS7, CL_TT7, CL_TTH7, CL_TEXT7, CL_CHARS7, CL_NEXT7, CL_MET7, CL_BT7, CL_BTH7, CL_IN7, CL_INH7, CL_ZAP7,
       CL_SEEN7, CL_SEENEND7 = CL_SEEN7 + CL_GLASS7 / 8 };
_Static_assert(CL_SEENEND7 <= OWN7, "Cloud Man's stage");
enum { CL_SUN7, CL_RAINS7, CL_SNOWS7 };                  /* CL_SKY7 ($4D0D5C) */
static int cl_last7(int p) { return p >= 33 || duel7(); }   /* his room */
static int cl_clock7(int at) { return ram7()[at] | ram7()[at + 1] << 8; }
static void cl_set7(int at, int v) { ram7()[at] = (uint8_t)v; ram7()[at + 1] = (uint8_t)(v >> 8); }
static void cl_thunder7(void) { SFX7(thunder, 0x61); ram7()[CL_FLASH7] = 16; }   /* the screen white, 2 of 4 frames ($4CC878) */
/* a player's shot in the box about it: its slot, 0 none */
static int cl_shot7(const Obj *o, int w, int h)
{
    for (int i = 1; i < 8; ++i)
        if (R(O_TYPE + i) && R(O_CLASS + i) && !R(O_YPAGE + i) && abs(px(en_get_x(i)) - px(o->x)) < w / 2 + 4 && abs(px(en_get_y(i)) - px(o->y)) < h / 2 + 4) return i;
    return 0;
}
static unsigned cl_root7(unsigned v) { unsigned r = 0; for (unsigned b = 1u << 15; b; b >>= 1) if ((r + b) * (r + b) <= v) r += b; return r; }
static void cl_aim7(Obj *o, int x, int y, int speed)     /* at that place */
{
    const int dx = x - px(o->x), dy = y - px(o->y), d = (int)cl_root7((unsigned)(dx * dx + dy * dy));
    o->vx = d ? speed * dx / d : speed; o->vy = d ? speed * dy / d : 0;
}

/* ---- lightning from above (TKogorouThunder $489C54): 8 px a frame, 2 bars; a piece more of its tail each 16 px, three at most ------------------
 * vy: its head's middle, vx: where that began. Cloud Man's (aux 1) strikes him: there it goes in, and charges him. */
enum { CB_FALL7 = 0x90, CB_IN7, CB_SPARK7, CB_BOLT7, CB_ROLL7 };
static int cl_bolt7(int k, unsigned type, int x, int y, int his)   /* x, y: its head's middle */
{
    const int s = en_spawn(k, type, x, y < 8 ? 8 : y, 0);
    if (s >= 0) { W(O_PHASE + s, CB_FALL7); en_set_speed(s, y, y); W(O_AUX + s, his); }
    return s;
}
static void cl_bolt_run7(Obj *o)
{
    const int f0 = o->kd->type == T_CL_KOGO7 ? 10 : 0;
    o->right = 0; o->vy += 8;
    int n = (o->vy - o->vx) / 16;
    if (n > 3) n = 3;
    if (o->phase == CB_IN7) {                            /* (aux: where its head struck) */
        harmless(o);
        n = 3 - (o->vy - o->aux) / 16;
        if (n <= 0) { o->fate = 2; o->hidden = 1; return; }
        const int y = o->vy - 40 - 8 * (3 - n);
        en_hold(o, f0 + (n == 1 ? 1 : 3 + n)); o->hidden = y < 0; o->y = (y < 0 ? 0 : y) * 256;
        return;
    }
    if (o->vy > 240) {                                   /* its head is out of the picture */
        const int y = o->vy - 40;
        en_hold(o, f0 + 6); shot_box(o, 2, 14, 48); o->y = y * 256;
        if (y > 246) { o->fate = 2; o->hidden = 1; }
        return;
    }
    en_hold(o, f0 + (n ? 1 + n : 0)); shot_box(o, 2, 14, 32 + 16 * n);
    { const int y = o->vy - 8 * n; o->hidden = y < 0; o->y = (y < 0 ? 0 : y) * 256; }
    if (!o->aux || (R(O_TYPE + 8) != 0x93 && !master_alive(T_CL_CLOUD7))) return;
    if (abs(R(O_X + 8) - (px(o->x) & 255)) > 16 || o->vy < R(O_Y + 8) - 18) return;
    ram7()[CL_ZAP7] = 1; SFX7(thunder, 0x61);
    child(o, px(o->x), o->vy, 0, CB_SPARK7);
    o->phase = CB_IN7; o->aux = o->vy; harmless(o);
}

/* The acorn of the clouds (TKogorou $4955E8): under the screen until he is within 64 px and 75 frames are over; up 196 px at 3 px a frame; the
 * second room's sends a bolt down from there; down at 1 1/2, swaying. vx: how high it is, in half px; aux its kind */
enum { KG_WAIT7 = 1, KG_RISE7, KG_BURN7, KG_FALL7 };
static void ai_cl_kogo7(Obj *o)
{
    if (o->phase >= CB_FALL7) { cl_bolt_run7(o); return; }
    if (!o->phase) { const int i = placed(o); if (i < 0) { o->fate = 2; return; } o->aux = param(o, i); o->phase = KG_WAIT7; o->timer = 0; o->vx = 0; }
    static const uint8_t burn[][2] = {{4, 5}, {5, 10}, {6, 13}, {7, 16}, {8, 19}, {6, 22}, {7, 25}, {8, 28}, {9, 58}};
    const int t = o->timer;
    o->right = 0; en_hold(o, room_time7() / 8 & 3);
    switch (o->phase) {
    case KG_WAIT7:
        if (t < 75) ++o->timer;
        else if (abs(player_x() - px(o->x)) < 64 && pl_alive()) { o->phase = KG_RISE7; o->timer = 0; }
        break;
    case KG_RISE7: o->vx += 6; if (o->vx >= 392) { o->phase = o->aux ? KG_BURN7 : KG_FALL7; o->timer = 0; } break;
    case KG_BURN7: {
        int i = 0;
        while (i < 8 && t >= burn[i][1]) ++i;
        en_hold(o, burn[i][0]);
        if (t == 5) SFX7(thunder, 0x61);
        if (t == 28) cl_bolt7(o->stage, T_CL_KOGO7, px(o->x), px(o->y) + 31, 0);
        if (++o->timer >= 58) { o->phase = KG_FALL7; o->timer = 0; }
        break;
    }
    default:
        o->vx -= 3; ++o->timer;
        o->x -= 16 * (sin256(o->timer * 7 % 360 * 65536 / 360) - sin256(t * 7 % 360 * 65536 / 360));
        if (o->vx <= 0) { o->x += 16 * sin256(o->timer * 7 % 360 * 65536 / 360); o->vx = 0; o->phase = KG_WAIT7; o->timer = 0; }
    }
    const int y = 257 - o->vx / 2;
    o->hidden = y > 246;
    o->y = (o->hidden ? 232 : y) * 256;
    if (o->hidden) { harmless(o); return; }
    box(o, 1, 2, 15, 20);
    (void)en_take_hits(o);
}

/* The doll that makes the weather (TTeruteru $4959BC): bobs over 48 px; the first shot, whatever it is, brings rain; where it rains only the Freeze
 * Cracker does something, snow. It turns over, waits 30 frames and falls away. Nothing destroys it. vy: the height of its place, or its speed */
enum { TR_BOB7 = 1, TR_TURN7, TR_FALL7 };
static void ai_cl_teru7(Obj *o)
{
    uint8_t *sky = &ram7()[CL_SKY7];
    const uint8_t v = R(O_INBOX + o->slot);
    if (!o->phase) {
        const int i = placed(o);
        o->aux = i >= 0 && param(o, i);
        if (*sky > (o->aux ? CL_RAINS7 : CL_SUN7)) { o->fate = 2; o->hidden = 1; return; }
        o->phase = TR_BOB7; o->timer = 0; o->vy = px(o->y); o->vx = 0;
    }
    en_face_player(o); o->hp = 0x7F;
    const int t = o->timer++;
    if (o->phase == TR_BOB7) {
        box(o, 1, 1, 15, 31); W(O_INBOX + o->slot, 0);
        o->timer = (t + 1) % 72;
        o->y = o->vy * 256 - 24 * sin256(t * 65536 / 72);
        en_hold(o, (o->aux || *sky ? 15 : 0) + (room_time7() / 8 & 3));
        if (!v || v == 0x20 || v == 0x30 || v == 0x40) return;
        if (*sky == CL_SUN7) *sky = CL_RAINS7; else if (*sky == CL_RAINS7 && hit7(v, 2)) *sky = CL_SNOWS7; else return;
        SFX7(athit, 0x35); o->phase = TR_TURN7; o->timer = 0; o->vy = 0;
        return;
    }
    shot_box(o, 1, 15, 31);
    if (o->phase == TR_TURN7) {
        const int snow = *sky == CL_SNOWS7, n = t / 8, last = snow ? 4 : 9;
        en_hold(o, n >= last ? (snow ? 24 : 10) : (snow ? 20 : 5) + n);
        if (t >= last * 8 + 30) { o->phase = TR_FALL7; o->timer = 0; }
        return;
    }
    en_hold(o, *sky == CL_SNOWS7 ? 24 : 10);
    o->y += o->vy; if (o->vy < 7 * 256) o->vy += 32;
}

/* The cloud he can stand on (TKumo $495D28): round and round, 0.7 degrees a frame, 64 px to the sides, 64 or 72 up and down. Freeze Cracker: ice for
 * 120 frames, then the bare machine; Thunder Bolt: it hurts for 300. Other shots go through. vx: the angle in 1/10 degrees; vy: the state's time */
enum { KU_CLOUD7 = 1, KU_ICE7, KU_BARE7, KU_LIVE7, KU_LUMP7 = 0x90 };
static void cl_ring7(const Obj *o, int32_t *x, int32_t *y)
{
    const int a = o->vx * 65536 / 3600;
    *x = 64 * sin256(a + 16384); *y = (o->aux & 4 ? 72 : 64) * sin256(a);
}
static void ai_cl_kumo7(Obj *o)
{
    if (o->phase == KU_LUMP7) {                          /* a lump of its ice ($48CAF0) */
        harmless(o); o->right = 0; en_hold(o, 10 + (o->aux & 1));
        o->x += o->vx; o->y += o->vy; if (o->vy < 0x500) o->vy += 0x40;
        if (!o->timer && o->vy > 0 && solid7(o, 0, 8)) { o->timer = 1; o->vy = -0x300; }
        o->hidden = R(0xF3) % 6 >= 3;
        return;
    }
    if (!o->phase) {
        static const uint16_t a[4] = {0, 450, 1800, 0};
        const int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        int32_t x, y;
        o->aux = param(o, i); o->vx = a[o->aux & 3]; o->vy = 0; o->phase = KU_CLOUD7;
        /* The third one begins at its left just when he rides the second to its right: so they meet, 6 to 23 px apart. A wide view shows it sooner,
         * and they went round 70 px and more apart for good: then it begins opposite the second one's place */
        if ((o->aux & 3) == 2 && px(o->x) > (R(0x57) << 8 | R(0x56)) + 256 + 24) for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s)
            if (s != o->slot && en_slot_kind(s) == T_CL_KUMO7 && R(O_PHASE + s) && R(O_PHASE + s) < KU_LUMP7 && abs(px(en_get_x(s)) - px(o->x)) < 320) o->vx = (int16_t)(((R(O_VX + s) << 8 | R(O_VXSUB + s)) + 1800) % 3600);
        cl_ring7(o, &x, &y); o->x += x; o->y += y;
    }
    const int32_t x0 = o->x, y0 = o->y;
    const int live = o->phase == KU_LIVE7, f = R(0xF3) / 5;
    int on = live ? 0 : en_oneway(o);
    int32_t ax, ay, bx, by;
    if (on) o->timer = 3;                                /* (on its way down he is a pixel over it now and then: carried all the same) */
    else if (o->timer && !live && R(0x94) != 7) {
        int hx, hy;
        en_player_pos(&hx, &hy);
        --o->timer; on = abs(hx - px(o->x)) < 24 && px(o->y) - hy >= 18 && px(o->y) - hy <= 21;
    } else o->timer = 0;
    if (live) shot_box(o, 1, 24, 16); else { o->hitbox = (uint8_t)en_hitbox(24, 16); W(O_INBOX + o->slot, 0); }
    cl_ring7(o, &ax, &ay); o->vx = (o->vx + 7) % 3600; cl_ring7(o, &bx, &by);
    o->x += bx - ax; o->y += by - ay;
    en_carry(o, on, x0, y0);
    o->right = 0;
    switch (o->phase) {
    case KU_CLOUD7: {
        const int s = cl_shot7(o, 24, 20);
        en_hold(o, (ram7()[CL_SKY7] == CL_RAINS7 ? 6 : 0) + (f & 1));
        if (s && hit7(0xE1, 2)) { o->phase = KU_ICE7; o->vy = 0; W(O_TYPE + s, 0); W(O_INDEX + s, 0xFF); SFX7(floorfreeze, 0x3B); }
        else if (s && hit7(0xE1, 4)) { o->phase = KU_LIVE7; o->vy = 0; SFX7(thunder, 0x61); }
        break;
    }
    case KU_ICE7:
        en_hold(o, 2 + (f & 1));
        if (++o->vy < 120) break;
        o->phase = KU_BARE7; o->vy = 0; SFX7(icebreak, 0x3B);
        for (int i = 0; i < 5; ++i) {
            const int s = child(o, px(o->x) - 8 + 4 * i, px(o->y) - 4 + (i & 1) * 6, 0, KU_LUMP7);
            if (s >= 0) { W(O_AUX + s, i); en_set_speed(s, (i - 2) * 0x133, -0x300 + (i & 1) * 0x80); }
        }
        break;
    case KU_BARE7: en_hold(o, 4 + (f & 1)); break;
    default: en_hold(o, 8 + (f & 1)); if (++o->vy >= 300) { o->phase = KU_CLOUD7; o->vy = 0; }
    }
}

/* The bird with the egg (TDerapipi $496384): 2 px a frame the way it faced at first; within 32 px of him it lets it go. Shot with it, both go up.
 * The egg (TDeraEgg $49663C) falls and breaks on the ground: 8 or 9 small ones (TDeraSmall $496EFC) fly apart, and after 90 frames at him. */
enum { PI_FLY7 = 1, PI_FREE7, PI_EGG7 = 0x90, PI_SHELL7, PI_CHICK7, PI_BURST7 };
static void cl_hatch7(Obj *o)
{
    static const int8_t to[4][9][2] = {                  /* where they gather, from the egg's middle to their corner */
        {{8, -40}, {24, -24}, {24, 8}, {8, 24}, {-24, 24}, {-40, 8}, {-40, -24}, {-24, -40}, {0, 0}},
        {{8, 8}, {-24, -24}, {8, -24}, {-24, 8}, {24, 24}, {-40, -40}, {24, -40}, {-40, 24}, {0, 0}},
        {{8, 8}, {-24, -24}, {8, -24}, {-24, 8}, {24, -16}, {-8, -40}, {-40, -32}, {8, -40}, {0, 0}},
        {{-8, -8}, {8, -24}, {-24, 8}, {8, 8}, {-24, -24}, {24, 24}, {-40, -40}, {40, 40}, {-56, -56}}};
    const int p = rnd(o) & 3, s0 = child(o, px(o->x) + 8, px(o->y), 0, PI_SHELL7);
    if (s0 >= 0) { W(O_AUX + s0, 1); en_set_speed(s0, 0x80, -0x100); }
    for (int i = 0; i < (p == 3 ? 9 : 8); ++i) {
        const int s = child(o, px(o->x), px(o->y), 0, PI_CHICK7);
        if (s >= 0) en_set_speed(s, px(o->x) + to[p][i][0] + 8, px(o->y) + to[p][i][1] + 8);
    }
    SFX7(bubble, 0x3B);
    o->phase = PI_SHELL7; o->aux = 0; o->timer = 0; o->x -= 8 * 256; o->vx = -0x80; o->vy = -0x100; o->fate = 0; o->flash = 0; harmless(o);
}
static void ai_cl_pipi7(Obj *o)
{
    const int t = o->timer;
    switch (o->phase) {
    case PI_BURST7: harmless(o); o->hidden = 1; o->fate = 1; return;
    case PI_EGG7:
        o->right = 0; box(o, 1, 2, 20, 20); en_hold(o, run7(T_CL_PIPI7, "dera_egg"));
        if (en_take_hits(o) == 2) return;
        o->y += o->vy; if (o->vy < 7 * 256) o->vy += 64;
        if (solid7(o, -10, 9) || solid7(o, 9, 9)) cl_hatch7(o);
        return;
    case PI_SHELL7:
        harmless(o); o->right = 0; en_hold(o, run7(T_CL_PIPI7, "dera_egg") + 1 + o->aux);
        o->x += o->vx; o->y += o->vy; if (o->vy < 7 * 256) o->vy += 64;
        o->hidden = (R(0xF3) & 7) >= 4;
        return;
    case PI_CHICK7: {
        int x, y;
        en_player_pos(&x, &y);
        if (!t) o->hp = 1;
        box(o, 1, 1, 8, 8);
        if (en_take_hits(o) == 2) return;
        if (t < 200) ++o->timer;
        en_hold(o, run7(T_CL_PIPI7, "dera_small") + (R(0xF3) / 5 & 3));
        if (t < 5) { o->right = x > px(o->x); return; }
        if (t < 90) {                                    /* (vx, vy: the place) */
            const int dx = o->vx - px(o->x), dy = o->vy - px(o->y);
            o->x += (dx > 2 ? 2 : dx < -2 ? -2 : dx) * 256; o->y += (dy > 2 ? 2 : dy < -2 ? -2 : dy) * 256;
            if (t == 89) { cl_aim7(o, x, y, 0x200); o->right = o->vx > 0; }
            return;
        }
        en_move_free(o);
        return;
    }
    }
    if (!o->phase) { o->phase = PI_FLY7; en_face_player(o); o->timer = 0; }
    box(o, 1, 2, 24, o->phase == PI_FLY7 ? 38 : 16);
    if (en_take_hits(o) == 2) { if (o->phase == PI_FLY7) child(o, px(o->x), px(o->y) + 16, 0, PI_BURST7); return; }
    o->x += o->right ? 0x200 : -0x200;
    if (o->phase == PI_FLY7) {
        en_hold(o, R(0xF3) / 5 & 1);
        if (abs(player_x() - px(o->x)) > 32 || !pl_alive()) return;
        child(o, px(o->x), px(o->y) + 9, 0, PI_EGG7);
        o->phase = PI_FREE7; o->timer = 0; o->y -= 11 * 256;
        return;
    }
    en_hold(o, t < 10 ? 2 + t / 5 : 4 + (t / 5 & 1)); o->timer = t >= 39 ? 30 : t + 1;
}

/* The robot with the fan (TBohuu $498230): 180 frames it blows him away, or to it, 3/4 px a frame (cl_wind7); then it turns its fan over; again */
static int cl_blows7(int s) { const int t = R(O_TIMER + s); return R(O_PHASE + s) == 1 && t >= 10 && t < 180; }
static void ai_cl_fan7(Obj *o)
{
    if (!o->phase) { o->phase = 1; o->timer = 0; o->aux = 0; en_face_player(o); }
    box(o, 1, 2, 36, 42);
    if (en_take_hits(o) == 2) { mm6_music7_sfx_stop(SE7_wind); return; }
    const int t = o->timer;
    en_hold(o, t < 10 ? 0 : t < 180 ? 1 + (t / 3 & 1) : 3 + (t - 180) / 10);
    if (t == 220) o->aux = !o->aux;                      /* (0: towards it) */
    if (t >= 10 && t < 180) { if (!mm6_music7_sfx_on(SE7_wind)) SFX7(wind, 0x3C); } else if (t == 180) mm6_music7_sfx_stop(SE7_wind);
    if (++o->timer >= 230) o->timer = 0;
}

/* Sparks behind the windows of the last corridor (TBiriBiri $498720): four pictures, 4 frames each and 4 between, 32 frames' rest; every other
 * one half a round later. They hurt nobody. */
static void ai_cl_spark7(Obj *o)
{
    if (!o->phase) { const int i = placed(o); o->phase = 1; o->aux = i >= 0 && param(o, i) == P7_LEFT; }
    const int t = (room_time7() + ((px(o->x) & 255) >> 6 & 1 ? 28 : 0)) % 60;
    harmless(o); o->right = !o->aux;
    o->hidden = t >= 28 || t & 4;
    en_hold(o, t < 28 ? t / 8 : 0);
}

/* The left end of the floor in his room (TCloudAsiba $498498): 31 frames after he came in it shakes, after 120 it falls (cl_floor_tick7) */
static void ai_cl_floor7(Obj *o)
{
    const int32_t x0 = o->x, y0 = o->y;
    const int ride = en_rider(o);
    solid_box(o, 0x50, 48, 16); W(O_INBOX + o->slot, 0); en_hold(o, 0);
    if (!o->phase) {
        const int in = room_time7() - 31;
        o->phase = 1; o->aux = px(o->x) & 255; o->vy = 0; o->timer = (uint8_t)(in < 0 ? 0 : in > 88 ? 88 : in);
    }
    /* its first frame is after the door has shut (MM6 draws the colours beside the door again then); a few more until it is to be seen */
    if (o->phase < 9 && ++o->phase == 9) mm6_crossover_unswitch_group(o->stage, CL_SW_FLOOR7);
    /* MM6's door lets him walk in later than the demake's (longest when he jumped into it), and he is led: it waits until he is off it (an F9 report) */
    int led = 0;
    if (o->timer >= 88 && !master_alive(T_CL_CLOUD7)) MM6_EACH_PLAYER if (pl_alive() && R(O_XPAGE) == px(o->x) >> 8 && R(O_X) < 0x3C) led = 1;
    const int t = o->timer;
    if (t < 89) { o->timer = (uint8_t)(led ? 83 : t + 1); o->x = ((px(o->x) & ~255) + o->aux + t % 6 / 3) * 256; }
    else { o->y += o->vy; if (o->vy < 7 * 256) o->vy += 64; }
    en_carry(o, ride, x0, y0);
}

/* ---- the weather ($4D0D5C, drawn $4CC330): nothing but how it looks, the clouds' colour and the glass. The rain's lines lean as the wind blows.
 * One object for the screen, one more for either side of a wide picture (phase 1 to 3). */
static void ai_cl_rain7(Obj *o)
{
    const uint8_t *m = ram7();
    int l, r;
    en_sides(&l, &r);
    harmless(o);
    if (!m[CL_SKY7] || !o->phase || (o->phase == 2 && !l) || (o->phase == 3 && !r)) { o->fate = 2; o->hidden = 1; return; }
    const int t = room_time7(), pic = m[CL_SKY7] == CL_RAINS7 ? t % 18 / 6 : 3 + t % 80 / 20;
    en_hold(o, (o->phase == 1 ? 7 : 14) + pic);
    o->right = m[CL_SKY7] == CL_RAINS7 && m[CL_WIND7];
    o->hidden = 0;
    o->x = (CAM_X + (o->phase == 1 ? 128 : o->phase == 2 ? -48 : 304)) * 256; o->y = 128 * 256;
}
static int cl_room7(int p) { return p <= 6 ? 0 : p <= 11 ? 1 : p <= 15 ? 2 : p <= 19 ? 3 : p <= 21 ? 4 : 5; }   /* the demake's rooms, 5 and more */
static void cl_weather7(int k, int p)
{
    uint8_t *m = ram7();
    const int room = cl_room7(p) + 1;
    if (m[CL_ROOM7] != room) {                           /* $4D1232: into the second it always rains, from the sixth on never */
        m[CL_ROOM7] = (uint8_t)room;
        if (room == 2 && !m[CL_SKY7]) m[CL_SKY7] = CL_RAINS7;
        if (room == 6) m[CL_SKY7] = CL_SUN7;
    }
    if (cl_last7(p) && m[CL_SKY7] && !master_alive(T_CL_CLOUD7)) m[CL_SKY7] = CL_SUN7;
    if (m[CL_SKY7] != CL_RAINS7) m[CL_WET7] = 0; else if (m[CL_WET7] < 255) ++m[CL_WET7];
    if (m[CL_FLASH7]) --m[CL_FLASH7];
    if (!m[CL_SKY7] || R(0x58)) return;
    const int type = cl_last7(p) ? T_CL_STORM7 : T_CL_RAIN7;
    int have = 0, l, r;
    en_sides(&l, &r);
    for (int i = 8; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == type) have |= 1 << R(O_PHASE + i);
    for (int i = 1; i < 4; ++i) {
        if (have >> i & 1 || (i == 2 && !l) || (i == 3 && !r)) continue;
        const int s = en_spawn(k, (unsigned)type, CAM_X + 128, 128, 0);
        if (s >= 0) W(O_PHASE + s, i);
    }
}
static void cl_seen_tick7(int p)                         /* the glass within 64 px of him, or of either of them ($4CBBF4) */
{
    uint8_t *m = ram7() + CL_SEEN7;
    int x, y;
    if (p < 16 || p > 21) return;
    memset(m, 0, CL_GLASS7 / 8);
    MM6_EACH_PLAYER {
        const int hx = (R(O_XPAGE) << 8 | R(O_X)) - 8, hy = R(O_YPAGE) ? 512 : R(O_Y) - 11;
        for (int n = 0; pl_alive() && cl_glass7(n, &x, &y); ++n) {
            const int q = mm6x9_page_of(MM6X_X9_MM7 + 4, x >> 4, y / 14);
            if (q >= 0 && abs(q * 256 + (x & 15) * 16 - hx) <= 64 && abs((y % 14 + 1) * 16 - hy) <= 64) m[n >> 3] |= (uint8_t)(1 << (n & 7));
        }
    }
}
static int cl_step7(int who, unsigned t)
{
    static const char *const talk[2][3] = CL_TALK7;
    const uint8_t *m = ram7();
    (void)t;
    if (who < CL_WORDS7) return m[CL_SKY7] == CL_SNOWS7 ? 2 : m[CL_SEEN7 + ((who - 1) >> 3)] >> ((who - 1) & 7) & 1;
    const int text = m[CL_TEXT7], l = (who - CL_WORDS7) >> 4, at = ((who & 15) * 16 - CL_TALKX7) / 8;
    int n = m[CL_CHARS7];
    if (!text || own7(talk[text - 1], 3)) return 0;
    for (int i = 0; i < l; ++i) n -= (int)strlen(talk[text - 1][i]);
    return n <= at ? 0 : 2 * text - (n == at + 1);
}
static int cl_glow7(int s, int n, int page, unsigned t)
{
    const uint8_t *m = ram7();
    (void)s; (void)t;
    const int sky = m[CL_SKY7] ? m[CL_SKY7] : page >= 7 && page <= 11 ? CL_RAINS7 : CL_SUN7;   /* (cl_weather7 has not been there yet) */
    if (n == 0) return page <= 21 && sky == CL_RAINS7 ? 2 : -1;   /* teruteru.pc: its last step at once */
    return cl_last7(page) && m[CL_SKY7] == CL_RAINS7 ? m[CL_WET7] / 7 : -1;   /* cloudman.pc: 21 frames, there it stays */
}
/* Blown: by the fan robots, as far as 128 px before them; by the storm in his room, 1 1/2 px a frame ($466EB3) */
static void cl_wind7(int k)
{
    const uint8_t *m = ram7();
    const int p = R(O_XPAGE), x = p << 8 | R(O_X);
    if (R(0x58) || R(O_YPAGE) || !pl_alive() || R(O_TYPE) == 3 || R(0x94) == 4) return;
    for (int i = 8; i <= LAST_SLOT; ++i) {
        if (en_slot_kind(i) != T_CL_FAN7 || !cl_blows7(i)) continue;
        const int d = x - px(en_get_x(i)), right = (R(O_FLAGS + i) >> 6) & 1;
        if ((d > 0) != right || abs(d) >= 128 || abs(R(O_Y) - HIS7 - (R(O_Y + i) - 26)) >= 74) continue;
        en_push_player(k, (R(O_AUX + i) ? d > 0 : d < 0) ? 0xC0 : -0xC0);
    }
    if (cl_last7(p) && m[CL_SKY7] == CL_RAINS7 && master_alive(T_CL_CLOUD7)) en_push_player(k, m[CL_WIND7] ? -0x180 : 0x180);
}
static void cl_floor_tick7(int k, int p)
{
    const int last = cl_last7(p), t = room_time7();
    if (p == 32 && !mm6x_group_on(k, CL_SW_FLOOR7)) mm6_crossover_switch_group(k, CL_SW_FLOOR7);
    if (!last || R(0x58) || R(0x57) != p || !mm6x_group_on(k, CL_SW_FLOOR7) || t < 31) return;
    for (int i = 8; i < 0x16; ++i) if (en_slot_kind(i) == T_CL_FLOOR7) return;
    (void)en_spawn(k, T_CL_FLOOR7, p * 256 + 40, 216, 0);
}

/* ---- Proto Man (TCloudBlues $497D88), in the room beside the tower: he whistles, comes, tells him that special weapons do things in places too, and
 * goes. That is all: he gives nothing. Mega Man, once he stands there, walks to the left wall and waits. */
enum { CT_NONE7, CT_WALK7, CT_WHISTLE7, CT_FALL7, CT_FORM7, CT_WAIT7, CT_TEXT7, CT_READ7, CT_AFTER7, CT_UNFORM7, CT_RISE7, CT_EMPTY7 };
static void cl_talk_go7(int step) { ram7()[CL_TALKS7] = (uint8_t)step; cl_set7(CL_TT7, 0); }
static void cl_talk_tick7(int k, int p)
{
    static const char *const talk[2][3] = CL_TALK7;
    uint8_t *m = ram7();
    const int t = cl_clock7(CL_TT7) + 1;
    if (!m[CL_TALKS7] && mm6x_group_on(k, CL_SW_TALK7)) mm6_crossover_unswitch_group(k, CL_SW_TALK7);
    if (p == 25 && !m[CL_TALKS7] && mm6_bass_guest()) m[CL_MET7] = 1;   /* (Proto Man and Bass have no stories) */
    if (p != 25 || R(0x58) || m[CL_MET7]) { m[CL_TALKS7] = 0; return; }
    cl_set7(CL_TT7, t);
    const int next = m[CL_NEXT7];
    m[CL_NEXT7] = 0;
    if (m[CL_TEXT7]) show7(talk[m[CL_TEXT7] - 1], 3, m[CL_CHARS7], CL_TALKX7, 24, 0x30, 0);
    switch (m[CL_TALKS7]) {
    case CT_NONE7: {
        int stand = 1;
        MM6_EACH_PLAYER if (pl_alive() && (R(0x94) > 2 || R(O_TYPE) == 3)) stand = 0;
        if (stand && t > 8) cl_talk_go7(CT_WALK7);
        break;
    }
    case CT_WALK7: {
        int there = 1;
        MM6_EACH_PLAYER if (pl_alive() && R(O_X) > 48) there = 0;
        if (there || t > 240) cl_talk_go7(CT_WHISTLE7);
        break;
    }
    case CT_WHISTLE7: if (t == 30) { W(0xDC, 0x1A); SFX7(blues, 0x3C); } if (t >= 240) cl_talk_go7(CT_FALL7); break;
    case CT_FORM7: if (t == 1) SFX7(teleportin, 0x3C); if (t >= 9) cl_talk_go7(CT_WAIT7); break;
    case CT_WAIT7: if (t >= 60) { m[CL_TEXT7] = 1; m[CL_CHARS7] = 0; mm6_crossover_switch_group(k, CL_SW_TALK7); cl_talk_go7(CT_TEXT7); } break;
    case CT_TEXT7: {
        const char *const *s = talk[m[CL_TEXT7] - 1];
        const int all = all7(s, 3);
        if (next) m[CL_CHARS7] = (uint8_t)(m[CL_CHARS7] + 10); else if (t % 5 == 0) ++m[CL_CHARS7];
        if (m[CL_CHARS7] >= all) { m[CL_CHARS7] = (uint8_t)all; cl_talk_go7(CT_READ7); }
        break;
    }
    case CT_READ7:
        if (t < 180 && !next) break;
        if (m[CL_TEXT7] == 1) { m[CL_TEXT7] = 2; m[CL_CHARS7] = 0; cl_talk_go7(CT_TEXT7); break; }
        m[CL_TEXT7] = 0; mm6_crossover_unswitch_group(k, CL_SW_TALK7); cl_talk_go7(CT_AFTER7);
        break;
    case CT_AFTER7: if (t >= 180) { SFX7(teleportout, 0x3C); cl_talk_go7(CT_UNFORM7); } break;
    case CT_UNFORM7: if (t >= 9) cl_talk_go7(CT_RISE7); break;
    case CT_EMPTY7: if (t >= 60) { m[CL_MET7] = 1; m[CL_TALKS7] = 0; W(0xDC, 0x01); } break;   /* (the stage's song, from its beginning) */
    default: if (t > 90) cl_talk_go7(m[CL_TALKS7] == CT_FALL7 ? CT_FORM7 : CT_EMPTY7);   /* (his picture says when: ai_cl_proto7) */
    }
}
static void cl_pad7(int held)                            /* what he does instead of his player */
{
    W(0x40, held); W(0x41, 0); W(0x42, 0); W(0x43, 0); W(0x99, held & 15); W(0x9A, 0); W(0x9E, 0);
    mm6_coop_pad(held, 0);
}
/* To the left wall, then a step to the right turns him round. His pad counts only when written before he moves: by the object (two players: cl_each7) */
static void cl_talk_each7(void)
{
    uint8_t *m = ram7();
    const int s = m[CL_TALKS7];
    if (!s || R(O_XPAGE) != 25 || !pl_alive()) return;
    if (mm6_coop_down() & 0x80) m[CL_NEXT7] = 1;
    if (s == CT_EMPTY7 && cl_clock7(CL_TT7) >= 59) held_input(1);
    else cl_pad7(s == CT_WALK7 && R(O_X) > 48 ? 2 : s == CT_WHISTLE7 && cl_clock7(CL_TT7) < 3 ? 1 : 0);
}
static void ai_cl_proto7(Obj *o)
{
    const uint8_t *m = ram7();
    const int s = m[CL_TALKS7], t = cl_clock7(CL_TT7);
    harmless(o); o->right = 0; o->hidden = 1;
    if (m[CL_MET7]) { o->fate = 2; return; }
    if (!mm6_coop_ready()) cl_talk_each7();
    if (!o->phase) { o->phase = 1; o->aux = px(o->y); }
    if (s < CT_FALL7 || s == CT_EMPTY7) { o->y = o->aux * 256; return; }
    o->hidden = 0;
    if (s == CT_FALL7) {
        en_hold(o, 0);
        if (t <= 1) o->y = 0;
        o->y += 8 * 256;
        if (px(o->y) >= o->aux) { o->y = o->aux * 256; cl_talk_go7(CT_FORM7); }
    } else if (s == CT_FORM7) en_hold(o, t < 3 ? 1 : t < 6 ? 2 : 3);
    else if (s == CT_UNFORM7) en_hold(o, t < 3 ? 2 : t < 6 ? 1 : 0);
    else if (s == CT_RISE7) { en_hold(o, 0); o->y -= 8 * 256; if (px(o->y) <= 8) { o->y = 8 * 256; o->hidden = 1; cl_talk_go7(CT_EMPTY7); } }
    else en_hold(o, 3);
}
#include "mm6_b7_cloud.h"
static void cl_tick7(int k, int s)
{
    const int p = R(O_XPAGE);
    (void)s;
    if (mm6_coop_leading()) return;
    cl_weather7(k, p); cl_seen_tick7(p); cl_talk_tick7(k, p); cl_floor_tick7(k, p);
}
static void cl_duel7(int k, int s) { cl_weather7(k, mm6x9_layout(s)->pages - 1); }
static void cl_duel1_7(int k, int s) { (void)s; cl_wind7(k); }
static void cl_each7(int k, int s) { (void)s; cl_wind7(k); if (mm6_coop_ready()) cl_talk_each7(); }
static void cl_draw7(int k, int s)                       /* the flash: 2 frames of 4 everything behind them is white */
{
    (void)k; (void)s;
    if (R(O_TYPE + 8) == 0x93 && R(0xDC) == 0x61) { W(0xDC, 0xFF); W(0x0370, 0x0F); }   /* (not MM6's own lightning: burst_draw7) */
    if (!(ram7()[CL_FLASH7] & 2)) return;
    for (int i = 0; i < 16; ++i) W(0x0360 + i, 0x30);
    W(0x0370, 0x30); W(0x46, 1);
}
#endif
#ifdef E7_STAGES
    [4] = {.tick = cl_tick7, .each = cl_each7, .glow = cl_glow7, .step = cl_step7, .draw = cl_draw7, .intro = cl_intro7, .duel = cl_duel7, .duel1 = cl_duel1_7},
#endif
