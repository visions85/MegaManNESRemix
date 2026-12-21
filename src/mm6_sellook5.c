/* [SL] MM5's page in MM5's own stage select (tools/crossover/select/SELECT_MM5.md): the screen 17:L80E1 draws
 * (screen 2 of $26 = $10, CHR and colours of record $26 at $8B74: mm6_scene5_select_screen), "MEGA MAN 5" in its
 * letters over PRESS START, the left 8 pixels black (MM5's PPUMASK $18 hides them), MM5's 57 sprites ($8CA6: the
 * eight-bolt cursor, Mega Man's face sprites, the portrait overlays), the cursor blinking 8 / 8 (tile $8D at $8D8A /
 * $8D8D + $8D94 / $8D9C); a beaten boss's portrait black (tile $00, L8A94) with its overlays hidden ($8E7F), its
 * frame and name kept. All eight beaten: L8AF1 each time the page opens: the backdrop xor $3F 16 times, 2 frames
 * each, then Dark Man's face (NT patch $8E8F, sprites $8EB1). MM5 has no Wily picture: Dark Man stays from Dark
 * Man 1 to Wily 4 and once cleared. Choosing (L81CD): sound $28, the backdrop xor $3F 8 times, 8 frames each; then
 * BG palettes 1-3 black, OAM cleared, the palette-0 portraits blanked (L8B2E, $8ED1), and the rails crumble: BG CHR
 * $00-$7F from banks $8C8A[x], BG palette 0 less $8C90[x], 8 frames a step, x = 5 .. 0 (112 frames); then black.
 * The centre (Dark Man's castle) goes on at once, as MM5's (sound $28, no flash). Cursor sound $27. */
#include "mm6_sellook.h"
#include "mm6_scene5.h"
#include "mm6_scene5_int.h"
#include "cyc_mod.h"
#include <stdint.h>
#include <string.h>

enum {
    A_OAM = 0x8CA6, A_CUR_Y = 0x8D8A, A_CUR_X = 0x8D8D, A_OFF_Y = 0x8D94, A_OFF_X = 0x8D9C, A_GRID = 0x8DA4,
    A_CELL_NT = 0x8E6F, A_OVERLAY = 0x8E7F, A_FACE_NT = 0x8E8F, A_FACE_OAM = 0x8EB1, A_PAL0_CELLS = 0x8ED1,
    A_CRUMBLE_CHR = 0x8C8A, A_CRUMBLE_SUB = 0x8C90,
    N_OAM = 57, T_BLANK = 0x01, T_BLACK = 0x00, FLASH = 32, CH_FLASH = 64, CH_STEP = 8,
};
static uint8_t b(unsigned a) { return m5_b(0x17, a); }
static int s_cur_on = 1;                                 /* the cursor's blink phase at the choice (MM5's OAM stays) */
static uint32_t s_flash_from = UINT32_MAX;               /* the frame L8AF1's flash starts (the page's fade-in done) */

static void blank_cell(SelPic *p, unsigned at)          /* a portrait's 4x4 interior, from its NT address */
{
    for (int y = 0; y < 4; ++y)
        for (int x = 0; x < 4; ++x) {
            const unsigned a = at - 0x2000 + y * 32u + x;
            if (a < 0x3C0 && p->nt[a] != T_BLACK) { p->nt[a] = T_BLACK; p->dirty = 1; }
        }
}
static unsigned cell_nt(int cell) { return 0x2000u + (4 + cell / 3 * 8) * 32u + 4 + cell % 3 * 10; }

static int build(SelPic *p, const SelState *s)
{
    if (!mm6_scene5_select_screen(p->chr, p->nt, p->pal)) return 0;
    p->ctrl = 0x08;                                      /* PPUCTRL $88: BG $0000, sprites $1000 */
    for (int c = 'A'; c <= 'Z'; ++c) p->font[c] = (uint8_t)c;   /* ASCII tiles */
    for (int c = '0'; c <= '9'; ++c) p->font[c] = (uint8_t)c;
    p->blank = T_BLANK; p->black = T_BLACK;
    for (int c = 10; c <= 21; ++c) p->nt[2 * 32 + c] = T_BLANK;   /* PRESS  START */
    mm6_sellook_title(p, 2, 16, 5);
    for (int r = 0; r < 30; ++r) p->nt[r * 32] = T_BLACK;   /* PPUMASK $18: the left column hidden */
    for (int cell = 0; cell < 9; ++cell)
        if (cell != 4 && (s->beaten >> cell & 1)) blank_cell(p, cell_nt(cell));
    p->dirty = 0;
    p->arrow_tile = 0xFE; p->arrow_attr = 1; p->arrow_fg = 2; p->arrow_shadow = 1;   /* white with black, as the letters */
    p->icon_x = 112; p->icon_y = 96;
    return 1;
}
static void face_patch(SelPic *p)                        /* Dark Man's face: records [hi, lo, n-1, bytes...] */
{
    for (unsigned a = A_FACE_NT; b(a) != 0xFF && a < A_FACE_NT + 64;) {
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
/* MM5's OAM as the loop leaves it: the cursor (sprites 0-7) on `cell` (or hidden), the centre (8-15), the overlays */
static int screen_sprites(const SelState *s, int cell, int cur_on, int dark, uint8_t *oam)
{
    int n = 0;
    if (cell >= 0 && cur_on)
        for (int k = 0; k < 8; ++k)
            n = put(oam, n, (uint8_t)(b(A_CUR_Y + cell / 3) + b(A_OFF_Y + k)), b(A_OAM + 1), b(A_OAM + 2), (uint8_t)(b(A_CUR_X + cell % 3) + b(A_OFF_X + k)));
    if (!s->icon)
        for (int k = 0; k < 8; ++k) {
            const unsigned a = dark ? A_FACE_OAM + 4u * k : A_OAM + 4u * (8 + k);
            if (b(a) < 0xEF) n = put(oam, n, b(a), b(a + 1), b(a + 2), b(a + 3));
        }
    uint8_t hide[N_OAM];
    memset(hide, 0, sizeof hide);
    for (int c = 0; c < 9; ++c) {
        if (c == 4 || ((s->present >> c & 1) && !(s->beaten >> c & 1))) continue;
        const uint8_t st = b(A_GRID + c), off = b(A_OVERLAY + 2 * st), cnt = b(A_OVERLAY + 2 * st + 1);
        for (int i = 0; i < cnt && off / 4 + i < N_OAM; ++i) hide[off / 4 + i] = 1;
    }
    for (int i = 16; i < N_OAM; ++i)
        if (!hide[i]) n = put(oam, n, b(A_OAM + 4u * i), b(A_OAM + 4u * i + 1), b(A_OAM + 4u * i + 2), b(A_OAM + 4u * i + 3));
    return n;
}
static int sprites(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, uint8_t *pal)
{
    const int open = s->open && !s->icon;
    /* L8AF1 runs once the fade-in is over (MM6's here: level 4; at once when the page flips); a savestate loaded
     * on the page later: the flash is over */
    if (t == 0) s_flash_from = UINT32_MAX;
    if (s_flash_from == UINT32_MAX && mm6_sellook_level() >= 4) s_flash_from = t < 64 ? t : t - FLASH;
    const uint32_t from = s_flash_from == UINT32_MAX ? t + 1 : s_flash_from;
    const int flash = open && t < from + FLASH;          /* (input is MM6's: it goes on) */
    const uint32_t tick = open ? (flash ? 0 : t - from - FLASH) : t;   /* $9D from the loop's start */
    if (open && !flash) face_patch(p);
    s_cur_on = !(tick & 8);
    if (flash && t >= from) pal[0] = pal[16] = (uint8_t)(pal[0] ^ (((t - from) >> 1) & 1 ? 0 : 0x3F));
    return screen_sprites(s, cell, s_cur_on, open && !flash, oam);
}
static void bg_chr(SelPic *p, uint8_t bank)              /* BG $00-$7F: MMC3 R0 (2 KB) */
{
    uint8_t chr[0x800];
    const uint8_t *k0 = m5_chr(bank & 0xFE), *k1 = m5_chr((bank & 0xFE) + 1u);
    memcpy(chr, k0, 0x400); memcpy(chr + 0x400, k1, 0x400);
    if (!memcmp(chr, p->chr, sizeof chr)) return;
    memcpy(p->chr, chr, sizeof chr);
    for (unsigned a = 0; a < sizeof chr; ++a) cyc_mod_chr_poke((uint16_t)a, chr[a]);
}
static int choose(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, int *n, uint8_t *pal)
{
    const int open = s->open && !s->icon;
    if (cell == 4) {                                     /* the castle: on at once (MM5: sound $28, the map) */
        if (open) face_patch(p);
        *n = screen_sprites(s, -1, 0, open, oam);
        return 0;
    }
    if (t < CH_FLASH) {                                  /* 8 xors, 8 frames each: white first */
        if (open) face_patch(p);
        *n = screen_sprites(s, cell, s_cur_on, open, oam);
        if (!((t >> 3) & 1)) pal[0] = pal[16] = (uint8_t)(pal[0] ^ 0x3F);
        return 1;
    }
    *n = 0;                                              /* C38F: OAM cleared */
    if (open) face_patch(p);
    for (int i = 0; i < 3; ++i) blank_cell(p, (unsigned)b(A_PAL0_CELLS + 2 * i) << 8 | b(A_PAL0_CELLS + 2 * i + 1));
    for (int i = 4; i < 16; ++i) pal[i] = 0x0F;          /* BG palettes 1-3 */
    const uint32_t step = (t - CH_FLASH) / CH_STEP;      /* 0 .. 5: x = 5 .. 0 */
    if (step >= 6) {
        bg_chr(p, b(A_CRUMBLE_CHR));
        for (int i = 0; i < 32; ++i) pal[i] = 0x0F;
        return 0;
    }
    const int x = 5 - (int)step;
    bg_chr(p, b(A_CRUMBLE_CHR + (unsigned)x));
    const uint8_t sub = b(A_CRUMBLE_SUB + (unsigned)x);
    for (int i = 0; i < 4; ++i) { const int c = pal[i] - sub; pal[i] = (uint8_t)(c < 0 ? 0x0F : c); }
    return 1;
}
const SelLook mm6_sellook5 = {build, sprites, choose, 0x27, 0x28, 0};
