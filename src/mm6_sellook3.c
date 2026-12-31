/* [SL] MM3's page in MM3's own stage select (tools/crossover/select/SELECT_MM3.md), all read from the MM3 ROM:
 * the grid of bank $13 layout 1 (mm6_scene3_select_screen) with the names of bank $03's PPU lists #3 / #4,
 * "MEGA MAN 3" in its letters over PUSH START, the bosses' detail sprites (03:$A231), a beaten boss's face black
 * ($24, its sprites gone: draw_defeated_portraits / load_stage_select_oam), the four corner bolts blinking 8 / 8
 * ($E4 / $E5 by frame >> 3), and in the centre Mega Man's face looking at the cursor (the eye rows of $9C75).
 * The tiers (mm6_wily3_tier): 1 the Doc Robot select (CHR $74, colours $9D36, the edges' new frames $9D5E, the Doc
 * face in the corners with attribute $55; the Robot Masters' names stay, as MM3 has them), 2 Break Man (every
 * frame new, the centre's face $9DB2 with its attributes, 03:#E BREAK MAN, his sprites $9DF6 and colours $9E1A),
 * 3 the castle: Break Man's picture with DR.WILY / CASTLE (CLEAR) in MM3's letters (MM3 has no picture of its own).
 * MM3 shows the tiers' frames and faces one cell every 25 frames after a 240-frame wait; here they are there at once.
 * Choosing: MM3's own: the faces, names and sprites vanish on the press (layout 4, the other nametable MM3 shows
 * then; OAM cleared). MM3 starts the boss intro's song $33 on the press; MM6's intro would start it again a second
 * later, so here the select's song stops ($F0) and $33 comes with the intro. MM3's scroll-away (a mid-screen split)
 * is left out: MM6's fade follows after 20 frames.
 * The entry wipe (64 frames, split at lines 88 / 152) is left out too: the page appears whole, as MM3's grid at rest. */
#include "mm6_sellook.h"
#include "mm6_scene3.h"
#include "mm6_scene3_int.h"
#include "mm6_title_rock.h"
#include <string.h>

enum {
    A_EYES = 0x9C75, A_CUR_Y = 0x9CF3, A_CUR_X = 0x9CFC, A_OFF_Y = 0x9D05, A_OFF_X = 0x9D09,
    A_FR_LO = 0x9D4C, A_FR_HI = 0x9D55, A_FRAME = 0x9D5E, A_FACE = 0x9D99, A_FACE_AT = 0x9DA9, A_CENTRE = 0x9DB2,
    A_CELL_HI = 0x9DC9, A_CELL_LO = 0x9DD2, A_OAM_AT = 0x9DDB, A_OAM_N = 0x9DE4, A_BREAK_OAM = 0x9DF6,
    A_BREAK_SPR = 0x9E1A, A_DOC_BG = 0x9D36,                               /* bank $18 */
    A_OAM = 0xA231, A_PPU_LO = 0xA56D, A_PPU_HI = 0xA580,                   /* bank $03 */
    T_BLACK = 0x24, T_BLANK = 0x25, T_DOT = 0x26, T_BOLT = 0xE4, T_WALL = 0x62,
    N_OVERLAY = 38, S_EYES = 38, S_MOUTH = 44, CHOOSE_FRAMES = 20,
};
static uint8_t b(unsigned a) { return m3_b(0x18, a); }
static uint8_t b03(unsigned a) { return m3_b(0x03, a); }

static void nt_put(SelPic *p, unsigned at, uint8_t v) { if (at >= 0x2000 && at < 0x2400) p->nt[at - 0x2000] = v; }
/* write_ppu_data_from_table: [hi][lo][n-1][tiles] records until a byte with bit 7 (PUSH START left out) */
static void ppu_list(SelPic *p, unsigned x)
{
    unsigned a = (unsigned)b03(A_PPU_LO + x) | (unsigned)b03(A_PPU_HI + x) << 8;
    for (int k = 0; k < 16 && !(b03(a) & 0x80); ++k) {
        const unsigned at = (unsigned)b03(a) << 8 | b03(a + 1), n = b03(a + 2) + 1u;
        if (at != 0x204A) for (unsigned i = 0; i < n; ++i) nt_put(p, at + i, b03(a + 3 + i));
        a += 3 + n;
    }
}
static void blank_cell(SelPic *p, int cell)          /* draw_defeated_portraits */
{
    const unsigned at = (unsigned)b(A_CELL_HI + cell) << 8 | b(A_CELL_LO + cell);
    for (unsigned y = 0; y < 4; ++y) for (unsigned x = 0; x < 4; ++x) nt_put(p, at + y * 32 + x, T_BLACK);
}
static void new_frame(SelPic *p, int cell)           /* write_portrait_frames: the Doc Robot select's frame */
{
    const unsigned base = (unsigned)b(A_FR_HI + cell) << 8 | b(A_FR_LO + cell);
    unsigned x = A_FRAME;
    for (int k = 0; k < 8 && !(b(x) & 0x80); ++k) {
        const unsigned at = base + ((unsigned)b(x) << 8 | b(x + 1)), n = b(x + 2) + 1u;
        for (unsigned i = 0; i < n; ++i) nt_put(p, at + i, b(x + 3 + i));
        x += 3 + n;
    }
}
static void doc_face(SelPic *p, int cell)            /* write_portrait_faces */
{
    const unsigned at = (unsigned)b(A_CELL_HI + cell) << 8 | b(A_CELL_LO + cell);
    for (unsigned y = 0; y < 4; ++y) for (unsigned x = 0; x < 4; ++x) nt_put(p, at + y * 32 + x, b(A_FACE + y * 4 + x));
    nt_put(p, 0x23C0u | b(A_FACE_AT + cell), 0x55);
}
static void break_face(SelPic *p)                    /* write_center_portrait */
{
    const unsigned at = (unsigned)b(A_CENTRE) << 8 | b(A_CENTRE + 1);
    for (unsigned y = 0; y < 4; ++y) for (unsigned x = 0; x < 4; ++x) nt_put(p, at + y * 32 + x, b(A_CENTRE + 2 + y * 4 + x));
    const unsigned aa = (unsigned)b(A_CENTRE + 18) << 8 | b(A_CENTRE + 19), n = b(A_CENTRE + 20) + 1u;
    for (unsigned i = 0; i < n && i < 4; ++i) nt_put(p, aa + i, b(A_CENTRE + 21 + i));
}

static int build(SelPic *p, const SelState *s)
{
    const int tier = s->tier < 0 ? 0 : s->tier > 3 ? 3 : s->tier;
    if (!mm6_scene3_select_screen(p->chr, p->nt, p->pal, 1, tier >= 1 ? 0x74 : 0x7E)) return 0;
    if (mm6_rock_on() && mm6_rock_rom(3))                 /* the wallpaper says ROCKMAN III (user, 2026-12-31): four tiles of bank $7C, all that differs on this screen */
        memcpy(p->chr + 16 * T_WALL, mm6_rock_rom(3) + 0x40000 + 0x7C * 0x400 + 16 * T_WALL, 16 * 4);
    if (tier >= 1) for (int i = 0; i < 16; ++i) p->pal[i] = b(A_DOC_BG + i);
    if (tier >= 2) for (int i = 0; i < 16; ++i) p->pal[16 + i] = b(A_BREAK_SPR + i);
    p->ctrl = 0x08;
    for (int c = 'A'; c <= 'Z'; ++c) p->font[c] = (uint8_t)(0x0A + c - 'A');
    for (int c = '1'; c <= '9'; ++c) p->font[c] = (uint8_t)(c - '0');
    /* (MM3's 0 is tile $00, which p->font reads as "none": not needed for MEGA MAN 3) */
    p->font['.'] = T_DOT;
    p->blank = T_BLANK; p->black = T_BLACK;
    ppu_list(p, 3); ppu_list(p, 4);                       /* the names (03:#3 without PUSH START, 03:#4) */
    for (int c = 10; c <= 21; ++c) p->nt[2 * 32 + c] = T_BLANK;
    mm6_sellook_title(p, 2, 16, 3);
    if (tier >= 1) for (int cell = 1; cell < 9; cell += 2) new_frame(p, cell);
    if (tier >= 2) for (int cell = 0; cell < 9; cell += 2) if (cell != 4) new_frame(p, cell);
    if (tier == 1) for (int cell = 0; cell < 9; cell += 2) if (cell != 4) doc_face(p, cell);
    for (int cell = 0; cell < 9; ++cell)
        if (cell != 4 && (!(s->present >> cell & 1) || (s->beaten >> cell & 1))) blank_cell(p, cell);
    if (tier >= 2) {
        blank_cell(p, 4);
        break_face(p);
        if (tier == 2) ppu_list(p, 0x0E);                 /* BREAK MAN */
        else {
            mm6_sellook_text_centred(p, 17, 15, "DR.WILY");
            mm6_sellook_text_centred(p, 18, 16, s->cleared ? "CLEAR" : "CASTLE");
        }
    }
    p->arrow_tile = 0xA0; p->arrow_attr = 0; p->arrow_fg = 1; p->arrow_shadow = 0;   /* white ($30), as the letters */
    p->icon_x = 112; p->icon_y = 96;
    return 1;
}

static int put(uint8_t *oam, int n, uint8_t y, uint8_t t, uint8_t a, uint8_t x)
{
    if (n >= 62) return n;
    oam[4 * n] = y; oam[4 * n + 1] = t; oam[4 * n + 2] = a; oam[4 * n + 3] = x;
    return n + 1;
}
static int image(int n, uint8_t *oam, int i) { const unsigned a = A_OAM + 4u * (unsigned)i; return put(oam, n, b03(a), b03(a + 1), b03(a + 2), b03(a + 3)); }
static int sprites(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, uint8_t *pal)
{
    (void)p; (void)pal;
    const int tier = s->tier < 0 ? 0 : s->tier;
    int n = 0;
    if (tier == 0) {                                      /* the bosses' details, but a beaten one's */
        uint8_t hide[N_OVERLAY] = {0};
        for (int c = 0; c < 9; ++c) {
            if (c == 4 || ((s->present >> c & 1) && !(s->beaten >> c & 1))) continue;
            const int at = b(A_OAM_AT + c) / 4, cnt = b(A_OAM_N + c) + 1;
            for (int i = at; i < at + cnt && i < N_OVERLAY; ++i) hide[i] = 1;
        }
        for (int i = 0; i < N_OVERLAY; ++i) if (!hide[i]) n = image(n, oam, i);
    }
    if (tier < 2) {                           /* Mega Man's brow and eyes for the cursor's cell, his mouth */
        const unsigned e = A_EYES + (unsigned)(cell >= 0 && cell < 9 ? cell : 4) * 12;
        for (int i = 0; i < 6; ++i) {
            const unsigned a = A_OAM + 4u * (unsigned)(S_EYES + i);
            n = put(oam, n, b03(a), b(e + 2 * i), b(e + 2 * i + 1), b03(a + 3));
        }
        for (int i = S_MOUTH; i < S_MOUTH + 3; ++i) n = image(n, oam, i);
    }
    if (cell >= 0 && cell < 9) {                          /* the bolts: $E4 magenta / $E5 blue, 8 frames each */
        const uint8_t tile = (uint8_t)(T_BOLT + ((t >> 3) & 1));
        for (int k = 0; k < 4; ++k)
            n = put(oam, n, (uint8_t)(b(A_CUR_Y + cell) + b(A_OFF_Y + k)), tile, 0, (uint8_t)(b(A_CUR_X + cell) + b(A_OFF_X + k)));
    }
    if (tier >= 2)                                        /* Break Man (load_wily_center_face) */
        for (int i = 0; i < 9; ++i) {
            const unsigned a = A_BREAK_OAM + 4u * (unsigned)i;
            n = put(oam, n, b(a), b(a + 1), b(a + 2), b(a + 3));
        }
    return n;
}
static int choose(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, int *n, uint8_t *pal)
{
    (void)s; (void)cell; (void)oam; (void)pal;
    uint8_t nt[0x400];                                    /* the faces, names and sprites gone: layout 4 */
    if (mm6_scene3_select_screen(NULL, nt, NULL, 4, 0x76) && memcmp(nt, p->nt, sizeof nt)) { memcpy(p->nt, nt, sizeof nt); p->dirty = 1; }
    *n = 0;
    return t < CHOOSE_FRAMES;
}
const SelLook mm6_sellook3 = {build, sprites, choose, 0x1B, 0xF0, 0};   /* cursor SFX $1B; the choice: the song stops */
