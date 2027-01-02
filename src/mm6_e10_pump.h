/* [MM10] Pump Man's stage: its enemies and gimmicks (read five times by mm6_enemies9x.c: mm6_e10_all.h). */
#ifdef E10_ENUM
       T_SUJI10, T_SUJI10H, T_PIPU10, T_NUMET10, T_NUMET10C, T_LOB10, T_LOB10B, T_ARAPOP10, T_ARAPOP10H, T_WFALL10,
#endif
#ifdef E10_ROWS                                          /* (colour groups: pump10_make's; the slimes' row 3: pump_slime_row; the .._01 lobster is build()'s number for the blue one) */
    {M10(0x01020500u), T_SUJI10, 16, 16, 0x09, "MM10 bouncing ball (up and down)", 5, 4, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {M10(0x01020501u), T_SUJI10H, 16, 16, 0x09, "MM10 bouncing ball (left and right)", 5, 4, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0},
    {M10(0x01020800u), T_PIPU10, 18, 30, 0x0D, "MM10 pipe robot", 6, 4, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0},
    {M10(0x01022300u), T_LOB10, 17, 23, 0x46, "MM10 shrimp (brown)", 3, 3, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0, 2},
    {M10(0x01022301u), T_LOB10B, 17, 23, 0x46, "MM10 shrimp (blue)", 3, 3, 0, {0, 0, 0, 3 | OWN}, 0, 0, -1, 0, 3},
    {M10(0x01050100u), T_ARAPOP10, 34, 34, 0x10, "MM10 bubble machine (up)", 6, 0, 0, {3 | OWN, 1, 0, 0}, 0, 0, -1, 0},
    {M10(0x10050101u), T_ARAPOP10H, 34, 34, 0x10, "MM10 bubble machine (left)", 6, 0, 0, {3 | OWN, 1, 0, 0}, 0, 0, -1, 0},
    {M10(0x10050300u), T_WFALL10, 8, 8, 0x00, "MM10 waterfall splash and bubbles", 0x7F, 0, 0, {1, 1, 1, 1}, 0, 0, -1, 0},
    {M10(0x01020c00u), T_NUMET10, 17, 13, 0x15, "MM10 slime Met", 1, 2, -5, {0, 0, 3, 2 | OWN}, 0x600, 0, -1, 0},
    {M10(0x01020c01u), T_NUMET10C, 17, 13, 0x15, "MM10 slime Met (ceiling)", 1, 2, -5, {0, 0, 3, 2 | OWN}, 0x600, 0, -1, 0},
#endif
#ifdef E10_CASES
    case T_SUJI10: case T_SUJI10H: return ai_suji10;
    case T_PIPU10: return ai_pipu10;
    case T_NUMET10: case T_NUMET10C: return ai_numet10;
    case T_LOB10: case T_LOB10B: return ai_lob10;
    case T_ARAPOP10: case T_ARAPOP10H: return ai_arapop10;
    case T_WFALL10: return ai_wfall10;
#endif
#ifdef E10_TICK
    case 1: tick_pump(k); break;
#endif
#ifdef E10_CODE
/* MM10's effect ids (DOL $80020354's r3) */
enum { SE10_PUMP_FALL = 0x22, SE10_PUMP_NUMET = 0x59, SE10_PUMP_PIPU_SHOT = 0x5B, SE10_PUMP_PIPU = 0x5C, SE10_PUMP_BUBBLE = 0xB1 };

/* ---- pictures ------------------------------------------------------------------
 * These sets have their black in colour 12 or colours in two groups that one NES row can hold: map[c] is the colour number
 * (as in k_type.row: group (n - 1) / 4, value 1-3) that MM10's colour c is drawn as. */
static const uint8_t k_pump_suji[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 13, 15, 14};       /* black, orange / teal, white */
static const uint8_t k_pump_pipu[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 14, 13, 15, 14};       /* (12, a dark green: teal) */
static const uint8_t k_pump_numet[16] = {0, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 13, 14, 15};
static const uint8_t k_pump_slime[16] = {0, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 10, 9, 14, 11};
static const uint8_t k_pump_lob[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15, 13, 14, 15, 15};
static const uint8_t k_pump_arapop[16] = {0, 1, 1, 2, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};         /* (5, cream: cyan too, or it is 28 sprites) */
static const uint8_t k_pump_bubble[16] = {0, 6, 6, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};         /* white, MM6's (its shaded side is cyan in MM10: 29 sprites) */
static int pump10(int type) { return type >= T_SUJI10 && type <= T_WFALL10; }
/* the set's colour that colour number n of the kind is */
static unsigned pump10_colour(int type, unsigned n)
{
    static const uint8_t ball[3] = {13, 15, 14}, lob[3] = {12, 13, 15}, slime[3] = {1, 12, 15}, ara[3] = {1, 3, 4};
    const unsigned g = (n - 1) >> 2, i = (n - 1) & 3;
    if (type == T_SUJI10 || type == T_SUJI10H || type == T_PIPU10) return g == 3 ? ball[i] : n;
    if (type == T_LOB10 || type == T_LOB10B) return g == 3 ? lob[i] : n;
    if (type == T_NUMET10 || type == T_NUMET10C) return g == 2 ? slime[i] : n;
    if (type == T_ARAPOP10 || type == T_ARAPOP10H) return g == 0 ? ara[i] : n;
    return n;
}
static int pump10_make(int s, int t, uint16_t ids[MAXID], int *nid)
{
    const int type = k_type[t].type, ara = type == T_ARAPOP10 || type == T_ARAPOP10H, h = type == T_ARAPOP10H;
    const int n = ara ? 18 : type == T_WFALL10 ? 3 : type == T_PIPU10 ? 16 : type == T_LOB10 || type == T_LOB10B ? 7 : type == T_NUMET10 || type == T_NUMET10C ? 11 : 3;
    int ok = new_kind(s, t, n) != NULL;
    for (int i = 0; ok && i < n; ++i) {
        unsigned set = k_type[t].set, f = (unsigned)i;
        const uint8_t *map = NULL;
        switch (type) {
        case T_SUJI10: case T_SUJI10H: map = k_pump_suji; break;
        case T_PIPU10: map = k_pump_pipu; break;
        case T_LOB10: case T_LOB10B: map = k_pump_lob; break;
        case T_NUMET10: case T_NUMET10C: map = i > 8 ? k_pump_slime : k_pump_numet; break;
        case T_WFALL10: f = i ? 59u + f : 21; break;
        default:                                         /* 0-7: body 0-3 x 2 + fan 0-1 (MM10's second object); 8-17: the bubble's */
            map = i < 8 ? k_pump_arapop : k_pump_bubble;
            if (i < 8) f = (h ? 6u : 0u) + (f >> 1); else { set = 0x0F; f -= 8; }
        }
        s_map10 = map;
        if (set != k_type[t].set) { uint32_t n10; const uint8_t *f10 = part(F_FNT, set, &n10); s_pal = f10 ? f10 + 20 + be16(f10 + 4) * 8u : NULL; }   /* (the bubble) */
        ok = make_frame(set, f, frame_dy(t, (unsigned)i), k_type[t].row, ids, nid);
        if (ok && ara && i < 8) {
            ok = make_frame(set, (h ? 10u : 4u) + (i & 1), 0, k_type[t].row, ids, nid);
            if (ok) { --s_nf; s_frame[s_nf - 1].n = (uint8_t)(s_frame[s_nf - 1].n + s_frame[s_nf].n); }   /* (their sprites follow each other) */
        }
        s_map10 = s_pal = NULL;
    }
    return ok;
}

/* a shot in the w x h box of an object that must not hurt Mega Man (MM6's shootable classes all do, with 0 damage too). A
 * buster shot is used up; another weapon's object counts once in 8 frames */
static int shot10(const Obj *o, int w, int h)
{
    for (int s = 1; s <= 7; ++s) {
        const int t = R(O_TYPE + s), buster = s <= 3 && t >= 0x09 && t <= 0x0F;
        if (!t || abs(px(en_get_x(s)) - px(o->x)) > w / 2 + 4 || abs(px(en_get_y(s)) - px(o->y)) > h / 2 + 4) continue;
        if (!buster) { if (R(0xF3) & 7) continue; } else { W(O_TYPE + s, 0); W(O_INDEX + s, 0xFF); W(O_HP + s, 0xFF); }
        return 1;
    }
    return 0;
}
/* the collision word of the block at x, y (page coordinates) */
static int attr10(int stage, int x, int y)
{
    return y < 0 || y > 255 || x < 0 ? 0 : mm6x9_cell(mm6x_x9_stage(stage), x >> 8, x >> 4 & 15, y >> 4, NULL, NULL);
}
/* the current there (Pump Man's deep water): x speed 1 / -1 / 0 */
static int flow10(int stage, int x, int y)
{
    const int a = attr10(stage, x, y);
    return a < 0 || !(a & 0x8000) ? 0 : (a & 15) == 6 ? 1 : (a & 15) == 7 ? -1 : 0;
}

/* Bouncing ball (SU-JI 01020500 up and down / 01020501 left and right; class $802F0F78, set 9). It goes at $200 a frame
 * between two walls; at each it rests $60 frames (motion 2: frame 1 for 7 ticks, then 2; the last 8 frames motion 3: 1, 0).
 * It starts with a rest and then goes towards Mega Man.
 * aux: goes down / right; timer: rest frames left. */
enum { SUJI_INIT, SUJI_REST, SUJI_GO };
/* how far it is from x, y out of the wall that way; 0: no wall there, or none of the room is free that way ($8005DCB4: after 16 cells it gives
 * up. Wily 4's balls at the right wall lie in it, and rock follows; F9 report 177625: they went in deeper and stayed there) */
static int suji_out(const Obj *o, int x, int y, int dx, int dy)
{
    int n = 0;
    while (wall(o, x + n * dx, y + n * dy)) {
        ++n;
        if ((x + n * dx) >> 8 != x >> 8 || y + n * dy < 0 || y + n * dy >= 240) return 0;
    }
    return n;
}
static void ai_suji10(Obj *o)
{
    const int h = o->kd->type == T_SUJI10H;
    int x, y; en_player_pos(&x, &y);
    if (o->phase == SUJI_INIT) {
        /* out of the walls ($80097880): to the right from 4 px left of it, to the left from 4 px right of it, up from 7 px under it, down from 7 over it */
        o->x += suji_out(o, px(o->x) - 4, px(o->y), 1, 0) * 256;
        o->x -= suji_out(o, px(o->x) + 4, px(o->y), -1, 0) * 256;
        o->y -= suji_out(o, px(o->x), px(o->y) + 7, 0, -1) * 256;
        o->y += suji_out(o, px(o->x), px(o->y) - 7, 0, 1) * 256;
        o->aux = h ? x > px(o->x) : y > px(o->y);
        o->phase = SUJI_REST; o->timer = 0x60; o->right = 0;
    }
    box(o, 1, 4, 16, 16);
    if (en_take_hits(o) == 2) return;
    if (o->phase == SUJI_REST) {
        const int t = 0x60 - o->timer;
        en_hold(o, o->timer <= 1 ? 0 : o->timer <= 8 || t < 7 ? 1 : 2);
        if (!--o->timer) o->phase = SUJI_GO;
        return;
    }
    en_hold(o, 0);
    int32_t *p = h ? &o->x : &o->y;
    *p += o->aux ? 0x200 : -0x200;
    const int e = px(*p) + (o->aux ? 7 : -8);
    if (h ? wall(o, e, px(o->y) - 7) || wall(o, e, px(o->y) + 6) : wall(o, px(o->x) - 7, e) || wall(o, px(o->x) + 6, e)) {
        *p = (int32_t)(o->aux ? (e & ~15) - 8 : (e | 15) + 9) * 256;
        o->aux = !o->aux; o->phase = SUJI_REST; o->timer = 0x60;
    }
}

/* Pipe robot (PIPU 01020800; class $802F1460, set $D). It comes in from above, at Mega Man's x or 20 px beside it, flies to
 * its place in the pipe wall in a curve (it slows by 3 / 256 a frame both ways down to nothing there), turned away from
 * where it goes, docks after 10 frames, and every $60 frames shoots a pellet: 8 frames after the start of motion 5
 * (frames 11 12 13, 4 6 6 ticks), from 8 px ahead and 4 px down, up at $200 and down again (+$20 a frame), timed to land on
 * Mega Man 32-80 px away.
 * phase: PP_*; aux: its placement; timer: the motion's tick. */
enum { PP_INIT, PP_FLY, PP_DOCK, PP_WAIT, PP_SHOOT, PP_AFTER, PP_PELLET = 0x80, PP_PELLET2 };
/* the part at stage x, screen y is a docked pipe robot's: it closes the pipe's gap, in front of the water there (mm6x9_front) */
int mm6_e10_plug(int x, int y)
{
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s)
        if (R(O_TYPE + s) && en_slot_kind(s) == T_PIPU10 && R(O_PHASE + s) < PP_PELLET && R(O_PHASE + s) > PP_FLY
            && abs(x + 4 - px(en_get_x(s))) < 18 && abs(y + 4 - px(en_get_y(s))) < 20) return 1;
    return 0;
}
static void ai_pipu10(Obj *o)
{
    int x, y; en_player_pos(&x, &y);
    if (o->phase >= PP_PELLET) {
        if (o->phase == PP_PELLET) {
            int d = (x - px(o->x)) * (o->right ? 1 : -1), t = 0;
            const int32_t top = o->y - 16 * 256, drop = (int32_t)y * 256 - top;
            d = d < 32 ? 32 : d > 80 ? 80 : d;
            if (drop > 0) t = (int)isqrt((uint32_t)drop / 16); else d /= 2;
            o->vx = (int16_t)(d * 256 / (16 + t)) * (o->right ? 1 : -1); o->vy = -0x200;
            o->hp = 1; o->phase = PP_PELLET2; o->timer = 0;
        }
        shot_box(o, 3, 10, 10);                           /* ($803031D0: weapons pass through it) */
        en_hold(o, 14 + (o->timer >> 3 & 1)); ++o->timer;
        o->x += o->vx; o->y += o->vy;
        o->vy = o->vy + 0x20 > 0x700 ? 0x700 : o->vy + 0x20;
        if (px(o->y) >= 0 && wall(o, px(o->x), px(o->y))) o->fate = 5;
        return;
    }
    if (o->phase == PP_INIT) {
        const int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        W(O_INBOX + o->slot, 0); o->cls = 0; o->hidden = 1; en_hold(o, 0);
        if (!en_player_placed() || !pl_alive()) return;  /* (hidden till he is in play) */
        o->hidden = 0;
        o->aux = (uint8_t)i;
        const int hx = px(o->x), hy = px(o->y), sx = x + (rnd(o) % 3 - 1) * 20;
        const int v = (int)isqrt((uint32_t)hy * 256 * 6), dx = hx - sx;
        o->y = 0; o->x = (int32_t)sx * 256;
        o->vy = (int16_t)v; o->vx = (int16_t)(v ? dx * 256 * 3 / v : 0);
        o->right = dx <= 0;
        o->phase = PP_FLY; o->timer = 0;
    }
    const Mm2Obj *b = place_of(o, o->aux);
    if (o->phase == PP_FLY) {
        static const uint8_t f[8] = {0, 5, 6, 7, 8, 9, 8, 10};
        box(o, 1, 4, 18, 30);
        if (en_take_hits(o) == 2) return;
        en_hold(o, f[o->timer / 5]); o->timer = (o->timer + 1) % 40;
        o->x += o->vx; o->y += o->vy; o->vy -= 3;
        if (o->vy <= 0 || px(o->y) >= b->y) {
            o->x = (b->screen << 8 | b->x) * 256; o->y = b->y * 256; o->vx = o->vy = 0;
            o->phase = PP_DOCK; o->timer = 10; en_hold(o, 0);
        }
        return;
    }
    box(o, 1, 4, 20, 34);
    if (en_take_hits(o) == 2) return;
    switch (o->phase) {
    case PP_DOCK:
        en_hold(o, 0);
        if (--o->timer) break;
        SND10(SE10_PUMP_PIPU); o->phase = PP_WAIT; o->timer = 0x60;
        break;
    case PP_WAIT:
        en_hold(o, 1);
        if (!--o->timer) o->phase = PP_SHOOT;
        break;
    default:
        en_hold(o, o->timer < 4 ? 11 : o->timer < 10 ? 12 : o->timer < 16 ? 13 : o->timer < 20 ? 11 : 1);
        if (o->timer == 8) {
            child(o, px(o->x) + (o->right ? 8 : -8), px(o->y) + 4, o->right, PP_PELLET);
            SFX10(SE10_PUMP_PIPU_SHOT, SE9_CANNON, 0x27);
        }
        if (++o->timer >= 20) { o->phase = PP_WAIT; o->timer = 0x60; }
        break;
    }
}

/* Slime Met (NUMET 01020C00 on a floor / 01020C01 under a ceiling; class $802F41F0, set $15). It waits 20 frames and
 * walks 32 px and a bit (from $20 a frame x $108/256 up to $80, the last 12 px x $FD/256 down to $20), turning at walls,
 * edges and 64 px from its placement. When Mega Man is within 24 px or has a shot flying between himself and it, it hides for
 * $40 frames (all shots bounce), then opens towards him for 10 + $28 frames and throws three slimes at $200: ahead and
 * 45 degrees up and down.
 * A slime flies through everything for 300 frames, hurts nobody, and sticks to Mega Man's feet: for 300 frames the
 * floor is ice to him (his flag +$125, $80072980: his speed changes by 5 / 256 a frame). A slide throws it off.
 * phase NU_*; timer: the state's frames; aux: placement + 1; vx: walking speed (hidden: the shake's tick); vy: the walk's start.
 * Slime: timer / aux: its frames, low and high; vx, vy its speed, stuck: its place on him. */
enum { NU_INIT, NU_WAIT, NU_WALK, NU_HIDE, NU_OPEN, NU_TURN, NU_SLIME = 0x80, NU_FLY = 0x90, NU_STUCK };
enum { SR_SPLASH, SR_BUBBLE, SR_SLIP, SR_VX, SR_VXF, SR_PX, SR_PXF, SR_PPAGE };   /* our bytes of the stage RAM */
static int numet_shot(const Obj *o)
{
    const int x = px(en_get_x(0)), n = px(o->x);
    for (int s = 1; s <= 3; ++s) {
        const int sx = px(en_get_x(s));
        if (R(O_TYPE + s) && ((sx > x && sx < n + 10) || (sx < x && sx > n - 10))) return 1;
    }
    return 0;
}
static int numet_wall(const Obj *o, int up) { return wall(o, px(o->x) + (o->right ? 10 : -10), up ? px(o->y) - 4 : feet(o) - 1); }
static int numet_edge(const Obj *o, int up) { return !wall(o, px(o->x) + (o->right ? 10 : -10), up ? px(o->y) - 8 : feet(o) + 1); }
static void ai_numet10(Obj *o)
{
    const int up = o->kd->type == T_NUMET10C;
    int x, y; en_player_pos(&x, &y);
    if (o->phase >= NU_SLIME) {
        if (o->phase < NU_FLY) {
            const int a = o->phase & 3;
            o->vx = (int16_t)((a ? 0x16A : 0x200) * (o->right ? 1 : -1)); o->vy = a == 1 ? -0x16A : a == 2 ? 0x16A : 0;
            o->phase = NU_FLY; o->timer = 0; o->aux = 0; o->hp = 1;
        }
        const int t = o->aux << 8 | o->timer;
        if (t >= 300) { o->fate = 2; return; }
        o->timer = (uint8_t)(t + 1); o->aux = (uint8_t)((t + 1) >> 8);
        o->hidden = t >= 240 && (t & 1);
        en_hold(o, 9 + (t >> 3 & 1));
        if (o->phase == NU_FLY) {
            W(O_INBOX + o->slot, 0); o->cls = 0;
            if (shot10(o, 9, 7)) { o->fate = 5; return; }
            o->x += o->vx; o->y += o->vy;
            if (!touches_player(o, 8, 6)) return;
            static const int8_t at[3][2] = {{-4, 0}, {0, 2}, {4, 0}};
            const int i = rnd(o) % 3;
            o->phase = NU_STUCK; o->vx = at[i][0]; o->vy = at[i][1]; o->timer = 0; o->aux = 0;
        }
        W(O_INBOX + o->slot, 0); o->cls = 0;
        if (!pl_alive() || R(0x94) == 3) { o->fate = 2; return; }   /* (3: he slides) */
        o->x = (int32_t)(x + o->vx) * 256; o->y = (int32_t)(y + HEAD + o->vy) * 256;
        mm6_coop_bytes(sram() + SR_SLIP, SR_PPAGE - SR_SLIP + 1);
        sram()[SR_SLIP] = 2;
        mm6_coop_bytes(sram() + SR_SLIP, SR_PPAGE - SR_SLIP + 1);
        return;
    }
    if (o->phase == NU_INIT) {
        o->aux = (uint8_t)(placed(o) + 1); o->up = (uint8_t)up;
        if (up) {                                        /* up to the ceiling over it, 2 px below ($800A55C0, $8005E1C4): Enker's two hung in the air (F9 192323, 192330) */
            int c = px(o->y);
            while (c >= 0 && !wall(o, px(o->x), c)) c = (c & ~15) - 1;
            if (c >= 0) { while (wall(o, px(o->x), c)) c = (c | 15) + 1; o->y = ((c & ~15) + 7) * 256; } else o->y += 5 * 256;
        } else settle(o);
        en_face_player(o);
        o->phase = NU_WAIT; o->timer = 20;
    }
    o->up = (uint8_t)up;
    const int home = o->aux ? place_of(o, o->aux - 1)->screen << 8 | place_of(o, o->aux - 1)->x : px(o->x), far = abs(px(o->x) - home) > 64, back = home > px(o->x);
    if (o->phase == NU_HIDE) {
        box(o, 6, 2, 16, 10);
        if (R(O_INBOX + o->slot)) o->vx = 1;
        en_take_hits(o);
        static const uint8_t shake[7][2] = {{3, 3}, {2, 3}, {1, 3}, {0, 4}, {1, 4}, {0, 5}, {1, 5}};   /* (motion 6: a shot bounced) */
        int f = o->timer > 60 ? 8 : 0;
        if (o->vx) {
            int i = 0, t = o->vx - 1;
            while (i < 7 && t >= shake[i][1]) t -= shake[i++][1];
            if (i < 7) { f = shake[i][0]; ++o->vx; } else o->vx = 0;
        }
        en_hold(o, f);
        if (numet_shot(o)) { if (o->timer < 60) o->timer = 60; return; }
        if (--o->timer) return;
        o->phase = NU_OPEN; o->timer = 0; en_face_player(o);
        return;
    }
    box(o, 1, 2, 18, 14);
    if (en_take_hits(o) == 2) return;
    if (o->phase != NU_OPEN && (abs(x - px(o->x)) < 24 || numet_shot(o))) { o->phase = NU_HIDE; o->timer = 0x40; o->vx = 0; return; }
    switch (o->phase) {
    case NU_WAIT:
        en_hold(o, 7);
        if (far) o->right = (uint8_t)back;
        if (--o->timer) break;
        o->phase = NU_WALK; o->vx = o->right ? 0x20 : -0x20; o->vy = (int16_t)px(o->x);
        break;
    case NU_WALK: {
        const int t = o->timer; o->timer = (uint8_t)((t + 1) % 34);
        en_hold(o, t < 9 ? 7 : t < 18 ? 4 : t < 25 ? 5 : 4);
        o->x += o->vx;
        const int gone = abs(px(o->x) - (uint16_t)o->vy);
        int v = abs(o->vx);
        if (gone <= 20) { v = v * 0x108 / 256; if (v > 0x80) v = 0x80; } else { v = v * 0xFD / 256; if (v < 0x20) v = 0x20; }
        o->vx = (int16_t)(o->right ? v : -v);
        if (numet_wall(o, up) || numet_edge(o, up)) { o->x -= o->vx; o->phase = NU_TURN; o->timer = 0; }
        else if (gone > 32) { o->phase = NU_WAIT; o->timer = 20; }
        break; }
    case NU_TURN:                                        /* ($800A6794: motion 4) */
        en_hold(o, o->timer < 4 ? 6 : 5);
        if (!o->timer && !far && !numet_wall(o, up) && !numet_edge(o, up)) { o->phase = NU_WAIT; o->timer = 20; break; }
        if (++o->timer < 20) break;
        o->right = !o->right; o->phase = NU_WAIT; o->timer = 20;
        break;
    default:                                             /* NU_OPEN */
        en_hold(o, 4);
        if (++o->timer == 10) {
            for (int i = 0; i < 3; ++i) child(o, px(o->x) + (o->right ? 8 : -8), up ? px(o->y) + 3 : feet(o) - 8, o->right, NU_SLIME | i);
            SFX10(SE10_PUMP_NUMET, 0x3D, 0x27);
        }
        if (o->timer == 10 + 0x28) { o->phase = NU_WAIT; o->timer = 20; }
        break;
    }
}

/* Shrimp (LOBSTER 01022300, parameter 1 brown / 2 blue; class $80304C58, set $46). It darts towards Mega Man at $380 a
 * frame, slowing down to nothing in 22, 36 or 44 frames (from 40 / 64 / 80 px; the last only from afar or from below),
 * then sinks (+4 a frame) for 32, 64 or 80 frames. Hit while it darts, it is thrown up and away at $200 (motion 0,
 * after 10 frames 1) for 16 frames and slows in 16 more, and sinks $40. In a dart or that jump it does not leave the
 * water: with none 16 px above it its rise stops. The current takes it along ($80).
 * phase LO_*; timer: the state's frames; aux: the dart's angle; vx, vy: its speed now. */
enum { LO_INIT, LO_DART0, LO_DART1, LO_DART2, LO_SINK, LO_HOP };
static void ai_lob10(Obj *o)
{
    static const uint8_t dur[3] = {22, 36, 44}, rest[3] = {0x20, 0x40, 0x50};
    int x, y, dart = 0; en_player_pos(&x, &y);
    box(o, 1, 3, 17, 23);
    if (o->phase == LO_INIT) {
        W(O_INBOX + o->slot, 0); en_hold(o, 0);
        if (!en_player_placed() || !pl_alive()) return;
        o->phase = LO_SINK; o->timer = 0; o->vx = o->vy = 0;
    }
    const int was = o->hp, r = en_take_hits(o);
    if (r == 2) return;
    if (o->hp < was && o->phase >= LO_DART0 && o->phase <= LO_DART2) {
        o->phase = LO_HOP; o->timer = 0; o->aux = x < px(o->x);
        o->vx = o->aux ? 0xDA : -0xDA; o->vy = -0x1CE;
    }
    if (o->phase == LO_SINK && !o->timer) {              /* the next dart ($800EB96C) */
        const int dx = x - px(o->x), dy = y - px(o->y);
        const int i = dx * dx + dy * dy > 96 * 96 || dy >= 0 ? 1 + (rnd(o) & 1) : rnd(o) % 3, l = (int)isqrt((uint32_t)(dx * dx + dy * dy));
        o->phase = (uint8_t)(LO_DART0 + i); o->timer = 0; o->right = dx > 0;
        /* the angle, by its sine: the table's quarter turn searched */
        int a = 0;
        while (l && a < 64 && sin256(a << 8) * l < abs(dy) * 256) ++a;
        o->aux = (uint8_t)(dy < 0 ? (dx < 0 ? 128 + a : 256 - a) : dx < 0 ? 128 - a : a);
        o->vx = (int16_t)(0x380 * sin256((o->aux << 8) + 0x4000) / 256); o->vy = (int16_t)(0x380 * sin256(o->aux << 8) / 256);
    }
    const int t = o->timer;
    if (o->phase >= LO_DART0 && o->phase <= LO_DART2) {
        const int n = dur[o->phase - LO_DART0];
        dart = t < 16 ? t : -1;
        o->x += o->vx; o->y += o->vy;
        o->vx -= 0x380 * sin256((o->aux << 8) + 0x4000) / 256 / n; o->vy -= 0x380 * sin256(o->aux << 8) / 256 / n;
        if (++o->timer > n) { o->phase = LO_SINK; o->timer = rest[rnd(o) % 3]; o->vx = o->vy = 0; }
    } else if (o->phase == LO_HOP) {
        dart = t < 10 ? -1 : t - 10;
        if (t == 10) o->right = o->aux;
        o->x += o->vx; o->y += o->vy;
        if (t >= 16) { o->vx -= o->aux ? 0xDA / 16 : -(0xDA / 16); o->vy += 0x1CE / 16; }
        if (++o->timer > 32) { o->phase = LO_SINK; o->timer = 0x40; o->vx = o->vy = 0; }
    } else {
        dart = -1;
        o->y += o->vy; o->vy += 4;
        --o->timer;
    }
    if (dart < 0) en_hold(o, (R(0xF3) + o->slot * 3) / 10 & 1);
    else en_hold(o, dart < 16 ? (dart & 4 ? 2 : 3) : dart < 20 ? 4 : 5);
    if (px(o->y) < 4) o->y = 4 * 256;                    /* (above the picture MM6's objects are gone) */
    if (attr10(o->stage, px(o->x), px(o->y) - 16) & 0x8000) o->x += 0x80 * flow10(o->stage, px(o->x), px(o->y));
    else if (o->phase != LO_SINK) o->vy = 0;
}

/* Bubble machine (ARAPOP 01050100 upwards / 10050101 to the left; class $802F0E20, set $10; the bubble: set $F). Harmless
 * itself; its picture goes 0 1 2 3 3 0 3 0 3 (120, 24 x 4, 8 x 3, 16 frames) and with the fifth it lets out a bubble,
 * which grows for 26 frames and then rises at $C0 a frame, swaying 5 px (128 frames a period), with the current ($100).
 * Mega Man is drawn into it (a quarter of the way a frame) and carried until it bursts: at a wall, 16 px beside spikes, or
 * by shots (HP 12; any one when he is not in it).
 * phase: AR_*; aux: the picture / the sway's angle; timer. */
enum { AR_INIT, AR_RUN, AR_GROW = 0x80, AR_FREE, AR_DRAW, AR_HOLD, AR_BURST };
static int arapop_holds(void)
{
    for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) {
        const int k = en_slot_kind(s);
        if ((k == T_ARAPOP10 || k == T_ARAPOP10H) && (R(O_PHASE + s) == AR_DRAW || R(O_PHASE + s) == AR_HOLD)) return 1;
    }
    return 0;
}
static void ai_arapop10(Obj *o)
{
    const int h = o->kd->type == T_ARAPOP10H;
    o->right = 0;
    if (o->phase < AR_GROW) {
        static const uint8_t pic[9] = {0, 1, 2, 3, 3, 0, 3, 0, 3}, wait_[9] = {0x78, 24, 24, 24, 24, 8, 8, 8, 16};
        W(O_INBOX + o->slot, 0); o->cls = 0;
        if (o->phase == AR_INIT) { o->y += 8 * 256; if (h) o->x -= 8 * 256; o->phase = AR_RUN; o->aux = 0; o->timer = wait_[0]; }
        if (!o->timer) {
            o->aux = (o->aux + 1) % 9; o->timer = wait_[o->aux];
            if (o->aux == 4) { child(o, px(o->x) - (h ? 2 : 0), px(o->y) - (h ? 0 : 2), 0, AR_GROW); SND10(SE10_PUMP_BUBBLE); }
        } else --o->timer;
        en_hold(o, pic[o->aux] * 2 + (R(0xF3) / 12 & 1));
        int bubbles = 0;                                 /* two machines and two bubbles are more than 64 sprites: the machines take turns */
        for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) bubbles |= en_slot_kind(s) == o->kd->type && R(O_PHASE + s) >= AR_GROW;
        o->hidden = bubbles && ((R(0xF3) ^ o->slot) & 1);
        return;
    }
    const int t = o->timer++;
    if (o->phase == AR_BURST) {
        W(O_INBOX + o->slot, 0); o->cls = 0; en_hold(o, 17);
        if (t >= 6) o->fate = 2;
        return;
    }
    if (o->phase == AR_GROW) {
        W(O_INBOX + o->slot, 0); o->cls = 0;
        en_hold(o, 8 + (h ? 6 : 3) + (t < 6 ? 0 : t < 16 ? 1 : 2));
        if (t < 26) return;
        if (h) o->x -= 19 * 256; else o->y -= 19 * 256;
        o->phase = AR_FREE; o->timer = 0; o->hp = 6; o->aux = (uint8_t)rnd(o);
        return;
    }
    int x, y; en_player_pos(&x, &y);
    int pop = R(0x58) != 0;
    const int in = o->phase == AR_DRAW || o->phase == AR_HOLD;
    W(O_INBOX + o->slot, 0); o->cls = 0;
    if (shot10(o, 40, 34)) {
        if (abs(x - px(o->x)) > 20 || abs(y - px(o->y)) > 18 || !--o->hp) pop = 1;
        else SFX10(SE10_HIT, SE9_HIT, 0x35);
    }
    /* on its way */
    const int a = o->aux; o->aux = (uint8_t)(a - 2);
    o->x += 0x100 * flow10(o->stage, px(o->x), px(o->y)) + (sin256((uint8_t)(a - 2) << 8) - sin256(a << 8)) * 5;
    o->y -= 0xC0;
    const int bx = px(o->x), by = px(o->y);
    if (wall(o, bx - 8, by - 10) || wall(o, bx + 7, by - 10)) pop = 1;
    if (((attr10(o->stage, bx - 16, by - 10) | attr10(o->stage, bx + 16, by - 10)) & 0x800)) pop = 1;
    if (pop) { o->phase = AR_BURST; o->timer = 0; en_hold(o, 17); return; }
    if (o->phase == AR_DRAW) {
        en_hold(o, 8 + (t / 3 & 1 ? (t / 3 & 2 ? 2 : 1) : 0));
        if (t >= 24) o->timer = 0;
    } else { const int c = t % 49; en_hold(o, 8 + (c < 13 ? 0 : c < 26 ? 1 : c < 39 ? 0 : 2)); if (t >= 195) o->timer = 0; }
    if (!pl_alive()) { if (in) o->phase = AR_FREE; return; }
    if (o->phase == AR_FREE && touches_player(o, 14, 14) && !arapop_holds()) { o->phase = AR_DRAW; o->timer = 0; }
    if (o->phase != AR_DRAW && o->phase != AR_HOLD) return;
    mm6_coop_keep();
    int32_t nx = o->x, ny = o->y - 4 * 256;              /* (his feet 8 px below its middle) */
    if (o->phase == AR_DRAW) {
        nx = en_get_x(0) + (nx - en_get_x(0)) / 4; ny = en_get_y(0) + (ny - en_get_y(0)) / 4;
        if (abs(nx - o->x) < 0x600 && abs(ny - (o->y - 4 * 256)) < 0x600) { o->phase = AR_HOLD; o->timer = 0; }
    }
    W(O_XPAGE, (uint8_t)(nx >> 16)); W(O_X, (uint8_t)(nx >> 8)); W(O_XSUB, (uint8_t)nx);
    W(O_YPAGE, (uint8_t)(ny >> 16)); W(O_Y, (uint8_t)(ny >> 8)); W(O_YSUB, (uint8_t)ny);
    W(O_VX, 0); W(O_VXSUB, 0);
}

/* The splash on Mega Man in a waterfall (WATER_FALL 10050300, class $802F3438) and the bubbles of the current (BUBLE
 * 01041C00-03, class $80313BE0): pictures only; tick_pump lets them out. The placed one goes at once.
 * phase 1 the splash (frames 1, 2; 6 ticks each), 2 a bubble to the right, 3 to the left: $100 across and up. */
static void ai_wfall10(Obj *o)
{
    W(O_INBOX + o->slot, 0); o->cls = 0; o->right = 0;
    if (!o->phase) { o->fate = 2; return; }
    if (o->phase == 1) {
        int x, y; en_player_pos(&x, &y);
        if (!sram()[SR_SPLASH]) { o->fate = 2; return; }
        o->x = (int32_t)x * 256; o->y = (int32_t)(y + HEAD) * 256;
        if (!o->timer) SND10(SE10_PUMP_FALL);
        en_hold(o, 1 + o->timer / 6);
        o->timer = (uint8_t)((o->timer + 1) % 12);
        return;
    }
    en_hold(o, 0);
    const int a = o->timer; o->timer = (uint8_t)(a + 16);
    o->x += (o->phase == 2 ? 0x100 : -0x100) + (sin256((uint8_t)(a + 16) << 8) - sin256(a << 8)) * 0xBF / 256; o->y -= 0x100;
    if (R(0x58) || en_offscreen(o)) o->fate = 2;
}
/* Sprite row 3 is the slimes' (black, magenta, white) while no other kind that wants it is there. (Left alone unless it is
 * black or shows one of these kinds' colours: fades) */
static void pump_slime_row(void)
{
    static const uint8_t kinds[5][2] = {{T_PIPU10, 3}, {T_LOB10B, 3}, {T_ARAPOP10, 0}, {T_ARAPOP10H, 0}, {T_NUMET10, 2}};
    int here = -1, known = R(0x037D) == 0x0F && R(0x037E) == 0x0F && R(0x037F) == 0x0F;
    uint8_t want[3] = {0};
    for (int i = 0; i < 5; ++i) {
        int t = 0, n = 0;
        uint8_t c[3];
        while (k_type[t].type != kinds[i][0]) ++t;
        if (!set_colours(t, kinds[i][1], c)) return;
        for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) n |= en_slot_kind(s) == kinds[i][0] || (i == 4 && en_slot_kind(s) == T_NUMET10C);
        known |= R(0x037D) == c[0] && R(0x037E) == c[1] && R(0x037F) == c[2];
        if (n && here < 0) { here = i; memcpy(want, c, 3); }
    }
    if (here < 0 || !known || (R(0x037D) == want[0] && R(0x037E) == want[1] && R(0x037F) == want[2])) return;
    for (int i = 0; i < 3; ++i) W(0x037D + i, want[i]);
    W(0x46, 1);
}
/* once a frame in Pump Man's stage: the current (WIND_ADJUST 10050400, run $800A2BD4) carries Mega Man $80 a frame, a
 * waterfall (run $800A2810) adds $40 a frame to his fall, slime makes the floor ice */
static int pump_water(int k, int *wet)                   /* the slime, the current and the waterfall on this player; the current */
{
    uint8_t *m = sram();
    int x, y; en_player_pos(&x, &y);
    const int state = R(0x94), air = state > 3 && state != 4, a = attr10(k, x, y + HEAD - 16);
    /* the slime, on his own steps only */
    const int32_t at = en_get_x(0), was = (int32_t)((uint32_t)m[SR_PPAGE] << 16 | (uint32_t)m[SR_PX] << 8 | m[SR_PXF]);
    int step = (int)(at - was), v = (int16_t)(m[SR_VX] << 8 | m[SR_VXF]);
    if (m[SR_SLIP] && --m[SR_SLIP] && state < 3 && !mm6_controls_hurt() && abs(step) < 0x400) {
        v += step > v + 5 ? 5 : step < v - 5 ? -5 : step - v;
        en_push_player(k, v - step);
        if (v != step && en_get_x(0) == at) v = step;    /* a wall */
    } else v = abs(step) < 0x400 ? step : 0;
    m[SR_VX] = (uint8_t)(v >> 8); m[SR_VXF] = (uint8_t)v;
    const int fl = flow10(k, x, y + HEAD - 11);
    if (fl && state != 4 && state != 5) en_push_player(k, 0x80 * fl);   /* (4, 5: on a ladder, climbing over its top: pushed off it, he fell; issue 104) */
    m[SR_PPAGE] = R(O_XPAGE); m[SR_PX] = R(O_X); m[SR_PXF] = R(O_XSUB);
    /* the waterfall */
    if (a > 0 && a & 0x200) {
        if (air && (R(O_VX) || R(O_VXSUB))) {            /* not once the floor has stopped him: MM6 looks a frame later whether he has stopped
                                                          * (38:$8146), and he would never land, nor jump again (issue 104; Toad Man's rain: 64) */
            int vy = (int16_t)(R(O_VX) << 8 | R(O_VXSUB)) + 0x40;
            if (vy > 0x700) vy = 0x700;
            W(O_VX, (uint8_t)(vy >> 8)); W(O_VXSUB, (uint8_t)vy);
        }
        *wet = 1;
        if (!m[SR_SPLASH]) { const int s = en_spawn(k, T_WFALL10, x, y, 0); if (s >= 0) { W(O_PHASE + s, 1); m[SR_SPLASH] = 1; } }
    }
    return fl;
}
static void tick_pump(int k)
{
    uint8_t *m = sram();
    int fl = 0, wet = 0;
    if (!pl_alive() || en_room_scroll() || R(O_YPAGE)) { m[SR_SPLASH] = m[SR_SLIP] = 0; return; }
    pump_slime_row();
    MM6_EACH_PLAYER {
        mm6_coop_bytes(m + SR_SLIP, SR_PPAGE - SR_SLIP + 1);
        const int f = R(O_YPAGE) ? 0 : pump_water(k, &wet);
        if (!fl) fl = f;
        mm6_coop_bytes(m + SR_SLIP, SR_PPAGE - SR_SLIP + 1);
    }
    if (!wet) m[SR_SPLASH] = 0;
    /* bubbles: every 60-119 frames, from the side the water comes from or from below; at most 3 (MM10: 8) */
    if (!fl) return;
    if (m[SR_BUBBLE]) { --m[SR_BUBBLE]; return; }
    const int q = R(0xE1) ^ R(0xF3), cam = R(0x57) << 8 | R(0x56);
    m[SR_BUBBLE] = (uint8_t)(60 + q % 60);
    if (en_count(k, T_WFALL10) >= 3) return;
    const int s = R(0xE3) & 1 ? en_spawn(k, T_WFALL10, cam + (fl > 0 ? 6 : 249), 16 + q % 220, 0) : en_spawn(k, T_WFALL10, cam + 6 + q * 240 / 256, 236, 0);
    if (s >= 0) W(O_PHASE + s, fl > 0 ? 2 : 3);
}
#endif
