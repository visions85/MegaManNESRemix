/* [MM7] Wily's castle (Wily 1-4), from Rockman 7 FC: the other stages' enemies there, in the castle's colours. What only one of its stages has is in
 * mm6_e7_wily1.h to mm6_e7_wily4.h. Sections as mm6_e7.h's. Which picture where: the classes' constructors (tools/crossover/mm7/STAGE_wily1.md ..). */
#ifdef E7_ENUM
       T_CS_CANONE7, T_CS_JOEA7, T_CS_STACKB7, T_CS_GABYF7, T_CS_PROPC7, T_CS_KERONA7, T_CS_COILNA7,
#endif
#ifdef E7_MATES                                          /* (what those that come from elsewhere throw or leave) */
    {MM6X_X9_MM7 + 8, T_JK_ROACH7}, {MM6X_X9_MM7 + 9, T_FZFX7}, {MM6X_X9_MM7 + 10, T_SL_STEGA7}, {MM6X_X9_MM7 + 10, T_JK_METH7}, {MM6X_X9_MM7 + 10, T_CSHOT7}, {MM6X_X9_MM7 + 10, T_FX7},
#endif
#ifdef E7_ROWS
    {M7(0x20000u), T_CS_CANONE7, 18, 17, 0, "MM7 ceiling cannon (dark blue)", 2, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x20100u), T_CS_JOEA7, 20, 26, 0, "MM7 Sniper Joe (Wily 2)", 4, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x20200u), T_CS_STACKB7, 24, 54, 0, "MM7 tyre stack (green)", 8, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x20300u), T_CS_GABYF7, 16, 12, 0, "MM7 spinning spike (Wily 2)", 1, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x20500u), T_CS_PROPC7, 20, 24, 0, "MM7 propeller bomber (Wily 2)", 2, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x20600u), T_CS_KERONA7, 22, 26, 0, "MM7 frog (Wily 2)", 3, 1, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x20700u), T_CS_COILNA7, 14, 40, 0, "MM7 hopping coil (Wily 3)", 3, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
#endif
#ifdef E7_CASES
    case T_CS_CANONE7: return ai_dcanon7;
    case T_CS_JOEA7: return ai_cm_joe7;
    case T_CS_STACKB7: return ai_tb_stack7;
    case T_CS_GABYF7: return ai_gaby7;
    case T_CS_PROPC7: return ai_prop7;
    case T_CS_KERONA7: return ai_keron7;
    case T_CS_COILNA7: return sp_ai_coiln7;
#endif
#ifdef E7_PICS
    {T_CS_CANONE7, "dcanon_e", 32, 32, 0, 4, 16, 9, 0, 12}, {T_CS_CANONE7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_CS_JOEA7, "joe_a", 32, 48, 0, 6, 16, 34, 1, 12}, {T_CS_JOEA7, "joe_at_a", 16, 16, 0, 2, 8, 8, 1, 8},
    {T_CS_STACKB7, "twheel_b_3", 32, 80, 0, 3, 16, 41, 1, 12}, {T_CS_STACKB7, "twheel_b_3", 32, 80, 3, 3, 16, 34, 1, 12}, {T_CS_STACKB7, "twheel_b_3", 32, 80, 6, 3, 16, 27, 1, 12},
    {T_CS_STACKB7, "twheel_b", 32, 32, 0, 6, 16, 23, 1, 8}, {T_CS_STACKB7, "twheel_part", 32, 16, 0, 3, 16, 8, 1, 4},
    {T_CS_GABYF7, "sgabyoru_f", 32, 16, 0, 4, 16, 10, 1, 12}, {T_CS_GABYF7, "kemuri", 8, 8, 0, 3, 4, 4, 1, 2},
    {T_CS_PROPC7, "tpropellern_c", 32, 32, 0, 8, 16, 17, 1, 12}, {T_CS_PROPC7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_CS_KERONA7, "keron_a", 32, 32, 0, 2, 16, 24, 1, 4}, {T_CS_KERONA7, "keron_a", 32, 32, 2, 1, 16, 18, 1, 4},
    {T_CS_COILNA7, "coiln_a", 32, 48, 0, 10, 16, 28, 1, 12},
#endif
#ifdef E7_COLS
    {T_CS_CANONE7, {{0x0F, 0x30, 0x1C}, {0x0F, 0x30, 0x27}}}, {T_CS_JOEA7, {{0x0F, 0x1A, 0x38}, {0x0F, 0x30, 0x26}}},
    {T_CS_STACKB7, {{0x0F, 0x30, 0x00}, {0x0F, 0x30, 0x2B}}}, {T_CS_GABYF7, {{0x0F, 0x30, 0x27}, {0x0F, 0x30, 0x16}}},
    {T_CS_PROPC7, {{0x0F, 0x30, 0x16}, {0x0F, 0x30, 0x21}}}, {T_CS_KERONA7, {{0x0F, 0x30, 0x2B}, {0}}},
    {T_CS_COILNA7, {{0x0F, 0x30, 0x26}, {0x0F, 0x30, 0x2C}}},
#endif
#ifdef E7_HOW
    {T_CS_STACKB7, BIG7},
#endif
#ifdef E7_AS
    {T_CS_PROPC7, 0x28, 0x30},                           /* (its lamp: a few dots) */
#endif
#ifdef E7_SPAWN                                          /* (the last field: 9 Wily 1 .. 12 Wily 4) */
    {"twheel", M7(0xA600u), 0, 16, 41, NULL, 9}, {"kogorou", M7(0x8000u), 0, 16, -8, par_num7, 9}, {"derapipi", M7(0x8300u), 0, 16, 23, NULL, 9}, {"bohuu", M7(0x8400u), 0, 24, 26, NULL, 9},
    {"gobottu", M7(0x4600u), 5, 16, 12, par_face7, 9}, {"gokisu", M7(0x9400u), 0, 16, 18, NULL, 9},
    {"twheel", M7(0x20200u), 0, 16, 41, NULL, 10}, {"dcanon", M7(0x20000u), 0, 16, 9, NULL, 10}, {"joe", M7(0x20100u), 0, 16, 34, NULL, 10}, {"sgabyoru", M7(0x20300u), 0, 16, 10, par_face7, 10},
    {"tpropellern", M7(0x20500u), 0, 16, 17, NULL, 10}, {"keron", M7(0x20600u), 0, 16, 24, par_face7, 10}, {"bombsleigh", M7(0x6600u), 0, 38, 20, NULL, 10}, {"batton", M7(0xB200u), 0, 16, 17, NULL, 10},
    {"coiln", M7(0x20700u), 0, 16, 28, NULL, 11}, {"mettoru_run", M7(0x9000u), 0, 16, 23, par_left7, 11}, {"sutegorasu", M7(0x7100u), 0, 61, 25, NULL, 11},
#endif
#ifdef E7_TERRAIN
/* Wily 4: the eight capsules of page 3, closed (chips $18 $19 / $28 $29 instead of $1A $1B / $2A $2B in the front map: TCapsule $4BD1FC); the floor of Freeze Man's room,
 * which he freezes as at home (page 4; $4D1C1A: the ice's chips there are 6 less) */
enum { W4_CAPS7 = 0x70, W4_FLOOR7 = 7, W4_ICE7 = 4 };    /* (mm6_wily7.h: W4_SW_CAPS7; mm6_e7_freeze.h: FZ7_FLOOR) */
static int w4_change7(int p, int x, int y, int *chip, uint16_t *attr)
{
    static const uint8_t at[8][2] = {{13, 10}, {6, 10}, {1, 2}, {13, 2}, {13, 6}, {1, 6}, {1, 10}, {8, 10}};   /* (by stage: Burst, Spring, Freeze, Slash, Cloud, Junk, Turbo, Shade) */
    if (p == W4_ICE7 && y == 13 && x > 0 && x < 15) { *chip = x & 1 ? 2 : 3; *attr = M9_ICE; return W4_FLOOR7; }
    for (int i = 0; p == 3 && i < 8; ++i)
        if ((unsigned)(x - at[i][0]) < 2 && (unsigned)(y - 1 - at[i][1]) < 2) { *chip = OWN7C; *attr = M9_AIR; return W4_CAPS7 + i; }
    return 0;
}
static int w4_cell7(int x, int y, int chip, int f, uint8_t px[16][16], uint8_t *who)
{
    const Rm7Map *m = mm6_rm7_map(11);
    const int at = m ? y * m->w + x : 0, c = m && m->chip[1][at] != RM7_NONE ? m->chip[1][at] - 2 : 0;
    (void)f; (void)who;
    if (!m || chip != OWN7C || c < 0x18 || c > 0x29) return 0;
    mm6_rm7_cell(m, x, y, 0, m->chip[0][at] == RM7_NONE ? RM7_BACK : m->chip[0][at], px);
    for (int i = 0; i < 256; ++i) { const uint8_t v = m->pic[((c >> 4) * 16 + (i >> 4)) * 256 + (c & 15) * 16 + (i & 15)]; if (v != 255) px[i >> 4][i & 15] = v; }
    return 1;
}
#endif
#ifdef E7_CHANGES
    [11] = w4_change7,
#endif
#ifdef E7_CELLS
    [11] = w4_cell7,
#endif
#ifdef E7_CODE_OWN
/* ---- what the castle's bosses share: energy, hits, end ---------------------------- */
/* The boss runs in slot 8, where MM6 reads the bar: o->slot = b4w_to_slot8(o->slot) at its start, then "if (b4w_moved_now(o)) return;" first of all.
 * hp: 27 = 28 bars, -1 = none. The songs start by themselves with SOUND(0x0C) (mm6_music.c); the stage's song again: W(0xDC, 0x01), as in
 * mm6_e7_cloud.h. */
static inline int cs_fill7(Obj *o)                              /* once a frame from its start on (o->timer counts): 1 when the bar is full. He cannot move meanwhile */
{
    if (o->hp > 0x7F) o->hp -= 0x100;
    if (o->hp >= 0x1B) { b2w_lock_input(0); return 1; }
    b2w_lock_input(1);
    if (!R(0x0642)) { b4w_start_bar(o); o->timer = 0; }
    if (!(++o->timer & 3)) { ++o->hp; SFX7(gage, 0x31); }   /* (hp += 10 of 280 each 4th frame) */
    return 0;
}
/* the hit in O_INBOX on castle boss `boss` (C7_*, mm6_weak.h): 0 none, 1 hurt, 2 it was the last one, 3 it bounced off. safe: frames without hits after one
 * (they count here: call it once a frame while it can be hit, or W(O_INBOX + o->slot, 0)) */
static inline int cs_hits7(Obj *o, int boss, int safe)
{
    const uint8_t v = R(O_INBOX + o->slot), t = R(0x0640);
    static int cap = -1;                                  /* QA: MM6_BOSS_HP=n caps its energy at the first hit (as en_boss_hits) */
    W(O_INBOX + o->slot, 0);
    if (o->hp > 0x7F) o->hp -= 0x100;
    if (t) { W(0x0640, t - 1); o->flash = (t & 2) != 0; return 0; }
    const int dmg = mm6_weak_castle7_dmg(boss, v);
    if (dmg < 0) return 0;
    if (!dmg) { SFX7(atreflect, 0x27); return 3; }
    if (cap < 0) cap = getenv("MM6_BOSS_HP") ? atoi(getenv("MM6_BOSS_HP")) : 0;
    if (cap > 0 && o->hp > cap) o->hp = cap;
    SFX7(athit, 0x35); W(0x0640, safe); W(0x063F, 2); o->flash = 1;
    o->hp -= mm6_cheats_dmg(dmg);
    if (getenv("MM6_E7_TRACE")) fprintf(stderr, "[castle7] boss %d hit $%02X by weapon %d: %d bars\n", boss, v, mm6_weapons_selected(), o->hp + 1);
    if (o->hp >= 0) return 1;
    o->hp = -1;
    return 2;
}
/* [RIVAL] Who plays Bass meets Mega Man where Bass fights the others: in Wily 1, and in Wily 2, where he puts on the Super Adapter with Rush (F9 report 083224, user 2027-01-02). The
 * pictures only: the objects, their moves, boxes and damage are the same, and the object is still Bass's. With two players nobody is Bass. hold: picture n of Bass's, or Mega Man's,
 * which lie in the same order from `first` on */
static inline int rival7(void) { return mm6_bass_selected(); }
static inline void rival_hold7(Obj *o, int n, int first) { en_hold(o, rival7() ? first + n : n); }
/* the end of a stage's last boss, once: its own explosions are the caller's. The fanfare after `hold` frames, then he beams away (mm6_wily7.c) */
static inline void cs_beaten7(Obj *o, int hold) { W(0x0642, 0); mm6_wily7_boss_down(o->stage, hold); }
#endif
