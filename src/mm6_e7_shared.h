/* [MM7] Enemies of more than one of Mega Man 7's stages, from Rockman 7 FC (Burst Man's own are in mm6_e7.h), and Burst Man's in the colours
 * they have elsewhere. Sections as mm6_e7.h's. What the demake's program does and where: tools/crossover/mm7/ENEMIES_shared.md. */
#ifdef E7_ENUM
       T_CM_GABYB7, T_CM_GABYC7, T_CM_GABYD7, T_CM_GABYE7, T_CM_PROPA7, T_CM_PROPB7, T_CM_FORCEA7, T_CM_FORCEB7, T_CM_CANONA7, T_CM_CANONF7, T_CM_CANONC7,
       T_CM_JOE7, T_CM_FLIP7, T_CM_FLIPA7, T_CM_SWALLOW7, T_CM_SWALLOWA7, T_CM_GOBO7, T_CM_GOBOA7, T_CM_GOBOB7, T_CM_EDDIE7, T_CM_SHIELD7, T_CM_PLATE7,
#endif
#ifdef E7_ROWS                                           /* (0x30..: Burst Man's in other colours; 0x40..: the shared ones) */
    {M7(0x3000u), T_CM_GABYB7, 16, 12, 0, "MM7 spinning spike (ice)", 1, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x3100u), T_CM_GABYC7, 16, 12, 0, "MM7 spinning spike (scrap)", 1, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x3200u), T_CM_GABYD7, 16, 12, 0, "MM7 spinning spike (toys)", 1, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x3300u), T_CM_GABYE7, 16, 12, 0, "MM7 spinning spike (jungle)", 1, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x3400u), T_CM_PROPA7, 20, 24, 0, "MM7 propeller bomber (yellow)", 2, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x3500u), T_CM_PROPB7, 20, 24, 0, "MM7 propeller bomber (light blue)", 2, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x3600u), T_CM_FORCEA7, 44, 28, 0, "MM7 somersaulter (yellow)", 4, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x3700u), T_CM_FORCEB7, 44, 28, 0, "MM7 somersaulter (orange)", 4, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x3800u), T_CM_CANONA7, 18, 17, 0, "MM7 ceiling cannon (orange, blue)", 2, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x3900u), T_CM_CANONF7, 18, 17, 0, "MM7 ceiling cannon (orange, green)", 2, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x3A00u), T_CM_CANONC7, 18, 17, 0, "MM7 ceiling cannon (purple)", 2, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x4000u), T_CM_JOE7, 20, 26, 0, "MM7 Sniper Joe", 4, 3, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x4100u), T_CM_FLIP7, 32, 20, 0, "MM7 ball thrower", 4, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x4200u), T_CM_FLIPA7, 32, 20, 0, "MM7 ball thrower (light)", 4, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x4300u), T_CM_SWALLOW7, 24, 17, 0, "MM7 swallows", 1, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x4400u), T_CM_SWALLOWA7, 24, 17, 0, "MM7 swallows (brown)", 1, 2, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x4500u), T_CM_GOBO7, 14, 22, 0, "MM7 flying helmet", 1, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x4600u), T_CM_GOBOA7, 14, 22, 0, "MM7 flying helmet (green)", 1, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x4700u), T_CM_GOBOB7, 14, 22, 0, "MM7 flying helmet (light green)", 1, 2, 0, {0, 0, 2 | OWN, 3 | OWN}, 0, 0, -1, 0},
    {M7(0x4800u), T_CM_EDDIE7, 16, 24, 0, "MM7 Eddie", 0x7F, 0, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x4900u), T_CM_SHIELD7, 28, 24, 0, "MM7 shield attacker", 4, 3, 0, {0, 0, 2 | OWN, 0}, 0, 0, -1, 0},
    {M7(0x4A00u), T_CM_PLATE7, 16, 16, 0, "MM7 RUSH plate", 0x7F, 0, 0, {0, 0, 0, 0}, 0, 0, -1, 0},
#endif
#ifdef E7_CASES
    case T_CM_GABYB7: case T_CM_GABYC7: case T_CM_GABYD7: case T_CM_GABYE7: return ai_gaby7;
    case T_CM_PROPA7: case T_CM_PROPB7: return ai_prop7;
    case T_CM_FORCEA7: case T_CM_FORCEB7: return ai_force7;
    case T_CM_CANONA7: case T_CM_CANONF7: case T_CM_CANONC7: return ai_dcanon7;
    case T_CM_JOE7: return ai_cm_joe7;
    case T_CM_FLIP7: case T_CM_FLIPA7: return ai_cm_flip7;
    case T_CM_SWALLOW7: case T_CM_SWALLOWA7: return ai_cm_swallow7;
    case T_CM_GOBO7: case T_CM_GOBOA7: case T_CM_GOBOB7: return ai_cm_gobo7;
    case T_CM_EDDIE7: return ai_cm_eddie7;
    case T_CM_SHIELD7: return ai_cm_shield7;
    case T_CM_PLATE7: return ai_cm_plate7;
#endif
#ifdef E7_PICS
    {T_CM_GABYB7, "sgabyoru_b", 32, 16, 0, 4, 16, 10, 1, 12}, {T_CM_GABYB7, "kemuri", 8, 8, 0, 3, 4, 4, 1, 2},
    {T_CM_GABYC7, "sgabyoru_c", 32, 16, 0, 4, 16, 10, 1, 12}, {T_CM_GABYC7, "kemuri", 8, 8, 0, 3, 4, 4, 1, 2},
    {T_CM_GABYD7, "sgabyoru_d", 32, 16, 0, 4, 16, 10, 1, 12}, {T_CM_GABYD7, "kemuri", 8, 8, 0, 3, 4, 4, 1, 2},
    {T_CM_GABYE7, "sgabyoru_e", 32, 16, 0, 4, 16, 10, 1, 12}, {T_CM_GABYE7, "kemuri", 8, 8, 0, 3, 4, 4, 1, 2},
    {T_CM_PROPA7, "tpropellern_a", 32, 32, 0, 8, 16, 17, 1, 12}, {T_CM_PROPA7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_CM_PROPB7, "tpropellern_b", 32, 32, 0, 8, 16, 17, 1, 12}, {T_CM_PROPB7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_CM_FORCEA7, "pforce_a", 48, 48, 0, 5, 24, 33, 1, 4}, {T_CM_FORCEB7, "pforce_b", 48, 48, 0, 5, 24, 33, 1, 4},
    {T_CM_CANONA7, "dcanon_a", 32, 32, 0, 4, 16, 9, 0, 12}, {T_CM_CANONA7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_CM_CANONF7, "dcanon_f", 32, 32, 0, 4, 16, 9, 0, 12}, {T_CM_CANONF7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_CM_CANONC7, "dcanon_c", 32, 32, 0, 4, 16, 9, 0, 12}, {T_CM_CANONC7, "generalea", 8, 8, 0, 1, 4, 4, 0, 2},
    {T_CM_JOE7, "joe", 32, 48, 0, 6, 16, 34, 1, 12}, {T_CM_JOE7, "joe_at", 16, 16, 0, 2, 8, 8, 1, 8},
    {T_CM_FLIP7, "furisuku", 32, 32, 0, 6, 16, 22, 1, 12}, {T_CM_FLIP7, "furisuku", 32, 32, 7, 6, 16, 22, 1, 12}, {T_CM_FLIP7, "furisuku", 32, 32, 6, 1, 16, 16, 1, 8},
    {T_CM_FLIPA7, "furisuku_a", 32, 32, 0, 6, 16, 22, 1, 12}, {T_CM_FLIPA7, "furisuku_a", 32, 32, 7, 6, 16, 22, 1, 12}, {T_CM_FLIPA7, "furisuku", 32, 32, 6, 1, 16, 16, 1, 8},
    {T_CM_SWALLOW7, "turanattori", 32, 32, 0, 5, 16, 12, 1, 4}, {T_CM_SWALLOWA7, "turanattori_a", 32, 32, 0, 5, 16, 12, 1, 4},
    {T_CM_GOBO7, "gobottu", 32, 32, 0, 4, 16, 12, 1, 12}, {T_CM_GOBOA7, "gobottu_a", 32, 32, 0, 4, 16, 12, 1, 12}, {T_CM_GOBOB7, "gobottu_b", 32, 32, 0, 4, 16, 12, 1, 12},
    {T_CM_EDDIE7, "eddie", 32, 32, 0, 9, 16, 20, 1, 4}, {T_CM_SHIELD7, "sattacker", 32, 32, 0, 6, 16, 16, 1, 4},
    {T_CM_PLATE7, "item", 16, 16, 4, 5, 8, 8, 0, 2},     /* (R U S H, and the dark one they flash with) */
#endif
#ifdef E7_COLS
    {T_CM_GABYB7, {{0x0F, 0x30, 0x26}, {0x0F, 0x1A, 0x39}}}, {T_CM_GABYC7, {{0x0F, 0x30, 0x26}, {0x0F, 0x30, 0x22}}},
    {T_CM_GABYD7, {{0x0F, 0x30, 0x16}, {0x0F, 0x30, 0x33}}}, {T_CM_GABYE7, {{0x0F, 0x30, 0x17}, {0x0F, 0x30, 0x29}}},
    {T_CM_PROPA7, {{0x0F, 0x10, 0x06}, {0x0F, 0x30, 0x27}}}, {T_CM_PROPB7, {{0x0F, 0x30, 0x16}, {0x0F, 0x30, 0x2C}}},
    {T_CM_FORCEA7, {{0x0F, 0x30, 0x27}, {0}}}, {T_CM_FORCEB7, {{0x0F, 0x30, 0x26}, {0}}},
    {T_CM_CANONA7, {{0x0F, 0x30, 0x26}, {0x0F, 0x30, 0x11}}}, {T_CM_CANONF7, {{0x0F, 0x30, 0x26}, {0x0F, 0x30, 0x2C}}},
    {T_CM_CANONC7, {{0x0F, 0x30, 0x23}, {0x0F, 0x30, 0x27}}},
    {T_CM_JOE7, {{0x0F, 0x1A, 0x38}, {0x0F, 0x30, 0x16}}},
    {T_CM_FLIP7, {{0x0F, 0x30, 0x23}, {0x0F, 0x30, 0x27}}}, {T_CM_FLIPA7, {{0x0F, 0x30, 0x33}, {0x0F, 0x30, 0x27}}},
    {T_CM_SWALLOW7, {{0x0F, 0x30, 0x23}, {0}}}, {T_CM_SWALLOWA7, {{0x0F, 0x30, 0x17}, {0}}},
    {T_CM_GOBO7, {{0x0F, 0x30, 0x27}, {0x0F, 0x30, 0x14}}}, {T_CM_GOBOA7, {{0x0F, 0x30, 0x27}, {0x0F, 0x30, 0x1B}}}, {T_CM_GOBOB7, {{0x0F, 0x30, 0x27}, {0x0F, 0x30, 0x29}}},
    {T_CM_EDDIE7, {{0x0F, 0x30, 0x16}, {0}}}, {T_CM_SHIELD7, {{0x0F, 0x30, 0x26}, {0}}},
#endif
#ifdef E7_HOW
    {T_CM_SWALLOW7, KEEP7(128)}, {T_CM_SWALLOWA7, KEEP7(128)}, {T_CM_EDDIE7, KEEP7(128)}, {T_CM_SHIELD7, KEEP7(128)},
#endif
#ifdef E7_AS
    {T_CM_JOE7, 0x15, 0x16},                             /* (his eye; the shot's red) */
#endif
#ifdef E7_PARS
/* the shield attacker's way: how many cells it may go to the left (high half) and to the right of its place (NAME,X,Y,way,LEFT,RIGHT) */
static int par_cm_way7(const char *a, int room)
{
    const char *l = a;
    int x[3];
    (void)room;
    while (l[-1]) --l;                                   /* (the lines end in 0) */
    x[0] = atoi(strchr(l, ',') + 1);
    for (int i = 1; i < 3; ++i) { a = strchr(a, ','); if (!a) return -1; x[i] = atoi(++a); }
    const int left = x[0] - x[1], right = x[2] - x[0];
    return left < 0 || left > 15 || right < 0 || right > 15 ? -1 : left << 4 | right;
}
/* which plate: rplate, uplate, splate, hplate */
static int par_plate7(const char *a, int room)
{
    (void)room;
    while (a[-1]) --a;
    return *a == 'r' ? 0 : *a == 'u' ? 1 : *a == 's' ? 2 : 3;
}
#endif
#ifdef E7_SPAWN                                          /* (before Burst Man's, which any stage may have; rooms: their constructors) */
    {"sgabyoru", M7(0x3000u), 8, 16, 10, par_face7, 3}, {"sgabyoru", M7(0x3100u), 13, 16, 10, par_face7, 6},
    {"sgabyoru", M7(0x3200u), 5, 16, 10, par_face7, 2}, {"sgabyoru", M7(0x3300u), 2, 16, 10, par_face7, 4},
    {"tpropellern", M7(0x3400u), 1, 16, 17, NULL, 6}, {"tpropellern", M7(0x3500u), 8, 16, 17, NULL, 2},
    {"pforce", M7(0x3600u), 2, 24, 33, par_face7, 5}, {"pforce", M7(0x3700u), 1, 24, 33, par_face7, 3},
    {"dcanon", M7(0x3800u), 9, 16, 9, NULL, 6}, {"dcanon", M7(0x3900u), 10, 16, 9, NULL, 6}, {"dcanon", M7(0x3A00u), 16, 16, 9, NULL, 6},
    {"joe", M7(0x4000u), 0, 16, 34}, {"furisuku", M7(0x4200u), 2, 16, 22, NULL, 2}, {"furisuku", M7(0x4100u), 0, 16, 22},
    {"turanattori", M7(0x4400u), 1, 16, 12, NULL, 4}, {"turanattori", M7(0x4300u), 0, 16, 12},
    {"gobottu", M7(0x4700u), 3, 16, 12, par_face7, 4}, {"gobottu", M7(0x4600u), 15, 16, 12, par_face7, 7}, {"gobottu", M7(0x4600u), 17, 16, 12, par_face7, 7},
    {"gobottu", M7(0x4500u), 0, 16, 12, par_face7}, {"eddie", M7(0x4800u), 0, 16, 20}, {"sattacker", M7(0x4900u), 0, 16, 16, par_cm_way7},
    {"rplate", M7(0x4A00u), 0, 8, 8, par_plate7}, {"uplate", M7(0x4A00u), 0, 8, 8, par_plate7}, {"splate", M7(0x4A00u), 0, 8, 8, par_plate7}, {"hplate", M7(0x4A00u), 0, 8, 8, par_plate7},
#endif
#ifdef E7_CODE_OWN
enum { CM_SHOT7 = 0x90, CM_BIRD7, CM_BIRDTURN7, CM_BIRDON7 };   /* children's phases */

/* A shield in front (MM6's class 3): what comes from behind hits only if aux says the way it faces as MM6 does, $04 right, $0C left (3F:E5B6) */
static void cm_shield7(Obj *o, int damage, int w, int h) { o->aux = o->right ? 0x04 : 0x0C; box(o, 3, damage, w, h); }

/* Sniper Joe (TJoe $4973F8): behind his shield for 60 frames, then of six times four a shot (the eye 10 frames, 40 more, the shield away 5, shot, 40)
 * and two a leap on the spot (10 frames down, 52 or 75 px high). His shield is away for both. It ends 4 px under his head: a shot over it hits. */
enum { CM_JO_STAND7 = 1, CM_JO_AIM7, CM_JO_CROUCH7, CM_JO_AIR7 };
static int cm_over7(const Obj *o)                        /* a shot of his at the head's height */
{
    for (int s = 1; s < 8; ++s) {
        const int y = px(en_get_y(s)) - px(o->y);
        if (R(O_TYPE + s) && y >= -15 && y <= -11 && abs(px(en_get_x(s)) - px(o->x)) < 40) return 1;
    }
    return 0;
}
static void ai_cm_joe7(Obj *o)
{
    if (o->phase == CM_SHOT7) { shot_box(o, 2, 10, 10); en_hold(o, 6 + (o->timer++ >> 2 & 1)); en_move_free(o); return; }
    if (!o->phase) { o->phase = CM_JO_STAND7; o->timer = 0; }
    const int open = o->phase == CM_JO_AIM7 ? o->timer >= 50 : o->phase != CM_JO_STAND7;
    en_face_player(o);
    if (open || cm_over7(o)) box(o, 1, 3, 20, 26); else cm_shield7(o, 3, 20, 26);
    if (en_take_hits(o) == 2) return;
    const int t = o->timer++;
    switch (o->phase) {
    case CM_JO_STAND7:
        en_hold(o, 0);
        if (t < 60) break;
        const int r = rnd(o) % 6;
        o->phase = r < 4 ? CM_JO_AIM7 : CM_JO_CROUCH7; o->timer = 0; o->vy = r == 4 ? -20 * 64 : -24 * 64;
        break;
    case CM_JO_AIM7:
        en_hold(o, t < 10 ? 1 : t < 50 ? 0 : t < 55 ? 2 : 3);
        if (t == 55) {
            const int s = child(o, px(o->x) + (o->right ? 18 : -12), px(o->y) - 2, o->right, CM_SHOT7);
            if (s >= 0) en_set_speed(s, o->right ? 0x400 : -0x400, 0);
            SFX7(minishot, 0x23);
        }
        if (t >= 94) { o->phase = CM_JO_STAND7; o->timer = 0; }
        break;
    case CM_JO_CROUCH7: en_hold(o, 4); if (t >= 9) o->phase = CM_JO_AIR7; break;
    default:
        en_hold(o, 5);
        o->y += o->vy; if (o->vy < 0x700) o->vy += 0x40;
        if (solid7(o, 8, -20)) { o->y = (((px(o->y) - 20) & ~15) + 36) * 256; o->vy = 0; }
        else if (solid7(o, 8, 7)) { o->y = (((px(o->y) + 7) & ~15) - 13) * 256; o->vy = 0; o->phase = CM_JO_STAND7; o->timer = 0; }
    }
}

/* The ball thrower (TFurisuku $49B984): waits 90 frames, winds up 25, then throws three balls, 20 frames apart, each less far; from 85 px on with its
 * other arm, further. The balls (TFurisukuAt $49BCFC) can be shot; nothing stops them. aux: the far one. */
enum { CM_FL_WAIT7 = 1, CM_FL_WIND7, CM_FL_THROW7 };
static void ai_cm_flip7(Obj *o)
{
    if (o->phase == CM_SHOT7) {
        if (!o->timer) { o->timer = 1; o->hp = 1; }
        box(o, 1, 2, 9, 9); en_hold(o, 12);
        if (en_take_hits(o) == 2) return;
        o->x += o->vx; o->y += o->vy; if (o->vy < 0x600) o->vy += 0x40;
        return;
    }
    if (!o->phase) { o->phase = CM_FL_WAIT7; o->timer = 60; o->aux = 0; settle7(o, 9); }
    box(o, 1, 2, 32, 20);
    if (en_take_hits(o) == 2) return;
    const int t = o->timer++;
    int f = 0;
    switch (o->phase) {
    case CM_FL_WAIT7:
        en_face_player(o);
        if (t < 90) break;
        o->phase = CM_FL_WIND7; o->timer = 0; o->aux = abs(player_x() - px(o->x)) >= 85;
        break;
    case CM_FL_WIND7: f = t < 5 ? 1 : 2 + ((t - 5) / 5 & 1); if (t >= 24) { o->phase = CM_FL_THROW7; o->timer = 0; } break;
    default:
        f = 4 + (t / 10 & 1);
        if (t % 20 == 10) {
            const int n = 3 - t / 20, far7 = o->aux, dx = far7 ? 10 : 14;
            const int s = child(o, px(o->x) + (o->right ? dx : -dx), px(o->y) - (far7 ? 17 : 13), o->right, CM_SHOT7);
            if (s >= 0) en_set_speed(s, (far7 ? 0xC0 : 0x80) * (o->right ? n : -n), -64 * ((far7 ? 12 : 7) + 3 * n));
            SFX7(generalea, 0x23);
        }
        if (t >= 59) { o->phase = CM_FL_WAIT7; o->timer = 0; }
    }
    en_hold(o, f + 6 * o->aux);
}

/* The swallows (TTuranattoriA $495088, TTuranattoriB $495340): four in a line, 32 px apart, 2 px a frame at him. Within 32 px of him the first turns
 * and comes down slanting, away from him, to his height, then flies on as before; the others turn where it did. Shot down it sets
 * them free: they fly straight on. vx, vy: where it turned and where it flew on (px, 0 not yet; the others keep a copy); aux: its slot. */
enum { CM_SW_FLY7 = 1, CM_SW_TURN7, CM_SW_ON7 };
static void ai_cm_swallow7(Obj *o)
{
    const int first = o->phase < 0x80;
    if (!o->phase) {
        o->phase = CM_SW_FLY7; o->timer = 0; o->vx = o->vy = 0; en_face_player(o);
        for (int i = 1; i < 4; ++i) { const int s = child(o, px(o->x) + (o->right ? -32 * i : 32 * i), px(o->y), o->right, CM_BIRD7); if (s >= 0) W(O_AUX + s, o->slot); }
    }
    box(o, 1, 2, 24, 17);
    if (en_take_hits(o) == 2) {
        for (int s = 8; first && s <= 0x15; ++s) if (en_slot_kind(s) == o->kd->type && R(O_PHASE + s) >= CM_BIRD7 && R(O_AUX + s) == o->slot) { W(O_PHASE + s, CM_BIRDON7); W(O_TIMER + s, 0); }
        return;
    }
    if (!first) {
        const int up = o->aux;
        if (en_slot_kind(up) == o->kd->type && R(O_PHASE + up) < 0x80) { o->vx = R(O_VX + up) << 8 | R(O_VXSUB + up); o->vy = R(O_VY + up) << 8 | R(O_VYSUB + up); }
        else if ((o->phase == CM_BIRD7 && !o->vx) || (o->phase == CM_BIRDTURN7 && !o->vy)) { o->phase = CM_BIRDON7; o->timer = 0; }
    }
    const int part = first ? o->phase : o->phase - CM_BIRD7 + CM_SW_FLY7, d = player_x() - px(o->x), x = px(o->x), t = o->timer;
    int next = 0;
    o->timer = t < 250 ? t + 1 : 240;                    /* (its picture: every 10 frames the same) */
    if (part == CM_SW_TURN7) {
        o->x += o->right ? -0x16A : 0x16A; o->y += 0x16A;
        en_hold(o, t < 5 ? 2 : t < 10 ? 3 : 4);
        next = first ? his_y7() <= px(o->y) - 12 : o->vy && o->vy <= px(o->y);
        if (next && first) o->vy = px(o->y);
    } else {
        o->x += o->right ? 0x200 : -0x200;
        en_hold(o, t / 5 & 1);
        if (part == CM_SW_FLY7) next = first ? (o->right ? d <= 32 : d >= -32) : o->vx && (o->right ? o->vx <= x : o->vx >= x);
        if (next && first) o->vx = px(o->x);
    }
    if (next) { ++o->phase; o->timer = 0; }
    const int bob = R(0xF3) % 10;
    if (bob == 0) o->y += 256; else if (bob == 5) o->y -= 256;
}

/* The flying helmet (TGobottu $49624C): 3/4 px a frame the way it is placed, up and down 24 px as a sine, 180 frames a round. vy: its height */
static void ai_cm_gobo7(Obj *o)
{
    if (!o->phase) { o->phase = 1; o->timer = 0; o->right = faces7(o); o->vy = mm6_tall_keep(px(o->y)); o->vx = 0; }
    box(o, 1, 2, 14, 22);
    if (en_take_hits(o) == 2) return;
    en_hold(o, o->timer / 5 & 3);
    o->x += o->right ? 0xC0 : -0xC0;
    const int deg = 180 + 2 * o->timer - 90, c = mm6_cos7(deg / 10 * 10), c2 = mm6_cos7(deg / 10 * 10 + 10);   /* (sin a = cos (a - 90); between the tens a straight line) */
    o->y = mm6_tall_kept(px(o->y), o->vy) * 256 + 24 * (c * 10 + (c2 - c) * (deg % 10)) / 10;
    if (++o->timer >= 180) o->timer = 0;
}

/* Eddie (TEddie $4C3C98): walks to within 48 px of where Mega Man is, opens, throws an item ($4C3F0C, of 32: 12 a big life energy, 11 a big weapon energy, 4 a
 * 1-UP, 2 an E tank, 2 a W tank, 1 the S tank, here the M tank) 1 1/5 px a frame ahead, and leaves. Once it is taken he does not come again in
 * this life; till then he looks after it, unseen. aux: its slot; vx, vy: its speeds, vx 0 when it lies. QA: MM6_E7_GIFT=0..31. */
enum { CM_ED_WALK7 = 1, CM_ED_OPEN7, CM_ED_UP7, CM_ED_GONE7 };
static int cm_item7(int s) { const int t = s ? R(O_TYPE + s) : 0; return (t >= 0x37 && t <= 0x39) || t == 0x4A || t == 0x1D; }
static void cm_gift7(Obj *o)
{
    static int qa = -2;
    if (qa == -2) { const char *e = getenv("MM6_E7_GIFT"); qa = e && *e ? atoi(e) & 31 : -1; }
    const int r = qa >= 0 ? qa : (int)(mm6_tanks_random() & 31);
    const int letter = mm6_tanks_on_screen() || mm6_shop_plate_busy();   /* (W and M share one tile) */
    int s = 8;
    while (s <= 0x15 && R(O_TYPE + s)) ++s;
    if (s > 0x15) return;
    if (!mm6_tanks_make_item(s, r < 12 ? 0x39 : r < 23 ? 0x4A : r < 27 ? 0x37 : 0x1D, 0, px(o->x) - (o->right ? 0 : 8), px(o->y) - 12)) return;
    if (r >= 27) W(O_INDEX + s, r < 29 || letter ? MM6_TANKS_DROP_E : r < 31 ? MM6_TANKS_DROP_W : MM6_TANKS_DROP_M);
    o->aux = s; o->vx = o->right ? 0x133 : -0x133; o->vy = -15 * 64;
}
static void cm_gift_tick7(Obj *o)
{
    const int s = o->aux;
    if (!s) return;
    if (!cm_item7(s)) {                                  /* taken, or MM6 let it go: its time was over, or it was left behind */
        for (int seat = 0; seat < 2; ++seat) {
            const int dx = (mm6_coop_read(seat, O_XPAGE) << 8 | mm6_coop_read(seat, O_X)) - px(en_get_x(s)), dy = mm6_coop_read(seat, O_Y) - px(en_get_y(s));
            if (abs(dx) < 24 && abs(dy) < 32) ram7()[EDDIE7] = 1;
        }
        o->aux = 0;
        return;
    }
    if (!o->vx) return;
    int32_t x = en_get_x(s) + o->vx, y = en_get_y(s) + o->vy;
    const int side = o->vx > 0 ? 8 : -8;
#define CM_AT7(dx, dy) en_solid(en_tile(o->stage, px(x) + (dx), px(y) + (dy)))
    if (CM_AT7(side, 0) || CM_AT7(side, 7)) x = (((px(x) + side) & ~15) + (side > 0 ? -8 : 24)) * 256;
    if (o->vy < 0x700) o->vy += 0x40;
    if (o->vy < 0) { if (CM_AT7(-8, -8) || CM_AT7(7, -8)) o->vy = 0; }
    else if (CM_AT7(-8, 7) || CM_AT7(7, 7)) { y = (((px(y) + 7) & ~15) - 8) * 256; o->vx = o->vy = 0; }
#undef CM_AT7
    W(O_XPAGE + s, x >> 16); W(O_X + s, x >> 8); W(O_XSUB + s, x); W(O_Y + s, y >> 8); W(O_YSUB + s, y); W(O_VY + s, 0); W(O_VYSUB + s, 0);
}
static void ai_cm_eddie7(Obj *o)
{
    harmless(o);
    if (!o->phase) {
        if (ram7()[EDDIE7]) { o->fate = 2; o->hidden = 1; return; }
        o->phase = CM_ED_WALK7; o->timer = 0; o->aux = 0; o->vx = o->vy = 0; settle7(o, 11); en_face_player(o);
    }
    cm_gift_tick7(o);
    const int t = o->timer;
    switch (o->phase) {
    case CM_ED_WALK7: {
        const int s = t / 5;
        en_hold(o, s == 1 ? 6 : s == 3 ? 7 : 3); o->timer = (t + 1) % 20;
        if (open7(o, -8, 11) && open7(o, 7, 11)) {
            o->y += o->vy; if (o->vy < 0x700) o->vy += 0x40;
            if (solid7(o, -8, 11) || solid7(o, 7, 11)) { o->y = (((px(o->y) + 11) & ~15) - 11) * 256; o->vy = 0; }
        } else if (abs(player_x() - px(o->x)) <= 48) { o->phase = CM_ED_OPEN7; o->timer = 0; o->vy = 0; }
        else o->x += o->right ? 256 : -256;
        break;
    }
    case CM_ED_OPEN7:
        en_hold(o, t < 30 ? 3 : t < 40 ? 4 : t < 70 ? 8 : t < 130 ? 3 : t < 135 ? 2 : 1);
        if (t == 41) cm_gift7(o);
        if (++o->timer >= 140) o->phase = CM_ED_UP7;
        break;
    case CM_ED_UP7: en_hold(o, 0); o->y -= 6 * 256; if (px(o->y) < 8) { o->y = 8 * 256; o->phase = CM_ED_GONE7; } break;
    default: o->hidden = 1; if (!o->aux) o->fate = 2;
    }
}

/* The letter plates R, U, S, H (TItem $45E990; Burst, Cloud, Junk and Freeze Man's stages): each once a save, for every character (issue 49). The pause menu's
 * items side shows them (mm6_weapons.c, rush_plates). Not in an Endless, whose rooms are these too. aux: 1 + which */
static void ai_cm_plate7(Obj *o)
{
    harmless(o); o->right = 0;
    if (!o->aux) { const int i = placed(o); o->aux = i < 0 ? 0 : 1 + param(o, i); }
    const int n = o->aux - 1;
    if (n < 0 || n > 3 || mm6_weapons_mm7_plates() >> n & 1 || mm6_endnes_run()) { o->fate = 2; o->hidden = 1; return; }
    en_hold(o, R(0xF3) / 10 & 1 ? 4 : n);
    MM6_EACH_PLAYER if (o->fate != 2 && pl_alive() && touches_player(o, 16, 16)) { mm6_weapons_mm7_plate(n); SFX7(oneup, 0x37); o->fate = 2; o->hidden = 1; }
}

/* The shield attacker (TSAttacker $4A2BEC): 10 frames' rest, then 2 1/2 px a frame to the end of its way ($4CEB23: two cells of its placement), 30
 * frames to turn. Its shield is in front of it, while it turns too. vx, vy: the ends (px) */
enum { CM_SH_REST7 = 1, CM_SH_FLY7, CM_SH_TURN7 };
static void ai_cm_shield7(Obj *o)
{
    if (!o->phase) {
        const int i = placed(o), p = i < 0 ? 0x44 : param(o, i);
        en_face_player(o); o->phase = CM_SH_REST7; o->timer = 0;
        o->vx = px(o->x) - 16 * (p >> 4); o->vy = px(o->x) + 16 * (p & 15);
    }
    cm_shield7(o, 3, 28, 24);
    if (en_take_hits(o) == 2) return;
    const int t = o->timer++;
    switch (o->phase) {
    case CM_SH_REST7: en_hold(o, 0); if (t >= 9) { o->phase = CM_SH_FLY7; o->timer = 0; } break;
    case CM_SH_FLY7:
        en_hold(o, (t / 3 + 1) % 3); if (t >= 8) o->timer = 0;
        o->x += o->right ? 0x280 : -0x280;
        if (o->right ? px(o->x) >= o->vy : px(o->x) <= o->vx) { o->phase = CM_SH_TURN7; o->timer = 0; }
        break;
    default: en_hold(o, 3 + t / 10); if (t >= 29) { o->right = !o->right; o->phase = CM_SH_REST7; o->timer = 0; }
    }
}
#endif
