/* [S.ADAPT] Mega Man 7's Super Adapter, by Rockman 7 FC (rm7fc.exe; the addresses are its): Rush as armour, given by the four letters
 * R U S H of Burst, Cloud, Junk and Freeze Man's stages (user, 2026-12-29). Put on in the pause menu's top row, beside MM6's Jet and
 * Power Mega Man (user), with the buster; it costs no energy. A weapon in hand (L / R, the wheel) hides it until the buster is back.
 *
 *  - the buster fires as ever, three shots; half charged it gives nothing ($492B16).
 *  - fully charged the right arm flies ($4935BC, TSuperArm $4C8120): 4 px a frame, 64 px straight on. It does 4 where the buster does 1, and
 *    comes back after a hit, through everything. Without his arm he does not shoot; B held until it is back charges the next one.
 *  - with the homing part it goes for the nearest enemy before him within 224 px, turning 10 degrees a frame, for 180 frames at most; with
 *    none 96 px straight on. There the part is in Turbo Man's stage; here the shop sells it (user, 2026-12-29: 800 screws).
 *  - no slide ($491C3E): Down and jump jumps, as with MM6's two.
 *  - jump again in the air ($491BF0): 20 frames of jets, 2 px up and 2 px on each; once until he lands, not under water.
 * There Rush comes down and joins him; here he is put on in the menu, and the last part of that, the flashing, is shown while he stands.
 *
 * The buster is MM6's (38:862C). The arm is its full charge shot (type $0B, slot 1-3), hidden and moved by us, its hit $14 (Power Mega
 * Man's punch); MM6 deletes it at a hit, and the way back is ours alone. Pictures: his sheets, NES colours, drawn by mm6_view.c. */
#include "mm6_adapt.h"
#include "mm6_zero.h"
#include "mm6_bass.h"
#include "mm6_coop.h"
#include "mm6_crossover.h"
#include "mm6_keep.h"
#include "mm6_music7.h"
#include "mm6_rm7fc.h"
#include "mm6_set4.h"
#include "mm6_shop.h"
#include "mm6_weapons.h"
#include "mm6_weapons_ai.h"
#include "cyc_core.h"
#include "cyc_render.h"
#include "cyc_ring.h"
#include "mod_function_hooks.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG(...) do { if (getenv("MM6_ADAPT_TRACE")) { fprintf(stderr, "[adapt] frame %u ", (unsigned)cyc_ring_frame); fprintf(stderr, __VA_ARGS__); } } while (0)
enum { HIS_STATE = 0x94, ON_LADDER = 4, IN_AIR = 7, CHARGE = 0x9E, HALF = 0x24, FULL_AT = 0x06AB, FULL_SHOT = 0x0B };
enum { HOME, OUT, BACK };
enum { TURNS = 36, SPEED = 1024, REACH = 224, STRAIGHT = 96, SHORT = 64, LONGEST = 180, JETS = 20, JOIN = 51 };

typedef struct {
    uint8_t worn, join, jets, jetted;          /* join, jets: frames left */
    uint8_t arm, slot, fresh, target, turn, left;   /* target: its enemy slot, 0 none; turn: 10 degrees each, 0 right, 9 down */
    uint8_t type, quiet;                       /* the target's object type; frames in which MM6's shot sounds are not for him */
    uint16_t timer;
    uint8_t fire;                              /* B was down in the last frame of the arm's way (in the room before x: older states have 0 there) */
    int32_t x, y;                              /* the arm, 1/256 world px */
    uint8_t top;                               /* the menu's cursor is on S */
    struct { uint8_t on, left, frame; int16_t x, y; } show[2];   /* being built, on the screen */
} Adapt;
static Adapt S;
NES_MOD_CONSTRUCTOR(keep_adapt) { MM6_KEEP("mm6.adapt", S); }

int mm6_adapt_has(void)
{
    return mm6_rm7_ready() && (mm6_weapons_mm7_plates() & 15) == 15 && !mm6_coop_enabled() && !mm6_bass_selected() && !mm6_zero_selected();
}
int mm6_adapt_worn(void) { return S.worn && mm6_adapt_has(); }
void mm6_adapt_wear(int on)
{
    on = on && mm6_adapt_has();
    if (on && !S.worn) S.join = JOIN + 1;
    if (on != S.worn) { S.arm = HOME; S.jets = 0; LOG("%s\n", on ? "on" : "off"); }
    if (!on) S.join = 0;
    S.worn = (uint8_t)on;
}
/* the armour is what he plays with now ($0698: a weapon-get demo) */
static int on(void) { return S.worn && !R(0x0699) && !R(0x9B) && !R(0x0698) && !cyc_mod_isolated() && mm6_adapt_has(); }
static int playing(void) { return on() && R(0x03A0) == 4 && R(0x03E5) < 28; }
static int his_x(void) { return R(0x046F) << 8 | R(0x0486); }
static int right(void) { return (R(0x03B7) & 0x40) != 0; }
static void sfx(int id, int mm6) { if (!mm6_music7_sfx(id)) SOUND(mm6); }

/* ---- the arm ---- */
static int along(int turn)                                 /* 1024 * cos(10 degrees * turn) */
{
    static const int16_t k[10] = {1024, 1008, 962, 887, 784, 658, 512, 350, 178, 0};
    const int t = turn % TURNS;
    return t <= 9 ? k[t] : t <= 18 ? -k[18 - t] : t <= 27 ? -k[t - 18] : k[36 - t];
}
static int down(int turn) { return along((turn + 27) % TURNS); }
static int toward(int dx, int dy)
{
    int best = 0, most = -1;
    for (int t = 0; t < TURNS; ++t) { const int d = dx * along(t) + dy * down(t); if (!t || d > most) { most = d; best = t; } }
    return best;
}
static int enemy_x(int t) { return R(0x046F + t) << 8 | R(0x0486 + t); }
static int seen(int t)
{
    const int x = enemy_x(t) - wpn_cam_x();
    return wpn_hittable(t) && !R(0x04B4 + t) && x >= 0 && x < 256;
}
static int nearest(int x, int y, int way)
{
    int best = 0, d2 = REACH * REACH;
    for (int t = 8; t <= 0x15; ++t) {
        if (!seen(t)) continue;
        const int dx = enemy_x(t) - x, dy = R(0x04CB + t) - y;
        if (dx * way <= 0 || dx * dx + dy * dy >= d2) continue;
        d2 = dx * dx + dy * dy; best = t;
    }
    return best;
}
static void back(const char *why) { S.arm = BACK; LOG("arm back: %s\n", why); }
/* 38:81F0, a new object: X slot, Y type */
static int created(uint16_t addr)
{
    (void)addr;
    if (!playing()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (r.x < 1 || r.x > 3 || r.y != FULL_SHOT || S.arm) return 0;
    const int way = right() ? 1 : -1;
    S.arm = OUT; S.slot = r.x; S.fresh = 1; S.timer = 0; S.left = way < 0; S.quiet = 3;
    S.x = (his_x() + 11 * way) * 256; S.y = R(0x04CB) * 256;
    S.target = (uint8_t)(mm6_shop_on(MM6_SHOP_ARM) ? nearest(S.x >> 8, S.y >> 8, way) : 0);
    S.type = S.target ? R(0x03A0 + S.target) : 0;
    S.turn = (uint8_t)(way > 0 ? 0 : 18);
    if (S.target) S.turn = (uint8_t)toward(enemy_x(S.target) - (S.x >> 8), R(0x04CB + S.target) - (S.y >> 8));
    sfx(SE7_dwrap, 0x28);
    LOG("arm out, target %d\n", S.target);
    return 0;
}
/* 38:8CA3, a buster shot's loop, each frame before it moves by $05C8, $05DF */
static int fly(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated() || S.arm != OUT) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    const int s = r.x;
    if (s != S.slot) return 0;
    W(0x05C8 + s, 0); W(0x05DF + s, 0);
    W(0x03B7 + s, R(0x03B7 + s) | 1);                     /* (hidden: drawn by us) */
    W(0x0583 + s, 0x14); W(0x059A + s, wpn_hitbox(17, 11));
    if (!S.fresh) {
        ++S.timer;
        const char *over = NULL;
        if (S.target) {
            const int t = S.target, dx = (S.x >> 8) - his_x(), dy = (S.y >> 8) - R(0x04CB);
            if (!seen(t) || R(0x03A0 + t) != S.type) over = "no enemy";
            else if (S.timer >= LONGEST || dx * dx + dy * dy >= REACH * REACH) over = "far";
            else {
                const int want = toward(enemy_x(t) - (S.x >> 8), R(0x04CB + t) - (S.y >> 8)), d = (want - S.turn + TURNS) % TURNS;
                if (d) S.turn = (uint8_t)((S.turn + (d <= TURNS / 2 ? 1 : TURNS - 1)) % TURNS);
            }
        } else if (S.timer > (mm6_shop_on(MM6_SHOP_ARM) ? STRAIGHT : SHORT) / 4) over = "far";
        if (over) {
            back(over);
            W(0x0583 + s, 0); W(0x04B4 + s, 1);           /* off the screen, where MM6 deletes it */
            return 0;
        }
        S.x += along(S.turn); S.y += down(S.turn);
        S.left = along(S.turn) < 0;
    }
    S.fresh = 0;
    const int x = S.x >> 8, y = S.y >> 8;
    W(0x0486 + s, x); W(0x046F + s, x >> 8); W(0x049D + s, 0);
    W(0x04CB + s, y); W(0x04B4 + s, y < 0 || y > 239); W(0x04E2 + s, 0);
    return 0;
}
static void come_back(void)
{
    const int dx = his_x() * 256 - S.x, dy = R(0x04CB) * 256 - S.y, px = dx / 256, py = dy / 256;
    if (px * px + py * py <= 64 || px > 512 || px < -512) {
        S.arm = HOME;
        sfx(SE7_armreturn, 0x2B);
        LOG("arm home\n");
        return;
    }
    const int t = toward(px, py);
    S.x += along(t); S.y += down(t);
    S.left = along(t) < 0;
}

/* ---- his moves ---- */
/* 3F:E42C, once a frame before the player's code: $40 held, $42 new, $99 = left / right, $9A = A new */
static int input(uint16_t addr)
{
    (void)addr;
    if (!playing()) return 0;
    if (S.join > JOIN) { S.join = JOIN; sfx(SE7_combine, 0x2B); }
    /* While the arm is away B does nothing ($492AAB). Who holds it when the arm is home charges at once, without a shot: that comes of a press only ($492AE1). MM6 takes B for
     * pressed then, as it is hidden from it until that frame (F9 report d743d0) */
    const int away = S.arm, held = R(0x40) & 0x40;
    if (S.arm == BACK) come_back();
    if (S.arm) { W(0x40, R(0x40) & ~0x40); W(0x42, R(0x42) & ~0x40); W(CHARGE, 0); }
    else if (away && S.fire && held) W(0x42, R(0x42) & ~0x40);
    S.fire = S.arm && held;
    if (R(HIS_STATE) <= 2 && R(0x9A)) W(0x40, R(0x40) & ~4);   /* no slide */
    if (R(HIS_STATE) != IN_AIR || !R(0x05B1)) { S.jets = S.jetted = 0; return 0; }
    if (mm6_controls_hurt()) { S.jets = 0; return 0; }
    if (R(0x9A) && !S.jetted && !S.jets && R(0x064B) != 8 && !mm6_jetski5_riding() &&
        (mm6x_player_upside() ? R(0x04B4) != 0xFF : !(R(0x04B4) == 0 && R(0x04CB) >= 0xF0))) {
        S.jets = JETS + 1; S.jetted = 1;
        sfx(SE7_jet, 0x2B);
        LOG("jets at y %d\n", R(0x04CB));
    }
    if (!S.jets) return 0;
    if (!--S.jets) { W(0x05C8, 0); W(0x05B1, 1); return 0; }
    W(0x05C8, 0xFD); W(0x05B1, 0xC1);                     /* -2 px, and MM6's gravity before it moves him (a fraction of 0 is "standing") */
    W(0x99, R(0x03CE)); W(0x40, R(0x40) | 0x80);         /* (let go, MM6 would end the rise) */
    return 0;
}
/* 38:8BE7, his speed in the air just set */
static int air(uint16_t addr)
{
    (void)addr;
    if (playing() && S.jets) { const int v = R(0x03CE) == 1 ? 0x200 : -0x200; W(0xEB, v); W(0xED, v >> 8); }
    return 0;
}
static int go(uint16_t addr)                               /* on at addr */
{
    CycModRegs r;
    cyc_mod_regs(&r);
    const uint8_t s = (uint8_t)(r.s - 2);
    W(0x0100 + (uint8_t)(s + 1), (uint8_t)(addr - 1)); W(0x0100 + (uint8_t)(s + 2), (uint8_t)((addr - 1) >> 8));
    r.s = s;
    cyc_mod_set_regs(&r);
    return 1;
}
/* 38:863C, B is let go: half a charge gives nothing; on where MM6 ends the charge's colours and sound */
static int let_go(uint16_t addr)
{
    (void)addr;
    if (!playing() || R(CHARGE) < HALF || R(CHARGE) >= R(FULL_AT)) return 0;
    W(CHARGE, 0);
    return go(0x867B);
}
int mm6_adapt_sound(uint8_t id) { return S.quiet && (id == 0x23 || id == 0x28) && mm6_music7_ready(); }

/* ---- his pictures: image/rockman.bmp from row 39 on, 32 x 32 px each; his x there + 16 and y + 19 are ours ---- */
enum { SHEET_Y = 1248, W_ = MM6_BASS_W, OX = MM6_BASS_OX, OY = MM6_BASS_OY, HEAD = 0x80 };
enum { R_JOIN, R_PLAIN, R_FIRE, R_CHARGE, R_ARMLESS = 7, R_ARMLESS_FIRE, R_JETS, COLS = 12 };
static uint8_t s_pic[2][MM6_ADAPT_POSES][W_ * W_];         /* Mega Man; Proto Man */
static int s_loaded;                                       /* 1 there, -1 not */
static int cell(const uint8_t *sheet, int w, int pose, int x, int y)   /* NES colour, -1 clear */
{
    if (x < 0 || x > 31 || y < 0 || y > 31) return -1;
    const int c = sheet[(SHEET_Y + pose / COLS * 32 + y) * w + pose % COLS * 32 + x];
    return c == 255 ? -1 : c & 63;
}
/* Proto Man: his head on the armour, as on MM6's two. Where the head is in a picture: where the standing one's fits best, colours of
 * the charge left out of it (its outline only); not there when he is seen from behind. */
static int head_at(const uint8_t *sheet, int w, int pose, int *hx, int *hy)
{
    int best = 0, all = 0;
    for (int dy = -8; dy <= 4; ++dy) for (int dx = -3; dx <= 4; ++dx) {
        int n = 0;
        for (int y = 9; y <= 18; ++y) for (int x = 12; x <= 20; ++x) n += cell(sheet, w, R_PLAIN * COLS + 1, x, y) == cell(sheet, w, pose, x + dx, y + dy);
        if (n > best) { best = n; *hx = dx; *hy = dy; }
    }
    all = 10 * 9;
    return best * 10 >= all * 6;
}
static int load(void)
{
    int w, h;
    const uint8_t *p = mm6_rm7_sheet("rockman", &w, &h);
    if (!p || w < COLS * 32 || h < SHEET_Y + MM6_ADAPT_POSES / COLS * 32) return 0;
    const CycProtoAtlas *a = mm6_proto_atlas();
    for (int pose = 0; pose < MM6_ADAPT_POSES; ++pose) {
        for (int y = 0; y < 32; ++y) for (int x = 0; x < 32; ++x) {
            const int c = cell(p, w, pose, x, y);
            if (c >= 0) s_pic[0][pose][(y - 29 + OY) * W_ + OX + 15 - x] = (uint8_t)(c | 0x40);   /* (turned: he faces left) */
        }
        memcpy(s_pic[1][pose], s_pic[0][pose], W_ * W_);
        /* the head's place: from the row's plain picture, whose colours are the standing one's */
        const int row = pose / COLS, col = pose % COLS, of = row >= 14 ? 14 : row >= R_JETS && row != 10 ? R_JETS : row >= R_CHARGE && row < R_ARMLESS ? R_PLAIN : row;
        int hx = 0, hy = 0;
        if (!a || row < R_PLAIN || !head_at(p, w, of * COLS + col, &hx, &hy)) continue;
        const CycProtoPose *q = &a->poses[CYC_PROTO_IDLE0];
        for (int y = 7; y < 20; ++y) for (int x = 10; x < 23; ++x) {
            const int at = (y + hy - 29 + OY) * W_ + OX + 15 - x - hx;
            if (at >= 0 && at < W_ * W_) s_pic[1][pose][at] = 0;
        }
        for (int y = 8; y < 20; ++y) for (int x = 0; x < q->width; ++x) {
            const int c = q->pixels[y * 32 + x];
            const int dx = x - q->origin_x - hx, dy = y + q->top_y + hy;
            const int at = (dy - 9 + OY) * W_ + OX + dx;
            if (c && at >= 0 && at < W_ * W_) s_pic[1][pose][at] = (uint8_t)(HEAD | c);
        }
    }
    return 1;
}
const uint8_t *mm6_adapt_picture(int pose)
{
    if (!s_loaded) s_loaded = load() ? 1 : -1;
    return s_loaded == 1 && pose >= 0 && pose < MM6_ADAPT_POSES ? s_pic[mm6_proto_selected() != 0][pose] : NULL;
}
const uint8_t *mm6_adapt_mega(int pose) { return mm6_adapt_picture(pose) ? s_pic[0][pose] : NULL; }
uint32_t mm6_adapt_color(int i)
{
    const CycProtoAtlas *a = mm6_proto_atlas();
    return i & HEAD ? a ? a->colors[(i & 0x3F) - 1] : 0xFF000000u : cyc_render_color_value((uint8_t)(i & 0x3F));
}
int mm6_adapt_body(Mm6ProtoBody *b)
{
    if (!on() || mm6_proto_beaming() || !mm6_adapt_picture(0)) return 0;
    const int kind = R(HIS_STATE), step = R(0x0510) >> 1 & 3, fire = R(0x98) || R(0x9D);
    static const uint8_t run[4] = {4, 5, 6, 5};
    int col = 1, row = fire ? R_FIRE : R_PLAIN;
    memset(b, 0, sizeof *b);
    b->who = MM6_BODY_ADAPT;
    b->active = (uint8_t)(R(0x03A0) == 4 && R(0x03E5) < 28);
    b->x = (uint8_t)(R(0x0486) - R(0xF7)); b->y = (uint8_t)(R(0x04CB) - R(0xF9));
    b->right = (uint8_t)right(); b->flipped = (R(0x03B7) & 128) != 0 || mm6x_player_upside(); b->behind = (R(0x03B7) & 32) != 0;
    for (int i = 0; i < 8; ++i) b->palette[i] = R(0x0370 + i);
    if (mm6_controls_hurt()) { col = 8; row = R_PLAIN; }
    else if (kind == IN_AIR) col = 7;
    else if (kind == ON_LADDER) col = 9 + (step & 1);
    else if (kind == 5) col = 11;
    else if (kind == 2 || kind == 3) col = run[step];
    else if (kind == 1) col = 3;
    else if (!fire && (cyc_ring_frame & 127) < 8) col = 2;
    const int was = row == R_FIRE, charge = R(CHARGE), t = (int)(cyc_ring_frame & 3) >> 1;
    if (S.arm) row = was ? R_ARMLESS_FIRE : R_ARMLESS;
    else if (!was && charge >= R(FULL_AT)) { static const uint8_t k[3] = {R_PLAIN, 5, 6}; row = k[cyc_ring_frame / 2 % 3]; }
    else if (!was && charge >= HALF && t) row = charge < HALF + 16 ? R_CHARGE : R_CHARGE + 1;
    if (S.jets && kind == IN_AIR) {                        /* rows 9 plain, 10 firing, 11-14 charging, 15 without his arm */
        col = 4 + S.jets % 6 / 2;
        row = S.arm ? 15 : was ? 10 : row >= R_CHARGE ? row + 8 : R_JETS;
    }
    if (S.join && S.join <= JOIN) { const int n = (JOIN - S.join) / 3; row = R_JOIN; col = n < 7 ? n + 2 : 9;
        if (mm6_proto_selected()) { row = n < 7 && n & 1 ? R_CHARGE + 3 : R_PLAIN; col = 1; }   /* (those show the other face) */ }
    if (kind == ON_LADDER && !was) b->right = 1;
    b->pose = (uint8_t)(row * COLS + col);
    return 1;
}

/* ---- the arm's picture: image/superarm.bmp, three of 32 x 32 px, turned to the right ---- */
void mm6_adapt_build(void)
{
    memset(&S.show[0], 0, sizeof S.show[0]);
    if (cyc_mod_isolated() || !S.arm || !on()) return;
    S.show[0].on = 1; S.show[0].left = S.left; S.show[0].frame = (uint8_t)(cyc_ring_frame / 2 % 3);
    S.show[0].x = (int16_t)((S.x >> 8) - wpn_cam_x()); S.show[0].y = (int16_t)(S.y >> 8);
}
void mm6_adapt_latch(void) { S.show[1] = S.show[0]; }
int mm6_adapt_objects(void) { return S.show[1].on; }
void mm6_adapt_draw(uint32_t *out, int width, int origin)
{
    int w, h;
    const uint8_t *p = S.show[1].on ? mm6_rm7_sheet("superarm", &w, &h) : NULL;
    if (!p) return;
    for (int y = 0; y < 32; ++y) for (int x = 0; x < 32; ++x) {
        const int c = p[y * w + S.show[1].frame * 32 + x];
        if (c != 255) mm6_view_dot(out, width, origin, S.show[1].x + (S.show[1].left ? 15 - x : x - 16), S.show[1].y + y - 18, cyc_render_color_value((uint8_t)(c & 63)));
    }
}

/* ---- the pause menu's top row ---- NOR, JET, POW and S (user). MM6 walks its three by $9B; on S that stays 0. */
void mm6_adapt_menu_open(void) { S.top = mm6_adapt_worn() && !R(0x9B); }
int mm6_adapt_menu_chosen(void) { return S.top; }
/* 38:9389, the row is entered, its coloured figure (slot 6) just made */
static int menu_top_in(uint16_t addr)
{
    (void)addr;
    if (!cyc_mod_isolated() && S.top) W(0x03A6, 0);
    return 0;
}
int mm6_adapt_menu_top(void)
{
    const int b = R(0x42), side = b & 3;
    if (!mm6_adapt_has()) return S.top = 0;
    if (S.top) {
        if (b & 0x90) { W(0x9B, 0); mm6_adapt_wear(1); return 0x93F4; }
        if (!side) return 0;
        const int last = !(R(0x0626) & 0x80) ? 2 : !(R(0x0625) & 0x80) ? 1 : 0;
        S.top = 0;
        W(0x9B, side == 1 ? 0 : last); W(0x42, 0); W(0xDC, 0x32);
        return 0x93E2;                                     /* its coloured figure */
    }
    if (b & 0x90) mm6_adapt_wear(0);
    if (!side || R(HIS_STATE) == 3) return 0;
    const int form = R(0x9B), more = (form < 1 && !(R(0x0625) & 0x80)) || (form < 2 && !(R(0x0626) & 0x80));
    if (side == 1 ? more : form != 0) return 0;
    S.top = 1;
    W(0x9B, 0); W(0x42, 0); W(0xDC, 0x32); W(0x03A6, 0);
    return 0;
}
int mm6_adapt_menu_paint(uint32_t *out, int width, int origin)
{
    enum { Y0 = 24, FIG = 32, BOTTOM = 56, NEW0 = 20, PITCH = 38, L = 16, R_ = 164 };
    static uint32_t open_at;                               /* (its fade out goes on after it closes) */
    static int opened, chosen;
    if (mm6_weapons_menu_open()) { open_at = (uint32_t)cyc_ring_frame; opened = 1; chosen = S.top && !R(0x06A4); }
    else if (!opened || (uint32_t)cyc_ring_frame - open_at > 40) return opened = 0;
    size_t len = 0;
    const uint8_t *ci = cyc_ppu_ciram(&len), *pic = mm6_adapt_picture(R_PLAIN * COLS + 1);
    if (!pic || !mm6_adapt_has() || !ci || len < 0x400 || ci[3 * 32 + 4] != 0x2D || ci[3 * 32 + 5] != 0x01 || ci[3 * 32 + 6] != 0x31 ||
        ci[4 * 32 + 4] != 0x40 || ci[4 * 32 + 5] != 0x41 || ci[4 * 32 + 6] != 0x42) return 0;   /* "NOR" */
    if (!out) return 1;
    if (origin < 0 || origin + 256 > width) return 1;
    const int slid = mm6_weapons_menu_slid(FIG);           /* (to the adaptor's screen: it goes along) */
    if (mm6_weapons_menu_scene()) { opened = 0; if (slid >= R_) return 1; }
    static uint32_t paper;                                 /* the boxes' white, through the menu's fades */
    if (slid <= 32) paper = out[FIG * width + origin + 32 - slid];
    const unsigned lit = paper >> 8 & 255;
    const uint32_t black = out[(FIG + 26) * width + origin + 100];
    for (int y = Y0; y < BOTTOM; ++y) {
        uint32_t line[256], *o = out + y * width + origin - slid;   /* by the menu's own x */
        memcpy(line, o + slid, sizeof line);
        for (int x = L > slid ? L : slid; x < R_; ++x) {
            const int at = x - NEW0, n = at < 0 ? 4 : at / PITCH, in = at < 0 ? 24 : at % PITCH;
            uint32_t v = black;
            if (n < 3 && in < 24) v = line[32 + 40 * n + in - slid];
            else if (n == 3 && in < 24 && y >= FIG) {
                const int c = pic[(y - FIG + 8 - 29 + OY) * W_ + OX - 12 + in];
                v = paper;
                if (c) {
                    v = mm6_adapt_color(c);
                    if (!chosen) { const unsigned g = ((v >> 16 & 255) * 77 + (v >> 8 & 255) * 150 + (v & 255) * 29) >> 9; v = 0xFF000000u | g << 16 | g << 8 | g; }
                    v = 0xFF000000u | (v >> 16 & 255) * lit / 255 << 16 | (v >> 8 & 255) * lit / 255 << 8 | (v & 255) * lit / 255;
                }
            }
            o[x] = v;
        }
    }
    const int sx = NEW0 + 3 * PITCH + 8 - slid;
    if (sx >= 0) cyc_render_tile(out, width, 240, origin + sx, Y0, (uint16_t)(cyc_render_line_bg_table(Y0) + (0x20 + 'S' - 'A') * 16), 0, 0, NULL, NULL);
    return 1;
}

/* ---- the host ---- */
/* 3E:DC2E, a stage or a life begins: MM6 takes its two off here */
static int begins(uint16_t addr) { (void)addr; if (!cyc_mod_isolated()) mm6_adapt_wear(0); return 0; }
static const struct { const char *id; uint16_t addr; NESModFunctionEntryCallback cb; } k_hook[] = {
    {"mm6.adapt.input", 0xE42C, input}, {"mm6.adapt.created", 0x81F0, created}, {"mm6.adapt.fly", 0x8CA3, fly},
    {"mm6.adapt.air", 0x8BE7, air}, {"mm6.adapt.let-go", 0x863C, let_go}, {"mm6.adapt.menu-top", 0x9389, menu_top_in},
    {"mm6.adapt.begins", 0xDC2E, begins},
};
void mm6_adapt_power(void)
{
    memset(&S, 0, sizeof S);
    for (unsigned i = 0; i < sizeof k_hook / sizeof *k_hook; ++i) nes_mod_set_function_hook_enabled(k_hook[i].id, 1);
}
void mm6_adapt_end(void)                                   /* a frame of play is over */
{
    if (cyc_mod_isolated()) return;
    if (S.quiet) --S.quiet;
    if (R(0x03A0) != 4 || R(0x03E5) >= 28 || (S.arm && !on())) {
        S.arm = HOME; S.jets = 0;
        return;
    }
    if (S.arm == OUT && !S.fresh && R(0x03A0 + S.slot) != FULL_SHOT) back("a hit, or gone");
    if (S.join && S.join <= JOIN) { if (!on() || R(HIS_STATE) || R(0x98) || mm6_controls_hurt()) S.join = 0; else --S.join; }
}
void mm6_adapt_register(void)
{
    for (unsigned i = 0; i < sizeof k_hook / sizeof *k_hook; ++i) {
        nes_mod_register_function_entry_plugin(k_hook[i].id, k_hook[i].addr, k_hook[i].cb);
        nes_mod_set_function_hook_enabled(k_hook[i].id, 1);
    }
}
_Static_assert(sizeof(Adapt) == 44, "older save states");
