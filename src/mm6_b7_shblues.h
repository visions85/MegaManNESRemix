/* [MM7] Proto Man behind the green shutter (TBlues $48378C) and Forte with Gospel before the boss's doors (TShadeForte $46DD50, TShadeGospel $46DC5C), and
 * their words (mm6_b7_shade.h takes this in; what they say: mm6_e7_shade.h, SH_TALK7).
 * Proto Man: he whistles, comes down, talks and fights. 28 bars, 4 by touch, a hit makes him safe for 60 frames. His shield turns away what comes from before him
 * unless he jumps, runs into the leap or shoots. He shoots three times ($485A0C), runs from wall to wall, 3 px a frame ($485A4C), leaps three times, at the third to
 * Mega Man with five shots on the way ($485A6C), or loads his buster (90 to 180 frames, $4859B8; after the third leap at once). Beaten he goes back to his place,
 * talks and throws something: there the Proto Shield, here an energy tank. */
enum { BLP7 = 17, FTP7 = 43 };
enum { SBL_COME, SBL_TALK, SBL_GIVE, SBL_SHOOT, SBL_RUN, SBL_LEAP, SBL_CHARGE, SBL_LOST };
enum { SBS_SMALL = 1, SBS_BIG };                         /* (SBS_BIG to + 3) */
enum { SSC_NONE, SSC_STAND, SSC_WALK, SSC_FREE };        /* the players: held, walking to x 48, their last frame */
static int sh_say7(int n)                                /* text n (1-4) of the room, a letter in 5 frames, two a frame while a button is held; then 180 frames or a button. 1: over */
{
    static const char *const talk[2][4][2] = SH_TALK7;
    uint8_t *m = ram7();
    const char *const *s = talk[R(O_XPAGE) == FTP7][n - 1];
    const int all = all7(s, 2), next = m[SH_NEXT];
    m[SH_NEXT] = 0;
    if (mm6_bass_guest()) return 1;                      /* (Proto Man and Bass have no stories) */
    if (m[SH_TEXT] != n) { m[SH_TEXT] = (uint8_t)n; m[SH_CHARS] = m[SH_TT] = 0; return 0; }
    show7(s, 2, m[SH_CHARS], 48, 20, 0x30, 0);
    if (m[SH_CHARS] < all) {
        int c = m[SH_CHARS];
        if (next & 2) c += 2; else if (++m[SH_TT] >= 5) { ++c; m[SH_TT] = 0; }
        m[SH_CHARS] = (uint8_t)(c > all ? all : c);
        if (c >= all) m[SH_TT] = 0;
        return 0;
    }
    if (++m[SH_TT] < 180 && !(next & 1)) return 0;
    m[SH_TEXT] = 5;                                      /* (black until the next one, or sh_hush7) */
    return 1;
}
static void sh_hush7(void) { SH(SH_TEXT) = 0; }
/* which step a cell of the words shows (sh_cell7): 0 the ceiling, 1 black, 2 t + 2 the first letter of text t, 2 t + 3 both */
static int sh_step7(int who, unsigned t)
{
    static const char *const talk[2][4][2] = SH_TALK7;
    const uint8_t *m = ram7();
    const int c = (who - 2) % SH_TALKN7, l = c / SH_TALKW7, at = (c % SH_TALKW7) * 2 - 2, n = m[SH_TEXT];
    (void)t;
    if (!n || who < 2 || n > 4 || own7(talk[who - 2 >= SH_TALKN7][n - 1], 2)) return n != 0;
    const int left = m[SH_CHARS] - (l ? (int)strlen(talk[who - 2 >= SH_TALKN7][n - 1][0]) : 0);
    return left <= at ? 1 : 2 * n + (left > at + 1);
}
/* A player in a scene. What he presses counts only when it is written before he moves: from the object (two players: from sh_each7) */
static void sh_scene_each7(void)
{
    const int s = SH(SH_SCENE), x = R(O_X), right = (R(O_FLAGS) & 0x40) != 0;
    if (!s || !pl_alive()) return;
    SH(SH_NEXT) |= (mm6_coop_down() & 0xC0 ? 1 : 0) | (mm6_coop_held() & 0xC0 ? 2 : 0);
    if (s == SSC_FREE) { held_input(1); return; }
    const int held = s != SSC_WALK || (right && abs(x - 48) <= 6) ? 0 : x > 48 ? 2 : 1;
    W(0x40, held); W(0x41, 0); W(0x42, 0); W(0x43, 0); W(0x99, held & 15); W(0x9A, 0); W(0x9E, 0);
    mm6_coop_pad(held, 0);
}
static int sh_there7(void)                               /* all stand about x 48 and look right */
{
    int n = 1;
    MM6_EACH_PLAYER if (pl_alive() && (abs(R(O_X) - 48) > 6 || !(R(O_FLAGS) & 0x40))) n = 0;
    return n;
}
/* first in a scene's object: 1 the scene may begin (the room stands still, all are in it) */
static int sh_scene7(int page, int x)
{
    int n = R(0x57) == page && !R(0x56) && !R(0x58);
    if (!mm6_coop_ready()) sh_scene_each7();
    if (SH(SH_SCENE) == SSC_FREE) SH(SH_SCENE) = SSC_NONE;
    MM6_EACH_PLAYER if (pl_alive() && (R(O_XPAGE) != page || R(O_X) < x || R(O_YPAGE) || R(O_TYPE) == 3)) n = 0;
    return n && pl_alive();
}

/* ---- Proto Man ---- */
/* his steps: {cell, frames} (0 frames: it stays); a cell below 0: on with step - cell - 1 */
static const int8_t k_blstep7[66][2] = {
    [0] = {0, 0}, {1, 3}, {2, 3}, {3, 10}, {4, 10}, {-4, 0}, [8] = {3, 15}, {24, 15}, {-9, 0}, [12] = {9, 5}, {10, 5}, {11, 5}, {-14, 0}, {9, 5}, {-4, 0},
    [20] = {3, 10}, {7, 60}, {16, 15}, {7, 0}, {6, 4}, {-21, 0}, [27] = {7, 5}, {12, 5}, {13, 5}, {14, 5}, {15, 5}, {16, 5}, {7, 0}, [36] = {6, 4}, {-4, 0},
    [40] = {18, 0}, {19, 0}, {20, 0}, {21, 0}, {22, 0}, {23, 0}, {24, 15}, {-4, 0}, [50] = {7, 0}, {6, 4}, {3, 10}, {4, 10}, {-53, 0}, [57] = {2, 3}, {1, 3}, {0, 0},
    [60] = {30, 5}, {31, 5}, {32, 5}, {33, 10}, {34, 10}, {-64, 0}};
static void sh_blstep7(int s) { SH(SH_BSTEP) = (uint8_t)s; SH(SH_BTICK) = 0; }
static int sh_blcell7(void) { return k_blstep7[SH(SH_BSTEP)][0]; }
static void sh_blface7(Obj *o) { o->right = sh_foe_x7() >= px(o->x); }
static void sh_blgo7(Obj *o, int move)
{
    o->phase = move; o->timer = 0; SH(SH_BLOOPS) = 0;
    if (move == SBL_SHOOT) { sh_blface7(o); sh_blstep7(8); }
    if (move == SBL_RUN) sh_blstep7(12);
    if (move == SBL_LEAP) { sh_blstep7(20); o->vx = 256; }
    if (move == SBL_CHARGE) { sh_blstep7(40); SH(SH_BLOAD) = 0; }
    if (en_trace()) fprintf(stderr, "[shade7] Proto Man: move %d\n", move);
}
/* a shot, 3 px a frame, a degrees up from straight on ($485BB0): x before him, y from his picture's middle */
static void sh_blshot7(Obj *o, int x, int y, int a)
{
    const int w = sh_dir7(o), s = child_as(o, T_SH_BSHOT7, px(o->x) + x * w, px(o->y) - 3 + y, o->right, SBS_SMALL);
    if (s >= 0) en_set_speed(s, 3 * mm6_cos7(a) * w, 3 * mm6_cos7(90 - a));
    SFX7(buster, 0x23);
}
static void sh_blair7(Obj *o)                            /* the shot of the cell he shows in the air ($4856E4): down, and further forward each time */
{
    static const int8_t at[5][3] = {{2, 11, 90}, {8, 11, 70}, {13, 7, 45}, {16, 3, 20}, {19, -5, 0}};
    const int c = sh_blcell7() - 12;
    if (c >= 0 && c < 5) sh_blshot7(o, at[c][0], at[c][1], at[c][2]);
}
static int sh_blland7(Obj *o) { if (o->vy < 0 || !solid7(o, 0, 12)) return 0; sh_land7(o, 12); return 1; }
/* the tank he throws: 2 px a frame to the left, off with 5 px a frame up; then it lies there as any (it does not go while he talks) */
static void sh_blgift7(const Obj *o)                     /* o: NULL he goes, it lies there */
{
    const int s = SH(SH_GIFT) - 1, t = SH(SH_GIFTT);
    if (s < 0) return;
    if (R(O_TYPE + s) != 0x1D) { SH(SH_GIFT) = 0; return; }
    W(0x05B1 + s, 0xF0);                                 /* (the frames a dropped item stays: from the scene's end) */
    if (t >= 60 || !o) return;
    const int y = px(o->y) - 11 - 5 * t + t * (t - 1) / 8, low = px(o->y) + 12 - 8;
    W(O_X + s, px(o->x) - 8 - 2 * t); W(O_Y + s, y > low ? low : y);
    SH(SH_GIFTT) = (uint8_t)(t > 20 && y >= low ? 60 : t + 1);
}
static void sh_blthrow7(const Obj *o)
{
    for (int i = 8; i <= LAST_SLOT; ++i) {
        if (R(O_TYPE + i)) continue;
        if (mm6_tanks_make_item(i, 0x1D, 0, px(o->x) - 8, px(o->y) - 11)) { W(O_INDEX + i, MM6_TANKS_DROP_E); SH(SH_GIFT) = (uint8_t)(i + 1); SH(SH_GIFTT) = 0; }
        return;
    }
}
static void ai_sh_blues7(Obj *o)
{
    if (child7(o)) return;                               /* (the dust he kicks up) */
    uint8_t *m = ram7();
    const int home = BLP7 * 256 + 208, start = sh_scene7(BLP7, 0x28);
    const int step = m[SH_BSTEP], tick = m[SH_BTICK];
    if (m[SH_MET] & 1) { o->fate = 2; o->hidden = 1; return; }
    if (m[SH_SCENE] || o->phase > SBL_COME) W(0x71, 0);  /* (the room's camera stands still, as there: bits 0 / 1 it may go right / left) */
    if (o->phase == SBL_COME) {
        harmless(o); o->hidden = 1;
        if (!m[SH_SCENE]) {
            o->timer = 0; o->hp = 28; m[SH_BHURT] = m[SH_GIFT] = 0; sh_blstep7(0);
            if (start) { m[SH_SCENE] = SSC_STAND; if (en_trace()) fprintf(stderr, "[shade7] Proto Man: the scene begins\n"); }
            return;
        }
        if (o->timer == 29) { W(0xDC, 0x1A); SFX7(blues, 0x3C); }
        if (o->timer < 239) { ++o->timer; o->x = home * 256; o->y = 0; return; }
        o->hidden = 0; o->right = 0; en_hold(o, 0); o->y += 8 * 256;
        if (px(o->y) < 43 || !solid7(o, 0, 12)) return;
        sh_land7(o, 12); sh_blstep7(1); SFX7(teleportin, 0x3C); o->phase = SBL_TALK; o->timer = 0; o->aux = 0;
        return;
    }
    /* what hits him: his shield is before him, his back is free ($48553B) */
    if (o->phase >= SBL_SHOOT && o->phase < SBL_LOST) {
        const int c = sh_blcell7(), bare = c == 5 || c == 7 || (c >= 12 && c <= 17) || c == 24;
        box(o, bare || m[SH_BHURT] || sh_shot_in7(o, o->right ? -30 : 2, o->right ? -2 : 30, -12, 12) ? 1 : 6, 4, 16, 24);
        if (m[SH_BHURT]) { --m[SH_BHURT]; W(O_INBOX + o->slot, 0); }
        else {
            const int r = en_take_hits(o);
            if (r) m[SH_BHURT] = 60;
            if (r == 2) {                                /* $485AA8 */
                o->fate = 0; o->hp = 1; o->phase = SBL_LOST; o->aux = 0; o->timer = 0; m[SH_BHURT] = 0; m[SH_BLOOPS] = 0;
                if (o->vy < 0) o->vy = 0;
                sh_blstep7(solid7(o, 0, 12) ? 52 : 50);
                W(0xDC, 0x1A); m[SH_SCENE] = SSC_STAND;
                for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == T_SH_BSHOT7) { W(O_TYPE + i, 0); W(O_CLASS + i, 0); }
                harmless(o);
                if (en_trace()) fprintf(stderr, "[shade7] Proto Man: beaten\n");
                return;
            }
        }
    } else harmless(o);
    int load = -1;                                       /* (his colours while he loads) */
    switch (o->phase) {
    case SBL_TALK:
        if (o->aux == 0) { if (++o->timer >= 60) { o->timer = 0; o->aux = 1; W(0xDC, 0x0C); } }
        else if (o->aux == 1) { if (sh_say7(1)) { sh_hush7(); o->aux = 2; } }
        else if (++o->timer >= 60) { m[SH_SCENE] = SSC_FREE; sh_blgo7(o, rnd(o) & 1 ? SBL_LEAP : SBL_SHOOT); }
        break;
    case SBL_SHOOT:
        if (m[SH_BLOOPS] < 3) { if (step == 9 && !tick) { sh_blface7(o); sh_blshot7(o, 16, 7, 0); } break; }
        if (step != 8) break;
        m[SH_BTICK] = 0;
        if (++o->timer >= 40) sh_blgo7(o, rnd(o) & 1 ? SBL_LEAP : SBL_RUN);
        break;
    case SBL_RUN:
        if (R(0xF3) % 8 == 0) puff7(o, o->right ? -11 : 21, 13);
        if (step >= 12 && step <= 16) {
            o->x += (sh_blcell7() == 9 ? 384 : 768) * sh_dir7(o);
            if (step < 16 && solid7(o, o->right ? 23 : -24, -3)) sh_blstep7(16);
        } else if (step < 5) {
            o->right ^= 1;
            const int r = rnd(o) % 3;
            sh_blgo7(o, r == 0 ? SBL_SHOOT : r == 1 ? SBL_LEAP : SBL_CHARGE);
        }
        break;
    case SBL_LEAP: {                                     /* (timer: how often he has leapt) */
        const int c = sh_blcell7();
        if (c == 7 || (c >= 12 && c <= 16)) o->x += o->vx * sh_dir7(o);
        if (step == 21 && !tick) {
            sh_blface7(o);
            if (o->timer < 2) o->vy = -0x500;
            else { o->vy = -0x780; o->vx = abs(sh_foe_x7() - px(o->x)) * 256 / 60; m[SH_BSTEP] = 27; }
        } else if (step >= 21 && step < 27) {
            if (step <= 23) sh_fall7(o);
            if (o->vy == -0x140 && step < 22) { sh_blstep7(22); sh_blair7(o); ++o->timer; }
            else if (o->vy > 0 && step < 24 && sh_blland7(o)) sh_blstep7(24);
        } else if (step >= 27) {
            if (step < 36) { sh_fall7(o); if (sh_blland7(o)) { o->vy = 0; sh_blstep7(36); } }
            if (sh_blcell7() != 7 && !m[SH_BTICK] && m[SH_BSTEP] < 36) sh_blair7(o);
        } else if (step < 5) {
            sh_blface7(o);
            if (rnd(o) & 1) sh_blgo7(o, SBL_SHOOT); else { sh_blgo7(o, SBL_CHARGE); m[SH_BLOAD] = 180; m[SH_BLOOPS] = 20; }
        }
        break;
    }
    case SBL_CHARGE:                                     /* (SH_BLOOPS: frames until he goes on; timer: those after the shot) */
        if (m[SH_BLOOPS]) { --m[SH_BLOOPS]; load = 0; break; }
        if (!o->timer) {
            const int f = m[SH_BLOAD] < 254 ? ++m[SH_BLOAD] : 254, q = (f - 90) % 6 / 2;
            load = f < 30 ? 0 : f < 38 ? (f - 30) % 4 / 2 : f < 46 ? (f - 38) % 4 / 2 * 2 : f < 90 ? (f - 46) % 4 / 2 * 3 : q ? q + 3 : 0;
            if (f == 30) SFX7(charge, 0x29); else if (f >= 90 && f < 180) SFX7(chargeloop, 0x29);
            if (f < 180 && (f < 106 || rnd(o) % 45)) break;
            sh_blface7(o);
            for (int i = 0; i < 4; ++i) {
                const int s = child_as(o, T_SH_BSHOT7, px(o->x) + 16 * sh_dir7(o), px(o->y) + 2, o->right, SBS_BIG + i);
                if (s >= 0) en_set_speed(s, (1280 - 51 * i) * sh_dir7(o), 0);
            }
            SFX7(chargeshot, 0x25); sh_blstep7(46); load = -1;
        }
        if (++o->timer < 31) break;
        { const int r = rnd(o) % 3; sh_blgo7(o, r == 0 ? SBL_SHOOT : r == 1 ? SBL_RUN : SBL_LEAP); }
        break;
    case SBL_LOST:                                       /* down, a leap home; Mega Man goes to the left end */
        if (!o->aux) {
            if (step == 50) { sh_fall7(o); if (sh_blland7(o)) sh_blstep7(51); }
            else if (step == 52 && m[SH_BLOOPS] && pl_alive()) {
                m[SH_SCENE] = SSC_WALK; o->aux = 1; sh_blstep7(50); o->vy = -0x780; o->vx = (home - px(o->x)) * 256 / 60; o->right = px(o->x) < home;
            }
            break;
        }
        if (step == 50) { o->x += o->vx; sh_fall7(o); if (sh_blland7(o)) { o->x = home * 256; sh_blstep7(51); } }
        else if (step > 51) { o->right = 0; if (sh_there7() && ++o->timer >= 30) { m[SH_SCENE] = SSC_STAND; o->phase = SBL_GIVE; o->aux = 0; o->timer = 0; } }
        break;
    default:                                             /* SBL_GIVE */
        if (o->aux < 7) sh_blgift7(o->aux < 5 ? o : NULL);
        switch (o->aux) {
        case 0: case 1: if (sh_say7(2 + o->aux)) { if (o->aux) { sh_hush7(); sh_blstep7(60); } ++o->aux; o->timer = 0; } break;
        case 2: if (step == 62 && !tick) sh_blthrow7(o); if (++o->timer >= 120) { o->aux = 3; o->timer = 0; } break;
        case 3: if (sh_say7(4)) { sh_hush7(); o->aux = 4; o->timer = 0; } break;
        case 4: if (++o->timer > 180) { SFX7(teleportout, 0x3C); sh_blstep7(57); o->aux = 5; } break;
        case 5: if (step == 59) o->y -= 8 * 256; if (px(o->y) < 12) { o->aux = 6; o->timer = 0; } break;
        case 6: o->hidden = 1; if (++o->timer > 60) { m[SH_SCENE] = SSC_FREE; W(0xDC, 0x01); o->aux = 7; } return;
        default: o->hidden = 1; if (!m[SH_SCENE]) { m[SH_MET] |= 1; o->fate = 2; W(0x71, 2); } return;
        }
    }
    if (o->phase == SBL_TALK || (o->phase >= SBL_SHOOT && o->phase < SBL_LOST)) {   /* not into the walls */
        if (o->right && solid7(o, 15, -3)) o->x = (((px(o->x) + 15) & ~15) - 15) * 256;
        else if (!o->right && solid7(o, -16, -3)) o->x = (((px(o->x) - 16) & ~15) + 32) * 256;
    }
    /* his picture moves on, then it is shown ($48421F) */
    if (k_blstep7[m[SH_BSTEP]][1]) {
        if (m[SH_BTICK] < k_blstep7[m[SH_BSTEP]][1] - 1) ++m[SH_BTICK];
        else { m[SH_BTICK] = 0; ++m[SH_BSTEP]; if (sh_blcell7() < 0) { if (o->phase != SBL_CHARGE) ++m[SH_BLOOPS]; m[SH_BSTEP] = (uint8_t)(-sh_blcell7() - 1); } }
    }
    static const uint8_t hue[6][3] = {{0x0F, 0x05, 0x10}, {0x0B, 0x05, 0x10}, {0x19, 0x05, 0x10}, {0x2B, 0x05, 0x10}, {0x05, 0x10, 0x0F}, {0x10, 0x0F, 0x05}};
    put_colours(0x0379, hue[load < 0 ? 0 : load]);
    const int c = load >= 0 ? 18 : sh_blcell7(), h = m[SH_BHURT];
    en_hold(o, c < 8 ? c : c < 17 ? c - 1 : c < 24 ? 16 : c == 24 ? 17 : c - 12);
    o->hidden = 0;
    if (h) { const int f = h % 9 / 3; if (f == 1) en_hold(o, 23); else if (f == 2) o->hidden = 1; }
}
/* his shots: a small one (2); a loaded one in four parts, each a little slower and a frame later than the one before (4) */
static void ai_sh_bshot7(Obj *o)
{
    if (o->phase == SBS_SMALL) { shot_box(o, 2, 8, 8); en_hold(o, 6); en_move_free(o); if (en_offscreen(o)) o->fate = 2; return; }
    const int n = o->phase - SBS_BIG, t = o->timer, c = t / 2;
    shot_box(o, 4, 30, 22); en_hold(o, c < 6 ? c : 3 + c % 3);
    if (t >= n) o->x += o->vx;
    o->timer = t >= 60 ? 54 : t + 1;
    if (en_offscreen(o)) o->fate = 2;
}

/* ---- Forte and Gospel: a scene, no fight. SH_GO tells Gospel what to do: 1 before him, 2 back, 3 away; 4 he is gone ---- */
static void ai_sh_forte7(Obj *o)
{
    uint8_t *m = ram7();
    const int start = sh_scene7(FTP7, 0);
    harmless(o); o->right = 0;
    if (m[SH_MET] & 2 || mm6_bass_guest()) { o->fate = 2; o->hidden = 1; return; }
    en_hold(o, 3);
    switch (o->phase) {
    case 0:
        m[SH_GO] = 0;
        if (!o->aux) { child_as(o, T_SH_GOSPEL7, px(o->x) + 24, px(o->y), 0, 0); o->aux = 1; }
        if (start) { m[SH_SCENE] = SSC_STAND; o->phase = 1; o->timer = 0; }
        break;
    case 1: if (++o->timer == 10) m[SH_GO] = 1; if (o->timer >= 120) o->phase = 2; break;
    case 2: case 3: case 4: case 5:
        if (!sh_say7(o->phase - 1)) break;
        if (o->phase == 3) m[SH_GO] = 2;
        if (o->phase == 5) sh_hush7();
        ++o->phase; o->timer = 0;
        break;
    case 6: if (++o->timer >= 60) { SFX7(teleportout, 0x3C); o->phase = 7; o->timer = 0; } break;
    case 7:                                              /* the cells 2, 1, 0; up, 8 px a frame */
        en_hold(o, o->timer < 3 ? 2 : o->timer < 6 ? 1 : 0);
        if (o->timer < 6) { ++o->timer; break; }
        o->y -= 8 * 256;
        if (px(o->y) < 12) { m[SH_GO] = 3; o->phase = 8; }
        break;
    case 8: o->hidden = 1; if (m[SH_GO] == 4) { m[SH_SCENE] = SSC_FREE; o->phase = 9; } break;
    default: o->hidden = 1; if (!m[SH_SCENE]) { m[SH_MET] |= 2; o->fate = 2; }
    }
}
static void ai_sh_gospel7(Obj *o)                        /* aux: what he does; the leap 1.6 px a frame, off with 4 px a frame */
{
    static const uint8_t calm[][2] = {{0, 10}, {0, 4}, {1, 4}, {0, 4}, {1, 4}, {0, 4}, {1, 4}, {2, 4}, {3, 30}, {2, 4}};
    const int go = SH(SH_GO), t = o->timer;
    harmless(o); o->hidden = 0;
    if (SH(SH_MET) & 2 || mm6_bass_guest()) { o->fate = 2; o->hidden = 1; return; }
    if (go != o->aux && go < 4) { o->aux = go; o->phase = 0; o->timer = 0; o->vy = -0x400; o->right = go == 2; if (go == 3) { SFX7(teleportout, 0x3C); o->right = 0; } }
    else if (t < 255) ++o->timer;
    const int n = o->timer;
    if (!o->aux) { o->right = 0; en_hold(o, 0); return; }
    if (o->aux == 3) {                                   /* the cells 11, 10, 9; up */
        en_hold(o, n < 3 ? 9 : n < 6 ? 8 : 7);
        if (n >= 6) o->y -= 8 * 256;
        if (px(o->y) < 12) { o->hidden = 1; SH(SH_GO) = 4; }
        return;
    }
    if (!o->phase) {
        en_hold(o, n < 4 ? 4 : 5);
        if (n < 4) return;
        o->x += o->aux == 1 ? -410 : 410; sh_fall7(o);
        if (o->vy > 0 && solid7(o, 0, 15)) { sh_land7(o, 15); o->phase = 1; o->timer = 0; }
        return;
    }
    if (n < 4) { en_hold(o, 4); return; }
    if (o->aux == 2) { if (n >= 14) o->right = 0; en_hold(o, 0); return; }
    if (n == 4 + 39) SFX7(sirokuma, 0x26);
    const int c = SEQ7(calm, n - 4);
    en_hold(o, c < 0 ? 0 : c);
}
