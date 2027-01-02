/* [ZERO] His own platforms (user, 2027-01-02: he has no Rush, "remember zero will get special platforms so rush isn't needed"): where a stage
 * was made for Rush and his own jumps do not reach, plates hang in the air, for him only.
 *
 * A plate is a platform object of the weapon framework (mm6_weapons_ai.h) as MM2's Items are: a solid from above in an enemy slot while it
 * is on the screen. Its picture is painted (mm6_view.c), so it needs no tiles of the stage's, and stands beside the console's 256 px too.
 * Which place needs one was measured: ~/play910/zwalk.py plays the stages as Zero without any weapon. */
#include "mm6_zero.h"
#include "mm6_bass.h"
#include "mm6_crossover.h"
#include "mm6_menu.h"
#include "mm6_weapons_ai.h"
#include "mm6_world.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "cyc_ring.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG(...) do { if (getenv("MM6_ZERO_DEBUG")) fprintf(stderr, "[zplat] frame %u: ", (unsigned)cyc_ring_frame), fprintf(stderr, __VA_ARGS__); } while (0)
enum { W_PX = 32, H_PX = 11, HITBOX = 0x25, TOP = 2, COMES = 16 };        /* hitbox $25: 16 x 3, his feet 2 px over its middle */
enum { O_FLAGS = 0x03B7, O_XPAGE = 0x046F, O_X = 0x0486, O_YPAGE = 0x04B4, O_Y = 0x04CB, O_HITBOX = 0x059A, O_INDEX = 0x060D };

/* stage, page, middle's x in the page, the row his feet stand on */
static const struct { const char *stage; uint8_t page, x, y; } k_plat[] = {
    /* MM9's Wily 1: over the spikes, under the ceiling, from ladder to ladder (his jump is short there) */
    {"wily9-1", 19, 160, 88}, {"wily9-1", 19, 104, 88}, {"wily9-1", 19, 48, 88},
    /* Doc Robot in Needle Man's stage: the flight with Rush Jet, gaps of 385, 321, 449 and 289 px */
    {"docneedle", 12, 144, 176}, {"docneedle", 12, 240, 160}, {"docneedle", 13, 80, 168},
    {"docneedle", 14, 40, 176}, {"docneedle", 14, 136, 160}, {"docneedle", 14, 232, 168},
    {"docneedle", 15, 176, 176}, {"docneedle", 16, 16, 160}, {"docneedle", 16, 112, 152}, {"docneedle", 16, 208, 144},
    {"docneedle", 17, 208, 144}, {"docneedle", 18, 48, 168},
    /* MM2's Wily 2: spikes from 2:96 to the ladder at 5:112, 780 px under a ceiling 64 px over them (an Item's way) */
    {"wily2", 2, 160, 192}, {"wily2", 2, 248, 192}, {"wily2", 3, 80, 192}, {"wily2", 3, 168, 192}, {"wily2", 4, 0, 192},
    {"wily2", 4, 88, 184}, {"wily2", 4, 176, 184}, {"wily2", 5, 8, 184}, {"wily2", 5, 96, 176},
    /* MM4's Cossack 2: a floor of spikes, 345 px to its first ledge, 233 up to the second, 161 to the ladder */
    {"cossack2", 3, 208, 168}, {"cossack2", 4, 48, 160}, {"cossack2", 4, 136, 152},
    {"cossack2", 5, 64, 136}, {"cossack2", 5, 144, 112}, {"cossack2", 6, 112, 88},
    /* MM5's Wily 2: over the spikes up to the ladder, 100 px higher */
    {"wily5-2", 21, 96, 136},
};
enum { PLATS = sizeof k_plat / sizeof *k_plat };
/* what the picture needs, [0] as made, [1] as shown: the room's first and last px (r 0: no plates), the camera */
typedef struct { int16_t l, r, cam; } View;
typedef struct { uint8_t ver, age, stage, shown; View v[2]; uint32_t tick; } ZPlat;
static ZPlat P_;

static int wx_of(int i) { return k_plat[i].page * 256 + k_plat[i].x; }
/* The plate in slot s, run by the object loop (mm6_weapons.c: on_object) */
void mm6_zero_plat_run(int s)
{
    const int i = R(O_INDEX + s), sx = i < PLATS ? wx_of(i) - wpn_cam_x() : -1;
    if (i >= PLATS || sx < -W_PX / 2 || sx >= 256 + W_PX / 2 || !mm6_zero_selected()) { wpn_plat_kill(s); return; }
    wpn_plat_solid(s, 1);
}
static int here(int i) { const char *n = mm6_crossover_stage_name(mm6_crossover_current()); return n && !strcmp(n, k_plat[i].stage); }
static int in_room(int i, const View *v) { return wx_of(i) >= v->l && wx_of(i) < v->r && here(i); }
static int slot_of(int i)
{
    for (int n = 0, s; (s = wpn_plat_find(MM6_ZERO_PLAT, n)) >= 0; ++n) if (R(O_INDEX + s) == i) return s;
    return -1;
}
/* Once a frame: the plates on the screen have their objects, and the picture's list is made */
void mm6_zero_plat_end(void)
{
    View *v = &P_.v[0];
    int l, r;
    memset(v, 0, sizeof *v);
    ++P_.tick;
    if (!mm6_zero_selected() || mm6_crossover_current() < 0 || R(0x58) || !mm6_world_room(&l, &r)) { P_.age = 0; return; }
    v->l = (int16_t)l; v->r = (int16_t)r; v->cam = (int16_t)wpn_cam_x();
    if (P_.age < COMES) ++P_.age;
    for (int i = 0; i < PLATS; ++i) {
        if (!in_room(i, v)) continue;
        const int sx = wx_of(i) - wpn_cam_x();
        if (R(0x3A0) != 4 || sx < -W_PX / 2 || sx >= 256 + W_PX / 2 || slot_of(i) >= 0) continue;
        const int s = wpn_plat_spawn(MM6_ZERO_PLAT, wx_of(i), k_plat[i].y + TOP, 1);
        if (s < 0) { LOG("no slot for plate %d\n", i); continue; }
        W(O_INDEX + s, i); W(O_HITBOX + s, HITBOX); W(O_FLAGS + s, R(O_FLAGS + s) | 1);   /* (its sprites: none) */
        LOG("plate %d in slot %d at %d:%d,%d\n", i, s, k_plat[i].page, k_plat[i].x, k_plat[i].y);
        /* he stands there already (the menu was open): on with him, before he sinks below its top */
        const int dx = (R(O_XPAGE) << 8 | R(O_X)) - wx_of(i), feet = (int8_t)R(O_YPAGE) * 256 + R(O_Y) + 12 - k_plat[i].y;
        if (dx >= -22 && dx <= 22 && feet >= 0 && feet < 4 && R(0x05C8) < 0x80) wpn_plat_carry(s);
        wpn_plat_solid(s, 1);
    }
}
void mm6_zero_plat_latch(void) { P_.v[1] = P_.v[0]; P_.shown = P_.age; }
int mm6_zero_plat_objects(void)
{
    for (int i = 0; P_.v[1].r && i < PLATS; ++i) if (in_room(i, &P_.v[1])) return 1;
    return 0;
}
void mm6_zero_plat_draw(uint32_t *out, int width, int origin)
{
    static const char *const k_art[H_PX] = {
        ".kkkkkkkkkkkkkkkkkkkkkkkkkkkkkk.",
        "kwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwk",
        "krrrrrrrrrkwwwwwwwwwwkrrrrrrrrrk",
        "krrrrrrrrrkkkkkkkwwwkkrrrrrrrrrk",
        "kdrrrrrrrrrrkkwwwkkkkrrrrrrrrrdk",
        ".kddddddddkkwwwkkkkkkkdddddddkk.",
        "..kgggggggkwwwwwwwwwwkgggggggk..",
        "...kkkkkkkkkkkkkkkkkkkkkkkkkk...",
        "....kggggk............kggggk....",
        ".....1111..............1111.....",
        "......22................22......"};
    const int shade = R(0x48);
    if (P_.shown < COMES && P_.tick & 2) return;                         /* (it flickers in) */
    for (int i = 0; i < PLATS; ++i) {
        const int sx = wx_of(i) - P_.v[1].cam - W_PX / 2;
        if (!P_.v[1].r || !in_room(i, &P_.v[1]) || origin + sx <= -W_PX || origin + sx >= width) continue;
        for (int y = 0; y < H_PX; ++y) for (int x = 0; x < W_PX; ++x) {
            const char c = k_art[y][x];
            if (c == '.' || (c == '2' && P_.tick & 4)) continue;
            const int color = c == 'k' ? 0x0F : c == 'w' ? 0x30 : c == 'r' ? 0x16 : c == 'd' ? 0x06 : c == 'g' ? 0x10 : c == '1' ? (P_.tick & 4 ? 0x31 : 0x21) : 0x21;
            const uint32_t px = cyc_render_color_value((uint8_t)color);
            mm6_view_dot(out, width, origin, sx + x, k_plat[i].y + y, shade ? mm6_menu_shaded(px, 0, shade) : px);
        }
    }
}
/* ---- the host --------------------------------------------------------------------------------------- */
void mm6_zero_plat_power(void) { memset(&P_, 0, sizeof P_); }
static int get(uint8_t *out, int cap) { if (cap < (int)sizeof P_) return -1; P_.ver = 1; memcpy(out, &P_, sizeof P_); return (int)sizeof P_; }
static int valid(const uint8_t *in, int len) { return !len || (in && len == (int)sizeof P_ && in[0] == 1); }
static int set(const uint8_t *in, int len) { if (!valid(in, len)) return 0; memset(&P_, 0, sizeof P_); if (len) memcpy(&P_, in, sizeof P_); return 1; }
void mm6_zero_plat_register(void)
{
    nes_mod_register_savestate_hook("mm6.zplat", get, set);
    nes_mod_register_savestate_validator("mm6.zplat", valid);
}
