/* The retry window (issue 138; user, 2027-01-01): SELECT during a stage opens CONTINUE, RETRY STAGE, STAGE SELECT and SAVE AND
 * QUIT over the picture, as in Mega Man 9 and 10. It took the place of the pause menu's EXIT STAGE.
 *
 * The action stands still as with the weapon wheel: mm6_host.c holds MM6's stage loop at its top (3E:CD52), so no object moves,
 * the stages' own clocks stop, the sprites are sent again as they are and the stage's music goes on. It opens where START would
 * work: MM6 asks for START in the player's own loop (38:924D), and that it came by is what counts here.
 *
 * One player: SELECT opens it at once. Two: a short SELECT beams a player out and back in (mm6_coop.c), held for HOLD frames it
 * opens the window, and the first SELECT ever shows a tip that says so. Either player works the window, and what was pressed in
 * it is not the game's until it is let go.
 *
 * CONTINUE, B or SELECT go on. The others end the play loop ($F0) and go through mm6_exit.c: STAGE SELECT as EXIT STAGE did;
 * RETRY STAGE as the game-over screen's, without that screen, a life or a game over; SAVE AND QUIT to the stage select's door
 * and from there out to the title, as the CONTINUE / RETRY screen's (mm6_post.c). In the endless modes and the Megalopolis there
 * is no RETRY; where leaving costs something there, A asks first.
 *
 * Everything that decides is in the savestates and comes from the players' pads, so it works online. The window itself is only
 * painted over the finished picture. */
#include "mm6_retry.h"
#include "mm6_coop.h"
#include "mm6_crossover.h"
#include "mm6_endnes.h"
#include "mm6_endsup.h"
#include "mm6_exit.h"
#include "mm6_keep.h"
#include "mm6_lang.h"
#include "mm6_megal.h"
#include "mm6_menu_theme.h"
#include "mm6_options.h"
#include "mm6_proto.h"          /* mm6_controls_prg */
#include "mm6_save.h"
#include "mm6_tanks.h"
#include "mm6_weapons.h"
#include "mm6_words.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "mod_function_hooks.h"
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
enum { PAD_A = 0x80, PAD_B = 0x40, PAD_SELECT = 0x20, PAD_START = 0x10, PAD_UP = 0x08, PAD_DOWN = 0x04 };
enum { SFX = 0xDC, SFX_MOVE = 0x32, SFX_CLOSE = 0x33, SFX_OPEN = 0x34, SFX_NO = 0x38 };
enum { HOLD = 30,               /* two players: frames SELECT is held for the window; shorter is the beam */
       PATIENCE = 30,           /* frames more it may wait for a moment when the window can open */
       LATELY = 4,              /* frames since the player's own loop came by (a slow game skips some) */
       TIP_FRAMES = 302,        /* the tip: 301 frames on the screen, 5 seconds (user, 2027-01-01) */
       TIP_GAP = 45 };          /* .. it stays through a hit or a room change; longer, and the stage is over */
enum { CONTINUE, RETRY, STAGE_SELECT, QUIT, ROWS };

static struct {
    uint8_t open, held, row, ask;       /* the window; the action stands still; the cursor; A asked what leaving costs */
    uint8_t play;                       /* counts down from LATELY at each of the player's own loops */
    uint8_t was[2], count[2];           /* each pad a frame ago; frames SELECT is down (0: not, or dealt with) */
    uint8_t ours[2];                    /* buttons pressed in the window and not let go yet */
} S;
static int s_tip, s_tip_gap, s_tip_seen;   /* frames the tip is still shown; frames since he was last in play; it was shown, once (the settings file) */

int mm6_retry_open(void) { return S.open; }
void mm6_retry_held(void) { if (S.open) S.held = 1; }
void mm6_retry_drop(void) { S.open = S.held = 0; }
void mm6_retry_power(void) { memset(&S, 0, sizeof S); s_tip = 0; }
int mm6_retry_tip_seen(int v) { if (v >= 0) s_tip_seen = v != 0; return s_tip_seen; }

/* 38:924D, in the player's own loop: MM6 looks for START */
static int on_play(uint16_t addr)
{
    (void)addr;
    if (!cyc_mod_isolated()) S.play = LATELY;
    return 0;
}
static int can_open(void)
{
    return S.play && mm6_exit_ready() && !R(0xF0) && !mm6_weapons_menu_open() && !mm6_options_open() && !mm6_tanks_busy();
}
static int can_retry(void)
{
    const int k = mm6_crossover_current();
    return !mm6_megal_run() && !mm6_endnes_run() && !mm6_endsup_run() && !(R(0x51) == 0 && k >= 0 && (mm6x_is_end9(k) || mm6x_is_end10(k)));
}
static void shut(void) { S.open = S.held = 0; }
static void press(uint8_t p)
{
    if (p & (PAD_B | PAD_SELECT)) {
        W(SFX, S.ask ? SFX_MOVE : SFX_CLOSE);
        if (S.ask) S.ask = 0; else shut();
        return;
    }
    if (p & (PAD_UP | PAD_DOWN)) {
        do S.row = (uint8_t)((S.row + (p & PAD_UP ? ROWS - 1 : 1)) % ROWS); while (S.row == RETRY && !can_retry());
        S.ask = 0;
        W(SFX, SFX_MOVE);
        return;
    }
    if (!(p & (PAD_A | PAD_START))) return;
    if (S.row == CONTINUE) { W(SFX, SFX_CLOSE); shut(); return; }
    if (S.row != RETRY && !S.ask && mm6_megal_leave_cost()) { S.ask = 1; W(SFX, SFX_MOVE); return; }
    const int how = S.row == RETRY ? MM6_LEAVE_RETRY : S.row == QUIT ? MM6_LEAVE_QUIT : MM6_LEAVE_SELECT;
    shut();
    mm6_exit_leave(how);                                                 /* (the loop, held at its wait, ends behind it) */
}
static void select_button(int seat, int down, int fresh)
{
    const int two = mm6_coop_enabled() && mm6_coop_ready(), need = two ? HOLD : 1;
    uint8_t *n = &S.count[seat];
    if (!down) {
        if (two && *n && *n < HOLD) mm6_coop_beam_tap(seat);
        *n = 0;
        return;
    }
    if (fresh) {
        *n = 1;
        if (two && S.play && !s_tip_seen) { s_tip_seen = 1; s_tip = TIP_FRAMES; mm6_save_settings_store(); }
    } else if (*n && ++*n > need + PATIENCE) { *n = 0; return; }
    if (*n < need || !can_open()) return;
    *n = 0;
    S.open = 1; S.held = S.row = S.ask = 0;
    S.ours[seat] |= PAD_SELECT;
    W(SFX, SFX_OPEN);
}
void mm6_retry_input(uint8_t buttons[2])
{
    const int was = S.open;
    uint8_t pressed = 0;
    if (S.play) --S.play;
    for (int i = 0; i < 2; ++i) {
        const uint8_t now = i && !mm6_coop_enabled() ? 0 : buttons[i], fresh = (uint8_t)(now & ~S.was[i]);
        S.was[i] = now;
        if (was) { pressed |= fresh; S.ours[i] |= fresh; if (!(now & PAD_SELECT)) S.count[i] = 0; }
        else if (!S.open) select_button(i, now & PAD_SELECT, fresh & PAD_SELECT);
        S.ours[i] &= now;
        buttons[i] &= (uint8_t)~S.ours[i];
    }
    if (was && S.held && pressed) press(pressed);
}

/* ---- the picture ---- */
static void dot(uint32_t *out, int width, int x, int y, uint32_t c) { if (x >= 0 && x < width && y >= 0 && y < 240) out[y * width + x] = c; }
static void glyph(uint32_t *out, int width, int x, int y, const uint8_t g[8], uint32_t c)
{
    for (int j = 0; j < 8; ++j) for (int i = 0; i < 8; ++i) if (g[j] >> (7 - i) & 1) dot(out, width, x + i, y + j, c);
}
static void text(uint32_t *out, int width, int x, int y, const char *t, uint32_t c)     /* t: as mm6_tr gives it */
{
    int letter, mark;
    for (; (letter = mm6_lang_next(&t, &mark)) != 0; x += 8) {
        uint8_t g[8];
        if (letter < 128) letter = mm6_lang_wide(letter, mm6_options_glyph((char)letter, g));
        if (letter < 128) { if (mm6_options_glyph((char)letter, g)) glyph(out, width, x, y, g, c); }
        else mm6_words_dots(out, width, 240, x, y, (Mm6Letter)(letter | mark << 16), c);
    }
}
static const char *row_text(int row)
{
    static const char *const k_row[ROWS] = {"CONTINUE", "RETRY STAGE", "STAGE SELECT", "SAVE AND QUIT"};
    if (S.ask && row == S.row) return mm6_tr(mm6_megal_leave_cost() > 1 ? "END THE RUN?" : "LOSE A LIFE?");
    return row == CONTINUE ? mm6_tr_in("PAUSE", k_row[row]) : mm6_tr(k_row[row]);
}
/* the pause menu's frame (tiles $11-$18 of its set, 11:9000) round cols x rows cells at x, y; what is outside its lines stays */
static void box(uint32_t *out, int width, int x, int y, int cols, int rows)
{
    const uint32_t ink[3] = {0xFF000000u, cyc_render_color_value(0x20), mm6_menu_theme_line()};
    for (int r = 0; r < rows; ++r) for (int c = 0; c < cols; ++c) {
        const int edge = r == 0 ? c == 0 ? 0x11 : c == cols - 1 ? 0x13 : 0x12 : r == rows - 1 ? c == 0 ? 0x14 : c == cols - 1 ? 0x16 : 0x15 : c == 0 ? 0x17 : c == cols - 1 ? 0x18 : 0;
        for (int j = 0; j < 8; ++j) {
            const unsigned at = 0x9000u + 16u * (unsigned)edge + (unsigned)j;
            const int lo = edge ? mm6_controls_prg(0x11, at) : 0, hi = edge ? mm6_controls_prg(0x11, at + 8) : 0;
            for (int i = 0; i < 8; ++i) {
                const int v = (lo >> (7 - i) & 1) | (hi >> (7 - i) & 1) << 1;
                if (v < 3) dot(out, width, x + 8 * c + i, y + 8 * r + j, ink[v]);
            }
        }
    }
}
static int tip_shown(void) { return s_tip > 0 && s_tip_gap < TIP_GAP && !R(0xF0) && !mm6_weapons_menu_open() && !mm6_options_open(); }
int mm6_retry_paint(uint32_t *out, int width)
{
    static const uint8_t k_arrow[8] = {0x40, 0x60, 0x70, 0x78, 0x70, 0x60, 0x40, 0x00};
    const int window = S.open && S.held, tip = tip_shown();
    if (!window && !tip) return 0;
    if (!out) return 1;
    if (tip) {
        const char *t = mm6_tr("HOLD FOR RETRY MENU");
        const int n = mm6_lang_cells(t, 0), x = (width - 8 * n) / 2, y = 204;
        for (int j = -4; j < 12; ++j) for (int i = -6; i < 8 * n + 5; ++i) dot(out, width, x + i, y + j, 0xFF000000u);
        text(out, width, x, y, t, cyc_render_color_value(0x20));
    }
    if (!window) return 1;
    int n = 0;
    for (int r = 0; r < ROWS; ++r) { const int c = mm6_lang_cells(row_text(r), 0); if (c > n) n = c; }
    const int cols = n + 6, rows = 2 * ROWS + 3, x = (width - 8 * cols) / 2, y = (240 - 8 * rows) / 2;
    box(out, width, x, y, cols, rows);
    for (int r = 0; r < ROWS; ++r) {
        const int ty = y + 16 + 16 * r, at = S.row == r;
        const uint32_t c = cyc_render_color_value(at ? 0x28 : r == RETRY && !can_retry() ? 0x00 : 0x20);
        if (at) glyph(out, width, x + 16, ty, k_arrow, c);
        text(out, width, x + 32, ty, row_text(r), c);
    }
    return 1;
}
void mm6_retry_frame(void)
{
    s_tip_gap = S.play || S.open ? 0 : s_tip_gap + 1;
    if (tip_shown()) --s_tip;                                          /* (what he does not see is not counted) */
}

void mm6_retry_register(void)
{
    nes_mod_register_function_entry_plugin("mm6.retry.play", 0x924D, on_play);
    MM6_KEEP("retry", S);
}
