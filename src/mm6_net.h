#pragma once
#include <stdint.h>
enum {MM6_COOP_LINES=128};                          /* (mm6_host.c: CPU time for the second player's turn) */
unsigned mm6_host_lines(int slowdown,int coop);
typedef struct {int coop,independent,roster,proto,mode,start,weapons,wide,flicker,lines,wait;} Mm6Settings;
int mm6_net_locked(void);
int mm6_net_begun(void);                          /* the same, and already while the match is set up (its power-on) */
/* seconds of the clock, for a random pick; online the same on every peer, whenever it plays the frame again */
uint32_t mm6_net_clock(void);
/* an optional file was accepted (its FNV-1a, or another number of its own): online both peers must have the same ones */
void mm6_net_file(uint32_t hash);
void mm6_host_power_again(void);
int mm6_host_page_turn(void);                  /* L / R pressed anew in this frame: -1 / 1, once; for the menus' pages */
int mm6_host_random_press(void);               /* X likewise: 1, once; for the stage select (issue 136) */
uint32_t mm6_host_cart_hash(void);
int mm6_net_view_allowed(int mode);
int mm6_net_simulation_width(int local_width);
void mm6_net_note_option(const char *name);
Mm6Settings mm6_host_settings(void);
int mm6_host_apply_settings(Mm6Settings settings,int local_seat);
int mm6_host_view_preference(void);
void mm6_host_view_set(int mode);
int mm6_proto_source_hash(uint8_t out[32]);
