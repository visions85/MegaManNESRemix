/* [MM7] Bass in the middle of Wily 1 (TWily1Forte 4B1424; mm6_e7_wily1.h takes this in): page 22, between two shutters. He beams down, talks, fights, is beaten,
 * talks and beams away; then the right shutter opens. 28 bars, 4 by touch, a hit makes him safe for 60 frames. His place is 24 px into his picture and 35 down,
 * its last line 12 under it. All speeds and frames are the demake's: a leap is v / 4 px a frame, v 1 more each frame, up to 28.
 *   he leaps about, 1.4 px a frame, six times, and turns at the walls; at the start of each round to Mega Man. A charged shot in flight: straight up
 *   buster (4B2578): whenever Mega Man is within 10 px of its height, not more often than every 50 frames; 4 px a frame, 2
 *   after the fourth leap he charges, which shows in his colours, and shoots when he is down after the sixth (4B23BC): 5 px a frame, 4 */
enum { WF_WAIT, WF_FALL, WF_FORM, WF_TALK, WF_TALK2, WF_BAR, WF_STAND, WF_AIR, WF_DOWN, WF_DOWNAIR, WF_WORN, WF_TALK3, WF_UNFORM, WF_RISE, WF_GONE };
enum { WFS_SMALL = 1, WFS_BIG, WFS_BOOM };
enum { WF_FOOT7 = 12, WF_X7 = 216, WF_SAFE7 = 60, WF_RIVAL7 = 15, WFS_RIVAL7 = 7 };   /* (_RIVAL7: how many pictures of Bass's and of his shots come before Mega Man's, E7_PICS) */
#define WF(i) ram7()[i]
static void wf_go7(Obj *o, int phase) { o->phase = phase; o->timer = 0; if (en_trace()) fprintf(stderr, "[wily1] Bass: phase %d, leap %d\n", phase, WF(W1_FN7)); }
static int w1_air7(Obj *o)                               /* a fight begins when all have stood for a few frames (Guts Man's door is over the floor): the lock would hold them in the air */
{
    int air = 0;
    MM6_EACH_PLAYER air |= pl_alive() && R(0x94) == 7;
    o->timer = air ? 0 : o->timer + 1;
    return o->timer < 6;
}
/* ---- the words: w1_cell7 shows them ---- */
static int w1_say7(int n)                                /* text n (1-3): 1 it is over */
{
    static const char *const talk[3][3] = W1_TALK7;
    uint8_t *m = ram7();
    const int all = all7(talk[n - 1], 3), next = m[W1_NEXT7];
    m[W1_NEXT7] = 0;
    if (mm6_bass_guest()) return 1;                      /* (Proto Man and Bass have no stories) */
    if (m[W1_TEXT7] != n) { m[W1_TEXT7] = (uint8_t)n; m[W1_CHARS7] = m[W1_TT7] = 0; return 0; }
    show7(talk[n - 1], 3, m[W1_CHARS7], 48, 24, 0x30, 0);
    if (m[W1_CHARS7] < all) {                            /* a letter in 5 frames, the second text three times as fast; two a frame while a button is held */
        int c = m[W1_CHARS7], t = m[W1_TT7] + (n == 2 ? 3 : 1);
        if (next & 2) c += 2; else if (t >= 5) { ++c; t -= 5; }
        if (c >= all) { c = all; t = 0; }
        m[W1_CHARS7] = (uint8_t)c; m[W1_TT7] = (uint8_t)t;
        return 0;
    }
    if (++m[W1_TT7] < 180 && !(next & 1)) return 0;
    m[W1_TEXT7] = 4;                                     /* (black, until the next one or none) */
    return 1;
}
static void w1_next7(void) { if (WF(W1_TEXT7) && pl_alive()) WF(W1_NEXT7) |= (mm6_coop_down() & 0xC0 ? 1 : 0) | (mm6_coop_held() & 0xC0 ? 2 : 0); }   /* (once a frame for each player) */

/* ---- the fight ---- */
static int wf_dir7(const Obj *o) { return o->right ? 1 : -1; }
static void wf_face7(Obj *o) { const int d = player_x() - px(o->x); if (d) o->right = d > 0; }
static int wf_floor7(const Obj *o) { return solid7(o, -8, WF_FOOT7) || solid7(o, 7, WF_FOOT7); }
static void wf_land7(Obj *o) { o->y = (((px(o->y) + WF_FOOT7) & ~15) - WF_FOOT7) * 256; o->vy = 0; SFX7(tyakuti, 0x26); }
static void wf_fall7(Obj *o) { o->y += o->vy; if (o->vy < 28 * 64) o->vy += 64; }
/* sideways in a leap; a wall turns him round. W1_FWAY7: 1 to the right, 2 he moves */
static void wf_side7(Obj *o)
{
    const int way = WF(W1_FWAY7);
    if (way & 2) o->x += way & 1 ? 358 : -358;
    for (int y = -14; y <= 12; y += 13) if (solid7(o, way & 1 ? 9 : -10, y)) { WF(W1_FWAY7) = (uint8_t)(way ^ 1); return; }
}
/* the colours of his row while he charges (459BF8): the black, the white, the hair. Mega Man's (rockman.bmp, rows 3-7): the black, the blue, the light blue; his face has MM6's row */
static void wf_colours7(int t)
{
    static const uint8_t k[7][3] = {{0x0F, 0x30, 0x27}, {0x0F, 0x30, 0x27}, {0x16, 0x30, 0x27}, {0x26, 0x30, 0x27}, {0x28, 0x30, 0x27}, {0x27, 0x0F, 0x30}, {0x30, 0x27, 0x0F}};
    static const uint8_t last[3] = {0, 5, 6}, rival[7][3] = {{0x0F, 0x11, 0x2C}, {0x0F, 0x11, 0x2C}, {0x05, 0x11, 0x2C}, {0x15, 0x11, 0x2C}, {0x25, 0x11, 0x2C}, {0x11, 0x2C, 0x0F}, {0x2C, 0x0F, 0x11}};
    const int r = t < 30 ? 0 : t < 38 ? (t - 30) % 4 / 2 * 2 : t < 46 ? (t - 38) % 4 / 2 * 3 : t < 90 ? (t - 46) % 4 / 2 * 4 : last[(t - 90) % 6 / 2];
    const uint8_t face[3] = {k[r][0], 0x37, 0x13};
    put_colours(0x0379, (rival7() ? rival : k)[r]); put_colours(0x037D, rival7() ? rival[0] : face);   /* (his: for the bar) */
}
static void wf_uncharge7(void) { if (WF(W1_FCHARGE7) >= 90) mm6_music7_sfx_stop(SE7_chargeloop); WF(W1_FCHARGE7) = 0; wf_colours7(0); }
static void wf_shot7(Obj *o, int big)
{
    wf_face7(o);
    const int s = child_as(o, T_W1_FSHOT7, px(o->x) + (big ? o->right ? 21 : -21 : o->right ? 15 : -14), px(o->y) - 1, o->right, big ? WFS_BIG : WFS_SMALL);
    (void)s;
    WF(W1_FSHOOT7) = 15; WF(W1_FCOOL7) = 50;
}
static void wf_buster7(Obj *o)
{
    const int d = px(o->y) - 19 - (R(O_Y) - 16);         /* (his picture's y + 16 and Mega Man's own) */
    if (WF(W1_FCOOL7) || WF(W1_FCHARGE7) || !pl_alive() || abs(d) > 10) return;
    wf_shot7(o, 0); SFX7(buster, 0x23);
}
static int wf_big_shot7(void)                            /* a charged shot of the players' is on its way */
{
    for (int i = 1; i < FIRST_SLOT; ++i) if (R(O_TYPE + i) && (R(O_CLASS + i) & 15) >= 3 && !R(O_YPAGE + i)) return 1;
    return 0;
}
static void wf_leap7(Obj *o, int v, int sideways) { o->vy = -v * 64; WF(W1_FWAY7) = (uint8_t)((WF(W1_FWAY7) & 1) | (sideways ? 2 : 0)); wf_go7(o, WF_AIR); }
static int wf_v7(Obj *o) { return rnd(o) & 1 ? 24 : 20; }
static int wf_cell7(int base) { return WF(W1_FSHOOT7) ? base + 3 : base; }   /* 3 stands, 4 leaps, 5 has landed; + 3 shooting */
static void wf_hold7(Obj *o, int cell) { rival_hold7(o, cell, WF_RIVAL7); }
static void wf_end7(Obj *o)                              /* beaten (4B25B0) */
{
    for (int i = FIRST_SLOT; i <= LAST_SLOT; ++i) if (en_slot_kind(i) == T_W1_FSHOT7) { W(O_TYPE + i, 0); W(O_CLASS + i, 0); }
    wf_uncharge7(); W(0xDC, 0x1A);
    WF(W1_FSHOOT7) = WF(W1_FLAND7) = 0;
    const int up = !wf_floor7(o) || o->vy < 0;
    wf_go7(o, up ? WF_DOWNAIR : WF_DOWN);
}
static void ai_w1_forte7(Obj *o)
{
    uint8_t *m = ram7();
    const int p = R(O_XPAGE), page0 = W1_FORTE7 * 256, t = o->timer;
    if (o->phase == WF_WAIT) {
        harmless(o); o->hidden = 1;
        if (m[W1_OUT7]) { o->fate = 2; return; }
        if (CAM_X != page0 || p != W1_FORTE7 || !b5w_player_free() || R(O_YPAGE) || R(0x58) || R(0xF9) || w1_air7(o)) return;
        o->slot = b4w_to_slot8(o->slot);
        o->x = (page0 + WF_X7) * 256; o->y = 0; o->right = 0; o->hp = -1;
        for (int i = W1_TEXT7; i < W1_FEND7; ++i) m[i] = 0;
        SOUND(0x0C); wf_go7(o, WF_FALL);
        return;
    }
    if (b4w_moved_now(o)) { harmless(o); return; }
    const int fights = o->phase == WF_STAND || o->phase == WF_AIR;
    int cell = 3, next = t + 1;
    if (rival7() && !m[W1_FCHARGE7]) wf_colours7(0);      /* (the room has Bass's) */
    o->hidden = 0; o->flash = 0;
    if (!fights) { harmless(o); b2w_lock_input(1); }
    if (m[W1_FSHOOT7]) --m[W1_FSHOOT7];
    if (m[W1_FCOOL7]) --m[W1_FCOOL7];
    if (m[W1_FLAND7]) --m[W1_FLAND7];
    if (fights) {
        box(o, 1, 4, 24, 26);
        if (cs_hits7(o, C7_FORTE, WF_SAFE7) == 2) { harmless(o); W(0x0640, 0); b2w_lock_input(1); wf_end7(o); return; }
        if (m[W1_FCHARGE7]) {
            const int c = ++m[W1_FCHARGE7];
            if (c == 30) SFX7(charge, 0x29);
            if (c >= 90) SFX7(chargeloop, 0x29);
            if (c >= 204) m[W1_FCHARGE7] = 90 + (c - 90) % 6;
            wf_colours7(m[W1_FCHARGE7]);
        }
    }
    switch (o->phase) {
    case WF_FALL:
        cell = 0; o->y += 8 * 256;                       /* (through the ceiling) */
        if (px(o->y) >= 64 && wf_floor7(o)) { wf_land7(o); SFX7(teleportin, 0x2F); wf_go7(o, WF_FORM); return; }
        break;
    case WF_FORM: cell = t < 3 ? 1 : t < 6 ? 2 : 3; if (t >= 36) { wf_go7(o, WF_TALK); return; } break;
    case WF_TALK: if (w1_say7(1)) { wf_go7(o, WF_TALK2); return; } break;
    case WF_TALK2: if (w1_say7(2)) { m[W1_TEXT7] = 0; wf_go7(o, WF_BAR); return; } break;
    case WF_BAR: if (cs_fill7(o)) { m[W1_FN7] = 6; wf_go7(o, WF_STAND); return; } wf_hold7(o, 3); return;   /* (it counts o->timer) */

    case WF_STAND:
        if (m[W1_FN7] == 6) {                            /* the round's end: his charged shot, then a new round, to Mega Man */
            if (next == 10) { if (m[W1_FCHARGE7] >= 90) { wf_uncharge7(); wf_shot7(o, 1); SFX7(chargeshot, 0x25); } else wf_buster7(o); m[W1_FV7] = (uint8_t)wf_v7(o); }
            if (next >= 20) { m[W1_FN7] = 0; wf_face7(o); m[W1_FWAY7] = o->right; wf_leap7(o, m[W1_FV7], 1); return; }
        } else if (next == 10) {
            if (m[W1_FN7] == 4) { m[W1_FCHARGE7] = 25; m[W1_FV7] = (uint8_t)wf_v7(o); }
            wf_buster7(o);
            if (!m[W1_FSHOOT7]) { wf_leap7(o, m[W1_FV7], !wf_big_shot7()); return; }
        } else if (next >= 30) { wf_leap7(o, m[W1_FV7], 1); return; }
        cell = wf_cell7(m[W1_FLAND7] ? 5 : 3);
        break;
    case WF_AIR:
        wf_fall7(o);
        if (wf_floor7(o)) { wf_land7(o); ++m[W1_FN7]; m[W1_FLAND7] = 3; wf_go7(o, WF_STAND); cell = wf_cell7(5); next = 0; break; }
        wf_side7(o); wf_buster7(o);
        cell = wf_cell7(4);
        break;

    case WF_DOWN:                                        /* he goes to the right side, there he gives up */
        if (m[W1_FN7] == 6 || px(o->x) > page0 + 192) { if (next >= 5) { wf_face7(o); wf_go7(o, WF_WORN); return; } }
        else if (next >= 10) { m[W1_FWAY7] = 3; o->right = 1; o->vy = -(m[W1_FV7] ? m[W1_FV7] : 24) * 64; wf_go7(o, WF_DOWNAIR); return; }
        break;
    case WF_DOWNAIR:
        wf_fall7(o); cell = 4;
        if (wf_floor7(o)) { wf_land7(o); if (m[W1_FN7] < 6) ++m[W1_FN7]; wf_go7(o, WF_DOWN); return; }
        wf_side7(o);
        break;
    case WF_WORN: cell = 9 + t / 5 % 5; if (t >= 60) { wf_go7(o, WF_TALK3); return; } break;
    case WF_TALK3: cell = 9 + t / 5 % 5; next = (t + 1) % 25; wf_face7(o); if (w1_say7(3)) { m[W1_TEXT7] = 0; SFX7(teleportout, 0x2F); wf_go7(o, WF_UNFORM); return; } break;
    case WF_UNFORM: cell = t < 3 ? 2 : t < 6 ? 1 : 0; if (t >= 6) { wf_go7(o, WF_RISE); return; } break;
    case WF_RISE: cell = 0; o->y -= 8 * 256; if (px(o->y) <= 8) { o->y = 8 * 256; o->hidden = 1; wf_go7(o, WF_GONE); return; } break;
    default:                                             /* WF_GONE */
        o->hidden = 1;
        if (t < 10) break;
        W(0x0642, 0); b2w_lock_input(0); W(0xDC, 0x01); m[W1_OUT7] = 1; o->fate = 2;
        if (rival7()) { put_colours(0x0379, col7(T_W1_FORTE7, 2)); put_colours(0x037D, col7(T_W1_FORTE7, 3)); }
        return;
    }
    o->timer = next;
    if (o->phase >= WF_DOWN && o->phase <= WF_WORN && next % 8 == 0) { child_as(o, T_W1_FSHOT7, px(o->x) - 16 + (rnd(o) & 15), px(o->y) - 19 + (R(0xE3) & 15), 0, WFS_BOOM); SFX7(explosion, 0x27); }
    wf_hold7(o, cell);
    if (fights && R(0x0640)) { const int f = (WF_SAFE7 - R(0x0640)) % 9 / 3; o->flash = 0; if (f == 1) wf_hold7(o, 14); else if (f == 2) o->hidden = 1; }
}
/* TForteBuster 4B27B4, TForteShot 4B28D8 */
static void ai_w1_fshot7(Obj *o)
{
    const int t = o->timer, w = wf_dir7(o);
    if (o->phase == WFS_BOOM) { harmless(o); o->hidden = 1; o->fate = 5; return; }
    if (!master_alive(T_W1_FORTE7)) { o->fate = 2; o->hidden = 1; return; }
    const int big = o->phase == WFS_BIG;
    shot_box(o, big ? 4 : 2, big ? 32 : 15, big ? 22 : 6);
    rival_hold7(o, !big ? 6 : t < 12 ? t / 2 : 3 + (t - 12) / 2 % 3, WFS_RIVAL7);
    o->x += (big ? 5 : 4) * 256 * w; o->timer = t >= 17 ? 12 : t + 1;
    if (en_offscreen(o)) o->fate = 2;
}
