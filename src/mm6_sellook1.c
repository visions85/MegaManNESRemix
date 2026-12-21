/* [SL] MM1's page in MM1's own stage select (research: tools/crossover/select/SELECT_MM1.md; this look:
 * SELECT_MM1.md): the screen stage_select_main (bank 6 $B547) draws
 * (mm6_scene1_select_look): the hexagon of six boxes on blue, their names, the bosses' portrait sprites (MM1's
 * 62, Guts Man cut off where MM1's OAM ends), SELECT STAGE / PRESS START in the centre, "MEGA MAN 1" in MM1's
 * letters on row 2 (MM1 has no title). A beaten boss's box is black inside, its portrait stays (as MM1); Guts
 * Man beaten: palette $BDDB. The centre once the six are beaten (open, and cleared: MM1 has no picture for a
 * cleared castle): the Wily box and "Dr.WILY". The Proto Man / shop icon: an MM1 box (pattern $BE1B, black inside)
 * in the Wily box's place, the text gone.
 *
 * The cursor is MM1's: no sprite, the chosen box's frame and name in BG palette 1 (attribute read-modify-writes,
 * select_cursor_attr $BB02: $BE95 bases, $BEAA offsets, $BE9C masks), 16 frames lit / 16 not, lit at once after
 * a move; while the centre is closed SELECT STAGE / PRESS START blink with it ($BEA6). The remix's 3x3 cursor
 * ($04 / $05) picks the box: cells 1 and 7 have none (SelLook.empty: the host moves on past them).
 * Choosing: MM1's START sound $1C; MM1 has no effect on the select (it cuts to the boss intro): the picture
 * stays, the box lit, and MM6's fade follows. Move sound $1F. */
#include "mm6_sellook.h"
#include "mm6_scene1.h"
#include <string.h>

enum { A_ATTR_BASE = 0xBE95, T_BLANK = 0x20 };
/* remix cell -> MM1 box (0 Cut, 1 Ice, 2 Bomb, 3 Fire, 4 Elec, 5 Guts, 6 the centre); k_mm1_stage's order */
static const int8_t k_box[9] = {0, -1, 5, 4, 6, 1, 3, -1, 2};
/* MM1's cursor tables (bank 6): attribute bases $BE95, masks $BE9C (6 box bytes, 4 centre text bytes), the text
 * bytes $BEA6, offsets $BEAA (as in Mega Man (USA), byte for byte) */
static const uint8_t k_base[7] = {0xC2, 0xD5, 0xE4, 0xE2, 0xD1, 0xC4, 0xD3};
static const uint8_t k_mask[10] = {0x0F, 0x0F, 0xCC, 0x33, 0xF0, 0xF0, 0x00, 0x00, 0xF0, 0xF0};
static const uint8_t k_text[4] = {0xDB, 0xDC, 0xE3, 0xE4};
static const uint8_t k_off[6] = {0x00, 0x01, 0x08, 0x09, 0x10, 0x11};

static uint8_t s_oam[62 * 4], s_attr[64];     /* the portraits, the attributes unlit (from the last build) */
static int s_n, s_text;                       /* sprites; the centre text is up (it blinks with the cursor) */
static int s_last = -2;                       /* the cell lit last; when it moved */
static uint32_t s_moved;

static int build(SelPic *p, const SelState *s)
{
    uint8_t beaten = 0, shown = 0;
    for (int cell = 0; cell < 9; ++cell) {
        const int box = k_box[cell];
        if (box < 0 || box > 5) continue;
        if (s->beaten >> cell & 1) beaten |= (uint8_t)(1u << box);
        if (s->present >> cell & 1) shown |= (uint8_t)(1u << box);
    }
    memset(s_oam, 0xF8, sizeof s_oam);
    s_n = mm6_scene1_select_look(p->chr, p->nt, p->pal, s_oam, beaten, shown, s->open);
    if (!s_n && !shown) return 0;
    if (!p->chr[0x1000 + 0x01 * 16] && !p->chr[0x1000 + 0x01 * 16 + 8]) return 0;   /* (no MM1 ROM: no letters) */
    p->ctrl = 0x10;                                  /* BG at $1000, sprites at $0000 (MM1's $90) */
    for (int c = 'A'; c <= 'Z'; ++c) p->font[c] = (uint8_t)(0x01 + c - 'A');
    for (int c = '0'; c <= '9'; ++c) p->font[c] = (uint8_t)(0x50 + c - '0');   /* the score digits, BG $50-$59 */
    p->font['.'] = 0x1C;
    p->blank = T_BLANK; p->black = 0x00;
    mm6_sellook_title(p, 2, 16, 1);
    s_text = !s->open;
    if (s->icon && !s->open) {                       /* Proto Man / the shop: an MM1 box in the centre, the text gone */
        static const uint8_t k_frame[6][6] = {
            {0x22, 0x24, 0x24, 0x24, 0x24, 0x26}, {0x23, 0, 0, 0, 0, 0x27}, {0x23, 0, 0, 0, 0, 0x27},
            {0x23, 0, 0, 0, 0, 0x27}, {0x23, 0, 0, 0, 0, 0x27}, {0x28, 0x25, 0x25, 0x25, 0x25, 0x29}};
        for (int r = 0; r < 6; ++r) for (int c = 0; c < 6; ++c) p->nt[(11 + r) * 32 + 13 + c] = k_frame[r][c];
        s_text = 0;
    }
    memcpy(s_attr, p->nt + 0x3C0, sizeof s_attr);
    p->arrow_tile = 0xFE; p->arrow_attr = 0; p->arrow_fg = 1; p->arrow_shadow = 3;   /* white ($20), a black shadow */
    p->icon_x = 112; p->icon_y = 96;                 /* inside the centre box (cols 14-17, rows 12-15) */
    s_last = -2;
    return 1;
}
/* select_cursor_attr ($55): the box's frame and name (and, while it is up, the centre text) in palette 1. MM1 blinks
 * by writing these attributes again with 0 every 16 frames; here they stay and palette 1 takes palette 0's colours
 * in the dark half (the same pixels: nothing else uses palette 1), so the nametable changes only when the cursor
 * moves (an upload of the whole nametable mid-blink would land in MM6's own when it redraws the select) */
static void attrs(SelPic *p, int cell)
{
    uint8_t at[64];
    memcpy(at, s_attr, sizeof at);
    const int box = cell >= 0 && cell < 9 ? k_box[cell] : -1;
    for (int k = 0; k < 6 && box >= 0 && (box < 6 || !s_text); ++k) {   /* (the centre with its text up: the text alone) */
        uint8_t *a = at + (uint8_t)(k_base[box] + k_off[k]) - 0xC0;
        *a = (uint8_t)((*a & k_mask[k]) | (~k_mask[k] & 0x55));
    }
    for (int k = 0; k < 4 && s_text; ++k) { uint8_t *a = at + k_text[k] - 0xC0; *a = (uint8_t)((*a & k_mask[6 + k]) | (~k_mask[6 + k] & 0x55)); }
    if (memcmp(p->nt + 0x3C0, at, sizeof at)) { memcpy(p->nt + 0x3C0, at, sizeof at); p->dirty = 1; }
}
static int sprites(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, uint8_t *pal)
{
    (void)s;
    if (cell != s_last) { s_last = cell; s_moved = t; }   /* a move: lit on the next frame (frame_counter $FF) */
    attrs(p, cell);
    if ((t - s_moved) & 0x10) memcpy(pal + 5, pal + 1, 3);   /* the dark half: palette 1 as palette 0 */
    memcpy(oam, s_oam, 4u * (unsigned)s_n);
    return s_n;
}
static int choose(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, int *n, uint8_t *pal)
{
    (void)s; (void)t; (void)pal;
    attrs(p, cell);                                  /* MM1 cuts to the boss intro: the picture stays, lit */
    memcpy(oam, s_oam, 4u * (unsigned)s_n);
    *n = s_n;
    return 0;
}
const SelLook mm6_sellook1 = {build, sprites, choose, 0x1F, 0x1C, (1u << 1) | (1u << 7)};
