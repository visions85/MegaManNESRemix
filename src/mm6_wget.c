/* [WGET] The weapon-get screen in a random game's look (user, 2026-12-20). Research: tools/crossover/wget/WGET_MM*.md,
 * notes: tools/crossover/wget/WGET.md.
 *
 * Each time a weapon is won (3F:F6FB, mm6_bosses.c) one game is picked among MM2-MM7, MM9 and MM10 (with their files): MM1 has
 * no weapon-get screen (user: then leave it out). OPTIONS, WEAPON GET, names one game for all of them instead (a player's wish, 2027-01-01);
 * online it is always a random one, never MM10's: both computers must show the same, and only one may have that file. MM6's own screen (3B:BD1B) always runs; for another look it runs
 * hidden and silent underneath, the look is drawn over it, and the look's game's weapon-get song plays (mm6_music.c
 * asks mm6_wget_game):
 *
 *   arm      3F:F6FB          the pick; MM6's sound effects muted (its typing, its flash)
 *   intro    3E:C9EF from BD58 (MM6 has loaded its graphics): the look begins and steps one frame at each frame's end,
 *                             presenting itself into MM6's shadows (OAM, palette, scroll, PPUCTRL / mask, CHR, nametable);
 *                             MM6's buffered nametable uploads are dropped
 *   hold     3E:C5F6 from BE08 (MM6's 90-frame wait after its typing): MM6's main thread is held there ($25 + thread
 *                             kept at 2) until the look's own sequence is over (the user: no skip)
 *   demo     the hold ends:   MM6 goes on (its flash, its gfx loads, Mega Man at x $A0 y $74, 240 frames of firing,
 *                             its fade): its sprites (moved by the look's dx / dy, shown from the wait at BE5D on) and
 *                             sprite colours over the look's backdrop (BG tiles, one screen, BG colours) - the user's
 *                             "a demo on every look". MM6's fade ($48) darkens the backdrop too.
 *   done     3F:F2B4          (mm6_save.c, the next screen) the look ends.
 *
 * QA: MM6_WGET_GAME=2..7|9|10 forces the look, MM6_WGET_DEBUG=1 traces. State: savestate record "mm6.wget". */
#include "mm6_words.h"
#include "mm6_wget.h"
#include "mm6_keep.h"
#include "mm6_lang.h"
#include "mm6_crossover.h"
#include "mm6_crossover5.h"
#include "mm6_char.h"
#include "mm6_coop.h"
#include "mm6_net.h"
#include "mm6_scene9.h"
#include "mm6_weapons.h"
#include "cyc_mod.h"
#include "cyc_core.h"
#include "cyc_ring.h"
#include "mod_function_hooks.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))

enum { M_FB = 0xFB, M_FC = 0xFC, M_FA = 0xFA, M_F7 = 0xF7, M_F9 = 0xF9, M_F8 = 0xF8, M_F4 = 0xF4, M_FD = 0xFD,
       M_SY = 0x069C, M_SX = 0x069D };
static const uint16_t k_saved[] = {M_FB, M_FC, M_FA, M_F7, M_F9, M_F8, M_F4, M_SY, M_SX, M_FD};
#define NSAVED (sizeof k_saved / sizeof k_saved[0])

enum { ST_IDLE, ST_OWN, ST_ARMED, ST_INTRO, ST_DEMO };   /* ST_OWN: MM6's own look (its song) */
enum { HIDDEN, SHOWN, PLACED };                                     /* show: his sprites in the demo; PLACED: there, his colours still black */
enum { A_BEGIN = 0xBD5B, A_HOLD = 0xBE0B, A_SHOW = 0xBE60 };     /* return addresses of BD58 JSR C9EF, BE08 / BE5D JSR C5F6 */

typedef struct {
    uint8_t state, game, done, hold, thread, show, mute;
    int weapon, extra;
    uint8_t saved[NSAVED];
    uint32_t frames;
    uint8_t put[256];                                               /* the demo's sprites as demo_present moved them; PLACED: as MM6 wrote them */
    MM6WgetBackdrop bg;
} Wget;
static Wget S;
static MM6Wget s_w;
static int dbg(void) { static int v = -1; if (v < 0) v = getenv("MM6_WGET_DEBUG") ? atoi(getenv("MM6_WGET_DEBUG")) : 0; return v; }

/* ---- the weapons: full names and colours -------------------------------------------------------------------- */
enum { WGET_NAMES = 76 };
static const char *const k_name[WGET_NAMES] = {
    "ATOMIC FIRE", "AIR SHOOTER", "LEAF SHIELD", "BUBBLE LEAD", "QUICK BOOMERANG", "TIME STOPPER", "METAL BLADE",
    "CRASH BOMBER",
    "NEEDLE CANNON", "MAGNET MISSILE", "GEMINI LASER", "HARD KNUCKLE", "TOP SPIN", "SEARCH SNAKE", "SPARK SHOCK",
    "SHADOW BLADE", "RUSH COIL", "RUSH JET", "RUSH MARINE",
    "ITEM-1", "ITEM-2", "ITEM-3",
    "FLASH STOPPER", "RAIN FLUSH", "DRILL BOMB", "PHARAOH SHOT", "RING BOOMERANG", "DUST CRUSHER", "DIVE MISSILE",
    "SKULL BARRIER", "WIRE", "BALLOON",
    "GRAVITY HOLD", "WATER WAVE", "POWER STONE", "GYRO ATTACK", "STAR CRASH", "CHARGE KICK", "NAPALM BOMB",
    "CRYSTAL EYE", "SUPER ARROW", "BEAT",
    "ROLLING CUTTER", "SUPER ARM", "ICE SLASHER", "HYPER BOMB", "FIRE STORM", "THUNDER BEAM", "MAGNET BEAM",
    "CONCRETE SHOT", "MAGMA BAZOOKA", "HORNET CHASER", "BLACK HOLE BOMB", "TORNADO BLOW", "JEWEL SATELLITE",
    "LASER TRIDENT", "PLUG BALL",
    "TRIPLE BLADE", "WATER SHIELD", "CHILL SPIKE", "COMMANDO BOMB", "THUNDER WOOL", "REBOUND STRIKER", "WHEEL CUTTER",
    "SOLAR BLAZE",
    "MIRROR BUSTER", "SCREW CRUSHER", "BALLADE CRACKER",                                               /* [MM10] */
    "DANGER WRAP", "WILD COIL", "FREEZE CRACKER", "SLASH CLAW", "THUNDER BOLT", "JUNK SHIELD", "SCORCH WHEEL", "NOISE CRUSH"};   /* [MM7] */
/* MM6's own by $0699 1-8 (its sets $B0-$B7, colours 2 and 3: MM6_WEAPON_NOTES.md section 4), then its extras */
static const char *const k_name6[8] = {"YAMATO SPEAR", "WIND STORM", "BLIZZARD ATTACK", "FLAME BLAST", "PLANT BARRIER",
                                       "KNIGHT CRUSHER", "SILVER TOMAHAWK", "CENTAUR FLASH"};
static const uint8_t k_col6[8][2] = {{0x20, 0x24}, {0x20, 0x00}, {0x20, 0x21}, {0x37, 0x26}, {0x20, 0x25},
                                     {0x10, 0x11}, {0x36, 0x17}, {0x20, 0x1B}};
enum { X6_JET = WGET_MM6 + 9, X6_POWER, X6_BEAT };
static const char *const k_xname6[3] = {"RUSH JET ADAPTOR", "RUSH POWER ADAPTOR", "BEAT PARTS"};
static const uint8_t k_xcol6[3][2] = {{0x20, 0x16}, {0x20, 0x16}, {0x2C, 0x11}};

const char *mm6_wget_name(int k)
{
    if (k >= 1 && k <= WGET_NAMES) return k_name[k - 1];
    if (k > WGET_MM6 && k <= WGET_MM6 + 8) return k_name6[k - WGET_MM6 - 1];
    if (k >= X6_JET && k <= X6_BEAT) return k_xname6[k - X6_JET];
    return NULL;
}
static int game_of(int k)
{
    if (k > WGET_MM6) return 6;
    return k <= 8 || (k >= 20 && k <= 22) ? 2 : k <= 19 ? 3 : k <= 32 ? 4 : k <= 42 ? 5 : k <= 49 ? 1 : k <= 57 ? 9 : k <= 68 ? 10 : 7;
}
static void colours(int k, uint8_t *light, uint8_t *dark)
{
    *light = 0x2C; *dark = 0x11;                                    /* Mega Man's own */
    if (k > WGET_MM6 && k <= WGET_MM6 + 8) { *light = k_col6[k - WGET_MM6 - 1][0]; *dark = k_col6[k - WGET_MM6 - 1][1]; }
    else if (k >= X6_JET && k <= X6_BEAT) { *light = k_xcol6[k - X6_JET][0]; *dark = k_xcol6[k - X6_JET][1]; }
    else if (k >= 1 && k <= WGET_NAMES) (void)mm6_weapons_colours(k, light, dark);
}

/* ---- the pick ----------------------------------------------------------------------------------------------- */
static int playable(int g)
{
    if (g == 2) return mm6_crossover_mm2() != NULL;
    if (g == 3) return mm6_crossover_mm3() != NULL;
    if (g == 4) return mm6_crossover_mm4() != NULL;
    if (g == 5) return mm6_crossover_mm5() != NULL;
    if (g == 9) return mm6_scene9_wanted();
    if (g == 7) return mm6_wget7_ready();
    if (g == 10) return mm6_wget10_ready() && !mm6_net_locked();
    return g == 6;
}
static uint8_t s_choice;                                            /* a setting: mm6_save.c keeps it */
int mm6_wget_choice(int game) { if (game >= 0) s_choice = (uint8_t)(game == 1 || game == 8 || game > 10 ? 0 : game); return s_choice; }
static int pick(void)
{
    const char *e = getenv("MM6_WGET_GAME");
    const int told = e ? atoi(e) : mm6_net_locked() ? 0 : s_choice;
    if (told && playable(told)) return told;
    static const int k_games[] = {2, 3, 4, 5, 6, 7, 9, 10};
    int ok[8], n = 0;
    for (unsigned i = 0; i < sizeof k_games / sizeof k_games[0]; ++i) if (playable(k_games[i])) ok[n++] = k_games[i];
    uint32_t h = ((uint32_t)cyc_ring_frame ^ 0x27d4eb2fu) * 0x9E3779B1u;   /* presentation only: no game RAM */
    h ^= h >> 15; h *= 0x85EBCA6Bu; h ^= h >> 13;
    return n ? ok[h % (unsigned)n] : 6;
}

/* ---- the looks ---------------------------------------------------------------------------------------------- */
static int look_begin(void)
{
    switch (S.game) {
    case 2: return mm6_wget2_begin(&s_w);
    case 3: return mm6_wget3_begin(&s_w);
    case 4: return mm6_wget4_begin(&s_w);
    case 5: return mm6_wget5_begin(&s_w);
    case 7: return mm6_wget7_begin(&s_w);
    case 9: return mm6_wget9_begin(&s_w);
    case 10: return mm6_wget10_begin(&s_w);
    default: return 0;
    }
}
static int look_frame(void)
{
    switch (S.game) {
    case 2: return mm6_wget2_frame();
    case 3: return mm6_wget3_frame();
    case 4: return mm6_wget4_frame();
    case 5: return mm6_wget5_frame();
    case 7: return mm6_wget7_frame();
    case 9: return mm6_wget9_frame();
    case 10: return mm6_wget10_frame();
    default: return 1;
    }
}
static void look_backdrop(MM6WgetBackdrop *b)
{
    memset(b, 0, sizeof *b);
    switch (S.game) {
    case 2: mm6_wget2_backdrop(b); break;
    case 3: mm6_wget3_backdrop(b); break;
    case 4: mm6_wget4_backdrop(b); break;
    case 5: mm6_wget5_backdrop(b); break;
    case 7: mm6_wget7_backdrop(b); break;
    case 9: mm6_wget9_backdrop(b); break;
    case 10: mm6_wget10_backdrop(b); break;
    default: break;
    }
}
static void look_end(void)
{
    switch (S.game) {
    case 2: mm6_wget2_end(); break;
    case 3: mm6_wget3_end(); break;
    case 4: mm6_wget4_end(); break;
    case 5: mm6_wget5_end(); break;
    case 7: mm6_wget7_end(); break;
    case 9: mm6_wget9_end(); break;
    case 10: mm6_wget10_end(); break;
    default: break;
    }
}

/* ---- the host ----------------------------------------------------------------------------------------------- */
static void fill_w(void);
int mm6_wget_arm(int weapon, int extra)
{
    if (cyc_mod_isolated()) return 6;
    if (S.state != ST_IDLE) mm6_wget_done();
    memset(&S, 0, sizeof S);
    S.game = (uint8_t)pick();
    S.weapon = weapon; S.extra = extra;
    if (S.game == 6) {
        if (dbg()) fprintf(stderr, "[wget] frame %u: weapon %d (+%d): MM6's own screen\n", (unsigned)cyc_ring_frame, weapon, extra);
        S.state = ST_OWN;
        fill_w();
        return 6;
    }
    S.state = ST_ARMED;
    S.mute = 1;
    if (dbg()) fprintf(stderr, "[wget] frame %u: weapon %d (+%d): MM%d's look\n", (unsigned)cyc_ring_frame, weapon, extra, S.game);
    return S.game;
}
const MM6Wget *mm6_wget_current(void) { return &s_w; }
int mm6_wget_game(void) { return S.state != ST_IDLE ? S.game : 0; }
int mm6_wget_mute(void) { return S.state >= ST_ARMED && S.mute; }

static void fill_w(void)
{
    memset(&s_w, 0, sizeof s_w);
    s_w.weapon = S.weapon; s_w.extra = S.extra;
    s_w.game = game_of(S.weapon);
    static char name[2][24], ja[2][64];                  /* (mm6_names' texts do not last) */
    s_w.name = s_w.extra_name = s_w.ja = s_w.extra_ja = NULL;
    for (int i = 0; i < 2; ++i) {
        const char *s = !i ? mm6_wget_name(S.weapon) : S.extra ? mm6_wget_name(S.extra) : NULL;
        if (!s) continue;
        snprintf(name[i], sizeof name[i], "%s", mm6_names(s));
        *(i ? &s_w.extra_name : &s_w.name) = name[i];
        if (mm6_lang() == MM6_LANG_ENGLISH || (mm6_lang_spanish() && !mm6_told(s))) continue;      /* (Spanish: most weapons keep their English names) */
        snprintf(ja[i], sizeof ja[i], "%s", mm6_tr(s));
        *(i ? &s_w.extra_ja : &s_w.ja) = ja[i];
    }
    colours(S.weapon, &s_w.light, &s_w.dark);
    if (S.extra) colours(S.extra, &s_w.extra_light, &s_w.extra_dark);
    s_w.own_light = 0x10; s_w.own_dark = 0x16;
    const int who = mm6_coop_enabled() ? MM6_CHAR_MEGA : mm6_char_who();      /* co-op: Mega Man gets it, whoever the save is */
    if (who == MM6_CHAR_BASS) { s_w.own_light = 0x27; s_w.own_dark = 0x00; }  /* [BASS] orange and grey */
    if (who == MM6_CHAR_ZERO) { s_w.own_light = 0x28; s_w.own_dark = 0x16; }  /* [ZERO] yellow and red */
    s_w.who = who;
    s_w.proto = who != MM6_CHAR_MEGA;                                              /* his colours on the big picture until the flash */
}
/* MM6's own screen: what it types (list $60 + $51 of bank $3D: YOU GET, a name of 8 letters, its adaptors), in Japanese */
static uint8_t font6(char c) { return c >= 'A' && c <= 'Z' ? (uint8_t)(0x0B + c - 'A') : c == '.' ? 0x25 : 0; }
/* The menu's names have 8 letters at most, and some are cut. Here is room for 12, up to where he stands for the demo (F9 report 165626: H.KNUCKL) */
static const char *whole(const char *s)
{
    static const char *const k[][2] = {
        {"A.SHOOTR", "A.SHOOTER"}, {"Q.BOOMER", "Q.BOOMERANG"}, {"T.STOPPR", "T.STOPPER"}, {"M.MISSIL", "M.MISSILE"}, {"H.KNUCKL", "H.KNUCKLE"},
        {"F.STOPPR", "F.STOPPER"}, {"R.BOOMER", "R.BOOMERANG"}, {"D.CRUSHR", "D.CRUSHER"}, {"D.MISSIL", "D.MISSILE"}, {"S.BARRIR", "S.BARRIER"},
        {"I.SLASHR", "I.SLASHER"}, {"R.STRIKE", "R.STRIKER"}, {"S.CRUSH", "S.CRUSHER"}, {"B.CRACK", "B.CRACKER"},
    };
    for (unsigned i = 0; i < sizeof k / sizeof *k; ++i) if (!strcmp(s, k[i][0])) return k[i][1];
    return mm6_names(s);
}
static void words6(void)
{
    static const char *const k_short[8] = {"Y.SPEAR", "W.STORM", "B.ATTACK", "F.BLAST", "PLANT.B", "KNIGHT.C", "SILVER.T", "C.FLASH"};
    const int own = S.weapon > WGET_MM6 && S.weapon <= WGET_MM6 + 8;
    char s[9];
    snprintf(s, sizeof s, "%s", own ? k_short[S.weapon - WGET_MM6 - 1] : S.weapon >= 1 && S.weapon <= WGET_NAMES ? mm6_weapons_name(S.weapon) : "");
    if (!s[0]) return;
    int at = 0x1C7;
    mm6_words_watch_text(0x185, "YOU GET", 0, font6, NULL, 0);
    char typed[9];                                                  /* (with the blanks MM6 types behind it) */
    snprintf(typed, sizeof typed, "%-8s", s);
    if (!own && !s_w.ja && strcmp(whole(s), s)) mm6_words_watch_names(at, typed, 0, font6, whole(s));
    else mm6_words_watch_text(at, s, 0, font6, s_w.ja, 0);
    if (S.extra != X6_JET && S.extra != X6_POWER) return;
    const char *const rush = S.extra == X6_JET ? "RUSH JET" : "RUSH POWER";
    at += (int)strlen(s) + 0x3B; mm6_words_watch_text(at, "AND", 0, font6, NULL, 0);
    const int turned = mm6_lang_spanish();                          /* ADAPTADOR, then RUSH JET */
    at += 3 + 0x3B; mm6_words_watch_text(at, rush, 0, font6, turned ? mm6_tr("ADAPTOR") : NULL, 0);
    at += (int)strlen(rush) + (S.extra == X6_JET ? 0x3A : 0x38); mm6_words_watch_text(at, "ADAPTOR", 0, font6, turned ? rush : NULL, 0);
}
static uint16_t caller(void)                                        /* the JSR's next instruction */
{
    CycModRegs r;
    cyc_mod_regs(&r);
    uint16_t lo = R(0x100 + (uint8_t)(r.s + 1)), hi = R(0x100 + (uint8_t)(r.s + 2));
    return (uint16_t)((lo | hi << 8) + 1);
}
/* 3E:C9EF from 3B:BD58 (palette $DC): MM6 has loaded its screen's graphics; the look draws over them */
static int on_palette(uint16_t addr)
{
    (void)addr;
    if (S.state == ST_OWN && !cyc_mod_isolated() && caller() == A_BEGIN) words6();
    if (S.state != ST_ARMED || cyc_mod_isolated() || caller() != A_BEGIN) return 0;
    for (unsigned i = 0; i < NSAVED; ++i) S.saved[i] = R(k_saved[i]);
    fill_w();
    if (!look_begin()) {
        if (dbg()) fprintf(stderr, "[wget] frame %u: MM%d's look failed: MM6's own\n", (unsigned)cyc_ring_frame, S.game);
        S.state = ST_IDLE;                                          /* (its song already plays) */
        return 0;
    }
    S.state = ST_INTRO;
    if (dbg()) fprintf(stderr, "[wget] frame %u: the look begins (%s)\n", (unsigned)cyc_ring_frame, s_w.name ? s_w.name : "?");
    return 0;
}
void mm6_view_part_moved(int slot);                                 /* mm6_view.c */
static void demo_begin(void);
static void demo_present(void);
/* 3E:C5F6: from BE08 (MM6 typed its text): held while the look runs; from BE5D (Mega Man placed): the sprites show */
static int on_wait(uint16_t addr)
{
    (void)addr;
    if (S.state == ST_IDLE || cyc_mod_isolated()) return 0;
    const uint16_t c = caller();
    if (S.state < ST_INTRO) { if (S.state == ST_OWN && c == A_SHOW) S.show = SHOWN; return 0; }
    if (c == A_HOLD && S.state == ST_INTRO && !S.done) { S.hold = 1; S.thread = R(0x33); }
    else if (c == A_HOLD && S.state == ST_INTRO) demo_begin();       /* (the look was over first) */
    else if (c == A_SHOW) {
        /* he really stands where the look has him: with only his picture moved, MM6's shots still ended at MM6's edge of the screen, in the
         * middle of this one (reported 2027-01-02). Up and down stays the picture's: the stage under him is MM6's */
        if (S.state == ST_DEMO) { W(0x0486, R(0x0486) + S.bg.dx); S.bg.dx = 0; }
        S.show = PLACED; memset(S.put, 0xF8, sizeof S.put); if (dbg()) fprintf(stderr, "[wget] frame %u: Mega Man placed\n", (unsigned)cyc_ring_frame); }
    if (dbg() > 1 && S.state == ST_DEMO) fprintf(stderr, "[wget] frame %u: wait from %04X\n", (unsigned)cyc_ring_frame, c);
    return 0;
}
static void demo_begin(void)
{
    look_backdrop(&S.bg);
    for (unsigned i = 0; i < NSAVED; ++i) W(k_saved[i], S.saved[i]);
    W(M_FD, 0x1E);                                                  /* as MM6's fade-in CA89 left it (the look wrote over it) */
    for (int i = 0; i < 256; ++i) W(0x0200 + i, 0xF8);
    S.mute = 0;
    S.state = ST_DEMO;
    if (dbg()) fprintf(stderr, "[wget] frame %u: the demo (look over after %u frames)\n", (unsigned)cyc_ring_frame, S.frames);
    demo_present();                                                 /* this frame too: MM6's PPUCTRL is back, its BG half must hold the backdrop */
}
static void demo_present(void)
{
    const uint8_t ctrl = R(M_FC);
    const uint16_t bgbase = (ctrl & 0x08) ? 0x0000 : 0x1000;         /* the half MM6's sprites do not use */
    W(M_FC, (uint8_t)((ctrl & ~0x10) | (bgbase ? 0x10 : 0)));
    for (unsigned a = 0; a < 0x1000; ++a) cyc_mod_chr_poke((uint16_t)(bgbase + a), S.bg.chr[a]);
    const unsigned page = R(M_FB) ? (R(M_FA) & 1) : (R(M_F8) & 1);   /* the screen MM6's scroll shows */
    cyc_mod_ciram_upload(page * 0x400u, S.bg.nt, sizeof S.bg.nt);
    W(0x47, 0);                                                     /* MM6's own nametable uploads are dropped */
    if (S.game == 10) mm6_wget10_colours((int)S.frames, S.bg.pal);   /* its grid goes on changing */
    int dirty = 0;                                                  /* (MM6's NMI sends graphics only in frames without a
                                                                       palette upload: $46 only when a colour changed) */
    for (int i = 0; i < 16; ++i) if (R(0x0360 + i) != S.bg.pal[i]) { W(0x0360 + i, S.bg.pal[i]); dirty = 1; }
    if (dirty) W(0x46, 1);
    if (dbg() > 1 && !(S.frames % 10)) {
        int n = 0;
        for (int i = 0; i < 256; i += 4) n += R(0x0200 + i) < 0xEF;
        fprintf(stderr, "[wget] frame %u: demo: %d sprites, ctrl %02X mask %02X F8 %02X FA %02X FB %02X 48 %02X spal %02X %02X %02X %02X\n", (unsigned)cyc_ring_frame, n,
                R(M_FC), R(M_FD), R(M_F8), R(M_FA), R(M_FB), R(0x48), R(0x370), R(0x371), R(0x372), R(0x373));
    }
    /* MM6 places him, waits 30 frames and fades him in from black: on MM5's green and MM9's blue he stood there as a black shape */
    if (S.show == PLACED && (R(0x0371) != 0x0F || R(0x0372) != 0x0F || R(0x0373) != 0x0F)) {
        S.show = SHOWN;
        for (int i = 0; i < 256; i += 4) if (R(0x0200 + i) >= 0xEF && S.put[i] < 0xEF) for (int k = 0; k < 4; ++k) W(0x0200 + i + k, S.put[i + k]);
        memset(S.put, 0xF8, sizeof S.put);
    }
    for (int i = 0; i < 256; i += 4) {
        if (S.show != SHOWN) {
            if (S.show == PLACED && R(0x0200 + i) < 0xEF) for (int k = 0; k < 4; ++k) S.put[i + k] = R(0x0200 + i + k);
            W(0x0200 + i, 0xF8);
            continue;
        }
        const uint8_t y = R(0x0200 + i);
        if (y >= 0xEF) continue;
        /* MM6 did not write this one since: moved already. It waits some 80 frames after the last shot without a sprite pass, and
         * he and his shot flew off to the upper left, dx / dy a frame (issue 61) */
        int same = 1;
        for (int k = 0; k < 4; ++k) same &= R(0x0200 + i + k) == S.put[i + k];
        if (same) continue;
        const int ny = y + S.bg.dy, nx = R(0x0203 + i) + S.bg.dx;
        if (ny < 0 || ny >= 0xEF || nx < 0 || nx > 0xFF) { W(0x0200 + i, 0xF8); continue; }
        W(0x0200 + i, (uint8_t)ny); W(0x0203 + i, (uint8_t)nx);
        for (int k = 0; k < 4; ++k) S.put[i + k] = R(0x0200 + i + k);
        mm6_view_part_moved(i / 4);                                 /* still its owner's: Proto Man and Bass in his place (issue 66) */
    }
}
/* MM6's demo ends 28 frames after its last shot, which had 96 px to go; over a look it has 200, and stood still in the middle */
static uint8_t s_waited;
NES_MOD_CONSTRUCTOR(keep_wget_wait) { MM6_KEEP("wget.wait", s_waited); }
static void demo_last_shot(void)
{
    enum { LEFT = 0x05B9, MOST = 110 };
    if (R(0x03A0) != 4 || S.show != SHOWN || R(LEFT) != 1) { if (R(LEFT) > 2) s_waited = 0; return; }
    int shots = 0;
    for (int i = 1; i < 8; ++i) shots |= R(0x03A0 + i);
    if (shots && s_waited < MOST) { ++s_waited; W(LEFT, 2); }
}
void mm6_wget_frame_end(void)
{
    if (S.state == ST_OWN && dbg() > 1 && !(cyc_ring_frame % 20))
        fprintf(stderr, "[wget] frame %u: MM6's own: ctrl %02X mask %02X\n", (unsigned)cyc_ring_frame, R(M_FC), R(M_FD));
    if (cyc_mod_isolated()) return;
    if (S.state < ST_INTRO) { mm6_wget_bass_step(S.state == ST_OWN ? 6 : 0); return; }
    S.frames++;
    if (S.state == ST_INTRO) {
        if (look_frame()) S.done = 1;
        W(0x47, 0);
        if (S.hold) {
            if (!S.done) W(0x25 + (S.thread & 3), 2);               /* MM6's thread waits on */
            else { S.hold = 0; demo_begin(); }
        }
        mm6_wget_bass_step(S.state == ST_INTRO ? S.game : 0);
    } else {
        demo_present();
        demo_last_shot();
        mm6_wget_bass_step(0);
    }
    if (S.state == ST_DEMO && S.game == 10) mm6_wget10_show(2);
}
/* after the last shot MM6 takes him off its list and waits, his last sprites still on the screen: Proto Man and Bass stay too */
int mm6_wget_held(void) { return S.show == SHOWN && R(0x03A0) != 4; }
int mm6_wget_hidden(void) { return S.state == ST_DEMO && S.show != SHOWN; }
int mm6_wget_demo_shift(int *dx, int *dy) { *dx = S.bg.dx; *dy = S.bg.dy; return S.state == ST_DEMO; }
void mm6_wget_done(void)
{
    if (S.state == ST_IDLE) { memset(&S, 0, sizeof S); return; }
    mm6_words_clear();
    if (S.state == ST_INTRO || S.state == ST_DEMO) {
        look_end();
        if (S.state == ST_INTRO) for (unsigned i = 0; i < NSAVED; ++i) W(k_saved[i], S.saved[i]);
        else W(M_FC, S.saved[1]);
    }
    if (dbg()) fprintf(stderr, "[wget] frame %u: done after %u frames\n", (unsigned)cyc_ring_frame, S.frames);
    memset(&S, 0, sizeof S);
}

/* ---- savestate ---------------------------------------------------------------------------------------------- */
/* the record's layout: a new number when it changes. It was this line's own number until 0.99.20, and a line added above it made every state
 * saved on such a screen unusable; 400 is 0.99.19's, the same layout */
enum { WGET_LAYOUT = 401, WGET_LAYOUT_19 = 400 };
static const uint32_t WGET_FINGERPRINT = (uint32_t)WGET_LAYOUT << 16 ^ (uint32_t)sizeof(Wget);
typedef struct { uint32_t fp; Wget s; } Saved;
static int ss_get(uint8_t *out, int cap)
{
    if (S.state == ST_IDLE) return 0;
    if (cap < (int)sizeof(Saved)) return -1;
    Saved v = {WGET_FINGERPRINT, S};
    memcpy(out, &v, sizeof v);
    return (int)sizeof v;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    uint32_t fp;
    if (!in || len != (int)sizeof(Saved)) return 0;
    memcpy(&fp, in, sizeof fp);
    return fp == WGET_FINGERPRINT || fp == ((uint32_t)WGET_LAYOUT_19 << 16 ^ (uint32_t)sizeof(Wget));
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (len) { Saved v; memcpy(&v, in, sizeof v); S = v.s; fill_w(); }
    else memset(&S, 0, sizeof S);
    return 1;
}
NES_MOD_CONSTRUCTOR(register_mm6_wget)
{
    nes_mod_register_savestate_hook("mm6.wget", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.wget", ss_valid);
}
static const char *const k_hooks[] = {"mm6.wget.begin", "mm6.wget.wait"};
void mm6_wget_enable(int on)
{
    for (unsigned i = 0; i < sizeof k_hooks / sizeof k_hooks[0]; ++i) nes_mod_set_function_hook_enabled(k_hooks[i], on);
    if (!on) memset(&S, 0, sizeof S);
}
void mm6_wget_register(void)
{
    if (!nes_mod_register_function_entry_plugin("mm6.wget.begin", 0xC9EF, on_palette) ||
        !nes_mod_register_function_entry_plugin("mm6.wget.wait", 0xC5F6, on_wait))
        fprintf(stderr, "[wget] hooks not registered\n");
}
