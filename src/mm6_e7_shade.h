/* [MM7] Shade Man's stage (shade), from Rockman 7 FC: its enemies, its rooms' machinery and Shade Man. Sections as mm6_e7.h's, read with them
 * (mm6_e7_all.h). What the demake's program does and where: tools/crossover/mm7/STAGE_shade.md. The pumpkin, the lift, the talks and the
 * fights are in mm6_b7_shade.h. */
#ifdef E7_ENUM
       T_SH_KYORON7, T_SH_CANDLE7, T_SH_BATTON7, T_SH_COFFIN7, T_SH_ZOMBIE7, T_SH_PART7, T_SH_MOON7, T_SH_GIRIAMU7, T_SH_RAGGER7, T_SH_PRESS7,
       T_SH_VAN7, T_SH_VANAT7, T_SH_LIFT7, T_SH_BOSS7, T_SH_NOTE7, T_SH_BLUES7, T_SH_BSHOT7, T_SH_FORTE7, T_SH_GOSPEL7,
#endif
#ifdef E7_MASTERS
    {MM6X_X9_MM7 + 7, T_SH_BOSS7, 72, 15, {0}, {0}, {0}, {0}, {0}, 0, 7, {{8, 1}, {0, 15}, {1, 3}, {2, 7}, {5, 4}, {7, 4}, {4, 1}}},
#endif
#ifdef E7_MATES
    {MM6X_X9_MM7 + 7, T_SH_ZOMBIE7}, {MM6X_X9_MM7 + 7, T_SH_PART7}, {MM6X_X9_MM7 + 7, T_SH_MOON7}, {MM6X_X9_MM7 + 7, T_SH_VANAT7}, {MM6X_X9_MM7 + 7, T_SH_LIFT7}, {MM6X_X9_MM7 + 7, T_SH_NOTE7},
    {MM6X_X9_MM7 + 7, T_SH_BSHOT7}, {MM6X_X9_MM7 + 7, T_SH_GOSPEL7},
#endif
#ifdef E7_ROWS
    {M7(0xB000u), T_SH_KYORON7, 20, 22, 0, "MM7 laughing crow", 8, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xB100u), T_SH_CANDLE7, 16, 32, 0, "MM7 candle", 0x7F, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xB200u), T_SH_BATTON7, 18, 18, 0, "MM7 bat", 2, 2, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xB300u), T_SH_COFFIN7, 22, 31, 0, "MM7 coffin", 0x7F, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xB400u), T_SH_ZOMBIE7, 22, 31, 0, "MM7 zombie", 4, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0xB500u), T_SH_PART7, 8, 8, 0, "MM7 zombie's parts", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0xB600u), T_SH_MOON7, 32, 32, 0, "MM7 moon", 0x7F, 0, 0, {0, 0, 0, 0}, 0, 0, -1, 0},
    {M7(0xB700u), T_SH_GIRIAMU7, 23, 40, 0, "MM7 were-knight", 2, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0xB800u), T_SH_RAGGER7, 20, 26, 0, "MM7 blade thrower", 4, 1, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xBA00u), T_SH_VAN7, 80, 64, 0, "MM7 pumpkin", 24, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xBB00u), T_SH_VANAT7, 10, 8, 0, "MM7 pumpkin's fire", 0x7F, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xBC00u), T_SH_LIFT7, 120, 32, 0, "MM7 bat lift", 0x7F, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xBD00u), T_SH_BOSS7, 24, 32, 0, "Shade Man", 28, 4, -15, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xBE00u), T_SH_NOTE7, 24, 16, 0, "MM7 Shade Man's noise", 0x7F, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0xBF00u), T_SH_BLUES7, 16, 24, 0, "MM7 Proto Man", 28, 4, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xC000u), T_SH_BSHOT7, 8, 8, 0, "MM7 Proto Man's shot", 0x7F, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xC100u), T_SH_FORTE7, 16, 32, 0, "MM7 Forte", 0x7F, 0, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0xC200u), T_SH_GOSPEL7, 48, 32, 0, "MM7 Gospel", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0xB900u), T_SH_PRESS7, 64, 23, 0, "MM7 bat press", 0x7F, 4, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
#endif
#ifdef E7_CASES
    case T_SH_KYORON7: return ai_sh_kyoron7;
    case T_SH_CANDLE7: return ai_sh_candle7;
    case T_SH_BATTON7: return ai_sh_batton7;
    case T_SH_COFFIN7: return ai_sh_coffin7;
    case T_SH_ZOMBIE7: return ai_sh_zombie7;
    case T_SH_PART7: return ai_sh_part7;
    case T_SH_MOON7: return ai_sh_moon7;
    case T_SH_GIRIAMU7: return ai_sh_giriamu7;
    case T_SH_RAGGER7: return ai_sh_ragger7;
    case T_SH_PRESS7: return ai_sh_press7;
    case T_SH_VAN7: return ai_sh_van7;
    case T_SH_VANAT7: return ai_sh_vanat7;
    case T_SH_LIFT7: return ai_sh_lift7;
    case T_SH_BOSS7: return ai_sh_boss7;
    case T_SH_NOTE7: return ai_sh_note7;
    case T_SH_BLUES7: return ai_sh_blues7;
    case T_SH_BSHOT7: return ai_sh_bshot7;
    case T_SH_FORTE7: return ai_sh_forte7;
    case T_SH_GOSPEL7: return ai_sh_gospel7;
#endif
#ifdef E7_PICS
    {T_SH_KYORON7, "kyoron", 32, 32, 0, 18, 16, 21, 1, 12}, {T_SH_KYORON7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_SH_CANDLE7, "candle", 16, 32, 0, 5, 8, 16, 0, 12},
    {T_SH_BATTON7, "batton", 32, 32, 0, 5, 16, 17, 0, 10},
    {T_SH_COFFIN7, "zombie", 48, 48, 0, 5, 24, 29, 1, 12}, {T_SH_COFFIN7, "zombie", 48, 48, 6, 6, 24, 29, 1, 12},
    /* the zombie: behind something, 12, 16, 24 and 32 lines of it; in the air and landing; walking and sinking, each picture with its head and its hand, without
     * the head, without the hand, without both */
    {T_SH_ZOMBIE7, "zombie", 48, 16, 37, 1, 24, 29, 1, 6}, {T_SH_ZOMBIE7, "zombie", 48, 24, 25, 1, 24, 29, 1, 6}, {T_SH_ZOMBIE7, "zombie", 48, 32, 19, 1, 24, 29, 1, 6},
    {T_SH_ZOMBIE7, "zombie", 48, 48, 14, 2, 24, 29, 1, 6},
    {T_SH_ZOMBIE7, "zombie", 48, 48, 18, 10, 24, 29, 1, 6}, {T_SH_ZOMBIE7, "zombie", 48, 48, 30, 10, 24, 29, 1, 1}, {T_SH_ZOMBIE7, "zombie", 48, 48, 42, 10, 24, 29, 1, 1},
    {T_SH_ZOMBIE7, "zombie", 48, 48, 18, 10, 24, 29, 1, 6}, {T_SH_ZOMBIE7, "zombie", 48, 48, 42, 10, 24, 29, 1, 1},
    {T_SH_ZOMBIE7, "zombie", 48, 48, 18, 10, 24, 29, 1, 6}, {T_SH_ZOMBIE7, "zombie", 48, 48, 30, 10, 24, 29, 1, 1},
    {T_SH_ZOMBIE7, "zombie", 48, 48, 18, 10, 24, 29, 1, 6},
    {T_SH_PART7, "zombie_head", 48, 48, 0, 2, 24, 29, 1, 6}, {T_SH_PART7, "zombie_hand", 48, 48, 0, 1, 24, 29, 1, 6}, {T_SH_PART7, "zombie_kemuri", 16, 16, 0, 4, 8, 8, 0, 2},
    {T_SH_MOON7, "moon", 32, 32, 0, 10, 16, 16, 0, 2},
    {T_SH_GIRIAMU7, "giriamu", 64, 48, 0, 12, 29, 28, 1, 4}, {T_SH_GIRIAMU7, "giriamu_notice", 16, 16, 0, 2, 8, 8, 1, 2},
    {T_SH_RAGGER7, "ragger", 48, 48, 0, 12, 24, 35, 1, 12}, {T_SH_RAGGER7, "ragger_at", 32, 32, 0, 4, 16, 16, 1, 4},
    {T_SH_PRESS7, "press", 64, 144, 0, 1, 32, 132, 0, 4},
    {T_SH_VAN7, "van", 128, 128, 0, 5, 64, 76, 1, 12}, {T_SH_VAN7, "van", 128, 128, 7, 9, 64, 76, 1, 12},
    {T_SH_VANAT7, "van", 128, 128, 17, 4, 64, 76, 1, 2}, {T_SH_VANAT7, "van_at", 16, 16, 0, 1, 8, 8, 0, 8},
    {T_SH_LIFT7, "ev_shade", 128, 32, 0, 3, 64, 16, 0, 10}, {T_SH_LIFT7, "ev_asiba", 64, 16, 0, 1, 32, 8, 0, 6},
    {T_SH_BOSS7, "shademan", 48, 48, 0, 20, 24, 32, 1, 12}, {T_SH_BOSS7, "shademan", 48, 48, 23, 5, 24, 32, 1, 12}, {T_SH_BOSS7, "shademan", 48, 48, 30, 2, 24, 32, 1, 12}, {T_SH_BOSS7, "damage", 32, 32, 0, 1, 16, 16, 0, 4},
    {T_SH_NOTE7, "shademan_beam", 32, 32, 0, 12, 16, 16, 0, 4}, {T_SH_NOTE7, "shademan_cn1", 32, 32, 0, 3, 16, 16, 1, 4}, {T_SH_NOTE7, "shademan_cn2", 32, 32, 0, 3, 16, 16, 1, 4},
    {T_SH_BLUES7, "blues", 32, 32, 0, 8, 16, 19, 1, 6}, {T_SH_BLUES7, "blues", 32, 32, 9, 8, 16, 19, 1, 6}, {T_SH_BLUES7, "blues", 32, 32, 18, 1, 16, 19, 1, 6}, {T_SH_BLUES7, "blues", 32, 32, 24, 1, 16, 19, 1, 6},
    {T_SH_BLUES7, "blues", 32, 32, 30, 5, 16, 19, 1, 6}, {T_SH_BLUES7, "damage", 32, 32, 0, 1, 16, 15, 0, 2}, {T_SH_BLUES7, "kemuri", 8, 8, 0, 3, 4, 4, 1, 2},
    {T_SH_BSHOT7, "blues_buster", 32, 32, 0, 6, 16, 16, 1, 8}, {T_SH_BSHOT7, "blues_buster", 32, 32, 10, 1, 16, 16, 0, 2},
    {T_SH_FORTE7, "shadeforte", 32, 32, 0, 4, 16, 16, 1, 12}, {T_SH_GOSPEL7, "gospel", 48, 32, 0, 5, 24, 16, 1, 4}, {T_SH_GOSPEL7, "gospel", 48, 32, 6, 1, 24, 16, 1, 4}, {T_SH_GOSPEL7, "gospel", 48, 32, 8, 4, 24, 16, 1, 4},
#endif
#ifdef E7_COLS
    {T_SH_KYORON7, {{0x0F, 0x30, 0x13}, {0x0F, 0x30, 0x27}}}, {T_SH_CANDLE7, {{0x0F, 0x22, 0x38}, {0x0F, 0x30, 0x16}}}, {T_SH_BATTON7, {{0}, {0x0F, 0x30, 0x16}}},
    {T_SH_COFFIN7, {{0x0F, 0x1A, 0x27}, {0x0F, 0x00, 0x30}}}, {T_SH_ZOMBIE7, {{0x0F, 0x1A, 0x27}, {0}}}, {T_SH_PART7, {{0x0F, 0x1A, 0x27}, {0}}},
    {T_SH_GIRIAMU7, {{0x0F, 0x30, 0x26}, {0}}}, {T_SH_RAGGER7, {{0x0F, 0x30, 0x2B}, {0x0F, 0x30, 0x27}}}, {T_SH_PRESS7, {{0x0F, 0x3D, 0x08}, {0}}},
    {T_SH_VAN7, {{0x05, 0x15, 0x27}, {0x1A, 0x2A, 0x30}}}, {T_SH_VANAT7, {{0x05, 0x15, 0x27}, {0x1A, 0x2A, 0x30}}}, {T_SH_LIFT7, {{0x0F, 0x23, 0x33}, {0x0F, 0x30, 0x00}}},
    {T_SH_BOSS7, {{0x0F, 0x30, 0x13}, {0x0F, 0x16, 0x37}}}, {T_SH_NOTE7, {{0x0F, 0x30, 0x13}, {0}}},
    {T_SH_BLUES7, {{0x0F, 0x05, 0x10}, {0x0B, 0x19, 0x2B}}}, {T_SH_BSHOT7, {{0x0F, 0x05, 0x10}, {0x0B, 0x19, 0x2B}}}, {T_SH_FORTE7, {{0x0F, 0x30, 0x13}, {0x0F, 0x27, 0x37}}}, {T_SH_GOSPEL7, {{0x0F, 0x30, 0x13}, {0}}},
#endif
#ifdef E7_HOW
    {T_SH_ZOMBIE7, BIG7}, {T_SH_COFFIN7, BIG7}, {T_SH_PRESS7, TWICE7 | KEEP7(72)}, {T_SH_MOON7, HERE7}, {T_SH_GIRIAMU7, BIG7},
    {T_SH_VAN7, BIG7 | TWICE7 | HERE7}, {T_SH_VANAT7, BIG7}, {T_SH_LIFT7, TWICE7 | HERE7},
    {T_SH_BOSS7, BIG7 | LATE7}, {T_SH_NOTE7, BIG7 | LATE7}, {T_SH_BLUES7, BIG7}, {T_SH_BSHOT7, BIG7}, {T_SH_GOSPEL7, BIG7},
#endif
#ifdef E7_AS
    {T_SH_COFFIN7, 0x37, 0x30}, {T_SH_ZOMBIE7, 0x10, 0x30},     /* (his teeth in the coffin; one dot) */
    {T_SH_RAGGER7, 0x00, 0x30}, {T_SH_RAGGER7, 0x07, 0x27}, {T_SH_RAGGER7, 0x09, 0x2B},   /* (asleep in the dark: ai_sh_ragger7 gives those colours) */
    {T_SH_PRESS7, 0x3D, 0x3D},
    {T_SH_VAN7, 0x0F, 0x05}, {T_SH_VANAT7, 0x36, 0x37}, {T_SH_VANAT7, 0x0A, 0x1A},
#endif
#ifdef E7_PARS
static int par_sh_normal7(const char *a, int room) { (void)room; return strstr(a, "normal") ? 0 : -1; }   /* (the others are the zombies' setter's, or the lift's) */
static int par_sh_giri7(const char *a, int room) { return par_left7(a, room) | (strstr(a, "moon") ? 4 : 0); }
#endif
#ifdef E7_SPAWN
    {"kyoron", M7(0xB000u), 0, 16, 21, NULL, 8}, {"candle", M7(0xB100u), 0, 8, 16, NULL, 8}, {"batton", M7(0xB200u), 0, 16, 17, NULL, 8},
    {"zombie", M7(0xB300u), 0, 24, 29, par_sh_normal7, 8}, {"giriamu", M7(0xB700u), 0, 32, 28, par_sh_giri7, 8},
    {"ragger", M7(0xB800u), 0, 24, 35, NULL, 8}, {"press", M7(0xB900u), 0, 32, 11, NULL, 8},
    {"blues", M7(0xBF00u), 0, 16, 19, NULL, 8}, {"shadeforte", M7(0xC100u), 0, 16, 16, NULL, 8},
#endif
#ifdef E7_MORE
    {7, 14, M7(0xBA00u), 192, 100},                       /* the pumpkin: in the hall (its own list has it under the middle, ai_sh_van7) */
#endif
#ifdef E7_CYCLES
    {7, "shade_armor"},
#endif
/* What Proto Man (page 17) and Forte (page 43) say, two lines of at most 24 letters. The demake's: "You finally came this far, Rockman! Show me your power!!", then
 * "Rockman, you were stronger than I imagined. / This will help you in the battles ahead. Take it... / And... beware of him..."; Forte: "Tch! I let my guard down before small fry
 * and got hurt in a place like this... / With this arm I am out of action too... I leave it to you to beat Wily! / ...What? Dr. Right repairs me and we fight together? / Sorry
 * about that. But may that kindness of yours not cost you your life." */
#define SH_TALK7 {{{"YOU CAME THIS FAR.", "SHOW ME YOUR POWER!"}, {"YOU ARE STRONGER", "THAN I THOUGHT."}, {"TAKE THIS. IT WILL HELP", "IN THE BATTLES TO COME."}, {"AND...", "BEWARE OF HIM..."}}, \
    {{"TCH! SOME SMALL FRY GOT", "ME WHILE I WAS CARELESS."}, {"WITH THIS ARM I AM OUT.", "YOU MUST BEAT WILY!"}, {"...DR. LIGHT REPAIRS ME", "AND WE FIGHT TOGETHER?"}, {"SORRY. MAY YOUR KINDNESS", "NOT COST YOU YOUR LIFE."}}}
#if defined E7_TERRAIN || defined E7_CODE_OWN
enum { SH_TALKW7 = 14, SH_TALKN7 = 2 * 14 };              /* the words' cells: columns 2-15 of the rows 1 and 2, on the ceiling (Tile7.who: 1 those without letters, 2 + the cell, page 43's after page 17's) */
#endif
#ifdef E7_TERRAIN
/* The pumpkin's hall (page 14): its shutter ($4D6B79's kind), the cracked floor of its left half and its right wall, one of which breaks with the pumpkin
 * (4732E4, 4731F8); the shutter of Proto Man's room; the lift's shaft: the ends of the floor that fall (475680), the window a zombie breaks (46EE3B). */
static int sh_change7(int p, int x, int y, int *chip, uint16_t *attr)
{
    static const uint8_t win[4][2] = {{26, 27}, {95, 111}, {95, 111}, {109, 110}};
    *attr = M9_AIR;
    if (y >= 9 && y < 13 && ((p == 13 && x == 15) || (p == 14 && x == 0) || (p == 16 && x == 15) || (p == 17 && x == 0))) { *chip = RM7_BACK; return M9_SW_SHUT; }
    if (x >= 2 && x < 6 && ((p == 14 && y >= 13) || (p == 15 && !y))) { *chip = 255; return M10_SW_EXIT; }
    if (p == 14 && x == 15 && y >= 9 && y < 13) { *chip = 255; return M10_SW_GOAL; }
    if (p == 24 && y == 13 && (x < 4 || x >= 12)) { *chip = 255; return M10_SW_LIFTFLOOR; }
    if (p == 26 && (x == 7 || x == 8) && y >= 6 && y < 10) { *chip = win[y - 6][x - 7]; return M10_SW_ARCHIVE; }   /* (not M10_SW_BRIDGE: its cells are solid when switched, mm6x9_alt) */
    return 0;
}
static int sh_letter7(char c)                             /* its place in text.bmp */
{
    return c >= 'A' && c <= 'O' ? 65 + c - 'A' : c >= 'P' && c <= 'Z' ? 80 + c - 'P' : c == '.' ? 91 : c == '!' ? 196 : c == '?' ? 197 : -1;
}
/* a cell of the words: the ceiling, black, then for each of the room's four texts the first of its two letters, both; in the ceiling's lightest colour */
static int sh_cell7(int x, int y, int chip, int f, uint8_t px[16][16], uint8_t *who)
{
    static const char *const talk[2][4][2] = SH_TALK7;
    const int c = (x & 15) - 2, r = x >> 4 == 18, l = y - 4 * 14, at = c * 2 - 2;
    if (chip != RM7_BOTH || (x >> 4 != 13 && !r) || l < 0 || l > 1 || c < 0) return 0;
    int w = 0, h = 0, any = 0;
    uint8_t ink = 0x0F;
    const uint8_t *t = mm6_rm7_sheet("text", &w, &h);
    if (f) for (int i = 0; i < 256; ++i) {
        const uint8_t v = px[i >> 4][i & 15];
        if ((v & 15) < 13 && (ink == 0x0F || v >> 4 > ink >> 4)) ink = v;
        px[i >> 4][i & 15] = 0x0F;
    }
    for (int k = 0; k < 8 && at >= 0 && t && w == 128; ++k) {
        const char *s = talk[r][k >> 1][l];
        const int i = at + (k & 1), g = i < (int)strlen(s) ? sh_letter7(s[i]) : -1;
        if (g < 0 || s_top7) continue;
        any = 1;
        if (f < 2 || (f - 2) >> 1 != k >> 1 || (k & 1) > ((f - 2) & 1)) continue;
        for (int j = 0; j < 64; ++j) if (t[(g / 16 * 8 + (j >> 3)) * w + g % 16 * 8 + (j & 7)] == 0x30) px[8 + (j >> 3)][(k & 1) * 8 + (j & 7)] = ink;
    }
    *who = (uint8_t)(any ? 2 + r * SH_TALKN7 + l * SH_TALKW7 + c : 1);
    return any ? 10 : 2;
}
#endif
#ifdef E7_CELLS
    [7] = sh_cell7,
#endif
#ifdef E7_CHANGES
    [7] = sh_change7,
#endif
#ifdef E7_CODE_OWN
#include "mm6_b7_shade.h"
#endif
#ifdef E7_STAGES
    [7] = {sh_tick7, sh_each7, .up = sh_up7, .glow = sh_glow7, .step = sh_step7, .dark = sh_dark7, .intro = sh_intro7, .duel = sh_duel7, .duel1 = sh_duel1_7},
#endif
