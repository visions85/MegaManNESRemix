/* [WPOSE] A weapon's own pose (issues 87, 89 and 95). MM6 has one picture for all of them, the buster's; the games the weapons are from:
 *
 *  - throw, an open hand: MM2's fire_weapon_finish with weapon_fire_dir 3 (Metal Blade, Time Stopper, Items 1-3), MM3's Shadow Blade
 *    (its pose + 2), MM4's $33 = 2 (Rain Flush, Pharaoh Shot, Balloon), MM1's anim $6E / $6F (Rolling Cutter, Super Arm, Hyper Bomb) and
 *    MM10's pose rows 14 15 16 17 (Rebound Striker, Screw Crusher, Ballade Cracker). MM5, MM9 and MM10's others only shoot.
 *    The pictures are one and the same in MM2, MM3 and MM4 (MM1's standing one differs by 4 dots), and MM9's set $140 has them dot for
 *    dot as frames 12-14: so they come from there, with its running ones, 15-17. (MM1-4 show the standing one on his run, and MM2 stops him.)
 *    Without his helmet and as Bass he has the same frames in his own set (mm6_bass.c), Proto Man in his sheet (mm6_proto.c).
 *  - punch: MM3's Hard Knuckle, anims $AA ground, $AB air, $AD ladder: an arm without its hand, which is what flies.
 *  - spin: MM3's Top Spin, anim $A3: four pictures of 3 frames; the second and fourth have lines around him.
 *  - the Slash Claw's stroke, and both arms out (Wild Coil, Junk Shield, Scorch Wheel): MM7's, mm6_wpose7.c.
 *  - the Wire: MM4's four, looking up at the ceiling (Up, as he stands with it in hand), the throw, hanging and shooting as he hangs (3C:$82A9, $8ECC, $858D).
 *    The others stand as ever for the first two and hang in the picture of their jump, which is what MM4's is drawn from too.
 *  - wet concrete: MM9's $800AF8CC, motion $19 of set $140 (picture 18, the one of his hurt) in colour set 15 ($8027EC98). Issue 96.
 *  MM3's two are of Mega Man alone. The others punch with their open hand, and spin as they did, mirrored, with MM3's lines.
 *
 * MM3's pictures are read from the player's ROM by its own tables: anim -> count, ticks, frame ids ($8000 / $8080); id -> pieces - 1 and
 * layout, tile and attribute each ($8100 / $8200); layout -> y, x each ($BE00 / $BF00).
 *
 * They come and go between MM6's own pictures of him, so they have to sit where those do (issue 135; measured against MM6's shooting ones, whose
 * body is the same dot for dot, and its hurt one): a dot lower than in MM3 and MM9, but for MM9's in the air, and its running ones two dots further ahead too.
 * (Without his helmet and as Bass he is of MM9's and MM10's sets altogether, and stays as he is there.) */
#include "mm6_wpose.h"
#include "mm6_wpose7.h"
#include "mm6_bass.h"
#include "mm6_coop.h"
#include "mm6_crossover.h"
#include "mm6_enemies_ai.h"
#include "mm6_keep.h"
#include "mod_runtime.h"
#include <string.h>

enum { STOPS = 0x80 };                         /* in S[].type: MM2's (player_set_max_speed, 0E:$880D: weapon_fire_dir 3 on the ground = speed 0) */
enum { STATE = 0x94, POSE_LEFT = 0x97, POSING = 0x98, ADAPTOR = 0x9B };
static struct { uint8_t type, left; } S[2];    /* by seat: whose pose it is, and $97 as it was last seen */
NES_MOD_CONSTRUCTOR(keep_wpose) { MM6_KEEP("mm6.wpose", S); }

static int type_of(int k)
{
    switch (k) {
    case 12: return MM6_WPOSE_FIST;
    case 6: case 7: case 20: case 21: case 22:                 /* MM2 */
    case 16:                                                   /* MM3 */
    case 24: case 26: case 32:                                 /* MM4 */
    case 43: case 44: case 46:                                 /* MM1 */
    case 63: case 67: case 68:                                 /* MM10 */
        return MM6_WPOSE_THROW;
    case 72: return MM6_WPOSE_CLAW;                            /* MM7 */
    case 70: return MM6_WPOSE_COIL;
    case 74: case 75: return MM6_WPOSE_ARMS;
    default: return MM6_WPOSE_NONE;
    }
}
int mm6_wpose_frames(void)
{
    const int k = S[mm6_coop_seat() & 1].type & ~STOPS;
    return k == MM6_WPOSE_CLAW ? 20 : k == MM6_WPOSE_COIL ? 18 : k == MM6_WPOSE_ARMS ? 24 : 0x10;
}
void mm6_wpose_fired(int k)
{
    const int seat = mm6_coop_seat() & 1;
    S[seat].type = (uint8_t)(type_of(k) | (k == 6 || k == 7 || (k >= 20 && k <= 22) ? STOPS : 0)); S[seat].left = (uint8_t)mm6_wpose_frames();
}
/* $97 counts down from $10. It went up with no word from mm6_wpose_fired: MM6 fired a weapon of its own, or the buster (the X button) */
int mm6_wpose_now(void)
{
    const int seat = mm6_coop_seat() & 1, left = R(POSE_LEFT);
    if (!R(POSING) || left > S[seat].left) S[seat].type = MM6_WPOSE_NONE;
    S[seat].left = (uint8_t)left;
    return S[seat].type & ~STOPS;
}
int mm6_wpose_stops(void)
{
    const int k = mm6_wpose_now();
    return k >= MM6_WPOSE_CLAW ? 2 : k == MM6_WPOSE_THROW && (S[mm6_coop_seat() & 1].type & STOPS);
}

/* ---- the pictures ---- */
static uint8_t s_pic[MM6_WPOSE_SIT][MM6_BASS_W * MM6_BASS_W];
static int s_loaded;                           /* 0 not tried, 1 there, 2 only MM9's (no MM3), -1 no MM9 files */
static int mm3_picture(const uint8_t *d, int anim, int at, int bank, uint8_t *pic)
{
#define PRG(b, a) d[(b) * 0x2000 + ((a) & 0x1FFF)]
#define ANIM(a) PRG((a) < 0xA000 ? 0x1B : 0x19, a)
    const int seq = ANIM(0x8000 + (anim & 0x7F)) | ANIM(0x8080 + (anim & 0x7F)) << 8, id = ANIM(seq + 2 + at);
    const int fr = ANIM(0x8100 + id) | ANIM(0x8200 + id) << 8, n = ANIM(fr), set = n & 0x80 ? 0x14 : 0x19;
    const int lay = PRG(set, 0xBE00 + ANIM(fr + 1)) | PRG(set, 0xBF00 + ANIM(fr + 1)) << 8;
    int dots = 0;
    for (int i = n & 0x7F; i >= 0; --i) {                      /* (the first is in front) */
        const int t = ANIM(fr + 2 + 2 * i), a = ANIM(fr + 3 + 2 * i), y = (int8_t)PRG(set, lay + 2 * i), x = (int8_t)PRG(set, lay + 2 * i + 1);
        const uint8_t *c = d + 0x40000 + (t < 0x40 ? t * 16 : t < 0x80 ? bank * 0x400 + (t - 0x40) * 16 : 0x2000 + (t - 0x80) * 16);
        for (int b = 0; b < 64; ++b) {
            const int u = b & 7, v = b >> 3, sv = a & 0x80 ? 7 - v : v, su = a & 0x40 ? u : 7 - u;
            const int col = (c[sv] >> su & 1) | (c[sv + 8] >> su & 1) << 1, px = MM6_BASS_OX + x + u, py = MM6_BASS_OY - 9 + y + v;
            if (!col || px < 0 || px >= MM6_BASS_W || py < 0 || py >= MM6_BASS_W) continue;
            pic[py * MM6_BASS_W + px] = (uint8_t)(a & 3 && col > 1 ? col + 4 : col);   /* his face: white 6, skin 7 */
            ++dots;
        }
    }
    return dots;
#undef ANIM
#undef PRG
}
static void move(uint8_t *pic, int ahead, int down)   /* (he faces left; there is room at the edges) */
{
    const int by = down * MM6_BASS_W - ahead;
    memmove(pic + by, pic, (size_t)(MM6_BASS_W * MM6_BASS_W - by));
    memset(pic, 0, (size_t)by);
}
static int load(void)
{
    const uint8_t *d = en_mm3();
    if (!mm6_bass_pictures(0x140, MM6_WPOSE_FRAMES, s_pic)) return -1;
    for (int i = 12; i <= 18; ++i) if (i != 13) move(s_pic[i], i >= 15 && i <= 17 ? 2 : 0, 1);   /* (13: in the air; 15-17: running) */
    if (!d) return 2;
    static const uint8_t punch[3] = {0xAA, 0xAB, 0xAD};
    for (int i = 0; i < 3; ++i) if (!mm3_picture(d, punch[i], 0, 3, s_pic[MM6_WPOSE_PUNCH + i])) return 2;
    for (int i = 0; i < 4; ++i) if (!mm3_picture(d, 0xA3, i, 7, s_pic[MM6_WPOSE_SPIN + i])) return 2;
    /* the lines: the light dots beside him in the second */
    for (int i = 0; i < MM6_BASS_W * MM6_BASS_W; ++i) {
        const int x = i % MM6_BASS_W - MM6_BASS_OX;
        if (s_pic[MM6_WPOSE_SPIN + 1][i] == 2 && (x < -5 || x > 4)) s_pic[MM6_WPOSE_SWIRL][i] = 2;
    }
    return 1;
}
/* MM1's (6:$8000 frame -> pieces, layout, tile and attribute each; $82AA layout -> places; $833A y, $843A x), of the tiles its stage puts in
 * ($8D00: count, page and pages each): anim $13's one frame, $07; and the anims two after his stand, step, run and jump ($02, $05, $08, $0B),
 * which the draw shows while anim_ctrl is $2F, as it is with a block in his hands (guts_flight, 05:$A5D3) */
static const uint8_t *mm1_picture(int n)
{
    enum { N = MM6_WPOSE_WIRE - MM6_WPOSE_SIT };
    static const uint8_t anim[N] = {0x13, 0x02, 0x05, 0x08, 0x08, 0x08, 0x0B}, at_[N] = {0, 0, 1, 0, 1, 2, 0};
    static uint8_t pics[N][MM6_BASS_W * MM6_BASS_W], chr[0x1000];   /* ROM cache (no state) */
    static int8_t had[N];
    if (n < 0 || n >= N) return NULL;
    uint8_t *const pic = pics[n];
    if (had[n] || !mm6_crossover_mm1()) return had[n] > 0 ? pic : NULL;
#define W6(a) (unsigned)(en1_rd(6, a) | en1_rd(6, (a) + 1) << 8)
    unsigned at = 0;
    for (unsigned k = 0; k < en1_rd(5, 0x8D00) && at < sizeof chr; ++k) {
        const unsigned ref = en1_rd(5, 0x8D01 + 2 * k), n = en1_rd(5, 0x8D02 + 2 * k) * 256u;
        for (unsigned i = 0; i < n && at < sizeof chr; ++i) chr[at++] = en1_rd(ref & 3, 0x8000 + (ref >> 2) * 256u + i);
    }
    const unsigned fr = W6(0x8000 + 2u * en1_rd(6, W6(0x8186 + 2u * anim[n]) + 1 + at_[n]));
    const unsigned lay = W6(0x82AA + 2 * en1_rd(6, fr + 1));
    int dots = 0;
    for (int i = en1_rd(6, fr) - 1; i >= 0; --i) {            /* (the first is in front) */
        const int t = en1_rd(6, fr + 2 + 2 * (unsigned)i), a = en1_rd(6, fr + 3 + 2 * (unsigned)i), c = en1_rd(6, lay + (unsigned)i);
        const int y = (int8_t)en1_rd(6, 0x833A + (unsigned)c), x = (int8_t)en1_rd(6, 0x843A + (unsigned)c);
        for (int b = 0; b < 64; ++b) {
            const int u = b & 7, v = b >> 3, sv = a & 0x80 ? 7 - v : v, su = a & 0x40 ? u : 7 - u;
            const int col = (chr[t * 16 + sv] >> su & 1) | (chr[t * 16 + sv + 8] >> su & 1) << 1;
            const int px = MM6_BASS_OX + x + u, py = MM6_BASS_OY - 9 + y + v;
            if (!col || px < 0 || px >= MM6_BASS_W || py < 0 || py >= MM6_BASS_W) continue;
            pic[py * MM6_BASS_W + px] = (uint8_t)(col == 3 ? 1 : (a & 3 ? 5 : 1) + col);   /* MM1's colours: light, dark, line; his face: white, skin, line */
            ++dots;
        }
    }
#undef W6
    had[n] = dots ? 1 : -1;
    return dots ? pic : NULL;
}
/* MM4's for the Wire, sub-types $38-$3B of type 0 ($DFFA: the bank; $BE00 / $BF00 sub-type -> frames - 1, ticks, frame ids; $B800 / $BA00 id -> pieces - 1,
 * layout, tile and attribute each; $BC00 / $BD00 layout -> y, x each), of his tiles and the Wire's own page ($90-$9F) */
static const uint8_t *mm4_picture(int n)
{
    static uint8_t pics[4][MM6_BASS_W * MM6_BASS_W];           /* ROM cache (no state) */
    static int8_t had[4];
    const uint8_t *d = en_mm4();
    if (n < 0 || n >= 4) return NULL;
    if (had[n] || !d) return had[n] > 0 ? pics[n] : NULL;
#define PRG(b, a) d[(unsigned)(b) * 0x2000 + ((a) & 0x1FFF)]
#define HI(a) PRG(bank, a)
#define ANY(a) PRG((a) < 0xA000 ? bank - 1 : bank, a)
    const int bank = PRG(0x3E, 0xDFFA), seq = HI(0xBE38 + n) | HI(0xBF38 + n) << 8, id = ANY(seq + 2);
    const int fr = HI(0xB800 + id) | HI(0xBA00 + id) << 8, lay = HI(0xBC00 + ANY(fr + 1)) | HI(0xBD00 + ANY(fr + 1)) << 8;
    int dots = 0;
    for (int i = ANY(fr) & 0x1F; i >= 0; --i) {                /* (the first is in front) */
        const int t = ANY(fr + 2 + 2 * i), a = ANY(fr + 3 + 2 * i), y = (int8_t)ANY(lay + 2 * i), x = (int8_t)ANY(lay + 2 * i + 1);
        const uint8_t *c = d + (t < 0x90 ? t * 16 : 0x7000 + (t - 0x90) * 16);
        for (int b = 0; b < 64; ++b) {
            const int u = b & 7, v = b >> 3, sv = a & 0x80 ? 7 - v : v, su = a & 0x40 ? u : 7 - u;
            const int col = (c[sv] >> su & 1) | (c[sv + 8] >> su & 1) << 1, px = MM6_BASS_OX + x + u, py = MM6_BASS_OY - 9 + y + v;
            if (!col || px < 0 || px >= MM6_BASS_W || py < 0 || py >= MM6_BASS_W) continue;
            pics[n][py * MM6_BASS_W + px] = (uint8_t)(a & 3 && col > 1 ? col + 4 : col);   /* his face: white 6, skin 7 */
            ++dots;
        }
    }
#undef ANY
#undef HI
#undef PRG
    had[n] = dots ? 1 : -1;
    return dots ? pics[n] : NULL;
}
const uint8_t *mm6_wpose_picture(int pose)
{
    if (pose >= MM6_WPOSE_WIRE) return mm4_picture(pose - MM6_WPOSE_WIRE);
    if (pose >= MM6_WPOSE_SIT) return mm1_picture(pose - MM6_WPOSE_SIT);
    if (!s_loaded) s_loaded = load();
    return s_loaded > 0 && pose >= 0 && pose < (s_loaded == 1 ? MM6_WPOSE_SIT : MM6_WPOSE_FRAMES) ? s_pic[pose] : NULL;
}

/* ---- which one ---- */
int mm6_wpose_stone(void) { return R(0x0371) == MM6_STONE_LINE && R(0x0372) == MM6_STONE && R(0x0373) == MM6_STONE; }
int mm6_wpose_body(Mm6ProtoBody *b)
{
    static const uint8_t run[4] = {15, 16, 17, 16}, carry[4] = {2, 3, 4, 3};
    const int type = mm6_wpose_now(), stone = mm6_wpose_stone(), spin = stone ? -1 : mm6_wpn3_top_phase(), kind = R(STATE), wire = stone ? 0 : mm6_wpn4_wire_pose();
    int pose;
    if (R(ADAPTOR) || mm6_proto_beaming() || (mm6_controls_hurt() && !stone) || R(0x03A0) != 4 || R(0x03E5) >= 28) return 0;
    if (stone) pose = 18;
    else if (mm6_boss1_guts_stunned() && mm6_wpose_picture(MM6_WPOSE_SIT)) pose = MM6_WPOSE_SIT;
    else if (spin >= 0) pose = MM6_WPOSE_SPIN + spin;
    else if (wire) pose = MM6_WPOSE_WIRE + wire - MM6_WIRE_LOOK;
    else if (type == MM6_WPOSE_NONE || kind == 3) return 0;    /* (3: the slide) */
    else if (type == MM6_WPOSE_FIST) pose = MM6_WPOSE_PUNCH + (kind == 7 ? 1 : kind == 4 || kind == 5 ? 2 : 0);
    else pose = kind == 7 ? 13 : kind == 4 || kind == 5 ? 14 : kind == 2 ? run[R(0x0510) >> 1 & 3] : 12;
    if (pose >= 12 && pose <= 17 && kind != 4 && kind != 5 && mm6_wpn1_arm_holds()) {   /* a Guts block: his hand goes up to it, it was on his head */
        const int up = MM6_WPOSE_CARRY + (kind == 7 ? 5 : kind == 2 ? carry[R(0x0510) >> 1 & 3] : kind == 1 ? 1 : 0);
        if (mm6_wpose_picture(up)) pose = up;
    }
    if (!mm6_wpose_picture(pose)) return 0;
    memset(b, 0, sizeof *b);
    b->who = MM6_BODY_POSE; b->active = 1; b->pose = (uint8_t)pose;
    b->x = (uint8_t)(R(0x0486) - R(0xF7)); b->y = (uint8_t)(R(0x04CB) - R(0xF9));
    b->right = (uint8_t)(spin >= 0 ? mm6_wpn3_top_right() : (R(0x03B7) & 0x40) != 0);
    b->flipped = (R(0x03B7) & 0x80) != 0 || mm6x_player_upside(); b->behind = (R(0x03B7) & 0x20) != 0;
    b->weapon = R(0x0699);
    for (int i = 0; i < 8; ++i) b->palette[i] = R(0x0370 + i);
    return 1;
}
void mm6_wpose_swirl(Mm6ProtoBody *b)
{
    const int spin = b->active == 1 && b->who != MM6_BODY_POSE ? mm6_wpn3_top_phase() : -1;
    if (spin >= 0 && spin & 1 && mm6_wpose_picture(MM6_WPOSE_SWIRL)) b->native_palette |= MM6_BODY_SWIRL;
}
