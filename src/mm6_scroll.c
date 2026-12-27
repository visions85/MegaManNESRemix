/* From one room into the next in half the time. MM6 moves the picture 2 px a frame: two seconds a room, every room. Its loops
 * ($D73D right, $D77D left; $D7CA, $D807, $D855, $D892 up and down) go 4 px a frame here, half as often. All the rest is
 * theirs: a new row or column every 8 px (every other frame), and the player, who comes as far as he did. In play (the
 * simulation), so the same for everybody: no setting. */
#include "mm6_scroll.h"
#include "cyc_mod.h"
#include "mod_function_hooks.h"
#include <stdio.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define W(a, v) cyc_mod_poke((uint16_t)(a), (uint8_t)(v))
enum { STEP = 0x6D, LEFT = 0x07, PLAYER_Y = 0x04CB, SPEED = 0xEB };

/* a loop's first instruction; X counts its frames down from 120 */
static int vertical(uint16_t address)
{
    CycModRegs r;
    if (cyc_mod_isolated()) return 0;
    cyc_mod_regs(&r);
    if (r.x == 0x78) {
        r.x = 0x3C;
        W(STEP, (int8_t)R(STEP) * 2);
        cyc_mod_set_regs(&r);
    }
    /* he moves 1 px whenever X is a multiple of 4: now at the even numbers between as well */
    if ((r.x & 3) == 2) W(PLAYER_Y, R(PLAYER_Y) + (address == 0xD7CA || address == 0xD807 ? 1 : -1));
    return 0;
}
/* $07 counts them. To the left the first five frames (to page X $F4) are apart and keep their 2 px: 5 x 2 + 61 x 4 = 254 */
static int horizontal(uint16_t address)
{
    if (cyc_mod_isolated()) return 0;
    if (address == 0xD73D && R(LEFT) == 0x80) { W(LEFT, 0x40); W(STEP, 4); }
    if (address == 0xD77D && R(LEFT) == 0x7F) { W(LEFT, 0x42); W(STEP, -4); }
    return 0;
}
static int walk(uint16_t address)                              /* his way in: 0.26 px a frame to the right, 0.31 to the left */
{
    if (cyc_mod_isolated()) return 0;
    if (address == 0xD748) W(SPEED, 0x84);
    else if (R(LEFT) <= 0x3D) W(SPEED, 0x60);
    return 0;
}

void mm6_scroll_register(void)
{
    static const struct { const char *id; uint16_t at; int (*run)(uint16_t); } hooks[] = {
        {"mm6.scroll.up-right", 0xD7CA, vertical}, {"mm6.scroll.up-left", 0xD807, vertical},
        {"mm6.scroll.down-right", 0xD855, vertical}, {"mm6.scroll.down-left", 0xD892, vertical},
        {"mm6.scroll.right", 0xD73D, horizontal}, {"mm6.scroll.left", 0xD77D, horizontal},
        {"mm6.scroll.walk-right", 0xD748, walk}, {"mm6.scroll.walk-left", 0xD79C, walk}};
    for (unsigned i = 0; i < sizeof hooks / sizeof *hooks; ++i)
        if (!nes_mod_register_function_entry_plugin(hooks[i].id, hooks[i].at, hooks[i].run) || !nes_mod_set_function_hook_enabled(hooks[i].id, 1))
            fprintf(stderr, "[scroll] hook %s not registered\n", hooks[i].id);
}
