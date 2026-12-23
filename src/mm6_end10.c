/* [E10] Mega Man 10's Endless Attack: mm6_end9.c built again. MM10 has MM9's rules, number for number (DOL: chooser $8003CDA4, state
 * $8050FFA8, screen count $8003CB98, level into the damage he takes $800583E4, segments $802E9368, arenas $802E9308); its map (st11.bin), its
 * teleporters' places and its Robot Masters are its own.
 * QA: MM6_END10_SEED, _WARP, _STAGES, _BOSS_HP, _LEVEL, _TRACE as MM6_END9_*. */
#define mm6_end9_best mm6_end10_best
#define mm6_end9_set_best mm6_end10_set_best
#define mm6_end9_last mm6_end10_last
#define mm6_end9_forget_last mm6_end10_forget_last
#define mm6_end9_there mm6_end10_there
#define mm6_end9_start mm6_end10_start
#define mm6_end9_level mm6_end10_level
#define mm6_end9_guest mm6_end10_guest
#define mm6_end9_guest_page mm6_end10_guest_page
#define mm6_end9_result mm6_end10_result
#define mm6_end9_stage_begin mm6_end10_stage_begin
#define mm6_end9_leave mm6_end10_leave
#define mm6_end9_frame mm6_end10_frame
#define mm6_end9_enable mm6_end10_enable
#define mm6_end9_register mm6_end10_register
#define mm6_end9_paint mm6_end10_paint
#define mm6_end9_segs mm6_end10_segs
#define mm6_end9_ready mm6_end10_ready
#define mm6_end9_take mm6_end10_take
#define END10 1
#include "mm6_crossover.h"
#include "mm6_spec10.h"
#include "mm6_endnes.h"
#define FIRST MM6X_END10_FIRST
#define TAG "end10"
#define QA(n) getenv("MM6_END10_" n)
#define END_OF mm6x10_end
#define PAGE_OF MM6_ENDLESS_PAGE
#define RM_FIRST MM6X_MM10_FIRST
#include "mm6_end9.c"
