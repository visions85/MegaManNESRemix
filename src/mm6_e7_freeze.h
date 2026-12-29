/* [MM7] Freeze Man's stage (freeze), from Rockman 7 FC: its enemies, its rooms' machinery and Freeze Man. Sections as mm6_e7.h's, read with them
 * (mm6_e7_all.h). What the demake's program does and where: tools/crossover/mm7/STAGE_freeze.md. */
#ifdef E7_ENUM
       T_FZFORCE7, T_FZGABY7, T_FZBEAR7, T_FZBICE7, T_FZTEKU7, T_FZTEAT7, T_FZSLED7, T_FZASIBA7, T_FZFX7, T_FREEZE7, T_FZSHOT7,
#endif
#ifdef E7_MASTERS                                        /* (he stands there from the start: fz_intro7) */
    {MM6X_X9_MM7 + 2, T_FREEZE7, 72, 15, {0}, {0}, {0}, {0}, {0}, 0, 2, {{10, 1}, {10, 12}}},
#endif
#ifdef E7_MATES
    {MM6X_X9_MM7 + 2, T_FZBICE7}, {MM6X_X9_MM7 + 2, T_FZTEAT7}, {MM6X_X9_MM7 + 2, T_FZFX7}, {MM6X_X9_MM7 + 2, T_FZSHOT7},
#endif
#ifdef E7_ROWS
    {M7(0x6000u), T_FZFORCE7, 44, 28, 0, "MM7 somersaulter (red)", 4, 2, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x6100u), T_FZGABY7, 16, 12, 0, "MM7 spinning spike (dark green)", 1, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x6200u), T_FZBEAR7, 54, 40, 0, "MM7 polar bear", 32, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x6300u), T_FZBICE7, 16, 16, 0, "MM7 polar bear's ice", 1, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x6400u), T_FZTEKU7, 16, 40, 0, "MM7 icicle walker", 2, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x6500u), T_FZTEAT7, 14, 16, 0, "MM7 icicle", 2, 3, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x6600u), T_FZSLED7, 44, 22, 0, "MM7 bomb sled", 3, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x6800u), T_FZASIBA7, 32, 16, 0, "MM7 ice foothold", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x6900u), T_FZFX7, 8, 8, 0, "MM7 ice pieces and bursts", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x6A00u), T_FREEZE7, 20, 28, 0, "Freeze Man", 28, 4, -15, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x6B00u), T_FZSHOT7, 16, 16, 0, "Freeze Man's ice", 28, 1, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
#endif
#ifdef E7_CASES
    case T_FZFORCE7: return ai_force7;
    case T_FZGABY7: return ai_gaby7;
    case T_FZBEAR7: return ai_fzbear7;
    case T_FZBICE7: return ai_fzbice7;
    case T_FZTEKU7: return ai_fzteku7;
    case T_FZTEAT7: return ai_fzteat7;
    case T_FZSLED7: return ai_fzsled7;
    case T_FZASIBA7: return ai_fzasiba7;
    case T_FZFX7: return ai_fzfx7;
    case T_FREEZE7: return ai_freeze7;
    case T_FZSHOT7: return ai_fzshot7;
#endif
#ifdef E7_PICS
    {T_FZFORCE7, "pforce_b", 48, 48, 0, 5, 24, 33, 1, 8},
    {T_FZGABY7, "sgabyoru_b", 32, 16, 0, 4, 16, 10, 1, 12}, {T_FZGABY7, "kemuri", 8, 8, 0, 3, 4, 4, 1, 2},
    {T_FZBEAR7, "sirokuma", 64, 48, 0, 9, 32, 28, 1, 14},
    {T_FZBICE7, "sirokuma_at", 16, 16, 0, 3, 8, 8, 1, 4}, {T_FZBICE7, "sirokuma_at", 16, 16, 4, 3, 8, 8, 1, 4}, {T_FZBICE7, "sirokuma_at", 16, 32, 3, 1, 8, 11, 1, 4},
    {T_FZTEKU7, "turarateku", 48, 48, 0, 15, 24, 20, 1, 12}, {T_FZTEKU7, "turarateku", 48, 48, 0, 15, 24, 12, 1, 12},   /* (with its icicle, and without: its place is its box's middle) */
    {T_FZTEAT7, "turaraattack", 16, 16, 0, 3, 8, 8, 1, 4},
    {T_FZSLED7, "bombsleigh", 64, 32, 0, 12, 38, 20, 1, 14},
    {T_FZSLED7, "bombsleigh_at", 16, 16, 0, 8, 8, 8, 1, 8}, {T_FZSLED7, "bombsleigh_bomb", 32, 32, 0, 5, 16, 16, 1, 8},
    {T_FZASIBA7, "iceasiba", 64, 16, 0, 4, 16, 8, 0, 4},
    {T_FZFX7, "kumo", 16, 16, 5, 1, 8, 8, 0, 4}, {T_FZFX7, "iceasiba", 16, 16, 16, 4, 8, 8, 0, 4}, {T_FZFX7, "thiun", 32, 32, 0, 3, 16, 16, 0, 2}, {T_FZFX7, "bomb", 64, 64, 0, 16, 32, 32, 0, 2},
    {T_FREEZE7, "freezeman", 48, 48, 0, 31, 20, 32, 1, 12}, {T_FREEZE7, "damage", 32, 32, 0, 1, 16, 16, 0, 8},
    {T_FZSHOT7, "freezeman_wp1", 16, 16, 0, 12, 8, 8, 1, 4}, {T_FZSHOT7, "freezeman_wp2", 16, 32, 0, 3, 8, 9, 1, 4}, {T_FZSHOT7, "freezeman_wp3", 16, 16, 0, 2, 8, 8, 1, 4},
    {T_FZSHOT7, "rockman_ice", 32, 32, 0, 2, 16, 19, 1, 4}, {T_FZSHOT7, "footice", 32, 16, 0, 1, 16, 3, 1, 4},
#endif
#ifdef E7_COLS
    {T_FZFORCE7, {{0}, {0x0F, 0x30, 0x26}}}, {T_FZGABY7, {{0x0F, 0x1A, 0x39}, {0x0F, 0x30, 0x26}}},
    {T_FZBEAR7, {{0x0F, 0x30, 0x21}, {0x0F, 0x30, 0x26}}}, {T_FZBICE7, {{0x0F, 0x30, 0x21}, {0}}},
    {T_FZTEKU7, {{0x0F, 0x30, 0x21}, {0x0F, 0x30, 0x26}}}, {T_FZTEAT7, {{0x0F, 0x30, 0x21}, {0}}},
    {T_FZSLED7, {{0x0F, 0x30, 0x1C}, {0x0F, 0x30, 0x27}}},
    {T_FZASIBA7, {{0x0F, 0x30, 0x21}, {0}}}, {T_FZFX7, {{0x0F, 0x30, 0x21}, {0}}},
    {T_FREEZE7, {{0x0F, 0x30, 0x21}, {0x0F, 0x30, 0x26}}}, {T_FZSHOT7, {{0x0F, 0x30, 0x21}, {0}}},
#endif
#ifdef E7_HOW
    {T_FZBEAR7, BIG7 | TWICE7}, {T_FREEZE7, BIG7 | LATE7}, {T_FZSHOT7, BIG7 | LATE7},
#endif
#ifdef E7_AS
#endif
#ifdef E7_PARS
static int par_fzbear7(const char *a, int room) { (void)room; return strstr(a, "true") != NULL; }   /* ($4A213C: it calls the icicles too) */
#endif
#ifdef E7_SPAWN                                          /* (left out: hplate, a Rush plate; exit, the Exit unit; csf2, a camera's limit; joe and sattacker: mm6_e7_shared.h) */
    {"pforce", M7(0x6000u), 0, 24, 33, par_left7, 3}, {"sgabyoru", M7(0x6100u), 0, 16, 10, par_left7, 3},
    {"sirokuma", M7(0x6200u), 0, 32, 29, par_fzbear7, 3}, {"turarateku", M7(0x6400u), 0, 24, 20, NULL, 3},
    {"bombsleigh", M7(0x6600u), 0, 38, 20, NULL, 3}, {"iceasiba", M7(0x6800u), 0, 16, 8, NULL, 3},
#endif
#ifdef E7_MORE
#endif
#ifdef E7_CYCLES
#endif
#ifdef E7_TERRAIN
/* The ice that fire melts (chips 2 and 3 on top of the snow: 8 more and it is ground, $4A302C) and Freeze Man's floor (6 less and it is ice, $4A65BC) */
enum { FZ7_MELT = 6, FZ7_FLOOR = 7, FZ7_GROUND = 4 };    /* (4: mm6x9_alt's word for a cell that becomes solid ground) */
static int fz_change7(int p, int x, int y, int *chip, uint16_t *attr)
{
    const Rm7Map *m = mm6_rm7_map(2);
    const Route *r = &k_route[MM7 + 2];
    const int cx = r->at[p].x * 16 + x, cy = r->at[p].y * ROOM_ROWS + y - 1;
    if (!m || y < 1 || y > ROOM_ROWS || cx >= m->w || cy >= m->h) return 0;
    const int c = m->chip[0][cy * m->w + cx];
    if (p == r->pages - 1) {
        if (y != 12 || x < 1 || x > 14 || (c != 8 && c != 9)) return 0;
        *chip = c - 6; *attr = M9_ICE;
        return FZ7_FLOOR;
    }
    if (hit7(m, cx, cy) != RM7_ICE || (c != 2 && c != 3)) return 0;
    *chip = c + 8; *attr = FZ7_GROUND;
    return FZ7_MELT;
}
#endif
#ifdef E7_CHANGES
    [2] = fz_change7,
#endif
#ifdef E7_CODE_OWN
enum { FZ7 = MM6X_X9_MM7 + 2 };
enum { FZ7_MELT = 6, FZ7_FLOOR = 7 };                    /* mm6_stage7.h's (fz_change7) */
enum { FZ7_SHAKE, FZ7_SHOTS, FZ7_FIRED, FZ7_IN, FZ7_INH, FZ7_DOWN };   /* ram7(): the quake's frames; which of his shots were out; one is new; Freeze Man's entrance */
/* ---- small things ---- */
static int fz_alive7(void) { return R(O_TYPE) && !(R(O_HP) & 0x80); }   /* (pl_alive says no at energy 0, his last bit) */
enum { FX7_PIECE = 0x90, FX7_CHIP, FX7_THIUN, FX7_BOOM };
static int fz_free7(void) { int n = 0; for (int s = 9; s <= LAST_SLOT; ++s) n += !R(O_TYPE + s); return n; }
static int fz_fx7(const Obj *o, int x, int y, int phase) { return child_as(o, T_FZFX7, px(o->x) + x, px(o->y) + y, 0, phase); }
/* TKumoIce ($48C860): five pieces of ice fly up; three where the slots are short. as: whose picture, T_FZFX7's or Freeze Man's */
static void fz_pieces7(const Obj *o, int as, int x, int y, int phase)
{
    const int step = fz_free7() > 7 ? 1 : 2;
    for (int i = 0; i < 5 && fz_free7() > 2; i += step) {
        const int s = child_as(o, as, px(o->x) + x - 4 + 2 * i, px(o->y) + y - 8 + (rnd(o) + 5 * i) % 12, 0, phase);
        if (s >= 0) { en_set_speed(s, (i - 2) * 51, -(10 + (rnd(o) + 3 * i & 7)) * 64); W(O_AUX + s, i); }
    }
}
static void fz_piece7(Obj *o, int frame)                 /* (seen half of the time; aux bit 7: it has bounced) */
{
    harmless(o); o->right = 0; en_hold(o, frame); o->hidden = ++o->timer % 6 >= 3; if (o->timer >= 240) o->timer = 0;
    o->x += o->vx; o->y += o->vy; if (o->vy < 20 * 64) o->vy += 64;
    if (o->vy > 0 && !(o->aux & 0x80) && solid7(o, 0, 7)) { o->vy = -12 * 64; o->aux |= 0x80; }
    if (px(o->y) > 236) { o->fate = 2; o->hidden = 1; }
}
static void ai_fzfx7(Obj *o)
{
    switch (o->phase) {
    case FX7_PIECE: fz_piece7(o, 0); return;
    case FX7_CHIP: fz_piece7(o, 1 + (o->aux & 3)); return;
    case FX7_THIUN: harmless(o); o->right = 0; en_hold(o, 5 + o->timer / 4); if (++o->timer <= 12) return; break;
    case FX7_BOOM: harmless(o); o->right = 0; en_hold(o, 8 + o->timer); if (++o->timer <= 16) return; break;
    default: harmless(o);
    }
    o->fate = 2; o->hidden = 1;
}

/* The polar bear (TSirokuma $4A22F4): it stays and looks the way it was placed at. It roars and the room shakes (60 frames), then an
 * ice block (112), or, a bear with "true", by turns that and three icicles from the ceiling (100). aux: bit 0 "true", bit 1 the icicles are next */
enum { FB7_ROAR = 1, FB7_BLOCK, FB7_RAIN };
enum { BI7_GROW = 0x90, BI7_SLIDE, BI7_DUST, BI7_HANG };
static void bear_hold7(Obj *o, int f) { en_hold(o, f + 9 * (R(0xF3) & 1)); }   /* (TWICE7) */
static void ai_fzbear7(Obj *o)
{
    if (!o->phase) { const int i = placed(o); o->aux = i >= 0 ? param(o, i) & 1 : 0; o->phase = FB7_ROAR; o->timer = 0; en_face_player(o); }
    box(o, 1, 2, 54, 40);
    if (en_take_hits(o) == 2) { fz_fx7(o, -8, 4, FX7_BOOM); SFX7(d6s2, 0x27); return; }
    const int t = o->timer++;
    switch (o->phase) {
    case FB7_ROAR:
        bear_hold7(o, t < 20 ? 0 : t < 35 ? 1 : t < 50 ? 2 : 0);
        if (t == 20) { SFX7(sirokuma, 0x3C); ram7()[FZ7_SHAKE] = 35; }
        if (t < 60) return;
        o->phase = o->aux == 3 ? FB7_RAIN : FB7_BLOCK; o->timer = 0; if (o->aux & 1) o->aux ^= 2;
        break;
    case FB7_BLOCK:
        bear_hold7(o, t < 60 ? 4 + (t / 5 & 1) : t < 68 ? 6 : t < 76 ? 7 : t < 84 ? 8 : t < 92 ? 7 : 0);
        if (t == 1) { const int s = child_as(o, T_FZBICE7, px(o->x) + (o->right ? 30 : -32), px(o->y), o->right, BI7_GROW); if (s >= 0) W(O_AUX + s, o->slot); }
        if (t >= 112) { o->phase = FB7_ROAR; o->timer = 0; }
        break;
    default:
        bear_hold7(o, t < 15 ? 1 : t < 30 ? 2 : t < 60 ? 3 : 0);
        for (int i = -1; t == 30 && i < 2; ++i) child_as(o, T_FZBICE7, player_x() + 51 * i, 27, 0, BI7_HANG);
        if (t >= 100) { o->phase = FB7_ROAR; o->timer = 0; }
    }
}
/* Its ice (TSirokumaIce $4A2768): grows 20 frames, falls to the floor, goes off at 3 1/2 px a frame 78 frames after its start and breaks at a wall or with
 * the bear; shots bounce off. Its icicles (TSirokumaTurara $4A2A84): hang 30 frames, then fall through everything. aux: the bear's slot */
static void ai_fzbice7(Obj *o)
{
    const int up = o->aux, t = o->timer;
    switch (o->phase) {
    case BI7_GROW: case BI7_SLIDE: {
        const int slide = o->phase == BI7_SLIDE;
        box(o, 6, 2, 16, 16); W(O_INBOX + o->slot, 0);
        en_hold(o, slide || t >= 20 ? 2 : t / 10); if (t < 20) ++o->timer;
        if (t >= 20) {
            o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
            if (solid7(o, 0, 8)) { o->y = (((px(o->y) + 8) & ~15) - 8) * 256; o->vy = 0; }
        }
        const int gone = en_slot_kind(up) != T_FZBEAR7;
        if (!slide && !gone && R(O_PHASE + up) == FB7_BLOCK && R(O_TIMER + up) > 78) {
            const int s = child(o, px(o->x), px(o->y), o->right, BI7_DUST);
            if (s >= 0) W(O_AUX + s, o->slot);
            o->phase = BI7_SLIDE;
        }
        if (slide) o->x += o->right ? 0x380 : -0x380;
        if ((gone && !slide) || (slide && solid7(o, o->right ? 7 : -8, 0))) { SFX7(icebreak, 0x3B); fz_pieces7(o, T_FZFX7, 0, 0, FX7_PIECE); o->fate = 2; o->hidden = 1; }
        break;
    }
    case BI7_DUST:
        harmless(o);
        if (en_slot_kind(up) != T_FZBICE7 || R(O_PHASE + up) != BI7_SLIDE) { o->fate = 2; o->hidden = 1; return; }
        o->x = en_get_x(up) + (o->right ? -8 : 8) * 256; o->y = en_get_y(up);
        o->hidden = R(O_VY + up) != 0; en_hold(o, 3 + (o->timer = (o->timer + 1) % 12) / 4);
        break;
    default:
        o->right = 0; en_hold(o, 6); box(o, 1, 2, 16, 22);
        if (en_take_hits(o) == 2) { fz_fx7(o, 0, 5, FX7_THIUN); o->fate = 2; o->hidden = 1; return; }
        if (t < 30) { ++o->timer; return; }
        o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
        if (px(o->y) > 236) { o->fate = 2; o->hidden = 1; }
    }
}

/* The icicle walker under the ceiling (TTuraraTeku $4A37FC): rests 30 frames, walks 12 px in 88, and so on; within 56 px of him it lets its icicle fall,
 * waits 90 frames and has a new one after 60. The icicle can be shot off (2, the walker 2 as well). Its place is its box's middle: 8 px higher
 * without the icicle. aux bit 0: it has none; vx what the icicle can still take; vy the height, from its top, of the last shot near it. */
enum { TK7_REST = 1, TK7_WALK, TK7_DROP, TK7_BARE, TK7_GROW };
static void teku_show7(Obj *o, int f) { en_hold(o, f + (o->aux & 1 ? 15 : 0)); }
static void teku_bare7(Obj *o, int bare)
{
    if ((o->aux & 1) == bare) return;
    o->aux ^= 1; o->y += bare ? -8 * 256 : 8 * 256; o->vx = 2;
}
static void teku_turn7(Obj *o)                           /* $4A3A74: a wall ahead, or the ceiling ends */
{
    const int d = o->right ? 23 : -24, y = o->aux & 1 ? -12 : -20;
    if (solid7(o, d, y) || open7(o, d, y - 8)) o->right = !o->right;
}
static void ai_fzteku7(Obj *o)
{
    static const uint8_t walk[11] = {0, 1, 0, 2, 4, 5, 4, 6, 0, 1, 0}, step[11] = {0, 0, 0, 4, 2, 0, 0, 2, 4, 0, 0};
    if (!o->phase) { o->phase = TK7_REST; o->timer = 0; o->aux = 0; o->vx = 2; en_face_player(o); }
    const int low = !(o->aux & 1), top = px(o->y) - (low ? 20 : 12);
    for (int i = 1; low && i <= 7; ++i) if (R(O_TYPE + i) && R(O_CLASS + i) && abs(px(en_get_x(i)) - px(o->x)) < 28) o->vy = px(en_get_y(i)) - top;
    box(o, 1, 3, 16, low ? 40 : 24);
    if (low && o->vy >= 25) {
        o->hp += 64;                                     /* (the icicle takes it) */
        en_take_hits(o);
        const int lost = o->hp;
        o->hp = R(O_HP + o->slot); o->fate = 0; o->vx -= o->hp + 64 - lost;
        if (o->vx <= 0) {
            fz_fx7(o, 0, 12, FX7_THIUN); teku_bare7(o, 1);
            if (o->phase != TK7_WALK) { o->phase = TK7_BARE; o->timer = 0; }
        }
    } else if (en_take_hits(o) == 2) return;
    const int t = o->timer++, own = o->aux & 1 ? 8 : 0;
    switch (o->phase) {
    case TK7_REST:
        teku_show7(o, 0);
        if (t < 30) return;
        o->timer = 0;
        if (abs(player_x() - px(o->x)) <= 56 && fz_alive7()) { o->phase = TK7_DROP; return; }
        teku_turn7(o); o->phase = TK7_WALK;
        break;
    case TK7_WALK:
        teku_show7(o, walk[t / 8] + own);
        if (t % 8 == 0) o->x += step[t / 8] * (o->right ? 256 : -256);
        if (t >= 87) { o->phase = own ? TK7_BARE : TK7_REST; o->timer = 0; }
        break;
    case TK7_DROP:
        if (t < 50) { teku_show7(o, t < 20 && t / 5 & 1 ? 3 : 0); return; }
        SFX7(fall, 0x3B);
        child_as(o, T_FZTEAT7, px(o->x), top + 33, o->right, 0);
        teku_bare7(o, 1); teku_show7(o, 9); o->phase = TK7_BARE; o->timer = 0;
        break;
    case TK7_BARE: teku_show7(o, t < 10 ? 9 : 8); if (t >= 100) { o->phase = TK7_GROW; o->timer = 0; } break;
    default:
        teku_show7(o, t >= 50 ? 7 : t < 20 && t / 5 & 1 ? 11 : 8);
        if (t >= 60) { teku_bare7(o, 0); teku_show7(o, 0); o->phase = TK7_REST; o->timer = 20; }
    }
}
/* Its icicle (TTuraraAttack $4A3FE0): falls; on the floor it is a block to stand on for 160 frames, the last 30 flickering. In the air a shot or
 * Mega Man breaks it. phase 1: he touched it (his hurt comes with this frame's contact) */
enum { TA7_FALL, TA7_HIT, TA7_BLOCK };
static void ai_fzteat7(Obj *o)
{
    const int t = o->timer;
    if (o->phase == TA7_BLOCK) {
        W(O_INBOX + o->slot, 0); solid_box(o, 0x50, 16, 16);
        en_hold(o, t < 60 ? 0 : t < 65 ? 1 : t < 70 ? 2 : 0); o->hidden = t >= 130 && t & 2;
        if (++o->timer > 160) { o->fate = 2; o->hidden = 1; }
        return;
    }
    en_hold(o, 0); box(o, 1, 3, 14, 16);
    if (en_take_hits(o) == 2 || o->phase == TA7_HIT) { fz_fx7(o, 0, 0, FX7_THIUN); o->fate = 2; o->hidden = 1; return; }
    if (touches_player(o, 14, 16) && fz_alive7()) o->phase = TA7_HIT;
    o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
    if (solid7(o, -3, 7) || solid7(o, 2, 7)) { o->y = (((px(o->y) + 7) & ~15) - 8) * 256; o->vy = 0; SFX7(fcracker, 0x26); o->phase = TA7_BLOCK; o->timer = 0; harmless(o); }
}

/* The sled's bombs (TBombSleighAt $4A4748): bounce three times and roll on, turn at walls; after 60 frames on the ground they stop and blink, after 60 more, or
 * when he or a shot touches them, they go off (TBombSleighBomb, 4). aux: the bounces, bit 7 it lies */
enum { SB7_ROLL = 0x90, SB7_BLINK, SB7_BLAST, SB7_PIC = 12 };
static void sled_bomb7(Obj *o)
{
    const int t = o->timer;
    if (o->phase == SB7_BLAST) {
        shot_box(o, 4, 24, 24); en_hold(o, SB7_PIC + 8 + t / 3);
        if (++o->timer > 15) { o->fate = 2; o->hidden = 1; }
        return;
    }
    box(o, 1, 4, 16, 16); o->hp = 1;
    const int hit = en_take_hits(o) == 2 || (touches_player(o, 16, 16) && fz_alive7());
    if (!hit && o->phase == SB7_ROLL) {
        en_hold(o, SB7_PIC + R(0xF3) / 5 % 6);
        o->x += o->vx;
        if (solid7(o, o->vx > 0 ? 7 : -8, 0)) { o->vx = -o->vx; o->x += o->vx; o->right = o->vx > 0; }
        o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64;
        if (o->vy > 0 && (solid7(o, -4, 7) || solid7(o, 4, 7))) {
            o->y = (((px(o->y) + 7) & ~15) - 8) * 256;
            const int n = o->aux & 3;
            if (n < 3) { o->vy = (4 * n - 12) * 64; ++o->aux; } else { o->vy = 0; o->aux |= 0x80; }
        }
        if (o->aux & 0x80 && ++o->timer >= 60) { o->phase = SB7_BLINK; o->timer = 0; }
        return;
    }
    if (!hit) { en_hold(o, SB7_PIC + 6 + (t / 5 & 1)); if (++o->timer < 60) return; }
    SFX7(explosion, 0x27);
    o->phase = SB7_BLAST; o->timer = 0; o->fate = 0; o->flash = 0; o->vx = o->vy = 0; o->right = 0; shot_box(o, 4, 24, 24); en_hold(o, SB7_PIC + 8);
}

/* The sled (TBombSleigh $4A42D0): 2 1/2 px a frame, over edges too, until a wall breaks it; from 64 px before him on it throws its three bombs behind it,
 * after 30 frames and every 15; those still on it when it dies fly ahead. aux: how many are off; timer: 0 he is not near yet */
static void sled_throw7(Obj *o, int ahead)
{
    const int k = o->aux, r = o->right ? 1 : -1, v = (0x100 + k * 51) * r;
    const int s = child(o, px(o->x) + (8 * k - 14) * r, px(o->y) - 5, o->right == ahead, SB7_ROLL);
    if (s >= 0) en_set_speed(s, ahead ? v : -v, -(20 + 2 * k) * 64);
    SFX7(fall, 0x3B); ++o->aux;
}
static void ai_fzsled7(Obj *o)
{
    if (o->phase >= SB7_ROLL) { sled_bomb7(o); return; }
    if (!o->phase) { o->phase = 1; o->timer = 0; o->aux = 0; en_face_player(o); if (!o->right) o->x -= 12 * 256; }
    box(o, 1, 2, 44, 22);
    if (en_take_hits(o) == 2) { while (o->aux < 3) sled_throw7(o, 1); return; }
    en_hold(o, o->aux + R(0xF3) / 3 % 3 * 4);
    o->x += o->right ? 0x280 : -0x280;
    if (solid7(o, o->right ? 25 : -26, -1)) { SFX7(athit, 0x26); while (o->aux < 3) sled_throw7(o, 1); o->fate = 5; return; }
    o->y += o->vy; if (o->vy < 24 * 64) o->vy += 64;
    if (o->vy >= 0 && solid7(o, o->right ? 10 : -10, 11)) { o->y = (((px(o->y) + 11) & ~15) - 12) * 256; o->vy = 0; }
    if (!o->timer && (abs(player_x() - px(o->x)) > 64 || !fz_alive7())) return;
    if (++o->timer < 31 || o->aux >= 3) return;
    sled_throw7(o, 0); o->timer = 16;
}
/* The foothold of ice (TIceAsiba $4A31F4): 64 x 16, no slippery one; after 40 frames with him on it, all told, it cracks, and is gone 60 frames later. MM6
 * has no box of that shape: the left half is this object, the right one a child that is not seen, there while someone is near. Its pieces: $4A33C4.
 * timer: the frames on it; aux: bit 7 he stands on the other half; of the child: this one's slot */
enum { AS7_WHOLE = 1, AS7_CRACK, AS7_HALF = 0x90 };
static void ai_fzasiba7(Obj *o)
{
    int near_ = 0;
    if (o->phase == AS7_HALF) {
        const int up = o->aux, on = en_rider(o);
        W(O_INBOX + o->slot, 0); solid_box(o, 0x50, 32, 16); o->hidden = 1; en_hold(o, 0);
        if (en_slot_kind(up) != T_FZASIBA7 || R(O_PHASE + up) == AS7_HALF || !(R(O_AUX + up) & 0x40)) { o->fate = 2; return; }
        if (on) W(O_AUX + up, R(O_AUX + up) | 0x80);
        return;
    }
    if (!o->phase) { o->phase = AS7_WHOLE; o->timer = 0; o->aux = 0; }
    const int on = en_rider(o) || o->aux & 0x80;
    W(O_INBOX + o->slot, 0); solid_box(o, 0x50, 32, 16); o->aux &= 0x7F;
    MM6_EACH_PLAYER near_ |= fz_alive7() && abs((R(O_XPAGE) << 8 | R(O_X)) - px(o->x) - 16) < 96;
    if (!near_) o->aux &= ~0x40;
    else if (!(o->aux & 0x40)) {
        const int s = child(o, px(o->x) + 32, px(o->y), 0, AS7_HALF);
        if (s >= 0) { W(O_AUX + s, o->slot); o->aux |= 0x40; }
    }
    if (o->phase == AS7_WHOLE) { en_hold(o, 0); if (on && ++o->timer >= 40) { o->phase = AS7_CRACK; o->timer = 0; } return; }
    const int t = o->timer++;
    en_hold(o, 1 + t / 20);
    if (t % 6 == 0 && t < 60 && fz_free7() > 3) {
        const int s = fz_fx7(o, (rnd(o) + 13 * t) % 56 - 12, 4, FX7_CHIP);
        if (s >= 0) W(O_AUX + s, t / 6 & 1 ? 2 : 3);
    }
    if (t < 59) return;
    SFX7(icebreak, 0x3B); o->aux = 0; o->fate = 2; o->hidden = 1;
    for (int i = 0; i < 4 && fz_free7() > 2; ++i) {
        const int s = fz_fx7(o, 16 * i - 8, i & 1 ? 4 : 0, FX7_CHIP);
        if (s >= 0) { W(O_AUX + s, i & 1); en_set_speed(s, 0, 64 * (i & 1)); }
    }
}

/* The box [x0, x1] x [y0, y1] is on fire: the ice it touches melts and is ground. The weapons: mm6_cells_melt's callers; the Flame Blast (its shots'
 * class is 8) and the Scorch Wheel: fz_tick7. */
int mm6_en7x_melt(int x0, int y0, int x1, int y1)
{
    const int k = mm6_crossover_current();
    int n = 0;
    if (!mm6x_is_mm7(k) || mm6x_x9_stage(k) != FZ7) return 0;
    for (int y = (y0 - 2) & ~15; y <= y1 + 2; y += 16)
        for (int x = (x0 - 2) & ~15; x <= x1 + 2; x += 16) {
            const int i = mm6_crossover_switch_at(k, x, y, FZ7_MELT);
            if (i < 0) continue;
            mm6_crossover_switch(k, i); ++n;
            if (en_trace()) fprintf(stderr, "[freeze7] ice melted at %d,%d\n", x, y);
        }
    return n;
}
static void fz_shake7(void) { uint8_t *m = ram7(); if (m[FZ7_SHAKE]) { --m[FZ7_SHAKE]; W(SHAKE_Y, m[FZ7_SHAKE] >> 1 & 1); } }
static void fz_shots7(void)                               /* his shots: a new one is out (Freeze Man leaps); what is hot melts the ice */
{
    uint8_t *m = ram7();
    int out = 0;
    for (int i = 1; i <= 7; ++i) {
        const int c = R(O_CLASS + i);
        if (!R(O_TYPE + i)) continue;
        out |= 1 << i;
        if (c >> 4 != 8 && !(c >> 4 == 0xE && mm6_weapons_selected() == MM6_WEAPONS_MM7_FIRST + 6)) continue;
        const int x = px(en_get_x(i)), y = px(en_get_y(i));
        mm6_en7x_melt(x - 6, y - 8, x + 6, y + 8);
    }
    m[FZ7_FIRED] = (uint8_t)((out & ~m[FZ7_SHOTS]) != 0); m[FZ7_SHOTS] = (uint8_t)out;
}
static void fz_tick7(int k, int s)
{
    (void)s;
    if (mm6_coop_leading()) return;
    if (!room_time7()) { mm6_crossover_unswitch_group(k, FZ7_MELT); mm6_crossover_unswitch_group(k, FZ7_FLOOR); }   /* (as the demake's: a room begins anew) */
    fz_shake7(); fz_shots7();
}
static void fz_duel7(int k, int s) { (void)k; (void)s; fz_shake7(); fz_shots7(); }
#include "mm6_b7_freeze.h"
/* His upper gallery's ladder up is at the left (TCameraSetterF2, 4A2E24): the picture stays there */
static int fz_cam7(int s) { (void)s; return R(O_XPAGE) == 6 && R(0x57) == 6 && !R(0x56) && !R(O_YPAGE) && R(O_Y) < 96 ? -1 : 0; }
#endif
#ifdef E7_STAGES
    [2] = {fz_tick7, NULL, .draw = fz_draw7, .intro = fz_intro7, .cam = fz_cam7, .duel = fz_duel7},
#endif
