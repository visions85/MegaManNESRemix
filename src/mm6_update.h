/* Is there a newer release? (mm6_update.c) The game says so before its title (mm6_upscreen.c). */
#ifndef MM6_UPDATE_H
#define MM6_UPDATE_H
#include <stdio.h>
struct RecompLauncherCUpdateCheck;
extern const struct RecompLauncherCUpdateCheck mm6_update_check;   /* the launcher's line, while a game is missing, and its box */
void mm6_update_begin(void);                /* a window's start: asks, on a thread of its own, once a run */
int mm6_update_asking(void);                /* no answer yet */
const char *mm6_update_offer(void);         /* the newer version, NULL: none, skipped, switched off or not known yet */
const char *mm6_update_own(void);           /* this one */
int mm6_update_can(void);                   /* it can be put in place here (else there is the page) */
void mm6_update_install(void);              /* mm6_selfupdate_run with it */
void mm6_update_skip(const char *version);  /* config.ini remembers it */
double mm6_update_size(void);               /* its bytes */
void mm6_update_restart(void);              /* closes the window, as its close box does: the new version starts after it */
int mm6_update_page(void);                  /* the download page in a browser; 0: none opened */
int mm6_update_check_setting(int on);       /* look at each start: -1 reads it */
void mm6_update_load_setting(const char *key, const char *value);   /* config.ini [Game] */
void mm6_update_save_settings(FILE *f);
#endif
