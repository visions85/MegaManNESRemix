/* [MM7] Slash Man's stage: the cage with Beat (TJail $482FB8; mm6_e7_slash.h takes this in), in the room over the last tree. It hangs from seven links
 * and shots bounce off it; each gives it a push of 20 (60 at most) the way it flies, and it swings: v / 300 rad a frame about the upright, v one less
 * each frame, a fifth less near the middle. A full charge breaks it: it falls (1/4 px a frame faster, 7 at most), blinking, bounces once at 3 px and is
 * gone below; then Beat flies off, swaying. There he is Mega Man's from then on; here he leaves three of Beat's calls (mm6_shop.h).
 * At rest it is drawn into the background, dark inside (forty-eight sprites are too many for long), with Beat before it, the bars cut out of his picture
 * ("beat_jail", made from beat.bmp and jail.bmp in mm6_rm7fc.c). While it swings or falls it is sprites. */
enum { JL7_HOW = 37, JL7_AL, JL7_AH, JL7_V, JL7_DL, JL7_DH };   /* ram7: 0 at rest, 1 it swings, 2 it falls, 3 gone; angle * 300; v; fallen px * 4 */
enum { JL_BEAT = 1, JL_AWAY, JL_BACK, JL_UP, JL_LINK = 0x98, JL_CAGE = 0xA0, JL7_X = 28 * 256 + 96, JL7_Y = 48, JL_BASS = 12 };
enum { JLF_BARS = 0, JLF_BEAT = 8, JLF_CAGE = 12, JLF_LINK = 13 };
static int jl_word7(int at) { return (int16_t)(ram7()[at] | ram7()[at + 1] << 8); }
static void jl_put7(int at, int v) { ram7()[at] = (uint8_t)v; ram7()[at + 1] = (uint8_t)(v >> 8); }
/* r px along the chain from where it is fixed: how far to the right, or down */
static int jl_way7(int r, int down)
{
    const int t = jl_word7(JL7_AL) * 191 / 100 + (down ? 0 : 900) + 3600, d = t / 50, m = t % 50;   /* (tenths of a degree from the upright) */
    return r * (sl_cos7(d) * (50 - m) + sl_cos7(d + 1) * m) / (50 * 256);
}
static int jl_cagex7(void) { return JL7_X + jl_way7(32, 0) + 32; }
static int jl_cagey7(void) { return JL7_Y + jl_way7(32, 1) + 24 + jl_word7(JL7_DL) / 4; }
static void ai_sl_jail7(Obj *o)
{
    uint8_t *m = ram7();
    if (o->phase >= JL_LINK) {                           /* links and cage: where the rest of it is */
        const int i = o->phase - JL_LINK, cage = o->phase == JL_CAGE;
        harmless(o);
        if (m[JL7_HOW] == 3 || (cage && !m[JL7_HOW])) { o->fate = 2; o->hidden = 1; return; }
        o->right = 0;
        en_hold(o, cage ? JLF_CAGE : JLF_LINK);
        const int x = cage ? jl_cagex7() : JL7_X + 32 + jl_way7(5 * i, 0), y = cage ? jl_cagey7() : JL7_Y + jl_way7(5 * i, 1) - 1 + jl_word7(JL7_DL) / 4;
        o->x = x * 256; o->y = (y < 4 ? 4 : y > 236 ? 236 : y) * 256;
        o->hidden = y > 236 || (m[JL7_HOW] == 2 && R(0xF3) >> 2 & 1);
        return;
    }
    if (!o->phase) {
        if (m[JL7_HOW] == 3) { o->fate = 2; o->hidden = 1; return; }
        o->phase = JL_BEAT; o->timer = 0; o->vx = o->vy = 0;
        for (int i = 0; i < 7; ++i) child(o, JL7_X + 32, JL7_Y + 5 * i, 0, JL_LINK + i);
        if (m[JL7_HOW]) child(o, jl_cagex7(), jl_cagey7(), 0, JL_CAGE);
    }
    static const uint8_t fly[10] = {2, 1, 0, 2, 1, 0, 2, 1, 0, 3};
    const int frame = fly[R(0xF3) / 6 % 10];
    const uint8_t v = R(O_INBOX + o->slot);
    W(O_INBOX + o->slot, 0);
    if (o->phase == JL_BEAT) {
        int a = jl_word7(JL7_AL), s = (int8_t)m[JL7_V], y = jl_word7(JL7_DL);
        if (m[JL7_HOW] < 2) {
            o->cls = CLS_DEFLECT; o->hitbox = (uint8_t)en_hitbox(64, 48);
            if (v && en_trace()) fprintf(stderr, "[jail7] hit $%02X by weapon %d\n", v, mm6_weapons_selected());
            if (v && v != 0x20 && v != 0x30 && v != 0x40) {
                if (!m[JL7_HOW]) child(o, px(o->x), px(o->y), 0, JL_CAGE);
                m[JL7_HOW] = 1;
                /* (Bass has no charge, and of his other weapons none gets through to it: JL_BASS of his shots break it, o->timer) */
                if (mm6_bass_selected() && o->timer < JL_BASS) ++o->timer;
                if ((v >> 4 == 1 && (v & 15) >= 3) || o->timer == JL_BASS) { m[JL7_HOW] = 2; o->vy = 0; o->aux = 0; SFX7(shatter, 0x35); }
                else s = player_x() < px(o->x) ? (s - 20 < -60 ? -60 : s - 20) : s + 20 > 60 ? 60 : s + 20;
            }
            if (m[JL7_HOW] == 1) {
                s += (a < 0) - (a > 0);
                a += s;
                if (a > 471) a = 471; else if (a < -471) a = -471;
                if (abs(a) < 15) { if (abs(s) < 2) { s = a = 0; m[JL7_HOW] = 0; } else s = s * 8 / 10; }
            }
            jl_put7(JL7_AL, a); m[JL7_V] = (uint8_t)s;
            o->x = jl_cagex7() * 256; o->y = jl_cagey7() * 256;
            o->right = player_x() >= px(o->x) - 16;
            en_hold(o, JLF_BARS + frame + (o->right ? 0 : 4));
            return;
        }
        harmless(o);
        y += o->vy;                                      /* (o->vy: quarters of a px) */
        if (o->vy < 28) ++o->vy;
        jl_put7(JL7_DL, y);
        if (!o->aux && solid7(o, 0, jl_cagey7() + 23 - px(o->y))) { o->aux = 1; o->vy = -12; }
        if (jl_cagey7() > 240 + 88) { m[JL7_HOW] = 3; o->phase = JL_AWAY; o->timer = 0; o->vx = 0; }
        en_hold(o, JLF_BEAT + frame);
        return;
    }
    /* free */
    harmless(o);
    en_hold(o, JLF_BEAT + frame);
    const int t = o->timer++;
    o->right = o->phase == JL_BACK;
    o->x += (o->right ? 16 : -16) * o->vx;
    o->y -= o->phase == JL_UP ? 0x100 : 0x80;
    if (o->phase == JL_UP) {
        ++o->vx;
        if (px(o->y) < 6) { o->fate = 2; o->hidden = 1; mm6_shop_beat_calls(); SFX7(oneup, 0x37); }
    } else if (o->phase == JL_AWAY) { o->vx += t < 15 ? 1 : -1; if (t >= 31) { o->vx = 0; o->timer = 0; o->phase = JL_BACK; } }
    else { o->vx += t < 23 ? 1 : -1; if (t >= 55) { o->vx = 0; o->timer = 0; o->phase = JL_UP; } }
}

/* ---- at rest: 4 x 3 cells of page 28 ---- */
enum { JLC_X = 6, JLC_Y = 5, JLC_TILES = 48 };
static int jl_here7(int page) { return (page == 27 || page == 28) && !ram7()[JL7_HOW]; }
static void jl_make7(uint8_t tile[][16])
{
    int w = 0, h = 0;
    const uint8_t *px_ = mm6_rm7_sheet("jail", &w, &h);
    for (int i = 0; i < JLC_TILES; ++i) for (int q = 0; q < 64; ++q) {
        const int x = i % 8 * 8 + (q & 7), y = i / 8 * 8 + (q >> 3), p = px_ && w >= 64 && h >= 48 ? px_[y * w + x] : 255, c = p & 0x3F;
        const int v = p == 255 || c == 0x0F ? 0 : c == 0x20 || c == 0x30 ? 1 : 2;   /* row 3 of that page: black, $30, $33 */
        tile[i][q >> 3] |= (uint8_t)((v & 1) << (7 - (q & 7))); tile[i][8 + (q >> 3)] |= (uint8_t)((v >> 1) << (7 - (q & 7)));
    }
}
