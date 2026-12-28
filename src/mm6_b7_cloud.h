/* [MM7] Cloud Man (TCloudMan $466288; mm6_e7_cloud.h's E7_CODE_OWN takes this in). 28 bars, 4 by touch, 2 by all his lightning. He is in slot 8 (phase =
 * move << 4 | what he shows), his lightning is T_CL_BOLT7 in the others. Each attack: thunder and a white flash, 21 frames later lightning from above,
 * which charges him for 36 frames (shots bounce off then). His moves, one after the other for good; heights are his picture's top in the room:
 *   1 up to 48, 2 px a frame, then 1; charged: a bolt at Mega Man (TCloudThunder1): down, 30 or 45 degrees to his side; on the floor it becomes four balls
 *   2 down to 144 on the floor; charged: rain, and a storm to the left or to the right for as long as moves 2 and 3 last (cl_wind7)
 *   3 on the floor, twice: charged: four balls (TCloudThunder2) along the floor, two each way, at 6 and at 2 1/2 px a frame, as far as there is floor
 *   4 up to 132, the storm is over; 300 frames to and fro over the floor, to where Mega Man is; down again
 * The floor ends on both sides, and its left end falls (TCloudAsiba). In the demake the room is 384 px wide, here 256: 8 cells out of the middle are left out. */
enum { CS_IDLE7, CS_CHARGE7, CS_POINT7, CS_ARMS7 };
enum { CL_PICY7 = 41 };                                  /* his place is this far under his picture's top in the room */
static void cl_show7(Obj *o, int what) { o->phase = (o->phase & 0xF0) | what; o->timer = 0; }
static void cl_move7(Obj *o, int move)
{
    o->phase = move << 4 | CS_IDLE7; o->timer = 0; o->vx = 0; cl_set7(CL_BT7, 0); ram7()[CL_ZAP7] = 0;
    if (en_trace()) fprintf(stderr, "[cloud7] move %d\n", move);
}
static void cl_call7(const Obj *o) { if (cl_bolt7(o->stage, T_CL_BOLT7, px(o->x), 0, 1) < 0) ram7()[CL_ZAP7] = 1; }
/* the bolt at him (TCloudThunder1 $489D94): 6 px a frame; two pictures more follow it, 32 px behind each other. aux: how it slants, bit 2 to the left, bits 4-5 which of the three */
static void cl_strike7(const Obj *o)
{
    int x, y;
    en_player_pos(&x, &y);
    const int d = x - (px(o->x) - 8), a = abs(d) < 32 ? 0 : abs(d) <= 64 ? 1 : 2, left = a && d < 0;
    static const int16_t v[3][2] = {{0, 1536}, {768, 1330}, {1086, 1086}};
    for (int i = 0; i < 3; ++i) {
        const int s = child_as(o, T_CL_BOLT7, px(o->x) + (a && !left ? 8 : 0), px(o->y) + 27, !left, CB_BOLT7);
        if (s >= 0) { en_set_speed(s, left ? -v[a][0] : v[a][0], v[a][1]); W(O_AUX + s, a | left << 2 | i << 4); }
    }
}
static void cl_balls7(const Obj *o, int x, int y)        /* aux: twice its speed (TCloudThunder2 $48A854) */
{
    for (int i = 0; i < 4; ++i) {
        const int s = child_as(o, T_CL_BOLT7, x, y, i < 2, CB_ROLL7);
        if (s >= 0) W(O_AUX + s, i & 1 ? 5 : 12);
    }
}
static void ai_cl_bolt7(Obj *o)
{
    if (R(O_TYPE + 8) != 0x93 && !master_alive(T_CL_CLOUD7)) { o->fate = 2; o->hidden = 1; return; }
    if (o->phase == CB_FALL7 || o->phase == CB_IN7) { cl_bolt_run7(o); return; }
    const int f0 = run7(T_CL_BOLT7, "cloud_thunder"), t = o->timer, a = o->aux & 3, n = o->aux >> 4 & 3;
    switch (o->phase) {
    case CB_SPARK7: harmless(o); o->right = 0; en_hold(o, f0 + t / 4); if (++o->timer >= 24) { o->fate = 2; o->hidden = t >= 24; } return;   /* (TLightning) */
    case CB_BOLT7: {
        static const uint8_t cell[3] = {30, 6, 12}, w[3] = {16, 13, 18}, h[3] = {32, 32, 22};
        if (t < 200) ++o->timer;
        o->hidden = t * 6 < 32 * n;
        en_hold(o, f0 + cell[a] + t / 2 % 6);
        if (o->hidden) { harmless(o); return; }
        shot_box(o, 2, w[a], h[a]); en_move_free(o);
        const int side = solid7(o, -6, 0) || solid7(o, 6, 0), down = !side && solid7(o, 0, 8);
        if (!side && !down) return;
        if (n) { o->fate = 2; o->hidden = 1; return; }
        if (down) cl_balls7(o, px(o->x), px(o->y));
        SFX7(explosion, 0x27); o->fate = 5;
        return;
    }
    default:
        shot_box(o, 2, 30, 20); en_hold(o, f0 + 18 + t / 2 % 12);
        if (o->vy < o->aux) ++o->vy;                     /* (half px) */
        o->timer = (t + 1) % 24;
        o->x += (o->right ? 128 : -128) * o->vy;
        if (!solid7(o, 0, 8) || px(o->x) + 16 < CAM_X || px(o->x) - 16 > CAM_X + 256) { SFX7(explosion4, 0x27); o->fate = 5; }
    }
}
static void cl_man7(Obj *o)
{
    uint8_t *m = ram7();
    static const uint8_t idle[4] = {6, 7, 8, 7};
    const int T = cl_clock7(CL_BT7), y = px(o->y) - CL_PICY7, t = o->timer, what = o->phase & 15, move = o->phase >> 4;
    int next = T + 1, charged = 0;
    en_hold(o, what == CS_IDLE7 ? idle[t / 10 & 3] : what == CS_CHARGE7 ? 12 + t / 2 % 3 : what == CS_POINT7 ? 9 : t < 5 ? 15 : 16);
    o->timer = what == CS_IDLE7 ? (t + 1) % 40 : t < 200 ? t + 1 : t;
    if (move < 4) en_face_player(o);
    if (what == CS_IDLE7 && m[CL_ZAP7]) { cl_show7(o, CS_CHARGE7); m[CL_ZAP7] = 0; }
    if (what == CS_CHARGE7 && t >= 35) charged = 1;
    switch (move) {
    case 1:
        if (T == 30 && y >= 48) { o->y -= y <= 80 ? 256 : 512; next = T; break; }
        if (T == 31) cl_thunder7();
        if (T == 51) cl_call7(o);
        if (charged) { cl_show7(o, CS_POINT7); cl_strike7(o); }
        if (what == CS_POINT7 && T >= 119) { cl_move7(o, 2); return; }
        break;
    case 2:
        if (!T) { if (y < 144) { o->y += y < 112 ? 512 : 256; next = 0; } break; }
        if (T == 10) cl_thunder7();
        if (T == 31) cl_call7(o);
        if (charged) { cl_show7(o, CS_ARMS7); m[CL_SKY7] = CL_RAINS7; m[CL_WIND7] = (uint8_t)(rnd(o) & 1); }
        if (what == CS_ARMS7 && T > 150) { cl_move7(o, 3); return; }
        break;
    case 3:
        if (T == 10 || T == 160) cl_thunder7();
        if (T == 31 || T == 181) cl_call7(o);
        if (charged) { cl_show7(o, CS_ARMS7); cl_balls7(o, px(o->x) - 8, px(o->y) + 23); }
        if (what == CS_ARMS7 && T == 150) cl_show7(o, CS_IDLE7);
        if (what == CS_ARMS7 && T >= 300) { cl_move7(o, 4); return; }
        break;
    default:                                             /* (vx: 1/8 px a frame) */
        if (!T) { if (y > 132) { o->y -= 256; next = 0; } else { en_face_player(o); m[CL_SKY7] = CL_SUN7; } break; }
        if (T >= 300) { if (y >= 144) { cl_move7(o, 1); return; } o->y += y < 112 ? 512 : 256; next = T; break; }
        if (T % 60 == 0) en_face_player(o);
        if (o->right ? o->vx < 12 : o->vx > -12) o->vx += o->right ? 1 : -1;
        o->x += o->vx * 32;
        if (!solid7(o, -8, 55)) { o->x = (((px(o->x) - 8) & ~15) + 24) * 256; o->right = 1; o->vx = 0; }
        else if (!solid7(o, 7, 55)) { o->x = (((px(o->x) + 7) & ~15) - 7) * 256; o->right = 0; o->vx = 0; }
    }
    cl_set7(CL_BT7, next);
}
static void ai_cl_cloud7(Obj *o)
{
    if (!o->phase) { o->y = (144 + CL_PICY7) * 256; ram7()[CL_SKY7] = CL_SUN7; cl_move7(o, 1); }
    box(o, (o->phase & 15) == CS_CHARGE7 ? 6 : 1, 4, 32, 36);
    if (en_boss_hits(o) == 2) return;
    cl_man7(o);
    const int hurt = R(0x0640);
    o->flash = 0; o->hidden = 0;
    if (hurt) { const int f = (60 - hurt) / 3 % 3; if (f == 1) en_hold(o, 17); else if (f == 2) o->hidden = 1; }
}
/* His entrance ($4662BC), before MM6's falling (he is on the floor then): down from above, 4 px a frame, at the end 2; his cloud grows; thunder, lightning
 * strikes him, he is charged. CL_IN7: the part, CL_INH7: its frames. 1: still in it, his picture in *pic (-1 none) */
static int cl_intro7(int k, int *pic)
{
    uint8_t *m = ram7();
    const int t = m[CL_INH7];
    if (m[CL_IN7] == 5) return 0;
    if (t < 255) ++m[CL_INH7];
    W(O_X + 8, 160); W(O_XSUB + 8, 0); W(O_YSUB + 8, 0); W(O_FLAGS + 8, R(O_FLAGS + 8) & ~0x40);
    *pic = 0;
    int y = 144;
    switch (m[CL_IN7]) {
    case 0: y = -48; if (t >= 40) { m[CL_IN7] = 1; m[CL_INH7] = 0; } break;
    case 1: y = 4 * t - 48; if (y > 126) y = 126 + (t - 43) * 2; if (y >= 144) { y = 144; m[CL_IN7] = 2; m[CL_INH7] = 0; } break;
    case 2:
        *pic = t < 30 ? t / 5 : 6;
        if (t == 21) cl_thunder7();
        if (t == 41) { m[CL_ZAP7] = 0; if (cl_bolt7(k, T_CL_BOLT7, R(O_XPAGE + 8) << 8 | R(O_X + 8), 0, 1) < 0) m[CL_ZAP7] = 1; }
        if (t > 41 && (m[CL_ZAP7] || t > 120)) { m[CL_ZAP7] = 0; m[CL_IN7] = 3; m[CL_INH7] = 0; }
        break;
    case 3: *pic = 12 + t / 2 % 3; if (t >= 35) { m[CL_IN7] = 4; m[CL_INH7] = 0; } break;
    default: *pic = t < 60 ? 6 : t < 65 ? 7 : 8; if (t >= 70) { m[CL_IN7] = 5; W(O_Y + 8, 144 + CL_PICY7 - 1); return 0; }
    }
    y += CL_PICY7;
    if (y < 0) { y = 0; *pic = -1; }
    if (!m[CL_IN7]) *pic = -1;
    W(O_Y + 8, y);
    return 1;
}
