/* OPTIONS on the title screen: the launcher's gameplay settings, changed in the game.
 *
 * The title menu (mm6_save.c) has an OPTIONS row; choosing it draws this screen over the title while
 * MM6's title loop keeps running underneath. Every title frame the loop's newly pressed buttons ($42)
 * come here (mm6_save.c's hook at 3E:CEB9 hands them over and clears them, so the title acts on none
 * of them) and the attract-demo timer is held.
 *
 * The top row names the page ("< GAMEPLAY >", "< VIDEO >", ..): Left/Right/A on it, or SELECT anywhere, turns the page.
 *   GAMEPLAY: the gameplay mod features and their options, as the launcher's Mods page has them:
 *     the pause menu's weapon order, co-op, L/R weapons, no flicker, slowdown reduction. (Proto Man is bought in the
 *     shop: his mod is only on the launcher's Mods page, user 2026-12-22.)
 *   VIDEO: the window's display settings, as the runtime menu's Graphics rows and the launcher's
 *     Display page have them (screen mode, window size, integer scale, filter, CRT shader, VSync),
 *     crop left 8 px (blacks the left column MM1/MM2 stages show; not with widescreen), then
 *     widescreen and its aspect (a mod feature, kept with the picture settings).
 *   CONTROLS: button config for player 1 or 2: A, B, SELECT, START and the six game buttons (weapon
 *     L/R, buster, slide, tank, turbo fire: none until the player sets it, user 2027-01-02), each with its keyboard key and controller button; A on a row listens
 *     for the next key or button (cyc_mod_input_capture: the window binds it, swapping with the action
 *     that had it, and saves config.ini, as the launcher's Controls page does), DEFAULTS restores the
 *     player's bindings. Directions stay as set in the launcher (the left stick always steers too).
 *     Controller buttons are drawn as 16x16 sprites in an 8-bit style: a PlayStation pad's cross,
 *     circle, square and triangle in their colours, L1/R1/L2/R2/L3/R3, and the D-pad; any other pad
 *     gets A/B/X/Y in the usual colours and LB/RB/LT/RT. Glyph tiles live in the sprite table at
 *     $1C00-$1FFF and use all four sprite palettes ($0370-$037F); both are copied and put back.
 *   WEAPON WHEEL: the keys of the eight favorites, the favorite tool and the Mega Buster in hand (mm6_wheel.c). The
 *     right stick's directions are the favorites' whatever is set here, unless RIGHT STICK is off (issue 111).
 *   SHORTCUTS: what opens or does which part of the program (issue 111), changed here too (user, 2026-12-31): A listens for a
 *     key or for controller buttons held together; one that does something already is refused (cyc_shortcut_free). The defaults
 *     are the launcher's.
 *   While one of these three pages listens, Backspace takes the row's key and button away, as in the launcher (user, 2026-12-31);
 *     player 1's A stays: nobody could choose a row without it.
 *   CHEATS (user, 2026-12-27): ALL CHARACTERS lets PLAYER SELECT offer Proto Man and Bass without the shop, for every save
 *     slot (mm6_save.c's mm6_save_cheat). INFINITE HEALTH and INFINITE AMMO (issue 125), INFINITE LIVES (issue 133): mm6_cheats.c;
 *     INFINITE SCREWS (issue 133): mm6_shop.c. All of them off online.
 *   CREDITS (user, 2026-12-29): who made the remix and what it is built from (mm6_credits.inc); PAGE turns it.
 *   PRESENTATION (user, 2027-01-02): STYLE is the remix's own way (a random game's screens), one game's screens, or CUSTOM: then the rows under
 *     it choose the intro, the title, the weapon-get, save and game over screens; with another style they show what it gives (mm6_style.c).
 *   METER POSITION on VIDEO (user, 2027-01-02): REMIX or ORIGINAL (mm6_hud.c).
 *   LOCALIZATION and LANGUAGE on GAMEPLAY (user, 2026-12-31): MEGA MAN or ROCKMAN, English or Japanese (mm6_lang.c). Everything this screen writes goes
 *     through put_text, which asks for it in that language. Japanese letters get their tiles as they are drawn, behind the others; the
 *     words stand one row lower, so a kana's mark has the row above it, in the same colours.
 * A change is queued and applied at the frame's end (mm6_options_frame_end from the host's
 * frame_end). A mod row goes through cyc_mod_change_selection: the same commit the launcher and the
 * runtime menu make, so the choice is saved for the next run, and the plugins are activated again
 * (they take effect at once). Online that is refused and the header says so. A display row goes
 * through cyc_mod_video_set / _set_shader: the window applies it before its next present and saves
 * config.ini; online play allows it. The screen then reads every value back, since the mod runtime
 * may change related ones (co-op turns Proto Man on; it requires it). A headless run has no window:
 * its display rows read "--". The shader list is the bundled presets (CMakeLists.txt); a shader
 * chosen in the launcher from elsewhere reads CUSTOM until changed. Where the renderer cannot draw
 * shaders (not OpenGL) the choice is saved for the next launch and the header says so.
 *
 * Drawing: the title's BG pattern table ($0000-$0FFF), nametable 0 (CIRAM $000-$3FF) and the BG half
 * of MM6's palette buffer ($0360-$036F, uploaded when $46 is set) are copied on opening and put back
 * on leaving. In between, tile $00 is blank and $01.. hold the letters the screen uses: MM6's menu
 * font (PRG bank $11 $9000 + 16 * tile, one plane: '0'-'9' $01-$0A, 'A'-'Z' $20-$39) plus four drawn
 * here ('-', ':', '/', '>'), in colour 2. Each row sits on an even nametable row, so it has its own
 * attribute quadrant: palette 0 normal, 1 the cursor's row, 2 the page name, 3 a row that does not
 * apply (its feature is off or missing). The title's sprites (its cursor at $04CD, the (R)) are moved off
 * screen: the hook runs after 3F:E1DD has filled the OAM buffer $0200 for the next NMI's DMA.
 *
 * State: savestate record "mm6.options" (empty while closed; open: the cursor row and the copies). */
#include "mm6_zero.h"
#include "mm6_words.h"
#include "mm6_jukebox.h"
#include "mm6_upscreen.h"
#include "mm6_options.h"
#include "mm6_stats.h"
#include "mm6_net.h"
#include "mm6_lang.h"
#include "mm6_save.h"
#include "mm6_weapons.h"
#include "mm6_style.h"
#include "mm6_hud.h"
#include "mm6_menu_theme.h"
#include "mm6_proto.h"   /* mm6_controls_prg */
#include "cyc_core.h"
#include "cyc_input.h"
#include "cyc_mod.h"
#include "cyc_widescreen.h"
#include <stdbool.h>
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))

enum { PAD_A = 0x80, PAD_B = 0x40, PAD_SELECT = 0x20, PAD_START = 0x10, PAD_UP = 0x08, PAD_DOWN = 0x04, PAD_LEFT = 0x02,
       PAD_RIGHT = 0x01 };
enum { SFX_CURSOR = 0x32, SFX_OK = 0x33, CURSOR_Y = 0x04CD, PAL_BUF = 0x0360, PAL_DIRTY = 0x46 };
enum { CHR_BYTES = 0x1000, NT_BYTES = 0x400, PAL_BYTES = 16, HEAD_ROW = 2, FIRST_ROW = 4, LABEL_COL = 3,
       VALUE_COL = 19, MSG_FRAMES = 120 };

#define PROTO "mega-man-6-usa.character.protoman"
#define VIDEO_SHADER 100   /* Row.video: the shader row (the others are CYC_MOD_VIDEO_*) */
#define SORT 101           /* Row.video: the pause menu's weapon order (mm6_weapons.c) */
#define MOD (-1)           /* Row.video: a mod row */
#define CTRL_PLAYER 200    /* Row.video: CONTROLS rows (fallback = the cyc_mod_input action) */
#define CTRL_BUTTON 201
#define CTRL_RESET 202
#define SHORTCUT 120       /* SHORTCUTS (fallback = the CycShortcut) */
#define THEME 102          /* Row.video: the pause menu's colour, MM6's or his (mm6_menu_theme.c) */
#define THEME_RGB 103      /* .. its red, green, blue (fallback = which): 0-255 */
#define CHEAT_PLAYERS 104  /* CHEATS: Proto Man, Bass and Zero without the shop (mm6_save.c) */
#define WHEEL_STICK 105    /* WEAPON WHEEL: the right stick's directions (the engine's setting, config.ini) */
#define CHEAT_HEALTH 106   /* .. INFINITE HEALTH, INFINITE AMMO (mm6_cheats.c) */
#define CHEAT_AMMO 107
#define CHEAT_LIVES 108    /* .. INFINITE LIVES (mm6_cheats.c), INFINITE SCREWS (mm6_shop.c) */
#define CHEAT_SCREWS 109
#define CHEAT_ENEMIES 117  /* .. ONE-HIT ENEMIES, ONE-HIT BOSSES, MOON JUMP (mm6_cheats.c) */
#define CHEAT_BOSSES 118
#define CHEAT_JUMP 119
#define IS_CHEAT(r) ((r)->video == CHEAT_PLAYERS || ((r)->video >= CHEAT_HEALTH && (r)->video <= CHEAT_SCREWS) || ((r)->video >= CHEAT_ENEMIES && (r)->video <= CHEAT_JUMP))   /* (fallback = MM6_CHEAT_*) */
#define LANGUAGE 114       /* GAMEPLAY: what the texts are written in (mm6_lang.c) */
#define LOCALIZATION 115   /* and whose names and titles */
#define STYLE 122          /* PRESENTATION (mm6_style.c): whose screens; then each screen by itself (fallback = MM6_PART_*) */
#define SCREEN 123
#define METERS 121         /* where the meters are (mm6_hud.c) */
#define IS_LANG(r) ((r)->video == LANGUAGE || (r)->video == LOCALIZATION)
#define IS_MENU(r) (((r)->video >= SORT && (r)->video <= CHEAT_PLAYERS) || IS_CHEAT(r) || IS_LANG(r) || (r)->video == STYLE || (r)->video == SCREEN || (r)->video == METERS)   /* the remix's own settings */
#define STATS_VIEW 110     /* STATS rows (mm6_stats.c): which list, its page, whose (on the title: a save slot's) */
#define STATS_PAGE 111
#define STATS_SLOT 112
#define CREDITS_PAGE 113   /* CREDITS: its page */
#define IS_STATS(r) ((r)->video >= STATS_VIEW && (r)->video <= CREDITS_PAGE)   /* (rows that turn a list: s_stats) */
#define IS_CTRL(r) ((r)->video >= CTRL_PLAYER)
enum { PAGE_GAMEPLAY, PAGE_VIDEO, PAGE_CONTROLS, PAGE_MENU, PAGE_STATS, PAGE_CHEATS, PAGE_WHEEL, PAGE_CREDITS, PAGE_SHORTCUTS, PAGE_PRESENT, PAGES };   /* (savestates hold these) */
static const uint8_t k_page_order[PAGES] = {PAGE_GAMEPLAY, PAGE_PRESENT, PAGE_VIDEO, PAGE_CONTROLS, PAGE_WHEEL, PAGE_SHORTCUTS, PAGE_MENU, PAGE_STATS, PAGE_CHEATS, PAGE_CREDITS};
#define IS_BUTTONS_PAGE(p) ((p) == PAGE_CONTROLS || (p) == PAGE_WHEEL)
#define COOP "mega-man-6-usa.coop"

#define MAX_CHOICES 11
typedef struct {
    int page;
    const char *label;
    int sub;                  /* indented under the row above it (its feature's option) */
    int video;                /* MOD, a CYC_MOD_VIDEO_* setting or VIDEO_SHADER */
    const char *pkg, *feat;   /* mod rows */
    const char *opt;          /* NULL: the feature itself, OFF / ON */
    int count, fallback;      /* choices; the manifest default's index */
    const char *value[MAX_CHOICES], *name[MAX_CHOICES];
} Row;
#define G PAGE_GAMEPLAY, 
#define V PAGE_VIDEO, 
#define C PAGE_CONTROLS, 
#define M PAGE_MENU, 
#define T PAGE_STATS, 
#define H PAGE_CHEATS,
#define F PAGE_WHEEL, 
#define D PAGE_CREDITS,
#define K PAGE_SHORTCUTS,
#define P PAGE_PRESENT,
#define SHORT(label, shortcut) {K label, 0, SHORTCUT, NULL, NULL, NULL, 0, shortcut, {0}, {0}}
#define BUTTON(label, action) {C label, 0, CTRL_BUTTON, NULL, NULL, NULL, 0, action, {0}, {0}}
#define FAVORITE(label, action) {F label, 0, CTRL_BUTTON, NULL, NULL, NULL, 0, action, {0}, {0}}

static const Row k_rows[] = {
    {G "CO-OP", 0, MOD, COOP, "coop", NULL, 2, 0, {"0", "1"}, {"OFF", "ON"}},
    {G "VIEW", 1, MOD, COOP, "coop", "coop-view", 4, 0, {"shared", "split", "p1", "p2"},
     {"SHARED", "SPLIT", "PLAYER 1", "PLAYER 2"}},
    {G "PLAYER 1", 1, MOD, COOP, "coop", "player-one", 2, 0, {"megaman", "protoman"}, {"MEGA MAN", "PROTO MAN"}},
    {G "ROOM EXITS", 1, MOD, COOP, "coop", "wait-for-both", 2, 0, {"either", "both"}, {"EITHER LEADS", "WAIT FOR 2"}},
    {G "L/R WEAPONS", 0, MOD, "mega-man-6-usa.enhancement.weapons", "weapons", NULL, 2, 0, {"0", "1"}, {"OFF", "ON"}},
    {G "NO FLICKER", 0, MOD, "mega-man-6-usa.enhancement.noflicker", "noflicker", NULL, 2, 0, {"0", "1"}, {"OFF", "ON"}},
    {G "LESS SLOWDOWN", 0, MOD, "mega-man-6-usa.enhancement.slowdown", "slowdown", NULL, 2, 0, {"0", "1"}, {"OFF", "ON"}},
    {G "LOCALIZATION", 0, LOCALIZATION, NULL, NULL, NULL, 2, 0, {0}, {"MEGAMAN", "ROCKMAN"}},
    {G "LANGUAGE", 0, LANGUAGE, NULL, NULL, NULL, MM6_LANGS, 0, {0}, {"ENGLISH", "JAPANESE", "SPANISH LAT", "SPANISH SPAIN"}},
    /* their values: k_style, k_screen */
    {P "STYLE", 0, STYLE, NULL, NULL, NULL, 11, 0, {0}, {"REMIX", "MEGA MAN 1", "MEGA MAN 2", "MEGA MAN 3", "MEGA MAN 4", "MEGA MAN 5", "MEGA MAN 6", "MEGA MAN 7", "MEGA MAN 9", "MEGA MAN 10", "CUSTOM"}},
    {P "INTRO", 1, SCREEN, NULL, NULL, NULL, 9, MM6_PART_INTRO, {0}, {"RANDOM", "REMIX", "MEGA MAN 2", "MEGA MAN 4", "MEGA MAN 5", "MEGA MAN 6", "MEGA MAN 7", "MEGA MAN 9", "MEGA MAN 10", "NONE"}},   /* (NONE: a style's) */
    {P "TITLE", 1, SCREEN, NULL, NULL, NULL, 10, MM6_PART_TITLE, {0}, {"RANDOM", "MEGA MAN 1", "MEGA MAN 2", "MEGA MAN 3", "MEGA MAN 4", "MEGA MAN 5", "MEGA MAN 6", "MEGA MAN 7", "MEGA MAN 9", "MEGA MAN 10"}},
    {P "WEAPON GET", 1, SCREEN, NULL, NULL, NULL, 10, MM6_PART_WGET, {0}, {"RANDOM", "MATCH STAGE", "MEGA MAN 2", "MEGA MAN 3", "MEGA MAN 4", "MEGA MAN 5", "MEGA MAN 6", "MEGA MAN 7", "MEGA MAN 9", "MEGA MAN 10"}},
    {P "SAVE SCREEN", 1, SCREEN, NULL, NULL, NULL, 9, MM6_PART_SAVE, {0}, {"RANDOM", "MATCH STAGE", "MEGA MAN 1", "MEGA MAN 2", "MEGA MAN 3", "MEGA MAN 4", "MEGA MAN 5", "MEGA MAN 6", "MEGA MAN 9"}},
    {P "GAME OVER", 1, SCREEN, NULL, NULL, NULL, 9, MM6_PART_OVER, {0}, {"RANDOM", "MATCH STAGE", "MEGA MAN 1", "MEGA MAN 2", "MEGA MAN 3", "MEGA MAN 4", "MEGA MAN 5", "MEGA MAN 6", "MEGA MAN 9"}},
#if !defined(__ANDROID__) && !defined(__SWITCH__)   /* (always the whole screen) */
    {V "SCREEN", 0, CYC_MOD_VIDEO_FULLSCREEN, NULL, NULL, NULL, 3, 0, {0}, {"WINDOW", "FULLSCREEN", "EXCLUSIVE"}},
    {V "WINDOW SIZE", 1, CYC_MOD_VIDEO_WINDOW_SCALE, NULL, NULL, NULL, 8, 2, {0},
     {"1X", "2X", "3X", "4X", "5X", "6X", "7X", "8X"}},
#endif
    {V "INTEGER SCALE", 0, CYC_MOD_VIDEO_INTEGER_SCALE, NULL, NULL, NULL, 2, 1, {0}, {"OFF", "ON"}},
    {V "FILTER", 0, CYC_MOD_VIDEO_FILTER, NULL, NULL, NULL, 3, 0, {0}, {"NEAREST", "SMOOTH", "SHARP"}},
#if !defined(__ANDROID__) && !defined(__SWITCH__)   /* (the engine has the shaders on computers only) */
    /* value = the bundled preset's file (assets/shaders/, CMakeLists.txt); index count = CUSTOM */
    {V "CRT SHADER", 0, VIDEO_SHADER, NULL, NULL, NULL, 6, 0,
     {"", "CRT_Classic.glsl", "CRT_Curved.glsl", "CRT_Consumer_TV.glsl", "CRT_PVM.glsl", "Scanlines.glsl", NULL},
     {"OFF", "CLASSIC", "CURVED", "CONSUMER TV", "PVM", "SCANLINES", "CUSTOM"}},
#endif
    {V "VSYNC", 0, CYC_MOD_VIDEO_VSYNC, NULL, NULL, NULL, 2, 1, {0}, {"OFF", "ON"}},
    {V "CROP LEFT 8 PX", 0, CYC_MOD_VIDEO_CROP_LEFT, NULL, NULL, NULL, 2, 0, {0}, {"OFF", "ON"}},
    {V "WIDESCREEN", 0, MOD, CYC_WIDESCREEN_PACKAGE, CYC_WIDESCREEN_FEATURE, NULL, 2, 1, {"0", "1"}, {"OFF", "ON"}},
    {V "ASPECT", 1, MOD, CYC_WIDESCREEN_PACKAGE, CYC_WIDESCREEN_FEATURE, "aspect", 4, 0, {"fit", "16-9", "21-9", "32-9"},
     {"FIT", "16:9", "21:9", "32:9"}},
    {V "METER POSITION", 0, METERS, NULL, NULL, NULL, 2, 0, {0}, {"REMIX", "ORIGINAL"}},
    {C "PLAYER", 0, CTRL_PLAYER, NULL, NULL, NULL, 2, 0, {0}, {"1", "2"}},
    BUTTON("A", 0), BUTTON("B", 1), BUTTON("SELECT", 2), BUTTON("START", 3),
    BUTTON("PREV WEAPON", 8), BUTTON("NEXT WEAPON", 9), BUTTON("BUSTER", 10), BUTTON("SLIDE", 11), BUTTON("USE TANK", 12), BUTTON("TURBO FIRE", 23),
    {C "DEFAULTS", 0, CTRL_RESET, NULL, NULL, NULL, 0, 0, {0}, {0}},
    {M "WEAPON SORT", 0, SORT, NULL, NULL, NULL, 3, 0, {0}, {"BY GAME", "A-Z", "BY TYPE"}},
    {M "COLOR", 0, THEME, NULL, NULL, NULL, 2, 0, {0}, {"ORIGINAL", "CUSTOM"}},
    {M "RED", 1, THEME_RGB, NULL, NULL, NULL, 0, 0, {0}, {0}},
    {M "GREEN", 1, THEME_RGB, NULL, NULL, NULL, 0, 1, {0}, {0}},
    {M "BLUE", 1, THEME_RGB, NULL, NULL, NULL, 0, 2, {0}, {0}},
    {T "SHOW", 0, STATS_VIEW, NULL, NULL, NULL, STATS_VIEWS, 0, {0}, {"TOTALS", "DEATHS", "SHOTS", "WEAPON TIME", "STAGES"}},
    {T "PAGE", 0, STATS_PAGE, NULL, NULL, NULL, 0, 0, {0}, {0}},
    {T "SAVE SLOT", 0, STATS_SLOT, NULL, NULL, NULL, MM6_SAVE_SLOTS, 0, {0}, {"1", "2", "3"}},
    {F "PLAYER", 0, CTRL_PLAYER, NULL, NULL, NULL, 2, 0, {0}, {"1", "2"}},      /* the weapon wheel (mm6_wheel.c) */
    {F "RIGHT STICK", 0, WHEEL_STICK, NULL, NULL, NULL, 2, 1, {0}, {"OFF", "ON"}},
    FAVORITE("UP", 13), FAVORITE("UP RIGHT", 14), FAVORITE("RIGHT", 15), FAVORITE("DOWN RIGHT", 16), FAVORITE("DOWN", 17),
    FAVORITE("DOWN LEFT", 18), FAVORITE("LEFT", 19), FAVORITE("UP LEFT", 20), FAVORITE("TOOL", 21), FAVORITE("BUSTER", 22),
    {H "ALL CHARACTERS", 0, CHEAT_PLAYERS, NULL, NULL, NULL, 2, MM6_CHEAT_PLAYERS, {0}, {"OFF", "ON"}},
    {H "INFINITE HEALTH", 0, CHEAT_HEALTH, NULL, NULL, NULL, 2, MM6_CHEAT_HEALTH, {0}, {"OFF", "ON"}},
    {H "INFINITE AMMO", 0, CHEAT_AMMO, NULL, NULL, NULL, 2, MM6_CHEAT_AMMO, {0}, {"OFF", "ON"}},
    {H "INFINITE LIVES", 0, CHEAT_LIVES, NULL, NULL, NULL, 2, MM6_CHEAT_LIVES, {0}, {"OFF", "ON"}},
    {H "INFINITE SCREWS", 0, CHEAT_SCREWS, NULL, NULL, NULL, 2, MM6_CHEAT_SCREWS, {0}, {"OFF", "ON"}},
    {H "ONE-HIT ENEMIES", 0, CHEAT_ENEMIES, NULL, NULL, NULL, 2, MM6_CHEAT_ENEMIES, {0}, {"OFF", "ON"}},
    {H "ONE-HIT BOSSES", 0, CHEAT_BOSSES, NULL, NULL, NULL, 2, MM6_CHEAT_BOSSES, {0}, {"OFF", "ON"}},
    {H "MOON JUMP", 0, CHEAT_JUMP, NULL, NULL, NULL, 2, MM6_CHEAT_JUMP, {0}, {"OFF", "ON"}},
    {D "PAGE", 0, CREDITS_PAGE, NULL, NULL, NULL, 0, 0, {0}, {0}},
    SHORT("QUICK SAVE", CYC_SC_QUICK_SAVE), SHORT("QUICK LOAD", CYC_SC_QUICK_LOAD), SHORT("SAVE STATES", CYC_SC_STATE_MENU),
    SHORT("REWIND", CYC_SC_REWIND), SHORT("FAST FWD", CYC_SC_FAST_FORWARD), SHORT("SETTINGS", CYC_SC_MENU),
    SHORT("REPORT BUG", CYC_SC_BUG_REPORT), SHORT("SCREENSHOT", CYC_SC_SCREENSHOT),
#ifndef __SWITCH__
    SHORT("FULLSCREEN", CYC_SC_FULLSCREEN),
#endif
};
#undef G
#undef V
#undef C
#undef M
#undef T
#undef H
#undef F
#undef D
#undef K
#undef P
#undef SHORT
#undef BUTTON
#undef FAVORITE
#define OPTION_ROWS ((int)(sizeof k_rows / sizeof k_rows[0]))
/* [ZERO] the button that fires the Mega Buster swings his Z-Saber */
static const char *label_of(const Row *r) { return r->page == PAGE_CONTROLS && r->video == CTRL_BUTTON && r->fallback == 10 && mm6_zero_selected() ? "Z-SABER" : r->label; }
#define SHADER_DIR "assets/shaders/"
#define MAX_PAGE_ROWS 16

static const char *const k_pages[PAGES] = {"< GAMEPLAY >", "< VIDEO >", "< CONTROLS >", "< PAUSE MENU >", "< STATS >", "< CHEATS >", "< WEAPON WHEEL >", "< CREDITS >", "< SHORTCUTS >", "< PRESENTATION >"};
#ifdef __SWITCH__   /* (it has no keys: their column stays empty) */
enum { KEYS = 0 };
static const char *const k_shortcut_help[2][2] = {{"PRESS A TO CHANGE ONE.", ""}, {"ONE BUTTON, OR TWO", "HELD TOGETHER."}};
#else
enum { KEYS = 1 };
static const char *const k_shortcut_help[2][2] = {{"PRESS A TO CHANGE ONE.", "THEN BACKSPACE CLEARS IT."},
                                                  {"A KEY, OR TWO CONTROLLER", "BUTTONS HELD TOGETHER."}};   /* (while it listens) */
#endif
enum { CHEAT_LINES = 3 };   /* (what fits under eight of them) */
static const char *const k_cheat_help[MM6_CHEATS][CHEAT_LINES] = {   /* of the row the cursor is on */
    {"PLAY AS PROTO MAN, BASS OR", "ZERO WITHOUT BUYING THEM.", "CHOOSE THEM AS YOU START."},
    {"HITS NEVER WEAR YOU DOWN.", "PITS, SPIKES AND CRUSHING", "STILL COST A LIFE."},
    {"WEAPONS NEVER RUN OUT.", "", ""},
    {"DYING COSTS NO LIFE.", "THE GAME IS NEVER OVER.", ""},
    {"THE SHOP COSTS NOTHING.", "YOUR OWN SCREWS ARE KEPT.", ""},
    {"ANY HIT THAT HURTS", "DESTROYS AN ENEMY.", "SHIELDS STILL HELP THEM."},
    {"ANY HIT THAT HURTS EMPTIES", "THE BOSS'S ENERGY BAR.", "SOME HAVE MORE THAN ONE."},
    {"HOLD THE JUMP BUTTON", "TO KEEP RISING.", "LET GO TO FALL."},
};
enum { MSG_NONE, MSG_ONLINE, MSG_FAILED, MSG_NEXT_LAUNCH, MSG_PRESS, MSG_DEFAULTS, MSG_TAKEN, MSG_NEEDED };
static const char *const k_messages[] = {"", "NOT CHANGED ONLINE", "NOT CHANGED", "SHADER: NEXT LAUNCH",
                                         "PRESS A KEY OR BUTTON", "DEFAULTS SET", "ALREADY IN USE", "A IS NEEDED HERE"};
static const char *const k_lang_help[2 + MM6_LANGS][2] = {{"MEGA MAN, PROTO MAN, BASS.", ""}, {"JAPANESE NAMES AND TITLES.", ""}, {"ALL TEXTS IN ENGLISH.", ""}, {"ALL TEXTS IN JAPANESE.", ""},
    {"SPANISH, LATIN AMERICA.", ""}, {"SPANISH, SPAIN.", ""}};
static const char *const k_style_help[3] = {"A RANDOM GAME EACH TIME.", "THIS GAME'S SCREENS.", "CHOOSE EACH SCREEN."};
static const char *const k_screen_help[MM6_PARTS] = {"THE STORY BEFORE THE TITLE.", "THE SCREEN WITH THE MENU.", "THE SCREEN FOR A NEW WEAPON.", "THE SCREEN AFTER A BOSS.", "WHEN ALL LIVES ARE GONE."};
static const char *const k_meters_help[2] = {"YOURS LEFT, THE BOSS'S RIGHT.", "ALL AT THE LEFT."};
static const uint8_t k_style[11] = {MM6_STYLE_REMIX, 1, 2, 3, 4, 5, 6, 7, 9, 10, MM6_STYLE_CUSTOM};
static const uint8_t k_screen[MM6_PARTS][10] = {{MM6_SHOW_RANDOM, MM6_SHOW_REMIX, 2, 4, 5, 6, 7, 9, 10, MM6_SHOW_NONE}, {MM6_SHOW_RANDOM, 1, 2, 3, 4, 5, 6, 7, 9, 10},
    {MM6_SHOW_RANDOM, MM6_SHOW_STAGE, 2, 3, 4, 5, 6, 7, 9, 10}, {MM6_SHOW_RANDOM, MM6_SHOW_STAGE, 1, 2, 3, 4, 5, 6, 9}, {MM6_SHOW_RANDOM, MM6_SHOW_STAGE, 1, 2, 3, 4, 5, 6, 9}};
static const char k_clear_hint[] = "BACKSPACE CLEARS IT";   /* in EXIT's row, which does nothing while a page listens */
enum { KEY_COL = 15, PAD_COL = 24, SHORTCUT_COL = 22, CAPTURE_FRAMES = 600, GLYPH_ROWS = 12 };
enum { SPR_TILE = 0xC0, SPR_CHR = 0x1000 + SPR_TILE * 16, SPR_BYTES = 0x40 * 16, SPR_PAL = 0x0370 };

/* A page's rows, as the cursor counts them: 0 the page name, 1.. its options, then EXIT. */
static int s_page_row[PAGES][MAX_PAGE_ROWS];   /* index into k_rows */
static int s_page_count[PAGES];                /* options on the page */
static int page_rows(int page) { return s_page_count[page] + 2; }

typedef struct {
    uint8_t open, page, row, msg, msg_timer;
    int8_t pending_row, pending_value;   /* a change for frame_end: k_rows index (-1: none) */
    uint8_t player;                      /* CONTROLS: 0 player 1, 1 player 2 */
    uint16_t capture;                    /* CONTROLS, SHORTCUTS: frames left listening for a binding (0: not) */
    uint8_t reread;                      /* CONTROLS: redraw in this many frames (a reset lands) */
    uint8_t chr[CHR_BYTES], nt[NT_BYTES], pal[PAL_BYTES];
    uint8_t spr_chr[SPR_BYTES], spr_pal[PAL_BYTES];
    /* the save slot screen (mm6_options_show_slots): row 1-3 the slots, 4 BACK */
    uint8_t slots;                       /* 1 while the screen is the slot screen, not OPTIONS; [PSEL] 2 the list of players */
    uint8_t slot_continue, slot_used;    /* opened by CONTINUE; bit n-1: slot n has a save */
    uint8_t confirm;                     /* NEW GAME on a used slot: A again overwrites it */
    uint8_t taken;                       /* the slot chosen, for mm6_options_slot_taken (0 none) */
    char slot_text[3][24];
    /* over the pause menu (SELECT there): the mod rows rest (a change starts the mods again, in the middle of a stage), the
     * menu's sprites are kept, the pad comes from the host's input and the menu's loops see none of it */
    uint8_t game, held, sort;            /* on; the pad last frame; the order when it opened */
    uint8_t phase;                       /* the picture changes in the dark: 1, 2 opening, 3, 4 closing, 0 open */
    uint8_t oam[256];
} State;
typedef struct { uint8_t y, x, tile, pal; } Glyph;   /* a 16x16 glyph on screen (4 sprites) */
static Glyph s_glyph[GLYPH_ROWS];
static int s_glyphs, s_glyphs_stale = 1;
static State S = {.pending_row = -1};
static int s_closing;
static int s_hold, s_unsaved;       /* red, green, blue: frames Left / Right is down; changed, not in the file yet */
static void theme_store(void) { if (s_unsaved) mm6_save_settings_store(); s_unsaved = 0; }
static int s_value[OPTION_ROWS];   /* each row's value index, read back from the mod runtime */
static uint8_t s_tile[128];        /* character -> tile ($00 blank) */
static int s_stats[4];              /* STATS: the view, its page, the slot - 1; CREDITS: its page */
enum { STATS_ROW = 12, STATS_ROWS = 16 };
static int stats_step(void) { return mm6_lang() == MM6_LANG_JAPANESE ? 2 : 1; }   /* (kana fill their cells: every other row) */
#define STATS_LINES (STATS_ROWS / stats_step())
static int stats_pages(void) { const int n = mm6_stats_rows(s_stats[0]); return n > STATS_LINES ? (n + STATS_LINES - 1) / STATS_LINES : 1; }
static void stats_open(void) { mm6_stats_open(S.game ? 0 : s_stats[2] + 1); }
static int s_poke;                 /* load_font writes the glyphs (not when a savestate brings them) */

/* ---- values -------------------------------------------------------------- */
static void index_pages(void)
{
    if (s_page_count[0] || s_page_count[1]) return;
    for (int i = 0; i < OPTION_ROWS; ++i) {
        int p = k_rows[i].page;
        if (s_page_count[p] < MAX_PAGE_ROWS) s_page_row[p][s_page_count[p]++] = i;
    }
}
/* the cursor's row on the page -> k_rows index; -1 the page name, OPTION_ROWS EXIT */
static int row_index(int page, int row)
{
    if (row == 0) return -1;
    return row <= s_page_count[page] ? s_page_row[page][row - 1] : OPTION_ROWS;
}
static int feature_on(const Row *r)
{
    if (IS_CTRL(r)) return cyc_mod_input_family() >= 0;
    if (r->video == WHEEL_STICK) return cyc_mod_input_stick(-1) >= 0;
    if (r->video == VIDEO_SHADER || IS_MENU(r) || IS_STATS(r) || r->video == SHORTCUT) return 1;
    if (r->video != MOD) return cyc_mod_video_get(r->video) >= 0;
    return nes_mod_feature_selected(r->pkg, r->feat) != 0;
}
static int present(const Row *r)
{
    if (IS_CTRL(r)) return cyc_mod_input_family() >= 0;
    if (r->video == WHEEL_STICK) return cyc_mod_input_stick(-1) >= 0;
    if (IS_MENU(r) || IS_STATS(r) || r->video == SHORTCUT) return 1;
    if (r->video == VIDEO_SHADER) { char path[8]; return cyc_mod_video_shader(path, sizeof path); }
    if (r->video != MOD) return cyc_mod_video_get(r->video) >= 0;
    return nes_mod_feature_present(r->pkg, r->feat) != 0;
}
static const char *base_name(const char *path)
{
    const char *a = strrchr(path, '/'), *b = strrchr(path, '\\');
    if (b > a) a = b;
    return a ? a + 1 : path;
}
static void read_values(void)
{
    for (int i = 0; i < OPTION_ROWS; ++i) {
        const Row *r = &k_rows[i];
        if (IS_CTRL(r)) { s_value[i] = r->video == CTRL_PLAYER ? S.player : 0; continue; }
        if (IS_STATS(r)) { s_value[i] = s_stats[r->video - STATS_VIEW]; continue; }
        if (r->video == SORT) { s_value[i] = mm6_weapons_menu_view(-1); continue; }
        if (r->video == STYLE) { s_value[i] = 0; for (int k = 1; k < r->count; ++k) if (k_style[k] == mm6_style(-1)) s_value[i] = k; continue; }
        if (r->video == SCREEN) { s_value[i] = 0; for (int k = 1; k < 10 && r->name[k]; ++k) if (k_screen[r->fallback][k] == mm6_style_shows(r->fallback)) s_value[i] = k; continue; }
        if (r->video == METERS) { s_value[i] = !mm6_hud_remix(-1); continue; }
        if (r->video == THEME) { s_value[i] = mm6_menu_theme.on; continue; }
        if (r->video == WHEEL_STICK) { s_value[i] = cyc_mod_input_stick(-1) != 0; continue; }
        if (r->video == SHORTCUT) { s_value[i] = 0; continue; }
        if (IS_LANG(r)) { s_value[i] = r->video == LANGUAGE ? mm6_lang() : mm6_lang_rockman(); continue; }
        if (IS_CHEAT(r)) { s_value[i] = mm6_save_cheat(r->fallback, -1); continue; }
        if (r->video == THEME_RGB) { s_value[i] = mm6_menu_theme.rgb[r->fallback]; continue; }
        if (r->video == VIDEO_SHADER) {
            char path[512];
            s_value[i] = r->count;   /* CUSTOM */
            if (!cyc_mod_video_shader(path, sizeof path) || !path[0]) { s_value[i] = 0; continue; }
            for (int k = 1; k < r->count; ++k) if (!strcmp(base_name(path), r->value[k])) s_value[i] = k;
            continue;
        }
        if (r->video != MOD) {
            int v = cyc_mod_video_get(r->video);
            if (r->video == CYC_MOD_VIDEO_WINDOW_SCALE) v -= 1;   /* 1X is index 0 */
            s_value[i] = v >= 0 && v < r->count ? v : r->fallback;
            continue;
        }
        if (!r->opt) { s_value[i] = feature_on(r); continue; }
        char v[32];
        s_value[i] = r->fallback;
        if (nes_mod_option_value(r->pkg, r->feat, r->opt, v, sizeof v))
            for (int k = 0; k < r->count; ++k) if (!strcmp(v, r->value[k])) s_value[i] = k;
    }
}
/* a row the cursor can stop on: its feature is in the catalog and (an option) switched on;
 * the window size only while windowed */
static int row_live(int i)
{
    if (i < 0 || i >= OPTION_ROWS) return 1;
    const Row *r = &k_rows[i];
    if (r->video == SHORTCUT) return cyc_mod_input_family() >= 0;   /* (a run without a window has none) */
    if (S.game && (r->video == MOD || IS_LANG(r))) return 0;
    if (r->video == LOCALIZATION) return mm6_lang_rockman_can() && !mm6_net_locked();   /* (it needs the six Japanese games: the launcher's last row) */
    if (r->video == LANGUAGE) return !mm6_net_locked();                     /* (only Japanese needs them: it is passed over without) */
    if (r->video == THEME_RGB) return mm6_menu_theme.on;
    if (r->video == SCREEN) return mm6_style(-1) == MM6_STYLE_CUSTOM;
    if (r->video == STATS_PAGE) return stats_pages() > 1;
    if (r->video == STATS_SLOT) return !S.game;                           /* (over the pause menu: the game being played) */
    if (r->video == CYC_MOD_VIDEO_WINDOW_SCALE) return present(r) && cyc_mod_video_get(CYC_MOD_VIDEO_FULLSCREEN) == 0;
    /* the crop acts on the native-width picture only (cyc_sdl.c crop_left) */
    if (r->video == CYC_MOD_VIDEO_CROP_LEFT)
        return present(r) && !nes_mod_feature_selected(CYC_WIDESCREEN_PACKAGE, CYC_WIDESCREEN_FEATURE);
    return present(r) && (!r->opt || feature_on(r));
}

/* ---- drawing ------------------------------------------------------------- */
#define EXTRA_CHARS "-:/><+\\[];',.=`?%()"
static const uint8_t k_extra[][8] = {
    {0x00, 0x00, 0x00, 0x7C, 0x7C, 0x00, 0x00, 0x00},   /* - */
    {0x00, 0x30, 0x30, 0x00, 0x30, 0x30, 0x00, 0x00},   /* : */
    {0x06, 0x06, 0x0C, 0x18, 0x30, 0x60, 0x60, 0x00},   /* / */
    {0x40, 0x60, 0x70, 0x78, 0x70, 0x60, 0x40, 0x00},   /* > */
    {0x04, 0x0C, 0x1C, 0x3C, 0x1C, 0x0C, 0x04, 0x00},   /* < */
    {0x00, 0x18, 0x18, 0x7E, 0x7E, 0x18, 0x18, 0x00},   /* + */
    {0x60, 0x60, 0x30, 0x18, 0x0C, 0x06, 0x06, 0x00},   /* \ */
    {0x3C, 0x30, 0x30, 0x30, 0x30, 0x30, 0x3C, 0x00},   /* [ */
    {0x3C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x3C, 0x00},   /* ] */
    {0x00, 0x30, 0x30, 0x00, 0x30, 0x30, 0x60, 0x00},   /* ; */
    {0x18, 0x18, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00},   /* ' */
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x30, 0x60},   /* , */
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x30, 0x00},   /* . */
    {0x00, 0x00, 0x7C, 0x00, 0x7C, 0x00, 0x00, 0x00},   /* = */
    {0x30, 0x18, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00},   /* ` */
    {0x3C, 0x66, 0x06, 0x0C, 0x18, 0x00, 0x18, 0x00},   /* ? */
    {0x00, 0x62, 0x64, 0x08, 0x10, 0x26, 0x46, 0x00},   /* % */
    {0x0C, 0x18, 0x30, 0x30, 0x30, 0x18, 0x0C, 0x00},   /* ( */
    {0x30, 0x18, 0x0C, 0x0C, 0x0C, 0x18, 0x30, 0x00},   /* ) */
};
static int glyph(char c, uint8_t g[8])
{
    int t = c >= '0' && c <= '9' ? 1 + c - '0' : c >= 'A' && c <= 'Z' ? 0x20 + c - 'A' : -1;
    if (t >= 0) { for (int y = 0; y < 8; ++y) g[y] = (uint8_t)mm6_controls_prg(0x11, 0x9000u + 16u * (unsigned)t + (unsigned)y); return 1; }
    const char *extra = strchr(EXTRA_CHARS, c);
    if (!c || !extra) return 0;
    memcpy(g, k_extra[extra - EXTRA_CHARS], 8);
    return 1;
}
int mm6_options_glyph(char c, uint8_t g[8]) { return glyph(c, g); }
static void poke_tile(int t, const uint8_t g[8])
{
    for (int y = 0; y < 8; ++y) {
        cyc_mod_chr_poke((uint16_t)(t * 16 + y), 0);              /* colour 2: plane 1 only */
        cyc_mod_chr_poke((uint16_t)(t * 16 + 8 + y), g[y]);
    }
}
static void add_chars(const char *s, int *next)
{
    for (; *s; ++s) {
        unsigned char c = (unsigned char)*s;
        uint8_t g[8];
        if (c >= 128 || s_tile[c] || c == ' ' || !glyph((char)c, g)) continue;
        s_tile[c] = (uint8_t)(*next)++;
        if (s_poke) poke_tile(s_tile[c], g);
    }
}
static int s_ja_first, s_ja_next;     /* the tiles of letters that are not ASCII, from draw() to draw() */
static uint16_t s_ja[256];            /* tile -> its letter, or KEY_MARK + the mark */
enum { KEY_MARK = 1 };
static void load_font(int poke)
{
    static const uint8_t blank[8] = {0};
    int next = 1;
    s_poke = poke;
    memset(s_tile, 0, sizeof s_tile);
    if (poke) poke_tile(0, blank);
    add_chars(">EXIT", &next);
    for (unsigned m = 0; m < sizeof k_messages / sizeof k_messages[0]; ++m) add_chars(k_messages[m], &next);
    for (int p = 0; p < PAGES; ++p) add_chars(k_pages[p], &next);
    for (int i = 0; i < OPTION_ROWS; ++i) {
        add_chars(label_of(&k_rows[i]), &next);
        for (int k = 0; k <= k_rows[i].count && k < MAX_CHOICES; ++k)
            if (k_rows[i].name[k]) add_chars(k_rows[i].name[k], &next);
    }
    add_chars("--", &next);
    add_chars("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789" EXTRA_CHARS, &next);   /* key names */
    s_ja_first = s_ja_next = next;
}
static uint8_t tile_ja(int key)
{
    uint8_t g[8];
    for (int t = s_ja_first; t < s_ja_next; ++t) if (s_ja[t] == key) return (uint8_t)t;
    if (key <= KEY_MARK + MM6_MARK_HALF) mm6_lang_mark(key - KEY_MARK, 1, g);
    else if (!mm6_lang_glyph(key, g)) return 0;
    if (s_ja_next > 255) return 0;
    s_ja[s_ja_next] = (uint16_t)key;
    poke_tile(s_ja_next, g);
    return (uint8_t)s_ja_next++;
}
static int width(const char *s) { return mm6_lang_cells(mm6_tr(s), 0); }
static int text_row(int row) { return mm6_lang() == MM6_LANG_JAPANESE ? row | 1 : row; }
static void put_text(uint8_t *nt, int row, int col, const char *s)
{
    int c, mark;
    for (s = mm6_tr(s), row = text_row(row); col < 32 && (c = mm6_lang_next(&s, &mark)) != 0; ++col) {
        if (c < 128) c = mm6_lang_wide(c, s_tile[c] != 0);
        nt[row * 32 + col] = c < 128 ? s_tile[c] : tile_ja(c);
        if (mark) nt[(row - 1) * 32 + col] = tile_ja(KEY_MARK + mark);
    }
}
static void set_palette_row(uint8_t *nt, int row, int pal)
{
    for (int col = 0; col < 32; col += 2) {
        uint8_t *a = &nt[0x3C0 + (row / 4) * 8 + col / 4];
        int shift = ((row % 4) / 2) * 4 + ((col % 4) / 2) * 2;
        *a = (uint8_t)((*a & ~(3 << shift)) | (pal << shift));
    }
}
/* ---- credits --------------------------------------------------------------- */
enum { CREDITS_ROW = 10, CREDITS_LINES = 9 };   /* (every other row, as the options) */
static const struct { const char *what, *who; } k_credits[] = {
#include "mm6_credits.inc"
};
static void put_centered(uint8_t *nt, int line, const char *s, int len, int pal)
{
    char text[33];
    snprintf(text, sizeof text, "%.*s", len, s);
    put_text(nt, CREDITS_ROW + 2 * line, (32 - width(text)) / 2, text);
    set_palette_row(nt, CREDITS_ROW + 2 * line, pal);
}
/* draws page `page` (nt NULL: nothing) and returns how many there are: what in blue, who below it, a line free */
static int credits(uint8_t *nt, int page)
{
    int at = 0, line = 0;
    for (int i = 0; i < (int)(sizeof k_credits / sizeof k_credits[0]); ++i) {
        const char *who = k_credits[i].who;
        int need = who ? 2 : 1;
        for (const char *c = who; c && *c; ++c) need += *c == '\n';
        if (line && line + need > CREDITS_LINES) { ++at; line = 0; }
        if (nt && at == page) put_centered(nt, line, k_credits[i].what, 32, 2);
        ++line;
        while (who) {
            const char *end = strchr(who, '\n');
            if (line == CREDITS_LINES) { ++at; line = 0; }          /* (a list longer than a page) */
            if (nt && at == page) put_centered(nt, line, who, end ? (int)(end - who) : 32, 0);
            ++line;
            who = end ? end + 1 : NULL;
        }
        ++line;
    }
    return at + 1;
}
/* ---- controller glyphs (CONTROLS page) ------------------------------------- *
 * A 16x16 picture: '.' clear, 'b' the button's body, 'r' its rim (and a pill's text), 's' the symbol.
 * Sprite palettes: 0 cross / X, 1 circle / B, 2 square / Y, 3 triangle / A; colour 1 body, 2 rim,
 * 3 the symbol. */
enum { SDLB_A, SDLB_B, SDLB_X, SDLB_Y, SDLB_BACK, SDLB_GUIDE, SDLB_START, SDLB_LSTICK, SDLB_RSTICK, SDLB_LSHOULDER,
       SDLB_RSHOULDER, SDLB_UP, SDLB_DOWN, SDLB_LEFT, SDLB_RIGHT, SDLB_MISC1, SDLB_PADDLE1, SDLB_PADDLE2,
       SDLB_PADDLE3, SDLB_PADDLE4, SDLB_TOUCHPAD };   /* SDL_GameControllerButton (SDL2's stable values) */
/* What the buttons have on them where the pad is no PlayStation's. */
#ifdef __SWITCH__
#define N_BACK "MINUS"
#define N_START "PLUS"
#define N_LB "L"
#define N_RB "R"
#define N_LT "ZL"
#define N_RT "ZR"
#else
#define N_BACK "BACK"
#define N_START "START"
#define N_LB "LB"
#define N_RB "RB"
#define N_LT "LT"
#define N_RT "RT"
#endif
enum { SDLA_LX, SDLA_LY, SDLA_RX, SDLA_RY, SDLA_LT, SDLA_RT };   /* SDL_GameControllerAxis */
static const char *const k_round[16] = {   /* 14x14, a clear line above and below between rows */
    "................", "......rrrr......", "....rrbbbbrr....", "...rbbbbbbbbr...", "..rbbbbbbbbbbr..",
    "..rbbbbbbbbbbr..", ".rbbbbbbbbbbbbr.", ".rbbbbbbbbbbbbr.", ".rbbbbbbbbbbbbr.", ".rbbbbbbbbbbbbr.",
    "..rbbbbbbbbbbr..", "..rbbbbbbbbbbr..", "...rbbbbbbbbr...", "....rrbbbbrr....", "......rrrr......",
    "................",
};
static const char *const k_pill[16] = {
    "................", "................", "................", "..rrrrrrrrrrrr..", ".rbbbbbbbbbbbbr.",
    "rbbbbbbbbbbbbbbr", "rbbbbbbbbbbbbbbr", "rbbbbbbbbbbbbbbr", "rbbbbbbbbbbbbbbr", "rbbbbbbbbbbbbbbr",
    "rbbbbbbbbbbbbbbr", ".rbbbbbbbbbbbbr.", "..rrrrrrrrrrrr..", "................", "................",
    "................",
};
/* the PlayStation face symbols, drawn over k_round (rows 2-13) */
static const char *const k_face[4][12] = {
    {"................", "................", "....ss....ss....", "....sss..sss....", ".....ssssss.....", "......ssss......",
     "......ssss......", ".....ssssss.....", "....sss..sss....", "....ss....ss....", "................", "................"},
    {"................", "......ssss......", "....ssssssss....", "....ss....ss....", "...ss......ss...", "...ss......ss...",
     "...ss......ss...", "...ss......ss...", "....ss....ss....", "....ssssssss....", "......ssss......", "................"},
    {"................", "................", "....ssssssss....", "....ssssssss....", "....ss....ss....", "....ss....ss....",
     "....ss....ss....", "....ss....ss....", "....ssssssss....", "....ssssssss....", "................", "................"},
    {"................", ".......ss.......", "......ssss......", "......s..s......", ".....ss..ss.....", ".....s....s.....",
     "....ss....ss....", "....s......s....", "...ssssssssss...", "...ssssssssss...", "................", "................"},
};
/* 3x5 letters for pills and sticks */
static const char k_tiny_chars[] = "LRBT123Z";
static const char *const k_tiny[][5] = {
    {"x..", "x..", "x..", "x..", "xxx"}, {"xx.", "x.x", "xx.", "x.x", "x.x"}, {"xx.", "x.x", "xx.", "x.x", "xx."},
    {"xxx", ".x.", ".x.", ".x.", ".x."}, {".x.", "xx.", ".x.", ".x.", "xxx"}, {"xx.", "..x", ".x.", "x..", "xxx"},
    {"xx.", "..x", ".x.", "..x", "xx."}, {"xxx", "..x", ".x.", "x..", "xxx"},
};
enum { GLYPH_FACE, GLYPH_LETTER, GLYPH_PILL, GLYPH_STICK, GLYPH_DPAD };
typedef struct { int kind, arg, pal; const char *text; } GlyphSpec;

static void glyph_pixels(const GlyphSpec *g, uint8_t px[16][16])
{
    const char *const *base = g->kind == GLYPH_PILL ? k_pill : k_round;
    memset(px, 0, 256);
    if (g->kind == GLYPH_DPAD) {   /* the plus, its arm g->arg (0 up 1 down 2 left 3 right) lit */
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 16; ++x) {
#define IN_PLUS(X, Y) (((X) >= 5 && (X) <= 10 && (Y) >= 0 && (Y) <= 15) || ((Y) >= 5 && (Y) <= 10 && (X) >= 0 && (X) <= 15))
                if (!IN_PLUS(x, y)) continue;
                int edge = !IN_PLUS(x - 1, y) || !IN_PLUS(x + 1, y) || !IN_PLUS(x, y - 1) || !IN_PLUS(x, y + 1);
                int lit = (g->arg == 0 && y >= 1 && y <= 4) || (g->arg == 1 && y >= 11 && y <= 14) ||
                          (g->arg == 2 && x >= 1 && x <= 4) || (g->arg == 3 && x >= 11 && x <= 14);
                px[y][x] = edge ? 2 : lit && x >= 6 && x <= 9 ? 3 : lit && y >= 6 && y <= 9 ? 3 : 1;
#undef IN_PLUS
            }
        return;
    }
    for (int y = 0; y < 16; ++y)
        for (int x = 0; x < 16; ++x) px[y][x] = base[y][x] == 'b' ? 1 : base[y][x] == 'r' ? 2 : 0;
    if (g->kind == GLYPH_FACE)
        for (int y = 0; y < 12; ++y)
            for (int x = 0; x < 16; ++x) if (k_face[g->arg][y][x] == 's') px[y + 2][x] = 3;
    if (g->kind == GLYPH_LETTER) {   /* the menu font's letter, centred */
        uint8_t f[8];
        if (glyph(g->text[0], f))
            for (int y = 0; y < 8; ++y)
                for (int x = 0; x < 8; ++x) if (f[y] & (0x80 >> x)) px[y + 4][x + 5] = 3;
    }
    if (g->kind == GLYPH_PILL || g->kind == GLYPH_STICK)   /* two 3x5 letters in the rim colour */
        for (int c = 0; c < 2 && g->text[c]; ++c) {
            const char *k = strchr(k_tiny_chars, g->text[c]);
            if (!k) continue;
            for (int y = 0; y < 5; ++y)
                for (int x = 0; x < 3; ++x)
                    if (k_tiny[k - k_tiny_chars][y][x] == 'x') px[y + (g->kind == GLYPH_PILL ? 5 : 6)][x + 4 + 5 * c] = 2;
        }
}
static void poke_glyph(int tile, const GlyphSpec *g)
{
    uint8_t px[16][16];
    glyph_pixels(g, px);
    for (int t = 0; t < 4; ++t) {   /* top left, top right, bottom left, bottom right */
        int ox = (t & 1) * 8, oy = (t >> 1) * 8;
        for (int y = 0; y < 8; ++y) {
            uint8_t lo = 0, hi = 0;
            for (int x = 0; x < 8; ++x) {
                lo |= (uint8_t)((px[oy + y][ox + x] & 1) << (7 - x));
                hi |= (uint8_t)((px[oy + y][ox + x] >> 1) << (7 - x));
            }
            cyc_mod_chr_poke((uint16_t)(0x1000 + (tile + t) * 16 + y), lo);
            cyc_mod_chr_poke((uint16_t)(0x1000 + (tile + t) * 16 + 8 + y), hi);
        }
    }
}
/* A controller binding as a glyph (1) or as text (0, in out). */
static int pad_glyph(int pad, int family, GlyphSpec *g, char *out, size_t cap)
{
    int ps = CYC_PAD_FAMILY_IS_PS(family);
    static const char *const k_letter[4] = {"A", "B", "X", "Y"};
    static const int k_letter_pal[4] = {3, 1, 0, 2};          /* green, red, blue, yellow */
    memset(g, 0, sizeof *g);
    out[0] = 0;
    if (!pad) { snprintf(out, cap, "--"); return 0; }
    if (CYC_PAD_IS_BUTTON(pad)) {
        int b = pad - 1;
        if (b <= SDLB_Y) {
            if (ps) *g = (GlyphSpec){GLYPH_FACE, b, b, NULL};   /* cross circle square triangle */
            else *g = (GlyphSpec){GLYPH_LETTER, 0, k_letter_pal[b], k_letter[b]};
            return 1;
        }
        if (b >= SDLB_UP && b <= SDLB_RIGHT) { *g = (GlyphSpec){GLYPH_DPAD, b - SDLB_UP, 0, NULL}; return 1; }
        if (b == SDLB_LSHOULDER || b == SDLB_RSHOULDER) {
            *g = (GlyphSpec){GLYPH_PILL, 0, 0, b == SDLB_LSHOULDER ? (ps ? "L1" : N_LB) : (ps ? "R1" : N_RB)};
            return 1;
        }
        if (b == SDLB_LSTICK || b == SDLB_RSTICK) { *g = (GlyphSpec){GLYPH_STICK, 0, 0, b == SDLB_LSTICK ? "L3" : "R3"}; return 1; }
        const char *name = b == SDLB_BACK ? (family == CYC_PAD_FAMILY_PS5 ? "CREATE" : family == CYC_PAD_FAMILY_PS4 ? "SHARE" : ps ? "SELECT" : N_BACK)
                         : b == SDLB_START ? (ps && family != CYC_PAD_FAMILY_PS3 ? "OPTIONS" : ps ? "START" : N_START)
                         : b == SDLB_GUIDE ? (ps ? "PS" : "GUIDE") : b == SDLB_TOUCHPAD ? "TOUCHPAD"
                         : b == SDLB_MISC1 ? (ps ? "MIC" : "SHARE") : b >= SDLB_PADDLE1 && b <= SDLB_PADDLE4 ? "PADDLE" : "?";
        snprintf(out, cap, "%s", name);
        if (b >= SDLB_PADDLE1 && b <= SDLB_PADDLE4) snprintf(out, cap, "PADDLE%d", b - SDLB_PADDLE1 + 1);
        return 0;
    }
    if (CYC_PAD_IS_AXIS(pad)) {
        int axis = (pad - 100) / 2, pos = (pad - 100) & 1;
        if (axis == SDLA_LT || axis == SDLA_RT) {
            *g = (GlyphSpec){GLYPH_PILL, 0, 0, axis == SDLA_LT ? (ps ? "L2" : N_LT) : (ps ? "R2" : N_RT)};
            return 1;
        }
        snprintf(out, cap, "%s %s", axis <= SDLA_LY ? "LS" : "RS",
                 axis == SDLA_LX || axis == SDLA_RX ? (pos ? "RIGHT" : "LEFT") : (pos ? "DOWN" : "UP"));
        return 0;
    }
    snprintf(out, cap, "COMBO");   /* several buttons held together: the launcher shows them */
    return 0;
}
/* A shortcut's controller binding as text: "BACK+RB" (nine letters: the row ends there). */
static void chord_text(int pad, int family, char *out, size_t cap)
{
    static const char *const k_generic[] = {"A", "B", "X", "Y", N_BACK, "GUIDE", N_START, "L3", "R3", N_LB, N_RB};
    const int ps = CYC_PAD_FAMILY_IS_PS(family);
    size_t at = 0;
    GlyphSpec g;
    out[0] = 0;
    if (!CYC_PAD_IS_COMBO(pad) && !CYC_PAD_IS_BUTTON(pad)) {
        if (pad_glyph(pad, family, &g, out, cap) && g.text) snprintf(out, cap, "%s", g.text);   /* (LT, RT) */
        return;
    }
    const unsigned mask = CYC_PAD_IS_BUTTON(pad) ? 1u << (pad - 1) : (unsigned)(pad - 1000);
    for (int i = -1; i < 21 && at + 1 < cap; ++i) {                      /* BACK first, as the chords are held */
        const int b = i < 0 ? SDLB_BACK : i;
        if (!(mask >> b & 1) || i == SDLB_BACK) continue;
        const char *name = b >= SDLB_UP && b <= SDLB_RIGHT ? (const char *const[]){"UP", "DOWN", "LEFT", "RIGHT"}[b - SDLB_UP] : b <= SDLB_RSHOULDER ? k_generic[b] : "?";
        if (ps) switch (b) {
            case SDLB_A: name = "X"; break;       /* cross, circle, square, triangle: no letters for them */
            case SDLB_B: name = "O"; break;
            case SDLB_X: name = "SQ"; break;
            case SDLB_Y: name = "TRI"; break;
            case SDLB_BACK: name = family == CYC_PAD_FAMILY_PS5 ? "CREATE" : family == CYC_PAD_FAMILY_PS4 ? "SHARE" : "SELECT"; break;
            case SDLB_START: name = family == CYC_PAD_FAMILY_PS3 ? "START" : "OPT"; break;
            case SDLB_LSHOULDER: name = "L1"; break;
            case SDLB_RSHOULDER: name = "R1"; break;
            default: break;
        }
        const int n = snprintf(out + at, cap - at, "%s%s", at ? "+" : "", name);
        if (n > 0) at += (size_t)n;
    }
}
/* A key's name in the screen's letters: upper case, LEFT/RIGHT/KEYPAD shortened, nine at most. */
static void key_text(int key, char *out, size_t cap)
{
    char name[64];
    if (!KEYS) { out[0] = 0; return; }
    if (!key || !cyc_mod_input_key_name(key, name, sizeof name) || !name[0] || !strcmp(name, "None")) {
        snprintf(out, cap, "--");
        return;
    }
    static const struct { const char *from, *to; } k_short[] = {
        {"Left ", "L"}, {"Right ", "R"}, {"Keypad ", "KP "}, {"Backspace", "BACKSPC"}, {"CapsLock", "CAPS"},
    };
    char buf[64] = "";
    const char *src = name;
    for (unsigned i = 0; i < sizeof k_short / sizeof k_short[0]; ++i) {
        size_t n = strlen(k_short[i].from);
        if (!strncmp(src, k_short[i].from, n)) { snprintf(buf, sizeof buf, "%s%s", k_short[i].to, src + n); src = buf; break; }
    }
    size_t n = 0;
    for (; *src && n + 1 < cap && n < 9; ++src, ++n) {
        char c = *src >= 'a' && *src <= 'z' ? (char)(*src - 32) : *src;
        uint8_t g[8];
        out[n] = c == ' ' || glyph(c, g) ? c : '?';
    }
    out[n] = 0;
}
static void set_sprite_palette(void)
{
    int ps = CYC_PAD_FAMILY_IS_PS(cyc_mod_input_family());
    /* body dark grey, rim light grey, symbol: PlayStation blue / red / pink / green,
     * other pads X blue / B red / Y yellow / A green */
    const uint8_t sym[4] = {0x21, 0x16, (uint8_t)(ps ? 0x24 : 0x28), 0x2A};
    for (int p = 0; p < 4; ++p) {
        const uint8_t c[4] = {0x0F, 0x2D, 0x3D, sym[p]};
        for (int k = 0; k < 4; ++k) if (R(SPR_PAL + 4 * p + k) != c[k]) { W(SPR_PAL + 4 * p + k, c[k]); W(PAL_DIRTY, 1); }
    }
}
/* the glyph sprites, after 3F:E1DD's OAM fill (which this screen hides) */
static void show_glyphs(void)
{
    for (int i = 0; i < s_glyphs; ++i) {
        const Glyph *g = &s_glyph[i];
        for (int t = 0; t < 4; ++t) {
            unsigned o = 0x0200 + 16u * (unsigned)i + 4u * (unsigned)t;
            W(o, g->y - 1 + (t >> 1) * 8);
            W(o + 1, g->tile + t);
            W(o + 2, g->pal);
            W(o + 3, g->x + (t & 1) * 8);
        }
    }
}

enum { SLOT_ROW0 = 7, SLOT_STEP = 4, SLOT_LABEL = 6, SLOT_TEXT = 15, SLOT_BACK = 4 };
static int slot_live(int row) { return row == SLOT_BACK || (S.slots < 2 && !S.slot_continue) || (S.slot_used >> (row - 1) & 1); }
static void draw_slots(void)
{
    uint8_t nt[NT_BYTES] = {0};
    char head[128];
    if (S.confirm) snprintf(head, sizeof head, mm6_tr("OVERWRITE SLOT %d? PRESS A"), S.row);
    else snprintf(head, sizeof head, "%s", S.slots == 2 ? "PLAYER SELECT" : S.slot_continue ? "CONTINUE" : "NEW GAME");
    put_text(nt, HEAD_ROW + 1, (32 - width(head)) / 2, head);
    set_palette_row(nt, HEAD_ROW + 1, 2);
    for (int n = 1; n <= SLOT_BACK; ++n) {
        int row = SLOT_ROW0 + SLOT_STEP * (n - 1);
        if (n == SLOT_BACK) put_text(nt, row, SLOT_LABEL, "BACK");
        else if (S.slots == 2) put_text(nt, row, SLOT_LABEL, S.slot_text[n - 1]);
        else {
            char label[64];
            int won, of;
            snprintf(label, sizeof label, mm6_tr("SLOT %d"), n);
            put_text(nt, row, SLOT_LABEL, label);
            if (sscanf(S.slot_text[n - 1], "%d/%d BOSSES", &won, &of) == 2) snprintf(label, sizeof label, mm6_tr("%d/%d BOSSES"), won, of);
            else snprintf(label, sizeof label, "%s", S.slot_text[n - 1]);
            put_text(nt, row, SLOT_TEXT, label);
        }
        if (n == S.row) put_text(nt, row, SLOT_LABEL - 2, ">");
        set_palette_row(nt, row, n == S.row ? 1 : slot_live(n) ? 0 : 3);
    }
    cyc_mod_ciram_upload(0, nt, sizeof nt);
}
static int s_stale;                   /* a savestate brought the screen: maybe in another language, or another version's tiles */
static void draw(void)
{
    s_ja_next = s_ja_first;
    if (S.slots) { draw_slots(); return; }
    uint8_t nt[NT_BYTES] = {0};
    const char *head = S.capture ? k_messages[MSG_PRESS] : S.msg_timer ? k_messages[S.msg] : k_pages[S.page];
    int family = cyc_mod_input_family();
    const int wide = width(head), left = (32 - wide) / 2;
    put_text(nt, HEAD_ROW, left, head);
    if (!S.capture && !S.msg_timer) { put_text(nt, HEAD_ROW, left - 2, "L"); put_text(nt, HEAD_ROW, left + wide + 1, "R"); }   /* they turn the page */
    set_palette_row(nt, HEAD_ROW, S.row == 0 ? 1 : 2);
    s_glyphs = 0;
    s_glyphs_stale = 0;
    if (IS_BUTTONS_PAGE(S.page)) set_sprite_palette();
    for (int n = 1; n < page_rows(S.page); ++n) {
        int i = row_index(S.page, n), row = FIRST_ROW + 2 * (n - 1);
        if (i == OPTION_ROWS) put_text(nt, row, LABEL_COL, S.capture ? KEYS ? k_clear_hint : "" : "EXIT");
        else if (k_rows[i].video == CTRL_BUTTON) {
            const Row *r = &k_rows[i];
            int key = 0, pad = 0;
            char text[24];
            GlyphSpec g;
            put_text(nt, row, LABEL_COL, label_of(r));
            if (!present(r)) { put_text(nt, row, KEY_COL, KEYS ? "--" : ""); put_text(nt, row, PAD_COL, "--"); }
            else if (S.capture && n == S.row) { put_text(nt, row, KEY_COL, KEYS ? "?" : ""); put_text(nt, row, PAD_COL, "?"); }
            else {
                cyc_mod_input_binding(S.player, r->fallback, &key, &pad);
                key_text(key, text, sizeof text);
                put_text(nt, row, KEY_COL, text);
                if (!pad && S.page == PAGE_WHEEL) put_text(nt, row, PAD_COL, r->fallback <= 20 && cyc_mod_input_stick(-1) ? "R STICK" : "--");
                else if (pad_glyph(pad, family, &g, text, sizeof text) && s_glyphs < GLYPH_ROWS) {
                    Glyph *o = &s_glyph[s_glyphs];
                    o->tile = (uint8_t)(SPR_TILE + 4 * s_glyphs);
                    o->x = PAD_COL * 8;
                    o->y = (uint8_t)(text_row(row) * 8 - 4);
                    o->pal = (uint8_t)g.pal;
                    poke_glyph(o->tile, &g);
                    ++s_glyphs;
                } else put_text(nt, row, PAD_COL, text);
            }
        } else if (k_rows[i].video == SHORTCUT) {
            int key = 0, pad = 0;
            char text[24] = "--";
            put_text(nt, row, LABEL_COL, label_of(&k_rows[i]));
            if (S.capture && n == S.row) { put_text(nt, row, KEY_COL, KEYS ? "?" : ""); put_text(nt, row, SHORTCUT_COL, "?"); }
            else if (cyc_mod_input_shortcut(k_rows[i].fallback, &key, &pad)) {
                key_text(key, text, sizeof text);
                put_text(nt, row, KEY_COL, text);
                chord_text(pad, family, text, sizeof text);
                put_text(nt, row, SHORTCUT_COL, text[0] ? text : "--");
            } else put_text(nt, row, KEY_COL, text);
        } else {
            const Row *r = &k_rows[i];
            put_text(nt, row, LABEL_COL + (r->sub ? 2 : 0), label_of(r));
            if (r->video == THEME_RGB || r->video == STATS_PAGE || r->video == CREDITS_PAGE) {
                char n3[24];
                if (r->video != THEME_RGB) snprintf(n3, sizeof n3, "%d/%d", s_value[i] + 1, r->video == STATS_PAGE ? stats_pages() : credits(NULL, 0));
                else snprintf(n3, sizeof n3, "%d", s_value[i]);
                put_text(nt, row, VALUE_COL, n3);
            } else if (r->video == STATS_SLOT && S.game) put_text(nt, row, VALUE_COL, "THIS GAME");
            else if (r->video != CTRL_RESET)
                put_text(nt, row, r->video == CTRL_PLAYER ? KEY_COL : VALUE_COL, present(r) ? r->name[s_value[i]] : "--");
        }
        if (n == S.row) put_text(nt, row, LABEL_COL - 2, ">");
        set_palette_row(nt, row, n == S.row ? 1 : i == OPTION_ROWS && S.capture ? 2 : row_live(i) || (i < OPTION_ROWS && k_rows[i].video == SHORTCUT) ? 0 : 3);
    }
    const int on = row_index(S.page, S.row);
    if (S.page == PAGE_CHEATS && on >= 0 && on < OPTION_ROWS)       /* (not on the page's name) */
        for (int n = 0; n < CHEAT_LINES; ++n) {
            const int row = FIRST_ROW + 2 * page_rows(PAGE_CHEATS) + 2 * n;
            put_text(nt, row, LABEL_COL, k_cheat_help[k_rows[on].fallback][n]);
            set_palette_row(nt, row, 2);
        }
    if (on >= 0 && on < OPTION_ROWS && IS_LANG(&k_rows[on])) {
        for (int n = 0; n < 2; ++n) {
            const int row = FIRST_ROW + 2 * page_rows(S.page) + 2 * n;
            put_text(nt, row, LABEL_COL, k_lang_help[k_rows[on].video == LANGUAGE ? 2 + mm6_lang() : mm6_lang_rockman()][n]);
            set_palette_row(nt, row, 2);
        }
    }
    if (on >= 0 && on < OPTION_ROWS && (k_rows[on].video == STYLE || k_rows[on].video == SCREEN || k_rows[on].video == METERS)) {
        const Row *const r = &k_rows[on];
        put_text(nt, FIRST_ROW + 2 * page_rows(S.page), LABEL_COL, r->video == SCREEN ? k_screen_help[r->fallback] : r->video == METERS ? k_meters_help[s_value[on]]
            : k_style_help[!s_value[on] ? 0 : s_value[on] < r->count - 1 ? 1 : 2]);
        set_palette_row(nt, FIRST_ROW + 2 * page_rows(S.page), 2);
    }
    if (S.page == PAGE_SHORTCUTS)
        for (int n = 0; n < 2; ++n) {
            const int row = FIRST_ROW + 2 * page_rows(PAGE_SHORTCUTS) + 2 * n;
            put_text(nt, row, LABEL_COL, k_shortcut_help[S.capture != 0][n]);
            set_palette_row(nt, row, 2);
        }
    if (S.page == PAGE_CREDITS) credits(nt, s_stats[3]);
    if (S.page == PAGE_STATS) {
        const int rows = mm6_stats_rows(s_stats[0]);
        for (int n = 0; n < STATS_LINES; ++n) {
            char left[32], right[16];
            mm6_stats_row(s_stats[0], s_stats[1] * STATS_LINES + n, left, right);
            put_text(nt, STATS_ROW + stats_step() * n, 2, left);
            put_text(nt, STATS_ROW + stats_step() * n, 30 - width(right), right);
        }
        if (!rows) put_text(nt, STATS_ROW + 2, 9, "NOTHING YET");
    }
    cyc_mod_ciram_upload(0, nt, sizeof nt);
}
static void set_palette(void)
{
    static const uint8_t pal[PAL_BYTES] = {0x0F, 0x0F, 0x30, 0x0F,    /* rows */
                                           0x0F, 0x0F, 0x28, 0x0F,    /* the cursor's row */
                                           0x0F, 0x0F, 0x21, 0x0F,    /* header */
                                           0x0F, 0x0F, 0x00, 0x0F};   /* rows that do not apply */
    for (int i = 0; i < PAL_BYTES; ++i) W(PAL_BUF + i, pal[i]);
    W(PAL_DIRTY, 1);
}

static void move(int step);
static void close_screen(void);
/* ---- open / close -------------------------------------------------------- */
int mm6_options_open(void) { return S.open || mm6_jukebox_is_open() || mm6_upscreen_is_open(); }   /* [JB] a screen of ours is over the title (or the pause menu) */
static int copy_title(void)
{
    size_t len = 0;
    const uint8_t *chr = cyc_chr_ram(&len), *ci;
    if (!chr || len < SPR_CHR + SPR_BYTES) { fprintf(stderr, "[options] no CHR RAM to draw in\n"); return 0; }
    memcpy(S.chr, chr, CHR_BYTES);
    memcpy(S.spr_chr, chr + SPR_CHR, SPR_BYTES);
    ci = cyc_ppu_ciram(&len);
    if (!ci || len < NT_BYTES) return 0;
    memcpy(S.nt, ci, NT_BYTES);
    mm6_words_aside();
    for (int i = 0; i < PAL_BYTES; ++i) S.pal[i] = R(PAL_BUF + i);
    for (int i = 0; i < PAL_BYTES; ++i) S.spr_pal[i] = R(SPR_PAL + i);
    return 1;
}
void mm6_options_show(void)
{
    if (mm6_net_locked()) return;                /* (it shows this computer's own settings and statistics, in the picture both play on) */
    if (!copy_title()) return;
    index_pages();
    S.open = 1; S.slots = 0; S.game = 0; S.page = PAGE_GAMEPLAY; S.row = 1; S.msg_timer = 0; S.pending_row = -1;
    S.capture = 0; S.reread = 0;
    s_stats[1] = s_stats[3] = 0; s_stats[2] = mm6_save_newest() - 1; stats_open();
    read_values();
    load_font(1);
    set_palette();
    draw();
}
static void dark(void)
{
    for (int i = 0; i < 2 * PAL_BYTES; ++i) W(PAL_BUF + i, 0x0F);
    W(PAL_DIRTY, 1);
}
void mm6_options_show_game(void)
{
    if (S.open || mm6_net_locked() || !copy_title()) return;
    index_pages();
    for (int i = 0; i < 256; ++i) S.oam[i] = R(0x0200 + i);
    S.open = 1; S.slots = 0; S.game = 1; S.page = PAGE_MENU; S.msg_timer = 0; S.pending_row = -1; S.capture = 0; S.reread = 0;
    s_stats[1] = s_stats[3] = 0; stats_open();
    S.held = 0xFF; S.sort = (uint8_t)mm6_weapons_menu_view(-1);
    S.row = 0; move(1);
    dark(); S.phase = 1;
}
static void game_phase(void)                 /* tiles are there at once, colours and sprites a frame later */
{
    switch (S.phase) {
    case 1:
        for (int i = 0; i < 64; ++i) W(0x0200 + 4 * i, 0xF8);
        S.phase = 2;
        return;
    case 2:
        read_values(); load_font(1); draw(); set_palette();
        S.phase = 0;
        return;
    case 3: S.phase = 4; return;
    default: S.phase = 0; s_closing = 1; close_screen(); s_closing = 0;
    }
}
int mm6_options_game_input(uint8_t *pad)
{
    if (!S.open || !S.game) return 0;
    const uint8_t fresh = (uint8_t)(*pad & ~S.held);
    S.held = *pad;
    *pad = 0;
    if (S.phase) game_phase();
    else { mm6_options_title_frame(fresh); if (!S.open) { S.open = 1; S.phase = 3; dark(); for (int i = 0; i < 64; ++i) W(0x0200 + 4 * i, 0xF8); } }
    return !S.open && S.sort != mm6_weapons_menu_view(-1);
}
void mm6_options_show_slots(int from_continue, const char *const text[3], unsigned used, int row)
{
    if (!copy_title()) return;
    index_pages();
    S.open = 1; S.slots = 1; S.game = 0; S.slot_continue = (uint8_t)(from_continue != 0); S.slot_used = (uint8_t)(used & 7);
    S.confirm = 0; S.taken = 0; S.row = (uint8_t)(row >= 1 && row <= 3 ? row : 1);
    S.msg_timer = 0; S.pending_row = -1; S.capture = 0; S.reread = 0;
    for (int i = 0; i < 3; ++i) snprintf(S.slot_text[i], sizeof S.slot_text[i], "%s", text[i] ? text[i] : "");
    if (!slot_live(S.row)) S.row = SLOT_BACK;
    load_font(1);
    set_palette();
    draw();
}
/* [PSEL] the players as a list (mm6_psel.c's screen needs MM10's files): bit n of mask: character n; row SLOT_BACK or B: back */
static int s_player;                         /* what it chose: 1-3 the character + 1, SLOT_BACK, 0 nothing */
void mm6_options_show_players(int mask, int who)
{
    static const char *const k_name[3] = {"MEGA MAN", "PROTO MAN", "BASS"}, *text[3];   /* ([ZERO] he is on mm6_psel.c's screen only) */
    for (int i = 0; i < 3; ++i) text[i] = mask >> i & 1 ? k_name[i] : "";
    mm6_options_show_slots(1, text, (unsigned)mask, who + 1);
    if (!S.open) return;
    S.slots = 2;
    s_player = 0;
    draw();
}
int mm6_options_player_taken(void) { const int n = s_player; s_player = 0; return n; }
int mm6_options_slot_taken(void)
{
    int n = S.taken;
    S.taken = 0;
    return n;
}
static void close_screen(void)
{
    theme_store();
    if (S.capture) cyc_mod_input_capture_cancel();
    S.capture = 0;
    if (S.game && S.open && !s_closing) { S.open = 0; return; }   /* (mm6_options_game_input: in the dark first) */
    for (int i = 0; i < CHR_BYTES; ++i) cyc_mod_chr_poke((uint16_t)i, S.chr[i]);
    for (int i = 0; i < SPR_BYTES; ++i) cyc_mod_chr_poke((uint16_t)(SPR_CHR + i), S.spr_chr[i]);
    cyc_mod_ciram_upload(0, S.nt, NT_BYTES);
    mm6_words_back();
    for (int i = 0; i < PAL_BYTES; ++i) W(PAL_BUF + i, S.pal[i]);
    for (int i = 0; i < PAL_BYTES; ++i) W(SPR_PAL + i, S.spr_pal[i]);
    if (S.game) for (int i = 0; i < 256; ++i) W(0x0200 + i, S.oam[i]);
    s_glyphs = 0;
    W(PAL_DIRTY, 1);
    S.open = 0; S.slots = 0; S.confirm = 0; S.pending_row = -1;
}

/* ---- input --------------------------------------------------------------- */
/* red, green, blue: one step a press; held, a step every other frame, then four */
static int theme_frame(const Row *r, uint8_t pressed)
{
    const uint8_t held = (uint8_t)((S.game ? S.held : R(0x40) | pressed) & (PAD_LEFT | PAD_RIGHT));
    if (!held || held == (PAD_LEFT | PAD_RIGHT)) { s_hold = 0; theme_store(); return 0; }
    ++s_hold;
    if (!(pressed & held) && (s_hold < 20 || s_hold & 1)) return 0;
    const int step = s_hold > 60 ? 4 : 1, v = mm6_menu_theme.rgb[r->fallback] + (held & PAD_LEFT ? -step : step), n = v < 0 ? 0 : v > 255 ? 255 : v;
    if (n == mm6_menu_theme.rgb[r->fallback]) return 0;
    mm6_menu_theme.rgb[r->fallback] = (uint8_t)n;
    s_unsaved = 1;
    if (pressed & held) W(0x00DC, SFX_CURSOR);
    read_values();
    return 1;
}
int mm6_options_paint(uint32_t *out, int width, int origin)
{
    if (!S.open || S.slots || S.phase || S.page != PAGE_MENU) return 0;
    if (out) mm6_menu_theme_preview(out, width, origin + 64, (FIRST_ROW + 2 * (s_page_count[PAGE_MENU] + 1)) * 8 + 8);
    return 1;
}
static void move(int step)
{
    int row = S.row, rows = page_rows(S.page);
    for (int n = 0; n < rows; ++n) {
        row = (row + step + rows) % rows;
        if (row_live(row_index(S.page, row))) break;
    }
    S.row = (uint8_t)row;
}
static void turn_page(int step)
{
    int at = 0;
    while (k_page_order[at] != S.page) ++at;
    S.page = k_page_order[(at + step + PAGES) % PAGES];
    if (S.row) { S.row = 0; move(1); }   /* the page's first live option (the page name if none) */
}
/* the slot screen: Up/Down move (past CONTINUE's empty slots), A / START take a slot (NEW GAME on a used
 * one asks first: A again), BACK or B returns to the title */
static void slot_frame(uint8_t pressed)
{
    if (pressed & PAD_B || (pressed & (PAD_A | PAD_START) && S.row == SLOT_BACK)) {
        if (S.slots == 2) s_player = SLOT_BACK;               /* [PSEL] */
        W(0x00DC, SFX_OK);
        close_screen();
        return;
    }
    if (pressed & (PAD_UP | PAD_DOWN)) {
        int row = S.row;
        for (int n = 0; n < SLOT_BACK; ++n) {
            row = (row - 1 + (pressed & PAD_UP ? SLOT_BACK - 1 : 1)) % SLOT_BACK + 1;
            if (slot_live(row)) break;
        }
        S.row = (uint8_t)row; S.confirm = 0;
        W(0x00DC, SFX_CURSOR);
        draw();
    } else if (pressed & (PAD_A | PAD_START)) {
        if (!S.slot_continue && (S.slot_used >> (S.row - 1) & 1) && !S.confirm) {
            S.confirm = 1;
            W(0x00DC, SFX_CURSOR);
            draw();
            return;
        }
        int n = S.row, players = S.slots == 2;
        W(0x00DC, SFX_OK);
        close_screen();
        if (players) s_player = n; else S.taken = (uint8_t)n;
    }
}
void mm6_options_title_frame(uint8_t pressed)
{
    if (!S.open) return;
    if (!S.game) { W(0x05F6, 0x40); W(0x05DF, 6); }   /* hold the attract demo (3E:CE87 counts these down) */
    if (!S.game) W(CURSOR_Y, 0xF8);                          /* the title's cursor sprite off screen */
    for (int i = 0; i < 64; ++i) W(0x0200 + 4 * i, 0xF8);   /* and every sprite 3F:E1DD just drew (the (R)) */
    if (s_stale) { s_stale = 0; if (!S.phase) { load_font(1); draw(); } }
    if (S.slots) { slot_frame(pressed); return; }
    int redraw = 0, i = row_index(S.page, S.row), turn = mm6_host_page_turn();   /* L / R: the page before / after (issue 45) */
    if (S.msg_timer && !--S.msg_timer) redraw = 1;
    if (IS_BUTTONS_PAGE(S.page) || S.page == PAGE_SHORTCUTS) {
        if (s_glyphs_stale) redraw = 1;                          /* a savestate brought the screen */
        if (S.reread && !--S.reread) redraw = 1;                 /* a reset has landed */
        if (!S.capture && !(R(0xF3) & 63)) redraw = 1;           /* now and then: a pad plugged in or out */
        if (S.capture) {
            int got = cyc_mod_input_capture_poll();
            if (got != 0) {                                      /* bound, or cancelled: the input is up again */
                S.capture = 0;
                if (got < -1) { S.msg = got == -2 ? MSG_TAKEN : MSG_NEEDED; S.msg_timer = MSG_FRAMES; }
                W(0x00DC, got > 0 ? SFX_OK : SFX_CURSOR);
                draw();
                show_glyphs();
                return;
            }
            if (S.capture > 1) --S.capture;
            if (S.capture == 1) cyc_mod_input_capture_cancel();   /* time is up: stop listening, wait for the window */
            pressed = 0; turn = 0;
        }
    }
    if (S.pending_row >= 0) pressed = 0, turn = 0;   /* a change is on its way: wait for it */
    if (pressed & (PAD_B | PAD_START) || (pressed & PAD_A && i == OPTION_ROWS)) {
        W(0x00DC, SFX_OK);
        close_screen();
        return;
    }
    if (turn || pressed & PAD_SELECT || (i < 0 && pressed & (PAD_LEFT | PAD_RIGHT | PAD_A))) {
        turn_page(turn ? turn : pressed & PAD_LEFT ? -1 : 1);
        S.msg_timer = 0;
        W(0x00DC, SFX_CURSOR);
        redraw = 1;
    } else if (pressed & (PAD_UP | PAD_DOWN)) { move(pressed & PAD_UP ? -1 : 1); W(0x00DC, SFX_CURSOR); redraw = 1; }
    else if (i >= 0 && i < OPTION_ROWS && IS_CTRL(&k_rows[i]) && row_live(i)) {
        const Row *r = &k_rows[i];
        if (r->video == CTRL_PLAYER && pressed & (PAD_LEFT | PAD_RIGHT | PAD_A)) {
            S.player ^= 1;
            read_values();
            W(0x00DC, SFX_CURSOR);
            redraw = 1;
        } else if (r->video == CTRL_BUTTON && pressed & PAD_A) {
            if (cyc_mod_input_capture(S.player, r->fallback)) S.capture = CAPTURE_FRAMES;
            else { S.msg = MSG_FAILED; S.msg_timer = MSG_FRAMES; }
            S.msg_timer = S.capture ? 0 : S.msg_timer;
            W(0x00DC, SFX_OK);
            redraw = 1;
        } else if (r->video == CTRL_RESET && pressed & PAD_A) {
            int ok = cyc_mod_input_reset(S.player);
            S.msg = ok ? MSG_DEFAULTS : MSG_FAILED; S.msg_timer = MSG_FRAMES;
            S.reread = 3;
            W(0x00DC, SFX_OK);
            redraw = 1;
        }
    }
    else if (i >= 0 && i < OPTION_ROWS && k_rows[i].video == SHORTCUT) {
        if (pressed & PAD_A && row_live(i)) {
            if (cyc_mod_input_capture_shortcut(k_rows[i].fallback)) { S.capture = CAPTURE_FRAMES; S.msg_timer = 0; }
            else { S.msg = MSG_FAILED; S.msg_timer = MSG_FRAMES; }
            W(0x00DC, SFX_OK);
            redraw = 1;
        }
    }
    else if (i >= 0 && i < OPTION_ROWS && k_rows[i].video == THEME_RGB && row_live(i)) redraw |= theme_frame(&k_rows[i], pressed);
    else if (i >= 0 && i < OPTION_ROWS && IS_STATS(&k_rows[i])) {
        const Row *r = &k_rows[i];
        const int w = r->video - STATS_VIEW, n = r->video == STATS_PAGE ? stats_pages() : r->video == CREDITS_PAGE ? credits(NULL, 0) : r->count;
        if (pressed & (PAD_LEFT | PAD_RIGHT | PAD_A) && row_live(i)) {
            s_stats[w] = (s_stats[w] + (pressed & PAD_LEFT ? n - 1 : 1)) % n;
            if (r->video == STATS_VIEW || r->video == STATS_SLOT) s_stats[1] = 0;
            if (r->video == STATS_SLOT) stats_open();
            read_values();
            W(0x00DC, SFX_CURSOR);
            redraw = 1;
        }
    }
    else if (pressed & (PAD_LEFT | PAD_RIGHT | PAD_A) && i >= 0 && i < OPTION_ROWS && row_live(i)) {
        const Row *r = &k_rows[i];
        int v = s_value[i] >= r->count ? 0 : s_value[i];   /* from CUSTOM: the first preset either way */
        if (s_value[i] < r->count) do v = (v + (pressed & PAD_LEFT ? r->count - 1 : 1)) % r->count; while (r->video == LANGUAGE && !mm6_lang_can(v));
        S.pending_row = (int8_t)i;
        S.pending_value = (int8_t)v;
        W(0x00DC, SFX_CURSOR);
    }
    if (redraw) draw();
    if (IS_BUTTONS_PAGE(S.page)) show_glyphs();
}
static int apply_video(const Row *r, int v)
{
    if (r->video != VIDEO_SHADER)
        return cyc_mod_video_set(r->video, r->video == CYC_MOD_VIDEO_WINDOW_SCALE ? v + 1 : v) ? MSG_NONE : MSG_FAILED;
    char path[128];
    bool live = false;
    snprintf(path, sizeof path, "%s%s", r->value[v][0] ? SHADER_DIR : "", r->value[v]);
    if (!cyc_mod_video_set_shader(path, &live)) return MSG_FAILED;
    return live ? MSG_NONE : MSG_NEXT_LAUNCH;
}
void mm6_options_frame_end(void)
{
    if (!S.open || S.slots || S.phase || S.pending_row < 0) return;
    const Row *r = &k_rows[S.pending_row];
    int msg = MSG_NONE;
    if (r->video == SORT) { mm6_weapons_menu_view(S.pending_value); mm6_save_settings_store(); }
    else if (r->video == STYLE) { mm6_style(k_style[S.pending_value]); mm6_save_settings_store(); }
    else if (r->video == SCREEN) { mm6_style_custom(r->fallback, k_screen[r->fallback][S.pending_value]); mm6_save_settings_store(); }
    else if (r->video == METERS) { mm6_hud_remix(!S.pending_value); mm6_save_settings_store(); }
    else if (r->video == THEME) { mm6_menu_theme.on = (uint8_t)S.pending_value; mm6_save_settings_store(); }
    else if (r->video == WHEEL_STICK) { if (cyc_mod_input_stick(S.pending_value) < 0) msg = MSG_FAILED; }
    else if (r->video == LANGUAGE) {
        if (!mm6_lang_can(S.pending_value)) msg = MSG_FAILED;
        else { mm6_lang_setting(S.pending_value); mm6_save_settings_store(); }
    }
    else if (r->video == LOCALIZATION) { mm6_lang_rockman_setting(S.pending_value); mm6_save_settings_store(); }
    else if (IS_CHEAT(r)) { if (mm6_net_locked()) msg = MSG_ONLINE; else { mm6_save_cheat(r->fallback, S.pending_value); mm6_save_settings_store(); } }
    else if (r->video != MOD) msg = apply_video(r, S.pending_value);
    else {
        char err[256];
        int locked = mm6_net_locked();
        if (locked || !cyc_mod_change_selection(r->pkg, r->feat, r->opt, r->value[S.pending_value], err, sizeof err)) {
            if (!locked) fprintf(stderr, "[options] %s: %s\n", r->label, err);
            msg = locked ? MSG_ONLINE : MSG_FAILED;
        }
    }
    if (msg != MSG_NONE) { S.msg = (uint8_t)msg; S.msg_timer = MSG_FRAMES; }
    S.pending_row = -1;
    read_values();
    if (!row_live(row_index(S.page, S.row))) move(-1);
    draw();
}

/* ---- savestate ----------------------------------------------------------- */
#define SS_BODY (CHR_BYTES + NT_BYTES + PAL_BYTES)
#define SS_V3 (4 + SS_BODY + SPR_BYTES + PAL_BYTES)
#define SS_SLOTS (4 + 3 * 24)   /* version 4 adds: slots, slot_continue, slot_used, confirm, the three texts */
#define SS_V4 (SS_V3 + SS_SLOTS)
#define SS_V5 (SS_V4 + 3 + 256)     /* version 5 adds: over the pause menu */
static int ss_get(uint8_t *out, int cap)
{
    if (!S.open) return 0;
    if (cap < SS_V5) return -1;
    out[0] = 5; out[1] = S.row; out[2] = S.page; out[3] = S.player;
    memcpy(out + 4, S.chr, CHR_BYTES);
    memcpy(out + 4 + CHR_BYTES, S.nt, NT_BYTES);
    memcpy(out + 4 + CHR_BYTES + NT_BYTES, S.pal, PAL_BYTES);
    memcpy(out + 4 + SS_BODY, S.spr_chr, SPR_BYTES);
    memcpy(out + 4 + SS_BODY + SPR_BYTES, S.spr_pal, PAL_BYTES);
    uint8_t *o = out + SS_V3;
    o[0] = S.slots; o[1] = S.slot_continue; o[2] = S.slot_used; o[3] = S.confirm;
    memcpy(o + 4, S.slot_text, 3 * 24);
    o = out + SS_V4;
    o[0] = (uint8_t)(S.game | S.phase << 1); o[1] = S.held; o[2] = S.sort; memcpy(o + 3, S.oam, 256);
    return SS_V5;
}
/* version 1 (one page, row 0 the first option): 2 header bytes; version 2: row, page (no CONTROLS);
 * version 3: row, page, player, then the sprite table's glyph tiles and the sprite palette */
static int ss_header(const uint8_t *in, int len)
{
    if (!in) return 0;
    if (len == 2 + SS_BODY && in[0] == 1) return 2;
    if (len == 3 + SS_BODY && in[0] == 2 && in[2] < PAGE_CONTROLS) return 3;
    if (len == SS_V3 && in[0] == 3 && in[2] < PAGES && in[3] < 2) return 4;
    if (((len == SS_V4 && in[0] == 4) || (len == SS_V5 && in[0] == 5 && in[SS_V4] <= 9 && in[SS_V4 + 2] < 3)) && in[2] < PAGES && in[3] < 2 && in[SS_V3] <= 2 && in[SS_V3 + 1] <= 1 && in[SS_V3 + 3] <= 1) return 5;
    return 0;
}
static int ss_valid(const uint8_t *in, int len)
{
    index_pages();
    int h = len ? ss_header(in, len) : 0;
    if (!len) return 1;
    if (!h) return 0;
    if (h == 5 && in[SS_V3]) return in[1] >= 1 && in[1] <= SLOT_BACK;
    return h == 2 ? in[1] < OPTION_ROWS + 1 : in[1] < page_rows(in[2]);
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (S.capture) cyc_mod_input_capture_cancel();
    S.open = len ? 1 : 0; S.msg_timer = 0; S.pending_row = -1; S.capture = 0; S.reread = 0;
    s_glyphs = 0;
    s_glyphs_stale = 1;
    s_stale = 1;
    if (!len) return 1;
    int h = ss_header(in, len);
    S.page = h >= 3 ? in[2] : PAGE_GAMEPLAY;
    S.row = h >= 3 ? in[1] : 1;      /* a version-1 state reopens on the first option */
    S.player = h >= 4 ? in[3] : 0;
    S.slots = 0; S.confirm = 0; S.taken = 0; S.game = 0; S.phase = 0;
    if (in[0] == 5) { const uint8_t *o = in + SS_V4; S.game = o[0] & 1; S.phase = o[0] >> 1; S.held = o[1]; S.sort = o[2]; memcpy(S.oam, o + 3, 256); }
    if (h == 5) {
        const uint8_t *o = in + SS_V3;
        S.slots = o[0]; S.slot_continue = o[1]; S.slot_used = o[2] & 7; S.confirm = o[3];
        memcpy(S.slot_text, o + 4, 3 * 24);
        for (int i = 0; i < 3; ++i) S.slot_text[i][23] = 0;
        h = 4;   /* the rest as version 3 */
    }
    memcpy(S.chr, in + h, CHR_BYTES);
    memcpy(S.nt, in + h + CHR_BYTES, NT_BYTES);
    memcpy(S.pal, in + h + CHR_BYTES + NT_BYTES, PAL_BYTES);
    if (h >= 4) {
        memcpy(S.spr_chr, in + h + SS_BODY, SPR_BYTES);
        memcpy(S.spr_pal, in + h + SS_BODY + SPR_BYTES, PAL_BYTES);
    } else {   /* older states never drew glyphs: the table and palette are the title's own */
        size_t clen = 0;
        const uint8_t *chr = cyc_chr_ram(&clen);
        if (chr && clen >= SPR_CHR + SPR_BYTES) memcpy(S.spr_chr, chr + SPR_CHR, SPR_BYTES);
        for (int i = 0; i < PAL_BYTES; ++i) S.spr_pal[i] = R(SPR_PAL + i);
    }
    read_values();
    load_font(0);     /* the state's CHR already holds the glyphs: only the table */
    return 1;
}
void mm6_options_register(void)
{
    nes_mod_register_savestate_hook("mm6.options", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.options", ss_valid);
}
