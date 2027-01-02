/* The Nintendo Switch's side of the program (mm6_switch.c, mm6_switch_pads.c; docs/SWITCH.md). */
#ifndef MM6_SWITCH_H
#define MM6_SWITCH_H
#include <stdbool.h>
#include <stddef.h>
/* What an https address answers, as text (its start, if CAP is too small). Waits for the network: not for the program's own thread. False: no answer. */
bool mm6_switch_fetch(const char *url, char *out, size_t cap);
/* Posts a ZIP to an https address: the status with the start of the answer's text in OUT, 0 without an answer. Waits, as above. */
int mm6_switch_post(const char *url, const char *zip, char *out, size_t cap);
/* The console's keyboard over the whole screen, until the player is done: false when they cancel, and TEXT stays. */
bool recomp_switch_keyboard(const char *head, char *text, size_t cap);
/* mm6_switch_pads.c: before SDL starts; and the controllers read again, at most once a millisecond, with SDL's events for what changed. */
void mm6_switch_pads_start(void);
void mm6_switch_pads_update(void);
/* In a menu A is yes and B is back, as on the rest of the console, whatever they do in a stage (cyc_host_extras.h, pads). */
struct CycBindings;
struct CycInputFrame;
struct CycInputState;
void mm6_switch_pads_game(bool menu, const struct CycBindings *b, const struct CycInputFrame *in, struct CycInputState *st);
#endif
