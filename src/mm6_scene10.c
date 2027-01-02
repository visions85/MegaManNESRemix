/* [MM10] Mega Man 10's castle map, and the host of its story and ending (mm6_scene10.h).
 *
 * Data: the player's own MM10 (WiiWare, USA) files: wily_c00.bin (the map), dm02.bin (the story), dm04.bin, dm04_txt_en.bin,
 * staff00_w.bin (the ending), m_demo01_en.bin (the texts), font_pal.bin and the sprite sets (mm6_enemies9x.c).
 * Nothing of them is in here.
 *
 * MM10's map ($80042344; steps $80042614, $80042AD4, $80042E3C): before Wily 1 the saucer flies in by night, Wily waves, it
 * leaves while the day breaks and the view goes down 64 lines; else the castle stands there for 310 frames (Wily 5: 120). Then
 * it turns dark, lightning, the path (set $95), fade out. Before Wily 5 the path is the lift's: the view follows it up the
 * tower into space, where the station gets its own lightning. All of it follows from the clock.
 *
 * Host: as mm6_scene9.c, through that file's hook functions; its picture and drawing are used too. State: "mm6.scene10". */
#include "mm6_title_part.h"
#include "mm6_versions.h"
#include "mm6_scene10.h"
#include "mm6_net.h"
#include "mm6_scene10_int.h"
#include "mm6_scene7.h"
#include "mm6_ending7.h"
#include "mm6_title7.h"
#include "mm6_music10.h"
#include "mm6_psel.h"
#include "mm6_save.h"
#include "mm6_select.h"
#include "mm6_shop.h"
#include "cyc_mod.h"
#include "mod_savestate.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
void mm6_view_overlay_scene9(int on);                                /* mm6_view.c */

enum { PH_OFF, PH_PENDING, PH_RUN, PH_FIN, PH_SELECT };
enum { SS_VERSION = 3 };                                           /* (2: before Bass; the actors were fewer) */
static struct {
    uint8_t version, phase, scene, arg, saved[9];
    uint32_t frames;
    uint32_t clock;                                                  /* the map's */
    End10 e;
} S;
static const uint16_t k_saved[9] = {0xFB, 0xFC, 0xFA, 0xF7, 0xF9, 0xF8, 0xF4, 0x069C, 0x069D};
static struct {                                                      /* [T10] the remix's title; savestate record "mm6.title10" */
    uint8_t version, on, story, saved[9];
    uint32_t frames;
    Sty10 y;
    Ttl10 t;
} T;
static int s_on, s_loaded, s_title_loaded;
static int trace(void) { static int v = -1; if (v < 0) v = getenv("MM6_SCENE10_TRACE") != NULL; return v; }

/* ---- the files ------------------------------------------------------------------------------------ */
enum { FILES = 9, TEXTS = 8 };
static const struct { const char *name; uint32_t size, fnv; int slot; } k_file[FILES] = {
    {"wily_c00.bin", 50056, 0xE6D092A3, F10_MAP}, {"dm02.bin", 35040, 0xA99B293D, F10_LAB}, {"dm04.bin", 18512, 0x9CB9F5CE, F10_SPACE},
    {"dm04_txt_en.bin", 6384, 0xB313E60C, F10_DAYS}, {"staff00_w.bin", 101828, 0xFB5B7D7E, F10_ROLL}, {"font_pal.bin", 1000, 0x9B7FC5E0, F10_FONT},
    {"dm01.bin", 35688, 0x2379F53E, F10_FOUR}, {"dm03.bin", 3744, 0xA9D4EF9B, F10_CURE}, {"m_demo01_en.bin", 3439, 0x8842D63B, -1}};
static uint8_t *s_file[FILES], *s_text_ja;                          /* s_text_ja: [JA] the messages in Japanese */
enum { TEXT_JA = 2853 };
static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static unsigned be16(const uint8_t *p) { return (unsigned)(p[0] << 8 | p[1]); }

/* [T10] the opening and the title, on their own: without them only MM10's title is not there */
enum { TITLES = 4 };
static const struct { const char *name; uint32_t size, fnv; int slot; } k_title[TITLES] = {
    {"dm00.bin", 75912, 0x1A245497, F10_STORY}, {"dm00_txt_en.bin", 22688, 0x80639902, F10_STXT},
    {"title_en.bin", 24104, 0x9A7925B3, F10_TITLE}, {"gm_menu_en.bin", 4228, 0xC8CA7915, F10_MENU}};
static uint8_t *s_title[TITLES], *s_jp;                               /* s_jp: [ROCK] the Japanese title */
static void load_title(void)
{
    uint8_t *d[TITLES] = {0};
    int ok = 1;
    for (int i = 0; ok && i < TITLES; ++i) {
        ok = (d[i] = mm6_wii_file(10, k_title[i].size, k_title[i].fnv, NULL)) != NULL;
        if (!ok) fprintf(stderr, "[scene10] Mega Man 10's %s was not found, or is changed: its title is not among the titles\n", k_title[i].name);
    }
    for (int i = 0; i < TITLES; ++i) {
        if (!ok) { free(d[i]); continue; }
        mm6_net_file(k_title[i].fnv);
        mm6_s9_put_file(k_title[i].slot, d[i]);
        free(s_title[i]);
        s_title[i] = d[i];
    }
    s_title_loaded |= ok;
    uint8_t *jp = mm6_wii_file(10, 24488, 0x0818EB83u, NULL);            /* [ROCK] the Japanese title: only for those with Rockman's names */
    if (jp) { mm6_s9_put_file(F10_TITLE_JP, jp); free(s_jp); s_jp = jp; }
}

int mm6_scene10_load(void)
{
    load_title();
    mm6_psel_load();                                                 /* [PSEL] */
    uint8_t *d[FILES] = {0};
    int ok = 1;
    for (int i = 0; ok && i < FILES; ++i) {                          /* exactly the files known: no other checks of them are needed */
        ok = (d[i] = mm6_wii_file(10, k_file[i].size, k_file[i].fnv, NULL)) != NULL;
        if (!ok) fprintf(stderr, "[scene10] Mega Man 10's %s was not found, or is changed: no castle map, no ending\n", k_file[i].name);
    }
    for (int i = 0; i < FILES; ++i) {
        if (!ok) { free(d[i]); continue; }
        mm6_net_file(k_file[i].fnv);
        if (k_file[i].slot >= 0) mm6_s9_put_file(k_file[i].slot, d[i]);
        free(s_file[i]);
        s_file[i] = d[i];
    }
    mm6_s9_put_ja(F10_DAYS, mm6_wii_file(10, 6512, 0x3F59785Du, NULL)); mm6_s9_put_ja(F10_STXT, mm6_wii_file(10, 20468, 0xF7F14AF1u, NULL));   /* [JA] */
    uint8_t *ja = mm6_wii_file(10, TEXT_JA, 0xE24ECFE0u, NULL);
    if (ja) { free(s_text_ja); s_text_ja = ja; }
    s_loaded |= ok;
    return ok;
}
static const uint8_t *slot_file(int slot) { if (slot == F10_TITLE_JP) return s_jp; for (int i = 0; i < FILES; ++i) if (k_file[i].slot == slot) return s_file[i]; for (int i = 0; i < TITLES; ++i) if (k_title[i].slot == slot) return s_title[i]; return NULL; }
int mm6_s10_script(int file, int list, int script, int tick, int *over)     /* {frame, ticks} pairs; 0, $FF stops; p, $FE repeats from pair p */
{
    const uint8_t *f = slot_file(file), *p = f + (be32(f + 20) >> 1);
    p += be32(p + 4 * list);
    p += be16(p + 2 * script);
    int all = 0, last = 0, n = 0;
    for (; p[2 * n + 1] < 0xFE; ++n) { all += p[2 * n + 1]; last = p[2 * n]; }
    if (over) *over = 0;
    if (tick < 0) tick = 0;
    if (tick >= all) {
        if (p[2 * n + 1] == 0xFF) { if (over) *over = 1; return last; }
        int before = 0;
        for (int i = 0; i < p[2 * n] && i < n; ++i) before += p[2 * i + 1];
        if (all > before) tick = before + (tick - before) % (all - before);
    }
    for (int i = 0; i < n; ++i) { if (tick < p[2 * i + 1]) return p[2 * i]; tick -= p[2 * i + 1]; }
    return last;
}
void mm6_s10_colors(int file, int list, int script, int tick, int row) { mm6_s9_colors(file, list, mm6_s10_script(file, list, script, tick, NULL), row); }
int mm6_s10_length(unsigned set, int motion)
{
    int n = 0;
    while (n < 400 && !mm6_shop_motion_over(set, motion, n)) ++n;
    return n;
}
const uint8_t *mm6_s10_message(int i, int *len)
{
    const uint8_t *const own = mm6_s9_own("MM10", i, len);              /* [ES] */
    if (own) return own;
    const int ja = s_text_ja && mm6_s9_ja();
    const uint8_t *d = ja ? s_text_ja : s_file[TEXTS];
    const uint32_t at = 0x66 + be16(d + 4 + 2 * i);
    *len = (int)((ja ? TEXT_JA : k_file[TEXTS].size) - at);
    if (!ja) for (int k = 0; k < *len; ++k) if (d[at + k] >= 0xFE) { *len = k + 1; break; }
    return mm6_s9_renamed(d + at, len);
}

/* ---- sound ----------------------------------------------------------------------------------------- */
void mm6_s10_song(int id) { if (id < 0) mm6_music10_stop(); else if (mm6_music10_ready()) mm6_music10_start(id); }
void mm6_s10_sfx(int id) { (void)mm6_music10_sfx(id); }

/* ---- the castle map --------------------------------------------------------------------------------- */
enum { SE_SAUCER = 0x35, SE_PATH = 0x34 };
enum { FADE = 32, STORM = 56, VIEW0 = 0x120, VIEW = 0xE0 };
enum { LID = 222, LID_MOVE = 57, LID_WAIT = 121, LEAVE = LID + 2 * LID_MOVE + LID_WAIT + 1, SWING = 448, DAY = 30 + 4 * 64 };   /* the saucer's own clock */
enum { RIDE_DARK = 41, RIDE = RIDE_DARK + 486, STATION_WAIT = 145 };
typedef struct { int leave, dark, path, up, space, there, dark2, out, end; } Times;

static int path_wait(int k) { return k == 5 ? 0x25 : 0x3D; }
static int path_grows(int k) { return mm6_s10_length(S10(0x95), 3 * k + 1); }
static int station_view(int t)                                       /* the view t frames after the station's picture came */
{
    int y = VIEW, v = 0x400;
    for (int i = 0; i < t && y > 0; ++i) { if (y < 0xC4 && v > 0x100) v -= 8; y -= v >> 8; }
    return y < 0 ? 0 : y;
}
static Times times(int k)
{
    Times t = {0};
    if (k == 0) { t.leave = FADE + LEAVE; t.dark = t.leave + SWING + 180 + 9; } else t.dark = FADE + (k == 4 ? 0x78 : 0x136);
    t.path = t.dark + STORM;
    if (k < 4) t.out = t.path + path_wait(k) + path_grows(k) + 0xC8;
    else {
        t.up = t.path + path_wait(k) + path_grows(k);
        t.space = t.up + RIDE;
        t.there = t.space;
        while (station_view(t.there - t.space)) ++t.there;
        t.dark2 = t.there + STATION_WAIT;
        t.out = t.dark2 + STORM + 61;
    }
    t.end = t.out + FADE;
    return t;
}
static void path_sound(int k, int t)
{
    const int from = k == 5 ? 0 : path_wait(k), to = path_wait(k) + path_grows(k);
    if (t >= from && t < to && (t - from) % 4 == 0) mm6_s10_sfx(SE_PATH);
}
static int map_step(int k, int c)                                    /* 1 = over */
{
    const Times t = times(k);
    if (k == 0) {
        if (c >= 1 && c < t.leave + 0x100 && !mm6_music10_sfx_on(SE_SAUCER)) mm6_s10_sfx(SE_SAUCER);   /* (it loops; the select page's chime may still hold the effects) */
        if (c == t.leave + 0x100) mm6_music10_sfx_stop(SE_SAUCER);
        if (c == t.leave + DAY) mm6_s10_song(M10_WILYCASTLE_S);
    } else if (c == 1) mm6_s10_song(k == 4 ? M10_WILYCASTLE_L : M10_WILYCASTLE_S);
    path_sound(k, c - t.path);
    if (k == 4 && c >= t.up && c < t.there && (c - t.up) % 4 == 0) mm6_s10_sfx(SE_PATH);
    if (k == 4) path_sound(5, c - t.there);
    return c >= t.end;
}
static void path_draw(int k, int t, int y)
{
    int m = 3 * k;
    const int grow = path_grows(k);
    if (t < 0) return;
    if ((t -= path_wait(k)) < 0) t = 0;
    else if (t < grow || k == 4) ++m;                                /* (the lift's path moves on, whole) */
    else { t -= grow; m += 2; }
    mm6_s9_sprite(S10(0x95), m, t, 0x80, y, 0, 0);
}
static void saucer_draw(int t)                                       /* $80120A84, its lid $80120CD4 */
{
    enum { WILY = 0x91, Y = 0x70 };
    if (t < 0 || t >= LEAVE + SWING) return;
    int m = 10, x = t < 160 ? t - 0x20 : 0x80, lid = 0;
    if (t >= LEAVE) {
        const int s = t - LEAVE + 1, half = (t - LEAVE) / 64;
        m += half;
        x += (int)lround(sin(2 * s * 3.14159265358979 / 128) * (0x6000 - half * 0xDB6) / 256);
    } else if (t >= LID) {
        const int s = t - LID;
        lid = s < LID_MOVE ? s : s < LID_MOVE + LID_WAIT ? LID_MOVE : 2 * LID_MOVE + LID_WAIT - s;
        if (lid < 0) lid = 0;
        if (s < 2 * LID_MOVE + LID_WAIT) mm6_s9_sprite(S10(WILY), 1, s, x, Y + 8, 0, 0);
    }
    mm6_s9_sprite(S10(WILY), m, t, x, Y, 0, 0);
    if (m == 10) mm6_s9_sprite(S10(WILY), 9, t, x, Y - lid / 2, 0, 0);
}
static void map_draw(int k, int c)
{
    const Times t = times(k);
    const int second = k == 4 && c >= t.space, dark = second ? t.dark2 : t.dark, storm = c - dark;
    int view = VIEW;
    mm6_s9_clear();
    if (storm >= 0 && storm < STORM && (storm & 8)) mm6_s9_backdrop(0xFFFE);
    if (second) {
        mm6_s9_palette(F10_MAP, 1);
        mm6_s10_colors(F10_MAP, 1, storm >= 0 ? 3 : 2, storm >= 0 ? storm : c - t.space, 1);
        view = station_view(c - t.space);
        mm6_s9_screen(F10_MAP, 1, 1, 0, 0, 0, -view, NULL, 0);
        path_draw(5, c - t.there, 0x70);
    } else {
        const int ride = k == 4 && c >= t.up ? c - t.up : 0;
        if (k == 0) {
            const int down = c - t.leave - 30;
            view = down < 0 ? VIEW0 : down / 4 < 65 ? VIEW0 - 1 - down / 4 : VIEW - 1;
        }
        mm6_s9_palette(F10_MAP, 0);
        if (ride >= RIDE_DARK) mm6_s10_colors(F10_MAP, 0, 4, ride - RIDE_DARK, 0);
        else if (storm >= 0) mm6_s10_colors(F10_MAP, 0, 1, storm, 0);
        else mm6_s10_colors(F10_MAP, 0, k == 0 ? 3 : 0, k == 0 ? c - t.leave : 0, 0);
        view = (view - 4 * ride) & 511;
        mm6_s9_screen(F10_MAP, 0, 0, 0, 0, 0, -view, NULL, 0);
        if (view > 512 - P9_LINES) mm6_s9_screen(F10_MAP, 0, 0, 0, 0, 0, 512 - view, NULL, 0);
        if (ride < 40) path_draw(k, c - t.path, 0x70 + 4 * ride);
        if (ride) {                                                  /* the lift: in from above, stands, goes on down ($80120950) */
            const int y = ride < 56 ? -0x6E + 4 * ride : ride < 0x78 ? 0x72 : 0x72 + 4 * (ride - 0x78);
            if (y <= 0xE0) mm6_s9_sprite(S10(0x95), 14, ride, 0x80, y, 0, 0);
        }
        if (k == 0) saucer_draw(c - FADE);
    }
    if (c < FADE) mm6_s9_fade(c);
    if (c >= t.out) mm6_s9_fade(c >= t.end ? 0 : FADE - (c - t.out));
}

/* ---- the host --------------------------------------------------------------------------------------- */
static int ready(void) { return s_on && s_loaded; }
int mm6_scene10_wanted(void) { return ready() || mm6_scene7_wanted() || mm6_ending7_wanted(); }
int mm6_scene10_active(void) { return S.phase == PH_RUN || S.phase == PH_FIN || T.on || mm6_title7_active() || mm6_scene7_active() || mm6_ending7_active(); }   /* [T7] MM7's title, its castle and its ending are painted the same way */
static void overlay(void) { mm6_view_overlay_scene9(mm6_scene10_active()); }

int mm6_scene10_begin(int scene, int arg)
{
    static int qa_done;
    const char *qa = getenv("MM6_SCENE10");
    if (!ready() || cyc_mod_isolated() || scene < MM6_SCENE10_MAP || scene > MM6_SCENE10_CURE) return 0;
    memset(&S, 0, sizeof S);
    S.phase = PH_PENDING; S.scene = (uint8_t)scene; S.arg = (uint8_t)(scene == MM6_SCENE10_MAP && arg >= 0 && arg < 5 ? arg : scene == MM6_SCENE10_STORY && arg >= 1);
    S.e.part = (uint8_t)(scene == MM6_SCENE10_ENDING ? (arg == 2 ? P10_BASS : arg == 1 ? P10_PROTO : P10_MEGA) : scene == MM6_SCENE10_FOUR ? P10_FOUR : scene == MM6_SCENE10_CURE ? (arg == 2 ? P10_TREBLE : P10_CURE) : arg >= 1 ? P10_CITY : P10_BASE);
    if (qa && *qa && !qa_done) {
        const int n = strchr(qa, ':') ? atoi(strchr(qa, ':') + 1) : 0;
        qa_done = 1;
        S.arg = 0;
        if (!strncmp(qa, "map:", 4)) { S.scene = MM6_SCENE10_MAP; S.arg = (uint8_t)(n >= 0 && n < 5 ? n : 0); }
        else if (!strncmp(qa, "story:", 6)) { S.scene = MM6_SCENE10_STORY; S.e.part = (uint8_t)(P10_BASE + (n > 0 && n < 3 ? n : 0)); }
        else if (!strcmp(qa, "four")) { S.scene = MM6_SCENE10_FOUR; S.e.part = P10_FOUR; }
        else if (!strcmp(qa, "cure")) { S.scene = MM6_SCENE10_CURE; S.e.part = P10_CURE; }
        else if (!strcmp(qa, "treble")) { S.scene = MM6_SCENE10_CURE; S.e.part = P10_TREBLE; }
        else { S.scene = MM6_SCENE10_ENDING; S.e.part = !strcmp(qa, "days") ? P10_DAYS : !strcmp(qa, "roll") ? P10_ROLL : !strcmp(qa, "proto") ? P10_PROTO : !strcmp(qa, "bass") ? P10_BASS : P10_MEGA; }
    }
    return 1;
}
static int scene_step(uint8_t held, uint8_t pressed)                 /* 1 = the whole scene is over */
{
    if (S.scene == MM6_SCENE10_MAP) return map_step(S.arg, (int)++S.clock);
    if (!mm6_e10_step(&S.e, held, pressed)) return 0;
    const int p = S.e.part;
    if (trace()) fprintf(stderr, "[scene10] part %d over at frame %u\n", p, (unsigned)S.frames);
    if (S.scene == MM6_SCENE10_STORY) {
        if (p >= P10_LAB || S.arg || S.e.quit) { S.scene = MM6_SCENE10_MAP; S.arg = 0; S.clock = 0; mm6_s10_song(-1); }   /* START: all of it, to the map */
        else mm6_e10_start(&S.e, p + 1);
        return 0;
    }
    if (p == P10_CURE || p == P10_TREBLE) { S.scene = MM6_SCENE10_MAP; S.arg = 1; S.clock = 0; mm6_s10_song(-1); return 0; }
    if (p == P10_ROLL || p == P10_FOUR) return 1;
    mm6_e10_start(&S.e, p == P10_DAYS ? P10_ROLL : P10_DAYS);
    return 0;
}
int mm6_scene10_on_map(void)                                         /* 3B:BB4C: take MM6's castle map over */
{
    if (mm6_scene7_on_map() || mm6_ending7_on_map()) return 1;                               /* [MM7] */
    if (S.phase != PH_PENDING || cyc_mod_isolated()) return 0;
    S.version = SS_VERSION;
    for (int i = 0; i < 9; ++i) S.saved[i] = R(k_saved[i]);
    S.phase = PH_RUN;
    W(0xFD, 0);
    cyc_mod_io_write(0x2001, 0);
    for (int i = 0; i < 0x20; ++i) W(0x0360 + i, 0x0F);
    W(0x46, 1);
    W(0xDC, 0x1A);                                                   /* MM6: its silent track */
    if (S.scene != MM6_SCENE10_MAP) mm6_e10_start(&S.e, S.e.part);
    overlay();
    if (trace()) fprintf(stderr, "[scene10] scene %d arg %d starts\n", S.scene, S.arg);
    CycModRegs r;
    cyc_mod_regs(&r);
    uint8_t s = (uint8_t)(r.s - 2);                                  /* push $BB4E: "return" to BB4F */
    W(0x0100 + (uint8_t)(s + 1), 0x4E);
    W(0x0100 + (uint8_t)(s + 2), 0xBB);
    r.s = s;
    cyc_mod_set_regs(&r);
    return 1;
}
int mm6_scene10_on_wait(void)                                        /* 3E:C5F6, from BB51: one frame */
{
    if (mm6_scene7_on_wait() || mm6_ending7_on_wait()) return 1;                              /* [MM7] */
    if ((S.phase != PH_RUN && S.phase != PH_FIN) || cyc_mod_isolated()) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    uint16_t lo = (uint16_t)(0x0100 + (uint8_t)(r.s + 1)), hi = (uint16_t)(0x0100 + (uint8_t)(r.s + 2));
    if ((R(lo) | R(hi) << 8) != 0xBB53) return 0;
    if (S.phase == PH_FIN) {
        for (int i = 0; i < 9; ++i) W(k_saved[i], S.saved[i]);
        for (int i = 0; i < 256; ++i) W(0x0200 + i, 0xF8);
        W(0xFD, 0);
        W(0x48, 0x50);                                               /* the NMI turns rendering off */
        mm6_music10_stop();
        mm6_music10_sfx_stop(SE_SAUCER);
        S.phase = S.scene == MM6_SCENE10_ENDING ? PH_SELECT : PH_OFF;
        overlay();
        if (trace()) fprintf(stderr, "[scene10] scene %d done after %u frames\n", S.scene, (unsigned)S.frames);
        W(lo, 0x9D); W(hi, 0xBB);                                    /* after the wait: BB9E RTS */
    } else {
        ++S.frames;                                                  /* the first two only let MM6's silent track in */
        if (S.frames == 3) {
            const char *skip = getenv("MM6_SCENE10_SKIP");
            for (int n = skip ? atoi(skip) : 0; n > 0; --n) if (scene_step(0, n & 1 ? 0x40 : 0)) break;
        }
        if (S.frames > 2 && scene_step(R(0x40), R(0x42))) S.phase = PH_FIN;
        W(lo, 0x4E); W(hi, 0xBB);                                    /* after the wait: BB4F again */
        cyc_mod_io_write(0x2001, 0);
    }
    r.a = 1;
    cyc_mod_set_regs(&r);
    return 1;
}
int mm6_scene10_on_select(void)                                      /* 3E:CDC0 after the ending: MM6's stage select (CD41), MM10's page */
{
    if (mm6_ending7_on_select()) return 1;                           /* [MM7] */
    if (S.phase != PH_SELECT || cyc_mod_isolated()) return 0;
    memset(&S, 0, sizeof S);
    W(0x51, 0);
    mm6_select_show_game(10);
    mm6_save_write();
    CycModRegs r;
    cyc_mod_regs(&r);
    uint8_t s = (uint8_t)(r.s - 2);
    W(0x0100 + (uint8_t)(s + 1), 0x40);
    W(0x0100 + (uint8_t)(s + 2), 0xCD);
    r.s = s;
    cyc_mod_set_regs(&r);
    return 1;
}
int mm6_scene10_skip_ending(int now)
{
    if (mm6_ending7_skip(now)) return 1;                             /* [MM7] */
    if (S.phase != PH_RUN || S.scene != MM6_SCENE10_ENDING) return 0;
    if (now) S.phase = PH_FIN;
    return 1;
}
/* [T10] the remix's title: MM10's story and title painted over MM6's title loop, one frame per loop frame, as
 * mm6_scene9_title_* do MM9's; MM6's menu logic (mm6_save.c) stays in charge */
int mm6_scene10_title_can_play(void) { return s_on && s_title_loaded; }
int mm6_scene10_title_begin(void)
{
    if (!mm6_scene10_title_can_play() || cyc_mod_isolated()) return 0;
    memset(&T, 0, sizeof T);
    for (int i = 0; i < 9; ++i) T.saved[i] = R(k_saved[i]);
    T.on = 1; T.story = mm6_title_part() != MM6_TITLE_ONLY;
    if (T.story) mm6_y10_start(&T.y); else T.t.in_intro = 1;         /* (the title starts after the first frame, with its song) */
    W(0xDC, 0x1A);                                                   /* MM6: its silent track (not the title's) */
    overlay();
    if (trace()) fprintf(stderr, "[scene10] title starts\n");
    return 1;
}
int mm6_scene10_title_in_intro(void) { return T.on && (T.story || T.t.in_intro); }
void mm6_scene10_title_frame(uint8_t held)
{
    if (!T.on || cyc_mod_isolated()) return;
    overlay();                                                       /* (back from MM6's options screen) */
    if (T.frames++ == 0) return;                                     /* MM6's title asks for its silent track this frame: it would stop a song */
    if (trace() && T.story && T.frames > 1) {
        static int st = -1;
        if (st != T.y.st) fprintf(stderr, "[scene10] title frame %u: story state %d\n", (unsigned)T.frames, st = T.y.st);
    }
    if (T.frames == 2 && !T.story) mm6_t10_start(&T.t);
    if (T.story) { if (mm6_y10_step(&T.y, held)) { T.story = 0; if (mm6_title_part() == MM6_INTRO_ONLY) { mm6_title_over(); return; } mm6_t10_start(&T.t); if (trace()) fprintf(stderr, "[scene10] title frame %u: the title\n", (unsigned)T.frames); } }
    else if (mm6_t10_step(&T.t)) { T.story = 1; mm6_y10_start(&T.y); T.y.prev = held; if (mm6_title_part() == MM6_TITLE_ONLY) mm6_title_over(); if (trace()) fprintf(stderr, "[scene10] title frame %u: the story again\n", (unsigned)T.frames); }
}
void mm6_scene10_title_pause(void)                                   /* MM6's own screen for a while */
{
    if (!T.on) return;
    for (int i = 0; i < 9; ++i) W(k_saved[i], T.saved[i]);
    mm6_view_overlay_scene9(0);
}
void mm6_scene10_title_end(void)
{
    if (!T.on) return;
    for (int i = 0; i < 9; ++i) W(k_saved[i], T.saved[i]);
    W(0x48, 0x50);                                                   /* the NMI turns rendering off */
    if (trace()) fprintf(stderr, "[scene10] title ends after %u frames\n", (unsigned)T.frames);
    memset(&T, 0, sizeof T);
    overlay();
}
int mm6_scene10_picture(void)
{
    if (mm6_title7_active()) { mm6_title7_picture(); return 1; }     /* [T7] */
    if (mm6_scene7_picture() || mm6_ending7_picture()) return 1;                              /* [MM7] */
    if (T.on) {
        if (!s_title_loaded) mm6_s9_clear();
        else if (T.story) mm6_y10_draw(&T.y);
        else mm6_t10_draw(&T.t);
        return 1;
    }
    if (!mm6_scene10_active() || !s_loaded) return 0;
    if (S.phase == PH_FIN || S.frames < 3) mm6_s9_clear();
    else if (S.scene == MM6_SCENE10_MAP) map_draw(S.arg, (int)S.clock);
    else mm6_e10_draw(&S.e);
    return 1;
}

/* ---- savestate -------------------------------------------------------------------------------------- */
static int ss_get(uint8_t *out, int cap)
{
    if (S.phase == PH_OFF) return 0;
    if (cap < (int)sizeof S) return -1;
    S.version = SS_VERSION;
    memcpy(out, &S, sizeof S);
    return (int)sizeof S;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len != (int)sizeof S || in[0] != SS_VERSION || in[1] > PH_SELECT || in[2] > MM6_SCENE10_CURE || in[3] > 4) return 0;
    End10 e;
    uint32_t clock;
    memcpy(&clock, in + ((uint8_t *)&S.clock - (uint8_t *)&S), sizeof clock);
    memcpy(&e, in + ((uint8_t *)&S.e - (uint8_t *)&S), sizeof e);
    return clock < 0x10000 && mm6_e10_valid(&e);
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    memset(&S, 0, sizeof S);
    if (len && s_loaded) memcpy(&S, in, sizeof S);
    overlay();
    return 1;
}
static int tt_get(uint8_t *out, int cap)                             /* [T10] a record of its own: none without this title, so older states load */
{
    if (!T.on) return 0;
    if (cap < (int)sizeof T) return -1;
    T.version = 1;
    memcpy(out, &T, sizeof T);
    return (int)sizeof T;
}
static int tt_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len != (int)sizeof T || in[0] != 1 || in[1] != 1 || in[2] > 1) return 0;
    Sty10 y;
    Ttl10 t;
    memcpy(&y, in + ((uint8_t *)&T.y - (uint8_t *)&T), sizeof y);
    memcpy(&t, in + ((uint8_t *)&T.t - (uint8_t *)&T), sizeof t);
    return mm6_y10_valid(&y) && mm6_t10_valid(&t);
}
static int tt_set(const uint8_t *in, int len)
{
    if (!tt_valid(in, len)) return 0;
    memset(&T, 0, sizeof T);
    if (len && s_title_loaded) memcpy(&T, in, sizeof T);
    overlay();
    return 1;
}
void mm6_scene10_enable(int on)
{
    s_on = on;
    mm6_scene7_enable(on);
    mm6_ending7_enable(on);
    memset(&T, 0, sizeof T);
    memset(&S, 0, sizeof S);
}
void mm6_scene10_register(void)
{
    mm6_title7_register();
    mm6_scene7_register();
    mm6_ending7_register();
    nes_mod_register_savestate_hook("mm6.scene10", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.scene10", ss_valid);
    nes_mod_register_savestate_hook("mm6.title10", tt_get, tt_set);
    nes_mod_register_savestate_validator("mm6.title10", tt_valid);
}
