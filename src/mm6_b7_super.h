/* [MM7] Wily 2, page 10: Forte joined with Gospel (TSuperForte $4B5BD0, TSuperGospel $4B7F38, TForteArm $4B7AEC); mm6_e7_wily2.h takes this in.
 * He beams in and talks, Gospel comes, they leap into each other. 28 bars, 4 by touch, a hit makes him safe for 60 frames. While he is there Mega Man falls half as fast.
 * By turns: he flies up ($4B784C), falls to Mega Man's height, dashes past him (1/4 px a frame more up to 5 px; nothing hurts him) and back, burns out over the end of the room, drops and
 * throws his fist, which goes for Mega Man and comes back (6); then he leaps three times ($4B7564) and shoots three times each time they are level (2; with half his strength
 * gone the first is a loaded one, 4). Beaten he falls, talks and beams off; the way on opens. Numbers: his picture's are the demake's, o->x its middle, o->y its line 35. */
enum { SF_STEP = W2_COMMON_END, SF_TICK, SF_LOOPS, SF_V, SF_COOL, SF_LANDS, SF_OFF, SF_POSE, SF_LOAD, SF_LEFT, SF_END };
/* the step he shows and its frames, rounds of steps; his speed, 1/4 px (before: 1 Gospel is there); frames until he shoots again; landings; 1: his fist is away; frames he shoots; ... loads; 1 he goes to the left */
enum { SF_RIVAL7 = 33, SG_RIVAL7 = 11, SS_RIVAL7 = 13 };   /* how many pictures of Bass's, of Treble's and of the shots come before Mega Man's, Rush's and his shots' (E7_PICS) */
_Static_assert(SF_END <= OWN7, "Forte: memory");
enum { SF_COME, SF_BEAM, SF_TALK, SF_GOSPEL, SF_BLEND, SF_BAR, SF_FLY, SF_HOP, SF_LOST, SF_LAST, SF_GONE };
enum { SFP_SMALL = 1, SFP_BIG, SFP_FIST, SFP_THIUN };
static const int8_t k_sf_step7[51][2] = {                /* {cell, frames} (0: it stays); a cell below 0: on with step - cell - 1 */
    [0] = {0, 0}, {1, 3}, {2, 3}, {3, 0}, {4, 0}, {5, 0}, [8] = {6, 3}, {7, 3}, {-9, 0}, {9, 5}, {10, 5}, {11, 0}, [16] = {12, 3}, {13, 3}, {12, 3}, {14, 3}, {-17, 0},
    [23] = {19, 0}, {20, 3}, {18, 0}, [28] = {19, 10}, {11, 0}, [32] = {15, 3}, {16, 3}, {15, 3}, {17, 3}, {-33, 0}, [40] = {60, 5}, {61, 5}, {62, 5}, {63, 5}, {64, 5}, {-41, 0},
    [48] = {59, 3}, {58, 3}, {57, 0}};
static void sf_step7(int s) { W2(SF_STEP) = (uint8_t)s; W2(SF_TICK) = W2(SF_LOOPS) = 0; }
static int sf_cell7(void) { return k_sf_step7[W2(SF_STEP)][0]; }
static void sf_face7(Obj *o) { o->right = player_x() > px(o->x); W2(SF_LEFT) = !o->right; }
static void sf_fall7(Obj *o) { o->y += o->vy; if (!(R(0xF3) & 1)) o->vy += 64; if (o->vy > 21 * 64) o->vy = 21 * 64; }
static int sf_down7(Obj *o)                              /* he falls onto the floor: 1 */
{
    if (o->vy < 0 || px(o->y) < 100 || !solid7(o, 0, 12)) return 0;
    o->y = (((px(o->y) + 12) & ~15) - 12) * 256; o->vy = 0; SFX7(etyakuti, 0x27);
    if (W2(SF_STEP) == 23) sf_step7(24);
    return 1;
}
static void sf_fly7(Obj *o) { o->phase = SF_FLY; o->vy = -10 * 64; o->timer = 0; sf_step7(28); }                                                         /* $4B784C */
static void sf_hop7(Obj *o)                              /* $4B7564 (one of its turns asks for a place this room does not have) */
{
    sf_step7(23); o->vy = -21 * 64; o->timer = 0;
    W2(SF_V) = (uint8_t)(!W2(SF_LANDS) ? 5 : W2(SF_LANDS) > 1 && abs(player_x() - px(o->x)) <= 48 ? 2 : 5 + (rnd(o) & 1));
}
static void sf_burn7(void) { sf_step7(16); SFX7(fire, 0x31); }                                                                                              /* $4B78C4 */
static void sf_shoot7(Obj *o, int big)                   /* $4B7384, $4B72B8 */
{
    o->right = player_x() - 8 > px(o->x);
    const int w = w2_dir7(o), s = child_as(o, T_W2_SSHOT7, px(o->x) + (big ? 21 : 15) * w, px(o->y) - 1, o->right, big ? SFP_BIG : SFP_SMALL);
    if (s >= 0) en_set_speed(s, 0x400 * w, 0);
    W2(SF_POSE) = 15;
    if (big) { W2(SF_LOAD) = 0; SFX7(chargeshot, 0x25); } else SFX7(buster, 0x23);
}
static int sf_toward7(Obj *o, int x, int y, int speed, int steep)   /* a frame's way to (x, y), speed in 1/256 px; steep: not steeper up than 45 degrees. How far it was, px */
{
    int dx = x - px(o->x), dy = y - px(o->y);
    const int far_ = (int)isqrt((uint32_t)(dx * dx + dy * dy));
    if (steep && dy < 0 && -dy > abs(dx)) { dx = dx > 0 ? 1 : -1; dy = -1; }
    const int len = (int)isqrt((uint32_t)((dx * dx + dy * dy) << 8));      /* (1/16 px) */
    if (len) { o->vx = dx * 16 * speed / len; o->vy = dy * 16 * speed / len; }
    return far_;
}
static void sf_walls7(Obj *o, int low, int high) { const int x = px(o->x) & 255, p = px(o->x) & ~255; if (px(o->x) < W2_FORTEP * 256 + low || x < low) o->x = (W2_FORTEP * 256 + low) * 256; else if (x > high || p > W2_FORTEP * 256) o->x = (W2_FORTEP * 256 + high) * 256; }
static void sf_flying7(Obj *o)                           /* $4B6131 */
{
    uint8_t *m = ram7();
    const int step = m[SF_STEP], hy = his_y7() + HIS7, w = m[SF_LEFT] ? -1 : 1;
    if (step == 28 || step == 29) {
        sf_face7(o); sf_fall7(o);
        if (!o->timer) { if (px(o->y) < hy - 16) { o->timer = 1; sf_step7(29); } else if (o->vy > -8 * 64) o->vy = -8 * 64; }
        else if (o->vy > 0 && hy < px(o->y)) { o->timer = 0; sf_step7(32); m[SF_V] = 0; o->vy = 0; SFX7(turborun, 0x3C); }
    } else if (step >= 32 && step < 37) {                /* past him, slower, around, back */
        o->x += m[SF_V] * 64 * w;
        const int x = px(o->x) - W2_FORTEP * 256;
        if (o->timer < 2) sf_walls7(o, 16, 240);
        if (o->timer) o->y -= 320;
        if (!o->timer) {
            if (m[SF_V] >= 16 && (w > 0 ? x >= 240 || player_x() <= px(o->x) + 8 : player_x() >= px(o->x) - 24)) o->timer = 1;
            if (m[SF_V] < 20) ++m[SF_V];
        } else if (o->timer == 1) {
            if (m[SF_V]) --m[SF_V]; else { o->timer = 2; o->right = !o->right; m[SF_LEFT] ^= 1; }
        } else {
            if (w > 0 ? x > 184 : x < 72) sf_burn7();
            if (m[SF_V] < 20) ++m[SF_V];
        }
    } else if (step >= 16 && step < 21) {
        sf_face7(o);
        if (m[SF_LOOPS] < 5) return;
        sf_step7(23); m[SF_V] = 0; o->vy = 0; o->timer = 0; m[SF_LOAD] = 90;
        if (rnd(o) % 5) return;
        o->timer = 1; sf_toward7(o, player_x() + 8, hy + 16, 0x300, 0);   /* (straight at him) */
    } else if (step == 23 && !m[SF_V]) {
        if (!o->timer) sf_fall7(o);
        else {
            o->x += o->vx; o->y += o->vy;
            const int x = px(o->x) - W2_FORTEP * 256;
            if (x < 16 || x > 240) { sf_walls7(o, 16, 240); o->timer = 0; o->vy = 0; }
        }
        if (abs(px(o->y) - hy + 4) > 10 && (px(o->y) <= 163 || !solid7(o, 0, 16))) return;
        sf_face7(o); m[SF_POSE] = 15; m[SF_LOAD] = 0; m[SF_V] = 1; m[SF_OFF] = 1; o->vy = 0; SFX7(dwrap, 0x25);   /* $4B74E4 */
        const int s = child_as(o, T_W2_SSHOT7, px(o->x) + 7 * w2_dir7(o), px(o->y) - 2, o->right, SFP_FIST);
        if (s < 0) m[SF_OFF] = 0;
    } else if (step == 23) {
        if (m[SF_POSE]) return;
        sf_fall7(o);
        if (px(o->y) > 163) sf_down7(o);
    } else if (step == 25 && ++o->timer >= 30) { sf_face7(o); o->phase = SF_HOP; m[SF_LANDS] = 0; sf_hop7(o); }   /* $4B7874 */
}
static void sf_hopping7(Obj *o)                          /* $4B680E */
{
    uint8_t *m = ram7();
    if (m[SF_COOL]) --m[SF_COOL];
    if (m[SF_STEP] == 25) {
        if (++o->timer < 10) return;
        if (m[SF_LANDS] >= 3) sf_fly7(o); else sf_hop7(o);
        return;
    }
    if (m[SF_STEP] != 23) return;
    if (m[SF_COOL]) { if (m[SF_COOL] == 34 || m[SF_COOL] == 42) sf_shoot7(o, 0); }
    else if (o->vy <= 0 && !m[SF_OFF] && abs(px(o->y) - his_y7() - HIS7) <= 10) { m[SF_COOL] = 50; sf_shoot7(o, o->hp < 14); }
    sf_fall7(o);
    if (sf_down7(o)) ++m[SF_LANDS];
    o->x += m[SF_V] * (m[SF_LEFT] ? -64 : 64);
    const int x = px(o->x) - W2_FORTEP * 256;
    if (m[SF_LEFT] ? x < 11 : x > 246) { sf_walls7(o, 11, 246); m[SF_LEFT] ^= 1; o->right = !m[SF_LEFT]; }
}
static int w2_scene7(int page)                           /* first in a scene's object: 1 it may begin (the room stands still, all are in it) */
{
    int n = R(0x57) == page && !R(0x56) && !R(0x58);
    if (!mm6_coop_ready()) w2_held7();
    if (W2(W2_SCENE) == W2S_FREE) W2(W2_SCENE) = W2S_NONE;
    MM6_EACH_PLAYER if (pl_alive() && (R(O_XPAGE) != page || R(O_YPAGE) || R(O_TYPE) == 3)) n = 0;
    return n && pl_alive();
}
static int w2_all7(int x)                                /* all stand, at x or further */
{
    int n = 1;
    MM6_EACH_PLAYER if (pl_alive() && (R(O_X) < x || R(0x94) == 7 || R(0x94) == 3)) n = 0;
    return n;
}
static void sf_hold7(Obj *o, int n) { rival_hold7(o, n, SF_RIVAL7); }
static void w2_shots_away7(int type) { for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == type) { W(O_TYPE + i, 0); W(O_CLASS + i, 0); } }
static void ai_w2_super7(Obj *o)
{
    static const uint8_t hue[6][3] = {{0x0F, 0x13, 0x30}, {0x16, 0x13, 0x30}, {0x27, 0x13, 0x30}, {0x28, 0x13, 0x30}, {0x13, 0x30, 0x0F}, {0x30, 0x0F, 0x13}};
    static const uint8_t rival[6][3] = {{0x0F, 0x16, 0x30}, {0x15, 0x16, 0x30}, {0x27, 0x16, 0x30}, {0x28, 0x16, 0x30}, {0x16, 0x30, 0x0F}, {0x30, 0x0F, 0x16}}, blue[3] = {0x0F, 0x11, 0x2C}, bar[3] = {0x0F, 0x30, 0x16};
    uint8_t *m = ram7();
    if (o->phase && b4w_moved_now(o)) return;
    const int start = w2_scene7(W2_FORTEP);
    if (m[W2_DONE]) { o->fate = 2; o->hidden = 1; return; }
    o->flash = 0; o->cls = 0;
    if (o->phase == SF_COME) {
        harmless(o); o->hidden = 1; en_hold(o, 0);
        if (!start) return;
        o->slot = b4w_to_slot8(o->slot);
        m[W2_SCENE] = W2S_WALK; o->phase = SF_BEAM; o->timer = 0; o->hp = -1; o->x = (W2_FORTEP * 256 + 200) * 256; o->y = 0; memset(m + SF_STEP, 0, SF_END - SF_STEP);
        if (en_trace()) fprintf(stderr, "[wily2] Forte: the scene begins\n");
        return;
    }
    if (o->phase < SF_FLY || o->phase > SF_HOP) { harmless(o); W(O_INBOX + o->slot, 0); }
    else {
        const int dash = m[SF_STEP] >= 32 && m[SF_STEP] < 37;
        box(o, dash ? 6 : 1, 4, 16, 26);
        if (dash) { W(O_INBOX + o->slot, 0); if (R(0x0640)) W(0x0640, R(0x0640) - 1); }
        else if (cs_hits7(o, C7_SUPER, 60) == 2) {       /* $4B760C */
            o->phase = SF_LOST; o->timer = 0; o->vy = 0; m[SF_LOAD] = m[SF_POSE] = m[SF_OFF] = 0; sf_step7(23); sf_face7(o); harmless(o);
            W(0xDC, 0x1A); W(0x0642, 0); W(0x0640, 0); m[W2_SCENE] = W2S_STAND;
            w2_shots_away7(T_W2_SSHOT7);
            MM6_EACH_PLAYER if (pl_alive()) face7(R(O_X) < (px(o->x) & 255));
            if (en_trace()) fprintf(stderr, "[wily2] Forte: beaten\n");
        }
        o->flash = 0;
    }
    switch (o->phase) {
    case SF_BEAM:                                        /* $4B5C4F */
        if (!o->timer) {
            if (!w2_all7(W2_STANDX)) break;
            m[W2_SCENE] = W2S_STAND; SOUND(0x0C); o->timer = 1;
        }
        if (!m[SF_STEP]) {
            o->y += 8 * 256;
            if (px(o->y) < 100 || !solid7(o, 0, 12)) break;
            o->y = (((px(o->y) + 12) & ~15) - 12) * 256; sf_step7(1); SFX7(teleportin, 0x3C);
        } else if (m[SF_STEP] == 3 && ++o->timer > 30) { o->phase = SF_TALK; o->timer = 0; }
        break;
    case SF_TALK:
        if (!w2_say7(1 + o->timer, o->timer)) break;
        if (++o->timer < 2) break;
        o->phase = SF_GOSPEL; o->timer = 0; m[SF_V] = 0; o->vy = 0;
        if (child_as(o, T_W2_SGOS7, px(o->x) + 36, 0, 0, 0) < 0) m[SF_V] = 1;
        break;
    case SF_GOSPEL:                                      /* $4B5F08 */
        if (m[SF_V] != 1) break;
        if (o->timer < 10) { if (++o->timer == 10) { sf_step7(4); o->vy = -21 * 64; } break; }
        sf_fall7(o);
        if (o->vy >= -11 * 64 && m[SF_STEP] == 4) sf_step7(5);
        if (o->vy < 0 && px(o->y) >= 121) break;   /* (he is where Gospel waits) */
        m[SF_V] = 2; o->phase = SF_BLEND; o->timer = 0; sf_step7(8); SFX7(start, 0x3C);
        break;
    case SF_BLEND:
        if (o->timer < 60) ++o->timer;
        if (m[SF_STEP] < 11) { if (m[SF_LOOPS] >= 3) sf_step7(11); }
        else if (m[SF_STEP] == 13) { if (o->timer >= 60) { sf_burn7(); o->vy = 0; } }
        else if (m[SF_STEP] >= 16 && m[SF_STEP] < 21) { if (m[SF_LOOPS] >= 5) { sf_step7(23); o->vy = 0; } }
        else if (m[SF_STEP] == 23) { sf_fall7(o); sf_down7(o); }
        else if (m[SF_STEP] == 25) { o->phase = SF_BAR; o->timer = 0; }
        break;
    case SF_BAR: if (cs_fill7(o)) { m[W2_SCENE] = W2S_FREE; sf_fly7(o); } break;
    case SF_FLY: sf_flying7(o); break;
    case SF_HOP: sf_hopping7(o); break;
    case SF_LOST:                                        /* $4B6B25 */
        if (!(R(0xF3) & 7)) { child_as(o, T_W2_SSHOT7, px(o->x) - 8 + (R(0xE3) & 15), px(o->y) - 11 + (R(0xE4) & 15), 0, SFP_THIUN); SFX7(explosion, 0x27); }
        if (m[SF_STEP] == 23) { sf_fall7(o); if (sf_down7(o)) { sf_step7(40); o->timer = 0; } break; }
        if (o->timer < 90) { ++o->timer; break; }
        if (pl_alive()) { o->phase = SF_LAST; o->timer = 0; }
        break;
    case SF_LAST: if (w2_say7(3, 0)) { SFX7(teleportout, 0x3C); o->phase = SF_GONE; o->timer = 0; sf_step7(48); } break;
    default:                                             /* $4B6CF2 */
        if (m[SF_STEP] < 50) break;
        if (px(o->y) >= 8) { o->y -= 8 * 256; break; }     /* (further up MM6 takes the object away) */
        o->hidden = 1;
        if (++o->timer < 14) return;
        W(0xDC, 0x01); m[W2_SCENE] = W2S_FREE; m[W2_DONE] = m[W2_LIFT] = 1; o->fate = 2; o->hidden = 1;
        if (rival7()) { put_colours(0x0379, hue[0]); put_colours(0x037D, col7(T_W2_SUPER7, 3)); }
        if (R(0x0684) <= W2_FORTEP) { W(0x0684, W2_FORTEP + 1); W(0x0685, 0); W(0x0686, 0); }   /* (its continuescene = 7: he does not fight again) */
        if (en_trace()) fprintf(stderr, "[wily2] Forte: gone\n");
        return;
    }
    if (px(o->y) < 3 && o->phase >= SF_FLY && o->phase < SF_LOST) o->y = 3 * 256;
    /* his picture goes on, then it is shown ($4B6E64) */
    if (k_sf_step7[m[SF_STEP]][1]) {
        if (m[SF_TICK] < k_sf_step7[m[SF_STEP]][1] - 1) ++m[SF_TICK];
        else { m[SF_TICK] = 0; ++m[SF_STEP]; if (sf_cell7() < 0) { ++m[SF_LOOPS]; m[SF_STEP] = (uint8_t)(-sf_cell7() - 1); } }
    }
    int c = sf_cell7(), load = c >= 12 && c <= 14 ? c - 11 : 0;
    if (load) c = 11;
    if (c >= 18 && c <= 20 && m[SF_OFF]) c += 3;
    if (m[SF_POSE]) { --m[SF_POSE]; if (c >= 18 && c <= 22) c += 6; }
    else if (m[SF_LOAD]) { const int q = (m[SF_LOAD] - 90) % 6 / 2; if (m[SF_LOAD] < 250) ++m[SF_LOAD]; load = q ? q + 3 : 0; }
    put_colours(0x0379, (rival7() ? rival : hue)[load]);
    if (rival7()) put_colours(0x037D, c < 6 ? blue : bar);   /* (blue before he has the armour; then it is the bar's: red, user 2027-01-02) */
    sf_hold7(o, c < 8 ? c : c < 12 ? c - 1 : c < 27 ? c - 4 : c < 57 ? 23 : c - 33);
    o->hidden = 0;
    if (R(0x0640) && o->phase >= SF_FLY && o->phase < SF_LOST) { const int f = R(0x0640) % 9 / 3; if (f == 1) sf_hold7(o, 32); else if (f == 2) o->hidden = 1; }
}
static void ai_w2_sgos7(Obj *o)                          /* Gospel: down, a roar, and he leaps over Forte (aux: his step, timer: its frames) */
{
    static const uint8_t to[][2] = {{9, 0}, {10, 3}, {11, 3}, {0, 10}, {0, 4}, {1, 4}, {0, 4}, {1, 4}, {0, 4}, {1, 4}, {2, 4}, {3, 30}, {2, 4}, {0, 10}, {4, 4}, {6, 5}, {7, 5}, {8, 0}};
    uint8_t *m = ram7();
    harmless(o); o->right = 0;
    if (m[W2_DONE] || m[SF_V] == 2 || !m[W2_SCENE]) { o->fate = 2; o->hidden = 1; return; }
    if (!o->aux) {
        o->y += 8 * 256;
        if (px(o->y) > 100 && solid7(o, 0, 15)) { o->y = (((px(o->y) + 15) & ~15) - 15) * 256; o->aux = 1; o->timer = 0; SFX7(teleportin, 0x3C); }
    } else if (to[o->aux][1] && ++o->timer >= to[o->aux][1]) { o->timer = 0; ++o->aux; }
    if (o->aux == 10 && o->timer == 1 && !rival7()) SFX7(sirokuma, 0x26);
    if (o->aux > 14 && !m[SF_V]) {
        o->x -= 350; o->y -= 962;
        if (px(o->x) <= W2_FORTEP * 256 + 206) m[SF_V] = 1;
    }
    const int c = to[o->aux][0];
    rival_hold7(o, c < 5 ? c : c - 1, SG_RIVAL7);          /* (Mega Man's is Rush, who does not roar) */
}
static void ai_w2_sshot7(Obj *o)
{
    if (o->phase == SFP_THIUN) { harmless(o); o->right = 0; rival_hold7(o, 10 + o->timer / 4, SS_RIVAL7); if (++o->timer >= 12) { o->fate = 2; o->hidden = 1; } return; }
    if (o->phase != SFP_FIST) {
        const int big = o->phase == SFP_BIG, c = o->timer / 2;
        shot_box(o, big ? 4 : 2, big ? 32 : 14, big ? 22 : 6); rival_hold7(o, !big ? 6 : c < 6 ? c : 3 + c % 3, SS_RIVAL7);
        en_move_free(o); o->timer = o->timer >= 60 ? 54 : o->timer + 1;
        if (en_offscreen(o)) o->fate = 2;
        return;
    }
    /* his fist: to Mega Man, not steeper up than 45 degrees, then back to him (aux: 1) */
    shot_box(o, 6, 14, 11); rival_hold7(o, 7 + o->timer / 2, SS_RIVAL7); o->timer = (o->timer + 1) % 6;
    if (en_slot_kind(8) != T_W2_SUPER7) { o->fate = 2; return; }
    if (!o->aux) {
        int x, y;
        en_player_pos(&x, &y);
        sf_toward7(o, x, y + 6, 0x400, 1); o->x += o->vx; o->y += o->vy;
        const int dx = x - px(o->x), dy = y + 6 - px(o->y);
        if (abs(dx) <= 2 || dx * dx + dy * dy <= 4) o->aux = 1;
    } else {
        const int x = px(en_get_x(8)) + (R(O_FLAGS + 8) & 0x40 ? 7 : -7), y = px(en_get_y(8)) - 2;
        sf_toward7(o, x, y, 0x400, 0); o->x += o->vx; o->y += o->vy;
        const int dx = x - px(o->x), dy = y - px(o->y);
        if (dx * dx + dy * dy <= 5) { W2(SF_OFF) = 0; SFX7(armreturn, 0x27); o->fate = 2; o->hidden = 1; }
    }
    if (o->vx) o->right = o->vx > 0;
}
/* While he is there: nobody leaves to the right, and gravity is half ($4B5BD0; MM6 has added its $40 when this runs. A speed whose fraction is 0 is standing to MM6, 38:8441) */
static void w2_super_each7(void)
{
    const int v = (int16_t)(R(O_VX) << 8 | R(O_VXSUB));
    if (W2(W2_DONE) || R(0x57) != W2_FORTEP || R(0x58) || !pl_alive()) return;
    if (!s_st[mm6x_x9_stage(mm6_crossover_current())].ok) return;   /* (no enemies: nothing to beat) */
    if (R(O_XPAGE) > W2_FORTEP || (R(O_XPAGE) == W2_FORTEP && R(O_X) > 0xEC)) { W(O_XPAGE, W2_FORTEP); W(O_X, 0xEC); }
    if (R(0x94) != 7 || !R(O_VXSUB) || !W2(W2_ROOM)) return;
    const int to = v - 0x20 > 0x540 ? 0x540 | (v & 15) : v - 0x20;
    if (!(to & 255)) return;
    W(O_VX, (uint8_t)(to >> 8)); W(O_VXSUB, (uint8_t)to);
}
static void w2_super_tick7(int k)
{
    (void)k;
    if (R(O_XPAGE) == W2_FORTEP + 1) W2(W2_LIFT) = 1;
    else if (R(O_XPAGE) == W2_FORTEP + 2) W2(W2_LIFT) = 0;   /* (scene 8's entry) */
}
/* the flash while they join: $4CC878 whitens the whole picture 2 of 4 frames for 60; here the background, 4 of 16 frames */
static int sf_flash7(int page)
{
    return page == W2_FORTEP && !W2(W2_DONE) && en_slot_kind(8) == T_W2_SUPER7 && R(O_PHASE + 8) == SF_BLEND && R(O_TIMER + 8) < 60 && R(O_TIMER + 8) % 16 < 4;
}
