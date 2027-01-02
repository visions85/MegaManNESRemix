/* [MM7], [MM10] Rooms higher than the picture: see mm6_tall.h. */
#include "mm6_words.h"
#include "mm6_tall.h"
#include "mm6_cells.h"
#include "mm6_coop.h"
#include "mm6_crossover.h"
#include "mm6_crossover5.h"
#include "mm6_crossover9.h"
#include "mm6_enemies.h"
#include "mm6_enemies9x.h"
int mm6_gyro_ride(int *y);                               /* mm6_enemies5_gyro.c */
int mm6_lift10_ride(int *y);                             /* mm6_e10_wily.h */
#include "mm6_proto.h"
#include "mm6_weapons.h"
#include "mm6_wide.h"
#include "mm6_world.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "cyc_ring.h"
#include "mod_function_hooks.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
enum { SCROLL = 0x16 };
/* A page's part of the room: its rows 1-14; its rows 0 and 15 are the neighbours'. In [MM5] Gyro Man's shaft all 15 of the console's. */
#define ROWS (S.stage == SHAFT + 1 ? 15 : 14)
#define ROOM (ROWS * 16)
enum { SHAFT = MM6X_X9_MM7 + 100, SHAFT_FOOT = 19 };     /* [MM5] the elevator of Gyro Man's stage, screens 19 to 21 (issue 104): the camera goes with the lift (mm6_enemies5_gyro.c) */
enum { LIFT10 = MM6X_X9_MM10 + 10 };                     /* [MM10] Wily 3, its two shafts: the camera goes with the lift there too (mm6_e10_wily.h) */

/* The demake's rooms (its scenes 7, 2, 7, 12, 12, 4, 15, 4, 10, 0, 7, 11, 13, 0, 5) as places of the stage's grid of screens. Not Wily's last machine's (its
 * upper half is the picture of the machine). */
typedef struct { int8_t i7; uint8_t x, y, w, h; } TallRoom;   /* i7: the stage, from MM7's first on */
static const TallRoom k_room[] = {
    {0, 8, 4, 1, 2}, {1, 4, 1, 1, 3}, {1, 11, 2, 3, 4}, {5, 8, 2, 1, 5}, {6, 11, 1, 1, 4}, {7, 7, 4, 1, 2}, {7, 13, 1, 2, 2},
    {8, 15, 1, 1, 2}, {9, 8, 3, 1, 3}, {10, 0, 8, 1, 3}, {10, 3, 5, 1, 2}, {10, 8, 3, 1, 4}, {10, 10, 3, 1, 5}, {11, 0, 0, 1, 3}, {11, 4, 0, 1, 3}, {SHAFT - MM6X_X9_MM7, 0, 0, 1, 3},
    {LIFT10 - MM6X_X9_MM7, 4, 8, 1, 7}, {LIFT10 - MM6X_X9_MM7, 13, 1, 1, 8}};
enum { NROOM = sizeof k_room / sizeof k_room[0], NPUT = 160 };

typedef struct { uint8_t on, page, row, rows, fine, camx; } At;   /* row: the page's in the room; rows: the window's first in the page */
typedef struct { uint8_t page, cell, t[4], pal; } Put;   /* page + 1, 0 free */
static struct {
    char magic[4];
    uint8_t stage, room, low;                            /* + 1; low: the objects stand `fine` px higher just now */
    At a, made, shown;                                   /* now; with the sprites just made; with those on the screen */
    int16_t y;                                           /* his, after the last step */
    uint8_t seen[128];                                   /* 1: this thing of the list has come since its place came into the picture */
    uint8_t nput;
    Put put[NPUT];
} S;

static int stage(void) { const int k = mm6_crossover_current(); return mm6x_is_mm7(k) || mm6x_x9_stage(k) == LIFT10 ? mm6x_x9_stage(k) : k == 27 ? SHAFT : -1; }
static int grid(int s, int page, int *gx, int *gy)
{
    if (s != SHAFT) return mm6x9_grid(s, page, gx, gy);
    *gx = 0; *gy = SHAFT_FOOT + 2 - page;
    return *gy >= 0 && *gy < 3;
}
static int page_of(int s, int gx, int gy) { return s == SHAFT ? SHAFT_FOOT + 2 - gy : mm6x9_page_of(s, gx, gy); }
int mm6_tall_shaft(void) { return S.stage == SHAFT + 1; }
static int room_of(int s, int page)
{
    int gx, gy;
    if ((s < MM6X_X9_MM7 && s != LIFT10) || !grid(s, page, &gx, &gy)) return -1;
    for (int i = 0; i < NROOM; ++i) {
        const TallRoom *r = &k_room[i];
        if (r->i7 == s - MM6X_X9_MM7 && gx >= r->x && gx < r->x + r->w && gy >= r->y && gy < r->y + r->h) return i;
    }
    return -1;
}
static int row_of(int s, int page) { int gx, gy; return grid(s, page, &gx, &gy) ? gy : 0; }
static int page_at(int s, int page, int dy)              /* the page dy rows under it in the same room, -1 none */
{
    int gx, gy;
    const int i = room_of(s, page);
    if (i < 0 || !grid(s, page, &gx, &gy) || gy + dy < k_room[i].y || gy + dy >= k_room[i].y + k_room[i].h) return -1;
    return page_of(s, gx, gy + dy);
}
int mm6_tall_same(int s, int p, int q) { const int i = room_of(s, p); return i >= 0 && i == room_of(s, q); }
int mm6_tall_page(int page) { return room_of(stage(), page) >= 0; }
int mm6_tall_base(int s, int page)
{
    const int i = room_of(s, page);
    return i < 0 ? page : page_of(s, k_room[i].x, k_room[i].y);
}
int mm6_tall_on(void) { return S.a.on && S.a.page == R(0x57) && !R(0x58) && !cyc_mod_isolated() && stage() == S.stage - 1; }
static int px_of(const At *a) { return a->row * ROOM + a->rows * 16; }
int mm6_tall_px(void) { return mm6_tall_on() ? px_of(&S.a) : 0; }
static int most(void) { return (k_room[S.room - 1].h - 1) * ROOM; }
int mm6_tall_end(int up)
{
    if (!mm6_tall_on()) return 1;
    const int at = px_of(&S.a) + S.a.fine;
    return up ? !at : at == most();
}
int mm6_tall_held(void)
{
    if (!mm6_tall_on() || mm6_tall_end(1)) return 0;
    int gx, gy;
    return !R(0x56) && grid(stage(), R(0x57), &gx, &gy) && gx == k_room[S.room - 1].x;
}
static void translate(const At *a, int *x, int *y)
{
    const int s = S.stage - 1, y0 = px_of(a) + *y, r = y0 >> 4;
    int row = r <= 0 ? 0 : (r - (s != SHAFT)) / ROWS;
    if (row >= k_room[S.room - 1].h) row = k_room[S.room - 1].h - 1;
    const int q = page_at(s, a->page, row - a->row);
    if (q < 0) return;
    *x += (q - a->page) * 256; *y = y0 - row * ROOM;
}
void mm6_tall_at(int *x, int *y) { if (mm6_tall_on()) translate(&S.a, x, y); }
static int from(const At *a, int *x, int *y)
{
    const int s = stage();
    if (!mm6_tall_same(s, *x >> 8, a->page)) return 0;
    const int row = row_of(s, *x >> 8) - k_room[S.room - 1].y, q = page_at(s, a->page, row - a->row);
    if (q < 0) return 0;
    *x += (a->page - q) * 256; *y += row * ROOM - px_of(a);
    return 1;
}
void mm6_tall_from(int *x, int *y) { if (mm6_tall_on()) from(&S.a, x, y); }
int mm6_tall_keep(int y) { return (y + mm6_tall_px()) & 255; }
int mm6_tall_kept(int near, int kept) { return near + (int8_t)(kept - mm6_tall_keep(near)); }

int mm6_tall_low(void) { return S.low ? S.a.fine : 0; }
static int obj_y(int i) { return (int8_t)R(O_YPAGE + i) * 256 + R(O_Y + i); }
static void set_y(int i, int y) { W(O_YPAGE + i, y >> 8); W(O_Y + i, y); }
/* 3E:D9CD put the place in $4F:$4D and $4E, held at the page's first and last line: X is still the object, $01 how far from it */
int mm6_tall_probe(void)
{
    if (!mm6_tall_on()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (r.x > SCROLL) return 0;
    int x = R(0x4F) << 8 | R(0x4D), y = obj_y(r.x) - (S.low ? -S.a.fine : 0) + (int8_t)R(0x01);
    translate(&S.a, &x, &y);
    W(0x4F, x >> 8); W(0x4E, y < 0 ? 0 : y >= 0xF0 ? 0xE8 : y);
    return 1;
}

/* ---- cells drawn over the map ---------------------------------------------------- */
int mm6_tall_put_at(int page, int x16, int y16, const uint8_t t[4], int pal)
{
    if (!S.a.on || !mm6_tall_same(S.stage - 1, page, S.a.page) || x16 < 0 || x16 > 15 || y16 < 0 || y16 > 15) return 0;
    int i = 0;
    const int cell = y16 << 4 | x16;
    while (i < S.nput && !(S.put[i].page == page + 1 && S.put[i].cell == cell)) ++i;
    if (!t) { if (i < S.nput) S.put[i] = S.put[--S.nput]; return 1; }
    if (i == NPUT) return 1;
    if (i == S.nput) ++S.nput;
    S.put[i].page = (uint8_t)(page + 1); S.put[i].cell = (uint8_t)cell; S.put[i].pal = (uint8_t)(pal & 3); memcpy(S.put[i].t, t, 4);
    return 1;
}
int mm6_tall_put(int x, int y, const uint8_t t[4], int pal)
{
    if (!mm6_tall_on()) return 0;
    translate(&S.a, &x, &y);
    return y < 0 || mm6_tall_put_at(x >> 8, x >> 4 & 15, y >> 4, t, pal);
}
int mm6_tall_over(int page, int x16, int y16, uint8_t t[4], uint8_t *pal)
{
    for (int i = 0; i < S.nput; ++i) if (S.put[i].page == page + 1 && S.put[i].cell == (y16 << 4 | x16)) { memcpy(t, S.put[i].t, 4); *pal = S.put[i].pal; return 1; }
    return 0;
}
int mm6_tall_cell(int page, int x16, int y16, uint8_t t[4], uint8_t *pal)
{
    const int k = mm6_crossover_current(), s = mm6x_x9_stage(k);
    int on = 0;
    if (k == 27) return y16 < 15 && mm6x5_cell(k - 24, page, x16, y16, t, pal) >= 0;
    if (mm6_tall_over(page, x16, y16, t, pal)) return 2;
    if (mm6_en9x_cell(k, page, x16, y16, t, pal)) return 2;
    if (mm6x9_cell(s, page, x16, y16, t, pal) < 0) return 0;
    if (mm6x9_switch(s, page, x16, y16) && mm6_crossover_cell_on(k, page, x16, y16, &on) && on && !mm6x9_alt(s, page, x16, y16, t, pal)) memset(t, 0, 4);
    return 1;
}
/* The console's own background, which nobody sees in such a room, as the page it stands at has it: rooms change from there, and the menu comes back to it */
static void sync(void)
{
    uint8_t nt[0x400];
    const int nx = R(0x56), page = R(0x57);
    memset(nt, 0, sizeof nt);
    for (int x = 0; x < 16; ++x) for (int y = 0; y < 15; ++y) {
        uint8_t t[4], pal;
        if (!mm6_tall_cell(page + (x * 16 + 15 < nx), x, y, t, &pal)) continue;
        for (int q = 0; q < 4; ++q) nt[(y * 2 + (q >> 1)) * 32 + x * 2 + (q & 1)] = t[q];
        nt[0x3C0 + (y >> 1) * 8 + (x >> 1)] |= (uint8_t)(pal << ((y & 1) * 4 + (x & 1) * 2));
    }
    cyc_mod_ciram_upload((size_t)(R(0xFA) & 1) * 0x400u, nt, sizeof nt);
    for (int i = 0; i < 64; ++i) W(0x300 + i, nt[0x3C0 + i]);
}

/* ---- the camera -------------------------------------------------------------------- */
static int crab(int i) { return !k_room[i].i7 || (k_room[i].i7 == 10 && k_room[i].x == 10); }
static int in_room(void)                                 /* the camera's pages are in a tall room, in play */
{
    const int s = stage(), p = R(0x57);
    if (s < 0 || cyc_mod_isolated() || R(0x51) || R(0x58) || R(0x59) || mm6_coop_enabled()) return -1;
    const int i = room_of(s, p);
    if (s == SHAFT && (i < 0 || !mm6_gyro_ride(NULL))) return -1;
    if ((s == MM6X_X9_MM7 || s == MM6X_X9_MM7 + 10) && i >= 0 && crab(i) && !mm6_e7_purple(s)) return -1;   /* (the crab's room is one of its own until it is beaten: scenes 6 and 13) */
    return i >= 0 && R(0x56) && room_of(s, p + 1) != i ? -1 : i;
}
/* another page of the room is MM6's now: the map's part, the scroll object with the ways out, and how far the list has come */
static void turn(int k, int page)
{
    W(0x57, page); S.a.page = (uint8_t)page;
    mm6_crossover_part(page);
    const int cam = page * 256 + R(0x56);
    int best = -1, far = 1 << 20;
    for (int i = 0; i < 128; ++i) {
        Mm6WorldActor a;
        if (!mm6_world_actor(i, &a)) break;
        if (a.kind != 0x80 || a.x < cam || a.x >= cam + 256) continue;
        const int d = abs(a.x - cam - 128);
        if (d < far) { far = d; best = i; }
    }
    Mm6WorldActor a;
    if (best >= 0 && mm6_world_actor(best, &a)) { mm6_cells_turn(SCROLL, 0x80, a.x, a.y); W(O_INDEX + SCROLL, best); }
    const int l = mm6_crossover_list_from(k, (cam + 8) >> 8, (cam + 8) & 255), r = mm6_crossover_list_from(k, (cam + 255) >> 8, (cam + 255) & 255);
    if (l >= 0 && r >= 0) { W(0x649, r); W(0x64A, l); W(0x70, 1); }
}
static void lift_up(void)                                /* the objects `fine` px higher, for the sprites */
{
    if (!S.a.fine || S.low) return;
    S.low = 1;
    for (int o = 0; o < SCROLL; ++o) if (R(O_TYPE + o)) set_y(o, obj_y(o) - S.a.fine);
}
static void start(int s, int i)
{
    const int same = S.stage == s + 1 && S.room == i + 1 && S.a.on;
    S.stage = (uint8_t)(s + 1); S.room = (uint8_t)(i + 1);
    S.a = (At){.on = 1, .page = R(0x57), .row = (uint8_t)(row_of(s, R(0x57)) - k_room[i].y)};
    S.y = (int16_t)obj_y(0);
    memset(S.seen, 0, sizeof S.seen);
    if (!same) S.nput = 0;
}
static int step(uint16_t addr)
{
    mm6_story6_stage();                                  /* (QA) */
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    mm6_tall_restore();
    const int i = in_room(), k = mm6_crossover_current(), s = stage();
    if (i < 0) { S.a.on = 0; if (!(R(0x58) | R(0x59))) S.nput = 0; S.made = S.a; return 0; }     /* (what is drawn over it stays while it goes out of the picture) */
    if (!S.a.on || S.stage != s + 1 || S.room != i + 1 || row_of(s, R(0x57)) - k_room[i].y != S.a.row) start(s, i);
    S.a.page = R(0x57);
    /* the demake's rule ($459094): he takes the picture along while he moves away from its middle, up in its upper 64 px, down in its lower 64 */
    const int was = px_of(&S.a), y = obj_y(0), dy = y - S.y, rel = y - S.a.fine - 35;
    int at = was + S.a.fine;
    if (R(O_TYPE) == 4 && y > -128 && y < 384 && s != LIFT10) {
        if ((dy < 0 && rel > 0 && rel <= 64) || (dy > 0 && rel >= 160 && rel < 224)) at += dy;
        else if (rel < -8) at += rel + 8;                /* (never out of it: he came there another way) */
        else if (rel >= 224) at += rel - 223;
    }
    if (s == SHAFT && mm6_gyro_ride(&at)) at += was - 200;   /* (the lift stays at MM5's y $C8 of the picture) */
    /* [MM10] the stage's own routine ($800EF6C4) gives the camera the lift to follow once he is in the shaft (script $80306788, view $80306700: kind 3,
     * $8003F108, $5800 over it, and $800 more): its middle stays 96 px over the lift's, y 208 of MM10's 224 lines, wherever he is */
    if (s == LIFT10 && mm6_lift10_ride(&at)) at += was - 224;
    if (at < 0) at = 0;
    if (at > most()) at = most();
    int row = at / ROOM;
    const int page = page_at(s, S.a.page, row - S.a.row), turned = page - S.a.page, home = !S.a.rows && !S.a.fine;
    if (page < 0) return 0;
    S.a.rows = (uint8_t)((at - row * ROOM) >> 4); S.a.fine = (uint8_t)(at & 15); S.a.row = (uint8_t)row;
    const int moved = px_of(&S.a) - was;
    if (moved || turned) for (int o = 0; o < SCROLL; ++o) {
        if (!R(O_TYPE + o)) continue;
        set_y(o, obj_y(o) - moved); W(O_XPAGE + o, R(O_XPAGE + o) + turned);
    }
    if (s == SHAFT && obj_y(0) > 216) set_y(0, 216);     /* (only when he is dead, and the lift does not carry him: MM6 would go to the page below) */
    if (moved || turned) mm6_weapons_drag_moved(turned, -moved);
    if (turned) turn(k, page);
    if (!home && !S.a.rows && !S.a.fine) sync();
    S.y = (int16_t)obj_y(0);
    S.made = S.a; S.made.camx = R(0x56);
    static int trace = -1;                               /* QA: MM6_TALL_TRACE=1 */
    if (trace < 0) { const char *e = getenv("MM6_TALL_TRACE"); trace = e && *e == '1'; }
    if (trace) fprintf(stderr, "[tall] page %d row %d + %d:%d of %d his y %d (%+d) pose %d type %02X\n", S.a.page, S.a.row, S.a.rows, S.a.fine, k_room[i].h, S.y, dy, R(0x94), R(O_TYPE));
    lift_up();
    return 0;
}
void mm6_tall_restore(void)
{
    if (!S.low || cyc_mod_isolated()) return;
    S.low = 0;
    for (int o = 0; o < SCROLL; ++o) if (R(O_TYPE + o)) set_y(o, obj_y(o) + S.a.fine);
}
static int done(uint16_t addr) { (void)addr; mm6_tall_restore(); return 0; }
/* 3F:E1DD, called by itself: a menu's or a screen's sprites. But 38:9608 makes the stage's, before the picture comes back from the menu */
static int other(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    const int ret = R(0x100 + (uint8_t)(r.s + 1)) | R(0x100 + (uint8_t)(r.s + 2)) << 8;
    mm6_tall_restore();
    S.made.on = 0;
    if (ret != 0x960A || R(0x9608) != 0x20 || R(0x9609) != 0xDD || R(0x960A) != 0xE1 || !mm6_tall_on()) return 0;
    S.made = S.a; S.made.camx = R(0x56);
    lift_up();
    return 0;
}
static int sent(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    S.shown = S.made;
    mm6_view_overlay_tall(S.shown.on || ((R(0x58) || R(0x59)) && stage() >= MM6X_X9_MM7));   /* (and while rooms change: mm6_world_turn) */
    return 0;
}

/* ---- what is in the room ------------------------------------------------------------ */
/* The stage's list goes by x alone. Here a thing comes when its place comes into the picture, and once: again only after the place was out of it. */
static int come(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    mm6_tall_restore();
    if (!mm6_tall_on()) return 0;
    const int s = stage(), cam = R(0x57) << 8 | R(0x56);
    int l = 0, r = 0;
    mm6_wide_sides(&l, &r);
    for (int id = 0; id < 128; ++id) {
        Mm6WorldActor a;
        if (!mm6_world_actor(id, &a)) break;
        if (a.kind == 0x80 || !mm6_tall_same(s, a.x >> 8, S.a.page)) continue;
        int x = a.x, y = a.y;
        mm6_tall_from(&x, &y);
        const int side = mm6_enemies_side(a.kind, a.x >> 8), wide = side > 0 || (side < 0 && a.kind < 128), up = y - S.a.fine;
        if (up < -8 || up >= 248 || x < cam + 4 - (wide ? l : 0) || x >= cam + 256 + (wide ? r : 0)) { S.seen[id] = 0; continue; }
        if (S.seen[id] || R(0x650 + (id >> 3)) & 1 << (id & 7)) continue;
        int there = 0;
        for (int o = 8; o < SCROLL; ++o) there |= R(O_TYPE + o) && R(O_INDEX + o) == id;
        if (there) { S.seen[id] = 1; continue; }
        if (!cyc_mod_isolate_begin()) break;
        CycModRegs g;
        cyc_mod_regs(&g);
        g.y = 0x3A;
        int ok = cyc_mod_call(0xCBC0, &g);
        g.y = (uint8_t)id;
        if (ok) ok = cyc_mod_call(0x81A7, &g);
        const int o = g.x, made = ok && o >= 8 && o < SCROLL && R(O_TYPE + o) == a.kind && R(O_INDEX + o) == id;
        uint8_t f[30];
        int n = 0;
        for (int b = O_TYPE; made && b <= 0x63B; b += 23) f[n++] = R(b + o);
        cyc_mod_isolate_end();
        if (!made) continue;                             /* (no room: in the next frame) */
        n = 0;
        for (int b = O_TYPE; b <= 0x63B; b += 23) W(b + o, f[n++]);
        W(O_XPAGE + o, x >> 8); set_y(o, y);
        S.seen[id] = 1;
    }
    return 0;
}
static int authored(uint16_t addr)                       /* 3A:81A7: MM6's own list brings only the ways out there */
{
    (void)addr;
    if (!mm6_tall_on()) return 0;
    CycModRegs r;
    Mm6WorldActor a;
    cyc_mod_regs(&r);
    return r.y < 128 && mm6_world_actor(r.y, &a) && a.kind != 0x80;
}
/* 3F:E4A5: MM6 is about to say that an object is off the screen: over or under the window it still is in the room */
static int cull(uint16_t addr)
{
    (void)addr;
    if (!mm6_tall_on()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    const int o = r.x, y = o < SCROLL ? obj_y(o) : 0;
    if (o < 8 || o >= SCROLL || (y >= 0 && y < 0xF8) || y < -48 || y >= 296) return 0;
    int lo = 0, hi = 0;
    mm6_wide_sides(&lo, &hi);
    const int x = (R(O_XPAGE + o) << 8 | R(O_X + o)) - (R(0x57) << 8 | R(0x56));
    if (x < 4 - lo || x > 255 + hi) return 0;
    r.p &= (uint8_t)~1;
    cyc_mod_set_regs(&r);
    return 1;
}

/* ---- the picture --------------------------------------------------------------------- */
int mm6_tall_view(Mm6TallView *v)
{
    const int s = stage();
    if (!S.shown.on || s != S.stage - 1 || R(0x58) || R(0x51)) return 0;
    v->page = S.shown.page; v->row = S.shown.rows; v->fine = S.shown.fine; v->x = S.shown.camx;
    v->above = page_at(s, v->page, -1); v->below = page_at(s, v->page, 1);
    return 1;
}
void mm6_tall_look(int *x, int *y)
{
    const At *a = S.low ? &S.a : &S.shown;
    if (!a->on || stage() != S.stage - 1 || R(0x58)) return;
    *y += a->fine;
    translate(a, x, y);
}

void mm6_tall_show(int *x, int *y)
{
    if (S.shown.on && stage() == S.stage - 1 && !R(0x58) && from(&S.shown, x, y)) *y -= S.shown.fine;
}

/* ---- savestate ------------------------------------------------------------------------ */
static int ss_get(uint8_t *out, int cap)
{
    if (!S.a.on && !S.made.on && !S.shown.on) return 0;
    if (cap < (int)sizeof S) return -1;
    memcpy(S.magic, "M6T1", 4); memcpy(out, &S, sizeof S);
    return (int)sizeof S;
}
static int at_ok(const At *a, int h) { return a->on <= 1 && (!a->on || (a->row < h && a->rows < ROWS && a->fine < 16)); }
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len != (int)sizeof S) return 0;
    __typeof__(S) *t = malloc(sizeof S);
    if (!t) return 0;
    memcpy(t, in, sizeof S);
    const int h = t->room >= 1 && t->room <= NROOM ? k_room[t->room - 1].h : 0;
    const int ok = !memcmp(t->magic, "M6T1", 4) && h && t->low <= 1 && t->nput <= NPUT && at_ok(&t->a, h) && at_ok(&t->made, h) && at_ok(&t->shown, h);
    free(t);
    return ok;
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    memset(&S, 0, sizeof S);
    if (len) memcpy(&S, in, sizeof S);
    mm6_view_overlay_tall(S.shown.on);
    return 1;
}
__attribute__((constructor)) static void tall_register(void)
{
    static const struct { const char *id; uint16_t addr; NESModFunctionEntryCallback cb; } k[] = {
        {"mm6.tall.step", 0xD1D4, step}, {"mm6.tall.done", 0xD1F2, done}, {"mm6.tall.other", 0xE1DD, other}, {"mm6.tall.sent", 0xC02E, sent},
        {"mm6.tall.come", 0x8120, come}, {"mm6.tall.authored", 0x81A7, authored}, {"mm6.tall.cull", 0xE4A5, cull}};
    for (unsigned i = 0; i < sizeof k / sizeof k[0]; ++i)
        if (!nes_mod_register_function_entry_plugin(k[i].id, k[i].addr, k[i].cb) || !nes_mod_set_function_hook_enabled(k[i].id, 1))
            fprintf(stderr, "[tall] hook %s not registered\n", k[i].id);
    nes_mod_register_savestate_hook("mm6.tall", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.tall", ss_valid);
}
