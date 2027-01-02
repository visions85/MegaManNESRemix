/* Paged stage select (Mega Man 1-6, and 9 with --mm9-dir). See mm6_select.h and
 * tools/crossover/portraits/MM6_SELECT_NOTES.md for the MM6 side.
 *
 * Page 6 is MM6's own screen, untouched. Pages 1-5 replace the 8 portrait
 * cells, names, title and palettes. Each portrait is rebuilt from the
 * player's ROM (background tiles + that game's sprite overlay) as one 32x32
 * picture, then fitted to what MM6's select leaves free:
 *   - BG palette 0 is the frames (usable as is), BG palettes 1-3 are chosen
 *     per page; each 16x16 block takes the palette that draws it best;
 *   - details the block palette cannot draw become 8x8 sprites (sprite
 *     palettes 0-2 fixed, palette 3 chosen per page), within the 8 sprites
 *     per line limit (2 kept for the cursor, plus Mega Man's face);
 *   - anything left takes the nearest color.
 * The fit is a pure function of the ROMs, computed once at power-on.
 * [MM9] Mega Man 9's page (fit_mm9) takes its portraits from the player's obj_fnt.bin and is fitted the same way. */
#include "mm6_lang.h"
#include "mm6_words.h"
#include "mm6_exit.h"
#include "cyc_recomp.h"          /* cyc_native_prg_hash, cyc_native_cart_hash */
#include "../../common/nes_cart.h"
#include "mm6_select.h"
#include "mm6_versions.h"
#include <sys/stat.h>
#include "mm6_sellook.h"
#include "mm6_char.h"
#include "mm6_bass.h"
#include "mm6_zero.h"
#include "mm6_select_data.h"
#include "mm6_shop.h"
#include "mm6_crossover.h"
#include "mm6_bosses.h"
#include "mm6_wily2.h"
#include "mm6_wily3.h"
#include "mm6_wily4.h"
#include "mm6_scene4.h"
#include "mm6_wily1.h"
#include "mm6_wily9.h"   /* [MM9] */
#include "mm6_wily7.h"
#include "mm6_wily10.h"  /* [MM10] */
#include "mm6_rm7fc.h"   /* [MM7] */
#include "mm6_spec10.h"
#include "mm6_end9.h"   /* [E9] */
#include "mm6_megal.h"
#include "mm6_endless_art.h"
#include "mm6_endnes.h"
#include "mm6_endsup.h"
#include "mm6_end10.h"  /* [E10] */
#include "mm6_wily5.h"   /* [S5] */
#include "mm6_scene1.h"
#include "mm6_hub.h"   /* [HUB] */
#include "mm6_music.h"   /* [SEL] */
#include "mm6_net.h"
#include "mm6_tanks.h"   /* mm6_tanks_random */
int mm6_scene4_centre_draw(int state) __attribute__((weak));   /* [S4] C4's (mm6_scene4.c), optional */
int mm6_scene5_centre_draw(int state) __attribute__((weak));   /* [S5] C5's (mm6_scene5.c), optional */
void mm6_scene4_centre_sprites(void) __attribute__((weak));    /* [C4] hides MM6's centre face sprites */
void mm6_scene5_centre_sprites(void) __attribute__((weak));    /* [C5] */
#include "cyc_core.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "cyc_ring.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include <dirent.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const uint8_t *mm6_en9x_part(int fnt, unsigned set, uint32_t *len);   /* [MM9] mm6_enemies9x.h (its enemy tables clash with k_mm2_stage here) */
#define MM6_EN9X_SET10 0x10000u                                         /* [MM10] (mm6_enemies9x.h) */
#define GAMES 5                 /* pages 1-5; page 6 is MM6 */
#define PAGE_MM6 6
#define PAGE_SPEC MM6_SPECIAL_PAGE   /* the special stages (user, 2026-12-26), in MM6's frame: MM10's three (DLC) on top, the boss rematch room in the centre, Fake Man at its right */
#define PAGE_OLDHUB 7           /* BOSS REMATCH's own page till then (saved states, QA routes) */
#define PAGE_MM9 9              /* [MM9] = its game number (mm6_select_show_game); there with a stage of it */
#define PAGE_MM10 10            /* [MM10] likewise */
#define PAGE_MM7 MM6_MM7_PAGE     /* [MM7] after MM6's (its number: 7 was the rematch room's) */
#define PAGE_END MM6_ENDLESS_PAGE       /* [EN] every game's Endless and Super Endless on one page of its own (user, 2026-12-28): mm6_endless_art.c over MM6's frame, a list */
#define PAGE_MEGA MM6_MEGAL_PAGE         /* [MG] WILY'S MEGALOPOLIS: its own picture (mm6_megal_art.c) over MM6's frame; a column a difficulty */
/* the list: the games that are there, in two columns, and Super Endless under both */
static int end_there(int g) { return g == MM6_ENDSUP ? mm6_endsup_total() > 1 : mm6_endsup_there(g); }
static int end_open(int g) { return g == MM6_ENDSUP ? mm6_endsup_open() : mm6_endsup_game_open(g); }   /* (user 2026-12-23) a game's: that game completed; Super Endless: a count in each */
static int end_rows(uint8_t list[MM6_ENDLESS_MAX], int *left)     /* game numbers (MM6_ENDSUP: Super Endless, last); left: in the first column */
{
    int n = 0;
    for (int g = 1; g <= 10; ++g) if (end_there(g)) list[n++] = (uint8_t)g;
    *left = (n + 1) / 2;
    if (end_there(MM6_ENDSUP)) list[n++] = MM6_ENDSUP;
    return n;
}
static int dlc10_there(void)
{
    for (int i = 0; i < MM6X_SPEC10_STAGES; ++i) if (mm6_crossover_stage_ready(MM6X_SPEC10_FIRST + i)) return 1;
    return 0;
}
static int page_there(int page)
{
    if (page == PAGE_MM7) {
        for (int s = 0; s < MM6X_MM7_RMS; ++s) if (mm6_crossover_stage_ready(MM6X_MM7_FIRST + s)) return 1;
        return 0;
    }
    if (page == PAGE_MM10) {
        for (int s = 0; s < MM6X_MM10_RMS; ++s) if (mm6_crossover_stage_ready(MM6X_MM10_FIRST + s)) return 1;
        return 0;
    }
    if (page == PAGE_SPEC) return dlc10_there() || mm6_crossover_stage_ready(MM6X_HUB) || mm6_crossover_stage_ready(MM6X_SPEC9);
    if (page == PAGE_MEGA) return mm6_megal_there();
    if (page == PAGE_END) { uint8_t l[MM6_ENDLESS_MAX]; int left; return end_rows(l, &left) > 0; }
    if (page == PAGE_MM9) {
        for (int s = 0; s < MM6X_MM9_RMS; ++s) if (mm6_crossover_stage_ready(MM6X_MM9_FIRST + s)) return 1;
        return 0;
    }
    return page >= 1 && page <= PAGE_MM6;
}
/* the page after (step 1) or before (-1) `page`, in game order MM1-MM7, MM9, MM10 (with their files), then the special stages, the
 * Endless modes and the Megalopolis; it wraps back to MM1's */
static int page_step(int page, int step)
{
    static const uint8_t order[] = {1, 2, 3, 4, 5, PAGE_MM6, PAGE_MM7, PAGE_MM9, PAGE_MM10, PAGE_SPEC, PAGE_END, PAGE_MEGA};
    const int n = (int)sizeof order;
    int at = 0;
    for (int i = 0; i < n; ++i) if (order[i] == page) at = i;
    do at = (at + step + n) % n; while (!page_there(order[at]));
    return order[at];
}
/* The page the select first opens on (S.page 0 until then): MM1's when its stages are installed, else
 * MM6's; MM6's too with a QA stage (--mm2-stage ..), which is picked from MM6's page, and MM6_SELECT_PAGE=N. */
static int first_page(void)
{
    const char *qa = getenv("MM6_SELECT_PAGE");   /* QA: routes written for another opening page (regress scripts: 6) */
    const int q = !qa ? 0 : atoi(qa) == PAGE_OLDHUB ? PAGE_SPEC : atoi(qa);
    if (q && page_there(q)) return q;
    return mm6_crossover_qa_stage() < 0 && mm6_crossover_stage_ready(32) ? 1 : PAGE_MM6;
}
#define BLACK 0x0F
#define MAX_SPRITES 46
#define SPRITE_TILE0 0xA0       /* free sprite tiles on the select screen ($A0-$CD overlays) */
#define ARROW_TILE 0xCE         /* page arrows: $CE left, $CF right */
#define CURSOR_PER_LINE 2
#define PAGE_MM2 2
/* 3F:F233 = $F22E + row 1 * 4 + col 1: the centre cell's stage ($FF: none; 3F:F17E). While the
 * MM2 page shows with the Wily Castle open it reads $00, so the press reaches 3F:F18A. */
#define CENTRE_OFF (0x3Fu * 0x2000u + (0xF233u & 0x1FFFu))
/* the centre's read override: in no state itself, and it counts towards the 64 there can be */
static int s_centre;
static void centre_open_set(int on)
{
    s_centre = on && cyc_mod_set_prg_read_override(CENTRE_OFF, 0xFF, 0x00);
    if (!on) cyc_mod_remove_prg_read_override(CENTRE_OFF);
}
static int centre_get(uint8_t *out, int cap) { if (!s_centre) return 0; if (cap < 1) return -1; out[0] = 1; return 1; }
static int centre_valid(const uint8_t *in, int len) { return !len || (in && len == 1 && in[0] == 1); }
static int centre_set(const uint8_t *in, int len) { if (!centre_valid(in, len)) return 0; centre_open_set(len); return 1; }

static const uint32_t k_rgb[64] = {
    0x626262, 0x002E98, 0x0C11C2, 0x3B00C2, 0x650098, 0x7D004E, 0x7D0000, 0x651900,
    0x3B3600, 0x0C4F00, 0x005B00, 0x005900, 0x00494E, 0x000000, 0x000000, 0x000000,
    0xABABAB, 0x0064F4, 0x3539FF, 0x7621FF, 0xAE0AF4, 0xC80F86, 0xC82100, 0xAE4800,
    0x766E00, 0x359100, 0x00A200, 0x009F1E, 0x008791, 0x000000, 0x000000, 0x000000,
    0xFFFFFF, 0x4AB5FF, 0x858CFF, 0xC872FF, 0xFF58FF, 0xFF5BD6, 0xFF7262, 0xFF9A1E,
    0xC8C000, 0x85E300, 0x4AF423, 0x1FF173, 0x1ED9E5, 0x4E4E4E, 0x000000, 0x000000,
    0xFFFFFF, 0xB6E1FF, 0xCED1FF, 0xE9C3FF, 0xFFB7FF, 0xFFB9F0, 0xFFC3B6, 0xFFD39A,
    0xE9E381, 0xCEEF7C, 0xB6F68E, 0xA4F5B8, 0xA3EBEF, 0xB8B8B8, 0x000000, 0x000000};
/* MM6 select palettes kept on every page (palette set $25). */
static const uint8_t k_bg0[3] = {0x20, 0x21, 0x11};
static const uint8_t k_spr_fixed[3][3] = {{0x0F, 0x2C, 0x1C}, {0x27, 0x37, 0x26}, {0x0F, 0x20, 0x37}};
/* Page cell -> crossover stage: MM2 (0-7: heat, air, wood, bubble, quick,
 * flash, metal, crash), MM3 (8-15: needle, magnet, gemini, hard, top, snake,
 * spark, shadow), MM4 (16-23: bright, toad, drill, pharaoh, ring, dust, dive,
 * skull; MM4's own grid, bank $39 $8870: Ring Dive Skull / Pharaoh - Bright /
 * Toad Drill Dust), MM5 (24-31: gravity, wave, stone, gyro, star, charge,
 * napalm, crystal; MM5's own grid, bank $17 $8DA4 cursor -> stage: Stone
 * Gravity Crystal / Charge - Napalm / Wave Star Gyro), MM1 (32-37: cut, ice,
 * bomb, fire, elec, guts; the portrait cells of mm1.json, 1 and 7 empty). */
static const int8_t k_mm1_stage[9] = {32, -1, 37, 36, -1, 33, 35, -1, 34};
static const int8_t k_mm2_stage[9] = {3, 1, 4, 0, -1, 2, 6, 5, 7};
static const int8_t k_mm3_stage[9] = {14, 13, 8, 11, -1, 12, 10, 9, 15};
static const int8_t k_mm4_stage[9] = {20, 22, 23, 19, -1, 16, 17, 18, 21};
static const int8_t k_mm5_stage[9] = {26, 24, 31, 29, -1, 30, 25, 28, 27};
/* [MM9] its own grid: the cell -> stage table at DOL $80280770 (8 5 2 4 - 7 3 1 6, 1 = st01) */
static const int8_t k_mm9_stage[9] = {7, 4, 1, 3, -1, 6, 2, 0, 5};
/* [MM10] its grid: DOL $80313C60 (cell -> 0 8 5 2 - 3 7 6 1, 0 = st01) through $80313C30 (st01 Blade ... st08 Solar), slots from 0 */
static const int8_t k_mm10_stage[9] = {0, 7, 4, 2, -1, 3, 6, 5, 1};
/* Fake Man (MM9's special stage): on the special stages' page, right of the rematch room. Grey until everything of MM9 is cleared in
 * one version, whichever (user, 2027-01-02, issue 145; before: in every one). MM6_SPECIAL9_OPEN=1: QA, open. */
enum { FAKE_CELL = 5 };
int mm6_en9x_fake_portrait(uint8_t img[32][32]);           /* mm6_enemies9x.c */
/* [MM7] its grid, as Rockman 7 FC's (rm7fc.exe TSelCursor): Spring Freeze Slash / Cloud - Junk / Turbo Burst Shade; slots: mm6_crossover.h */
static const int8_t k_mm7_stage[9] = {1, 2, 3, 4, -1, 5, 6, 0, 7};
static const char *const k_mm7_word[9] = {"SPRING", "FREEZE", "SLASH", "CLOUD", NULL, "JUNK", "TURBO", "BURST", "SHADE"};
int mm6_en10x_portrait(int i, uint8_t img[32][32]);        /* [MM10] likewise: Enker, Punk, Ballade (cells 0-2 of that page, open from the start as in MM10) */
static int fake_there(void) { return mm6_crossover_stage_ready(MM6X_SPEC9); }
static int version_done(int m) { return mm6_bosses_clears9(m) == 0xFF && (mm6_wily9_flags(m) & 0x80); }
static int fake_open(void)
{
    const char *qa = getenv("MM6_SPECIAL9_OPEN");
    int any = 0;
    for (int m = 0; m < MM6X_MM9_MODES; ++m) if (mm6_crossover_mm9_modes() >> m & 1) any |= version_done(m);
    return any || mm6_bosses_special9() || (qa && qa[0] == '1');
}
static int cell_stage(int page, int cell)
{
    if (cell < 0 || cell > 8) return -1;
    if (page == PAGE_END || page == PAGE_MEGA) return -1;
    if (page == PAGE_SPEC) return cell < MM6X_SPEC10_STAGES ? MM6X_SPEC10_FIRST + cell : cell == FAKE_CELL && fake_there() ? MM6X_SPEC9 : -1;
    if (page == PAGE_MM9 && cell == 4) return mm6_wily9_cell_stage(cell);   /* its castle */
    if (page == PAGE_MM9) return MM6X_MM9_FIRST + k_mm9_stage[cell];
    if (page == PAGE_MM7) return k_mm7_stage[cell] < 0 ? mm6_wily7_cell_stage(cell) : MM6X_MM7_FIRST + k_mm7_stage[cell];   /* [MM7] (the centre: its castle) */
    if (page == PAGE_MM10) return k_mm10_stage[cell] < 0 ? mm6_wily10_cell_stage(cell) : MM6X_MM10_FIRST + k_mm10_stage[cell];   /* [MM10] (the centre: its castle) */
    int w3 = page == 3 ? mm6_wily3_cell_stage(cell) : -2;   /* [S3] MM3's Doc / Break Man / castle tiers */
    if (w3 != -2) return w3;
    int w4 = page == 4 ? mm6_wily4_cell_stage(cell) : -2;   /* [S4] MM4's centre: the castle */
    if (w4 != -2) return w4;
    int w1 = page == 1 ? mm6_wily1_cell_stage(cell) : -2;   /* [S1] MM1's centre: Dr. Wily's castle */
    if (w1 != -2) return w1;
    int w5 = page == 5 ? mm6_wily5_cell_stage(cell) : -2;   /* [S5] MM5's centre: Dark Man's / Wily's castle */
    if (w5 != -2) return w5;
    return page == 1 ? k_mm1_stage[cell] : page == 2 ? k_mm2_stage[cell] : page == 3 ? k_mm3_stage[cell] :
           page == 4 ? k_mm4_stage[cell] : page == 5 ? k_mm5_stage[cell] : -1;
}
/* MM6 portrait cells: BG tile id of the top-left tile (rows +$10). */
static const uint8_t k_cell_tile[9] = {0x80, 0x84, 0x88, 0x8C, 0, 0xC0, 0xC4, 0xC8, 0xCC};

typedef struct { uint8_t x, y, tile, pal, cell, pattern[16]; } Sprite;
typedef struct {
    int ok;
    uint8_t bg[3][3], s3[3];             /* BG palettes 1-3, sprite palette 3 (colors 1-3) */
    uint8_t present[9];
    uint8_t chr[9][16][16];              /* 16 BG tiles per cell, row-major */
    uint8_t block_pal[9][4];             /* 0-3 per 16x16 block */
    int sprites; Sprite sprite[MAX_SPRITES];
} Page;

static uint8_t *s_rom[GAMES + 1]; static size_t s_rom_size[GAMES + 1];
static Page s_fit[GAMES + 1], s_fit_mm7, s_fit_mm9, s_fit_mm10, s_fit_spec[3];   /* [the special stages: no Fake Man, Fake Man, grey] */
static int s_fitted;
static uint8_t s_mm6_tiles[0x800];      /* MM6's portrait tiles $80-$FF (CHR $0800-$0FFF) */
static int s_have_mm6_tiles;
enum { SKIN6 = 0x6490, SKIN6_N = 37 };
static uint8_t s_mm6_skin[SKIN6_N * 16];  /* its bosses' skin, which lies over them as sprites */

/* Machine-side state (savestate "mm6.select"). */
static struct {
    uint8_t magic[4], page, saved, pending;
    uint8_t nametable[0x400], palette[32], objects[8];   /* MM6's own page, as built natively */
    uint8_t menu, menu_at;                               /* [MM9] the version menu is open (2: what opens Fake Man's stage, 3: Mega Man 2's); its line (the mode) */
    uint8_t end_at;                                      /* [EN] the ENDLESS page's list: the chosen row */
} S;

/* ---- color fitting -------------------------------------------------------- */
static int s_dist[64][64];
static uint8_t norm(uint8_t c)
{
    c &= 0x3F;
    switch (c) { case 0x0D: case 0x0E: case 0x1D: case 0x1E: case 0x1F: case 0x2E: case 0x2F: case 0x3E: case 0x3F: return BLACK; }
    return c;
}
static void dist_init(void)
{
    for (int a = 0; a < 64; ++a)
        for (int b = 0; b < 64; ++b) {
            int r1 = k_rgb[a] >> 16, g1 = (k_rgb[a] >> 8) & 255, b1 = k_rgb[a] & 255;
            int r2 = k_rgb[b] >> 16, g2 = (k_rgb[b] >> 8) & 255, b2 = k_rgb[b] & 255;
            int rm = (r1 + r2) / 2;
            s_dist[a][b] = (((512 + rm) * (r1 - r2) * (r1 - r2)) >> 8) + 4 * (g1 - g2) * (g1 - g2) +
                           (((767 - rm) * (b1 - b2) * (b1 - b2)) >> 8);
        }
}
unsigned mm6_select_nes_rgb(int c) { return k_rgb[c & 63]; }
uint8_t mm6_select_nes_color(int r, int g, int b)
{
    long best = -1; uint8_t at = BLACK;
    for (int c = 0; c < 64; ++c) {
        if (norm((uint8_t)c) != c) continue;
        int r2 = k_rgb[c] >> 16 & 255, dg = g - (int)(k_rgb[c] >> 8 & 255), db = b - (int)(k_rgb[c] & 255), dr = r - r2, rm = (r + r2) / 2;
        long d = ((512 + rm) * (long)dr * dr >> 8) + 4L * dg * dg + ((767 - rm) * (long)db * db >> 8);
        if (best < 0 || d < best) { best = d; at = (uint8_t)c; }
    }
    return at;
}
/* MM9 and MM10 draw with one NES palette, an old emulator's, which is not the renderer's (hw_palette.c): $28 is gold there and olive
 * here, $22 sky blue and violet. So k tells the code a colour was drawn as and `shown` the code that looks like it here: by CIEDE2000
 * over the colours that meet in the two games' palettes; $05 and $06 (at $05), $18, $22 and $38 by eye. (Fitted anew when the renderer's
 * hues were put right, issue 94.) */
static int drawn_as(unsigned v)                          /* the code (0-63) a colour of their files was drawn as */
{
    static const uint16_t k[64] = {
    0x739C, 0x20E2, 0x002A, 0x4026, 0x881C, 0xA804, 0xA000, 0x7840, 0x4140, 0x0200, 0x0280, 0x01C4, 0x19D6, 0x0000, 0x0000, 0x0000,
    0xBDEE, 0x03BA, 0x21FA, 0x803C, 0xB82E, 0xE016, 0xD940, 0xCA42, 0x8B80, 0x0480, 0x0540, 0x048E, 0x0422, 0x0000, 0x0000, 0x0000,
    0xFFFE, 0x3DFE, 0x5CBE, 0xA47E, 0xF3FE, 0xFBAC, 0xFB98, 0xFCCE, 0xF5CE, 0x8684, 0x4ED2, 0x5FE6, 0x0776, 0x0000, 0x0000, 0x0000,
    0xFFFE, 0xAF3E, 0xC6BE, 0xD67E, 0xFE3E, 0xFE36, 0xFDEC, 0xFEEA, 0xFF28, 0xE7E8, 0xAFAE, 0xB7F2, 0x9FFC, 0x0000, 0x0000, 0x0000};
    static uint8_t known[0x10000];                           /* the answer + 1: loading asks a million times */
    if (v < 0x10000 && known[v]) return known[v] - 1;
    int best = 0x0F, e = 1 << 30;                            /* a few colours (FF73EE, 9C0000...) are none of them: the nearest one's */
    for (int c = 0; c < 64; ++c) {
        const int r = (int)(v >> 11) - (k[c] >> 11), g = (int)(v >> 6 & 31) - (k[c] >> 6 & 31), b = (int)(v >> 1 & 31) - (k[c] >> 1 & 31);
        if (r * r + g * g + b * b < e) { e = r * r + g * g + b * b; best = c; }
    }
    if (v < 0x10000) known[v] = (uint8_t)(best + 1);
    return best;
}
uint8_t mm6_select_mm9_color(unsigned v)
{
    static const uint8_t shown[64] = {
    0x00, 0x01, 0x01, 0x03, 0x04, 0x05, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0B, 0x0C, 0x0F, 0x0F, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x17, 0x19, 0x1A, 0x1B, 0x1C, 0x0F, 0x0F, 0x0F,
    0x20, 0x21, 0x21, 0x22, 0x24, 0x25, 0x26, 0x27, 0x27, 0x29, 0x2A, 0x2B, 0x2C, 0x0F, 0x0F, 0x0F,
    0x20, 0x31, 0x32, 0x32, 0x34, 0x35, 0x36, 0x37, 0x37, 0x39, 0x3B, 0x3B, 0x3C, 0x0F, 0x0F, 0x0F};
    return v & 1 ? (uint8_t)(v >> 1 & 63) : shown[drawn_as(v)];   /* bit 0: [MM7] an NES colour as it is (mm6_stage7.h; it is always 0 in MM9's and MM10's) */
}
/* [MM10] the select page keeps the look it had until 0.99.5 (the user's choice, 2026-12-29): the code of a colour then */
uint8_t mm6_select_mm10_look(unsigned v)
{
    static const uint8_t shown[64] = {
    0x00, 0x01, 0x01, 0x03, 0x04, 0x05, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0B, 0x0C, 0x0F, 0x0F, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x17, 0x19, 0x1A, 0x1B, 0x1C, 0x0F, 0x0F, 0x0F,
    0x20, 0x2C, 0x21, 0x22, 0x23, 0x25, 0x26, 0x26, 0x27, 0x28, 0x2A, 0x2B, 0x2C, 0x0F, 0x0F, 0x0F,
    0x20, 0x3C, 0x31, 0x32, 0x33, 0x35, 0x36, 0x36, 0x37, 0x38, 0x3B, 0x3B, 0x3B, 0x0F, 0x0F, 0x0F};
    return shown[drawn_as(v)];
}
/* nearest of `n` colors: returns its index, error in *err */
static int nearest(uint8_t c, const uint8_t *pal, int n, int *err)
{
    int best = 0, e = s_dist[c][pal[0]];
    for (int i = 1; i < n; ++i) if (s_dist[c][pal[i]] < e) { e = s_dist[c][pal[i]]; best = i; }
    if (err) *err = e;
    return best;
}
static void bg_pal(const Page *p, int i, uint8_t out[4])
{
    out[0] = BLACK;
    memcpy(out + 1, i ? p->bg[i - 1] : k_bg0, 3);
}
static void spr_pal(const Page *p, int i, uint8_t out[3]) { memcpy(out, i < 3 ? k_spr_fixed[i] : p->s3, 3); }

typedef struct { uint16_t n; uint8_t color[64]; uint16_t count[64]; } Hist;
static long hist_err(const Hist *h, const uint8_t pal[4])
{
    long e = 0; int d;
    for (int i = 0; i < h->n; ++i) { nearest(h->color[i], pal, 4, &d); e += (long)h->count[i] * d; }
    return e;
}

static int tile_px(const uint8_t *rom, size_t size, uint32_t off, int r, int c)
{
    if (!off || off + 16 > size) return 0;
    return ((rom[off + r] >> (7 - c)) & 1) | (((rom[off + r + 8] >> (7 - c)) & 1) << 1);
}

/* [MM9] The portraits: sprite set $03 of obj_fnt.bin (mm6_en9x_part), 16 4bpp tiles each, in the order of the cells
 * (DOL $80280760: cell n shows motion n + 1, whose frame starts at tile 16 (n + 1)), and the set's palette each takes
 * (DOL $80280790, by motion). What stands out above two of the frames (tiles 244 and 252) is left out. */
enum { SET_PORTRAIT = 3 };
static const struct { const char *word; uint8_t cell, pal; } k_mm9_boss[8] = {
    {"CONCRETE", 0, 1}, {"JEWEL", 1, 3}, {"HORNET", 2, 1}, {"TORNADO", 3, 2}, {"PLUG", 5, 1}, {"GALAXY", 6, 3}, {"MAGMA", 7, 4}, {"SPLASH", 8, 5}};
static Mm6SelBoss s_mm9_boss[8];        /* tiles: offsets in the set; pal: the 16 colours, four by four */
static const uint8_t *s_mm9_set;
/* [MM10] its portraits: set $38 of its obj_fnt.bin, laid out as MM9's set 3 (motion n + 1 at tile 16 (n + 1)); the colour row of
 * each by DOL $802F96B0, its cell by $80313C54 / $80313C60 (mm6_sellook9.c's k_portrait) */
enum { SET_PORTRAIT10 = 0x38 };
static const struct { const char *word; uint8_t cell, pal; } k_mm10_boss[8] = {
    {"BLADE", 0, 2}, {"PUMP", 8, 3}, {"CHILL", 3, 3}, {"COMMANDO", 5, 4}, {"SHEEP", 2, 1}, {"STRIKE", 7, 4}, {"NITRO", 6, 1}, {"SOLAR", 1, 2}};
static Mm6SelBoss s_mm10_boss[8];
static const uint8_t *s_mm10_set;
static Mm6SelBoss s_mm7_boss[9];                          /* [MM7] by cell, the centre (Dr. Wily's mark) last */
static void compose9(const uint8_t *set, const Mm6SelBoss *b, uint8_t img[32][32])
{
    for (int y = 0; y < 32; ++y)
        for (int x = 0; x < 32; ++x) {
            int v = set[b->tiles[(y / 8) * 4 + x / 8] + (uint32_t)(4 * (y & 7) + (x & 7) / 2)] >> (x & 1 ? 4 : 0) & 15;
            img[y][x] = v ? b->pal[v / 4][v % 4] : BLACK;
        }
}

static uint8_t s_fake_img[32][32], s_dlc10_img[MM6X_SPEC10_STAGES][32][32];
/* [MM7] a cell of Rockman 7 FC's select picture (its first line is our first) */
static int compose7(int cell, uint8_t img[32][32])
{
    int w, h;
    const uint8_t *f = mm6_rm7_sheet("select", &w, &h);
    if (!f || w != 256 || h != 224) return 0;
    for (int y = 0; y < 32; ++y)
        for (int x = 0; x < 32; ++x) {
            const uint8_t c = f[(32 + cell / 3 * 64 + y) * w + 32 + cell % 3 * 80 + x] & 63;
            img[y][x] = (c & 15) >= 14 || c == 0x0D ? BLACK : c == 0x30 ? 0x20 : c == 0x3D ? 0x10 : c;
        }
    return 1;
}
/* One boss as a 32x32 picture of NES colors. */
static void compose(int game, const Mm6SelBoss *b, uint8_t img[32][32])
{
    if (game == PAGE_MM9) { compose9(s_mm9_set, b, img); return; }
    if (game == PAGE_MM10) { compose9(s_mm10_set, b, img); return; }   /* [MM10] */
    if (game == PAGE_MM7) { compose7(b->cell, img); return; }
    if (game == PAGE_SPEC) { memcpy(img, b->cell == FAKE_CELL ? s_fake_img : s_dlc10_img[b->cell], sizeof s_fake_img); return; }
    const uint8_t *rom = s_rom[game]; size_t size = s_rom_size[game];
    uint8_t idx[32][32];
    for (int y = 0; y < 32; ++y)
        for (int x = 0; x < 32; ++x) {
            int v = tile_px(rom, size, b->tiles[(y / 8) * 4 + x / 8], y & 7, x & 7);
            idx[y][x] = (uint8_t)v;
            img[y][x] = v ? norm(b->pal[b->attr[(y / 16) * 2 + x / 16] & 3][v]) : BLACK;
        }
    for (int i = (int)b->sprites - 1; i >= 0; --i) {       /* lower index on top */
        const Mm6SelSprite *s = &k_sel_sprites[b->sprite + i];
        for (int r = 0; r < 8; ++r)
            for (int c = 0; c < 8; ++c) {
                int v = tile_px(rom, size, s->tile, s->flags & 2 ? 7 - r : r, s->flags & 1 ? 7 - c : c);
                int y = s->y + r, x = s->x + c;
                if (v && x >= 0 && x < 32 && y >= 0 && y < 32 && !((s->flags & 4) && idx[y][x]))
                    img[y][x] = norm(s->pal[v - 1]);
            }
    }
}

static const uint8_t *valid_colors(int *n)
{
    static uint8_t list[64]; static int count;
    if (!count) for (int c = 0; c < 64; ++c) if (norm((uint8_t)c) == c && c != BLACK) list[count++] = (uint8_t)c;
    *n = count;
    return list;
}

typedef struct { int cell, tx, ty, pal; long gain; } Choice;
static int choice_cmp(const void *a, const void *b)
{
    const Choice *x = a, *y = b;
    if (x->gain != y->gain) return x->gain > y->gain ? -1 : 1;
    int kx = x->cell * 16 + x->ty * 4 + x->tx, ky = y->cell * 16 + y->ty * 4 + y->tx;
    return kx - ky;
}

static long page_bg_err(Page *p, Hist (*h)[4])
{
    long total = 0;
    for (int c = 0; c < 9; ++c) if (p->present[c])
        for (int k = 0; k < 4; ++k) {
            long best = -1;
            for (int i = 0; i < 4; ++i) { uint8_t pal[4]; bg_pal(p, i, pal); long e = hist_err(&h[c][k], pal); if (best < 0 || e < best) best = e; }
            total += best;
        }
    return total;
}

/* gain of drawing tile (cell, tx, ty) with sprite palette `pal` over the BG fit */
static long sprite_gain(uint8_t img[9][32][32], uint8_t bg[9][32][32], int cell, int tx, int ty, const uint8_t pal[3])
{
    long g = 0;
    for (int r = 0; r < 8; ++r)
        for (int c = 0; c < 8; ++c) {
            uint8_t a = img[cell][ty * 8 + r][tx * 8 + c], b = bg[cell][ty * 8 + r][tx * 8 + c];
            if (a == b) continue;
            int e1; nearest(a, pal, 3, &e1);
            if (e1 < s_dist[a][b]) g += s_dist[a][b] - e1;
        }
    return g;
}

static void fit_list(Page *p, int game, const Mm6SelBoss *list, int nlist);
static void fit_page(int game)
{
    memset(&s_fit[game], 0, sizeof s_fit[game]);
    if (!s_rom[game]) return;
    const Mm6SelGame *g = &k_sel_games[game - 1];
    fit_list(&s_fit[game], game, &k_sel_bosses[g->boss], g->bosses);
}
/* [S3] MM3's Doc Robot tier: the four corners show the Doc Robot face (stage select bank $18: BG CHR
 * R1 = $74 at the face tiles $C8-$FB, palette $9D36, attribute $55 = palette 1), read from the ROM */
static Page s_fit_doc;
static void fit_doc(void)
{
    memset(&s_fit_doc, 0, sizeof s_fit_doc);
    const uint8_t *r = s_rom[3];
    if (!r || s_rom_size[3] < 0x10 + 0x40000 + 0x20000) return;
    static Mm6SelBoss doc[4];
    static const uint8_t cells[4] = {0, 2, 6, 8};
    const uint8_t *pal = r + 0x10 + 0x18 * 0x2000 + (0x9D36 - 0x8000);
    for (int i = 0; i < 4; ++i) {
        memset(&doc[i], 0, sizeof doc[i]);
        doc[i].word = "DOC"; doc[i].cell = cells[i];
        for (int t = 0; t < 16; ++t)
            doc[i].tiles[t] = 0x10u + 0x40000u + 0x74u * 0x400u + (uint32_t)(0xC8 + (t / 4) * 16 + (t % 4) - 0x80) * 16u;
        for (int k = 0; k < 4; ++k) { doc[i].attr[k] = 1; for (int c = 0; c < 4; ++c) doc[i].pal[k][c] = pal[4 * k + c] & 0x3F; }
    }
    fit_list(&s_fit_doc, 3, doc, 4);
}
/* [MM9] */
static unsigned be16(const uint8_t *p) { return (unsigned)p[0] << 8 | p[1]; }
static void fit_mm9(void)
{
    memset(&s_fit_mm9, 0, sizeof s_fit_mm9);
    uint32_t n;
    const uint8_t *f = mm6_en9x_part(1, SET_PORTRAIT, &n);
    if (!f || n < 20) return;
    uint32_t pal = 20 + be16(f + 4) * 8u;                     /* after the header and the tiles */
    if (pal < 20 + 9 * 16 * 32 || pal + 6 * 32 > n) return;
    s_mm9_set = f;
    for (int i = 0; i < 8; ++i) {
        Mm6SelBoss *b = &s_mm9_boss[i];
        memset(b, 0, sizeof *b);
        b->word = k_mm9_boss[i].word; b->cell = k_mm9_boss[i].cell;
        for (int t = 0; t < 16; ++t) b->tiles[t] = 20u + 32u * (uint32_t)(16 * (i + 1) + t);
        for (int c = 0; c < 16; ++c) b->pal[c / 4][c % 4] = mm6_select_mm9_color(be16(f + pal + 32 * k_mm9_boss[i].pal + 2 * c));
        for (int k = 0; k < 4; ++k) b->attr[k] = (uint8_t)k;   /* fit_list's palette candidates: all four groups */
    }
    fit_list(&s_fit_mm9, PAGE_MM9, s_mm9_boss, 8);
}
static void fit_mm10(void)                                        /* [MM10] as fit_mm9 */
{
    memset(&s_fit_mm10, 0, sizeof s_fit_mm10);
    uint32_t n;
    const uint8_t *f = mm6_en9x_part(1, MM6_EN9X_SET10 | SET_PORTRAIT10, &n);
    if (!f || n < 20) return;
    uint32_t pal = 20 + be16(f + 4) * 8u;
    if (pal < 20 + 9 * 16 * 32 || pal + 6 * 32 > n) return;
    s_mm10_set = f;
    for (int i = 0; i < 8; ++i) {
        Mm6SelBoss *b = &s_mm10_boss[i];
        memset(b, 0, sizeof *b);
        b->word = k_mm10_boss[i].word; b->cell = k_mm10_boss[i].cell;
        for (int t = 0; t < 16; ++t) b->tiles[t] = 20u + 32u * (uint32_t)(16 * (i + 1) + t);
        for (int c = 0; c < 16; ++c) b->pal[c / 4][c % 4] = mm6_select_mm9_color(be16(f + pal + 32 * k_mm10_boss[i].pal + 2 * c));
        for (int k = 0; k < 4; ++k) b->attr[k] = (uint8_t)k;
    }
    fit_list(&s_fit_mm10, PAGE_MM10, s_mm10_boss, 8);
}
/* fit_list's candidates for a picture without palettes: each quarter's three commonest colours */
static void common_colours(Mm6SelBoss *b, uint8_t img[32][32])
{
    for (int k = 0; k < 4; ++k) {
        int count[64] = {0};
        for (int y = 0; y < 16; ++y) for (int x = 0; x < 16; ++x) ++count[img[k / 2 * 16 + y][k % 2 * 16 + x] & 63];
        count[BLACK] = 0; b->attr[k] = (uint8_t)k; b->pal[k][0] = BLACK;
        for (int c = 1; c < 4; ++c) {
            int at = BLACK;
            for (int j = 0; j < 64; ++j) if (count[j] > count[at]) at = j;
            b->pal[k][c] = (uint8_t)at; count[at] = 0;
        }
    }
}
static void fit_mm7(void)
{
    memset(&s_fit_mm7, 0, sizeof s_fit_mm7); memset(s_mm7_boss, 0, sizeof s_mm7_boss);
    for (int i = 0; i < 9; ++i) {
        uint8_t img[32][32];
        const int cell = i == 8 ? 4 : i + (i > 3);
        if (!compose7(cell, img)) return;
        s_mm7_boss[i].cell = (uint8_t)cell; s_mm7_boss[i].word = k_mm7_word[cell];
        common_colours(&s_mm7_boss[i], img);
    }
    fit_list(&s_fit_mm7, PAGE_MM7, s_mm7_boss, 9);
}
/* The fit for its look (mm6_sellook7.c) */
int mm6_select_fit7(int cell, int tile, uint8_t t[16])
{
    memcpy(t, s_fit_mm7.chr[cell][tile], 16);
    return s_fit_mm7.block_pal[cell][tile / 8 * 2 + tile % 4 / 2];
}
int mm6_select_fit7_colours(uint8_t pal[32])
{
    for (int i = 0; i < 4; ++i) { bg_pal(&s_fit_mm7, i, pal + 4 * i); pal[16 + 4 * i] = BLACK; spr_pal(&s_fit_mm7, i, pal + 17 + 4 * i); }
    return s_fit_mm7.ok;
}
const uint8_t *mm6_select_fit7_sprite(int i, int *cell, uint8_t *tile, uint8_t *pal, uint8_t *x, uint8_t *y)
{
    if (!s_fit_mm7.ok || i < 0 || i >= s_fit_mm7.sprites) return NULL;
    const Sprite *s = &s_fit_mm7.sprite[i];
    *cell = s->cell; *tile = s->tile; *pal = s->pal; *x = s->x; *y = s->y;
    return s->pattern;
}
static Mm6SelBoss s_spec_boss[MM6X_SPEC10_STAGES + 1];            /* Fake Man, then MM10's that are there */
static int s_spec_n;
/* The special stages' page: MM10's three, each quarter with its own commonest colours, and Fake Man, coloured, or grey till he is open */
static void fit_spec(void)
{
    static const char *const word[] = {"ENKER", "PUNK", "BALLADE"};
    static const uint8_t pal[2][4][4] = {{{0x0F, 0x0F, 0x21, 0x11}, {0x0F, 0x0F, 0x20, 0x28}, {0x0F, 0x20, 0x21, 0x11}, {0x0F, 0x20, 0x28, 0x11}},
                                         {{0x0F, 0x20, 0x10, 0x00}, {0x0F, 0x20, 0x10, 0x00}, {0x0F, 0x20, 0x10, 0x00}, {0x0F, 0x20, 0x10, 0x00}}};
    memset(s_fit_spec, 0, sizeof s_fit_spec); memset(s_spec_boss, 0, sizeof s_spec_boss);
    s_spec_boss[0] = (Mm6SelBoss){.word = "FAKE", .cell = FAKE_CELL, .attr = {0, 1, 2, 3}};
    s_spec_n = 1;
    for (int i = 0; i < MM6X_SPEC10_STAGES; ++i) {
        if (!mm6_en10x_portrait(i, s_dlc10_img[i])) continue;
        Mm6SelBoss *b = &s_spec_boss[s_spec_n++];
        b->word = word[i]; b->cell = (uint8_t)i;
        common_colours(b, s_dlc10_img[i]);
    }
    const int have = mm6_en9x_fake_portrait(s_fake_img);
    if (s_spec_n > 1) fit_list(&s_fit_spec[0], PAGE_SPEC, s_spec_boss + 1, s_spec_n - 1);
    for (int f = 1; f < 3 && have; ++f) {
        if (f == 2)
            for (int i = 0; i < 32 * 32; ++i) {               /* grey: white, the light colours, the dark blue */
                uint8_t *c = &s_fake_img[i / 32][i % 32];
                *c = *c == BLACK || *c == 0x20 ? *c : (*c >> 4) >= 2 ? 0x10 : 0x00;
            }
        memcpy(s_spec_boss[0].pal, pal[f - 1], sizeof s_spec_boss[0].pal);
        fit_list(&s_fit_spec[f], PAGE_SPEC, s_spec_boss, s_spec_n);
    }
}
/* [EN] the portraits in their own colours, for the ENDLESS page: by game and cell (0x40: not there) */
static uint8_t s_face[11][9][32][32], s_face_in[11][9];
static void face_keep(int page, int cell, const uint8_t img[32][32])
{
    const int g = page == PAGE_MM7 ? 7 : page == PAGE_MM9 ? 9 : page == PAGE_MM10 ? 10 : page >= 1 && page <= 6 ? page : 0;
    if (!g || cell == 4) return;
    uint8_t (*f)[32] = s_face[g][cell];
    memcpy(f, img, 32 * 32);
    s_face_in[g][cell] = 1;
    if (g != 1) return;
    const uint8_t back = f[0][0];                          /* MM1's stand before a green wall: only they are wanted */
    for (int i = 0; i < 32; ++i) { if (f[0][i] == back) f[0][i] = 0x40; if (f[31][i] == back) f[31][i] = 0x40; if (f[i][0] == back) f[i][0] = 0x40; if (f[i][31] == back) f[i][31] = 0x40; }
    for (int again = 1; again;) {
        again = 0;
        for (int y = 1; y < 31; ++y)
            for (int x = 1; x < 31; ++x)
                if (f[y][x] == back && (f[y - 1][x] == 0x40 || f[y + 1][x] == 0x40 || f[y][x - 1] == 0x40 || f[y][x + 1] == 0x40)) { f[y][x] = 0x40; again = 1; }
    }
    for (int y = 0; y < 32; ++y) for (int x = 0; x < 32; ++x) if (f[y][x] == 0x40) f[y][x] = BLACK;
}
static void face_mm6(void)                                 /* MM6's own: its tiles, with the colours its select has them in, and the skin */
{
    static const struct { uint8_t cell, x, y, tile, flip; } k_skin[] = {     /* as its select's sprites lie */
        {0, 4, 24, 0, 0}, {0, 24, 24, 1, 0}, {1, 5, 0, 2, 0}, {1, 18, 0, 3, 0}, {1, 5, 8, 4, 0}, {1, 18, 8, 5, 0}, {1, 8, 17, 6, 0}, {1,
        16, 17, 6, 1}, {2, 14, 8, 7, 0}, {2, 6, 16, 8, 0}, {2, 14, 16, 9, 0}, {3, 10, 16, 10, 0}, {3, 18, 16, 11, 0}, {3, 10, 24, 12,
        0}, {3, 18, 24, 13, 0}, {5, 5, 8, 14, 0}, {5, 13, 8, 15, 0}, {5, 5, 16, 16, 0}, {5, 13, 16, 17, 0}, {5, 5, 24, 18, 0}, {5, 13,
        24, 19, 0}, {6, 0, 0, 20, 0}, {6, 12, 0, 21, 0}, {6, 24, 0, 20, 1}, {6, 4, 8, 22, 0}, {6, 12, 8, 23, 0}, {6, 20, 8, 22, 1}, {6,
        8, 16, 24, 0}, {6, 16, 16, 24, 1}, {6, 8, 24, 25, 0}, {6, 16, 24, 25, 1}, {7, 0, 8, 26, 0}, {7, 8, 8, 27, 0}, {7, 16, 8, 28, 0},
        {7, 0, 16, 29, 0}, {7, 8, 16, 30, 0}, {7, 16, 16, 31, 0}, {7, 5, 24, 32, 0}, {7, 13, 24, 33, 0}, {8, 4, 16, 34, 0}, {8, 12, 16,
        35, 0}, {8, 8, 24, 36, 0}};
    static const uint8_t k_hue[4] = {0, 0x27, 0x37, 0x26};
    static uint8_t img[32][32];
    if (!s_have_mm6_tiles || !S.saved) return;
    for (int c = 0; c < 9; ++c) {
        if (c == 4 || s_face_in[6][c]) continue;
        for (int y = 0; y < 32; ++y)
            for (int x = 0; x < 32; ++x) {
                const int col = 4 + c % 3 * 10 + x / 8, row = 4 + c / 3 * 8 + y / 8;
                const uint8_t *t = s_mm6_tiles + 16 * (k_cell_tile[c] - 0x80 + y / 8 * 16 + x / 8) + (y & 7);
                const int v = (t[0] >> (7 - (x & 7)) & 1) | (t[8] >> (7 - (x & 7)) & 1) << 1;
                const int pal = S.nametable[0x3C0 + row / 4 * 8 + col / 4] >> ((row & 2) * 2 + (col & 2)) & 3;
                img[y][x] = v ? norm(S.palette[pal * 4 + v]) : BLACK;
            }
        for (int i = (int)(sizeof k_skin / sizeof k_skin[0]) - 1; i >= 0; --i)
            for (int d = 0; k_skin[i].cell == c && d < 64; ++d) {
                const uint8_t *t = s_mm6_skin + 16 * k_skin[i].tile + (d >> 3);
                const int b = k_skin[i].flip ? d & 7 : 7 - (d & 7), v = (t[0] >> b & 1) | (t[8] >> b & 1) << 1, y = k_skin[i].y + (d >> 3), x = k_skin[i].x + (d & 7);
                if (v && x < 32 && y < 32) img[y][x] = k_hue[v];
            }
        face_keep(6, c, img);
    }
}
static const uint8_t *face_of(int g, int cell) { return g >= 1 && g <= 10 && s_face_in[g][cell] ? s_face[g][cell][0] : NULL; }
static void fit_list(Page *p, int game, const Mm6SelBoss *list, int nlist)
{
    static uint8_t img[9][32][32], bg[9][32][32];
    static Hist hist[9][4];
    uint8_t cand[64][3]; int ncand = 0;
    memset(hist, 0, sizeof hist);
    for (int i = 0; i < nlist; ++i) {
        const Mm6SelBoss *b = &list[i];
        int c = b->cell; p->present[c] = 1;
        compose(game, b, img[c]);
        face_keep(game, c, img[c]);
        for (int k = 0; k < 4; ++k) {
            Hist *h = &hist[c][k];
            for (int y = (k / 2) * 16; y < (k / 2) * 16 + 16; ++y)
                for (int x = (k % 2) * 16; x < (k % 2) * 16 + 16; ++x) {
                    int j = 0; while (j < h->n && h->color[j] != img[c][y][x]) ++j;
                    if (j == h->n) h->color[h->n++] = img[c][y][x];
                    h->count[j]++;
                }
            uint8_t t[3]; for (int j = 0; j < 3; ++j) t[j] = norm(b->pal[b->attr[k] & 3][j + 1]);
            int dup = 0; for (int j = 0; j < ncand && !dup; ++j) dup = !memcmp(cand[j], t, 3);
            if (!dup && ncand < 64) memcpy(cand[ncand++], t, 3);
        }
    }
    while (ncand < 3) memcpy(cand[ncand++], k_bg0, 3);
    /* BG palettes 1-3: best three of the game's own, then refine color by color. */
    long best = -1; uint8_t keep[3][3];
    for (int a = 0; a < ncand; ++a) for (int b = a + 1; b < ncand; ++b) for (int c = b + 1; c < ncand; ++c) {
        memcpy(p->bg[0], cand[a], 3); memcpy(p->bg[1], cand[b], 3); memcpy(p->bg[2], cand[c], 3);
        long e = page_bg_err(p, hist);
        if (best < 0 || e < best) { best = e; memcpy(keep, p->bg, sizeof keep); }
    }
    memcpy(p->bg, keep, sizeof keep);
    int ncol; const uint8_t *colors = valid_colors(&ncol);
    for (int pass = 0, improved = 1; pass < 3 && improved; ++pass) {
        improved = 0;
        for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) for (int k = 0; k < ncol; ++k) {
            uint8_t old = p->bg[i][j]; if (colors[k] == old) continue;
            p->bg[i][j] = colors[k];
            long e = page_bg_err(p, hist);
            if (e < best) { best = e; improved = 1; } else p->bg[i][j] = old;
        }
    }
    /* Block palettes and the BG picture. */
    for (int c = 0; c < 9; ++c) if (p->present[c]) {
        for (int k = 0; k < 4; ++k) {
            long be = -1;
            for (int i = 0; i < 4; ++i) { uint8_t pal[4]; bg_pal(p, i, pal); long e = hist_err(&hist[c][k], pal); if (be < 0 || e < be) { be = e; p->block_pal[c][k] = (uint8_t)i; } }
        }
        for (int y = 0; y < 32; ++y) for (int x = 0; x < 32; ++x) {
            uint8_t pal[4]; bg_pal(p, p->block_pal[c][(y / 16) * 2 + x / 16], pal);
            int v = nearest(img[c][y][x], pal, 4, NULL);
            bg[c][y][x] = pal[v];
            uint8_t *t = p->chr[c][(y / 8) * 4 + x / 8];
            if (v & 1) t[y & 7] |= (uint8_t)(0x80 >> (x & 7));
            if (v & 2) t[8 + (y & 7)] |= (uint8_t)(0x80 >> (x & 7));
        }
    }
    /* Sprite palette 3: the colors the overlay needs most. */
    p->s3[0] = p->s3[1] = p->s3[2] = 0x30;
    long cur = 0;
    #define OVERLAY_GAIN(total) do { total = 0; \
        for (int c = 0; c < 9; ++c) if (p->present[c]) for (int ty = 0; ty < 4; ++ty) for (int tx = 0; tx < 4; ++tx) { \
            long m = 0; for (int i = 0; i < 4; ++i) { uint8_t sp[3]; spr_pal(p, i, sp); long v = sprite_gain(img, bg, c, tx, ty, sp); if (v > m) m = v; } \
            total += m; } } while (0)
    OVERLAY_GAIN(cur);
    for (int pass = 0, improved = 1; pass < 3 && improved; ++pass) {
        improved = 0;
        for (int j = 0; j < 3; ++j) for (int k = 0; k < ncol; ++k) {
            uint8_t old = p->s3[j]; if (colors[k] == old) continue;
            p->s3[j] = colors[k];
            long t; OVERLAY_GAIN(t);
            if (t > cur) { cur = t; improved = 1; } else p->s3[j] = old;
        }
    }
    #undef OVERLAY_GAIN
    /* Overlay sprites by gain, within the per-line budget. */
    static Choice ch[9 * 16]; int nch = 0;
    for (int c = 0; c < 9; ++c) if (p->present[c]) for (int ty = 0; ty < 4; ++ty) for (int tx = 0; tx < 4; ++tx) {
        long m = 0; int mi = 0;
        for (int i = 0; i < 4; ++i) { uint8_t sp[3]; spr_pal(p, i, sp); long v = sprite_gain(img, bg, c, tx, ty, sp); if (v > m) { m = v; mi = i; } }
        if (m > 0) ch[nch++] = (Choice){c, tx, ty, mi, m};
    }
    qsort(ch, (size_t)nch, sizeof *ch, choice_cmp);
    uint8_t line[240] = {0};
    for (int y = 0; y < 32 && game != PAGE_MM7; ++y) line[96 + y] = k_sel_face_lines[y];   /* (MM7's page has no face there) */
    for (int i = 0; i < nch && p->sprites < MAX_SPRITES; ++i) {
        int y0 = 32 + (ch[i].cell / 3) * 64 + ch[i].ty * 8, x0 = 32 + (ch[i].cell % 3) * 80 + ch[i].tx * 8, fits = 1;
        for (int y = y0; y < y0 + 8; ++y) if (line[y] + CURSOR_PER_LINE >= 8) fits = 0;
        if (!fits) continue;
        for (int y = y0; y < y0 + 8; ++y) line[y]++;
        Sprite *s = &p->sprite[p->sprites];
        memset(s, 0, sizeof *s);
        s->x = (uint8_t)x0; s->y = (uint8_t)y0; s->pal = (uint8_t)ch[i].pal; s->cell = (uint8_t)ch[i].cell; s->tile = (uint8_t)(SPRITE_TILE0 + p->sprites);
        uint8_t sp[3]; spr_pal(p, ch[i].pal, sp);
        for (int r = 0; r < 8; ++r) for (int c = 0; c < 8; ++c) {
            uint8_t a = img[ch[i].cell][ch[i].ty * 8 + r][ch[i].tx * 8 + c], b = bg[ch[i].cell][ch[i].ty * 8 + r][ch[i].tx * 8 + c];
            int e1, v = nearest(a, sp, 3, &e1) + 1;
            if (a == b || e1 >= s_dist[a][b]) continue;
            if (v & 1) s->pattern[r] |= (uint8_t)(0x80 >> c);
            if (v & 2) s->pattern[8 + r] |= (uint8_t)(0x80 >> c);
        }
        p->sprites++;
    }
    p->ok = 1;
}

/* ---- ROMs ------------------------------------------------------------------ */
static uint32_t fnv(const uint8_t *d, size_t n) { uint32_t h = 2166136261u; while (n--) h = (h ^ *d++) * 16777619u; return h; }

static int which_game(const uint8_t *d, size_t n)       /* 1-5, 0 none of them */
{
    const uint32_t h = fnv(d, n);
    for (int g = 1; g <= GAMES; ++g) if (k_sel_games[g - 1].size == (uint32_t)n && k_sel_games[g - 1].fnv == h) return g;
    return mm6_crossover_is_mm4(d, n) ? 4 : 0;           /* (its other revision) */
}
int mm6_select_add_rom(const char *path, int game)
{
    size_t n;
    uint8_t *d = mm6_rom_read(path, &n, NULL);
    if (!d) return 0;
    int found = which_game(d, n);
    if (game && game != found) found = 0;
    if (!found) { free(d); if (game) fprintf(stderr, "[select] %s is not %s (USA)\n", path, game == 4 ? "Mega Man 4" : k_sel_games[game - 1].tag); return 0; }
    free(s_rom[found]); s_rom[found] = d; s_rom_size[found] = n; s_fitted = 0;
    return found;
}

/* a file as large as a NES game, whatever its name ends in (.nes, .rom, nothing) */
static int is_rom(const char *dir, const char *name)
{
    char path[4096];
    struct stat st;
    return snprintf(path, sizeof path, "%s/%s", dir, name) < (int)sizeof path && !stat(path, &st) && S_ISREG(st.st_mode) && st.st_size >= 0x20000 && st.st_size <= 0x100000;
}
/* the same comparison as the engine makes when it loads the cartridge: the program data and the board */
static int is_mm6(const uint8_t *d, size_t n)
{
    NesCartInfo c;
    return nes_cart_image(d, n, &c) && nes_cart_identity_compatible_region(&c, cyc_native_cart_hash, false) &&
           fnv(d + c.data_offset, c.prg_size) == cyc_native_prg_hash;
}
int mm6_select_identify(const char *path)
{
    size_t n;
    uint8_t *d = mm6_rom_read(path, &n, NULL);
    const int g = !d ? 0 : is_mm6(d, n) ? 6 : which_game(d, n);
    free(d);
    return g;
}
void mm6_select_scan_dir(const char *dir, Mm6RomPaths out)
{
    memset(out, 0, sizeof(Mm6RomPaths));
    DIR *d = opendir(dir);
    if (!d) return;
    struct dirent *e;
    while ((e = readdir(d))) {
        char path[sizeof out[0]];
        if (!is_rom(dir, e->d_name) || snprintf(path, sizeof path, "%s/%s", dir, e->d_name) >= (int)sizeof path) continue;
        const int g = mm6_select_identify(path);
        if (g && (!out[g][0] || strcmp(path, out[g]) < 0)) memcpy(out[g], path, sizeof path);   /* two copies: always the same one */
    }
    closedir(d);
}

/* the releases that cannot be used, by game: "European" */
void mm6_select_scan_other(const char *dir, const char *out[6])
{
    for (int i = 0; i < 6; ++i) out[i] = NULL;
    DIR *d = opendir(dir);
    if (!d) return;
    struct dirent *e;
    while ((e = readdir(d))) {
        char path[4096];
        Mm6RomFact is;
        size_t n;
        if (!is_rom(dir, e->d_name) || snprintf(path, sizeof path, "%s/%s", dir, e->d_name) >= (int)sizeof path) continue;
        free(mm6_rom_read(path, &n, &is));
        if (is.kind == MM6_ROM_OTHER) out[is.game - 1] = is.label;
    }
    closedir(d);
}
/* the Japanese games in it, for OPTIONS' LANGUAGE (mm6_lang.c) */
unsigned mm6_select_scan_rockman(const char *dir)
{
    DIR *d = opendir(dir);
    unsigned there = 0;
    if (!d) return 0;
    struct dirent *e;
    while ((e = readdir(d))) {
        char path[1100];
        if (is_rom(dir, e->d_name) && snprintf(path, sizeof path, "%s/%s", dir, e->d_name) < (int)sizeof path) { const int g = mm6_lang_set_rom(path); if (g) there |= 1u << (g - 1); }
    }
    closedir(d);
    return there;
}
int mm6_select_add_dir(const char *dir)
{
    DIR *d = opendir(dir);
    if (!d) return 0;
    struct dirent *e; int any = 0;
    while ((e = readdir(d))) {
        if (!is_rom(dir, e->d_name)) continue;
        char path[4096]; snprintf(path, sizeof path, "%s/%s", dir, e->d_name);
        int g = mm6_select_add_rom(path, 0);
        if (g == 2 && !mm6_crossover_has_mm2()) mm6_crossover_set_mm2_rom(path);
        if (g == 3 && !mm6_crossover_has_mm3()) mm6_crossover_set_mm3_rom(path);
        if (g == 4 && !mm6_crossover_has_mm4()) mm6_crossover_set_mm4_rom(path);
        if (g == 5 && !mm6_crossover_has_mm5()) mm6_crossover_set_mm5_rom(path);
        if (g == 1 && !mm6_crossover_has_mm1()) mm6_crossover_set_mm1_rom(path);
        any |= g != 0;
    }
    closedir(d);
    return 1;
}

/* ---- drawing -------------------------------------------------------------- */
static uint8_t font(char c)
{
    if (mm6_sellook_up()) { const uint8_t t = mm6_sellook_font(c >= 'a' && c <= 'z' ? (char)(c - 32) : c); return t ? t : mm6_sellook_font(' '); }   /* [SL] the look's letters */
    if (c >= 'A' && c <= 'Z') return (uint8_t)(0x2B + c - 'A');
    if (c >= '0' && c <= '9') return (uint8_t)(0x20 + c - '0');
    return c == '.' ? 0x2A : 0x10;
}
static void nt_write(int row, int col, const uint8_t *bytes, int n) { cyc_mod_ciram_upload((size_t)(row * 32 + col), bytes, (size_t)n); mm6_words_wipe(row * 32 + col, n); }
static void nt_text(int row, int col0, int col1, int centre, const char *text)
{
    text = mm6_tr(text);
    uint8_t line[64]; int n = col1 - col0 + 1, len = mm6_lang_cells(text, 0);
    for (int i = 0; i < n; ++i) line[i] = font(' ');
    int start = centre - len / 2 - col0;
    if (start + len > n) start = n - len;
    if (start < 0) start = 0;
    nt_write(row, col0, line, n);
    const unsigned table = cyc_mod_peek(0xFC) & 0x10 ? 0x1000u : 0u;
    if (n > start) mm6_words_put(row * 32 + col0 + start, text, n - start, font(' '), mm6_lang_spanish() || len < (int)strlen(text) ? mm6_words_ink_at(table, font('A'), font(' ')) : 0, font, line + start);
    cyc_mod_ciram_upload((size_t)(row * 32 + col0), line, (size_t)n);
}
/* [MM9] The page's eight portraits use 18 colours; three BG palettes cannot hold them (Magma Man's red came out
 * brown). So the picture that is presented gets them in their own colours (mm6_view.c's compositor): presentation
 * only, the NES screen below keeps the fitted ones. A portrait is painted while exactly its fitted tiles are on the
 * screen, at the level of MM6's fade, read off the frame's white ($20 - level, as 3E:CA3D fades). */
void mm6_view_overlay_select(int on);
/* [TURN] A page turned by the player, or the version menu opened or closed over it. The cursor's code (on_input) runs while
 * the picture is already being drawn, some 32 lines down: tiles and map written there showed one garbled frame, the new page's
 * in the old one's colours. So the page is drawn as ever, then its picture memory is taken out again and kept here, and goes
 * in at the next NMI (3E:C02E) with its sprites and colours. In between is a frame's end, where states are saved: a record of
 * its own, empty but for that moment. */
enum { TURN_CHR = 0x2000, TURN_NT = 0x800 };
static struct {
    uint8_t magic[4], on, was, menu;                    /* kept; the page still on screen, with the menu over it, */
    uint8_t spot;  int16_t x, y;                        /* whether a look, and where its centre is */
    uint8_t mem[TURN_CHR + TURN_NT];                    /* the other page's: the old one's while the new one is drawn */
} s_turn;
static int turn_swap(void)                              /* picture memory <-> the kept one */
{
    size_t len; const uint8_t *ci = cyc_ppu_ciram(&len);
    static uint8_t nt[TURN_NT];
    if (!ci || len < TURN_NT) return 0;
    for (unsigned a = 0; a < TURN_CHR; ++a) {
        const uint8_t v = cyc_render_chr((uint16_t)a);
        if (v != s_turn.mem[a]) { cyc_mod_chr_poke((uint16_t)a, s_turn.mem[a]); s_turn.mem[a] = v; }
    }
    memcpy(nt, ci, TURN_NT);
    cyc_mod_ciram_upload(0, s_turn.mem + TURN_CHR, TURN_NT);
    memcpy(s_turn.mem + TURN_CHR, nt, TURN_NT);
    mm6_words_swap();
    return 1;
}
static int turn_begin(void)                             /* before the new page is drawn */
{
    size_t len; const uint8_t *ci = cyc_ppu_ciram(&len);
    int x = 0, y = 0;
    if (s_turn.on || !ci || len < TURN_NT) return 0;
    for (unsigned a = 0; a < TURN_CHR; ++a) s_turn.mem[a] = cyc_render_chr((uint16_t)a);
    memcpy(s_turn.mem + TURN_CHR, ci, TURN_NT);
    mm6_words_keep();
    s_turn.was = S.page; s_turn.menu = S.menu;
    s_turn.spot = (uint8_t)mm6_sellook_icon_spot(&x, &y);
    s_turn.x = (int16_t)x; s_turn.y = (int16_t)y;
    return 1;
}
static int page_seen(void) { return s_turn.on ? s_turn.was : S.page; }   /* the page in the picture */
static int menu_seen(void) { return s_turn.on ? s_turn.menu : S.menu; }
static int portrait_on(int i)
{
    const int cell = k_mm9_boss[i].cell;
    if (!s_fit_mm9.ok) return 0;
    for (int t = 0; t < 16; ++t) {
        const int id = k_cell_tile[cell] + t / 4 * 16 + t % 4;
        const unsigned at = 0x2000u + (unsigned)((4 + cell / 3 * 8 + t / 4) * 32 + 4 + cell % 3 * 10 + t % 4);
        if (cyc_render_nametable((uint16_t)at) != id) return 0;
        for (int b = 0; b < 16; ++b) if (cyc_render_chr((uint16_t)(id * 16 + b)) != s_fit_mm9.chr[cell][t][b]) return 0;
    }
    return 1;
}
static int centre_open(int page);
/* [PM] The centre cell shows the Mega Man icon (MM6's page: always) */
static int face_shown(int page) { return page && (page == PAGE_MM6 || !centre_open(page)); }
/* [SL] the centre cells painted over a look: MM1's page who plays, standing (user, 2026-12-23); MM9's and MM10's their own faces of
 * Proto Man, Bass and the helmetless Mega Man. The others (user, 2027-01-02): who plays as well, until the page's castle is open (MM6's: until
 * Mr. X's icon is there; the SPECIAL page's room is no castle: always). Mega Man is the game's own picture of him where it has one */
static int whose_page(int page) { return page == PAGE_MM6 || page == PAGE_SPEC || (((page >= 2 && page <= 5) || page == PAGE_MM7) && !centre_open(page)); }
static int centre_page(int page) { return page == PAGE_MM9 || page == PAGE_MM10 || page == PAGE_END || page == PAGE_MEGA || (page == 1 && face_shown(1)) || whose_page(page); }
/* [ES] MM6's own centre cell is on screen (its 16 tile ids in the nametable, as portrait_on does): the sign is never painted over a
 * stage, whatever S.page says */
static const uint8_t k_centre[16] = {0x4C, 0x4D, 0x4E, 0x4F, 0x5C, 0x5D, 0x5E, 0x5F, 0x6C, 0x6D, 0x6E, 0x6F, 0x7C, 0x00, 0x00, 0x7F};
static int centre_on_screen(void)
{
    for (int t = 0; t < 16; ++t)
        if (cyc_render_nametable((uint16_t)(0x2000u + (unsigned)((12 + t / 4) * 32 + 14 + t % 4))) != k_centre[t]) return 0;
    return 1;
}
static int icon_on_screen(void)                    /* ... or Mr. X's icon, which MM6 puts there with its eight beaten (mm6_select_icon) */
{
    for (int t = 0; t < 16; ++t)
        if (cyc_render_nametable((uint16_t)(0x2000u + (unsigned)((12 + t / 4) * 32 + 14 + t % 4))) != 0x48 + t / 4 * 16 + t % 4) return 0;
    return 1;
}
static uint8_t nes_of(uint32_t c)
{
    int best = 0x0F;
    long e = -1;
    for (int k = 0; k < 0x3D; ++k) {
        if ((k & 15) > 0x0C && k != 0x0F) continue;
        const uint32_t n = k == 0x0F ? 0 : mm6_select_nes_rgb(k);
        const long r = (long)(c >> 16 & 255) - (long)(n >> 16 & 255), g = (long)(c >> 8 & 255) - (long)(n >> 8 & 255), b = (long)(c & 255) - (long)(n & 255);
        if (e < 0 || 3 * r * r + 5 * g * g + 2 * b * b < e) { e = 3 * r * r + 5 * g * g + 2 * b * b; best = k; }
    }
    return (uint8_t)best;
}
/* px as mm6_scene1_megaman: MM1's Mega Man, or Proto Man / Bass facing the same way, centred, on the box's floor as the bosses stand */
static int standing(uint8_t px[32 * 32])
{
    static uint8_t color[16];
    static int color_of;
    const uint8_t *pic;
    int w, h, stride, foot = 0, x0 = 64, x1 = -1, y1 = 0;
    if (!mm6_scene1_megaman(px, cyc_ring_frame)) return 0;
    const int who = mm6_char_who();
    for (int i = 0; i < 32 * 32; ++i) if (px[i] != 0xFF) foot = i / 32;
    memmove(px + 32 * (31 - foot), px, (size_t)(32 * (foot + 1)));
    memset(px, 0xFF, (size_t)(32 * (31 - foot)));
    if (who == MM6_CHAR_MEGA) return 1;
    if (who == MM6_CHAR_ZERO) {                             /* [ZERO] */
        Mm6ZeroPic p;
        if (!mm6_zero_picture(mm6_zero_stand_pose(), &p)) return 1;
        pic = p.px; w = stride = p.w; h = p.h;
    } else if (who == MM6_CHAR_BASS) { pic = mm6_bass_picture(0); w = h = stride = MM6_BASS_W; }
    else {
        const CycProtoAtlas *at = mm6_proto_atlas();
        if (!at) return 1;
        const CycProtoPose *p = &at->poses[CYC_PROTO_IDLE0 + ((cyc_ring_frame >> 3) & 3)];   /* (as he stands in a stage) */
        pic = p->pixels; w = p->width; h = p->height; stride = 32;
    }
    if (!pic) return 1;
    if (color_of != who) {
        color_of = who;
        for (int i = 1; i < 16; ++i) color[i] = who == MM6_CHAR_ZERO ? nes_of(mm6_zero_color(i, NULL)) : who == MM6_CHAR_BASS ? nes_of(mm6_bass_color(i)) : i <= 6 ? nes_of(mm6_proto_atlas()->colors[i - 1]) : 0x0F;
    }
    for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) if (pic[y * stride + x]) { if (x < x0) x0 = x; if (x > x1) x1 = x; y1 = y; }
    memset(px, 0xFF, 32 * 32);
    for (int y = 0; y <= y1; ++y)
        for (int x = x0; x <= x1; ++x) {
            const int c = pic[y * stride + x], X = 16 - (x1 - x0 + 1) / 2 + x - x0, Y = 31 - y1 + y;
            if (c && X >= 0 && X < 32 && Y >= 0) px[Y * 32 + X] = color[c & 15];
        }
    return 1;
}
static int centre_px(uint8_t px[32 * 32])
{
    const int page = page_seen(), six = page == PAGE_MM6 || page == PAGE_SPEC;       /* (MM6's own screen: no look) */
    if (menu_seen() || mm6_shop_is_open()) return 0;
    if (six ? !centre_on_screen() : !(s_turn.on ? s_turn.spot : mm6_sellook_up())) return 0;
    if (whose_page(page)) return ((six || page == 3 || page == 5) && mm6_char_who() == MM6_CHAR_MEGA && !mm6_shop_hair()) ? 0 : mm6_sellook10_who(px);
    return page == 1 && face_shown(1) ? standing(px) : 0;
}
static int icon_spot(int *x, int *y)
{
    if (page_seen() == PAGE_MM6 || page_seen() == PAGE_SPEC) { *x = 112; *y = 96; return 1; }
    if (!s_turn.on) return mm6_sellook_icon_spot(x, y);
    *x = s_turn.x; *y = s_turn.y;
    return s_turn.spot;
}
/* [MG] the page on the screen paints a widescreen picture's sides itself (mm6_view.c puts MM6's frame there else) */
int mm6_select_whole(void) { return (page_seen() == PAGE_MEGA || page_seen() == PAGE_END) && !menu_seen() && !mm6_shop_is_open() && (centre_on_screen() || icon_on_screen()); }
static int end_paint(uint32_t *out, int width, int origin, int level)   /* [EN] */
{
    if (!out) return 1;
    uint8_t list[MM6_ENDLESS_MAX];
    EndlessPage p;
    memset(&p, 0, sizeof p);
    p.t = (int)(cyc_ring_frame & 0xFFFF);                  /* (the picture only) */
    p.level = 4 - level;
    p.n = end_rows(list, &p.left);
    p.at = S.end_at < p.n ? S.end_at : 0;
    for (int i = 0; i < p.n; ++i) {
        const int g = list[i];
        EndlessRow *r = &p.row[i];
        r->game = g == MM6_ENDSUP ? 0 : g;
        r->open = end_open(g);
        r->last = -1;
        if (g == MM6_ENDSUP) { r->done = mm6_endsup_played(); r->of = mm6_endsup_total(); r->best = mm6_endsup_best(); r->last = mm6_endsup_last(); }
        else { r->best = g == 10 ? mm6_end10_best() : g == 9 ? mm6_end9_best() : mm6_endnes_best(g); r->last = (int32_t)(g == 10 ? mm6_end10_last() : g == 9 ? mm6_end9_last() : mm6_endnes_last(g)); }
    }
    static const uint8_t k_known[11] = {0, 0, 6, 1, 2, 7, 7, 8, 0, 8, 2};   /* Cut, Metal, Snake, Skull, Star, Knight, Shade, Splash, Sheep */
    face_mm6();
    for (int i = 0; i < p.n; ++i) p.row[i].face = face_of(p.row[i].game, k_known[p.row[i].game]);
    /* in the loop: who waits there, two at a time; Super Endless: from game to game */
    enum { SHOW = 100 };
    const int turn = p.t / SHOW, all = p.n && !p.row[p.at].game, games = p.n - (p.n && !p.row[p.n - 1].game);
    static const uint8_t k_cell[8] = {0, 5, 7, 2, 3, 8, 1, 6};
    p.fresh = p.t % SHOW;
    for (int side = 0; side < 2 && games; ++side) {
        const int g = p.row[all ? (turn * 2 + side) % games : p.at].game;
        for (int k = 0; k < 8 && !p.big[side]; ++k) p.big[side] = face_of(g, k_cell[(turn * 2 + side + (all ? turn / games * 3 : 0) + k * 2) % 8]);
    }
    mm6_endless_art_page(out, width, origin, &p);
    return 1;
}
typedef struct { uint32_t *out; int width, origin; } Paint;
static void paint_dot(void *ctx, int x, int y, uint32_t c) { const Paint *p = ctx; if (p->origin + x >= 0 && p->origin + x < p->width) p->out[y * p->width + p->origin + x] = c; }
int mm6_sellook9_paint(uint32_t *out, int width, int origin, int centre), mm6_sellook10_paint(uint32_t *out, int width, int origin, int centre);   /* mm6_sellook9.c */
int mm6_select_paint(uint32_t *out, int width, int origin)
{
    int any = 0, k_, c_, t_;
    if (mm6_shop_people(&k_, &c_, &t_)) {          /* [BASS] his shop: Reggae and he, in their own colours */
        Paint p = {out, width, origin};
        any = 1;
        if (out) mm6_bass_shop(paint_dot, &p);
    }
    if (mm6_shop_zero()) {                         /* [ZERO] the customer */
        Paint p = {out, width, origin};
        any = 1;
        if (out) mm6_zero_shop(paint_dot, &p);
    }
    if (mm6_shop_faces(NULL, NULL)) {
        Paint p = {out, width, origin};
        any = 1;
        if (out) mm6_shop_faces(paint_dot, &p);
    }
    if (mm6_shop_shade(NULL, 0, 0)) {
        any = 1;
        if (out) mm6_shop_shade(out, width, origin);
    }
    const int white = cyc_render_palette(1);
    const int level = (s_turn.on ? s_turn.spot : mm6_sellook_up()) ? mm6_sellook_level() : white == 0x20 ? 4 : white == 0x10 ? 2 : white == 0x00 ? 1 : 0;   /* of 4 */
    uint8_t px[32 * 32];
    int lx, ly;
    if (centre_px(px) && icon_spot(&lx, &ly)) {
        const int dark = (4 - level) * 0x10;                     /* MM6's fade: $10 a step */
        any = 1;
        for (int i = 0; out && i < 32 * 32; ++i) {
            const int x = origin + lx + i % 32, y = ly + i / 32;
            if (px[i] == 0xFF || x < 0 || x >= width) continue;
            out[y * width + x] = cyc_render_color_value(px[i] < dark ? 0x0F : (uint8_t)(px[i] - dark));
        }
    }
    if (mm6_select_whole()) any |= page_seen() == PAGE_END ? end_paint(out, width, origin, level) : mm6_megal_page_paint(out, width, origin, level);   /* [EN] [MG] */
    if ((page_seen() == PAGE_MM9 || page_seen() == PAGE_MM10) && (s_turn.on ? s_turn.spot : mm6_sellook_up()) && !mm6_shop_is_open())
        any |= (page_seen() == PAGE_MM9 ? mm6_sellook9_paint : mm6_sellook10_paint)(out, width, origin, !menu_seen());   /* their portraits and their centre */
    for (int i = 0; i < 8; ++i) {
        if (!portrait_on(i)) continue;
        any = 1;
        if (!out) break;
        const int x0 = origin + 32 + k_mm9_boss[i].cell % 3 * 80, y0 = 32 + k_mm9_boss[i].cell / 3 * 64;
        const uint8_t *pal = s_mm9_set + 20 + be16(s_mm9_set + 4) * 8u + 32 * k_mm9_boss[i].pal;
        for (int y = 0; y < 32; ++y)
            for (int x = 0; x < 32; ++x) {
                const uint8_t *row = s_mm9_set + s_mm9_boss[i].tiles[(y / 8) * 4 + x / 8] + 4 * (y & 7);
                const int v = row[(x & 7) / 2] >> (x & 1 ? 4 : 0) & 15;
                const unsigned c = v ? be16(pal + 2 * v) : 0;
                const uint32_t r = (c >> 11) * 255 / 31 * (unsigned)level / 4, g = (c >> 6 & 31) * 255 / 31 * (unsigned)level / 4, b = (c >> 1 & 31) * 255 / 31 * (unsigned)level / 4;
                if (x0 + x >= 0 && x0 + x < width) out[(y0 + y) * width + x0 + x] = 0xFF000000u | r << 16 | g << 8 | b;
            }
    }
    return any;
}
static void title(int page)
{
    if (page == PAGE_SPEC) { nt_text(2, 8, 23, 16, "SPECIAL"); return; }
    if (page == PAGE_END) { nt_text(2, 8, 23, 16, "ENDLESS"); return; }   /* [EN] (likewise) */
    if (page == PAGE_MEGA) { nt_text(2, 8, 23, 16, "MEGALOPOLIS"); return; }   /* [MG] (its picture lies over it) */
    char t[16]; snprintf(t, sizeof t, "MEGA MAN %d", page);
    nt_text(2, 8, 23, 16, t);
}
static void set_block_palette(int cell, int k, int pal)
{
    size_t len; const uint8_t *ci = cyc_ppu_ciram(&len);
    int row = 4 + (cell / 3) * 8 + (k / 2) * 2, col = 4 + (cell % 3) * 10 + (k % 2) * 2;
    size_t at = 0x3C0 + (size_t)(row / 4) * 8 + (size_t)(col / 4);
    int shift = ((row % 4) / 2) * 4 + ((col % 4) / 2) * 2;
    if (!ci || at >= len) return;
    uint8_t v = (uint8_t)((ci[at] & ~(3 << shift)) | (pal << shift));
    cyc_mod_ciram_upload(at, &v, 1);
}

static void palettes(const uint8_t *colors32)
{
    for (int i = 0; i < 32; ++i) cyc_mod_poke((uint16_t)(0x360 + i), colors32[i]);
    cyc_mod_poke(0x46, (uint8_t)(cyc_mod_peek(0x46) + 1));
}

/* A beaten boss's cell, as MM6 marks its own: black portrait, Mega Man's
 * small face (MM6's sprite tiles $98/$97, sprite palettes 0 and 2) centred. */
static int beaten(int page, int cell)
{
    int k = cell_stage(page, cell);
    if (k < 0 || !mm6_crossover_stage_ready(k)) return 0;
    const char *qa = getenv("MM6_WPN_BEATEN");                 /* QA: [SL] the weapons' "beaten" mask (stage bits) shows here too */
    if (qa && k < 64 && !mm6x_is_mm9(k) && (strtoull(qa, NULL, 16) >> k & 1)) return 1;
    if (mm6x_is_wily10(k) || mm6x_is_wily7(k)) return 0;
    if (mm6x_is_spec10(k)) return mm6_bosses_special10() >> (k - MM6X_SPEC10_FIRST) & 1;
    if (mm6x_is_mm7(k)) return mm6_bosses_clears7() >> (k - MM6X_MM7_FIRST) & 1;   /* [MM7] */
    if (mm6x_is_mm10(k)) return mm6_bosses_clears10() >> (k - MM6X_MM10_FIRST) & 1;   /* [MM10] a beaten boss's bit (mm6_bosses.c sets it, weapon or not) */
    if (mm6x_is_spec9(k)) return mm6_bosses_special9();
    if (mm6x_is_end9(k) || mm6x_is_end10(k)) return 0;                             /* [E9] never beaten */
    return mm6x_is_mm9(k) ? mm6_bosses_beaten9() >> mm6x_mm9_stage(k) & 1 : (int)(mm6_bosses_beaten() >> k & 1);
}
static int shown(const Page *p, int page, int cell) { return p->ok && p->present[cell] && !beaten(page, cell); }

static const Page k_none;                                                   /* black cells: the special stages' page with none of them */
static const Page *spec_page(void)
{
    const Page *p = &s_fit_spec[fake_there() ? 1 + !fake_open() : 0];
    if (!p->ok) p = &s_fit_spec[0];               /* (no portrait of Fake Man) */
    return p->ok ? p : &k_none;
}
static int cleared_centre(int page)
{
    switch (page) {
    case 1: return mm6_wily1_cleared();
    case PAGE_MM2: return mm6_wily2_cleared();
    case 3: return mm6_wily3_cleared();
    case 4: return mm6_wily4_cleared();
    case 5: return mm6_wily5_cleared();
    case PAGE_MM9: return mm6_wily9_cleared();
    case PAGE_MM10: return mm6_wily10_cleared();
    case PAGE_MM7: return mm6_wily7_cleared();
    default: return 0;
    }
}
/* [SL] the page in its own game's look (mm6_sellook.c), or 0: MM6's frame (MM6's page, the room, no look) */
static int look_page(int page)
{
    if (page < 1 || (page > GAMES && page != PAGE_MM7 && page != PAGE_MM9 && page != PAGE_MM10) || page == PAGE_MM6) return mm6_sellook_draw(0, NULL, S.saved ? S.nametable : NULL, S.saved ? S.palette : NULL);
    SelState st;
    memset(&st, 0, sizeof st);
    st.page = page;
    const Mm6SelBoss *list = page == PAGE_MM7 ? s_mm7_boss : page == PAGE_MM9 ? s_mm9_boss : page == PAGE_MM10 ? s_mm10_boss : &k_sel_bosses[k_sel_games[page - 1].boss];
    const int nlist = page == PAGE_MM7 || page == PAGE_MM9 || page == PAGE_MM10 ? 8 : k_sel_games[page - 1].bosses;
    for (int cell = 0; cell < 9; ++cell) {
        st.name[cell] = "";
        for (int i = 0; i < nlist; ++i) if (list[i].word && list[i].cell == cell) st.name[cell] = list[i].word;
        if (cell == 4) continue;
        if (cell_stage(page, cell) >= 0 && (page == PAGE_MM7 || page == PAGE_MM10 || mm6_crossover_stage_ready(cell_stage(page, cell)))) st.present |= (uint16_t)(1u << cell);   /* [MM10] all eight (user 2026-12-21; only converted stages can be picked) */
        if (beaten(page, cell)) st.beaten |= (uint16_t)(1u << cell);
    }
    st.open = centre_open(page);
    st.cleared = cleared_centre(page);
    st.tier = page == 3 ? mm6_wily3_tier() : page == 5 ? mm6_wily5_reached() : 0;
    return mm6_sellook_draw(page, &st, S.saved ? S.nametable : NULL, S.saved ? S.palette : NULL);
}
static int icon_kept(void) { return S.saved && S.nametable[12 * 32 + 14] == 0x48; }   /* the copy of MM6's select has Mr. X's icon */
/* MM6's centre cell, for a page of ours: as the copy of its select has it, but without Mr. X's icon (MM6's eight beaten; attributes 0) */
static void centre_ids(void)
{
    static const uint8_t k_plain[2] = {0, 0};
    if (!S.saved) return;
    const int icon = icon_kept();
    cyc_mod_ciram_upload(0x3DB, icon ? k_plain : S.nametable + 0x3DB, 2);
    for (int r = 0; r < 4; ++r) nt_write(12 + r, 14, icon ? k_centre + 4 * r : S.nametable + (12 + r) * 32 + 14, 4);
}
static void names_mm6(void)                             /* its own page: the names under the portraits */
{
    uint8_t letter[256] = {0}, nt[0x3C0], mark[0x3C0];
    static uint16_t word[0x3C0];
    memset(word, 0, sizeof word);
    memcpy(nt, S.nametable, sizeof nt);
    for (int c = 'A'; c <= 'Z'; ++c) letter[font((char)c)] = (uint8_t)c;
    mm6_words_names(nt, 3, 30, letter, font(' '), word, mark);
    if (!memcmp(nt, S.nametable, sizeof nt)) return;
    cyc_mod_ciram_upload(0, nt, sizeof nt);
    const int ink = mm6_words_ink_at(cyc_mod_peek(0xFC) & 0x10 ? 0x1000u : 0u, font('A'), font(' '));
    for (int i = 0; i < 0x3C0; ++i) if (word[i]) mm6_words_letter(i, word[i], mark[i], nt[i], ink);
}
static void draw_page(int page)
{
    mm6_view_overlay_select(centre_page(page));   /* [MM9] [SL] */
    if (look_page(page)) {                                            /* [SL] */
        for (int i = 0; i < 8; ++i) cyc_mod_poke((uint16_t)(0x3A0 + 0x0F + i), 0);   /* MM6's overlays off */
        return;
    }
    if (page == PAGE_MM6) {
        if (S.saved) {
            cyc_mod_ciram_upload(0, S.nametable, sizeof S.nametable);
            mm6_words_wipe(0, 0x3C0);
            names_mm6();
            palettes(S.palette);
            for (int i = 0; i < 8; ++i) cyc_mod_poke((uint16_t)(0x3A0 + 0x0F + i), S.objects[i]);
        }
        if (s_have_mm6_tiles) for (int i = 0; i < 0x800; ++i) cyc_mod_chr_poke((uint16_t)(0x800 + i), s_mm6_tiles[i]);
        if (mm6_scene4_centre_draw) mm6_scene4_centre_draw(-1);   /* [C4] MM6's centre tiles back after the MM4 page */
        mm6_scene1_centre_draw(-1);                                /* [S1] (C1's) after the MM1 page */
        title(page);
        return;
    }
    const int doc = page == 3 && mm6_wily3_tier() >= 1 && s_fit_doc.ok;   /* [S3] MM3's Doc tier and after */
    const Page *p = page == PAGE_MEGA || page == PAGE_END ? &k_none : page == PAGE_MM7 ? &s_fit_mm7 : page == PAGE_SPEC ? spec_page() : page == PAGE_MM9 ? &s_fit_mm9 : page == PAGE_MM10 ? &s_fit_mm10 : doc ? &s_fit_doc : &s_fit[page];
    const Mm6SelBoss *list = page == PAGE_SPEC || page == PAGE_END || page == PAGE_MEGA ? s_spec_boss : page == PAGE_MM7 ? s_mm7_boss : page == PAGE_MM9 ? s_mm9_boss : page == PAGE_MM10 ? s_mm10_boss : &k_sel_bosses[k_sel_games[page - 1].boss];
    const int nlist = page == PAGE_SPEC ? s_spec_n : page == PAGE_END || page == PAGE_MEGA ? 0 : page == PAGE_MM7 || page == PAGE_MM9 || page == PAGE_MM10 ? 8 : k_sel_games[page - 1].bosses;
    for (int i = 0; i < 8; ++i) cyc_mod_poke((uint16_t)(0x3A0 + 0x0F + i), 0);   /* MM6's overlays off */
    uint8_t colors[32];
    for (int i = 0; i < 32; ++i) colors[i] = S.saved ? S.palette[i] : cyc_mod_peek((uint16_t)(0x360 + i));
    if (p->ok) {
        for (int i = 0; i < 3; ++i) memcpy(colors + 4 * (i + 1) + 1, p->bg[i], 3);
        memcpy(colors + 29, p->s3, 3);
    }
    palettes(colors);
    for (int cell = 0; cell < 9; ++cell) {
        if (cell == 4) {                     /* MM2's centre: Dr. Wily's castle once the 8 are beaten */
            if (page != 1 && page != 4) mm6_scene1_centre_draw(-1);   /* [S1] C1's MM1 box off (before C4's restore) */
            if (page != 5 && mm6_scene5_centre_draw) mm6_scene5_centre_draw(-1);   /* [S5] C5's picture off (C5 restores what it drew) */
            if (page != 4 && mm6_scene4_centre_draw) {   /* [C4] MM6's centre tiles and attributes back */
                mm6_scene4_centre_draw(-1);
                centre_ids();   /* [C1] (a picture may have moved its blanks) */
            }
            int on = page == PAGE_MM2 && mm6_wily2_unlocked();
            int t3 = page == 3 ? mm6_wily3_tier() : 0;            /* [S3] MM3: Break Man, then the castle */
            if (on) {
                nt_text(17, 11, 20, 16, "DR.WILY");
                nt_text(18, 11, 20, 16, mm6_wily2_cleared() ? "CLEAR" : "CASTLE");
            } else if (t3 >= 2) {
                nt_text(17, 11, 20, 16, t3 == 2 ? "BREAK" : "DR.WILY");
                nt_text(18, 11, 20, 16, t3 == 2 ? "MAN" : mm6_wily3_cleared() ? "CLEAR" : "CASTLE");
            } else if (page == 1 && mm6_wily1_unlocked()) {          /* [S1] MM1: the Wily box (C1 may draw it) */
                if (!mm6_scene1_centre_draw(mm6_wily1_cleared() ? 2 : 1)) {
                    nt_text(17, 11, 20, 16, "DR.WILY");
                    nt_text(18, 11, 20, 16, mm6_wily1_cleared() ? "CLEAR" : "CASTLE");
                } else if (S.saved) {        /* C1's picture, no caption */
                    nt_write(17, 11, S.nametable + 17 * 32 + 11, 10);
                    nt_write(18, 11, S.nametable + 18 * 32 + 11, 10);
                }
            } else if (page == 4 && mm6_wily4_unlocked()) {          /* [S4] MM4: Cossack's citadel (C4 may draw it) */
                if (!(mm6_scene4_centre_draw && mm6_scene4_centre_draw(mm6_wily4_cleared() ? 2 : 1))) {
                    nt_text(17, 11, 20, 16, "DR.COSSACK");
                    nt_text(18, 11, 20, 16, mm6_wily4_cleared() ? "CLEAR" : "CASTLE");
                } else if (S.saved) {        /* [C4] MM4's picture, no caption (as MM4) */
                    nt_write(17, 11, S.nametable + 17 * 32 + 11, 10);
                    nt_write(18, 11, S.nametable + 18 * 32 + 11, 10);
                }
            } else if (page == 5 && mm6_wily5_unlocked()) {          /* [S5] MM5: the castle (C5 may draw it) */
                if (!(mm6_scene5_centre_draw && mm6_scene5_centre_draw(mm6_wily5_cleared() ? 2 : 1))) {
                    nt_text(17, 11, 20, 16, mm6_wily5_cleared() || mm6_wily5_reached() >= 4 ? "DR.WILY" : "DARK MAN");
                    nt_text(18, 11, 20, 16, mm6_wily5_cleared() ? "CLEAR" : "CASTLE");
                } else if (S.saved) {        /* C5's picture, no caption */
                    nt_write(17, 11, S.nametable + 17 * 32 + 11, 10);
                    nt_write(18, 11, S.nametable + 18 * 32 + 11, 10);
                }
            } else if (page == PAGE_MM9 && mm6_wily9_unlocked()) {   /* [MM9] its castle */
                nt_text(17, 11, 20, 16, "DR.WILY");
                nt_text(18, 11, 20, 16, mm6_wily9_cleared() ? "CLEAR" : "CASTLE");
            } else if (page == PAGE_MM10 && mm6_wily10_unlocked()) { /* [MM10] its castle */
                nt_text(17, 11, 20, 16, "DR.WILY");
                nt_text(18, 11, 20, 16, mm6_wily10_cleared() ? "CLEAR" : "CASTLE");
            } else if (page == PAGE_MM7 && mm6_wily7_unlocked()) {   /* [MM7] its castle */
                nt_text(17, 11, 20, 16, "DR.WILY");
                nt_text(18, 11, 20, 16, mm6_wily7_cleared() ? "CLEAR" : "CASTLE");
            } else if (page == PAGE_SPEC) {                          /* [HUB] the room: progress */
                char t[16];
                if (mm6_hub_unlocked()) snprintf(t, sizeof t, mm6_tr("%d OF %d"), mm6_hub_won_count(), mm6_hub_total());
                nt_text(17, 11, 20, 16, mm6_hub_unlocked() ? t : "BOSS");
                nt_text(18, 11, 20, 16, mm6_hub_unlocked() && mm6_hub_cleared() ? "CLEAR" : "REMATCH");
            } else {
                if (page == 4 && mm6_scene4_centre_draw) mm6_scene4_centre_draw(0);   /* [C4] MM4's closed centre: its emblem */
                if (page == 5 && mm6_scene5_centre_draw) mm6_scene5_centre_draw(0);   /* [C5] MM5's closed centre: Mega Man's face */
                if (S.saved) {               /* MM6's own centre rows back */
                    nt_write(17, 11, S.nametable + 17 * 32 + 11, 10);
                    nt_write(18, 11, S.nametable + 18 * 32 + 11, 10);
                }
            }
            continue;
        }
        int row = 4 + (cell / 3) * 8, col = 4 + (cell % 3) * 10;
        for (int ty = 0; ty < 4; ++ty) {
            uint8_t ids[4];
            for (int tx = 0; tx < 4; ++tx) {
                uint8_t id = (uint8_t)(k_cell_tile[cell] + ty * 16 + tx);
                ids[tx] = shown(p, page, cell) ? id : 0x00;               /* $00 = solid black */
                if (shown(p, page, cell))
                    for (int b = 0; b < 16; ++b) cyc_mod_chr_poke((uint16_t)(id * 16 + b), p->chr[cell][ty * 4 + tx][b]);
            }
            nt_write(row + ty, col, ids, 4);
        }
        for (int k = 0; k < 4; ++k) set_block_palette(cell, k, !shown(p, page, cell) ? 0 : p->block_pal[cell][k]);
        const char *word = "";
        for (int i = 0; i < nlist; ++i) if (list[i].word && list[i].cell == cell && (page != PAGE_SPEC || cell_stage(page, cell) >= 0)) word = list[i].word;
        int name_row = 9 + (cell / 3) * 8, c0 = 1 + (cell % 3) * 10;
        word = mm6_robot(word);
        int dname = doc && p->present[cell];                   /* [S3] "DOC" over the Robot Master's name */
        nt_text(name_row, c0, c0 + 9, c0 + 5, dname ? "DOC" : word);
        nt_text(name_row + 1, c0, c0 + 9, c0 + 6, dname ? word : page == PAGE_MM9 && cell == 8 ? "WOMAN" : word[0] && (page != PAGE_SPEC || cell == FAKE_CELL) ? "MAN" : "");   /* [MM9] Splash Woman */
    }
    for (int r = 27; r < 29 && S.saved; ++r) nt_write(r, 0, S.nametable + r * 32, 32);   /* the lines below, of the page before */
    if (page == PAGE_SPEC) {                               /* what opens the room, and Fake Man */
        int r = 26;
        if (!mm6_hub_unlocked() && mm6_crossover_stage_ready(MM6X_HUB)) nt_text(r++, 1, 30, 16, "BEAT ALL BOSSES FOR REMATCH");
        if (fake_there() && !fake_open()) { nt_text(r, 1, 30, 16, "COMPLETE MEGA MAN 9"); nt_text(r + 1, 1, 30, 16, "FOR FAKE MAN"); }
    }
    for (int i = 0; i < p->sprites; ++i)
        for (int b = 0; b < 16; ++b) cyc_mod_chr_poke((uint16_t)(0x1000 + p->sprite[i].tile * 16 + b), p->sprite[i].pattern[b]);
    title(page);
}

/* Our overlay sprites into OAM entries the game left empty this frame.
 * Beaten cells drop their overlays for the face (2 sprites on each of its 16
 * lines); the other overlays keep the fit's per-line budget around it. */
static int oam_put(int *next, int y, uint8_t tile, uint8_t attr, int x)
{
    while (*next < 64 && cyc_mod_peek((uint16_t)(0x200 + *next * 4)) < 0xEF) ++*next;
    if (*next == 64) return 0;
    uint16_t a = (uint16_t)(0x200 + *next * 4);
    cyc_mod_poke(a, (uint8_t)(y - 1));
    cyc_mod_poke((uint16_t)(a + 1), tile);
    cyc_mod_poke((uint16_t)(a + 2), attr);
    cyc_mod_poke((uint16_t)(a + 3), (uint8_t)x);
    ++*next;
    return 1;
}
/* Page arrows either side of the title (the pages wrap, so both always show): white with
 * a black shadow down-right, as the title letters (sprite palette 2, MM6's: 1 = $0F, 2 = $20),
 * nudging 1 px outward every 16 frames. */
static void arrow_tile(uint8_t tile, int left)
{
    static const uint8_t k_right[8] = {0x40, 0x60, 0x70, 0x78, 0x70, 0x60, 0x40, 0x00};   /* white, pointing right */
    uint8_t w[9] = {0};
    for (int r = 0; r < 8; ++r) {
        w[r] = k_right[r];
        if (left) { uint8_t m = 0; for (int b = 0; b < 8; ++b) if (k_right[r] >> b & 1) m |= (uint8_t)(0x80 >> b); w[r] = (uint8_t)(m >> 1); }
    }
    for (int r = 0; r < 8; ++r) {
        uint8_t shadow = (uint8_t)((r ? w[r - 1] >> 1 : 0) & ~w[r]);
        cyc_mod_chr_poke((uint16_t)(0x1000 + tile * 16 + r), shadow);
        cyc_mod_chr_poke((uint16_t)(0x1000 + tile * 16 + 8 + r), w[r]);
    }
}
static void inject_arrows(int *next)
{
    arrow_tile(ARROW_TILE, 1);
    arrow_tile(ARROW_TILE + 1, 0);
    int nudge = (cyc_mod_peek(0xF3) >> 4) & 1;   /* MM6's frame counter */
    oam_put(next, 16, ARROW_TILE, 0x02, 64 - nudge);
    oam_put(next, 16, ARROW_TILE + 1, 0x02, 184 + nudge);
}
static void inject_sprites(void)
{
    int next = 0;
    if (mm6_sellook_up()) return;                  /* [SL] the look's own (at the frame's end) */
    if (S.page) inject_arrows(&next);
    if (S.page != PAGE_MM7 && S.page != PAGE_MM9 && S.page != PAGE_MM10 && S.page != PAGE_SPEC && (!S.page || S.page > GAMES)) return;
    if (S.page != PAGE_SPEC && !(S.page == PAGE_MM7 ? &s_fit_mm7 : S.page == PAGE_MM9 ? &s_fit_mm9 : S.page == PAGE_MM10 ? &s_fit_mm10 : &s_fit[S.page])->ok) return;
    const Page *p = S.page == PAGE_SPEC ? spec_page() : S.page == PAGE_MM7 ? &s_fit_mm7 : S.page == PAGE_MM9 ? &s_fit_mm9 : S.page == PAGE_MM10 ? &s_fit_mm10 : S.page == 3 && mm6_wily3_tier() >= 1 && s_fit_doc.ok ? &s_fit_doc : &s_fit[S.page];   /* [S3] */
    uint8_t line[240] = {0};
    for (int y = 0; y < 32; ++y) line[96 + y] = k_sel_face_lines[y];
    if (S.page == PAGE_SPEC && icon_kept()) {   /* MM6's eight beaten: it draws no face any more */
        static const uint8_t k_face[8][4] = {{104, 0, 0x01, 116}, {104, 0, 0x41, 132}, {112, 1, 1, 116}, {112, 2, 1, 124}, {112, 3, 1, 132}, {120, 4, 1, 116}, {120, 5, 1, 124}, {120, 6, 1, 132}};
        for (int i = 0; i < 8; ++i) if (!oam_put(&next, k_face[i][0], k_face[i][1], k_face[i][2], k_face[i][3])) return;
    }
    for (int cell = 0; cell < 9; ++cell) {
        if (!beaten(S.page, cell)) continue;
        int y = 32 + (cell / 3) * 64 + 8, x = 32 + (cell % 3) * 80 + 8;
        if (!oam_put(&next, y, 0x98, 0x00, x) || !oam_put(&next, y, 0x98, 0x40, x + 8) ||
            !oam_put(&next, y + 8, 0x97, 0x02, x) || !oam_put(&next, y + 8, 0x97, 0x42, x + 8)) return;
        for (int i = 0; i < 16; ++i) line[y + i] += 2;
    }
    for (int i = 0; i < p->sprites; ++i) {
        const Sprite *s = &p->sprite[i];
        if (beaten(S.page, s->cell) || s->cell == 4) continue;     /* (4: MM7's mark, on its own look only) */
        int fits = 1;
        for (int y = s->y; y < s->y + 8; ++y) if (line[y] + CURSOR_PER_LINE >= 8) fits = 0;
        if (!fits) continue;
        for (int y = s->y; y < s->y + 8; ++y) line[y]++;
        if (!oam_put(&next, s->y, s->tile, s->pal, s->x)) return;
    }
}

/* [MM9] The version menu: choosing one of MM9's stages (or its castle) asks normal, Hero or Superhero, each with CLEAR when
 * that version was cleared (the castle: or the stage it goes on from). It covers the middle row of portraits; A / START plays, B goes back. */
enum { MENU_ROW = 11, MENU_ROWS = 9, MENU_COL = 2, MENU_COLS = 28 };
#define VERSION_CELLS (mm6_lang_spanish() ? 10 : 9)     /* SUPERHÉROE, COMPLETO */
#define CLEAR_CELLS(n) (mm6_lang_spanish() ? 8 : (n))
enum { MENU_MM9 = 1, MENU_SHUT, MENU_MM2 };              /* S.menu */
static void menu_draw(int cell)
{
    static const char *const name[MM6X_MM9_MODES] = {"NORMAL", "HERO", "SUPERHERO"};
    const int c0 = MENU_COL + 1, c1 = MENU_COL + MENU_COLS - 2;
    uint8_t black[MENU_COLS];
    memset(black, mm6_sellook_black(), sizeof black);   /* [SL] the look's backdrop tile (MM6's: $00) */
    char t[96] = "DR.WILY";
    for (int i = 0; i < 8; ++i)
        if (cell != 4 && s_mm9_boss[i].word && s_mm9_boss[i].cell == cell) snprintf(t, sizeof t, "%s %s", s_mm9_boss[i].word, cell == 8 ? "WOMAN" : "MAN");
    for (int c = 3; c < 6; ++c) for (int k = 0; k < 4; ++k) set_block_palette(c, k, 0);
    for (int r = 0; r < MENU_ROWS; ++r) {
        nt_write(MENU_ROW + r, MENU_COL, black, MENU_COLS);
        if (r && r < MENU_ROWS - 1) nt_text(MENU_ROW + r, c0, c1, 16, r == 1 ? t : "");
    }
    for (int m = 0; m < MM6X_MM9_MODES; ++m) {
        char s[20] = "";
        if (!(mm6_crossover_mm9_modes() >> m & 1)) continue;
        const int f = mm6_wily9_flags(m);
        if (cell != 4) snprintf(s, sizeof s, "%s", mm6_bosses_clears9(m) >> (cell_stage(PAGE_MM9, cell) - MM6X_MM9_FIRST) & 1 ? "CLEAR" : "");
        else if (f & 3) snprintf(s, sizeof s, "STAGE %d", (f & 3) + 1);
        else if (f & 0x80) snprintf(s, sizeof s, "CLEAR");
        snprintf(t, sizeof t, "%s  %s", mm6_lang_pad(mm6_tr(name[m]), VERSION_CELLS), mm6_lang_pad(mm6_tr(s), CLEAR_CELLS(7)));
        nt_text(MENU_ROW + 3 + 2 * m, c0, c1, 17, t);
    }
}
/* [M2] Mega Man 2's (issue 131; user, 2026-12-31): one of its Robot Masters asks NORMAL or DIFFICULT, for every character, each with a trophy when he
 * has completed the stage in that version and its outline when he has not. Its castle does not ask: it is Normal's. */
enum { MM2_TITLE = MENU_ROW + 2, MM2_LINE = MENU_ROW + 4, MM2_ARROW = 64, MM2_TEXT = 10, MM2_MARK = 168 };   /* rows (the lines two apart); x, column, x */
static void menu2_draw(int cell)
{
    static const char *const name[2] = {"NORMAL", "DIFFICULT"};
    static const uint8_t none[16];
    const int c0 = MENU_COL + 1, c1 = MENU_COL + MENU_COLS - 2;
    const Mm6SelBoss *list = &k_sel_bosses[k_sel_games[PAGE_MM2 - 1].boss];
    uint8_t black[MENU_COLS];
    char t[96] = "";
    memset(black, mm6_sellook_black(), sizeof black);
    for (int i = 0; i < k_sel_games[PAGE_MM2 - 1].bosses; ++i)
        if (list[i].word && list[i].cell == cell) snprintf(t, sizeof t, "%s MAN", list[i].word);
    if (mm6_sellook_up()) cyc_mod_ciram_upload(0x3C0 + 3 * 8, none, sizeof none);   /* (its portraits are not where MM6's are) */
    else for (int c = 3; c < 6; ++c) for (int k = 0; k < 4; ++k) set_block_palette(c, k, 0);
    for (int r = 0; r < MENU_ROWS; ++r) {
        nt_write(MENU_ROW + r, MENU_COL, black, MENU_COLS);
        if (r && r < MENU_ROWS - 1) nt_text(MENU_ROW + r, c0, c1, 16, MENU_ROW + r == MM2_TITLE ? t : "");
    }
    for (int m = 0; m < 2; ++m) {
        snprintf(t, sizeof t, "%s", mm6_lang_pad(mm6_tr(name[m]), 9));
        nt_text(MM2_LINE + 2 * m, c0, c1, MM2_TEXT + 9 / 2, t);
    }
}
static void menu_sound(void)                             /* (under a look MM6's own is not heard) */
{
    if (S.page == PAGE_MM2 && mm6_sellook_up()) mm6_music_mm2(0x2F); else cyc_mod_poke(0xDC, 0x32);
}
/* Fake Man's stage is shut: how far each version of MM9 is */
static void shut_draw(void)
{
    static const char *const name[MM6X_MM9_MODES] = {"NORMAL", "HERO", "SUPERHERO"};
    const int c0 = MENU_COL + 1, c1 = MENU_COL + MENU_COLS - 2;
    uint8_t black[MENU_COLS];
    memset(black, mm6_sellook_black(), sizeof black);   /* [SL] the look's backdrop tile (MM6's: $00) */
    for (int c = 3; c < 6; ++c) for (int k = 0; k < 4; ++k) set_block_palette(c, k, 0);
    for (int r = 0; r < MENU_ROWS; ++r) {
        nt_write(MENU_ROW + r, MENU_COL, black, MENU_COLS);
        if (r && r < MENU_ROWS - 1) nt_text(MENU_ROW + r, c0, c1, 16, r == 1 ? "COMPLETE MM9 ON" : r == 2 ? "ANY DIFFICULTY" : "");
    }
    for (int m = 0; m < MM6X_MM9_MODES; ++m) {
        char s[16], t[96]; int n = 0;
        if (!(mm6_crossover_mm9_modes() >> m & 1)) continue;
        for (int i = 0; i < 8; ++i) n += mm6_bosses_clears9(m) >> i & 1;
        if (version_done(m)) snprintf(s, sizeof s, "CLEAR"); else if (n == 8) snprintf(s, sizeof s, "CASTLE"); else snprintf(s, sizeof s, mm6_tr("%d OF %d"), n, 8);
        snprintf(t, sizeof t, "%s  %s", mm6_lang_pad(mm6_tr(name[m]), VERSION_CELLS), mm6_lang_pad(mm6_tr(s), CLEAR_CELLS(6)));
        nt_text(MENU_ROW + 4 + m, c0, c1, 16, t);
    }
}
static void menu_close(void)
{
    S.menu = 0;
    mm6_sellook_menu(-1, 0, 0, -1);                /* [SL] */
    if (S.saved) { cyc_mod_ciram_upload(0, S.nametable, sizeof S.nametable); mm6_words_wipe(0, 0x3C0); }
    draw_page(S.page);
}
static void menu_sprites(void)                           /* nothing of the page over the box; the arrow at the line */
{
    for (int i = 0; i < 64; ++i) {
        const int y = cyc_mod_peek((uint16_t)(0x200 + 4 * i));
        if (y > 8 * MENU_ROW - 9 && y < 8 * (MENU_ROW + MENU_ROWS)) cyc_mod_poke((uint16_t)(0x200 + 4 * i), 0xF8);
    }
    int next = 0;
    const int two = S.menu == MENU_MM2, x = two ? MM2_ARROW : 48, y = 8 * ((two ? MM2_LINE : MENU_ROW + 3) + 2 * S.menu_at);
    const int stage = two ? cell_stage(PAGE_MM2, cyc_mod_peek(0x05) * 3 + cyc_mod_peek(0x04)) : 0;
    if (mm6_sellook_up()) mm6_sellook_menu(8 * MENU_ROW, 8 * (MENU_ROW + MENU_ROWS), x, S.menu == MENU_SHUT ? -1 : y);   /* [SL] */
    else if (S.menu != MENU_SHUT) oam_put(&next, y, ARROW_TILE + 1, 0x02, x + (cyc_mod_peek(0xF3) >> 4 & 1));
    for (int m = 0; two && m < 2; ++m) {                 /* [M2] */
        const int done = mm6_bosses_clears2(m) >> stage & 1, my = 8 * (MM2_LINE + 2 * m) - 4;
        if (mm6_sellook_up()) mm6_sellook_menu_mark(m, MM2_MARK, my, done);
        else for (int q = 0; done && q < 4; ++q) oam_put(&next, my + q / 2 * 8, q / 2 ? 0x97 : 0x98, (q / 2 ? 0x02 : 0x00) | (q % 2 ? 0x40 : 0), MM2_MARK + q % 2 * 8);   /* MM6's small face */
    }
}
/* a frame of the open menu; 1 = the stage is chosen */
static int menu_frame(uint8_t press)
{
    if (S.menu == MENU_MM2) {                            /* [M2] */
        if (press & 0x90) { menu_close(); mm6_crossover_set_mm2_mode(S.menu_at); return 1; }
        if (press & 0x40) menu_close();
        else if (press & 0x0C) S.menu_at ^= 1;
        if (press & 0x4C) menu_sound();
        return 0;
    }
    if (S.menu == MENU_SHUT) { if (press & 0xD0) { menu_close(); cyc_mod_poke(0xDC, 0x32); } return 0; }
    if (press & 0x90) {
        menu_close();
        return mm6_crossover_set_mm9_mode(S.menu_at);
    }
    if (press & 0x40) { menu_close(); cyc_mod_poke(0xDC, 0x32); return 0; }
    const int d = press & 0x04 ? 1 : press & 0x08 ? MM6X_MM9_MODES - 1 : 0;
    if (d) {
        do S.menu_at = (uint8_t)((S.menu_at + d) % MM6X_MM9_MODES); while (!(mm6_crossover_mm9_modes() >> S.menu_at & 1));
        cyc_mod_poke(0xDC, 0x32);
    }
    return 0;
}

static int playable(int page, int cell)
{
    if (page == PAGE_SPEC && cell == FAKE_CELL) return fake_there() && fake_open();
    if (page == PAGE_END) { uint8_t l[MM6_ENDLESS_MAX]; int left; return S.end_at < end_rows(l, &left) && end_open(l[S.end_at]); }   /* (whatever MM6's cell is) */
    if (page == PAGE_MEGA) return mm6_megal_open();
    if (page == PAGE_SPEC && cell == 4) return mm6_hub_unlocked();   /* [HUB] */
    if (cell == 4) return page == PAGE_MM6 || (page == PAGE_MM2 && mm6_wily2_unlocked()) || (page == 3 && mm6_wily3_tier() >= 2) ||
                          (page == 4 && mm6_wily4_unlocked()) || (page == 1 && mm6_wily1_unlocked()) || (page == 5 && mm6_wily5_unlocked()) || (page == PAGE_MM9 && mm6_wily9_unlocked()) || (page == PAGE_MM10 && mm6_wily10_unlocked()) || (page == PAGE_MM7 && mm6_wily7_unlocked());   /* [S4] [S1] [S5] [MM9] [MM10] */
    if (page == PAGE_MM6) return 1;
    return mm6_crossover_stage_ready(cell_stage(page, cell));
}

/* the page to begin with (none yet; a state saved before the select first opened); 1 = a state saved on the rematch room's old page */
static int page_fix(void)
{
    const int old = S.page == PAGE_OLDHUB;
    if (!S.page) S.page = (uint8_t)first_page();
    if (old) S.page = PAGE_SPEC;
    return old;
}
/* ---- hooks ---------------------------------------------------------------- */
/* 3F:F100: screen built, still black. MM6's own nametable and palette are
 * still in its VRAM queue here, so the page is drawn once the queue is out:
 * in the fade-in (3F:F103 JSR CA89) at its second step (on_fade_wait), or at
 * the latest on the first input frame. pending: 3 = at F100, 2 = CA89's first
 * step running, 1 = draw on the first input frame. */
static int on_ready(uint16_t addr)
{
    (void)addr;
    mm6_shop_stage_select();                       /* [MM9] */
    page_fix();
    S.saved = 0; S.pending = 3; S.menu = 0;
    mm6_sellook_ready();                           /* [SL] */
    mm6_music_select_open(S.page);   /* [SEL] this page's game's select theme */
    return 0;
}
static void snapshot(void)
{
    size_t len; const uint8_t *ci = cyc_ppu_ciram(&len);
    if (ci && len >= 0x400) memcpy(S.nametable, ci, 0x400);
    for (int i = 0; i < 32; ++i) S.palette[i] = cyc_mod_peek((uint16_t)(0x360 + i));
    for (int i = 0; i < 8; ++i) S.objects[i] = cyc_mod_peek((uint16_t)(0x3A0 + 0x0F + i));
    S.saved = 1;
    mm6_sellook_snapshot();                        /* [SL] MM6's select graphics, for when a look leaves */
}
/* With MM6's eight beaten its select flashes and then writes Mr. X's icon into the centre (list $45: ids $48-$4B, $58.., $68.., $78..,
 * attributes $23DB / $23DC), whichever page shows; on another game's page those ids are letters. 1: it has just done so. The cells are kept
 * for MM6's page (the copy was made before), the caller puts its own picture back. */
int mm6_select_icon(void)
{
    size_t len; const uint8_t *ci = cyc_ppu_ciram(&len);
    if (!S.saved || S.page == PAGE_MM6 || !ci || len < 0x400) return 0;
    for (int t = 0; t < 16; ++t)
        if (ci[(12 + t / 4) * 32 + 14 + t % 4] != 0x48 + (t / 4) * 16 + t % 4) return 0;
    for (int r = 12; r < 16; ++r) memcpy(S.nametable + r * 32 + 14, ci + r * 32 + 14, 4);
    memcpy(S.nametable + 0x3DB, ci + 0x3DB, 2);
    return 1;
}
/* 3E:C5F6 (wait A frames). CA89's first step waits 4 frames at fade level $50
 * (black), which flushes MM6's queue (nametable, palette); its second step
 * starts with $48 = $40, still black: the page goes in here, so the fade-in
 * shows the right page from its first visible frame (no flash of MM6's page
 * when the select opens on another game's page). */
static void inject_sprites(void);
static int on_fade_wait(uint16_t addr)
{
    (void)addr;
    if (S.pending < 2 || cyc_mod_isolated()) return 0;
    page_fix();
    if (--S.pending > 1) return 0;
    if (S.page == PAGE_MEGA && mm6_megal_column() >= 0) { cyc_mod_poke(0x04, (uint8_t)mm6_megal_column()); cyc_mod_poke(0x05, 1); }   /* [MG] */
    snapshot(); draw_page(S.page); S.pending = 0;
    inject_sprites();
    return 0;
}
/* The centre cell leads somewhere (a castle, the room): it shows that, not Mega Man's face. */
static int centre_open(int page)
{
    return (page == PAGE_MM2 && mm6_wily2_unlocked()) || (page == 3 && mm6_wily3_tier() >= 2) || (page == 4 && mm6_wily4_unlocked()) ||
           (page == 1 && mm6_wily1_unlocked()) || (page == 5 && mm6_wily5_unlocked()) || (page == PAGE_SPEC && mm6_hub_unlocked()) ||
           (page == PAGE_MM9 && mm6_wily9_unlocked()) || (page == PAGE_MM10 && mm6_wily10_unlocked()) || (page == PAGE_MM7 && mm6_wily7_unlocked()) || (page == PAGE_MEGA && mm6_megal_open());
}
/* [EN] the list's cursor; -1 / 1: the page turns. MM6's own cursor stays on its first cell, which it takes for a stage */
static int end_input(uint8_t press)
{
    uint8_t list[MM6_ENDLESS_MAX];
    int left, n = end_rows(list, &left), games = n - (n && list[n - 1] == MM6_ENDSUP), at = S.end_at < n ? S.end_at : 0;
    const int was = at, right = at >= left && at < games;
    cyc_mod_poke(0x04, 0); cyc_mod_poke(0x05, 0);
    if (press & 0x20) return 1;
    if (press & 0x01) {
        if (at >= left || games <= left) return 1;
        at = at + left < games ? at + left : games - 1;
    } else if (press & 0x02) {
        if (!right) return -1;
        at -= left;
    } else if (press & 0x0C) {                              /* round its column, by way of Super Endless */
        const int top = right ? left : 0, end = right ? games - 1 : left - 1, down = press & 0x04;
        if (at >= games) at = down ? 0 : left - 1;
        else if (at == (down ? end : top)) at = games < n ? games : down ? top : end;
        else at += down ? 1 : -1;
    }
    S.end_at = (uint8_t)at;
    if (at != was) cyc_mod_poke(0xDC, 0x32);
    return 0;
}
/* [RND] A random boss (issue 136): X, the Mega Buster's button, puts the cursor on one of those who still stand, whichever of the games'
 * pages he is on; A plays his stage, X again goes to another. With everybody beaten it is anyone. Not the castles, nor the special
 * stages, which are no Robot Masters' page. Either player may press it, online as well (the engine's input rows carry X). */
static int mm6_cell_beaten(int cell)                 /* MM6's own, as 3F:F52F asks */
{
    static const int8_t stage[9] = {0, 1, 3, 2, -1, 5, 4, 6, 7};      /* 3F:F22E */
    static const uint8_t at[8] = {0, 1, 3, 2, 1, 0, 3, 2}, bit[8] = {1, 1, 1, 1, 2, 2, 2, 2};   /* 3F:F6AF, F6B7 */
    const int k = stage[cell];
    return k >= 0 && (cyc_mod_peek((uint16_t)(0x0692 + at[k])) & bit[k]) != 0;
}
static int random_boss(int here, int *page, int *cell)   /* here: page * 16 + cell, where the cursor is */
{
    static const uint8_t pages[] = {1, 2, 3, 4, 5, PAGE_MM6, PAGE_MM7, PAGE_MM9, PAGE_MM10};
    uint8_t list[sizeof pages * 8];
    for (int any = 0; any < 2; ++any) {
        int n = 0, at = -1;
        for (unsigned i = 0; i < sizeof pages; ++i) {
            const int p = pages[i];
            if (!page_there(p)) continue;
            for (int c = 0; c < 9; ++c) {
                if (c == 4 || (p != PAGE_MM6 && cell_stage(p, c) < 0) || !playable(p, c)) continue;
                if (!any && (p == PAGE_MM6 ? mm6_cell_beaten(c) : beaten(p, c))) continue;
                if (p * 16 + c == here) at = n;
                list[n++] = (uint8_t)(p * 16 + c);
            }
        }
        if (!n) continue;
        if (at >= 0 && n > 1) list[at] = list[--n];          /* another one than he is on */
        const int pick = list[mm6_tanks_random() % (unsigned)n];
        *page = pick / 16; *cell = pick % 16;
        if (getenv("MM6_SELLOOK_DEBUG")) fprintf(stderr, "[select] frame %u: random boss of %d: page %d cell %d\n", (unsigned)cyc_ring_frame, n, *page, *cell);
        return 1;
    }
    return 0;
}
static void turn_commit(void)
{
    if (!s_turn.on) return;
    turn_swap();
    s_turn.on = 0;
    mm6_view_overlay_select(centre_page(S.page));
}
/* 3F:F13A: once per frame, before the cursor reads $42 (new presses). */
static int s_turning;                              /* (within one call of on_input) */
static int select_input(void)
{
    if (page_fix() && !S.pending && !mm6_shop_is_open()) { S.menu = 0; draw_page(S.page); }
    if (S.pending) { snapshot(); draw_page(S.page); S.pending = 0; }
    else if (!mm6_sellook_up() && !S.menu && !mm6_shop_is_open() && mm6_select_icon()) draw_page(S.page);   /* Mr. X's icon came over a page without a look of its own */
    uint8_t press = cyc_mod_peek(0x42), col = cyc_mod_peek(0x04), row = cyc_mod_peek(0x05);
    int handed = 0;
    const int turn = mm6_host_page_turn(), any = mm6_host_random_press();
    if (mm6_sellook_input(&press)) {               /* [SL] the look's choosing effect: input held, then the press back */
        cyc_mod_poke(0x42, press);
        if (!press) return 0;
        handed = 1;
    }
    if (S.page == PAGE_MEGA && press & 0x0C && !mm6_shop_is_open()) cyc_mod_poke(0x42, press &= (uint8_t)~0x0C);   /* [MG] one row */
    int step = S.page == PAGE_END && !mm6_shop_is_open() ? end_input(press) : (press & 0x20) || ((press & 0x01) && col == 2) ? 1 : (press & 0x02) && col == 0 ? -1 : 0;
    if (turn && !(press & 0xD0)) step = turn;       /* L / R: from any cell (issue 45) */
    if (S.page == PAGE_END && !mm6_shop_is_open()) { col = row = 0; cyc_mod_poke(0x42, press &= (uint8_t)~0x0F); }
    if (mm6_shop_is_open()) {                      /* [MM9] the item shop is over the page (mm6_shop.c) */
        mm6_shop_select_frame(press);
        mm6_view_overlay_select(centre_page(S.page) || mm6_shop_is_open());   /* its faces and Bass's shop are painted, whatever page is under it */
        cyc_mod_poke(0x42, 0);
        return 0;
    }
    int chosen = 0;
    if (S.menu) {                                  /* [MM9] the version menu */
        if (press & 0xD0) s_turning = turn_begin();   /* [TURN] it closes */
        chosen = menu_frame(press);
        cyc_mod_poke(0x42, press &= (uint8_t)(chosen ? 0x90 : 0));
        step = 0;
        if (S.menu) { inject_sprites(); menu_sprites(); return 0; }
    }
    if ((press & (handed || chosen ? 0x40 : 0x50)) && mm6_shop_ready()) { mm6_shop_show(); cyc_mod_poke(0x42, 0); return 0; }   /* [MM9] START (user 2026-12-21) or B: the shop, from any page; A picks the stage */
    int page, cell;
    if (any && !(press & 0xF0) && !step && !handed && !chosen && random_boss(S.page * 16 + row * 3 + col, &page, &cell)) {   /* [RND] */
        if (page != S.page) {
            const int was = S.page;
            s_turning = turn_begin();                /* [TURN] */
            S.page = (uint8_t)page;
            mm6_music_select_page(was, page);        /* [SEL] */
            draw_page(page);
        }
        col = (uint8_t)(cell % 3); row = (uint8_t)(cell / 3);
        cyc_mod_poke(0x04, (uint8_t)((col + 2) % 3)); cyc_mod_poke(0x05, row);   /* MM6 puts its cursor down only where it moves it: */
        cyc_mod_poke(0x42, press = 0x01);                                        /* from the cell before him, to the right */
    }
    if (step) {
        int was = S.page;
        s_turning = turn_begin();                    /* [TURN] */
        S.page = (uint8_t)page_step(S.page, step);
        mm6_music_select_page(was, S.page);          /* [SEL] */
        draw_page(S.page);
    }
    if ((press & 0x90) && !step && !chosen && S.page == PAGE_MM9 && mm6_char_who() && mm6_crossover_mm9_mode() && playable(S.page, row * 3 + col))
        mm6_crossover_set_mm9_mode(0);               /* [PM] Proto Man: no version menu, the normal version (MM9's modes are Mega Man's) */
    if ((press & 0x90) && !step && !chosen && !handed && S.page == PAGE_MM9 && mm6_crossover_mm9_modes() != 1 && !mm6_char_who() && playable(S.page, row * 3 + col)) {   /* [MM9] which version? */
        s_turning = turn_begin();                    /* [TURN] */
        S.menu = MENU_MM9; S.menu_at = (uint8_t)mm6_crossover_mm9_mode();
        menu_draw(row * 3 + col);
        cyc_mod_poke(0x42, 0); cyc_mod_poke(0xDC, 0x32);
        inject_sprites(); menu_sprites();
        return 0;
    }
    if ((press & 0x90) && !step && !chosen && !handed && S.page == PAGE_MM2 && row * 3 + col != 4 && !mm6_crossover_mm2_fixed() && playable(S.page, row * 3 + col)) {   /* [M2] likewise */
        s_turning = turn_begin();                    /* [TURN] */
        S.menu = MENU_MM2; S.menu_at = (uint8_t)mm6_crossover_mm2_mode();
        menu2_draw(row * 3 + col);
        cyc_mod_poke(0x42, 0); menu_sound();
        inject_sprites(); menu_sprites();
        return 0;
    }
    if ((press & 0x90) && !step && S.page == PAGE_SPEC && row * 3 + col == FAKE_CELL && fake_there() && !fake_open()) {   /* [MM9] not yet */
        s_turning = turn_begin();                    /* [TURN] */
        S.menu = MENU_SHUT;
        shut_draw();
        cyc_mod_poke(0x42, 0); cyc_mod_poke(0xDC, 0x32);
        inject_sprites(); menu_sprites();
        return 0;
    }
    if ((press & 0x90) && !step && !playable(S.page, row * 3 + col)) cyc_mod_poke(0x42, (uint8_t)(press &= (uint8_t)~0x90));
    if ((press & 0x90) && !step) cyc_mod_poke(0x42, press &= (uint8_t)~0x0F);   /* a direction in the same frame: 3F:F13E would move the cursor and never see the A, and the look's effect would wait for ever (issue 39) */
    if ((press & 0x90) && !step && !handed && mm6_sellook_choose(press)) { cyc_mod_poke(0x42, 0); return 0; }   /* [SL] its effect first */
    if (step) cyc_mod_poke(0x42, (uint8_t)(press & ~0x90));
    if (S.page == 4 && !mm6_sellook_up() && mm6_wily4_reveal_step()) cyc_mod_poke(0x42, 0);   /* [S4] MM4's reveal plays: input ignored */
    if (S.page == 5 && !mm6_sellook_up() && mm6_wily5_flash_step()) cyc_mod_poke(0x42, 0);    /* [S5] MM5's centre flash plays (C5): input ignored */
    if (centre_open(S.page)) { /* [S1] [S5] [HUB] [MM9] */
        centre_open_set(1);
        if (!s_centre) {   /* [MM10] its stage just left still holds all 64 overrides: MM6 would refuse the centre */
            mm6_crossover_free_palette();
            centre_open_set(1);
        }
    }
    else centre_open_set(0);
    inject_sprites();
    if (mm6_sellook_up()) return 0;                /* [SL] */
    if (S.page == 4 && mm6_scene4_centre_sprites) mm6_scene4_centre_sprites();   /* [C4] */
    if (S.page == 5 && mm6_scene5_centre_sprites) mm6_scene5_centre_sprites();   /* [C5] MM5's centre picture */
    if (S.page == 1 && mm6_wily1_unlocked()) mm6_scene1_centre_sprites();         /* [S1] C1's */
    return 0;
}
static int on_input(uint16_t addr)
{
    (void)addr;
    s_turning = 0;
    turn_commit();                                 /* (never two pages waiting) */
    const int r = select_input();
    if (s_turning && turn_swap()) {                /* [TURN] the old page stays in the picture */
        s_turn.on = 1;
        mm6_view_overlay_select(centre_page(s_turn.was) || centre_page(S.page));
    }
    return r;
}
/* [TURN] the frame's end: the look's sprites, and what it writes into its map, belong to the new page */
void mm6_select_frame_end(void)
{
    const int kept = s_turn.on && turn_swap();
    mm6_sellook_frame_end();
    if (kept) turn_swap();
}
/* [TURN] 3E:C02E, the NMI about to send the new page's sprites and colours */
static int on_nmi(uint16_t addr)
{
    (void)addr;
    if (!cyc_mod_isolated()) turn_commit();
    return 0;
}
/* 3F:F18A: STA $51 with A = MM6 stage. MM2 bosses play in stage 0's slot. */
static int on_choose(uint16_t addr)
{
    (void)addr;
    int cell = cyc_mod_peek(0x05) * 3 + cyc_mod_peek(0x04);
    centre_open_set(0);
    if (S.page == PAGE_MM2 && cell == 4 && mm6_wily2_unlocked()) {
        int k = mm6_wily2_entry_stage();     /* the Wily stage reached (save) or Wily 1 */
        if (mm6_crossover_choose(k)) {       /* $51 = Wily map value: 3F:F193 runs MM6's castle map */
            CycModRegs r; cyc_mod_regs(&r); r.a = mm6_wily2_enter(k); cyc_mod_set_regs(&r);
        }
        return 0;
    }
    if (S.page == 4 && cell == 4 && mm6_wily4_unlocked()) {        /* [S4] MM4's castle: the stage reached, via its map */
        int k = mm6_wily4_entry_stage();
        if (mm6_crossover_choose(k)) { CycModRegs r; cyc_mod_regs(&r); r.a = mm6_wily4_enter(k); cyc_mod_set_regs(&r); }
        return 0;
    }
    if (S.page == 1 && cell == 4 && mm6_wily1_unlocked()) {        /* [S1] MM1's castle: the stage reached (Wily 1: intro first) */
        int k = mm6_wily1_entry_stage();
        if (mm6_crossover_choose(k)) { CycModRegs r; cyc_mod_regs(&r); r.a = mm6_wily1_enter(k); cyc_mod_set_regs(&r); }
        return 0;
    }
    if (S.page == 5 && cell == 4 && mm6_wily5_unlocked()) {        /* [S5] MM5's castle: the stage reached (C5's map first) */
        int k = mm6_wily5_entry_stage();
        if (mm6_crossover_choose(k)) { CycModRegs r; cyc_mod_regs(&r); r.a = mm6_wily5_enter(k); cyc_mod_set_regs(&r); }
        return 0;
    }
    const char *qa_game = getenv("MM6_ENDN_GAME");                  /* [EN] QA: any stage picked */
    if (qa_game || S.page == PAGE_END) {                            /* a run starts in the first pick */
        uint8_t list[MM6_ENDLESS_MAX]; int left;
        const int n = end_rows(list, &left), g = qa_game ? atoi(qa_game) : S.end_at < n && end_open(list[S.end_at]) ? list[S.end_at] : 0;
        const int sup = g == MM6_ENDSUP;                          /* [ES] */
        const int k = sup ? mm6_endsup_start() : g == 9 ? mm6_end9_start() : g == 10 ? mm6_end10_start() : mm6_endnes_start(g);
        if (k == -1 && (g <= 6 || sup)) mm6_crossover_choose(-1);             /* one of MM6's own stages (mm6_endnes_stage_begin) */
        if (k >= 0 ? mm6_crossover_choose(k) : k == -1 && (g <= 6 || sup)) { CycModRegs r; cyc_mod_regs(&r); r.a = 0; cyc_mod_set_regs(&r); }
        return 0;
    }
    if (S.page == PAGE_MEGA) {                                      /* [MG] its card comes first, in MM6's castle map */
        if (mm6_megal_choose(cell % 3)) { CycModRegs r; cyc_mod_regs(&r); r.a = 0x0C; cyc_mod_set_regs(&r); }
        return 0;
    }
    if (S.page == PAGE_SPEC && cell == 4 && mm6_hub_unlocked()) {   /* [HUB] the rematch room: no intro screen */
        if (mm6_crossover_choose(MM6X_HUB)) { CycModRegs r; cyc_mod_regs(&r); r.a = 0; cyc_mod_set_regs(&r); mm6_hub_enter(); }
        return 0;
    }
    if (S.page == 3 && cell == 4 && mm6_wily3_tier() >= 2) {       /* [S3] Break Man / MM3's castle */
        int k = mm6_wily3_entry_stage();
        if (mm6_crossover_choose(k)) { CycModRegs r; cyc_mod_regs(&r); r.a = mm6_wily3_enter(k); cyc_mod_set_regs(&r); }
        return 0;
    }
    if (cell_stage(S.page, cell) >= 0 && mm6_crossover_choose(cell_stage(S.page, cell))) {
        CycModRegs r; cyc_mod_regs(&r); r.a = S.page == PAGE_MM9 && cell == 4 ? mm6_wily9_enter(cell_stage(S.page, cell)) : S.page == PAGE_MM10 && cell == 4 ? mm6_wily10_enter(cell_stage(S.page, cell)) : S.page == PAGE_MM7 && cell == 4 ? mm6_wily7_enter(cell_stage(S.page, cell)) : S.page == PAGE_MM10 ? mm6_wily10_before_stage() : 0; cyc_mod_set_regs(&r);   /* [MM9] its castle map first */
    } else if (S.page == PAGE_MM6 && mm6_crossover_installed()) {
        CycModRegs r; cyc_mod_regs(&r);
        if (r.a == 8 && mm6_exit_fortress_choice(8) != 8) {          /* the MM6 fortress stage reached (mm6_exit.c) */
            r.a = (uint8_t)mm6_exit_fortress_choice(8); cyc_mod_set_regs(&r);
            mm6_crossover_choose(-1);
            return 0;
        }
        int qa = r.a == 0 ? mm6_crossover_qa_stage() : -1;
        if (mm6_crossover_choose(qa) && mm6x_is_wily2(qa)) { r.a = mm6_wily2_enter(qa); cyc_mod_set_regs(&r); }   /* castle map, no intro */
        else if (qa >= 0 && (mm6x_is_wily3(qa) || mm6x_is_break3(qa))) { r.a = mm6_wily3_enter(qa); cyc_mod_set_regs(&r); }   /* [S3] */
        else if (qa >= 0 && mm6x_is_mm4x(qa)) { r.a = mm6_wily4_enter(qa); cyc_mod_set_regs(&r); }   /* [S4] */
        else if (qa >= 0 && mm6x_is_wily1(qa)) { mm6_wily1_enter(-1); }   /* [S1] (no intro: straight in) */
        else if (qa >= 0 && mm6x_is_mm5x(qa)) { mm6_wily5_enter(-1); }   /* [S5] (no scene: straight in) */
    }
    return 0;
}

void mm6_select_show_mm2(void) { S.page = PAGE_MM2; }
void mm6_select_show_game(int g) { if (g == 7) g = PAGE_MM7; if (page_there(g)) S.page = (uint8_t)g; }

void mm6_select_power(void)
{
    memset(&S, 0, sizeof S);   /* page 0: first_page() when the select opens */
    s_turn.on = 0;
    mm6_view_overlay_select(0);
    centre_open_set(0);
    if (!s_fitted) {
        dist_init();
        for (int g = 1; g <= GAMES; ++g) fit_page(g);
        fit_doc();                                                 /* [S3] */
        fit_mm9();                                                 /* [MM9] */
        fit_mm10();                                                /* [MM10] */
        fit_mm7();                                                 /* [MM7] */
        fit_spec();
        s_fitted = 1;
        char line[256] = ""; int n = 0;
        for (int g = 1; g <= GAMES; ++g)
            n += snprintf(line + n, sizeof line - (size_t)n, " MM%d:%s", g, s_fit[g].ok ? "ok" : "-");
        fprintf(stderr, "[select] portrait pages%s%s%s%s\n", line, s_fit_mm7.ok ? " MM7:ok" : "", s_fit_mm9.ok ? " MM9:ok" : "", s_fit_mm10.ok ? " MM10:ok" : "");
    }
    size_t size = cyc_mod_copy_cart_payload(NULL, 0);
    uint8_t *img = size >= 0x22000 + 0x1000 ? malloc(size) : NULL;
    s_have_mm6_tiles = img && cyc_mod_copy_cart_payload(img, size) == size;
    if (s_have_mm6_tiles) memcpy(s_mm6_tiles, img + 0x22000 + 0x800, 0x800);   /* gfxset $8A: bank $11 */
    if (s_have_mm6_tiles) memcpy(s_mm6_skin, img + SKIN6, sizeof s_mm6_skin);
    free(img);
    /* Stock MM6 unless the player supplied another Mega Man ROM. */
    int on = 0;
    for (int g = 1; g <= GAMES; ++g) on |= s_rom[g] != NULL;
    nes_mod_set_function_hook_enabled("mm6.select.ready", on);
    nes_mod_set_function_hook_enabled("mm6.select.input", on);
    nes_mod_set_function_hook_enabled("mm6.select.choose", on);
    nes_mod_set_function_hook_enabled("mm6.select.fade-wait", on);
    nes_mod_set_function_hook_enabled("mm6.select.turn", on);
}

int mm6_select_json(char *out, unsigned long cap)
{
    int n = snprintf(out, cap, "\"page\":%d,\"pages\":[", S.page);
    for (int g = 1; g <= GAMES; ++g)
        n += snprintf(out + n, cap > (unsigned long)n ? cap - (unsigned long)n : 0, "%s{\"game\":%d,\"rom\":%s,\"sprites\":%d}",
                      g > 1 ? "," : "", g, s_fit[g].ok ? "true" : "false", s_fit[g].sprites);
    return n + snprintf(out + n, cap > (unsigned long)n ? cap - (unsigned long)n : 0, "]");
}

/* Savestate: the page and MM6's own screen as it was built. */
static int ss_get(uint8_t *out, int cap)
{
    if (cap < (int)sizeof S) return -1;
    memcpy(S.magic, "M6SL", 4); memcpy(out, &S, sizeof S);
    return (int)sizeof S;
}
#define SS_OLD offsetof(__typeof__(S), menu)              /* states from before the version menu */
#define SS_MENU offsetof(__typeof__(S), end_at)           /* states from before the byte after it */
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    return in && (len == (int)sizeof S || len == (int)SS_OLD || len == (int)SS_MENU) && (len < (int)sizeof S || in[SS_MENU] < MM6_ENDLESS_MAX) && !memcmp(in, "M6SL", 4) && in[4] <= PAGE_MM7 && in[4] != 8 && in[5] <= 1 && in[6] <= 3 && (len == (int)SS_OLD || (in[SS_OLD] <= MENU_MM2 && in[SS_OLD + 1] < (in[SS_OLD] == MENU_MM2 ? 2 : MM6X_MM9_MODES)));
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    memset(&S, 0, sizeof S);
    if (len) memcpy(&S, in, (size_t)len);
    mm6_view_overlay_select(centre_page(S.page));   /* [SL] */
    return 1;
}

/* [TURN] the page kept, only between a turn and the next NMI (states from before it have no such record) */
static int turn_get(uint8_t *out, int cap)
{
    if (!s_turn.on) return 0;
    if (cap < (int)sizeof s_turn) return -1;
    memcpy(s_turn.magic, "M6TN", 4); memcpy(out, &s_turn, sizeof s_turn);
    return (int)sizeof s_turn;
}
static int turn_valid(const uint8_t *in, int len) { return !len || (in && len == (int)sizeof s_turn && !memcmp(in, "M6TN", 4)); }
static int turn_set(const uint8_t *in, int len)
{
    if (!turn_valid(in, len)) return 0;
    s_turn.on = 0;
    if (len) { memcpy(&s_turn, in, sizeof s_turn); s_turn.on = 1; }
    return 1;
}

void mm6_select_register(void)
{
    nes_mod_register_function_entry_plugin("mm6.select.ready", 0xF100, on_ready);
    nes_mod_register_function_entry_plugin("mm6.select.input", 0xF13A, on_input);
    nes_mod_register_function_entry_plugin("mm6.select.choose", 0xF18A, on_choose);
    nes_mod_register_function_entry_plugin("mm6.select.fade-wait", 0xC5F6, on_fade_wait);
    nes_mod_register_function_entry_plugin("mm6.select.turn", 0xC02E, on_nmi);
    nes_mod_register_savestate_hook("mm6.select.turn", turn_get, turn_set);
    nes_mod_register_savestate_validator("mm6.select.turn", turn_valid);
    nes_mod_register_savestate_hook("mm6.select", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.select", ss_valid);
    nes_mod_register_savestate_hook("mm6.select.centre", centre_get, centre_set);
    nes_mod_register_savestate_validator("mm6.select.centre", centre_valid);
}
