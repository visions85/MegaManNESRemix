/* [TURN] Round the rope on Tornado Man's platforms, for everybody (two F9 reports of 2027-01-02: Bass and the Rush armours turned into
 * Mega Man there). Five pictures each: 0 upright and a bit down, 1 the same from behind, 2 the back, 3 and 4 down again, back and front;
 * 2-4 upside down.
 *
 *  - Mega Man with his helmet: MM9's set $140, pictures 26-30. Alone the object draws them itself (mm6_enemies9x.c); with two players, who
 *    can both be on such a platform, everybody is drawn from here.
 *  - without it: the same of set $141 (mm6_hair_picture).
 *  - Proto Man: MM9's download 01 has him turning (o180.bin, f180.bin, pictures 27-31). It is the one download that is not asked for
 *    (mm6_files.c): without it his are made as the next ones'.
 *  - Bass, and Jet, Power and Super Mega Man: no game has them on such a platform (MM10's set $143 stops before it). They are put together
 *    here from strips of their own pictures, standing, on a ladder and at its top, and of set $140's: k_strip. No picture is in this
 *    file, only where each strip comes from and goes to. Proto Man in an armour: the same with the head of his own turn. Bass with the
 *    Treble Boost (he flies, but a platform he comes down on takes him round): his front in flight, and its wing on both sides of his back.
 *
 * Presentation only: no state of its own; the pictures are made once, from files that do not change. */
#include "mm6_turn.h"
#include "mm6_adapt.h"
#include "mm6_zero.h"
#include "mm6_bass.h"
#include "mm6_char.h"
#include "mm6_coop.h"
#include "mm6_enemies9x.h"
#include "cyc_mod.h"
#include <string.h>

#undef R
#define R(a) cyc_mod_peek((uint16_t)(a))
enum { W_ = MM6_BASS_W, OX = MM6_BASS_OX, OY = MM6_BASS_OY, HEAD = 0x80 };
enum { BASS, HAIR, PROTO, JET, POWER, SUPER, FORMS, ARMED = FORMS - JET, MEGA = FORMS + ARMED, FLYER };   /* ... + ARMED: Proto Man in it; FLYER: Bass with the Treble Boost */
typedef uint8_t Pic[W_ * W_];

/* Where the strips come from: the five pictures of set $140; his own standing, at a ladder, at its top, in flight */
enum { TURN, FRONT, BACK, ABOVE, FLIGHT };
/* lines from .. from + n - 1 and columns x0 .. x1 of it (its feet are line 1, its middle column 0), turned left to right first or not,
 * go to lines to .. and dx columns on; a later one is over an earlier one */
typedef struct { uint8_t form, pic, src; int8_t from, to, n, x0, x1, dx; uint8_t turned; } Strip;
static const Strip k_strip[] = {
    {BASS, 0, FRONT, -24, -13, 2, -32, 31, 0, 0}, {BASS, 0, FRONT, -21, -11, 2, -32, 31, 0, 0}, {BASS, 0, FRONT, -18, -9, 1, -32, 31, 0, 0}, {BASS, 0, FRONT, -16, -8, 7, -32, 31, 0, 0}, {BASS, 0, FRONT, -8, -1, 1, -32, 31, 0, 0}, {BASS, 0, FRONT, -6, 0, 1, -32, 31, 0, 0}, {BASS, 0, FRONT, -4, 1, 2, -32, 31, 0, 0}, {BASS, 0, TURN, 3, 3, 4, -32, 31, 0, 0},
    {BASS, 1, FRONT, -4, 0, 3, -32, 31, 0, 1}, {BASS, 1, TURN, 3, 3, 4, -32, 31, 0, 0}, {BASS, 1, ABOVE, -16, -11, 12, -32, 31, 0, 0},
    {BASS, 2, FRONT, -10, -10, 12, -32, 31, 0, 1}, {BASS, 2, BACK, -22, -22, 13, -6, 9, -1, 0},
    {BASS, 3, FRONT, -8, -3, 10, -32, 31, 0, 1}, {BASS, 3, BACK, -22, -12, 13, -6, 9, -1, 0},
    {BASS, 4, FRONT, -8, -3, 10, -32, 31, 0, 0}, {BASS, 4, FRONT, -24, -13, 1, -32, 31, 0, 0}, {BASS, 4, FRONT, -22, -12, 12, -32, 31, 0, 0},
    {FLYER, 0, FLIGHT, -26, -16, 16, -32, 31, 0, 0}, {FLYER, 0, FLIGHT, -9, 0, 2, -32, 31, 0, 0}, {FLYER, 0, FLIGHT, -5, 2, 1, -32, 31, 0, 0}, {FLYER, 0, TURN, 3, 3, 4, -32, 31, 0, 0},
    {FLYER, 1, FLIGHT, -18, -13, 13, 12, 21, -4, 0}, {FLYER, 1, FLIGHT, -18, -13, 13, -21, -12, 4, 1},   /* (1 to 3: Bass's over them) */
    {FLYER, 2, FLIGHT, -18, -17, 13, 12, 21, -4, 0}, {FLYER, 2, FLIGHT, -18, -17, 13, -21, -12, 4, 1},
    {FLYER, 3, FLIGHT, -18, -9, 13, 12, 21, -4, 0}, {FLYER, 3, FLIGHT, -18, -9, 13, -21, -12, 4, 1},
    {FLYER, 4, FLIGHT, -1, -2, 9, -32, 31, 0, 0}, {FLYER, 4, FLIGHT, -26, -17, 17, -32, 31, 0, 0},
    {JET, 0, TURN, -12, -12, 19, -32, 31, 0, 0}, {JET, 0, FRONT, -15, -8, 5, 5, 10, 0, 0}, {JET, 0, FRONT, -10, -4, 5, -32, 31, 0, 0},
    {JET, 1, TURN, -12, -12, 19, -32, 31, 0, 0}, {JET, 1, ABOVE, -18, -12, 9, -32, 31, 0, 0},
    {JET, 2, TURN, -22, -22, 24, -32, 31, 0, 0}, {JET, 2, BACK, -12, -11, 8, -3, 3, 0, 0},
    {JET, 3, ABOVE, -18, -9, 7, -32, 31, 0, 0}, {JET, 3, TURN, -11, -11, 18, -32, 31, 0, 0}, {JET, 3, BACK, -9, -1, 5, -3, 3, 0, 0},
    {JET, 4, FRONT, -15, -5, 5, 5, 10, 0, 0}, {JET, 4, TURN, -11, -11, 18, -32, 31, 0, 0},
    {POWER, 0, FRONT, -16, -9, 11, -32, 31, 0, 0}, {POWER, 0, TURN, -12, -12, 7, -6, 5, 0, 0}, {POWER, 0, TURN, 2, 2, 5, -32, 31, 0, 0},
    {POWER, 1, TURN, -12, -12, 19, -32, 31, 0, 0}, {POWER, 1, ABOVE, -18, -12, 10, -32, 31, 0, 0},
    {POWER, 2, FRONT, -16, -16, 18, -32, 31, 0, 1}, {POWER, 2, TURN, -11, -11, 5, -4, 4, 0, 0}, {POWER, 2, TURN, -22, -22, 11, -6, 6, 0, 0},
    {POWER, 3, TURN, -11, -11, 18, -32, 31, 0, 0}, {POWER, 3, FRONT, -16, -8, 11, -32, 31, 0, 1}, {POWER, 3, TURN, -11, -11, 10, -6, 5, 0, 0},
    {POWER, 4, TURN, -11, -11, 18, -32, 31, 0, 0}, {POWER, 4, FRONT, -16, -8, 11, -32, 31, 0, 0}, {POWER, 4, TURN, -11, -11, 10, -6, 5, 0, 0},
    {SUPER, 0, FRONT, -19, -10, 13, -32, 31, 0, 0}, {SUPER, 0, TURN, -12, -12, 7, -6, 5, 0, 0}, {SUPER, 0, TURN, 2, 2, 5, -32, 31, 0, 0},
    {SUPER, 1, TURN, -12, -12, 19, -32, 31, 0, 0}, {SUPER, 1, ABOVE, -21, -13, 11, -32, 31, 0, 0},
    {SUPER, 2, FRONT, -12, -12, 14, -32, 31, 0, 1}, {SUPER, 2, TURN, -22, -22, 11, -6, 6, 0, 0}, {SUPER, 2, ABOVE, -21, -18, 10, -32, 31, 0, 0},
    {SUPER, 3, TURN, -11, -11, 18, -32, 31, 0, 0}, {SUPER, 3, FRONT, -12, -4, 7, -32, 31, 0, 1}, {SUPER, 3, TURN, -11, -11, 10, -6, 5, 0, 0}, {SUPER, 3, ABOVE, -21, -7, 10, -32, 31, 0, 0},
    {SUPER, 4, TURN, -11, -11, 18, -32, 31, 0, 0}, {SUPER, 4, FRONT, -19, -10, 13, -32, 31, 0, 0}, {SUPER, 4, TURN, -11, -11, 10, -6, 5, 0, 0},
    {PROTO, 0, FRONT, -22, -12, 7, -32, 31, 0, 0}, {PROTO, 0, FRONT, -14, -5, 4, -32, 31, 0, 0}, {PROTO, 0, FRONT, -9, -1, 2, -32, 31, 0, 0}, {PROTO, 0, FRONT, -6, 1, 1, -32, 31, 0, 0}, {PROTO, 0, TURN, 2, 2, 5, -32, 31, 0, 0},
    {PROTO, 1, FRONT, -5, 0, 2, -32, 31, 0, 1}, {PROTO, 1, TURN, 2, 2, 5, -32, 31, 0, 0}, {PROTO, 1, ABOVE, -23, -12, 14, -32, 31, 0, 0},
    {PROTO, 2, FRONT, -10, -10, 12, -32, 31, 0, 1}, {PROTO, 2, BACK, -29, -22, 16, -8, 8, -3, 0},
    {PROTO, 3, FRONT, -3, 2, 5, -32, 31, 0, 1}, {PROTO, 3, BACK, -29, -11, 15, -8, 8, -3, 0},
    {PROTO, 4, FRONT, -3, 2, 5, -32, 31, 0, 0}, {PROTO, 4, FRONT, -22, -11, 12, -32, 31, 0, 0},
};
/* Proto Man's head (and scarf) in his turning pictures: lines and columns */
static const int8_t k_head[5][4] = {{-12, -4, -6, 11}, {-12, -6, -6, 6}, {-22, -12, -6, 8}, {-11, -4, -7, 8}, {-11, 0, -5, 6}};

static Pic s_mega[5], s_proto[5], s_pic[FLYER + 1][5];
static int8_t s_mega_there, s_proto_there, s_there[FLYER + 1];
static int at(int x, int y) { return x < -OX || x >= W_ - OX || y < -OY || y >= W_ - OY ? -1 : (y + OY) * W_ + OX + x; }

/* MM6's own sprite of him in armour `form` (1 Jet, 2 Power): the anim's picture, from the cartridge. Colours 1-3 and 5-7, his two rows. */
enum { ANIMS = 0x20, GFX = 0x37 };
static unsigned tile_byte(unsigned form, unsigned i)
{
    const unsigned d = 0x8000 + 4 * mm6_controls_prg(0x38, 0x96C7 + form), n = mm6_controls_prg(GFX, d) * 16, to = (mm6_controls_prg(GFX, d + 1) * 16) & 0xFFF,
                   flags = mm6_controls_prg(GFX, d + 3), from = (mm6_controls_prg(GFX, d + 2) | (flags & 1) << 8) * 16 + i - to;
    return i < to || i - to >= n ? 0 : mm6_controls_prg(((flags & 126) >> 1) + from / 8192, from % 8192);
}
static unsigned anim_byte(unsigned a) { return mm6_controls_prg(ANIMS + (a >= 0xA000), a); }
static void native(unsigned form, unsigned anim, unsigned step, uint8_t *out)
{
    const unsigned p = anim_byte(0x8600 + anim) | anim_byte(0x8700 + anim) << 8, id = anim_byte(p + 1 + 2 * step), half = anim_byte(p) & 0x80 ? 0x8100 : 0x8000;
    const unsigned f = anim_byte(half + id) | anim_byte(half + 0x200 + id) << 8, lay = anim_byte(f + 1), at_ = anim_byte(0x8400 + lay) | anim_byte(0x8500 + lay) << 8;
    memset(out, 0, W_ * W_);
    for (int i = (int)(anim_byte(f) & 63); i >= 0; --i) {
        const unsigned t = anim_byte(f + 2 + 2 * (unsigned)i), a = anim_byte(f + 3 + 2 * (unsigned)i);
        const int y = (int8_t)anim_byte(at_ + 2 * (unsigned)i), x = (int8_t)anim_byte(at_ + 2 * (unsigned)i + 1);
        for (unsigned k = 0; k < 64; ++k) {
            const unsigned row = a & 0x80 ? 7 - k / 8 : k / 8, bit = a & 0x40 ? k % 8 : 7 - k % 8;
            const unsigned c = (tile_byte(form, t * 16 + row) >> bit & 1) | (tile_byte(form, t * 16 + row + 8) >> bit & 1) << 1;
            const int to = at(x + (int)(k % 8), y - 10 + (int)(k / 8));   /* (his feet are 11 lines below his middle) */
            if (c && to >= 0) out[to] = (uint8_t)((a & 1) * 4 + c);
        }
    }
}
/* ---- Proto Man's colours are the numbers of his sheet's ---- */
static int sheet_color(unsigned r, unsigned g, unsigned b)
{
    const CycProtoAtlas *a = mm6_proto_atlas();
    int best = 1;
    long least = -1;
    for (int i = 0; i < 6; ++i) {
        const long x = (long)(a->colors[i] >> 16 & 255) - (long)r, y = (long)(a->colors[i] >> 8 & 255) - (long)g, z = (long)(a->colors[i] & 255) - (long)b, d = x * x + y * y + z * z;
        if (least < 0 || d < least) { least = d; best = i + 1; }
    }
    return best;
}
static int proto_color(int c)                            /* of a colour of MM9's sets */
{
    switch (c) {
    case 2: return sheet_color(0xB8, 0xB8, 0xB8);        /* grey, red, the scarf's shade, white, skin and scarf; 1 black */
    case 3: return sheet_color(0xD8, 0x28, 0x00);
    case 5: return sheet_color(0xF0, 0xB8, 0x38);
    case 6: return sheet_color(0xF8, 0xF8, 0xF8);
    case 7: return sheet_color(0xF8, 0xE0, 0xA0);
    default: return sheet_color(0, 0, 0);
    }
}
static void sheet_picture(int pose, uint8_t *out)
{
    const CycProtoPose *p = &mm6_proto_atlas()->poses[pose];
    memset(out, 0, W_ * W_);
    for (int y = 0; y < p->height; ++y) for (int x = 0; x < p->width; ++x) {
        const int to = at(x - p->origin_x, y + p->top_y - 10 + 1);
        if (p->pixels[y * 32 + x] && to >= 0) out[to] = p->pixels[y * 32 + x];
    }
}
/* ---- putting them together ---- */
static int mega(void)
{
    static Pic all[31];
    if (!s_mega_there && mm6_bass_pictures(0x140, 31, all)) { memcpy(s_mega, all + 26, sizeof s_mega); s_mega_there = 1; }
    return s_mega_there;
}
static int suit(int c) { return c == 1 || c == 5 ? 0x4F : c == 2 ? 0x70 : c == 3 ? 0x56 : c == 6 ? 0x70 : 0x77; }   /* set $140's colours as the Super Adapter's */
static int compose(int form, Pic *out)
{
    static Pic src[5];
    if (!mega()) return 0;
    if (form == BASS || form == FLYER) {
        static const uint8_t frame[4] = {0, 21, 24, 57};
        for (int i = 0; i < 4; ++i) { const uint8_t *p = mm6_bass_picture(frame[i]); if (!p) return 0; memcpy(src[FRONT + i], p, W_ * W_); }
    } else if (form == PROTO) {
        static const uint8_t pose[3] = {CYC_PROTO_IDLE0, CYC_PROTO_LADDER0, CYC_PROTO_LADDER_TOP0};
        if (!mm6_proto_atlas()) return 0;
        for (int i = 0; i < 3; ++i) sheet_picture(pose[i], src[FRONT + i]);
    } else if (form == SUPER) {
        static const uint8_t pose[3] = {13, 21, 23};
        for (int i = 0; i < 3; ++i) { const uint8_t *p = mm6_adapt_mega(pose[i]); if (!p) return 0; memcpy(src[FRONT + i], p, W_ * W_); }
    } else {
        static const uint8_t anim[2][3][2] = {{{0x1B, 0}, {0x20, 0}, {0x21, 0}}, {{0x29, 0}, {0x2D, 1}, {0x2E, 0}}};
        if (!mm6_controls_cart()) return 0;
        for (int i = 0; i < 3; ++i) native((unsigned)(form - JET + 1), anim[form - JET][i][0], anim[form - JET][i][1], src[FRONT + i]);
    }
    memset(out, 0, 5 * sizeof *out);
    enum { STRIPS = sizeof k_strip / sizeof *k_strip };
    for (int k = 0; k < (form == FLYER ? 2 : 1) * STRIPS; ++k) {
        const Strip *s = &k_strip[k % STRIPS];
        if (k < STRIPS ? s->form != form : s->form != BASS || s->pic < 1 || s->pic > 3) continue;
        const uint8_t *p = s->src == TURN ? s_mega[s->pic] : src[s->src];
        for (int y = 0; y < s->n; ++y) for (int x = s->x0; x <= s->x1; ++x) {
            const int from = at(s->turned ? -x : x, s->from + y), to = at(x + s->dx, s->to + y);
            const int c = from < 0 ? 0 : p[from];
            if (c && to >= 0) out[s->pic][to] = (uint8_t)(s->src != TURN ? c : form == SUPER ? suit(c) : form == PROTO ? proto_color(c) : c);
        }
    }
    return 1;
}
static int proto(void)
{
    static Pic all[32];
    if (s_proto_there) return 1;
    if (!mm6_proto_atlas()) return 0;
    if (mm6_bass_pictures(MM6_EN9X_PROTO, 32, all)) {
        for (int i = 0; i < 5; ++i) for (int k = 0; k < W_ * W_; ++k) s_proto[i][k] = all[27 + i][k] ? (uint8_t)proto_color(all[27 + i][k]) : 0;
    } else if (!compose(PROTO, s_proto)) return 0;
    return s_proto_there = 1;
}
static int armed(int form, Pic *out)                     /* Proto Man's head on it */
{
    if (!proto() || !compose(form, out)) return 0;
    for (int i = 0; i < 5; ++i) {
        const int8_t *h = k_head[i];
        for (int y = i == 1 ? h[0] : h[0] - 4; y < h[0]; ++y) for (int x = -6; x < 7; ++x) out[i][at(x, y)] = 0;
        for (int y = h[0]; y <= h[1]; ++y) {
            int l = h[3] + 1, r = l - 1;
            for (int x = h[2]; x <= h[3]; ++x) if (s_proto[i][at(x, y)]) { if (l > h[3]) l = x; r = x; }
            for (int x = l; x <= r; ++x) { const int c = s_proto[i][at(x, y)]; out[i][at(x, y)] = (uint8_t)(c ? HEAD | c : 0); }
        }
    }
    return 1;
}
const uint8_t *mm6_turn_picture(int pose)
{
    const int form = pose / 5, i = pose % 5;
    if (pose < 0 || pose >= MM6_TURN_PICTURES) return NULL;
    if (form == HAIR) return mm6_hair_picture(26 + i);
    if (form == MEGA) return mega() ? s_mega[i] : NULL;
    if (!s_there[form]) s_there[form] = (int8_t)(form == PROTO ? proto() : form >= FORMS && form < MEGA ? armed(form - ARMED, s_pic[form]) : compose(form, s_pic[form]));
    return !s_there[form] ? NULL : form == PROTO ? s_proto[i] : s_pic[form][i];
}
int mm6_turn_colors(int pose, int *index)
{
    const int form = pose / 5;
    if (form == BASS || form == FLYER) return MM6_CHAR_BASS;
    if (form == SUPER || form == SUPER + ARMED) return MM6_BODY_ADAPT;   /* (it knows HEAD) */
    if (form == PROTO) return 0;
    if (*index & HEAD) { *index &= 63; return 0; }
    return MM6_BODY_HAIR;                                /* MM6's rows, as they are now */
}
void mm6_turn_body(Mm6ProtoBody *b)
{
    int s, y;
    const int i = mm6_en9x_turning(&s, &y), armour = R(0x9B), his = mm6_proto_selected() != 0;
    if (i < 0 || R(0x3A0) != 4 || R(0x3E5) >= 28 || mm6_proto_beaming() || mm6_proto_swapping() || mm6_coop_teleport(mm6_coop_seat())) return;
    if (b->who == MM6_BODY_ZERO) {                       /* [ZERO] no pictures of him round the rope: as in a jump, where it has him */
        b->active = 1; b->x = (uint8_t)(R(0x486 + s) - R(0xF7)); b->y = (uint8_t)(R(0x4CB + s) - R(0xF9) + y); b->right = (R(0x3B7 + s) & 0x40) != 0;
        return;
    }
    const int form = b->who == MM6_CHAR_BASS ? mm6_bass_flying() ? FLYER : BASS : b->who == MM6_BODY_HAIR ? HAIR : b->who == MM6_BODY_ADAPT ? SUPER + his * ARMED :
                     armour == 1 || armour == 2 ? JET - 1 + armour + his * ARMED : his ? PROTO : MEGA;
    if ((form == MEGA && s) || !mm6_turn_picture(form * 5 + i)) return;   /* (the object is drawn) */
    b->who = MM6_BODY_TURN; b->active = 1; b->native_palette = 0;
    b->pose = (uint8_t)(form * 5 + i); b->form = (uint8_t)s;
    b->x = (uint8_t)(R(0x486 + s) - R(0xF7)); b->y = (uint8_t)(R(0x4CB + s) - R(0xF9) + y);
    b->right = (R(0x3B7 + s) & 0x40) != 0; b->flipped = i >= 2;
    b->y -= b->flipped;                                  /* (a sprite turned over stays in its 8 lines) */
}
