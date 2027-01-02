#pragma once
#include <stdint.h>
void mm6_coop_register(void);
void mm6_coop_power(void);
void mm6_coop_input(uint8_t buttons[2]);
void mm6_coop_beam_tap(int seat);             /* a short SELECT: he beams out, or back in */
void mm6_coop_end(void);
void mm6_coop_arrival(void);
void mm6_coop_set(int enabled,int roster);
void mm6_coop_build(void);
void mm6_coop_latch(void);
int mm6_coop_has_frame(void);
void mm6_coop_draw(uint32_t *out,int width,int origin,const uint8_t *opaque,uint8_t *claimed);
int mm6_coop_enabled(void);
int mm6_coop_ready(void);
int mm6_coop_live(int seat);
int mm6_coop_rides(int seat,int slot);      /* he stands on that object of the stage's */
int mm6_coop_wait_both(void);
void mm6_coop_wait_set(int both);
int mm6_coop_teleport(int seat);
int mm6_coop_beam(int *distance);             /* the beam of a stage's start is there: how far from it the partner's comes down */
int mm6_coop_seat(void);
int mm6_coop_character(void);
int mm6_coop_character_for(int seat);
int mm6_coop_independent(void);
int mm6_coop_view_mode(void);
void mm6_coop_view_set(int mode);
int mm6_coop_view_rects(int left[2]);
int mm6_coop_scene_locked(void);
int mm6_coop_scene_drawn(void);
/* The crossover stages' bosses, gimmicks and teleporters were written for one Mega Man: they read and write slot 0. In
 * co-op an object sees the player nearest to it, and what runs at the frame's end sees the leader. These cover the rest;
 * without co-op each does nothing (and says so), so the old way goes on.
 * _lock: no input for either player while it is asked for every frame (time stops, a boss's entrance). 0 = no co-op, 1 =
 *   done, the caller leaves out its own way of holding him, 2 = one was hurt: not locked. It ends by itself: nobody stays.
 * _stun_add: this player is stunned (use it under MM6_EACH_PLAYER); _stun: every frame of the stun, no input for those who
 *   are (0 = no co-op), last = its end; _stunned: is this one.
 * _keep: every frame an object holds a player: all of them go on seeing him. 0 = he is gone, this is the other one.
 * _script: every frame of a scripted walk: as _keep; he leads, and the other player gets no input.
 * _lead: from an object's code: this player leads from the next turn on. _leading: that is still to come.
 * _mute: this player gets no input for this turn and the next. _pad: from the frame's end: his pad for the next turn.
 * _filter: as _pad, every frame of a ride: his own buttons (those in keep) and the given ones. After a _pad or _filter
 *   $40/$42 at the frame's end are what was given, not what he holds: _held is (without co-op $40).
 * _down: at the frame's end, what this player pressed on his turn, as $42 there without co-op (in co-op $42 is used up by then).
 * _pressed: what either player just pressed while they had no input (a message that waits for a button).
 * _solo: from the frame's end, every frame of a ride with one seat: the leader has it, the other beams out until it is over.
 * _bytes: at both ends of a player's turn: the bytes a gimmick keeps for one player (up to 16; one gimmick a stage).
 *   _bytes_of: where they are kept for this seat (seat 0's in the gimmick's own place), for one that does not swap them.
 * _touch: at the frame's end: act() for the leader, then _other; 1 when one of them did it.
 * MM6_EACH_PLAYER: the statement for this player, then for the other in slot 0's place (never leave it by break, return
 *   or goto). _swap is its half: the other player in; the second call puts him back.
 * _other: at the frame's end: act() once more as the other player; if it returns 1 he is the leader from now on.
 * _busy: the frame ended in the middle of a turn (slow frames).
 * _warp: a teleporter to another stage or page: both keep their energy; returns the hp for slot 0 after the landing. */
int mm6_coop_busy(void);
int mm6_coop_lock(void);
void mm6_coop_stun_add(void);
int mm6_coop_stun(int last);
int mm6_coop_stunned(void);
int mm6_coop_keep(void);
void mm6_coop_script(void);
void mm6_coop_lead(void);
int mm6_coop_leading(void);
void mm6_coop_mute(void);
void mm6_coop_pad(int held,int pressed);
void mm6_coop_filter(int keep,int held,int pressed);
int mm6_coop_held(void),mm6_coop_down(void);
int mm6_coop_pressed(void);
void mm6_coop_solo(void);
void mm6_coop_bytes(uint8_t *at,int count);
uint8_t *mm6_coop_bytes_of(int seat,uint8_t *at);
int mm6_coop_touch(int (*act)(void));
int mm6_coop_swap(void);
int mm6_coop_other(int (*act)(void));
int mm6_coop_warp(void);                      /* he leaves by a teleporter that reloads the stage: his energy; both players' energy, ammo and weapons are noted */
#define MM6_EACH_PLAYER for(int each_=1;each_;each_=each_==1 && mm6_coop_swap()?2:each_==2?(mm6_coop_swap(),0):0)
int mm6_coop_test_poke(const char *value);
int mm6_coop_read(int seat,int address);
void mm6_coop_write(int seat,int address,int value);
uint8_t *mm6_coop_kept(int seat);
enum { MM6_PERSONAL_CAP=384,MM6_PERSONAL_OLD=320 };   /* _OLD: in save states from before the crossover weapons' bytes were personal */
/* a player's bytes from such a state: those added since were one set for both, and are in RAM. _loaded: the weapons' own record is in too. */
void mm6_coop_widen(uint8_t ram[MM6_PERSONAL_CAP]);
void mm6_coop_loaded(void);
/* the crossover weapons (mm6_weapons.c): each player has his own energies, shots and time stop
 * _hit: this player's shot hit the object in slot; _hitter: from that object's code: the weapon of the hit it is taking
 *   (0 = one of MM6's), -1 = none.
 * _any: 1 when fn(arg), which only reads RAM (and may hit an object), is so for one of the players.
 * _plat_made / _plat: a player's platform in an enemy slot: its routine, for who stands on it, else whose it is.
 * _solid: the platform is solid from above for those over it. _grant: weapon k is new: the other player has it too. */
void mm6_coop_hit(int slot);
int mm6_coop_hitter(void);
int mm6_coop_any(int (*fn)(int),int arg);
void mm6_coop_plat_made(int slot);
void mm6_coop_plat(int slot,void (*run)(int));
void mm6_coop_solid(int slot,int on);
void mm6_coop_grant(int address,int shared);
void mm6_coop_menu_copy(int seat,uint8_t out[MM6_PERSONAL_CAP]);
void mm6_coop_menu_capture(uint8_t out[MM6_PERSONAL_CAP]);
void mm6_coop_menu_project(const uint8_t in[MM6_PERSONAL_CAP]);
void mm6_coop_menu_commit(int seat,const uint8_t in[MM6_PERSONAL_CAP]);
void mm6_coop_colors(int seat,const uint8_t colors[8]);
int mm6_coop_json(char *out,int cap);
