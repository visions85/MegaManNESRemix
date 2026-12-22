/* [MM10] Solar Man's stage: its enemies and gimmicks (read by mm6_enemies9x.c, a section at a time: mm6_e10_all.h).
 * Offsets and numbers are MM10's (US DOL); Normal's where they depend on the difficulty. Its breakable block is ai_cblock10's. */
#ifdef E10_ENUM
       T_MISSILE10, T_SUN10, T_SEPAR10, T_VENT10,
#endif
#ifdef E10_MAPS
    /* the launcher on a wall is drawn round the wall, the object is 5 px off it */
    {T_MISSILE10, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 14, 15}, 0}, {T_MISSILE10, 4, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 14, 15}, 5},
    {T_MISSILE10, 8, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 14, 15}, 0}, {T_MISSILE10, 9, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 14, 15}, 5},
    {T_MISSILE10, 10, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 14, 15}, 0},
    {T_SUN10, 0, {0, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 9, 2, 11, 10}},
    {T_SUN10, 7, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 3, 3}},      /* (its beam: white and MM6's skin) */
    {T_VENT10, 0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 11, 0, 0, 0, 0}},     /* (the fire in the vents alone: the rest is in the map) */
    {T_VENT10, 12, {0, 0, 0, 0, 0, 0, 0, 0, 0, 9, 10, 11, 0, 0, 0, 0}},
    /* Solar Man's waves (mm6_b10_solar.h): the object is the middle of their box, behind the picture's origin */
    {T_BLAZE10, 6, {0, 1, 2, 3}, -2}, {T_BLAZE10, 8, {0, 1, 2, 3}, -5}, {T_BLAZE10, 10, {0, 1, 2, 3}, -4},
#endif
#ifdef E10_ROWS
    {M10(0x01021400u), T_MISSILE10, 16, 14, 0x32, "MM10 missile launcher", 2, 3, -7, {0, 0, 0, 2 | OWN}, 0xFEF0, 0, -1, 0, 1},   /* (01021400-3: type_of) */
    {M10(0x01021a06u), T_SUN10, 10, 33, 0x3B, "MM10 sunflower", 4, 3, -15, {1, 0, 3 | OWN, 0}, 0x180, 0, -1, 0},                /* (6, 7) */
    {M10(0x01021b00u), T_SEPAR10, 15, 15, 0x3C, "MM10 separating robot", 1, 3, 0, {0, 0, 0, 2 | OWN}, 0, 0, -1, 0, 1},           /* (0, 1) */
    {M10(0x01050b00u), T_VENT10, 15, 15, 0x2A, "MM10 flame vents", 3, 4, 0, {0, 0, 3 | OWN, 0}, 0, 0, -1, 0},                     /* (0-6) */
#endif
#ifdef E10_CASES
    case T_MISSILE10: return ai_missile10;
    case T_SUN10: return ai_sun10;
    case T_SEPAR10: return ai_separ10;
    case T_VENT10: return ai_vent10;
#endif
#ifdef E10_TICK                                          /* case 7: tick_solar(k); break; */
#endif
#ifdef E10_CODE
/* Missile launcher (FOLLOW_MISSILE 01021400 on the ceiling, 1 on the floor, 2 / 3 on the left / right wall; class $802F8F00: init
 * $800CF7E8, set $32). It crawls to and fro at $180, up to 40 px from its place, turning after 30 frames' rest at the end of
 * its surface, at a wall or there. Every 180 frames it stops for 20 and launches a missile straight off the surface (motion 1:
 * frames 8, 3; 3 ticks), 20 frames later it reloads (motion 2: 2, 1, 0; on a wall frames 4-7 and 9). The missile (HP 2) flies at $180 in one of
 * 8 directions, turning by one towards Mega Man every 10 frames, for 192 frames.
 * phase MS_*; timer; aux: number | 4 forwards | 8 it was crawling; vx: frames to the next launch; vy: its place (px).
 * Missile: aux: its direction (0 right, $40 down, $80 left, $C0 up). */
enum { MS_INIT, MS_REST, MS_CRAWL, MS_AIM, MS_LAUNCH, MS_LOAD, MS_FLY = 0x80, MS_FLY1 };
static void ai_missile10(Obj *o)
{
    int x, y; en_player_pos(&x, &y);
    if (o->phase >= MS_FLY) {
        static const uint8_t pic[8] = {14, 12, 10, 12, 14, 12, 10, 12}, flip[8] = {1, 3, 3, 2, 0, 0, 0, 1};
        if (o->phase == MS_FLY) { o->phase = MS_FLY1; o->hp = 1; o->timer = 192; }
        box(o, 1, 3, 14, 14);
        if (en_take_hits(o) || touches_player(o, 14, 14)) { o->fate = 5; return; }
        if (o->timer % 10 == 0) {
            /* the angle to him: 0-255 as aux */
            const int dx = x - px(o->x), dy = y - px(o->y);
            int a = 0, best = -(1 << 30);
            for (int i = 0; i < 256; i += 4) { const int d = dx * sin256((i << 8) + 0x4000) + dy * sin256(i << 8); if (d > best) { best = d; a = i; } }
            const int turn = (int8_t)(a - o->aux);
            if (turn > 0x20) o->aux = (o->aux + 0x20) & 255;
            else if (turn < -0x20) o->aux = (o->aux - 0x20) & 255;
        }
        const int d = o->aux >> 5 & 7;
        o->x += 0x180 * sin256((o->aux << 8) + 0x4000) / 256; o->y += 0x180 * sin256(o->aux << 8) / 256;
        o->right = flip[d] & 1; o->up = flip[d] >> 1;
        en_hold(o, pic[d] + (o->timer / 3 & 1));
        if (!--o->timer) o->fate = 5;
        if (px(o->y) < 8 || px(o->y) > 248 || en_offscreen(o)) o->fate = 2;
        return;
    }
    if (o->phase == MS_INIT) {
        const int i = placed(o), v = i < 0 ? 1 : param(o, i) & 3;
        int sx = px(o->x), sy = px(o->y), n = 0;
        if (v < 2) { while (n++ < 48 && wall(o, sx, sy)) sy += v ? -1 : 1; while (n++ < 96 && !wall(o, sx, v ? sy + 1 : sy - 1)) sy += v ? 1 : -1; o->y = (v ? sy + 1 - 7 : sy + 7) * 256; }
        else { while (n++ < 48 && wall(o, sx, sy)) sx += v == 3 ? -1 : 1; while (n++ < 96 && !wall(o, v == 3 ? sx + 1 : sx - 1, sy)) sx += v == 3 ? 1 : -1; o->x = (v == 3 ? sx + 1 - 5 : sx + 5) * 256; }
        o->aux = v; o->vy = v < 2 ? px(o->x) : px(o->y); o->vx = 0; o->phase = MS_REST; o->timer = 30;
    }
    const int v = o->aux & 3, wl = v > 1;
    o->up = v == 0; o->right = v == 2;
    box(o, 1, 3, wl ? 12 : 16, wl ? 17 : 12);
    if (en_take_hits(o) == 2) return;
    if (o->vx) --o->vx;
    int f = 0;
    if (!o->vx && (o->phase == MS_REST || o->phase == MS_CRAWL)) { o->aux = (o->aux & 7) | (o->phase == MS_CRAWL ? 8 : 0); o->phase = MS_AIM; o->timer = 20; }
    switch (o->phase) {
    case MS_REST: if (!--o->timer) { o->aux ^= 4; o->phase = MS_CRAWL; } break;
    case MS_CRAWL: {
        const int s = o->aux & 4 ? 1 : -1, at = wl ? px(o->y) : px(o->x), to = at + s * 8;
        const int hold = wl ? wall(o, v == 3 ? px(o->x) + 8 : px(o->x) - 8, to) : wall(o, to, v ? px(o->y) + 10 : px(o->y) - 10);
        const int ahead = wl ? wall(o, px(o->x), to) : wall(o, to, px(o->y));
        if (!hold || ahead || (at - o->vy) * s >= 40 || (wl && (to < 16 || to > 239))) { o->phase = MS_REST; o->timer = 30; break; }
        if (wl) o->y += s * 0x180; else o->x += s * 0x180;
        break;
    }
    case MS_AIM:
        if (--o->timer) break;
        o->phase = MS_LAUNCH; o->timer = 20;
        {
            const int c = child(o, px(o->x) + (v == 3 ? -9 : v == 2 ? 9 : 0), px(o->y) + (v == 0 ? 7 : v == 1 ? -7 : 0), 0, MS_FLY);
            if (c >= 0) W(O_AUX + c, v == 0 ? 0x40 : v == 1 ? 0xC0 : v == 2 ? 0 : 0x80);
        }
        SND10(SE10_EM_MISSILE);
        f = 8;
        break;
    case MS_LAUNCH: f = o->timer > 17 ? 8 : 3; if (!--o->timer) { o->phase = MS_LOAD; o->timer = 11; } break;
    case MS_LOAD:
        f = o->timer > 6 ? 2 : o->timer > 1 ? 1 : 0;
        if (!--o->timer) { o->vx = 180; o->phase = o->aux & 8 ? MS_CRAWL : MS_REST; if (!(o->aux & 8)) o->timer = 30; }
        break;
    }
    en_hold(o, !wl ? f : f == 8 ? 9 : f + 4);
}

/* Sunflower (01021A06 / 7; class $803007C0: init $800DAAA8, set $3B). It faces the way Mega Man was when it came. It starts closed: shots bounce
 * off for 90 frames (motion 3: frames 4, 5; 6 ticks, from the middle on 3), it stays so for 24 more, then a beam goes out of it, 15 px
 * in front, 19 up, at $4C0 (frames 7, 8; $80300918), and it is open (frame 0), 60 frames (number 6) or 90 (7), and can be
 * shot, until it closes (motion 2: frames 1, 2, 3; 5, 5, 1 ticks).
 * phase SU_*; timer; aux: how long it stays open. */
enum { SU_INIT, SU_SHUT, SU_FIRE, SU_OPEN, SU_CLOSE, SU_BEAM = 0x80 };
static void ai_sun10(Obj *o)
{
    if (o->phase == SU_BEAM) {
        W(O_INBOX + o->slot, 0); box(o, 0xD, 3, 28, 16);
        en_hold(o, 7 + (o->timer++ / 2 & 1));
        o->x += o->right ? 0x4C0 : -0x4C0;
        if (en_offscreen(o)) o->fate = 2;
        return;
    }
    if (o->phase == SU_INIT) {
        const int i = placed(o);
        o->aux = i >= 0 && param(o, i) == 7 ? 93 : 63;
        settle(o); en_face_player(o); o->phase = SU_SHUT; o->timer = 0;
    }
    box(o, 1, 3, 10, 33);
    if (o->phase == SU_SHUT || o->phase == SU_FIRE) { en_shield(o); W(O_INBOX + o->slot, 0); }
    else if (en_take_hits(o) == 2) return;
    ++o->timer;
    switch (o->phase) {
    case SU_SHUT:
        en_hold(o, 4 + (o->timer / (o->timer < 45 ? 6 : 3) & 1));
        if (o->timer >= 90) { o->phase = SU_FIRE; o->timer = 0; }
        break;
    case SU_FIRE:
        en_hold(o, 4 + (o->timer / 3 & 1));
        if (o->timer < 24) break;
        child(o, px(o->x) + (o->right ? 15 : -15), feet(o) - 19, o->right, SU_BEAM);
        SND10(SE10_EM_SUN);
        o->phase = SU_OPEN; o->timer = 0;
        break;
    case SU_OPEN: en_hold(o, 0); if (o->timer >= o->aux) { o->phase = SU_CLOSE; o->timer = 0; } break;
    default:
        en_hold(o, o->timer <= 5 ? 1 : o->timer <= 10 ? 2 : 3);
        if (o->timer >= 11) { o->phase = SU_SHUT; o->timer = 0; }
    }
}

/* Separating robot (SEPARATE_W 01021B00, SEPARATE_H 01021B01; class $80300868: init $800DB3E0, set $3C). It hangs in the air 30 frames; while there are no more
 * than two of its kind it then splits in two that part to the left and right (number 0) or up and down (1): 12 frames, 6 at $700 / 6, 10 at
 * $400 / 10, 20 at $500 / 20, 20 frames' rest. Else, and after a split, it darts at Mega Man: 20 frames, then to 8 px beside him, at his
 * feet or 26 px higher (chance), $280 for 17 frames, slowing down by 1 / 16 a frame until it stands. It goes through walls.
 * phase SEP_*; timer; aux: number | 2 the one that goes right or down. */
enum { SEP_INIT, SEP_REST, SEP_AIM, SEP_DART, SEP_SLOW, SEP_SPLIT, SEP_PART, SEP_APART };
static void ai_separ10(Obj *o)
{
    if (o->phase == SEP_INIT) { const int i = placed(o); o->aux = i >= 0 ? param(o, i) & 1 : 0; o->phase = SEP_REST; o->timer = 0; }
    o->right = 0;
    box(o, 1, 3, 15, 15);
    if (en_take_hits(o) == 2) return;
    const int h = o->aux & 1, two = o->aux >> 1, b = h * 7, t = o->timer++;
    int f = b;
    switch (o->phase) {
    case SEP_REST:
        if (t < 29) break;
        o->timer = 0;
        o->phase = en_count(o->stage, o->kd->type) <= 2 ? SEP_SPLIT : SEP_AIM;
        break;
    case SEP_AIM:
        f = b + (t < 5 ? 1 : t < 10 ? 2 : t < 15 ? 1 : 0);
        if (t >= 19) {
            int x, y; en_player_pos(&x, &y);
            const int r = rnd(o), dx = x + (r & 1 ? 8 : -8) - px(o->x), dy = y + HEAD - (r & 2 ? 26 : 0) - px(o->y), d = (int)isqrt((uint32_t)(dx * dx + dy * dy)) + 1;
            o->vx = dx * 0x280 / d; o->vy = dy * 0x280 / d; o->phase = SEP_DART; o->timer = 0;
        }
        break;
    case SEP_DART: if (t >= 16) o->phase = SEP_SLOW; break;
    case SEP_SLOW:
        o->vx = o->vx * 0xF0 / 256; o->vy = o->vy * 0xF0 / 256;
        if (abs(o->vx) + abs(o->vy) < 0x40) { o->vx = o->vy = 0; o->phase = SEP_REST; o->timer = 0; }
        break;
    case SEP_SPLIT:
        f = b + (t < 5 ? 1 : 2);
        if (t == 0) SND10(SE10_EM_SPLIT);
        if (t >= 11) {
            const int c = child(o, px(o->x), px(o->y), 0, SEP_PART);
            if (c >= 0) { W(O_AUX + c, h | 2); o->aux = h; o->phase = SEP_PART; } else o->phase = SEP_AIM;
            o->timer = 0;
        }
        break;
    case SEP_PART: {
        const int v = (t < 6 ? 0x700 / 6 : t < 16 ? 0x400 / 10 : 0x500 / 20) * (two ? 1 : -1);
        f = b + (t < 6 ? 3 + two : t < 16 ? 5 + two : t < 21 ? 1 : 0);
        o->vx = h ? 0 : v; o->vy = h ? v : 0;
        if (t >= 35) { o->vx = o->vy = 0; o->phase = SEP_APART; o->timer = 0; }
        break;
    }
    default: if (t >= 19) { o->phase = SEP_AIM; o->timer = 0; }
    }
    if (o->phase == SEP_DART || o->phase == SEP_SLOW || o->phase == SEP_PART) { o->x += o->vx; o->y += o->vy; }
    if (px(o->y) < 24) o->y = 24 * 256;
    if (px(o->y) > 232) o->y = 232 * 256;
    en_hold(o, f);
}

/* Flame vents (PROMINENCY 01050B00-6; class $802F6D30: init $800BF93C, set $2A): two vents, 80 px (0, 5: 48) apart in the floor (0, 1), the ceiling
 * (2), the left / right wall (3 / 4) or under a conveyor (5, 6). The first is the farther one for some and the nearer for others; then they
 * take turns: 30 frames, it opens (24), a stream of 5 flames, 8 frames apart, and when they are gone it is the other's turn. Flames
 * (motion 8: frames 12, 13; 10 ticks; HP 6) go out in a curve towards the other vent, $40 a frame back to the surface, through
 * it for 32 frames. The vents themselves are in the map (mm6_crossover9.c, build_vents: also what 01050B09 and 0A draw, a pair's
 * second vent once MM10 has dropped the pair); only the fire in the open one is a sprite, this object's.
 * phase VN_*; timer; aux: its placement; vx: whose turn; vy: flames to come. Flame: phase VN_FLAME + number, aux: the pair's slot. */
static const int16_t k_vent10[7][3] = {   /* apart; a flame's speed along and across the pair */
    {48, 0x133, 0x500}, {80, 0x1B4, 0x5C0}, {80, 0x1B4, 0x5C0}, {80, 0x1B4, 0x5C0}, {80, 0x1B4, 0x5C0}, {48, 0x108, 0x5C0}, {80, 0x1A2, 0x600} };
enum { VN_INIT, VN_WAIT, VN_OPEN, VN_FIRE, VN_LAST, VN_FLAME = 0x80 };
static int vent_dir10(unsigned v) { return v == 2 ? 1 : v == 3 ? 2 : v == 4 ? 3 : 0; }
void mm6_en10x_vent(unsigned v, int k, int x, int y, int *vx, int *vy, int *dir)
{
    const int d = vent_dir10(v), n = k_vent10[v][0] * k;
    *dir = d;
    *vx = d == 2 ? x + 8 : d == 3 ? x - 8 : v > 4 ? x + n : x - 8 + n;
    *vy = d > 1 ? y - 40 + n : d ? y + (y % 224 < 16 ? 24 : 8) : y - 8;   /* (MM10 looks for the surface: in (9, 7) the ceiling is two blocks thick) */
}
int mm6_en10x_vent_picture(int dir, uint8_t c[32][32])
{
    static const uint8_t first[4] = {6, 9, 0, 3};
    uint32_t n;
    const int g10 = s_g10;
    s_g10 = 1;
    const uint8_t *f = part(F_FNT, 0x2A, &n);
    const uint32_t pal = f && n >= 20 ? 20 + be16(f + 4) * 8u : 0;
    memset(c, 0, 32 * 32);
    const int ok = pal && pal + 32 <= n && layout_put(0x2A, first[dir], c[0], 32, 32, dir == 2 ? 24 : dir == 3 ? 0 : 16, dir == 0 ? 0 : dir == 1 ? 24 : 16);
    for (int i = 0; ok && i < 32 * 32; ++i) if (c[0][i]) c[0][i] = mm6_select_mm9_color(be16(f + pal + 2 * c[0][i]));
    s_g10 = g10;
    return ok;
}
static void ai_vent10(Obj *o)
{
    o->right = 0;
    if (o->phase >= VN_FLAME) {
        const int d = vent_dir10(o->phase & 7);
        int *across = d > 1 ? &o->vx : &o->vy;
        const int g = d == 1 || d == 2 ? -0x40 : 0x40;
        if (!o->timer) o->hp = 3;
        box(o, 1, 4, 15, 15);
        if (en_take_hits(o) == 2) { o->fate = 5; return; }
        en_hold(o, 12 + (o->timer / 10 & 1));
        o->x += o->vx; o->y += o->vy;
        if (o->timer < 255) ++o->timer;
        const int ahead = *across > 0 ? 10 : -10;
        if (o->timer > 32 && wall(o, px(o->x) + (d > 1 ? ahead : 0), px(o->y) + (d > 1 ? 0 : ahead))) { o->fate = 2; return; }
        if (abs(*across) < 0x700) *across += g;
        if (o->timer > 32 && (px(o->y) > 244 || px(o->y) < 0)) o->fate = 2;
        return;
    }
    int x, y;
    harmless(o); o->hidden = 1;
    if (o->phase == VN_INIT) {
        const int i = placed(o);
        if (i < 0) { o->fate = 2; return; }
        const Mm2Obj *b = place_of(o, i);
        const int bx = b->screen * 256 + b->x, v = param(o, i);
        en_player_pos(&x, &y);
        o->vx = v == 2 ? x < bx : v == 3 ? y < b->y : v == 4 ? y > b->y : x > bx;
        o->aux = i; o->phase = VN_WAIT; o->timer = 30;
    }
    const Mm2Obj *b = place_of(o, o->aux);
    const unsigned v = (unsigned)param(o, o->aux);
    static const uint8_t open[4] = {6, 9, 0, 3};
    int dir;
    mm6_en10x_vent(v, o->vx, b->screen * 256 + b->x, b->y - 16, &x, &y, &dir);
    y += 16;                                             /* (a room's y here) */
    o->x = x * 256; o->y = y * 256;
    if (o->phase == VN_OPEN) { o->hidden = o->timer > 16; en_hold(o, open[dir] + (24 - o->timer) / 8); }
    if (o->phase == VN_FIRE || o->phase == VN_LAST) { o->hidden = 0; en_hold(o, open[dir] + 2); }
    if (o->phase == VN_LAST) {
        for (int s = FIRST_SLOT; s <= LAST_SLOT; ++s) if (R(O_TYPE + s) == R(O_TYPE + o->slot) && R(O_PHASE + s) >= VN_FLAME && R(O_AUX + s) == o->slot) return;
        o->vx = !o->vx; o->phase = VN_WAIT; o->timer = 30;
        return;
    }
    if (o->timer && --o->timer) return;
    if (o->phase == VN_WAIT) { o->phase = VN_OPEN; o->timer = 24; }
    else {
        if (o->phase == VN_OPEN) { o->phase = VN_FIRE; o->vy = 5; }
        const int c = child(o, x, y, 0, VN_FLAME + (int)v), along = o->vx ? -k_vent10[v][1] : k_vent10[v][1], across = dir == 1 || dir == 2 ? k_vent10[v][2] : -k_vent10[v][2];
        if (c >= 0) { en_set_speed(c, dir > 1 ? across : along, dir > 1 ? along : across); W(O_AUX + c, o->slot); }
        if (o->x >> 8 > (R(0x57) << 8 | R(0x56)) - 16 && o->x >> 8 < (R(0x57) << 8 | R(0x56)) + 272) SND10(SE10_EM_FLAME);
        o->timer = 8;
        if (!--o->vy) o->phase = VN_LAST;
    }
}
#endif
