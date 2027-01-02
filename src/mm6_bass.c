/* [BASS] Bass, from Mega Man 10 (Wii, USA), in the whole remix. He runs on MM6's own player code, as Proto Man does
 * (mm6_proto.c): this file changes what differs, and mm6_view.c draws his pictures over MM6's sprite.
 *
 * - Pictures: MM10's sprite set $143 (60 frames, a 12-byte header and no colours), in the colours of set $8B (the
 *   scenes' Bass). Colours 2 and 3 are the ones a weapon changes, as Mega Man's light and dark blue.
 * - Buster: no charge; fires while B is held, in seven directions (none = ahead, up, up-ahead, down = down-ahead);
 *   on the ground he stands still while he fires it. MM6's own shot type 9, given its speed here.
 *   They stop at terrain; an ordinary enemy (no boss energy bar on the screen) takes every second one: half of Mega
 *   Man's damage, as in MM10.
 * - Dash in place of the slide. MM10's has the standing box and cannot pass slide gaps; here it keeps the slide's low
 *   one: the other games' stages need it.
 * - Treble Boost, weapon 17, in place of Rush (Coil, Jet, Marine) and of MM6's two Rush adaptors.
 * Numbers: tools/crossover/mm10/BASS.md.
 *
 * Machine-side state: savestate record "mm6.bass". */
#include "mm6_bass.h"
#include "mm6_char.h"
#include "mm6_coop.h"
#include "mm6_crossover.h"
#include "mm6_enemies.h"
#include "mm6_enemies9x.h"
#include "mm6_icons.h"
#include "mm6_music10.h"
#include "mm6_set4.h"
#include "mm6_shop.h"
#include "mm6_stats.h"
#include "mm6_weapons.h"
#include "mm6_weapons_ai.h"
#include "mm6_zero.h"
#include "mm6_wpose.h"
#include "cyc_mod.h"
#include "cyc_ring.h"
#include "cyc_render.h"
#include "mod_function_hooks.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#undef R
#define R(a) cyc_mod_peek((uint16_t)(a))
#define P(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define LOG(...) do { if (getenv("MM6_BASS_DEBUG")) fprintf(stderr, "[bass] frame %u: ", (unsigned)cyc_ring_frame), fprintf(stderr, __VA_ARGS__); } while (0)
#define SET_BASS (MM6_EN9X_SET10 | 0x143u)
#define SET_SCENE (MM6_EN9X_SET10 | 0x8Bu)
#define SET_FX (MM6_EN9X_SET10 | 0u)
#define SET_TREBLE (MM6_EN9X_SET10 | 0x10Du)
#define SET_MENU (MM6_EN9X_SET10 | 0x27u)
#define SET_HELP (MM6_EN9X_SET10 | 0x10Fu)
#define SET_REGGAE (MM6_EN9X_SET10 | 0x86u)
#define SND(id, mm6) do { if (!mm6_music10_sfx(id)) P(0xDC, mm6); } while (0)

/* ---- his numbers (1/256 px a frame) */
enum { FIRE_EVERY = 5, DASH_FRAMES = 25, DASH_SPEED = 0x280,
       CALL_AHEAD = 24, WAITS = 300, BEAM_V = 0x200, BEAM_G = 0x80, BEAM_MAX = 0x600, JOIN = 12,
       FLY_MAX = 0x180, FLY_ADD = 0x40, FLY_SLOW = 0x10, FLY_UNIT = 32, FEET = 12 };
enum { AHEAD, UP, UP_AHEAD, DOWN_AHEAD };
static const int16_t k_speed[4][2] = {{0x500, 0}, {0, -0x500}, {0x389, -0x389}, {0x389, 0x389}};
static const int8_t k_muzzle[3][4][2] = {      /* on the ground, in the air, on a ladder: px ahead, from his feet */
    {{21, -11}, {4, -26}, {17, -21}, {17, -1}}, {{21, -11}, {5, -26}, {14, -20}, {14, -2}}, {{21, -11}, {7, -26}, {14, -20}, {14, -1}}};
enum { FRESH = 0x80, PASSES = 0x40, TURNED = 0x20, DIR = 7 };  /* a shot: not started yet, goes through terrain, fired upside down (his up is down), direction + 1 */
enum { T_NONE, T_BEAM, T_LAND, T_WAIT, T_LEAVE, T_RISE };
enum { F_NO, F_JOIN, F_FLY };

typedef struct {
    uint8_t ver, motion, cool, aim;            /* aim: the pose's direction while $98 runs */
    uint16_t tick;                             /* of the motion */
    uint8_t shot[4];                           /* slots 1-4: one of his shots (above), 0 none */
    uint8_t dashed, held;                      /* he left the ground out of a dash; B was held last frame */
    uint16_t half;                             /* slots 8-$15 (bit 0 = 8): the last shot that hit it did nothing */
    uint8_t pad;                               /* what is held, in flight */
    uint8_t treble, fly, unit, lift;           /* T_*, F_*; frames of the energy unit; frames of the flight */
    uint8_t jumped;                            /* [JUMP] the double jump is used up (a byte that was padding: older states load) */
    uint16_t tt, ft;                           /* their ticks */
    int32_t tx, ty, tv;                        /* Treble's feet, 1/256 world px, and his speed */
    int16_t vx, vy;
    struct { uint8_t set, flip; int16_t frame, x, y; } show[2][3];   /* on the screen: being built, latched; Treble, and the shop's helper; set 0 none, 1 SET_FX, 2 SET_TREBLE, 3 SET_HELP */
} Bass;
static Bass S;

static int s_blue_off;                         /* [HAIR] mm6_blue_part hands out the sets as they are */
enum { SET_SHOP = 0x38 };
/* ---- his pictures ------------------------------------------------------------------------------- */
static uint8_t s_pic[MM6_BASS_FRAMES][MM6_BASS_W * MM6_BASS_W];
static uint32_t s_color[16];
static int s_loaded;                           /* 0 not tried, 1 there, -1 no MM10 files */
static unsigned be16(const uint8_t *p) { return (unsigned)p[0] << 8 | p[1]; }
static uint32_t be32(const uint8_t *p) { return (uint32_t)be16(p) << 16 | be16(p + 2); }
static int pictures(unsigned set, int frames, uint8_t (*pic)[MM6_BASS_W * MM6_BASS_W])
{
    uint32_t n;
    int drawn = 0;
    const uint8_t *f = mm6_en9x_part(1, set, &n);
    if (!f || n < 20) return 0;
    const uint32_t h = be32(f), bytes = be16(f + 4) * 8u;
    if (h + bytes > n) return 0;
    memset(pic, 0, (size_t)frames * sizeof *pic);
    for (int k = 0; k < frames; ++k) {
        Mm6Spr9 sp[128];
        for (int i = mm6_shop_frame_sprites(set, k, sp, 128) - 1; i >= 0; --i) {
            const uint32_t src = (uint32_t)sp[i].tile * 32;
            if (src + 32 > bytes) continue;
            if (k == frames - 1) drawn = 1;
            for (int b = 0; b < 64; ++b) {
                const int u = b & 7, v = b >> 3, col = f[h + src + (unsigned)(v * 4 + u / 2)] >> (u & 1 ? 4 : 0) & 15;
                const int x = MM6_BASS_OX + sp[i].x + (sp[i].flip & 0x40 ? 7 - u : u), y = MM6_BASS_OY + sp[i].y + (sp[i].flip & 0x80 ? 7 - v : v);
                if (col && x >= 0 && x < MM6_BASS_W && y >= 0 && y < MM6_BASS_W) pic[k][y * MM6_BASS_W + x] = (uint8_t)col;
            }
        }
    }
    return drawn;
}
static int load(void)
{
    uint32_t pn;
    const uint8_t *c = mm6_en9x_part(1, SET_SCENE, &pn);
    if (!c || pn < 20) return 0;
    const uint32_t pal = 20 + be16(c + 4) * 8u;
    if (pal + 32 > pn || !pictures(SET_BASS, MM6_BASS_FRAMES, s_pic)) return 0;
    for (int i = 0; i < 16; ++i) {
        const unsigned v = be16(c + pal + 2 * i);
        s_color[i] = 0xFF000000u | (v >> 11) * 255 / 31 << 16 | (v >> 6 & 31) * 255 / 31 << 8 | (v >> 1 & 31) * 255 / 31;
    }
    return 1;
}
int mm6_bass_pictures(unsigned set, int frames, uint8_t (*pic)[MM6_BASS_W * MM6_BASS_W]) { return pictures(set, frames, pic); }
int mm6_bass_ready(void) { if (s_loaded != 1) s_loaded = load() ? 1 : -1; return s_loaded == 1; }
int mm6_bass_jump_frame(void) { return mm6_shop_motion_frame(SET_BASS, 3, 0); }
const uint8_t *mm6_bass_picture(int frame) { return mm6_bass_ready() && frame >= 0 && frame < MM6_BASS_FRAMES ? s_pic[frame] : NULL; }
uint32_t mm6_bass_color(int index) { return s_color[index & 15]; }

static int plot(unsigned set, int frame, int x, int y, int flip, void (*dot)(void *, int, int, int), void *ctx)
{
    Mm6Spr9 sp[512];                                                     /* (a portrait has about 340) */
    uint32_t n;
    const uint8_t *f = mm6_en9x_part(1, set, &n);
    if (!f || n < 20) return 0;
    const uint32_t h = be32(f), bytes = be16(f + 4) * 8u;
    const int count = mm6_shop_frame_sprites(set, frame, sp, 512);
    for (int i = 0; i < count; ++i) {                                    /* the first is in front: drawn first, the view keeps it */
        const uint32_t src = (uint32_t)sp[i].tile * 32;
        if (src + 32 > bytes || h + src + 32 > n) continue;
        const int fx = (sp[i].flip & 0x40 ? 1 : 0) ^ flip, ox = flip ? -sp[i].x - 8 : sp[i].x;
        for (int b = 0; b < 64; ++b) {
            const int u = b & 7, v = b >> 3, c = f[h + src + (unsigned)(v * 4 + u / 2)] >> (u & 1 ? 4 : 0) & 15;
            if (c) dot(ctx, x + ox + (fx ? 7 - u : u), y + sp[i].y + (sp[i].flip & 0x80 ? 7 - v : v), c);
        }
    }
    return count;
}
/* set's own colour c (its palette follows its tiles) */
static uint32_t own_color(unsigned set, int c)
{
    uint32_t n;
    const uint8_t *f = mm6_en9x_part(1, set, &n);
    const uint32_t at = f && n >= 20 ? 20 + be16(f + 4) * 8u + 2u * (unsigned)c : 0;
    if (!at || at + 2 > n) return 0;
    const unsigned v = be16(f + at);
    return 0xFF000000u | (v >> 11) * 255 / 31 << 16 | (v >> 6 & 31) * 255 / 31 << 8 | (v >> 1 & 31) * 255 / 31;
}
int mm6_bass_plot(unsigned set, int frame, int x, int y, void (*dot)(void *, int, int, int), void *ctx) { return plot(set, frame, x, y, 0, dot, ctx); }
uint32_t mm6_bass_own_color(unsigned set, int c) { return own_color(set, c); }
enum { PORT = 160 };                                                /* the whole portrait: 127 x 165 px, cut to its size */
static uint32_t s_port[PORT * 176], s_ported[PORT * 176];
static void port_dot(void *ctx, int x, int y, int c)
{
    (void)ctx;
    if (x >= 0 && x < PORT && y >= 0 && y < 176 && !s_port[y * PORT + x]) s_port[y * PORT + x] = own_color(MM6_EN9X_SET10 | 0x57u, c);
}
const uint32_t *mm6_bass_portrait(int *w, int *h)
{
    static int pw, ph, done;
    if (!mm6_bass_ready()) return NULL;
    if (!done) {
        done = 1;
        plot(MM6_EN9X_SET10 | 0x57u, 0, PORT / 2, 110, 0, port_dot, NULL);
        int x0 = PORT, x1 = -1, y0 = 176, y1 = -1;
        for (int y = 0; y < 176; ++y) for (int x = 0; x < PORT; ++x) if (s_port[y * PORT + x]) { if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y; }
        if (x1 >= 0) {
            pw = x1 - x0 + 1; ph = y1 - y0 + 1;
            for (int y = 0; y < ph; ++y) memcpy(s_ported + y * pw, s_port + (y0 + y) * PORT + x0, (size_t)pw * sizeof *s_port);
        }
        LOG("portrait %d x %d (at %d %d)\n", pw, ph, x0, y0);
    }
    *w = pw; *h = ph;
    return pw ? s_ported : NULL;
}
static void menu_dot(void *ctx, int x, int y, int c)     /* "TB": black, blue and light letters */
{
    uint8_t (*px)[16] = ctx;
    if (x < 0 || x > 15 || y < 0 || y > 15 || px[y][x]) return;
    const uint32_t v = own_color(SET_MENU, c);
    const unsigned r = v >> 16 & 255, g = v >> 8 & 255, b = v & 255;
    px[y][x] = (uint8_t)(r + g + b < 60 ? 1 : r > 150 ? 2 : 3);
}
int mm6_bass_treble_icon(uint8_t px[16][16]) { memset(px, 0, 256); return plot(SET_MENU, 44, 16, 16, 0, menu_dot, px); }

/* ---- the pause menu: who plays, in the NOR box and by the lives -------------------------------------------------
 * MM10's own menu pictures (set $27: 15 Proto Man, 16 Bass; faces 46, 47), over MM6's Mega Man. */
typedef struct { uint8_t px[24][24]; } Box24;
static void box_dot(void *ctx, int x, int y, int c)
{
    Box24 *b = ctx;
    if (x >= 0 && x < 24 && y >= 0 && y < 24 && !b->px[y][x]) b->px[y][x] = (uint8_t)c;
}
static uint32_t menu_color(int proto, int c)
{
    if (proto == 2 && (c == 2 || c == 3)) return cyc_render_color_value(c == 2 ? 0x2C : 0x11);   /* [HAIR] */
    if (c == 2 || c == 3) return proto ? cyc_render_color_value(c == 2 ? 0x10 : 0x16) : mm6_bass_color(c);
    return own_color(SET_MENU, c);
}
int mm6_bass_menu_paint(uint32_t *out, int width, int origin)
{
    enum { BX = 32, BY = 32, FX = 180, FY = 190 };
    static Box24 pic[4], face[2];
    static int done, blued;
    const int proto = mm6_proto_selected();
    size_t len = 0;
    const int hair = !proto && mm6_hair_on(), zero = mm6_zero_selected();
    if ((!proto && !hair && !zero && !mm6_bass_selected()) || !mm6_bass_ready()) return 0;
    static uint32_t open_at;                                             /* (its fade out goes on after it closes) */
    static int opened;
    if (mm6_weapons_menu_open()) { open_at = (uint32_t)cyc_ring_frame; opened = 1; }
    else if (!opened || (uint32_t)cyc_ring_frame - open_at > 40) return opened = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len);
    if (!ci || len < 0x400 || ci[3 * 32 + 4] != 0x2D || ci[3 * 32 + 5] != 0x01 || ci[3 * 32 + 6] != 0x31 ||
        ci[4 * 32 + 4] != 0x40 || ci[4 * 32 + 5] != 0x41 || ci[4 * 32 + 6] != 0x42) return 0;   /* "NOR" (its O is the 0) */
    if (!out) return 1;
    if (!done) {
        done = 1;
        s_blue_off = 1; plot(SET_MENU, 14, 12, 24, 1, box_dot, &pic[2]); s_blue_off = 0;   /* [HAIR] */
        for (int i = 0; i < 2; ++i) { plot(SET_MENU, 16 - i, 12, 24, 1, box_dot, &pic[i]); plot(SET_MENU, 47 - i, 12, 12, 0, box_dot, &face[i]); }
    }
    const int blue = hair && mm6_shop_blue();
    if (blue && !blued) { blued = 1; plot(SET_MENU, 14, 12, 24, 1, box_dot, &pic[3]); }
#define AT(x, y) out[(y) * width + origin + (x) - slid]
    if (origin < 0 || origin + 256 > width) return 1;
    int slid = mm6_weapons_menu_slid(BY);                                /* (into the adaptor's screen: it goes along) */
    if (mm6_weapons_menu_scene()) { opened = 0; if (slid >= FX + 24) return 1; }
    static uint32_t s_paper;
    if (slid <= BX) s_paper = AT(BX, BY);
    const uint32_t paper = s_paper;                                   /* the box's white, through the menu's fades */
    const unsigned lit = paper >> 8 & 255;
    int chosen = 0;
    for (int y = 0; y < 24; ++y) for (int x = 0; x < 24; ++x) {
        if (BX + x < slid) continue;
        const uint32_t c = AT(BX + x, BY + y);
        if ((int)(c & 255) - (int)(c >> 16 & 255) > 60) chosen = 1;      /* MM6's Mega Man is blue there, else grey */
    }
    for (int y = 0; y < 24; ++y) for (int x = 0; x < 24; ++x) {
        if (BX + x < slid) continue;
        const int c = zero ? mm6_zero_stands(x - 12, y, mm6_zero_stand_pose()) : pic[blue ? 3 : hair ? 2 : proto].px[y][x];
        uint32_t v = !c ? paper : zero ? mm6_zero_color(c, NULL) : menu_color(hair ? 2 : proto, c);
        const int own = c != 0;
        if (c && !chosen) { const unsigned g = ((v >> 16 & 255) * 77 + (v >> 8 & 255) * 150 + (v & 255) * 29) >> 9; v = 0xFF000000u | g << 16 | g << 8 | g; }
        if (own) v = 0xFF000000u | (v >> 16 & 255) * lit / 255 << 16 | (v >> 8 & 255) * lit / 255 << 8 | (v & 255) * lit / 255;
        AT(BX + x, BY + y) = v;
    }
    if (hair) return 1;                                                  /* (the face by the lives has no such picture) */
    slid = mm6_weapons_menu_slid(FY);
    if (slid > FX) return 1;
    const uint32_t back = AT(FX, FY);
    uint32_t his[256];
    if (zero) mm6_zero_face(his);
    for (int y = 0; y < 24; ++y) for (int x = 0; x < 24; ++x) {
        const uint32_t z = zero && x >= 4 && x < 20 && y >= 4 && y < 20 ? his[(y - 4) * 16 + x - 4] : 0;   /* [ZERO] his 1-UP's */
        const int c = zero ? z ? 2 : 0 : face[proto].px[y][x];
        const uint32_t v = z ? z : c > 1 ? menu_color(proto, c) : back;
        AT(FX + x, FY + y) = c > 1 ? 0xFF000000u | (v >> 16 & 255) * lit / 255 << 16 | (v >> 8 & 255) * lit / 255 << 8 | (v & 255) * lit / 255 : v;
    }
#undef AT
    return 1;
}

/* his face by the lives, 16 x 16 (the shop: he is for sale) */
static void face_dot(void *ctx, int x, int y, int c)
{
    uint8_t *p = ctx;
    if (c > 1 && x >= 0 && x < 16 && y >= 0 && y < 16 && !p[y * 16 + x]) p[y * 16 + x] = (uint8_t)c;
}
int mm6_bass_face(int proto, uint32_t px[256])
{
    memset(px, 0, 256 * sizeof *px);
    if (mm6_bass_ready()) {
        uint8_t p[256] = {0};
        plot(SET_MENU, 47 - proto, 8, 8, 0, face_dot, p);
        for (int i = 0; i < 256; ++i) if (p[i]) px[i] = menu_color(proto, p[i]);
        return 1;
    }
    if (!proto) return 0;
    for (int i = 0; i < 256; ++i) px[i] = k_icon_proto_face[(i >> 4) * 64 + (i & 15) * 2];
    return 1;
}
int mm6_bass_treble(void) { return mm6_bass_selected(); }
int mm6_bass_selected(void) { return mm6_char_bass() && !mm6_coop_enabled() && !mm6_proto_mega_only() && mm6_bass_ready(); }
int mm6_bass_no_story(void) { return mm6_bass_guest() && !mm6_coop_enabled(); }
int mm6_bass_guest(void) { return mm6_proto_selected() || mm6_bass_selected() || mm6_zero_selected(); }

/* ---- which picture ------------------------------------------------------------------------------ */
static int right(void) { return (R(0x3B7) & 0x40) != 0; }
/* [WPOSE] both sets: motions 21-24 are 10-13 (stand, run, air, ladder) with an open hand */
static int thrown(void) { return mm6_wpose_now() != MM6_WPOSE_NONE ? 11 : 0; }
static int running(int m) { return m == 2 || m == 11 || m == 22; }
static int buster(void) { return !R(0x699) || mm6_controls_buster_held(); }
static int stands_still(void) { return mm6_wpose_stone() || mm6_en7x_seized(); }   /* stone, MM7's ice and fire: as he is hit, and no step further */
static int motion(void)
{
    static const uint8_t stand[4] = {10, 37, 38, 39}, jump[4] = {12, 40, 41, 42}, ladder[4] = {13, 43, 44, 45};
    const int kind = mm6_wpn4_wire_pose() >= MM6_WIRE_HANG ? 7 : R(0x94), fire = R(0x98) != 0, aim = S.aim & 3;
    if (S.fly == F_JOIN) return 49;
    if (S.fly == F_FLY) return fire ? 48 : 47;
    if (mm6_shop_rescued()) return 47;
    if (mm6_controls_hurt() || stands_still()) return 8;
    if (fire && thrown() && kind != 3) return kind == 4 || kind == 5 ? 24 : kind == 7 ? 23 : kind == 2 ? 22 : 21;
    switch (kind) {
    case 3: return 7;
    case 4: return fire ? ladder[aim] : 5;
    case 5: return fire ? ladder[aim] : 6;
    case 7: return fire ? jump[aim] : 3;
    case 2: return fire ? 11 : 2;              /* (only a weapon: the buster stops him) */
    case 1: return fire ? 10 : 1;
    default: return fire ? stand[aim] : 0;
    }
}
void mm6_bass_body(Mm6ProtoBody *b)
{
    memset(b, 0, sizeof *b);
    b->who = MM6_CHAR_BASS;
    b->active = (uint8_t)(R(0x3A0) == 4 && R(0x3E5) < 28 && !mm6_proto_beaming());
    b->x = (uint8_t)(R(0x486) - R(0xF7)); b->y = (uint8_t)(R(0x4CB) - R(0xF9));
    b->right = (uint8_t)right(); b->flipped = (R(0x3B7) & 128) != 0 || mm6x_player_upside(); b->behind = (R(0x3B7) & 32) != 0;
    b->weapon = R(0x699);
    for (int i = 0; i < 8; ++i) b->palette[i] = R(0x370 + i);
    const int m = motion();
    if (m == 5) { b->pose = (uint8_t)(21 + (R(0x510) >> 1 & 1)); b->right = 0; return; }   /* (MM6's climbing phase: 0, then 2) */
    b->pose = (uint8_t)mm6_shop_motion_frame(SET_BASS, m, m == S.motion && !stands_still() ? S.tick : 0);
}
/* ---- [HAIR] Mega Man without his helmet: the shop's hairstyle, on in play -----------------------------------------
 * Set $141, laid out as Bass's up to frame 28 (MM9's: the shop is there only with its files), over MM6's sprite. His colours
 * are MM6's own, live: weapons and charging as ever. Rush's adaptors keep MM6's pictures. */
enum { HAIR_FRAMES = 31, BLUE_FRAMES = 69 };            /* (26-30: round the rope, mm6_turn.c) */
/* Blue hair (user, 2026-12-22), no game's: hair and outline are one colour in his sets, so the hair is the pixels of it that
 * touch neither the outside nor his suit. In a copy of the set's tiles they get a colour of their own, one the set
 * does not use; mm6_en9x_part hands the copy out while it is chosen, so every scene that draws him has it. */
typedef struct { unsigned set; uint8_t m0, m1, frames; uint8_t skin[2]; int8_t dark; uint8_t *copy; uint32_t n; uint8_t color; int8_t tried; } Blue;
static Blue s_blue[] = {{.set = 0x141, .m1 = 255}, {.set = SET_SHOP, .m0 = 0x22, .m1 = 0x24}, {.set = MM6_EN9X_SET10 | 0x89u, .m0 = 8, .m1 = 0x11}, {.set = SET_MENU, .m0 = 14, .m1 = 14, .frames = 1}};
enum { BW = 96, BO = 48 };
static int blue_frame(Blue *b, int frame, const uint8_t *src, uint32_t h, uint32_t bytes, uint32_t used)
{
    static uint8_t px[BW][BW];
    static uint32_t at[BW][BW];                              /* each dot's nibble */
    Mm6Spr9 sp[128];
    int changed = 0;
    const int n = mm6_shop_frame_sprites(b->set, frame, sp, 128);
    (void)used;
    static uint8_t fill[BW][BW];
    memset(px, 0, sizeof px); memset(fill, 0, sizeof fill);
    for (int i = n - 1; i >= 0; --i) {
        const uint32_t t = (uint32_t)sp[i].tile * 32;
        if (t + 32 > bytes) continue;
        for (int d = 0; d < 64; ++d) {
            const int u = d & 7, v = d >> 3, c = src[h + t + (unsigned)(v * 4 + u / 2)] >> (u & 1 ? 4 : 0) & 15;
            const int x = BO + sp[i].x + (sp[i].flip & 0x40 ? 7 - u : u), y = BO + 16 + sp[i].y + (sp[i].flip & 0x80 ? 7 - v : v);
            if (c && x >= 0 && x < BW && y >= 0 && y < BW) { px[y][x] = (uint8_t)c; at[y][x] = (h + t + (unsigned)(v * 4 + u / 2)) * 2 + (u & 1); }
        }
    }
    int top = BW;
    for (int y = 0; y < BW && top == BW; ++y) for (int x = 0; x < BW; ++x) if (px[y][x]) { top = y; break; }
    for (int y = 1; y < BW - 1 && y < top + 14; ++y) for (int x = 1; x < BW - 1; ++x) {
        if (px[y][x] != b->dark) continue;
        const uint8_t q[4] = {px[y - 1][x], px[y + 1][x], px[y][x - 1], px[y][x + 1]};
        int in = 1;
        for (int k = 0; k < 4; ++k) in &= q[k] == b->dark || (q[k] && (q[k] == b->skin[0] || q[k] == b->skin[1]));
        fill[y][x] = (uint8_t)in;
    }
    /* only the big patches: an eye or a mouth is dark among skin as well */
    for (int y = 1; y < BW - 1; ++y) for (int x = 1; x < BW - 1; ++x) {
        static uint16_t q[BW * BW];
        int head = 0, tail = 0;
        if (fill[y][x] != 1) continue;
        q[tail++] = (uint16_t)(y * BW + x); fill[y][x] = 2;
        while (head < tail) {
            const int u = q[head] % BW, v = q[head] / BW; ++head;
            static const int8_t dx[4] = {0, 0, -1, 1}, dy[4] = {-1, 1, 0, 0};
            for (int k = 0; k < 4; ++k) if (fill[v + dy[k]][u + dx[k]] == 1) { fill[v + dy[k]][u + dx[k]] = 2; q[tail++] = (uint16_t)((v + dy[k]) * BW + u + dx[k]); }
        }
        if (tail < 10) continue;
        for (int i = 0; i < tail; ++i) {
            const uint32_t d = at[q[i] / BW][q[i] % BW];
            uint8_t *o = &b->copy[d >> 1];
            *o = (uint8_t)(d & 1 ? (*o & 15) | b->color << 4 : (*o & 0xF0) | b->color);
            ++changed;
        }
    }
    return changed;
}
static void blue_make(Blue *b, const uint8_t *src, uint32_t n)
{
    b->tried = 1;
    if (!src || n < 20) return;
    const uint32_t h = be32(src), bytes = be16(src + 4) * 8u;
    if (h + bytes > n) return;
    uint32_t used = 0;
    for (uint32_t i = 0; i < bytes; ++i) used |= 1u << (src[h + i] & 15) | 1u << (src[h + i] >> 4);
    b->color = 0;
    for (int c = 15; c > 3 && !b->color; --c) if (!(used >> c & 1)) b->color = (uint8_t)c;
    if (getenv("MM6_BLUE_DUMP")) {                            /* QA */
        fprintf(stderr, "[blue] set %X used %04X\n", b->set, used);
        for (int c = 0; c < 16 && h + bytes + 32 <= n; ++c) fprintf(stderr, " %d:%04X", c, be16(src + h + bytes + 2 * c));
        fprintf(stderr, "\n");
    }
    if (!b->color || !(b->copy = malloc(n))) return;
    memcpy(b->copy, src, n); b->n = n;
    b->dark = 1; b->skin[0] = 6; b->skin[1] = 7;
    int total = 0;
    uint8_t seen[256] = {0};
    for (int m = b->m0; m <= b->m1; ++m) {
        if (b->frames) { total += blue_frame(b, m, src, h, bytes, used); continue; }
        if (b->set == 0x141) { if (m >= BLUE_FRAMES) break; total += blue_frame(b, m, src, h, bytes, used); continue; }
        if (b->set == SET_SHOP && m == 0x23) continue;        /* (that one has the helmet) */
        if (b->set != SET_SHOP && m == 0x10) continue;
        for (int t = 0; t < 256; ++t) { const int f = mm6_shop_motion_frame(b->set, m, t); if (f >= 0 && f < 256 && !seen[f]) { seen[f] = 1; total += blue_frame(b, f, src, h, bytes, used); } }
    }
    if (h + bytes + 32 <= n) { b->copy[h + bytes + 2 * b->color] = 0x03; b->copy[h + bytes + 2 * b->color + 1] = 0xFE; }   /* 0, 15, 31 of 31 */
    LOG("blue: set %X, colour %d, %d dots\n", b->set, b->color, total);
}
const uint8_t *mm6_blue_part(unsigned set, const uint8_t *src, uint32_t n)
{
    if (s_blue_off || !mm6_shop_blue()) return src;
    for (unsigned i = 0; i < sizeof s_blue / sizeof s_blue[0]; ++i) {
        Blue *b = &s_blue[i];
        if (b->set != set) continue;
        if (!b->tried) { s_blue_off = 1; blue_make(b, src, n); s_blue_off = 0; }
        return b->copy && b->n == n ? b->copy : src;
    }
    return src;
}
int mm6_blue_color(unsigned set)
{
    if (mm6_shop_blue()) for (unsigned i = 0; i < sizeof s_blue / sizeof s_blue[0]; ++i) if (s_blue[i].set == set && s_blue[i].copy) return s_blue[i].color;
    return 0;
}
static uint8_t s_hair_blue[HAIR_FRAMES][MM6_BASS_W * MM6_BASS_W];
static uint8_t s_hair[HAIR_FRAMES][MM6_BASS_W * MM6_BASS_W];
static unsigned s_hair_set;
static int hair_ready(void)
{
    static int tried;
    if (!tried) {
        tried = 1;
        s_blue_off = 1;
        if (pictures(0x141, HAIR_FRAMES, s_hair)) s_hair_set = 0x141;
        s_blue_off = 0;
        LOG("hair: set %X\n", s_hair_set);
    }
    return s_hair_set != 0;
}
int mm6_hair_on(void) { return mm6_shop_hair() && !mm6_char_bass() && !mm6_char_proto() && !mm6_char_zero() && !mm6_coop_enabled() && hair_ready(); }
unsigned mm6_hair_set(void) { return mm6_hair_on() ? s_hair_set : 0; }
const uint8_t *mm6_hair_picture(int frame)
{
    static int blue;
    if (!hair_ready() || frame < 0 || frame >= HAIR_FRAMES) return NULL;
    if (!mm6_shop_blue()) return s_hair[frame];
    if (!blue) {                                             /* its colour here is always MM6_HAIR_BLUE */
        blue = 1;
        pictures(0x141, HAIR_FRAMES, s_hair_blue);
        for (int f = 0; f < HAIR_FRAMES; ++f) for (int i = 0; i < MM6_BASS_W * MM6_BASS_W; ++i) if (s_hair_blue[f][i] == s_blue[0].color) s_hair_blue[f][i] = MM6_HAIR_BLUE;
    }
    return s_hair_blue[frame];
}
static struct { uint8_t motion; uint16_t tick; } H;       /* presentation only */
static int hair_motion(void)
{
    const int fire = R(0x98) != 0 || R(0x9D) != 0, open = thrown();
    if (mm6_controls_hurt() || stands_still()) return 8;
    switch (mm6_wpn4_wire_pose() >= MM6_WIRE_HANG ? 7 : R(0x94)) {
    case 3: return 7;
    case 4: return fire ? 13 + open : 5;
    case 5: return fire ? 13 + open : 6;
    case 7: return fire ? 12 + open : 3;
    case 2: return fire ? 11 + open : 2;
    case 1: return fire ? 10 + open : 1;
    default: return fire ? 10 + open : 0;
    }
}
int mm6_hair_body(Mm6ProtoBody *b)
{
    if (!mm6_hair_on() || R(0x9B) || mm6_proto_beaming()) return 0;   /* (an adaptor; the teleport) */
    memset(b, 0, sizeof *b);
    b->who = MM6_BODY_HAIR;
    b->active = (uint8_t)(R(0x3A0) == 4 && R(0x3E5) < 28);
    b->x = (uint8_t)(R(0x486) - R(0xF7)); b->y = (uint8_t)(R(0x4CB) - R(0xF9));
    b->right = (uint8_t)right(); b->flipped = (R(0x3B7) & 128) != 0 || mm6x_player_upside(); b->behind = (R(0x3B7) & 32) != 0;
    b->weapon = R(0x699);
    for (int i = 0; i < 8; ++i) b->palette[i] = R(0x370 + i);
    const int m = hair_motion();
    if (m == 5) { b->pose = (uint8_t)(21 + (R(0x510) >> 1 & 1)); b->right = 0; return 1; }
    const int f = mm6_shop_motion_frame(s_hair_set, m, m == H.motion && !stands_still() ? H.tick : 0);
    b->pose = (uint8_t)(f >= 0 && f < HAIR_FRAMES ? f : 0);
    return 1;
}
/* An energy item fills a bar: its object holds the whole loop, and the player's code (3F:E42C, input below) does not run. His
 * picture has a clock of its own, so it has to stop with him (issue 52: he walked on the spot). s_ran: within one frame only. */
static int s_ran;
static int filling(void)
{
    const int ran = s_ran, by = R(0x8F) < 23 ? R(0x3A0 + R(0x8F)) : 0;
    s_ran = 0;
    return !ran && R(0x3A0) == 4 && (by == 0x38 || by == 0x39 || by == 0x49 || by == 0x4A);
}
static void hair_end(void)
{
    const int m = hair_motion(), run = running(m) && running(H.motion);
    if (m == H.motion || run) ++H.tick; else H.tick = 0;
    H.motion = (uint8_t)m;
}
void mm6_bass_end(void)
{
    if (filling()) return;
    mm6_zero_end();
    if (!cyc_mod_isolated() && mm6_hair_on()) hair_end();
    if (cyc_mod_isolated() || !mm6_bass_selected()) return;
    const int m = motion(), run = running(m) && running(S.motion);
    if (m == S.motion || run) ++S.tick; else S.tick = 0;
    S.motion = (uint8_t)m;
    if (R(0x3A0) != 4) S.treble = S.fly = 0;    /* dead, warping, the next stage */
    if (R(0x94) == 3) S.dashed = 1;
    else if (R(0x94) != 7 && S.dashed && ++S.dashed > 4) S.dashed = 0;   /* (a few frames between the dash and the jump) */
    for (int i = 0; i < 4; ++i) if (S.shot[i] && R(0x3A1 + i) != 9) S.shot[i] = 0;
    for (int i = 0; i < 14; ++i) if (!R(0x3A8 + i)) S.half &= (uint16_t)~(1 << i);
}

/* ---- his moves ---------------------------------------------------------------------------------- */
static void treble_step(void);
static void double_jump(void);
static int playing(void) { return !cyc_mod_isolated() && mm6_bass_selected() && R(0x3A0) == 4; }
/* 3F:E42C, once a frame before the player's code: $99 = left / right, $9A = A held, just taken from $40. */
static int input(uint16_t addr)
{
    (void)addr;
    s_ran = 1;
    if (mm6_zero_playing()) { mm6_zero_input(); return 0; }   /* [ZERO] */
    if (!playing() || mm6_controls_hurt() || R(0x9B)) return 0;
    int pad = R(0x40);
    P(0x9E, 0);                                 /* no charge */
    if (S.cool) --S.cool;
    treble_step();
    if (S.fly) {                                /* flying: MM6's air state all the time; no ladders, no dash */
        S.pad = (uint8_t)pad;
        P(0x40, pad &= ~0x0C);
        P(0x9A, R(0x94) != 7);
        if (S.fly == F_JOIN) P(0x99, 0);
        S.aim = AHEAD;
        return 0;
    }
    double_jump();
    if (!buster()) { S.aim = AHEAD; S.held = 0; return 0; }
    if ((pad & 0x40) && !S.held) S.cool = 0;    /* a new press fires at once */
    S.held = (pad & 0x40) != 0;
    P(0x40, pad & (S.held ? mm6_controls_slide() ? ~0x48 : ~0x4C : ~0x40));   /* (while he fires, up and down aim: no ladder, no dash but the button's, F9 f49194) */
    P(0x42, R(0x42) & ~0x40);
    if ((pad & 0x40) && !S.cool) P(0x42, R(0x42) | 0x40);   /* MM6's buster code fires on a new press */
    /* upside down (Gravity Man's stage) DOWN is over his head: straight down, with a side slanting; UP is at his feet (F9 184641, 184802) */
    const int over = mm6x_player_upside() ? 4 : 8;
    if (mm6_controls_slide()) pad &= ~4;            /* (the button's) */
    if (pad & 0x40) S.aim = pad & over ? pad & 3 ? UP_AHEAD : UP : pad & (12 - over) ? DOWN_AHEAD : AHEAD;
    if (R(0x94) <= 2 && S.held) {     /* on the ground: he turns, but does not walk */
        const int d = pad & 3;
        if (d == 1 || d == 2) { P(0x3CE, d); P(0x3B7, (R(0x3B7) & ~0x40) | (d == 1 ? 0x40 : 0)); }
        P(0x99, 0);
    }
    return 0;
}
/* [JUMP] The shop's double jump (user, 2026-12-26; Mega Man & Bass's, MM10 has none): once in the air, out of a jump or a fall, A starts MM6's
 * jump again (38:80D7: $05C8.$05B1, + = down), and letting go cuts it short as any other (38:811F). Out of a dash it keeps the dash's speed (air).
 * A y speed fraction of 0 is standing to MM6, or held by something (the Wire, a warp hole): the jump is his again. A spring that throws him up
 * faster than a jump is left alone. Not on Wave Man's jet ski. */
static void double_jump(void)
{
    if (R(0x94) != 7 || !R(0x5B1)) { S.jumped = 0; return; }
    const int v = (int16_t)(R(0x5C8) << 8 | R(0x5B1)), to = R(0x64B) == 9 ? -0x434 : -0x534;
    if (!R(0x9A) || S.jumped || v <= to || !mm6_shop_on(MM6_SHOP_JUMP) || mm6_shop_rescued() || mm6_jetski5_riding()) return;
    if (mm6x_player_upside() ? R(0x4B4) == 0xFF : !R(0x4B4) && R(0x4CB) >= 0xF0) return;   /* in a pit: too late */
    P(0x5C8, to >> 8); P(0x5B1, to);
    S.jumped = 1;
    mm6_stats_add(STAT_JUMPS, 1);
    LOG("double jump at y %d\n", R(0x4CB));
}
/* 38:81F0, a new object: X slot, Y type */
static int created(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (r.x < 1 || r.x > 4) return 0;
    S.shot[r.x - 1] = 0;
    if (!playing() || r.y != 9) return 0;
    S.shot[r.x - 1] = (uint8_t)(FRESH + 1 + S.aim + (mm6x_player_upside() ? TURNED : 0));
    S.cool = FIRE_EVERY;
    LOG("shot in slot %d, direction %d\n", r.x, S.aim);
    return 0;
}
/* 38:8CA3, a buster shot's loop, each frame before it moves by whole pixels ($05C8, $05DF): the rest of its speed is
 * carried in its fractions ($049D, $04E2) here */
static int fly(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    const int s = r.x;
    if (s < 1 || s > 4 || !S.shot[s - 1]) return 0;
    const int dir = (S.shot[s - 1] & DIR) - 1;
    if (dir < 0 || dir > 3) return 0;
    const int down = S.shot[s - 1] & TURNED ? -1 : 1;   /* (his feet are up) */
    if (S.shot[s - 1] & FRESH) {                /* (its first move brings it to the muzzle) */
        S.shot[s - 1] &= (uint8_t)~FRESH;
        const int side = right() ? 1 : -1, kind = R(0x94);
        const int8_t *m = S.shot[s - 1] & PASSES ? k_muzzle[0][0] : k_muzzle[kind == 7 ? 1 : kind == 4 || kind == 5 ? 2 : 0][dir];
        const int x = (R(0x46F) << 8 | R(0x486)) + side * (m[0] - k_speed[dir][0] / 256), y = R(0x4CB) + down * (FEET - 2 + m[1] - k_speed[dir][1] / 256);
        P(0x486 + s, x); P(0x46F + s, x >> 8); P(0x4CB + s, y < 0 ? 0 : y); P(0x4B4 + s, 0);
        P(0x49D + s, 0); P(0x4E2 + s, 0);
    }
    else if (!(S.shot[s - 1] & PASSES) && wpn_solid(R(0x46F + s) << 8 | R(0x486 + s), R(0x4CB + s))) {
        S.shot[s - 1] = 0;
        P(0x583 + s, 0); P(0x5C8 + s, 0); P(0x5DF + s, 0); P(0x4B4 + s, 1);   /* a wall: off the screen, where MM6 deletes it */
        return 0;
    }
    const int vx = (R(0x3CE + s) == 1 ? 1 : -1) * k_speed[dir][0], vy = down * k_speed[dir][1];
    const int fx = R(0x49D + s) + (vx & 255), fy = R(0x4E2 + s) + (vy & 255);
    P(0x49D + s, fx); P(0x4E2 + s, fy);
    P(0x5C8 + s, (vx >> 8) + (fx >> 8)); P(0x5DF + s, (vy >> 8) + (fy >> 8));
    return 0;
}
static void push(int v) { P(0xEB, v); P(0xED, v >> 8); }
static int facing(int v) { return R(0x3CE) == 1 ? v : -v; }
/* 38:8292, the slide begins, its frames just set ($95); 38:82D2, each frame of it, its speed just set ($EB / $ED) */
static int dash_begin(uint16_t addr) { (void)addr; if (playing() || mm6_zero_playing()) P(0x95, DASH_FRAMES); return 0; }
static int dash(uint16_t addr) { (void)addr; if ((playing() || mm6_zero_playing()) && R(0x64B) != 9) push(facing(DASH_SPEED)); return 0; }
/* 38:8BE7, his speed in the air just set: a jump out of a dash keeps the dash's */
static int air(uint16_t addr)
{
    (void)addr;
    const int d = R(0x99), his = mm6_zero_playing() ? mm6_zero_air() : 0;
    if (his) push(his);
    if (playing() && S.dashed && R(0x94) == 7 && (d == 1 || d == 2)) push(d == 1 ? DASH_SPEED : -DASH_SPEED);
    return 0;
}
void mm6_bass_landed(void) { S.dashed = 0; mm6_zero_landed(); }

/* The 1-UP has the face of who plays (issue 27): MM10's (set 1: frame 11 Mega Man, who keeps MM6's, 14 Proto Man, 16 Bass), 16 x 16, colours
 * 1 and 5 black, 2 and 3 the player's light and dark, 6 white, 7 skin. */
static void life_dot(void *ctx, int x, int y, int c) { uint8_t *px = ctx; if (x >= 0 && x < 16 && y >= 0 && y < 16 && !px[y * 16 + x]) px[y * 16 + x] = (uint8_t)c; }
const uint8_t *mm6_bass_life_face(void)
{
    static uint8_t px[2][256];
    static int8_t made[2];                                 /* -1: not in the files */
    if (mm6_coop_enabled() || !mm6_bass_guest()) return NULL;
    if (mm6_zero_selected()) return mm6_zero_life_face();
    const int bass = mm6_bass_selected();
    if (!made[bass]) made[bass] = plot(MM6_EN9X_SET10 | 1u, bass ? 16 : 14, 8, 13, 0, life_dot, px[bass]) ? 1 : -1;
    return made[bass] > 0 ? px[bass] : NULL;
}
/* His shot's picture: MM10's (set 0, frame 70: 8 x 8, a white ball with a cream rim and a black edge) where MM6 draws its own (tile $85 of
 * anim $11, in the colours black, white and cream), in all its places (class 0: one that bounced off, issue 41). */
static void ball_dot(void *ctx, int x, int y, int c) { uint8_t (*px)[32] = ctx; if (x >= 0 && x < 32 && y >= 0 && y < 32 && !px[y][x]) px[y][x] = c == 6 ? 2 : c == 7 ? 3 : 1; }
const uint8_t *mm6_bass_shot_tile(int owner, int tile)
{
    static uint8_t t[16];
    static int made;                                       /* -1: not in the files */
    const int stop = tile == 0x71 && owner >= 1 && owner <= 3 && mm6_bass_selected() && wpn_sel_k() == 23;   /* the Flash Stopper's pellets, MM4's for the others (F9 101047) */
    if (!stop && (owner < 1 || owner > 4 || tile != 0x85 || (R(0x583 + owner) && R(0x583 + owner) != 0x11) || !mm6_bass_selected())) return NULL;
    if (!made) {
        uint8_t px[32][32] = {{0}};
        int left = 32, top = 32, right_ = -1, bottom = -1;
        made = -1;
        plot(SET_FX, 70, 16, 16, 0, ball_dot, px);
        for (int y = 0; y < 32; ++y) for (int x = 0; x < 32; ++x) if (px[y][x]) {
            if (x < left) left = x;
            if (x > right_) right_ = x;
            if (y < top) top = y;
            if (y > bottom) bottom = y;
        }
        if (right_ >= left && right_ - left < 8 && bottom - top < 8) {
            for (int y = top; y <= bottom; ++y) for (int x = left; x <= right_; ++x) {
                const int bit = 7 - (x - left);
                t[y - top] |= (uint8_t)((px[y][x] & 1) << bit); t[y - top + 8] |= (uint8_t)((px[y][x] >> 1) << bit);
            }
            made = 1;
        }
        LOG("shot picture %d: %d x %d\n", made, right_ - left + 1, bottom - top + 1);
    }
    return made > 0 ? t : NULL;
}

/* 3F:E512, a free player slot from X = 3 down: his fourth shot takes slot 4 */
static int slot4(uint16_t addr)
{
    (void)addr;
    if (!playing()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (r.x == 3 && r.y == 9 && R(0x3A3) && R(0x3A2) && R(0x3A1) && !R(0x3A4)) { r.x = 4; cyc_mod_set_regs(&r); }
    return 0;
}
/* 38:9067, shot X hits object Y (its class lets it): MM6 puts the shot's damage in Y's inbox and deletes the shot.
 * An ordinary enemy takes every second of his shots: the first is only used up */
static int half(uint16_t addr)
{
    (void)addr;
    if (!playing() || S.fly || R(0x642)) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    const int s = r.y;
    if (s < 8 || s > 0x15 || r.x < 1 || r.x > 4 || !S.shot[r.x - 1] || S.shot[r.x - 1] & PASSES || R(0x583 + r.x) != 0x11) return 0;
    if (mm6_enemies_shrugs(s)) return 0;            /* guarding, or proof against a buster: no damage to halve, its own sound (issue 35) */
    const uint16_t bit = (uint16_t)(1u << (s - 8));
    S.half ^= bit;
    LOG("hit slot %d type %02X hp %d%s\n", s, R(0x3A0 + s), R(0x3E5 + s), S.half & bit ? " (half)" : "");
    if (!(S.half & bit)) return 0;
    P(0x3A0 + r.x, 0); S.shot[r.x - 1] = 0;
    SND(SE10_HIT, 0x29);
    return 1;
}

/* ---- Treble Boost ------------------------------------------------------------------------------- */
static int chosen(void) { return mm6_weapons_selected() == MM6_BASS_TREBLE && !mm6_controls_buster_held(); }
static int feet_y(void) { return (int8_t)R(0x4B4) * 256 + R(0x4CB) + FEET; }
static int player_x(void) { return R(0x46F) << 8 | R(0x486); }
static void leave(void) { S.treble = T_LEAVE; S.tt = 0; S.tv = 0; }
static void end_flight(const char *why)
{
    LOG("flight over: %s\n", why);
    S.fly = F_NO; S.vx = S.vy = 0;
    S.tx = player_x() * 256; S.ty = feet_y() * 256;
    leave();
}
static void treble_step(void)
{
    if (S.fly) {
        ++S.ft;
        if (mm6_weapons_selected() != MM6_BASS_TREBLE) end_flight("another weapon");
        else if (S.fly == F_JOIN) { if (S.ft >= JOIN) { S.fly = F_FLY; S.ft = 0; S.unit = 0; } }
        else if (++S.unit >= FLY_UNIT) { S.unit = 0; wpn_use(MM6_BASS_TREBLE, 1); if (wpn_energy(MM6_BASS_TREBLE) <= 0) end_flight("no energy"); }
        return;
    }
    if (!S.treble) return;
    ++S.tt;
    const int x = (int)(S.tx >> 8);
    switch (S.treble) {
    case T_BEAM:
        for (int n = (int)(S.tv >> 8); n >= 0; --n) {           /* through what is above him, to the floor at his height or below */
            S.ty += 256;
            const int y = (int)(S.ty >> 8);
            if (y >= feet_y() - 8 && wpn_solid(x, y) && !wpn_solid(x, y - 8)) { S.treble = T_LAND; S.tt = 0; S.ty = (y & ~15) * 256; return; }
            if (y > 256) { S.treble = T_NONE; return; }
        }
        if ((S.tv += BEAM_G) > BEAM_MAX) S.tv = BEAM_MAX;
        break;
    case T_LAND: if (mm6_shop_motion_over(SET_FX, 7, S.tt)) { S.treble = T_WAIT; S.tt = 0; } break;
    case T_WAIT: {
        const int dx = player_x() - x, dy = feet_y() - (int)(S.ty >> 8);
        if (S.tt >= WAITS || !chosen()) leave();
        else if (dx > -16 && dx < 16 && dy > -20 && dy < 20 && !mm6_controls_hurt()) {
            S.treble = T_NONE; S.fly = F_JOIN; S.ft = 0; S.vx = S.vy = 0;
            LOG("joined\n");
            SND(0x19, 0x2B);
        }
        break;
    }
    case T_LEAVE: if (mm6_shop_motion_over(SET_FX, 8, S.tt)) { S.treble = T_RISE; S.tt = 0; S.tv = BEAM_V; } break;
    case T_RISE:
        S.ty -= S.tv;
        if ((S.tv += BEAM_G) > BEAM_MAX) S.tv = BEAM_MAX;
        if ((S.ty >> 8) < -8) S.treble = T_NONE;
        break;
    }
    if (x - wpn_cam_x() < -64 || x - wpn_cam_x() > 320) S.treble = T_NONE;
}
/* one shot of MM6's own type 9, made as mm6_proto.c makes its reflected ones: the constructor in isolation, its fields copied */
static int shoot(int dir, int passes)
{
    int slot;
    for (slot = 1; slot <= 4; ++slot) if (!R(0x3A0 + slot)) break;
    if (slot > 4 || !cyc_mod_isolate_begin()) return 0;
    CycModRegs c;
    uint8_t f[30];
    int n = 0;
    cyc_mod_regs(&c);
    c.y = 0x3A;
    int ok = cyc_mod_call(0xCBC0, &c);
    c.x = (uint8_t)slot; c.y = 9;
    if (ok) ok = cyc_mod_call(0x81F0, &c);
    for (int b = 0x3A0; b <= 0x63B; b += 23) f[n++] = R(b + slot);
    cyc_mod_isolate_end();
    if (!ok) return 0;
    n = 0;
    for (int b = 0x3A0; b <= 0x63B; b += 23) P(b + slot, f[n++]);
    P(0x3FC + slot, 255); P(0x3CE + slot, R(0x3CE));
    S.shot[slot - 1] = (uint8_t)(FRESH | (passes ? PASSES : 0) | (mm6x_player_upside() ? TURNED : 0) | (dir + 1));
    return 1;
}
int mm6_bass_treble_fire(int k)
{
    if (!playing() || !(R(0x42) & 0x40) || S.fly == F_JOIN) return 0;
    if (S.fly == F_FLY) {                       /* three at once, the next when all are gone */
        if (S.shot[0] || S.shot[1] || S.shot[2] || S.shot[3]) return 0;
        return shoot(UP_AHEAD, 1) + shoot(AHEAD, 1) + shoot(DOWN_AHEAD, 1) > 0;
    }
    if (!wpn_can_shoot()) return 0;
    if (S.treble) return shoot(AHEAD, 0);       /* (a plain shot while he is out) */
    if (wpn_energy(k) <= 0) return 0;
    S.treble = T_BEAM; S.tt = 0; S.tv = BEAM_V; S.ty = -8 * 256;
    S.tx = (player_x() + (right() ? CALL_AHEAD : -CALL_AHEAD)) * 256;
    LOG("Treble called\n");
    return 0;
}
int mm6_bass_flying(void) { return playing() && S.fly; }
static int near0(int v, int by) { return v > by ? v - by : v < -by ? v + by : 0; }
static int toward(int v, int d) { v += d * FLY_ADD; return v > FLY_MAX ? FLY_MAX : v < -FLY_MAX ? -FLY_MAX : v; }
/* 38:86D5, the player's move, his x speed in $EB / $ED, before gravity ($40, $18 under water) joins his y speed */
static int fly_move(uint16_t addr)
{
    (void)addr;
    if (!playing() || !S.fly || mm6_controls_hurt()) return 0;
    if (S.fly == F_FLY) {
        const int h = S.pad & 3, v = S.pad & 0x0C;
        S.vx = (int16_t)(h == 1 ? toward(S.vx, 1) : h == 2 ? toward(S.vx, -1) : near0(S.vx, FLY_SLOW));
        S.vy = (int16_t)(v & 8 ? toward(S.vy, -1) : v & 4 ? toward(S.vy, 1) : near0(S.vy, FLY_SLOW));
        if (feet_y() < 36 && S.vy < 0) S.vy = 0;                 /* not out at the top */
        ++S.lift;
    } else S.vx = S.vy = 0;
    push(S.vx);
    int want = S.vy;
    if (!want && S.fly == F_FLY) want = S.lift & 16 ? 0x20 : -0x20;   /* the idle bob: 2 px each way in 32 frames */
    if (!(want & 255)) ++want;                  /* (MM6 takes a y speed of 0 for standing) */
    want -= R(0x64B) == 8 ? 0x18 : 0x40;
    P(0x5B1, want); P(0x5C8, want >> 8);
    return 0;
}
/* 38:8146, the air state asks whether he has landed ($05B1 = 0): not while he flies */
static int fly_on(uint16_t addr)
{
    (void)addr;
    if (playing() && S.fly && !R(0x5B1)) { P(0x5B1, 1); S.vy = 0; }
    return 0;
}
/* 38:8EED, $96 = he was hit this frame: in flight it costs energy only */
static int fly_hit(uint16_t addr)
{
    (void)addr;
    if (playing() && S.fly && R(0x96)) { P(0x96, 0); P(0xA2, 90); SND(SE10_DAMAGE, 0x25); }
    return 0;
}
/* 38:932A / 933D, the pause menu offers MM6's Rush adaptors by these bits: not to him */
static int no_rush(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated() || (!mm6_bass_treble() && !mm6_zero_selected())) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    r.a &= 0xFE;
    cyc_mod_set_regs(&r);
    return 0;
}
void mm6_bass_build(void)
{
    memset(S.show[0], 0, sizeof S.show[0]);
    if (cyc_mod_isolated() || !mm6_bass_selected()) return;
    Mm6ShopHelper h[2];
    for (int i = 0, n = mm6_shop_helper(h); i < n; ++i) {
        S.show[0][1 + i].set = 3; S.show[0][1 + i].flip = (uint8_t)h[i].flip;
        S.show[0][1 + i].frame = (int16_t)mm6_shop_motion_frame(SET_HELP, h[i].motion, h[i].tick);
        S.show[0][1 + i].x = (int16_t)h[i].x; S.show[0][1 + i].y = (int16_t)h[i].y;
    }
    if (!S.treble) return;
    const int fx = S.treble != T_WAIT, m = S.treble == T_BEAM || S.treble == T_RISE ? 6 : S.treble == T_LAND ? 7 : S.treble == T_LEAVE ? 8 : 1;
    S.show[0][0].set = (uint8_t)(fx ? 1 : 2);
    S.show[0][0].frame = (int16_t)mm6_shop_motion_frame(fx ? SET_FX : SET_TREBLE, m, S.tt);
    S.show[0][0].x = (int16_t)((S.tx >> 8) - wpn_cam_x()); S.show[0][0].y = (int16_t)((S.ty >> 8) - 2);
    S.show[0][0].flip = (S.tx >> 8) < player_x();   /* he looks at Bass */
}
void mm6_bass_latch(void) { memcpy(S.show[1], S.show[0], sizeof S.show[1]); }
int mm6_bass_objects(void) { return S.show[1][0].set || S.show[1][1].set || S.show[1][2].set; }
typedef struct { uint32_t *out; int width, origin; } Canvas;
static uint32_t treble_color(int c) { return c == 2 ? 0xFF7B00F7u : c == 3 ? 0xFF737373u : s_color[c & 15]; }
static void view_dot(void *ctx, int x, int y, int c) { const Canvas *v = ctx; mm6_view_dot(v->out, v->width, v->origin, x, y, treble_color(c)); }
void mm6_bass_draw(uint32_t *out, int width, int origin)
{
    Canvas v = {out, width, origin};
    static const unsigned k_set[4] = {0, SET_FX, SET_TREBLE, SET_HELP};
    if (mm6_bass_ready()) for (int i = 0; i < 3; ++i) if (S.show[1][i].set) plot(k_set[S.show[1][i].set & 3], S.show[1][i].frame, S.show[1][i].x, S.show[1][i].y, S.show[1][i].flip, view_dot, &v);
}
typedef struct { void (*dot)(void *, int, int, uint32_t); void *ctx; uint8_t seen[240][256]; } Shop;
static void shop_dot(void *ctx, int x, int y, int c)
{
    Shop *p = ctx;
    if (x < 0 || x > 255 || y < 0 || y > 239 || p->seen[y][x]) return;
    p->seen[y][x] = 1; p->dot(p->ctx, x, y, s_color[c & 15]);
}
void mm6_bass_shop(void (*dot)(void *, int, int, uint32_t), void *ctx)
{
    static Shop p;
    int k, c, t;
    if (!mm6_shop_people(&k, &c, &t) || !mm6_bass_ready()) return;
    memset(&p, 0, sizeof p);
    p.dot = dot; p.ctx = ctx;
    plot(SET_REGGAE, mm6_shop_motion_frame(SET_REGGAE, k, t), MM6_SHOP_KEEPER_X, MM6_SHOP_FEET, 0, shop_dot, &p);
    plot(SET_SCENE, mm6_shop_motion_frame(SET_SCENE, c, t), MM6_SHOP_CUSTOMER_X, MM6_SHOP_FEET, 0, shop_dot, &p);
}

/* ---- the host ----------------------------------------------------------------------------------- */
static const struct { const char *id; uint16_t addr; NESModFunctionEntryCallback cb; } k_hook[] = {
    {"mm6.bass.input", 0xE42C, input}, {"mm6.bass.created", 0x81F0, created}, {"mm6.bass.fly", 0x8CA3, fly},
    {"mm6.bass.dash-begin", 0x8292, dash_begin}, {"mm6.bass.dash", 0x82D2, dash}, {"mm6.bass.air", 0x8BE7, air},
    {"mm6.bass.slot4", 0xE512, slot4}, {"mm6.bass.half", 0x9067, half}, {"mm6.bass.fly-move", 0x86D5, fly_move},
    {"mm6.bass.fly-on", 0x8146, fly_on}, {"mm6.bass.fly-hit", 0x8EED, fly_hit},
    {"mm6.bass.no-power", 0x932D, no_rush}, {"mm6.bass.no-jet", 0x933D, no_rush},
};
enum { HOOKS = sizeof k_hook / sizeof *k_hook };
void mm6_bass_power(void)
{
    memset(&S, 0, sizeof S);
    for (int i = 0; i < HOOKS; ++i) nes_mod_set_function_hook_enabled(k_hook[i].id, 1);
}
static int get(uint8_t *out, int cap) { if (cap < (int)sizeof S) return -1; S.ver = 1; memcpy(out, &S, sizeof S); return sizeof S; }
static int valid(const uint8_t *in, int len)
{
    if (!len) return 1;                         /* a state from before Bass */
    if (!in || len != (int)sizeof S) return 0;
    Bass b;
    memcpy(&b, in, sizeof b);
    if (b.ver != 1 || b.motion > 50 || b.aim > 3 || b.treble > T_RISE || b.fly > F_FLY) return 0;
    for (int i = 0; i < 6; ++i) if (b.show[i / 3][i % 3].set > 3) return 0;
    for (int i = 0; i < 4; ++i) if ((b.shot[i] & DIR) > 4) return 0;
    return 1;
}
static int set(const uint8_t *in, int len) { if (!valid(in, len)) return 0; memset(&S, 0, sizeof S); if (len) memcpy(&S, in, sizeof S); return 1; }
void mm6_bass_register(void)
{
    for (int i = 0; i < HOOKS; ++i) nes_mod_register_function_entry_plugin(k_hook[i].id, k_hook[i].addr, k_hook[i].cb);
    nes_mod_register_savestate_hook("mm6.bass", get, set);
    nes_mod_register_savestate_validator("mm6.bass", valid);
}
