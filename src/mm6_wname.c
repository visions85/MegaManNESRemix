/* The weapon's name above Mega Man for a moment after an L/R switch (mm6_host.c).
 *
 * Text: MM6's own menu font, read from the cart at run time: PRG bank $11
 * $9000 + 16 * tile, tiles '0'-'9' $01-$0A, 'A'-'Z' $20-$39, '.' $46 (one
 * plane). Each glyph becomes sprite colour 2 (the weapon's light colour in
 * sprite palette 0) with a colour-1 shadow one pixel down-right.
 *
 * Tiles: lent into sprite tiles $71-$78, the equipped weapon's shot tiles (the
 * switch removed its shots). The name shows for NAME_FRAMES frames, or until
 * the player fires (B) or the stage stops drawing; then $71-$78 get their
 * owners back: Mega Man's form gfxset (3F:96C7 table) and the MM6 weapon's
 * own gfxset over it, as 3E:C95C loads them; a crossover weapon's tiles are
 * re-poked by mm6_weapons.c every frame (3F:E41C) anyway.
 *
 * Drawn at 3F:E1E1 (MM6's sprite draw, before its objects: the name wins the
 * sprite priority), re-poked every frame it shows. The letters stay in
 * $71-$78 as long as sprites with them are on the screen: until the NMI
 * (3E:C02E) that sends the first list drawn without them. The tiles go back
 * there, with that list: the shot that ended the name is in it already (an
 * Item was drawn with the letters for some frames: issue 134). State: the
 * savestate record "mm6.wname". */
#include "mm6_wname.h"
#include "mm6_proto.h"
#include "mm6_coop.h"
#include "mm6_lang.h"
#include "mm6_weapons.h"
#include "cyc_mod.h"
#include "mod_function_hooks.h"
#include "mod_runtime.h"
#include "mod_savestate.h"
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
#define NAME_FRAMES 60
#define FIRST_TILE 0x71
#define MAX_CHARS 8
#define GAP 2

/* name: the letters in $71-$78; timer: frames left to draw it; hold: its
 * letters stay in $71-$78 undrawn (mm6_weapons.c re-pokes a crossover weapon's
 * tiles every frame): GAP = a list with them may still go out, 1 = the list
 * without them is made and the NMI sends it next; next: a name waiting for
 * hold to end */
typedef struct { char name[MAX_CHARS + 1], next[MAX_CHARS + 1]; uint8_t timer, hold; } Name;
static Name s_name[2];                          /* (each player's in co-op; else the first) */
#define s s_name[mm6_coop_seat()]
static int s_at, s_end;                       /* OAM indices of the letters drawn last (for the frame they are drawn in) */
static uint8_t *s_out;                          /* (within mm6_wname_guest: the glyphs go there) */

static unsigned prg(unsigned bank, unsigned addr) { return mm6_controls_prg(bank, addr); }
static int font_tile(char c)
{
    if (c >= '0' && c <= '9') return 1 + c - '0';
    if (c >= 'A' && c <= 'Z') return 0x20 + c - 'A';
    return c == '.' ? 0x46 : -1;
}
/* key: a letter (mm6_lang.c), or MARK + a Japanese one's mark, a sprite of its own above it. 0: nothing to see */
enum { MARK = 0x10000 };
static int glyph(int key, uint8_t g[8])
{
    if (key >= MARK) { mm6_lang_mark(key - MARK, 1, g); return 1; }
    if (key > 127) return mm6_lang_glyph(key, g);
    const int t = font_tile((char)key);
    for (int y = 0; y < 8 && t >= 0; ++y) g[y] = (uint8_t)prg(0x11, 0x9000 + 16 * t + y);
    return t >= 0;
}
static void put_glyph(int dst, const uint8_t g[8])
{
    uint8_t lo[8], hi[8];
    for (int y = 0; y < 8; ++y) {
        uint8_t shadow = (uint8_t)(y ? g[y - 1] >> 1 : 0);
        hi[y] = g[y];
        lo[y] = (uint8_t)(shadow & ~g[y]);
    }
    if (s_out) { memcpy(s_out + 16 * dst, lo, 8); memcpy(s_out + 16 * dst + 8, hi, 8); return; }
    for (int y = 0; y < 8; ++y) {
        cyc_mod_chr_poke((uint16_t)(0x1000 + 16 * dst + y), lo[y]);
        cyc_mod_chr_poke((uint16_t)(0x1000 + 16 * dst + 8 + y), hi[y]);
    }
}
/* tile per character (0 = blank), the glyphs into $71.. */
static uint8_t s_mark[MAX_CHARS];               /* (with it: the tiles of the marks above) */
static void poke_name(uint8_t tile[MAX_CHARS])
{
    int seen[MAX_CHARS], n = 0, c, m;
    const char *name = mm6_tr(s.name);          /* (it is kept in English) */
    memset(tile, 0, MAX_CHARS); memset(s_mark, 0, sizeof s_mark);
    for (int i = 0; i < MAX_CHARS && (c = mm6_lang_next(&name, &m)) != 0; ++i)
        for (int k = 0; k < (m ? 2 : 1); ++k) {
            const int key = k ? MARK + m : c;
            uint8_t g[8];
            int j = 0;
            if (!glyph(key, g)) continue;
            while (j < n && seen[j] != key) ++j;
            if (j == MAX_CHARS) continue;       /* (no tile left) */
            if (j == n) { seen[n] = key; put_glyph(FIRST_TILE + n, g); ++n; }
            (k ? s_mark : tile)[i] = (uint8_t)(FIRST_TILE + j);
        }
}
/* $71-$78 back to Mega Man's form and the MM6 weapon (3E:C95C descriptors at 37:8000) */
static void copy_gfx(unsigned id)
{
    unsigned d = 0x8000 + 4 * id;
    unsigned count = prg(0x37, d) * 16, dest = prg(0x37, d + 1) * 16, low = prg(0x37, d + 2), flags = prg(0x37, d + 3);
    dest |= (flags & 128) << 5;
    unsigned src = (low | ((flags & 1) << 8)) * 16, bank = (flags & 126) >> 1;
    for (unsigned i = 0; i < count; ++i) {
        unsigned a = dest + i;
        if (a < 0x1000 + 16 * FIRST_TILE || a >= 0x1000 + 16 * (FIRST_TILE + MAX_CHARS)) continue;
        unsigned at = src + i;
        cyc_mod_chr_poke((uint16_t)a, (uint8_t)prg(bank + (at >> 13), 0x8000 + (at & 8191)));
    }
}
static void give_back(void)
{
    unsigned form = R(0x9B), weapon = R(0x0699);
    if (form > 2) form = 0;
    copy_gfx(prg(0x38, 0x96C7 + form));
    if (weapon >= 1 && weapon <= 9) copy_gfx(prg(0x3F, 0xF708 + weapon));
}
static void copy_name(char *dst, const char *src)
{
    memset(dst, 0, MAX_CHARS + 1);
    for (int i = 0; i < MAX_CHARS && src[i]; ++i) dst[i] = src[i] >= 'a' && src[i] <= 'z' ? (char)(src[i] - 32) : src[i];
}
static void stop(void) { if (s.timer) { s.timer = 0; s.hold = GAP; } s.next[0] = 0; }

void mm6_wname_show(const char *name)
{
    if (!name || !*name) { stop(); return; }
    if (s.timer || s.hold) { stop(); copy_name(s.next, name); return; }
    copy_name(s.name, name);
    s.timer = NAME_FRAMES;
}
void mm6_wname_hide(void) { stop(); }
/* the pause menu opens (mm6_weapons.c): the name goes, with the letters already in the sprites, which came up with the menu */
void mm6_wname_menu(void)
{
    (void)mm6_wname_clear();
    for (int o = s_at; o < s_end; o += 4) W(0x0200 + o, 0xF8);
    s_at = s_end = 0;
}
int mm6_wname_clear(void)
{
    int up = 0;
    for (int i = 0; i < 2; ++i) {
        up |= s_name[i].timer || s_name[i].hold || s_name[i].next[0];
        mm6_wname_fired(i); s_name[i].next[0] = 0;
    }
    return up;
}
int mm6_wname_up(void) { return (s.timer || s.hold) && !mm6_weapons_menu_open(); }
void mm6_wname_fired(int seat)
{
    Name *n = &s_name[seat & 1];
    if (n->timer) { n->timer = 0; n->hold = GAP; }
}

static void draw_name(const uint8_t tile[MAX_CHARS])
{
    int n = mm6_lang_cells(mm6_tr(s.name), 0);
    if (n > MAX_CHARS) n = MAX_CHARS;
    int px = ((R(0x046F) << 8) | R(0x0486)) - ((R(0x57) << 8) | R(0x56)), py = (R(0x04CB) - R(0xF9)) & 0xFF;   /* (as MM6's sprites, 3F:E2A9: the picture goes up or down) */
    int x = px - 4 * n, y = py - 30;
    if (x < 0) x = 0;
    if (x + 8 * n > 256) x = 256 - 8 * n;
    if (y < 8 || (R(0x58) && R(0xED) >= 0x80)) y = py + 18;      /* no room above: below him; and all the way up to the next room, where he comes from the top */
    s_at = R(0x8C);
    for (int i = 0; i < 2 * n; ++i) {
        const int t = (i < n ? tile : s_mark)[i % n];
        if (!t) continue;
        int o = R(0x8C);
        if (o >= 0xFC) break;
        W(0x0200 + o, i < n ? y : y - 7); W(0x0201 + o, t); W(0x0202 + o, 0); W(0x0203 + o, x + 8 * (i % n));
        W(0x8C, o + 4);
    }
    s_end = R(0x8C);
}
/* the sprite at OAM index i is one of this frame's letters (they are no part of the scene: mm6_crossover.c's clouds leave them) */
int mm6_wname_letter(int i) { return i >= s_at && i < s_end; }
/* the letters are off the screen: $71-$78 are the weapon's again, or the next name's (on_draw puts its letters in) */
static void let_go(void)
{
    s.hold = 0;
    if (!s.next[0]) { give_back(); mm6_weapons_retile(); return; }
    memcpy(s.name, s.next, sizeof s.name); s.next[0] = 0;
    s.timer = NAME_FRAMES;
}
/* 3E:C02E, the NMI has just sent the sprites (a slow frame's does not come here) */
static int on_sent(uint16_t addr)
{
    (void)addr;
    if (!cyc_mod_isolated() && s.hold == 1 && !mm6_weapons_menu_open()) let_go();
    return 0;
}
static int on_draw(uint16_t addr)
{
    (void)addr;
    if (cyc_mod_isolated()) return 0;
    s_at = s_end = 0;
    if (!s.timer && !s.hold) return 0;
    if (mm6_weapons_menu_open()) { stop(); s.hold = GAP; return 0; }   /* paused: it stood in the menu, over the weapons (issue 112); the tiles go back after it */
    uint8_t tile[MAX_CHARS];
    if (s.hold) {
        poke_name(tile);
        if (--s.hold) return 0;
        let_go();
        if (!s.timer) return 0;
    }
    poke_name(tile);
    if ((!mm6_coop_ready() && (R(0x42) & 0x40)) || !R(0x03A0) || !--s.timer) { s.timer = 0; s.hold = 1; return 0; }   /* fired (co-op: mm6_coop.c says so), gone, or done */
    draw_name(tile);
    return 0;
}
/* co-op (mm6_coop.c): the name of the player whose sprites are being made into a picture, his tiles in out ($1000-$17FF); no
 * tiles are lent, so nothing waits. 1: his sprites from $8C on are the letters */
int mm6_wname_guest(uint8_t *out)
{
    uint8_t tile[MAX_CHARS];
    s.hold = 0;
    if (!s.timer && s.next[0]) { memcpy(s.name, s.next, sizeof s.name); s.next[0] = 0; s.timer = NAME_FRAMES; }
    if (!s.timer || !--s.timer) return 0;
    s_out = out; poke_name(tile); s_out = NULL;
    draw_name(tile);
    return 1;
}

static int ss_get(uint8_t *out, int cap)
{
    const int n = (int)sizeof(Name) * (mm6_coop_enabled() ? 2 : 1);
    if (cap < n) return -1;
    memcpy(out, s_name, (size_t)n);
    return n;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || (len != (int)sizeof(Name) && len != (int)sizeof s_name)) return 0;
    Name t[2]; memset(t, 0, sizeof t); memcpy(t, in, (size_t)len);
    for (int i = 0; i < 2; ++i) if (t[i].timer > NAME_FRAMES || t[i].name[MAX_CHARS] || t[i].next[MAX_CHARS] || t[i].hold > GAP) return 0;
    return 1;
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    memset(s_name, 0, sizeof s_name);
    if (len) memcpy(s_name, in, (size_t)len);
    return 1;
}
void mm6_wname_enable(int on)
{
    if (!on) memset(s_name, 0, sizeof s_name);
    nes_mod_set_function_hook_enabled("mm6.wname.draw", on);
    nes_mod_set_function_hook_enabled("mm6.wname.sent", on);
}
NES_MOD_CONSTRUCTOR(register_mm6_wname)
{
    nes_mod_register_function_entry_plugin("mm6.wname.draw", 0xE1E1, on_draw);
    nes_mod_register_savestate_hook("mm6.wname", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.wname", ss_valid);
    nes_mod_register_function_entry_plugin("mm6.wname.sent", 0xC02E, on_sent);
    nes_mod_set_function_hook_enabled("mm6.wname.draw", 0);
    nes_mod_set_function_hook_enabled("mm6.wname.sent", 0);
}
