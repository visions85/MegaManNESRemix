/* [SL] MM4's page in MM4's own stage select (tools/crossover/select/SELECT_MM4.md): the screen L_8495 draws
 * (visual set $10, screen 0 of pseudo-stage $10, colours $876E; mm6_scene4_select_screen), "MEGA MAN 4" in its
 * letters over PRESS START, the bosses' mugshot sprites ($8C3F / $8C47 lists), a beaten boss's cell black (tile $00),
 * the six cream cursor pieces over the frame ($88BF, at $885E / $8867), blinking 8 / 8; the "Dr." emblem in the
 * centre; all eight beaten: the 40-frame backdrop flash and Dr. Cossack's face (NT patch $887D, sprites $88D8), each
 * time the page opens, as MM4. Choosing: MM4's confirm sound $2A and the boss intro's fade-out (4 frames a step). */
#include "mm6_sellook.h"
#include "mm6_scene4.h"
#include "mm6_scene4_int.h"
#include <string.h>

enum {
    A_GRID = 0x8870, A_CURSOR = 0x88BF, A_CUR_Y = 0x885E, A_CUR_X = 0x8867, A_MUG_LO = 0x8C3F, A_MUG_HI = 0x8C47,
    A_FACE_OAM = 0x88D8, A_FACE_NT = 0x887D, A_FLASH = 0x889F,
    T_BLANK = 0x10, T_HIDE = 0x15,
};
static uint8_t b(unsigned a) { return m4_b(0x39, a); }

static int build(SelPic *p, const SelState *s)
{
    if (!mm6_scene4_select_screen(p->chr, p->nt, p->pal)) return 0;
    p->ctrl = 0x08;
    for (int c = 'A'; c <= 'Z'; ++c) p->font[c] = (uint8_t)(0x80 + c - 'A');
    for (int c = '1'; c <= '9'; ++c) p->font[c] = (uint8_t)(0xF0 + c - '1');   /* MM4 has no 0 here */
    p->font['.'] = 0xF9;
    p->blank = T_BLANK; p->black = 0x00;
    for (int c = 10; c <= 21; ++c) p->nt[2 * 32 + c] = T_BLANK;   /* PRESS  START */
    mm6_sellook_title(p, 2, 16, 4);
    for (int cell = 0; cell < 9; ++cell) {
        if (cell == 4 || !(s->beaten >> cell & 1)) continue;
        const int row = 4 + cell / 3 * 8, col = 4 + cell % 3 * 10;
        for (int y = 0; y < 4; ++y) for (int x = 0; x < 4; ++x) p->nt[(row + y) * 32 + col + x] = 0x00;
    }
    p->arrow_tile = 0xCE; p->arrow_attr = 0; p->arrow_fg = 3; p->arrow_shadow = 0;   /* white ($20), as the letters */
    p->icon_x = 112; p->icon_y = 96;
    return 1;
}
static void face_patch(SelPic *p)
{
    unsigned a = A_FACE_NT;
    while (b(a) != 0xFF && a < A_FACE_NT + 64) {
        const unsigned at = (unsigned)b(a) << 8 | b(a + 1), n = b(a + 2) + 1u;
        for (unsigned i = 0; i < n; ++i)
            if (at + i >= 0x2000 && at + i < 0x2400 && p->nt[at + i - 0x2000] != b(a + 3 + i)) { p->nt[at + i - 0x2000] = b(a + 3 + i); p->dirty = 1; }
        a += 3 + n;
    }
}
static int put(uint8_t *oam, int n, uint8_t y, uint8_t t, uint8_t a, uint8_t x)
{
    if (n >= 62) return n;
    oam[4 * n] = y; oam[4 * n + 1] = t; oam[4 * n + 2] = a; oam[4 * n + 3] = x;
    return n + 1;
}
static int cursor(int n, uint8_t *oam, int cell, int shown)
{
    if (cell < 0) return n;
    for (int k = 0; k < 6; ++k) {
        const uint8_t y = (uint8_t)(b(A_CUR_Y + cell) + (k >= 3 ? 0x28 : 0)), x = (uint8_t)(b(A_CUR_X + cell) + (k % 3) * 0x13);
        n = put(oam, n, y, shown ? b(A_CURSOR + 1 + 4 * k) : T_HIDE, b(A_CURSOR + 2 + 4 * k), x);
    }
    return n;
}
static int bosses(int n, uint8_t *oam, const SelState *s)
{
    for (int cell = 0; cell < 9; ++cell) {
        if (cell == 4 || !(s->present >> cell & 1) || (s->beaten >> cell & 1)) continue;
        const uint8_t boss = b(A_GRID + cell);
        unsigned a = b(A_MUG_LO + boss) | (unsigned)b(A_MUG_HI + boss) << 8;
        for (int i = 0; i < 16 && b(a) != 0xFF; ++i, a += 4) n = put(oam, n, b(a), b(a + 1), b(a + 2), b(a + 3));
    }
    return n;
}
static int sprites(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, uint8_t *pal)
{
    int n = 0;
    const int flash = s->open && t < 40;
    n = cursor(n, oam, cell, flash || (t & 8));
    if (s->open && t >= 44) {
        face_patch(p);
        for (int k = 0; k < 8; ++k) n = put(oam, n, b(A_FACE_OAM + 4 * k), b(A_FACE_OAM + 1 + 4 * k), b(A_FACE_OAM + 2 + 4 * k), b(A_FACE_OAM + 3 + 4 * k));
    }
    if (flash) pal[0] = pal[16] = b(A_FLASH + ((t >> 2) & 1));   /* the backdrop (MM4 writes $3F10, its mirror) */
    return bosses(n, oam, s);
}
static int choose(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, int *n, uint8_t *pal)
{
    *n = cursor(0, oam, cell, 1);                        /* (frozen: MM4's loop stops) */
    if (s->open) {
        face_patch(p);
        for (int k = 0; k < 8; ++k) *n = put(oam, *n, b(A_FACE_OAM + 4 * k), b(A_FACE_OAM + 1 + 4 * k), b(A_FACE_OAM + 2 + 4 * k), b(A_FACE_OAM + 3 + 4 * k));
    }
    *n = bosses(*n, oam, s);
    const int step = t < 16 ? (int)t / 4 + 1 : 4;          /* $C457: -$10 .. -$40, 4 frames a step */
    for (int i = 0; i < 32; ++i) { const int c = pal[i] - 0x10 * step; pal[i] = (uint8_t)(c < 0 || (pal[i] & 0x0F) >= 0x0D ? 0x0F : c); }
    return t < 16;
}
const SelLook mm6_sellook4 = {build, sprites, choose, 0x2E, 0x2A, 0};
