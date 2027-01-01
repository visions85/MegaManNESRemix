/* Leaving a stage by the window SELECT opens: to the stage select, to its start again, to the title (mm6_exit.c). */
#ifndef MM6_EXIT_H
#define MM6_EXIT_H
#include <stdint.h>

void mm6_exit_register_first(void);       /* before the castles' modules: its hook at 3E:CD84 comes first */
void mm6_exit_register(void);
void mm6_exit_enable(int on);

/* mm6_retry.c, while the stage loop is held: the stage ends now */
enum { MM6_LEAVE_SELECT, MM6_LEAVE_RETRY, MM6_LEAVE_QUIT };
int mm6_exit_ready(void);
void mm6_exit_leave(int how);
/* mm6_save.c, 3F:F2B4 (the CONTINUE / RETRY screen): 1 = not shown, the stage starts again */
int mm6_exit_retry_screen(void);

/* mm6_select.c, 3F:F18A on MM6's page: A = $08 (the centre: Mr. X Fortress 1) becomes the MM6
 * fortress stage reached ($51 8-15) when one was left by EXIT STAGE or saved. */
int mm6_exit_fortress_choice(int a);

/* Save byte (version 10): the MM6 fortress stage reached, $51 8-15, or 0. */
uint8_t mm6_exit_fortress(void);
void mm6_exit_set_fortress(uint8_t b);   /* also forgets the capsules */
/* Save bytes (version 11): MM6 Wily 3's capsules done as left ($0348-$034B), put back on its next load. */
void mm6_exit_caps(uint8_t out[4]);
void mm6_exit_set_caps(const uint8_t in[4]);
#endif
