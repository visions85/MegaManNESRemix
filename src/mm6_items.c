/* [ITEMS] The shop's things in the pause menu (user, 2026-12-22). The menu's strip has an items side left of the weapons
 * (mm6_weapons.c): these two columns, then Rush and the utility items. First column: what is bought once, A puts it
 * away or takes it out again (the hair goes round: helmet, brown, blue). Second: Roll's costume, then what is used
 * up, with how many he has; A uses Eddie's call and the guard power up, as the tank box does; Beat's call and the shock
 * guard come by themselves. No state of its own: mm6_shop.c has it. */
#include "mm6_items.h"
#include "mm6_bass.h"
#include "mm6_char.h"
#include "mm6_coop.h"
#include "mm6_lang.h"
#include "mm6_shop.h"
#include "cyc_mod.h"
#include <string.h>

int mm6_items_ready(void) { return mm6_shop_ready() && !mm6_coop_ready() && !cyc_mod_isolated(); }
static int flag_of(int i)
{
    static const int k[MM6_ITEMS_N] = {MM6_SHOP_BALANCER, MM6_SHOP_SHIELD, MM6_SHOP_STEP, MM6_SHOP_CHARGER, MM6_SHOP_HAIR,
                                       MM6_SHOP_COSTUME, MM6_SHOP_N_EDDIE, MM6_SHOP_N_BEAT, MM6_SHOP_N_GUARD, MM6_SHOP_N_SHOCK};
    return k[i] == MM6_SHOP_HAIR && mm6_bass_treble() ? MM6_SHOP_JUMP : k[i];   /* [JUMP] Bass has no hair to change: his double jump */
}
int mm6_items_has(int i)
{
    const int f = flag_of(i);
    if (f == MM6_SHOP_HAIR) return !mm6_char_who() && (mm6_shop_has(MM6_SHOP_HAIR) || mm6_shop_has(MM6_SHOP_BLUE));
    if (f == MM6_SHOP_N_GUARD && mm6_shop_guard_on()) return 1;
    return f >= MM6_SHOP_N_EDDIE ? mm6_shop_count(f) > 0 : mm6_shop_has(f);
}
const char *mm6_items_name(int i)
{
    static const char *const k[MM6_ITEMS_N] = {"BALANCER", "P.SHIELD", "S.BOOST", "CHARGER", "HAIR", "COSTUME", "EDDIE", "BEAT", "GUARD UP", "S.GUARD"};
    if (mm6_bass_treble() && flag_of(i) == MM6_SHOP_N_EDDIE) return "T.ITEM";
    if (mm6_bass_treble() && flag_of(i) == MM6_SHOP_N_BEAT) return "T.RESCUE";
    if (flag_of(i) == MM6_SHOP_JUMP) return "D.JUMP";
    return k[i];
}
static uint8_t font(char c) { return c >= 'A' && c <= 'Z' ? (uint8_t)(0x20 + c - 'A') : c >= '0' && c <= '9' ? (uint8_t)(1 + c - '0') : 0; }
void mm6_items_line(int i, Mm6Letter t[8])
{
    const int f = flag_of(i);
    const char *s = f >= MM6_SHOP_N_EDDIE ? "HAVE" : mm6_shop_on(f) ? "ON" : "OFF";
    if (f == MM6_SHOP_HAIR) s = mm6_shop_blue() ? "BLUE" : mm6_shop_hair() ? "BROWN" : "HELMET";
    if (f == MM6_SHOP_N_GUARD && mm6_shop_guard_on()) s = "IN USE";
    memset(t, 0, 8 * sizeof *t);
    mm6_words_read(mm6_tr(s), t, 8, font);
    if (*s == 'H' && f >= MM6_SHOP_N_EDDIE) t[5] = (uint8_t)(1 + mm6_shop_count(f));
    if (f == MM6_SHOP_CHARGER) {                             /* how full the next tank is: 28 units on four of MM6's bar tiles */
        int e = (mm6_shop_charge() * 16 + 27) / 28;
        for (int q = 4; q < 8; ++q, e -= 4) t[q] = (uint8_t)(e >= 4 ? 0x0F : e > 0 ? 0x0C + e : 0x0B);
    }
}
void mm6_items_dots(int i, const uint8_t pal[4], uint8_t px[256])
{
    const int f = flag_of(i);
    mm6_shop_menu_dots(f == MM6_SHOP_HAIR && mm6_shop_blue() ? MM6_SHOP_BLUE : f, pal, px);
}
void mm6_items_icon(int i, uint8_t tile, const uint8_t pal[4])
{
    const int f = flag_of(i);
    mm6_shop_menu_icon(f == MM6_SHOP_HAIR && mm6_shop_blue() ? MM6_SHOP_BLUE : f, tile, pal);
}
int mm6_items_use(int i)
{
    const int f = flag_of(i);
    if (!mm6_items_has(i)) return 0;
    if (f == MM6_SHOP_N_EDDIE) return mm6_shop_item_use(MM6_SHOP_EDDIE);
    if (f == MM6_SHOP_N_GUARD) return mm6_shop_item_use(MM6_SHOP_GUARD);
    if (f >= MM6_SHOP_N_EDDIE) return 0;
    if (f == MM6_SHOP_HAIR) {
        const int brown = mm6_shop_has(MM6_SHOP_HAIR), blue = mm6_shop_has(MM6_SHOP_BLUE);
        if (!mm6_shop_hair()) mm6_shop_wear(brown ? MM6_SHOP_HAIR : MM6_SHOP_BLUE, 1);
        else if (!mm6_shop_blue() && blue) mm6_shop_wear(MM6_SHOP_BLUE, 1);
        else mm6_shop_wear(mm6_shop_blue() ? MM6_SHOP_BLUE : MM6_SHOP_HAIR, 0);
    } else mm6_shop_wear(f, !mm6_shop_on(f));
    return 1;
}
