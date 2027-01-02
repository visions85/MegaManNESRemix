/* [MM7] Turbo Man's stage (turbo), from Rockman 7 FC: its enemies, its rooms' machinery and Turbo Man. Sections as mm6_e7.h's, read with them
 * (mm6_e7_all.h). What the demake's program does and where: tools/crossover/mm7/STAGE_turbo.md. */
#ifdef E7_ENUM
       T_TB_TRUCK7, T_TB_ROADER7, T_TB_BAKKON7, T_TB_BAKKONA7, T_TB_TYRE7, T_TB_STACK7, T_TB_STACKA7, T_TB_FLAME7, T_TB_SHAFT7, T_TB_LIGHT7, T_TB_PROTO7, T_TB_LORRY7,
       T_TB_TURBO7, T_TB_BWHEEL7,
#endif
#ifdef E7_MASTERS                                        /* (falls; lands; the engine flickers: steps of 4 frames) */
    {MM6X_X9_MM7 + 6, T_TB_TURBO7, 72, 15, {0}, {0}, {0}, {0}, {0}, 0, 16,
     {{8, 1}, {11, 1}, {12, 1}, {11, 8}, {12, 1}, {11, 1}, {12, 1}, {11, 1}, {12, 1}, {11, 1}, {12, 1}, {11, 1}, {12, 1}, {11, 1}, {12, 1}, {11, 1}}},
#endif
#ifdef E7_MATES
    {MM6X_X9_MM7 + 6, T_TB_BWHEEL7},
    {MM6X_X9_MM7 + 6, T_CBOMB7},                         /* (its blast) */
#endif
#ifdef E7_ROWS
    {M7(0xA000u), T_TB_TRUCK7, 46, 40, 0, "MM7 Truck Joe", 16, 1, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xA100u), T_TB_ROADER7, 21, 25, 0, "MM7 roader", 2, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xA200u), T_TB_BAKKON7, 12, 25, 0, "MM7 Bakkon", 3, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xA300u), T_TB_BAKKONA7, 12, 25, 0, "MM7 Bakkon (pale)", 3, 2, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xA400u), T_TB_TYRE7, 22, 22, 0, "MM7 tyre on a chain", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0xA500u), T_TB_STACK7, 24, 54, 0, "MM7 tyre stack", 8, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xA600u), T_TB_STACKA7, 24, 54, 0, "MM7 tyre stack (blue)", 8, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xA700u), T_TB_FLAME7, 20, 28, 0, "MM7 flame", 0x7F, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xA800u), T_TB_SHAFT7, 16, 16, 0, "MM7 shaft fire", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0xA900u), T_TB_LIGHT7, 48, 32, 0, "MM7 broken signal", 0x7F, 0, 0, {0, 0, 0, 0}, 0, 0, -1, 0},
    {M7(0xAB00u), T_TB_LORRY7, 14, 18, 0, "MM7 lion lorry", 24, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0xAA00u), T_TB_PROTO7, 16, 24, 0, "Proto Man", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0xAC00u), T_TB_TURBO7, 32, 32, 0, "Turbo Man", 28, 4, -15, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xAD00u), T_TB_BWHEEL7, 40, 40, 0, "MM7 burning wheel", 0x7F, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
#endif
#ifdef E7_CASES
    case T_TB_TRUCK7: return ai_tb_truck7;
    case T_TB_ROADER7: return ai_tb_roader7;
    case T_TB_BAKKON7: case T_TB_BAKKONA7: return ai_tb_bakkon7;
    case T_TB_TYRE7: return ai_tb_tyre7;
    case T_TB_STACK7: case T_TB_STACKA7: return ai_tb_stack7;
    case T_TB_FLAME7: return ai_tb_flame7;
    case T_TB_SHAFT7: return ai_tb_shaft7;
    case T_TB_LIGHT7: return ai_tb_light7;
    case T_TB_PROTO7: return ai_tb_proto7;
    case T_TB_LORRY7: return ai_tb_lorry7;
    case T_TB_TURBO7: return ai_tb_turbo7;
    case T_TB_BWHEEL7: return ai_tb_bwheel7;
#endif
#ifdef E7_PICS
    {T_TB_TRUCK7, "truckjoe", 80, 80, 0, 6, 40, 57, 1, 12}, {T_TB_TRUCK7, "truckjoe", 80, 80, 8, 7, 40, 57, 1, 12}, {T_TB_TRUCK7, "truckjoe", 80, 80, 16, 3, 40, 57, 1, 12},
    {T_TB_TRUCK7, "exgus", 16, 16, 0, 4, 8, 8, 0, 2},
    {T_TB_ROADER7, "turboroader", 32, 32, 0, 8, 16, 18, 1, 12},
    {T_TB_BAKKON7, "bakkon", 32, 32, 0, 4, 16, 18, 1, 12}, {T_TB_BAKKON7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_TB_BAKKONA7, "bakkon_a", 32, 32, 0, 4, 16, 18, 1, 10}, {T_TB_BAKKONA7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_TB_TYRE7, "wheel", 32, 72, 0, 3, 16, 52, 0, 4},
    {T_TB_STACK7, "twheel_3", 32, 80, 0, 3, 16, 41, 1, 12}, {T_TB_STACK7, "twheel_3", 32, 80, 3, 3, 16, 34, 1, 12}, {T_TB_STACK7, "twheel_3", 32, 80, 6, 3, 16, 27, 1, 12},
    {T_TB_STACK7, "twheel", 32, 32, 0, 6, 16, 23, 1, 8}, {T_TB_STACK7, "twheel_part", 32, 16, 0, 3, 16, 8, 1, 4},
    {T_TB_STACKA7, "twheel_a_3", 32, 80, 0, 3, 16, 41, 1, 12}, {T_TB_STACKA7, "twheel_a_3", 32, 80, 3, 3, 16, 34, 1, 12}, {T_TB_STACKA7, "twheel_a_3", 32, 80, 6, 3, 16, 27, 1, 12},
    {T_TB_STACKA7, "twheel_a", 32, 32, 0, 6, 16, 23, 1, 8}, {T_TB_STACKA7, "twheel_part", 32, 16, 0, 3, 16, 8, 1, 4},
    /* (the flame: its upper 8 to 64 lines, then the same of ice) */
#define TB_FIRE7(sheet, rows) {T_TB_FLAME7, sheet, 32, 8, 0, 3, 16, 10, 0, rows}, {T_TB_FLAME7, sheet, 32, 16, 0, 3, 16, 14, 0, rows}, {T_TB_FLAME7, sheet, 32, 24, 0, 3, 16, 18, 0, rows}, \
    {T_TB_FLAME7, sheet, 32, 32, 0, 3, 16, 22, 0, rows}, {T_TB_FLAME7, sheet, 32, 40, 0, 3, 16, 26, 0, rows}, {T_TB_FLAME7, sheet, 32, 48, 0, 3, 16, 30, 0, rows}, \
    {T_TB_FLAME7, sheet, 32, 56, 0, 3, 16, 34, 0, rows}, {T_TB_FLAME7, sheet, 32, 64, 0, 3, 16, 38, 0, rows}
    TB_FIRE7("firebar", 4), TB_FIRE7("firebar_i", 8),
#undef TB_FIRE7
    {T_TB_SHAFT7, "deathfire", 16, 16, 0, 3, 8, 8, 1, 4}, {T_TB_SHAFT7, "deathfire", 8, 16, 6, 6, 4, 8, 1, 4},
    {T_TB_LIGHT7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},  /* (never seen; every kind has one) */
    {T_TB_PROTO7, "blues", 32, 32, 0, 4, 16, 16, 1, 6},
    {T_TB_LORRY7, "minisisi", 48, 16, 0, 3, 24, 8, 1, 6}, {T_TB_LORRY7, "sisibroken", 16, 16, 0, 5, 8, 8, 0, 6},
    {T_TB_TURBO7, "turboman", 48, 48, 0, 11, 24, 32, 1, 12}, {T_TB_TURBO7, "turboman", 48, 48, 12, 2, 24, 32, 1, 12}, {T_TB_TURBO7, "turboman", 48, 48, 16, 3, 24, 32, 1, 12},
    {T_TB_TURBO7, "damage", 32, 32, 0, 1, 16, 16, 0, 4},
    {T_TB_BWHEEL7, "turbo_bw1", 16, 16, 0, 2, 8, 8, 0, 8}, {T_TB_BWHEEL7, "turbo_bw2", 16, 16, 0, 2, 8, 8, 0, 8}, {T_TB_BWHEEL7, "turbo_bw3", 8, 32, 0, 2, 4, 28, 0, 8},
    {T_TB_BWHEEL7, "turbo_bw3", 8, 32, 2, 2, 4, 23, 0, 8}, {T_TB_BWHEEL7, "turbo_bw3", 8, 32, 4, 2, 4, 18, 0, 8}, {T_TB_BWHEEL7, "exgus", 16, 16, 0, 4, 8, 8, 0, 2},
    {T_TB_BWHEEL7, "rockman_fire", 32, 32, 0, 3, 16, 19, 1, 8},
#endif
#ifdef E7_COLS
    {T_TB_TURBO7, {{0x0F, 0x11, 0x30}, {0x0F, 0x16, 0x27}}}, {T_TB_BWHEEL7, {{0x0F, 0x11, 0x30}, {0x0F, 0x16, 0x27}}},
    {T_TB_TRUCK7, {{0x0F, 0x30, 0x27}, {0x0F, 0x30, 0x1B}}}, {T_TB_ROADER7, {{0x0F, 0x30, 0x27}, {0x0F, 0x30, 0x1B}}},
    {T_TB_BAKKON7, {{0x0F, 0x30, 0x27}, {0x0F, 0x30, 0x16}}}, {T_TB_BAKKONA7, {{0}, {0x0F, 0x30, 0x16}}},
    {T_TB_TYRE7, {{0x0F, 0x30, 0x00}, {0}}},
    {T_TB_FLAME7, {{0x0F, 0x16, 0x27}, {0x0F, 0x30, 0x21}}}, {T_TB_SHAFT7, {{0x0F, 0x15, 0x27}, {0}}}, {T_TB_PROTO7, {{0x0F, 0x05, 0x10}, {0}}}, {T_TB_LORRY7, {{0x0F, 0x16, 0x0B}, {0}}},
    {T_TB_STACK7, {{0x0F, 0x30, 0x00}, {0x0F, 0x30, 0x16}}}, {T_TB_STACKA7, {{0x0F, 0x30, 0x00}, {0x0F, 0x30, 0x21}}},
#endif
#ifdef E7_HOW
    {T_TB_TRUCK7, BIG7 | TWICE7 | FARTHER7}, {T_TB_TYRE7, FAR7}, {T_TB_STACK7, BIG7}, {T_TB_STACKA7, BIG7}, {T_TB_FLAME7, BIG7 | FAR7}, {T_TB_LORRY7, FARTHER7},
    {T_TB_TURBO7, BIG7 | LATE7}, {T_TB_BWHEEL7, BIG7 | LATE7},
#endif
#ifdef E7_AS
    {T_TB_TURBO7, 0x26, 0x27},                           /* (two dots) */
    {T_TB_FLAME7, 0x28, 0x27},                           /* (its yellow core: the remix's $28 is lime) */
#endif
#ifdef E7_PARS
#endif
#ifdef E7_SPAWN
    {"turboroader", M7(0xA100u), 0, 16, 18, NULL, 7},
    {"bakkon", M7(0xA300u), 4, 16, 18, NULL, 7}, {"bakkon", M7(0xA200u), 0, 16, 18, NULL, 7},
    {"turboblues", M7(0xAA00u), 0, 16, 16, NULL, 7},
    {"twheel", M7(0xA500u), 4, 16, 41, NULL, 7}, {"twheel", M7(0xA600u), 0, 16, 41, NULL, 7},
#endif
#ifdef E7_MORE
    {6, 1, M7(0xA001u), 8, 186}, {6, 6, M7(0xA000u), 120, 185},   /* Truck Joe, who comes when Mega Man is there ($477670); the second one's place is x 32 of page 5 */
    {6, 8, M7(0xA4FFu), 128, 80}, {6, 10, M7(0xA4FFu), 128, 80}, {6, 12, M7(0xA4FFu), 128, 80},   /* (just so that the tyres' pictures are there: tb_ring7) */
    /* the flames of the fire blocks, k_tb_fire7's (page: 8 of the map is 18) */
#define TB_FLAME7(i, x, y) {6, 18 + (x) / 16 - 8, M7(0xA700u + (i)), (x) % 16 * 16 + 16, (y) * 16 + 32}
    TB_FLAME7(0, 140, 10), TB_FLAME7(1, 142, 10), TB_FLAME7(2, 144, 2), TB_FLAME7(3, 144, 10), TB_FLAME7(4, 146, 10), TB_FLAME7(5, 148, 10), TB_FLAME7(6, 150, 10), TB_FLAME7(7, 150, 2),
    TB_FLAME7(8, 158, 10), TB_FLAME7(9, 160, 10), TB_FLAME7(10, 162, 2), TB_FLAME7(11, 162, 10), TB_FLAME7(12, 164, 10), TB_FLAME7(13, 166, 10), TB_FLAME7(14, 168, 10), TB_FLAME7(15, 168, 2),
    TB_FLAME7(16, 170, 10),
#undef TB_FLAME7
    /* the shaft's fires, k_tb_shaft7's */
#define TB_SHAFT7(i, x, y) {6, 21 + (y) / 14, M7(0xA800u + (i)), ((x) - 176) * 16 + 8, (y) % 14 * 16 + 32}
    TB_SHAFT7(0, 190, 16), TB_SHAFT7(1, 177, 21), TB_SHAFT7(2, 190, 23), TB_SHAFT7(3, 177, 29), TB_SHAFT7(4, 177, 31), TB_SHAFT7(5, 177, 37), TB_SHAFT7(6, 177, 43), TB_SHAFT7(7, 177, 47),
    TB_SHAFT7(8, 190, 45), TB_SHAFT7(9, 190, 49), TB_SHAFT7(10, 190, 53), TB_SHAFT7(11, 177, 62), TB_SHAFT7(12, 177, 66), TB_SHAFT7(13, 190, 60), TB_SHAFT7(14, 190, 68),
#undef TB_SHAFT7
    {6, 30, M7(0xAB00u), 150, 167},                      /* the lion's eye */
    {6, 14, M7(0xA900u), 5 * 16 + 24, 160},              /* the special signal */
#endif
#ifdef E7_CYCLES
#endif
#if defined E7_TERRAIN || defined E7_CODE_OWN            /* (one for the map, one for the objects) */
/* The fire blocks (scene 10): where (cells), white-blue or green; its two waits by turns, 1: the fire then stays for 30 frames; how far it is at the start */
static const struct { uint8_t x, y, white, w[2], stay[2], at; } k_tb_fire7[17] = {
    {140, 10, 1, {60, 60}, {1, 1}, 0}, {142, 10, 0, {60, 60}, {0, 0}, 10}, {144, 2, 1, {60, 60}, {1, 1}, 0}, {144, 10, 1, {60, 60}, {1, 1}, 20}, {146, 10, 0, {60, 60}, {1, 1}, 30},
    {148, 10, 1, {60, 60}, {0, 1}, 40}, {150, 10, 0, {50, 30}, {1, 1}, 50}, {150, 2, 1, {60, 60}, {0, 1}, 0}, {158, 10, 1, {60, 60}, {0, 1}, 0}, {160, 10, 0, {60, 60}, {1, 1}, 15},
    {162, 2, 1, {60, 30}, {1, 1}, 30}, {162, 10, 1, {60, 60}, {1, 0}, 30}, {164, 10, 0, {60, 30}, {1, 1}, 45}, {166, 10, 1, {60, 60}, {0, 1}, 0}, {168, 10, 0, {60, 60}, {1, 1}, 15},
    {168, 2, 1, {60, 30}, {1, 1}, 30}, {170, 10, 1, {60, 30}, {1, 1}, 45}};
enum { TW_LAMP = 1, TW_SPECIAL, TW_TYRE, TW_EYES, TW_MOUTH, TW_STILL, TW_BURN, TW_FIRE = 16, TW_WORDS = 64 };   /* whose step a cell shows: turbo_step7 */
/* What Proto Man says, at most 24 letters a line. There it is a hint for the four RUSH plates, which give nothing in the remix yet ("Are you collecting the RUSH
 * plates? They will surely come in handy some day", $479867) */
#define TB_TALK7 {{"KEEP COLLECTING SCREWS.", "THEY WILL COME IN HANDY", "SOME DAY."}, {"FAREWELL. WE MAY MEET", "AGAIN SOMEWHERE.", ""}}
enum { TB_TALKX7 = 2, TB_TALKY7 = 8, TB_TALKW7 = 12, TB_BURNT7 = 0x7F00 };   /* its cells on page 16; (OWN7C) the chips of the shaft's trails */
#endif
#ifdef E7_TERRAIN
static void tb_paint7(uint8_t px[16][16], const char *sheet, int x, int y)
{
    int w = 0, h = 0;
    const uint8_t *p = mm6_rm7_sheet(sheet, &w, &h);
    for (int j = 0; p && j < 16 && y + j < h; ++j) for (int i = 0; i < 16 && x + i < w; ++i) if (p[(y + j) * w + x + i] != 255) { const uint8_t v = p[(y + j) * w + x + i]; px[j][i] = v == 0x2D ? 0x00 : v; }
}
/* cells with pictures of their own (mm6_stage7.h) */
static int turbo_cell7(int x, int y, int chip, int f, uint8_t px[16][16], uint8_t *who)
{
    if (chip == TB_BURNT7 || chip == TB_BURNT7 + 1) {            /* what the shaft's fires leave behind (ai_tb_shaft7), to the right and to the left: nowhere on the map itself */
        uint8_t q[16][16];
        memset(px, 0x0F, 256); memset(q, 0x0F, sizeof q);
        tb_paint7(q, "deathfire", 16 * f, 16);
        for (int i = 0; i < 256; ++i) px[i >> 4][i & 15] = q[i >> 4][chip == TB_BURNT7 ? i & 15 : 15 - (i & 15)];
        *who = TW_BURN;
        return 3;
    }
    if (x >= 176 && ((y == 89 && x < 287 && x % 4 == 2) || (y == 87 && x < 287 && x % 4 == 0) || ((x == 287 || x == 288 || x == 303 || x == 304) && y >= 90 && y < 94))) {   /* (sixteen palettes are all there are: the mountains' darkest green, one pixel of the horizon, the doors' light grey) */
        for (int q = 0; q < 256; ++q) { uint8_t *v = &px[q >> 4][q & 15]; *v = *v == 0x09 ? 0x0A : *v == 0x11 ? 0x21 : *v == 0x10 ? 0x30 : *v; }
        for (int q = 0; x >= 287 && q < 256; ++q) if (px[q >> 4][q & 15] == 0x0F || px[q >> 4][q & 15] == 0x0D) { px[q >> 4][q & 15] = 0x0A; break; }   /* (one dot of a door: so it gets the colours that all four rooms have) */
        *who = TW_STILL;
        return 1;
    }
    static const uint8_t lamp[6][2] = {{138, 67}, {133, 37}, {131, 28}, {154, 30}, {147, 40}, {133, 50}};
    (void)chip;
    for (int i = 0; i < 6; ++i) {                        /* the signals: one lamp after the other lit ($47936C); the last is the special one ($479554) */
        const int dx = x - lamp[i][0], dy = y - lamp[i][1];
        if (dx < 0 || dx > 2 || dy < 0 || dy > 1) continue;
        *who = i < 5 ? TW_LAMP : TW_SPECIAL;
        if (f == dx) tb_paint7(px, "stg_turbo", 112 + 16 * dx, 144 + 16 * dy);
        if (f == 4) tb_paint7(px, "spsignal", 0, 16 * dy);
        for (int q = 0; q < 256; ++q) {                  /* (four palettes to a screen: the green lamp has the green girders', white and all; the first signal's are all yellow) */
            uint8_t *v = &px[q >> 4][q & 15];
            const int c = *v & 0x3F;
            if (*v == 255) continue;
            if (!i) { if (c == 0x2A || c == 0x16) *v = 0x28; } else if (!dx) { if (c == 0x2A) *v = 0x1A; else if (c == 0x20 || c == 0x30) *v = 0x3A; }
        }
        return i < 5 ? 4 : 5;
    }
    if (x >= 144 + TB_TALKX7 && x < 144 + TB_TALKX7 + TB_TALKW7 && y >= 27 + TB_TALKY7 && y < 27 + TB_TALKY7 + 3) {   /* Proto Man's words, letter by letter over the wall: either text's first and both of a cell's two */
        static const char *const talk[2][3] = TB_TALK7;
        const int l = y - 27 - TB_TALKY7, at = 2 * (x - 144 - TB_TALKX7);
        int w = 0, h = 0, any = 0;
        const uint8_t *t = mm6_rm7_sheet("text", &w, &h);
        for (int k = 0; k < 4 && t && w == 128; ++k) {
            const char *s = talk[k >> 1][l];
            const int i = at + (k & 1);
            if (i >= (int)strlen(s)) continue;
            any = 1;
            if (!f || (f - 1) >> 1 != k >> 1 || (k & 1) > ((f - 1) & 1)) continue;
            const char c = s[i];
            const int g = c >= 'A' && c <= 'O' ? 65 + c - 'A' : c >= 'P' && c <= 'Z' ? 80 + c - 'P' : c == '.' ? 91 : -1;
            for (int j = 0; j < 64; ++j) px[8 + (j >> 3)][(k & 1) * 8 + (j & 7)] = g >= 0 && t[(g / 16 * 8 + (j >> 3)) * w + g % 16 * 8 + (j & 7)] == 0x30 ? 0x21 : 0x0F;
        }
        *who = (uint8_t)(TW_WORDS + l * TB_TALKW7 + at / 2);
        return any ? 5 : 0;
    }
    for (int i = 0; i < 17; ++i) {                       /* the fire blocks' windows ($47A71C) */
        const int dx = x - k_tb_fire7[i].x, dy = y - k_tb_fire7[i].y;
        if (dx < 0 || dx > 1 || dy < 0 || dy > 1) continue;
        *who = (uint8_t)(TW_FIRE + i);
        tb_paint7(px, k_tb_fire7[i].white ? "fireblock_w1" : "fireblock_g1", 32 * (f + 1) + 16 * dx, 16 * dy);
        return 5;
    }
    static const uint8_t tyre[7] = {178, 186, 194, 203, 212, 220, 228};
    for (int i = 0; i < 7; ++i) {                        /* the lorry's wheels (TSisiWheel) */
        const int dx = x - tyre[i], dy = y - 94;
        if (dx < 0 || dx > 3 || dy < 0 || dy > 2) continue;
        *who = TW_TYRE;
        tb_paint7(px, "sisi_wheel1", 64 * f + 16 * dx, 16 * dy);
        return 2;
    }
    if (x >= 230 && x < 236 && y >= 90 && y < 97) {      /* its face (TSisiTruck): the eyes open, half shut, nearly, shut, beaten; the mouth shut, half open, open, beaten */
        static const uint8_t eyes[5] = {0, 3, 4, 5, 6}, mouth[4] = {0, 1, 2, 6};
        const int c = y < 94 ? eyes[f] : mouth[f & 3];
        *who = y < 94 ? TW_EYES : TW_MOUTH;
        tb_paint7(px, "sisitruck", c % 3 * 96 + 16 * (x - 230), c / 3 * 112 + 16 * (y - 90));
        return y < 94 ? 5 : 4;
    }
    return 0;
}
static int turbo_change7(int p, int x, int y, int *chip, uint16_t *attr)
{
    if (p >= 22 && p <= 25 && y == 1 && (x == 8 || x == 9)) { *chip = TB_BURNT7 + x - 8; *attr = M9_AIR; return M9_SW_PAINT; }   /* (never shown there: ai_tb_shaft7 takes its tiles) */
    *attr = M9_WALL;                                     /* two walls that are not seen; who beats the machine goes through */
    if (p == 5 && !x && y >= 6 && y <= 12) return M10_SW_GOAL;   /* Truck Joe's ($4779BB) */
    if (p == 30 && (x == 7 || x == 8) && y >= 1 && y <= 10) return M10_SW_GOAL;   /* the lorry's ($47C12C) */
    return 0;
}
#endif
#ifdef E7_CELLS
    [6] = turbo_cell7,
#endif
#ifdef E7_CHANGES
    [6] = turbo_change7,
#endif
#ifdef E7_CODE_OWN
#include "mm6_layer4.h"
enum { TURBO7 = MM6X_X9_MM7 + 6 };
/* ram7: the two Truck Joes (0 not seen, 1 it comes and he is held, 2 it fights, 3 beaten), the ring of tyres (0-879), the shaking */
enum { TB_JOE0, TB_JOE5, TB_SHAKE, TB_RING, TB_RINGH, TB_LIGHT, TB_LORRY, TB_EYES, TB_MOUTH, TB_TALK, TB_TT, TB_TTH, TB_TEXT, TB_CHARS, TB_NEXT, TB_SKY, TB_HILL, TB_CAR, TB_LANDED, TB_COLD = 24 };   /* TB_COLD: how often each fire block was frozen */
enum { TB_PUSH = OWN7, TB_HELD, TB_TAKEN, TB_SAFE };     /* a player's own: what a tyre threw him with; he was held; how the car takes him along; he blinked */
static void tb_snap7(Obj *o, int foot) { o->y = (((px(o->y) + foot) & ~15) - foot) * 256; }

/* Truck Joe (4772F8). In the first room he comes in from the left when Mega Man is at x 384, who is held meanwhile. Then: forward 1 px a frame; where Mega
 * Man gets behind him he brakes (steps 5-7), puts his fist up (8-11), and backs away at 0.75 px till Mega Man is ahead again (12-14), the fist (16-19).
 * Only he himself can be hit (16), over his truck: a child. The shaking, the exhaust and the noise go on all the time. aux: 1 the first room's. */
enum { TJ_WAIT, TJ_COME, TJ_REST, TJ_DRIVE, TJ_BRAKE, TJ_ARM, TJ_BACK, TJ_FIST, TJ_HEAD = 0x90, TJ_GAS };
static void tb_truckhold7(Obj *o, int f) { en_hold(o, f + 20 * (R(0xF3) & 1)); }   /* (TWICE7) */
static void ai_tb_truck7(Obj *o)
{
    uint8_t *m = ram7();
    const int t = o->timer;
    if (o->phase == TJ_GAS) {                            /* TExGus ($477AAC) */
        harmless(o); tb_truckhold7(o, 16 + t / 4); o->y -= 256;
        if (++o->timer >= 16) { o->fate = 2; o->hidden = 1; }
        return;
    }
    if (o->phase == TJ_HEAD) {
        const int up = o->aux;
        if (en_slot_kind(up) != T_TB_TRUCK7 || R(O_PHASE + up) < TJ_DRIVE || R(O_PHASE + up) > TJ_FIST) { o->fate = 2; o->hidden = 1; return; }
        o->x = en_get_x(up) - 2 * 256; o->y = en_get_y(up) - 32 * 256; o->hidden = 1; o->right = 0;
        box(o, 1, 1, 13, 22);
        if (!o->timer) { o->timer = 1; o->hp = 16; }
        const int hit = en_take_hits(o);
        if (hit) W(O_FLAGS + up, R(O_FLAGS + up) | 1);   /* (they blink with him) */
        if (hit == 2) { o->fate = 2; W(O_HP + up, 0); }
        return;
    }
    if (!o->phase) {
        const int i = placed(o);
        if (i < 0) { o->fate = 2; o->hidden = 1; return; }
        const int first = param(o, i);
        harmless(o); o->hidden = 1; o->aux = first; o->right = 1;
        if (m[first ? TB_JOE0 : TB_JOE5] == 3) { o->fate = 2; return; }
        if (first) {
            int there = 0;
            MM6_EACH_PLAYER there |= pl_alive() && R(O_XPAGE) == 1 && R(O_X) >= 144 && R(O_TYPE) != 3;
            if (!there) return;
            m[TB_JOE0] = 1; o->phase = TJ_COME; o->x = (CAM_X - 40) * 256; o->timer = 0;
        } else {
            if (R(O_XPAGE) < 5 || R(0x58)) return;       /* (he comes from the right) */
            m[TB_JOE5] = 2; o->phase = TJ_DRIVE; o->timer = 0; o->x = (5 * 256 + 32 + 40) * 256;
        }
    }
    o->right = 1; o->hidden = 0;
    if (o->phase < TJ_DRIVE && !mm6_coop_ready()) held_input(0);   /* (before he moves; two: turbo_each7) */
    if (o->phase >= TJ_DRIVE && !o->hp) {                /* he is hit once too often ($4778A8) */
        m[o->aux ? TB_JOE0 : TB_JOE5] = 3; m[TB_SHAKE] = 1;
        child_as(o, T_CBOMB7, px(o->x), px(o->y) - 17, 0, C7_BOOM);
        SFX7(d6s2, 0x27); mm6_music7_sfx_stop(SE7_dcrasher);
        en_screw(px(o->x), px(o->y) - 16);
        o->fate = 2; o->hidden = 1;
        return;
    }
    box(o, 6, 1, 46, 40);
    if (o->phase != TJ_REST) {
        const int c = room_time7();
        m[TB_SHAKE] = 2;
        if (c % 120 == 0) SFX7(dcrasher, 0x3B);
        if (c % 8 == 0) child(o, px(o->x) - 16, px(o->y) - 41, 0, TJ_GAS);
    }
    int alone = 1;
    for (int i = 8; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == T_TB_TRUCK7 && R(O_PHASE + i) == TJ_HEAD) alone = 0;
    if (alone && o->phase >= TJ_DRIVE) { const int s = child(o, px(o->x) - 2, px(o->y) - 32, 0, TJ_HEAD); if (s >= 0) W(O_AUX + s, o->slot); }
    W(O_INBOX + o->slot, 0);
    ++o->timer;
    const int his = player_x() - 16, ix = px(o->x) - 40;
    switch (o->phase) {
    case TJ_COME: tb_truckhold7(o, t / 5 % 4); o->x += 256; if (ix + 1 >= CAM_X) { o->phase = TJ_REST; o->timer = 0; } break;   /* (there: 32 px farther in; the camera goes left 64) */
    case TJ_REST: tb_truckhold7(o, 0); if (t >= 59) { m[TB_JOE0] = 2; o->phase = TJ_DRIVE; o->timer = 0; } break;
    case TJ_DRIVE:
        tb_truckhold7(o, t % 20 / 5);
        if (!solid7(o, 24, -17) && ix < (o->aux ? 1024 : 1792) - 64) o->x += 256;
        if (t % 20 == 1 && his < ix) { o->phase = TJ_BRAKE; o->timer = 0; }
        break;
    case TJ_BRAKE: tb_truckhold7(o, t / 10 == 1 ? 5 : 4); if (t >= 39) { o->phase = TJ_ARM; o->timer = 0; } break;
    case TJ_ARM: case TJ_FIST:
        tb_truckhold7(o, t < 30 ? 6 + t / 10 : o->phase == TJ_ARM ? 9 : 6);
        if (t == 21) SFX7(armreturn, 0x26);
        if (t >= 49) { o->phase = o->phase == TJ_ARM ? TJ_BACK : TJ_DRIVE; o->timer = 0; }
        break;
    default:
        tb_truckhold7(o, 10 + t % 15 / 5);
        if (!solid7(o, -24, -17) && ix > 0) o->x -= 0xC0;
        if (t % 15 == 1 && his > ix + 64) { o->phase = TJ_FIST; o->timer = 0; }
        if (o->timer >= 240) o->timer = 0;
    }
}

/* The roader (477BE4): to and fro on the spot three times, then at him: 1/8 px a frame faster each frame up to 2; 96 px past him or before a wall it
 * brakes, turns and waits 10 frames. phase 1: aux = its step, bits 2 up the rounds; 2: vx its speed, aux the wait; 3 the brakes. Truck Joe runs it over. */
enum { RO_REV = 1, RO_GO, RO_BRAKE };
static void ai_tb_roader7(Obj *o)
{
    static const int8_t v[4] = {-1, 2, 1, -2};
    static const uint8_t len[4] = {5, 10, 5, 10};
    box(o, 1, 3, 21, 25);
    if (en_take_hits(o) == 2) return;
    const int his = player_x(), x = px(o->x);
    if (!o->phase) { settle7(o, 13); o->phase = RO_REV; o->right = his > x; o->aux = o->right ? 1 : 3; o->timer = 0; o->vx = o->vy = 0; }
    const int t = o->timer++, w = o->right ? 1 : -1;
    if (o->phase == RO_REV) {
        const int step = o->aux & 3;
        en_hold(o, step); o->x += v[step] * 256;
        if (o->aux >= 12 && t == 4 && (step == 2 ? his <= x : step == 0 && his >= x)) { o->right = step == 0; o->phase = RO_GO; o->timer = o->aux = 0; o->vx = 0; }
        else if (t + 1 >= len[step]) { o->timer = 0; o->aux = step < 3 ? o->aux + 1 : o->aux < 12 ? (o->aux & ~3) + 4 : 12; }
    } else if (o->phase == RO_GO) {
        en_hold(o, 4 + t / 3 % 3); if (o->timer >= 9) o->timer = 0;
        if (o->aux) --o->aux;
        else {
            if (o->vx < 16) ++o->vx;
            o->x += o->vx * 32 * w;
            if ((o->right ? px(o->x) - his : his - px(o->x)) >= 96 || solid7(o, o->right ? 36 : -36, -2)) { o->phase = RO_BRAKE; o->timer = 0; }
        }
    } else {
        en_hold(o, t < 10 ? 7 : 2); o->x += 256 * w;
        if (t >= 19) { o->right = !o->right; o->phase = RO_GO; o->timer = 0; o->aux = 10; o->vx = 0; }
    }
    if (solid7(o, -11, -2)) o->x += 256 * (16 - ((px(o->x) - 11) & 15)); else if (solid7(o, 10, -2)) o->x -= 256 * (((px(o->x) + 10) & 15) + 1);
    if (solid7(o, 0, 13)) { tb_snap7(o, 13); o->vy = 0; } else { o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64; }
    for (int i = 8; i <= LAST_SLOT; ++i)
        if (en_slot_kind(i) == T_TB_TRUCK7 && R(O_PHASE + i) >= TJ_DRIVE && R(O_PHASE + i) <= TJ_FIST && abs(px(o->x) - px(en_get_x(i))) < 23 && abs(px(o->y) - px(en_get_y(i))) < 20) { SFX7(athit, 0x35); o->fate = 1; }
}

/* Bakkon (4780D4): shut, nothing hurts it, 100 frames; then it leaps 52 px high, open, with three shots at the top; 5 frames on the ground. */
static void ai_tb_bakkon7(Obj *o)
{
    if (child7(o)) return;
    if (!o->phase) { o->phase = 1; o->timer = 0; settle7(o, 13); }
    box(o, o->phase == 2 ? 1 : 6, 2, 12, 25);
    if (en_take_hits(o) == 2) return;
    if (o->phase == 1) {
        en_face_player(o); en_hold(o, 0);
        if (++o->timer >= 100) { o->phase = 2; o->vy = -20 * 64; }
    } else if (o->phase == 2) {
        o->y += o->vy; if (o->vy < 20 * 64) o->vy += 64;
        en_hold(o, o->vy > -15 * 64 && o->vy <= 15 * 64 ? 1 : 2);
        if (!o->vy) {
            const int w = o->right ? 1 : -1;
            shoot7(o, 0, -2, w * 512, 0, 2); shot7(o, 0, -2, w * 362, -362, 2);
            if (w > 0) shot7(o, 0, -2, 362, 362, 2); else shot7(o, 0, -2, -419, 294, 2);   /* (315 degrees, but 215) */
        }
        if (o->vy > 0 && solid7(o, 0, 13)) { tb_snap7(o, 13); o->phase = 3; o->timer = 0; o->vy = 0; }
    } else { en_hold(o, 3); if (++o->timer >= 5) { o->phase = 1; o->timer = 0; } }
}

/* The tyres on chains (478578, 47840C): eight, 110 px apart, on a ring of 880 px: down at the right end of the room, left at 1 px a frame, up at its left end.
 * One place on the ring moves them all (TB_RING); who is near the picture has an object. He stands on one and rides; at its side it throws him back. */
static void tb_place7(int i, int *x, int *y)             /* its middle */
{
    const int q = (ram7()[TB_RING] | ram7()[TB_RINGH] << 8) + 110 * i, p = q % 880;
    *x = 1024 + 16 + (p < 72 ? 1888 : p < 808 ? 1888 - (p - 72) : 1152); *y = 80 - (p < 72 ? 72 - p : p < 808 ? 0 : p - 808);
}
static int tb_ringroom7(int p) { return p >= 8 && p <= 12; }
static void tb_ring7(int k)
{
    uint8_t *m = ram7();
    if (!tb_ringroom7(R(O_XPAGE)) || R(0x58)) return;
    const int q = (m[TB_RING] + (m[TB_RINGH] << 8) + 1) % 880;
    m[TB_RING] = (uint8_t)q; m[TB_RINGH] = (uint8_t)(q >> 8);
    int l = 0, r = 0;
    en_sides(&l, &r);
    for (int i = 0; i < 8; ++i) {
        int x, y, there = 0;
        tb_place7(i, &x, &y);
        if (x < CAM_X - l - 40 || x > CAM_X + 256 + r + 40) continue;
        for (int j = 8; j <= LAST_SLOT; ++j) there |= en_slot_kind(j) == T_TB_TYRE7 && R(O_PHASE + j) && R(O_AUX + j) == i;
        if (there) continue;
        const int j = en_spawn(k, T_TB_TYRE7, x, y < 8 ? 8 : y, 0);
        if (j >= 0) { W(O_PHASE + j, 1); W(O_AUX + j, i); W(O_TIMER + j, 0); }
    }
}
static void ai_tb_tyre7(Obj *o)
{
    static const uint8_t f[10] = {0, 1, 2, 1, 0, 1, 2, 1, 0, 1};
    int x, y;
    W(O_INBOX + o->slot, 0);
    if (!o->phase || !tb_ringroom7(R(O_XPAGE))) { harmless(o); o->fate = 2; o->hidden = 1; return; }
    const int on = en_rider(o);
    const int32_t x0 = o->x, y0 = o->y;
    tb_place7(o->aux, &x, &y);
    o->x = x * 256; o->y = (y < 8 ? 8 : y) * 256;
    solid_box(o, 0x50, 22, 22);
    en_carry(o, on, x0, y0);
    en_hold(o, o->phase > 1 ? f[o->timer / 10] : 1);
    if (o->phase > 1 && ++o->timer >= 90) { o->phase = 1; o->timer = 0; }
}
static void tb_thrown7(int k)                            /* a player at a tyre's side: 1.4 px a frame, less and less for 30 frames ($478608, $478634) */
{
    uint8_t *m = ram7() + TB_PUSH;
    int v = (int8_t)*m;
    if (!tb_ringroom7(R(O_XPAGE)) || R(0x58) || !pl_alive() || R(O_YPAGE)) { *m = 0; return; }
    const int x = px(en_get_x(0)), y = R(O_Y);
    for (int i = 8; i <= LAST_SLOT; ++i) {
        if (en_slot_kind(i) != T_TB_TYRE7 || !R(O_PHASE + i) || !R(O_CLASS + i)) continue;
        const int dx = x - px(en_get_x(i)), dy = y - R(O_Y + i);
        if (abs(dx) > 20 || dy < -20 || dy > 11 + HEAD - 2) continue;
        v = dx < 0 ? -30 : 30;
        if (R(O_PHASE + i) == 1) { W(O_PHASE + i, 2); W(O_TIMER + i, 0); }
    }
    if (v) { en_push_player(k, v * 12); v -= v > 0 ? 1 : -1; }
    *m = (uint8_t)v;
}

/* The robot on its tyres (478958): stands in the air, 35 px over its place, and shoots a tyre off its foot every 70 frames (the first after 30), onto which
 * it falls. On the last one's floor it leaps at him: 90 frames after that, then 30 after each landing. vx: the tyres left, aux 1 it is in a leap. */
enum { ST_STAND = 1, ST_LEAP, ST_TYRE = 0x90, ST_HEAD, ST_HANG = -100 };
static void ai_tb_stack7(Obj *o)
{
    static const uint8_t f[5][2] = {{0, 70}, {1, 73}, {2, 76}, {1, 79}, {0, 90}};
    const int w = o->right ? 1 : -1;
    if (o->phase == ST_TYRE) {                           /* TTWheelAt ($479038) */
        shot_box(o, 2, 19, 13); en_hold(o, 15 + o->timer / 3 % 3); o->timer = (o->timer + 1) % 9;
        o->x += 3 * 256 * w;
        if (solid7(o, -10, 0) || solid7(o, 9, 0)) { SFX7(explosion, 0x27); o->fate = 5; return; }
        o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
        if (solid7(o, 0, 7)) { tb_snap7(o, 7); o->vy = 0; }
        return;
    }
    if (o->phase == ST_HEAD) {                           /* THeadEffect ($479254) */
        harmless(o); en_hold(o, 9); o->y -= 4 * 256;
        if (++o->timer >= 10) { SFX7(explosion, 0x27); o->fate = 5; }
        return;
    }
    if (!o->phase) { o->phase = ST_STAND; o->y -= 35 * 256; o->timer = 40; o->aux = 0; o->vx = 3; o->vy = ST_HANG * 64; en_face_player(o); }
    box(o, 1, 2, 24, o->vx ? 12 + 14 * o->vx : 18);
    if (en_take_hits(o) == 2) { if (o->vx) child(o, px(o->x), px(o->y) - 7 * o->vx + 3, o->right, ST_HEAD); return; }
    if (o->vx) {
        int e = 0;
        while (o->timer % 90 >= f[e][1]) ++e;
        en_hold(o, 9 - 3 * o->vx + f[e][0]);
        if (o->vy != ST_HANG * 64) {
            if (o->vy > 0) o->y += o->vy;
            if (o->vy < 28 * 64) o->vy += 64;
            if (solid7(o, 0, 5 + 7 * o->vx)) tb_snap7(o, 5 + 7 * o->vx);
        }
        if (++o->timer < 70) return;
        const int s = child(o, px(o->x), px(o->y) - 2 + 7 * o->vx, o->right, ST_TYRE);
        if (s >= 0) W(O_TIMER + s, 0);
        o->y -= (o->vx > 1 ? 7 : 4) * 256; --o->vx; o->vy = -8 * 64; o->timer = 0;
        return;
    }
    if (o->aux & 1) {
        o->x += 2 * 256 * w;
        if (o->right ? solid7(o, 11, -8) || solid7(o, 11, 5) : solid7(o, -12, -8) || solid7(o, -12, 5)) { o->x -= 2 * 256 * w; o->right = !o->right; }
    }
    if ((o->aux & 1) || o->vy > 0) o->y += o->vy;
    if (o->vy < 28 * 64) o->vy += 64;
    if (o->vy < 0) { if (solid7(o, -11, -9) || solid7(o, 10, -9)) o->vy = 0; }
    else if (solid7(o, -11, 8) || solid7(o, 10, 8)) {
        tb_snap7(o, 8);
        if (o->vy > 64) { o->aux |= 18 << 2; SFX7(etyakuti, 0x26); }
        o->vy = 0;
        if (o->aux & 1 && o->timer > 90) o->timer = 90;
        o->aux &= ~1;
    }
    { static const uint8_t land[6] = {3, 4, 5, 4, 3, 0}; const int left = o->aux >> 2; en_hold(o, 9 + (left && !(o->aux & 1) ? land[(18 - left) / 3] : 0)); if (left) o->aux -= 4; }
    ++o->timer;
    if (o->timer == 90 || (o->timer == 120 && !(o->aux & 1))) {
        if (o->timer == 90) o->right = player_x() > px(o->x);
        o->vy = -20 * 64; o->aux = 1;
    }
    if (o->timer > 200) o->timer = 200;
}

/* A fire block (47A31C) from its room's start: 108 frames after its wait the flame grows to 64 px in 16 frames, shrinks again (or stays for 30), and the other wait
 * begins. len: the flame; gives its window: 0 dark, 1 green, 2 white, 3 red, 4 all of them (cells f of turbo_cell7). Frozen by the Freeze Cracker (47A9B4) all
 * of that stands still for 180 frames, and the flame is ice to stand on. */
static int tb_burn7(int i, int *len)
{
    int t = room_time7() + k_tb_fire7[i].at - 180 * ram7()[TB_COLD + i], half = 0, all[2];
    for (int j = 8; j <= LAST_SLOT; ++j) if (en_slot_kind(j) == T_TB_FLAME7 && R(O_PHASE + j) == 2 && R(O_AUX + j) == i) t += R(O_TIMER + j);
    for (int j = 0; j < 2; ++j) all[j] = k_tb_fire7[i].w[j] + (k_tb_fire7[i].stay[j] ? 169 : 139);
    t = (t % (all[0] + all[1]) + all[0] + all[1]) % (all[0] + all[1]);
    if (t >= all[0]) { t -= all[0]; half = 1; }
    const int u = ++t - k_tb_fire7[i].w[half], end = k_tb_fire7[i].stay[half] ? 154 : 124;   /* (it counts first) */
    *len = u < 108 ? 0 : u < 124 ? 4 * (u - 107) : u < end ? 64 : 64 - 4 * (u - end + 1);
    return u < 0 ? 0 : u < 90 ? u / 30 : u < 108 ? 3 + u % 6 / 3 : 3;
}
static void ai_tb_flame7(Obj *o)
{
    int len;
    if (!o->phase) { const int i = placed(o); if (i < 0) { o->fate = 2; o->hidden = 1; return; } o->aux = param(o, i); o->phase = 1; }
    const int down = k_tb_fire7[o->aux].y < 8, ice = o->phase == 2, base = (k_tb_fire7[o->aux].y + (down ? 3 : 1)) * 16;
    tb_burn7(o->aux, &len);
    const int l = (len + 7) & ~7;
    o->right = 0; o->up = down;
    o->y = (down ? base + (l - 12) / 2 : base - (l - 12) / 2) * 256;
    o->hidden = !l || (ice && o->timer < 30 && o->timer % 4 >= 2);
    if (l) en_hold(o, (ice ? 24 : 0) + 3 * (l / 8 - 1) + room_time7() / 5 % 3);
    const int v = R(O_INBOX + o->slot);
    if (ice) {
        W(O_INBOX + o->slot, 0);
        if (l > 12) solid_box(o, 0x50, 20, l - 12); else o->cls = 0;
        if (!--o->timer) o->phase = 1;
        return;
    }
    if (len == 4 && px(o->x) > CAM_X - 16 && px(o->x) < CAM_X + 272) SFX7(fire, 0x31);
    if (l <= 12) { harmless(o); return; }
    if (hit7(v, 2)) { W(O_INBOX + o->slot, 0); ++ram7()[TB_COLD + o->aux]; o->phase = 2; o->timer = 180; return; }
    if (hit7(0xE1, 2)) { W(O_INBOX + o->slot, 0); box(o, 1, 4, 20, l - 12); } else shot_box(o, 4, 20, l - 12);
}

/* The shaft's fires (TDeathFire, 47B600): from its wall, after its delay, 4 px a frame to the next wall; it stays, and whoever is not blinking dies in it. There
 * the shaft is one room and the delays count from its top; here each of its pages is, and they count from when he is on it (what he needs for the ones above, off:
 * 0, 70, 195, 300). What the head leaves behind is background: too much for sprites. */
static const struct { uint8_t x, y, right, at; } k_tb_shaft7[15] = {   /* (cells of the map) */
    {190, 16, 0, 40}, {177, 21, 1, 55}, {190, 23, 0, 70}, {177, 29, 1, 35}, {177, 31, 1, 50}, {177, 37, 1, 110}, {177, 43, 1, 35}, {177, 47, 1, 65},
    {190, 45, 0, 50}, {190, 49, 0, 80}, {190, 53, 0, 105}, {177, 62, 1, 55}, {177, 66, 1, 70}, {190, 60, 0, 40}, {190, 68, 0, 85}};
enum { TS_WAIT = 1, TS_BURN, TS_HEAD = 0x90 };
static void ai_tb_shaft7(Obj *o)
{
    const int t = room_time7() / 5 % 3;
    harmless(o);
    W(O_INBOX + o->slot, 0);
    if (o->phase == TS_HEAD) {
        const int up = o->aux;
        en_hold(o, t);
        if (en_slot_kind(up) != T_TB_SHAFT7 || R(O_PHASE + up) != TS_BURN || solid7(o, 0, 0)) { o->fate = 2; o->hidden = 1; return; }
        o->x += (o->right ? 4 : -4) * 256;
        W(O_TIMER + up, R(O_TIMER + up) + 1);
        return;
    }
    if (!o->phase) {
        const int i = placed(o);
        if (i < 0) { o->fate = 2; o->hidden = 1; return; }
        o->aux = param(o, i); o->phase = TS_WAIT; o->timer = 0; o->hidden = 1; o->right = k_tb_shaft7[o->aux].right;
    }
    const int page = px(o->x) >> 8, start = page * 256 + (k_tb_shaft7[o->aux].x - 176) * 16, y = px(o->y);
    o->right = k_tb_shaft7[o->aux].right;
    if (R(0x58) || R(O_XPAGE) != page) return;
    if (o->phase == TS_WAIT) {
        o->hidden = 1;
        int gone = 0;                                    /* how long it burns already when it comes into the picture: then its head is that far */
        if (mm6_tall_on()) {                             /* (one player: the shaft is one room, as there) */
            static const uint16_t top[4] = {0, 70, 195, 300};
            gone = room_time7() - k_tb_shaft7[o->aux].at - top[(k_tb_shaft7[o->aux].y / 14 - 1) & 3];
            if (gone < 0) return;
        } else if (++o->timer < k_tb_shaft7[o->aux].at) return;
        int n = 0;
        while (n < gone && n < 64 && !solid7(o, (o->right ? 4 : -4) * n, 0)) ++n;
        if (gone < 8) SFX7(fire, 0x31);
        o->phase = TS_BURN; o->timer = n; o->hidden = 0;
        if (n == gone) {
            const int s = child(o, px(o->x) + (o->right ? 4 : -4) * n, y, o->right, TS_HEAD);
            if (s >= 0) W(O_AUX + s, o->slot);
        }
    }
    o->x = (start + (o->right ? 12 : 4)) * 256;
    en_hold(o, 4 + 2 * t);
    const int to = start + (o->right ? 4 : -4) * o->timer;   /* the head's left edge */
    int l = 0, r = 0;
    en_sides(&l, &r);
    if (CAM_X == page * 256) {
        uint8_t burn[4], pal;
        if (mm6x9_alt(mm6x_x9_stage(o->stage), page, o->right ? 8 : 9, 1, burn, &pal)) {
            const uint8_t up[4] = {0, 0, burn[0], burn[1]}, low[4] = {burn[2], burn[3], 0, 0};
            for (int c = o->right ? 2 : to >> 4 & 15; c <= (o->right ? to >> 4 & 15 : 13); ++c) { en_put_cell(page * 256 + c * 16, y - 16, up, pal); en_put_cell(page * 256 + c * 16, y, low, pal); }
        }
    }
    MM6_EACH_PLAYER {
        int x, hy;
        en_player_pos(&x, &hy);
        if (pl_alive() && !R(0xA2) && abs(hy - y) < 8 + HEAD && x + 6 > (o->right ? start : to) && x - 6 < (o->right ? to : start) + 16) W(O_HP, 0x80);   /* (100 there: MM6 runs his death) */
    }
}

/* The special signal ($4794CC): only the Thunder Bolt hits it. It blinks for a second, its lights run for two, then it gives what it has: there the homing part of the
 * Super Arm, which the shop sells here (mm6_adapt.c); here a big screw. */
static void ai_tb_light7(Obj *o)
{
    uint8_t *m = ram7();
    const int v = R(O_INBOX + o->slot);
    W(O_INBOX + o->slot, 0);
    harmless(o); o->hidden = 1; o->right = 0;
    if (m[TB_LIGHT] >= 180) { o->fate = 2; return; }
    if (!m[TB_LIGHT]) {
        if (hit7(v, 4)) { m[TB_LIGHT] = 1; SFX7(athit, 0x35); }
        else if (hit7(0xE1, 4)) box(o, 0xA, 0, 48, 32);
        return;
    }
    if (++m[TB_LIGHT] == 180 && !mm6_tanks_make_item(-1, 0x1D, MM6_TANK_SCREW_L, px(o->x), px(o->y) - 24)) --m[TB_LIGHT];   /* (no slot free: the next frame) */
}

/* ---- the ride on the lorry (rooms 14 and 15, pages 27 to 31) ----
 * It stands still, and what is around it moves (TSisiScroll 47BE58): the sky 1 px a frame to the left, the hills and the road 2: bands of the picture. That
 * works since they repeat within a screen: every 16, 4 and 2 cells. Beaten, it stops at once there; here the bands run on till they are where the map has
 * them (two seconds), for the next room has no bands. TB_LORRY: 1 beaten. */
static void tb_ride7(int k)
{
    uint8_t *m = ram7();
    const int p = R(O_XPAGE);
    for (int y = 1; y <= 10; ++y) for (int x = 7; x <= 8; ++x) mm6_crossover_switch_set(k, 30 * 256 + x * 16 + 8, y * 16 + 8, M10_SW_GOAL, !m[TB_LORRY]);   /* ($47BF92, $47C881) */
    if (p < 27 || p > 31 || R(0x58) || R(0xF9)) return;
    if (!m[TB_LORRY]) { ++m[TB_SKY]; m[TB_HILL] = (m[TB_HILL] + 2) & 63; SFX7(carloop, 0x3B); }
    else {
        if (m[TB_SKY]) m[TB_SKY] = m[TB_SKY] > 253 ? 0 : m[TB_SKY] + 2;
        if (m[TB_HILL]) m[TB_HILL] = (m[TB_HILL] + 2) & 63;
        if (!m[TB_SKY] && !m[TB_HILL]) return;
    }
    Mm6x4Layer l = {0};
    const uint8_t cam = (uint8_t)CAM_X;
    l.screen = -1;
    l.topx = 1; l.top_x = (uint8_t)(cam + m[TB_SKY]);
    l.nsplit = 3;
    l.split[0] = (Mm6x4Split){.line = 80, .layer = 0, .y = 80, .cam = 0, .x = (uint8_t)(cam + m[TB_HILL])};
    l.split[1] = (Mm6x4Split){.line = 112, .layer = 0, .y = 112, .cam = 1};
    l.split[2] = (Mm6x4Split){.line = 224, .layer = 0, .y = 224, .cam = 0, .x = (uint8_t)(cam + m[TB_HILL])};
    mm6x4_layer(k, &l);
}

/* the two walls of turbo_change7: they hold him back, no more. Bass's shots, which end at a wall, could not reach the lion's eye */
int mm6_enemies_unseen_wall(int stage, int x, int y)
{
    if (mm6x_x9_stage(stage) != TURBO7) return 0;
    const int p = x >> 8, c = (x & 255) >> 4, row = y >> 4;
    return (p == 5 && !c && row >= 6 && row <= 12) || (p == 30 && (c == 7 || c == 8) && row >= 1 && row <= 10);
}
/* The lion lorry's front (TSisiTruck 47C12C), 24 hits in its eye, which is shut for 45 frames after each. The more it has lost, the sooner its mouth opens
 * (after 80 frames and twice opening and shutting it) and lets out small lions, in one of seven ways: they fly out to the right and come back at five
 * heights. The picture is background (turbo_cell7). aux: the way, vx: the eye. */
enum { LY_ON = 1, LY_LION = 0x90, LY_PART };
static void ai_tb_lorry7(Obj *o)
{
    static const uint8_t way[7][4][2] = {                /* after how many frames, how high: bits 0 to 4 are 80, 96 ... 144 */
        {{10, 0x11}, {50, 0x18}}, {{30, 0x10}, {40, 8}}, {{10, 0x10}, {30, 1}, {40, 2}, {50, 4}}, {{30, 0x11}}, {{10, 0x10}, {30, 2}, {50, 0x10}}, {{10, 1}, {20, 2}, {30, 4}},
        {{30, 0x10}, {35, 8}, {40, 4}}};
    static const uint8_t mouth[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 1, 0};
    uint8_t *m = ram7();
    if (o->phase == LY_LION) {                           /* TMiniSisi (47CABC) */
        box(o, 1, 2, 37, 14);
        if (!o->timer) { o->timer = 1; o->hp = 4; }
        if (m[TB_LORRY]) { o->fate = 5; return; }
        if (en_take_hits(o) == 2) { o->fate = 5; return; }
        en_hold(o, R(0xF3) / 3 % 3);
        const int left = px(o->x) >> 8 >= 30 ? 30 * 256 : CAM_X;
        if (o->right) { o->x += 3 * 256; if (px(o->x) - 24 >= left + 256 + 48) { o->right = 0; o->y = (o->aux + 24) * 256; } }
        else { o->x -= 3 * 256; if (px(o->x) + 24 <= left) { o->fate = 2; o->hidden = 1; } }
        return;
    }
    if (o->phase == LY_PART) {                           /* TSisiBroken (47CC8C) */
        harmless(o); en_hold(o, 3 + o->aux); o->right = 0;
        o->hidden = R(0xF3) & 2;
        o->x += o->vx; o->y += o->vy;
        if (o->vy < 28 * 64) o->vy += 64;
        if (!o->timer && solid7(o, 0, 0)) { o->timer = 1; o->vy = -16 * 64; }
        if (px(o->y) > 236) o->fate = 2;
        return;
    }
    o->hidden = 1; o->right = 0;
    if (m[TB_LORRY]) { o->fate = 2; return; }
    if (!o->phase) { o->phase = LY_ON; o->timer = 0; o->aux = 0; o->vx = 0; }
    if (o->vx) { --o->vx; box(o, 6, 0, 14, 18); } else box(o, 0xA, 0, 14, 18);
    if (R(0x58) || R(O_XPAGE) < 30) { harmless(o); return; }
    const int hit = en_take_hits(o);
    if (hit == 2) {                                      /* ($47C780) */
        m[TB_LORRY] = 1; m[TB_EYES] = 4; m[TB_MOUTH] = 3;
        const int x = px(o->x) - 54 + 40, y = px(o->y) - 55 + 32 + 8;
        child_as(o, T_CBOMB7, x + 8, y + 8, 0, C7_BOOM);
        for (int i = 0; i < 5; ++i) {
            const int c = child(o, x + rnd(o) % 8 - 4, y + rnd(o) % 8 - 4, 0, LY_PART);
            if (c < 0) break;
            W(O_AUX + c, rnd(o) % 5); W(O_TIMER + c, 0);
            en_set_speed(c, (rnd(o) % 8 - 4) * 64, (-14 - rnd(o) % 6) * 64);
        }
        SFX7(d6s2, 0x27); mm6_music7_sfx_stop(SE7_carloop);
        en_screw(px(o->x), px(o->y));
        o->fate = 2;
        return;
    }
    if (hit) { o->vx = 45; SFX7(athit, 0x35); }
    if (o->fate == 1) o->fate = 0;
    static const uint8_t lid[9] = {1, 2, 3, 2, 1, 2, 3, 2, 1};
    m[TB_EYES] = o->vx ? lid[(o->vx - 1) / 5] : 0;
    const int t = ++o->timer;
    m[TB_MOUTH] = t < 120 ? mouth[t / 10] : t < 140 ? mouth[8 + (t - 120) / 5] : t < 145 ? 1 : 2;
    if (t < 150) return;
    if (!o->aux) o->aux = 1 + rnd(o) % 7;
    for (int i = 0; i < 4; ++i) {
        const uint8_t *w = way[o->aux - 1][i];
        for (int h = 0; w[0] && t - 150 == w[0] && h < 5; ++h) if (w[1] >> h & 1) {
            const int c = child(o, px(o->x) - 54 + 46 + 24, px(o->y) - 55 + 72 + 8, 1, LY_LION);
            if (c >= 0) { W(O_AUX + c, 80 + 16 * h); W(O_TIMER + c, 0); }
            SFX7(jet, 0x3B);
        }
    }
    if (t == 210) { o->timer = 2 * (24 - o->hp); o->aux = 0; m[TB_MOUTH] = 0; }
}

/* ---- Proto Man (TTurboBlues $479D1C), in the room beside the big signals: he whistles, comes, says his words and goes. Mega Man walks to x 48 and waits. ---- */
enum { TT_NONE, TT_WALK, TT_WHISTLE, TT_FALL, TT_FORM, TT_WAIT, TT_TEXT, TT_READ, TT_AFTER, TT_UNFORM, TT_RISE, TT_EMPTY, TT_MET };
static int tb_talkt7(void) { return ram7()[TB_TT] | ram7()[TB_TTH] << 8; }
static void tb_talkto7(int step) { uint8_t *m = ram7(); m[TB_TALK] = (uint8_t)step; m[TB_TT] = m[TB_TTH] = 0; }
static void tb_talk7(void)                               /* once a frame */
{
    static const char *const talk[2][3] = TB_TALK7;
    uint8_t *m = ram7();
    const int s = m[TB_TALK], next = m[TB_NEXT], t = tb_talkt7() + 1;
    m[TB_NEXT] = 0;
    if (!s && mm6_bass_guest()) { tb_talkto7(TT_MET); return; }   /* (Proto Man and Bass have no stories) */
    if (s == TT_MET) return;
    if (R(O_XPAGE) != 16 || R(0x58)) { if (s && !mm6_coop_ready()) tb_talkto7(TT_NONE); return; }
    m[TB_TT] = (uint8_t)t; m[TB_TTH] = (uint8_t)(t >> 8);
    int there = 1;
    if (s == TT_TEXT || s == TT_READ) show7(talk[m[TB_TEXT] & 1], 3, m[TB_CHARS], TB_TALKX7 * 16, (TB_TALKY7 + 1) * 16 + 8, 0x21, 1);
    switch (s) {
    case TT_NONE: if (t > 8) tb_talkto7(TT_WALK); break;
    case TT_WALK:
        MM6_EACH_PLAYER if (pl_alive() && (R(O_X) < 48 || R(0x94) > 2)) there = 0;
        if (there || t > 240) tb_talkto7(TT_WHISTLE);
        break;
    case TT_WHISTLE: if (t == 29) { W(0xDC, 0x1A); SFX7(blues, 0x3C); } if (t >= 239) tb_talkto7(TT_FALL); break;
    case TT_FORM: if (t == 1) SFX7(teleportin, 0x3C); if (t >= 9) tb_talkto7(TT_WAIT); break;
    case TT_WAIT: if (t >= 51) { m[TB_TEXT] = 0; m[TB_CHARS] = 0; tb_talkto7(TT_TEXT); } break;
    case TT_TEXT: {
        const char *const *w = talk[m[TB_TEXT] & 1];
        const int all = all7(w, 3);
        if (next) m[TB_CHARS] = (uint8_t)(m[TB_CHARS] + 10); else if (t % 5 == 0) ++m[TB_CHARS];
        if (m[TB_CHARS] >= all) { m[TB_CHARS] = (uint8_t)all; tb_talkto7(TT_READ); }
        break;
    }
    case TT_READ: if (t < 180 && !next) break; m[TB_CHARS] = 0; if (m[TB_TEXT]) tb_talkto7(TT_AFTER); else { m[TB_TEXT] = 1; tb_talkto7(TT_TEXT); } break;
    case TT_AFTER: if (t >= 120) { SFX7(teleportout, 0x3C); tb_talkto7(TT_UNFORM); } break;
    case TT_UNFORM: if (t >= 6) tb_talkto7(TT_RISE); break;
    case TT_EMPTY: if (t >= 60) { tb_talkto7(TT_MET); W(0xDC, 0x01); } break;   /* (the stage's song, from its beginning) */
    default: if (t > 90) tb_talkto7(s == TT_FALL ? TT_FORM : TT_EMPTY);   /* (his picture says when: ai_tb_proto7) */
    }
}
static void tb_listen7(void)                             /* each player's pad: not his meanwhile */
{
    uint8_t *m = ram7();
    const int s = m[TB_TALK];
    if (!s || s == TT_MET || R(O_XPAGE) != 16) return;
    if (mm6_coop_down() & 0x80) m[TB_NEXT] = 1;
    held_input(s == TT_EMPTY && tb_talkt7() >= 59);
    if (s == TT_WALK && R(O_X) < 48) W(0x40, 1);
}
static void ai_tb_proto7(Obj *o)
{
    const uint8_t *m = ram7();
    const int s = m[TB_TALK], t = tb_talkt7();
    harmless(o); o->right = 0; o->hidden = 1;
    W(O_INBOX + o->slot, 0);
    if (s == TT_MET) { o->fate = 2; return; }
    if (!mm6_coop_ready()) tb_listen7();                 /* (before he moves; two: turbo_each7) */
    if (!o->phase) { o->phase = 1; o->aux = px(o->y); }
    if (s < TT_FALL || s == TT_EMPTY) { o->y = o->aux * 256; return; }
    o->hidden = 0;
    if (s == TT_FALL) {
        en_hold(o, 0);
        if (t <= 1) o->y = 0;
        o->y += 8 * 256;
        if (px(o->y) >= o->aux) { o->y = o->aux * 256; tb_talkto7(TT_FORM); }
    } else if (s == TT_FORM) en_hold(o, t < 3 ? 1 : t < 6 ? 2 : 3);
    else if (s == TT_UNFORM) en_hold(o, t < 3 ? 2 : t < 6 ? 1 : 0);
    else if (s == TT_RISE) { en_hold(o, 0); o->y -= 8 * 256; if (px(o->y) <= 8) { o->y = 8 * 256; o->hidden = 1; tb_talkto7(TT_EMPTY); } }
    else en_hold(o, 3);
}

/* ---- the stage's rules ---- */
static int turbo_step7(int who, unsigned t)
{
    const uint8_t *m = ram7();
    int len;
    switch (who) {
    case TW_LAMP: return (int)(t / 30 % 4);
    case TW_SPECIAL: return !m[TB_LIGHT] || m[TB_LIGHT] >= 180 ? 3 : m[TB_LIGHT] < 60 ? m[TB_LIGHT] % 6 < 3 ? 3 : 4 : (m[TB_LIGHT] - 60) % 120 / 30;
    case TW_TYRE: return m[TB_LORRY] ? 0 : (int)(t / 10 % 2);
    case TW_EYES: return m[TB_EYES];
    case TW_MOUTH: return m[TB_MOUTH];
    case TW_STILL: return 0;
    case TW_BURN: return room_time7() / 5 % 3;
    }
    if (who >= TW_WORDS) {
        static const char *const talk[2][3] = TB_TALK7;
        const int l = (who - TW_WORDS) / TB_TALKW7, at = (who - TW_WORDS) % TB_TALKW7 * 2, text = m[TB_TEXT] & 1;
        int n = m[TB_CHARS] - at;
        if (own7(talk[text], 3)) return 0;
        for (int i = 0; i < l; ++i) n -= (int)strlen(talk[text][i]);
        return n <= 0 || at >= (int)strlen(talk[text][l]) ? 0 : text * 2 + (n > 1 ? 2 : 1);
    }
    return tb_burn7(who - TW_FIRE, &len);
}
#include "mm6_b7_turbo.h"
/* The hole in the middle of page 10 (columns 9 and 10). MM6 changes the room with the picture where it is, and the room below is one screen: so while he
 * falls in, the picture goes back to the page's start, 4 px a frame, and gets its columns at the left. */
static void tb_column7(int s, int page, int c)
{
    for (int y = 0; y < 15; ++y) {
        uint8_t t[4], pal;
        if (mm6x9_cell(s, page, c, y, t, &pal) >= 0) en_put_cell(page * 256 + c * 16, y * 16, t, pal);
    }
}
static void tb_hole7(int s)
{
    if (R(0x57) == 5 && !R(0x56) && R(O_XPAGE) == 5 && R(O_X) < 0x18) tb_column7(s, 5, 0);   /* (before the way out at the left: MM6 leaves the 8 px it hides there as they were) */
    const int cam = R(0x57) << 8 | R(0x56), to = cam - 4 > 10 * 256 ? cam - 4 : 10 * 256;
    if (R(0x58) || R(O_YPAGE) || R(O_XPAGE) != 10 || R(O_X) < 0x90 || R(O_X) >= 0xB0 || R(O_Y) < 0x88 || cam <= 10 * 256 || cam > 10 * 256 + 0x40) return;
    W(0x71, 0); W(0x56, to & 255); W(0xF7, to & 255);
    tb_column7(s, 10, ((to & 255) + 7) >> 4);
}
static void turbo_tick7(int k, int s)
{
    uint8_t *m = ram7();
    if (mm6_coop_leading()) return;
    if (m[TB_SHAKE]) { --m[TB_SHAKE]; W(SHAKE_X, m[TB_SHAKE] && R(0xF3) & 2); }
    for (int y = 6; y < 13; ++y) mm6_crossover_switch_set(k, 5 * 256 + 8, y * 16 + 8, M10_SW_GOAL, m[TB_JOE5] != 3);
    tm_enter7(k);
    tb_hole7(s);
    tb_ring7(k);
    tb_talk7();
    tb_ride7(k);
}
static void turbo_duel7(int k, int s)
{
    uint8_t *m = ram7(); (void)s;
    if (m[TB_SHAKE]) { --m[TB_SHAKE]; W(SHAKE_X, m[TB_SHAKE] && R(0xF3) & 2); }
    tm_enter7(k);
}
static void turbo_each7(int k, int s)
{
    (void)s;
    uint8_t *m = ram7();
    const int held = m[TB_JOE0] == 1;
    if (held) { face7(0); held_input(0); } else if (m[TB_HELD]) held_input(1);
    m[TB_HELD] = (uint8_t)held;
    if (R(O_XPAGE) == 4 && R(O_X) >= 0xE0 && R(O_X) < 0xF8 && R(O_Y) > 0xA8 && !R(O_YPAGE)) W(O_X, 0xF8);   /* (MM6 takes him 40 px in from the room at the right: that is into a block) */
    tb_thrown7(k);
    tb_listen7();
    tm_room7(k, s);
}
#endif
#ifdef E7_STAGES
    [6] = {turbo_tick7, turbo_each7, .step = turbo_step7, .draw = turbo_draw7, .duel = turbo_duel7, .duel1 = tm_room7},
#endif
