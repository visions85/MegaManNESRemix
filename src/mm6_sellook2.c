/* [SL] MM2's page in MM2's own stage select (tools/crossover/select/SELECT_MM2.md), every asset read from the
 * player's MM2 ROM: stage_select_init (bank $0D $8015): CHR group 0 of chr_ram_bank_load (sprites $0000, BG $1000:
 * MM2's own PPUCTRL $10), the whole nametable + attributes at bank $0B $AE00, the normal colours stage_palette_data
 * $8499, a beaten boss's 4x4 interior tile $00 (portrait_clear_addr $8531 / $8539) and no overlay; every other
 * boss's overlay sprites ($8541 + boss_oam_offset_table $85FD, boss_oam_size_table $8605); Dr. Wily's "W" emblem in
 * the centre, always (MM2 shows it locked or open, and nothing when its castle is cleared). The cursor: the four
 * dots of stage_select_cursor_oam $860D at stage_select_cursor_x / _y ($861D / $8626, indexed by MM2's clockwise
 * position) on the cell MM6's cursor is on (the remix's grid k_mm2_stage is MM2's own: stage_select_index_table
 * $865F), shown 8 frames, hidden 8. "MEGA MAN 2" in the title row over PRESS START: MM2's select font has no
 * digits, so the "2" is the weapon-get font's (CHR group 3, BG tile $A2, the same style) in the unused BG tile $C0.
 * Choosing: sound $3A, boss_intro_blink_loop's 48 frames (the flash colours $84B9 while the counter & 4), cursor
 * frozen; the centre (Wily's castle) cuts without flash or sound, as MM2. Moves: sound $2F. */
#include "mm6_sellook.h"
#include "mm6_crossover.h"
#include "mm6_music.h"
#include <string.h>

enum {
    A_NT = 0xAE00,                      /* $0B the select's nametable (1 KB) */
    A_PAL = 0x8499, A_FLASH = 0x84B9,   /* $0D stage_palette_data: normal set, flash set */
    A_OAM = 0x8541, A_OAM_OFF = 0x85FD, A_OAM_SIZE = 0x8605,
    A_CURSOR = 0x860D, A_CUR_Y = 0x861D, A_CUR_X = 0x8626,   /* (the disassembly swaps the two names) */
    A_INDEX = 0x865F,                   /* stage_select_index_table: position -> stage */
    A_CHR_LOAD = 0xC644,                /* $0F chr_ram_bank_load (its table operands) */
    T_BLANK = 0x20, T_STRIPE = 0x21, T_BLACK = 0x00, T_TWO = 0xC0, T_DIGIT = 0xA0,
    T_ARROW = 0xFE, T_MARK = 0xF8,      /* two and six sprite tiles MM2's select doesn't show (it has $00-$2F on screen) */
    BLINK = 48,
};
static const uint8_t k_pos[9] = {1, 2, 3, 8, 0, 4, 7, 6, 5};   /* remix cell -> MM2's cursor position */

static uint8_t rom(unsigned bank, unsigned addr)
{
    return mm6_crossover_mm2()[bank * 0x4000u + (addr - (bank == 0x0F ? 0xC000u : 0x8000u))];
}
static uint8_t d(unsigned addr) { return rom(0x0D, addr); }

static int chr_group(unsigned group, uint8_t *chr)        /* chr_ram_bank_load (0F:C644), as mm6_wget2.c */
{
    uint8_t c[0x26];
    for (unsigned i = 0; i < sizeof c; ++i) c[i] = rom(0x0F, A_CHR_LOAD + i);
    if (c[3] != 0xBD || c[8] != 0xBD || c[0x19] != 0xBD || c[0x1E] != 0xBD || c[0x23] != 0xBD) return 0;
    const unsigned t_count = (unsigned)(c[5] << 8 | c[4]), t_start = (unsigned)(c[10] << 8 | c[9]);
    const unsigned t_page = (unsigned)(c[0x1B] << 8 | c[0x1A]), t_pages = (unsigned)(c[0x20] << 8 | c[0x1F]);
    const unsigned t_bank = (unsigned)(c[0x25] << 8 | c[0x24]);
    unsigned n = rom(0x0F, t_count + group), e = rom(0x0F, t_start + group), at = 0;
    for (unsigned k = 0; k < n; ++k, ++e) {
        const unsigned bank = rom(0x0F, t_bank + e), page = rom(0x0F, t_page + e), pages = rom(0x0F, t_pages + e);
        if (bank > 0x0E) return 0;
        for (unsigned i = 0; i < pages * 256u && at < 0x2000; ++i) chr[at++] = rom(bank, (page << 8) + i);
    }
    return at == 0x2000;
}
/* the stage id (0-7: heat, air, wood, bubble, quick, flash, metal, crash) MM2 has in a remix cell */
static int stage_of(int cell) { return cell >= 0 && cell < 9 && cell != 4 ? d(A_INDEX + k_pos[cell]) : -1; }

static int build(SelPic *p, const SelState *s)
{
    if (!mm6_crossover_has_mm2() || !mm6_crossover_mm2()) return 0;
    static uint8_t g3[0x2000];
    if (!chr_group(0, p->chr) || !chr_group(3, g3)) return 0;
    memcpy(p->chr + 0x1000 + T_TWO * 16, g3 + 0x1000 + (T_DIGIT + 2) * 16, 16);   /* the weapon-get font's "2" */
    for (int i = 0; i < 0x400; ++i) p->nt[i] = rom(0x0B, A_NT + (unsigned)i);
    for (int i = 0; i < 32; ++i) p->pal[i] = d(A_PAL + (unsigned)i);
    p->ctrl = 0x10;                                       /* MM2's: BG $1000, sprites $0000 */
    for (int c = 'A'; c <= 'Z'; ++c) p->font[c] = (uint8_t)(c - '@');
    p->font['2'] = T_TWO;
    p->blank = T_BLANK; p->black = T_BLACK;
    for (int c = 10; c <= 21; ++c) p->nt[2 * 32 + c] = T_BLANK;   /* PRESS  START */
    mm6_sellook_title(p, 2, 16, 2);
    /* the page arrows (x 64 / 184, the stripes' inner ends): white on MM2's blue, the title band two tiles wider */
    p->nt[2 * 32 + 8] = p->nt[2 * 32 + 23] = T_BLANK;
    p->pal[0x1D] = 0x30;                                  /* sprite palette 3, unused on MM2's screen */
    p->arrow_tile = T_ARROW; p->arrow_attr = 3; p->arrow_fg = 1; p->arrow_shadow = 0;
    p->mark_tile = T_MARK; p->mark_attr = 3; p->pal[0x1E] = 0x28; p->pal[0x1F] = 0x0F;   /* [M2] the version menu's trophies: gold, black */
    for (int cell = 0; cell < 9; ++cell) {                /* stage_select_init's beaten loop */
        if (cell == 4 || !(s->beaten >> cell & 1)) continue;
        const int row = 4 + cell / 3 * 8, col = 6 + cell % 3 * 8;
        for (int y = 0; y < 4; ++y) for (int x = 0; x < 4; ++x) p->nt[(row + y) * 32 + col + x] = T_BLACK;
    }
    for (int c = 12; c < 20 && !s->open; ++c) p->nt[17 * 32 + c] = p->nt[18 * 32 + c] = T_BLANK;   /* Dr. WILY: not under who plays */
    p->icon_x = 112; p->icon_y = 96;                      /* the emblem's 4x4 (cols 14-17, rows 12-15) */
    return 1;
}

static int put(uint8_t *oam, int n, uint8_t y, uint8_t t, uint8_t a, uint8_t x)
{
    if (n >= 62) return n;
    oam[4 * n] = y; oam[4 * n + 1] = t; oam[4 * n + 2] = a; oam[4 * n + 3] = x;
    return n + 1;
}
static int bosses(int n, uint8_t *oam, const SelState *s)   /* 0D:$8078, in MM2's order (stage id) */
{
    for (int k = 0; k < 8; ++k)
        for (int cell = 0; cell < 9; ++cell) {
            if (stage_of(cell) != k || !(s->present >> cell & 1) || (s->beaten >> cell & 1)) continue;
            const unsigned a = A_OAM + d(A_OAM_OFF + (unsigned)k), len = d(A_OAM_SIZE + (unsigned)k);
            for (unsigned i = 0; i < len; i += 4) n = put(oam, n, d(a + i), d(a + i + 1), d(a + i + 2), d(a + i + 3));
        }
    return n;
}
static int cursor(int n, uint8_t *oam, int cell)            /* stage_select_draw_cursor ($8312) */
{
    if (cell < 0 || cell > 8) return n;
    const uint8_t by = d(A_CUR_Y + k_pos[cell]), bx = d(A_CUR_X + k_pos[cell]);
    for (int k = 0; k < 4; ++k) {
        const unsigned a = A_CURSOR + 4u * (unsigned)k;
        n = put(oam, n, (uint8_t)(by + d(a)), d(a + 1), d(a + 2), (uint8_t)(bx + d(a + 3)));
    }
    return n;
}
static int sprites(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, uint8_t *pal)
{
    (void)p; (void)pal;
    int n = bosses(0, oam, s);                               /* overlays first, the cursor after (OAM $02E0) */
    mm6_selkeep.lit = !(t & 8);                              /* (kept when chosen: MM2 stops redrawing it) */
    return mm6_selkeep.lit ? cursor(n, oam, cell) : n;
}
static int choose(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, int *n, uint8_t *pal)
{
    (void)p;
    *n = bosses(0, oam, s);
    if (mm6_selkeep.lit) *n = cursor(*n, oam, cell);
    if (cell == 4) return 0;                                 /* Wily's castle: MM2 leaves at once */
    if (t == 0) mm6_music_mm2(0x3A);                         /* (the teleport sound, MM2's confirm) */
    if (t >= BLINK) return 0;
    if ((BLINK - 1 - t) & 4)                                 /* boss_intro_blink_loop: general_counter $30 .. 1 */
        for (int i = 0; i < 32; ++i) pal[i] = d(A_FLASH + (unsigned)i);
    return 1;
}
const SelLook mm6_sellook2 = {build, sprites, choose, 0x2F, 0, 0};
