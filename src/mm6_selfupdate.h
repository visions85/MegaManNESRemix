/* Puts a new version of the game in the place of this one (mm6_selfupdate.c), for the launcher's line about it (mm6_update.c). */
#ifndef MM6_SELFUPDATE_H
#define MM6_SELFUPDATE_H
#include <stddef.h>
struct RecompLauncherCUpdateStatus;
void mm6_selfupdate_start(void);                                    /* once, early: finishes or undoes what an earlier run left behind */
int mm6_selfupdate_file(const char *version, char *out, size_t cap); /* the release's file for this system; 0: there is none */
int mm6_selfupdate_possible(void);                                  /* a packed release or AppImage in a folder that can be written; looks at the disk */
void mm6_selfupdate_run(const char *version, double size);          /* on a thread of its own; size of the file in bytes, 0: not known */
void mm6_selfupdate_stop(void);
void mm6_selfupdate_status(struct RecompLauncherCUpdateStatus *out);
const char *mm6_update_test(void);                                  /* mm6_update.c: a server on this computer instead of GitHub, or NULL */
int mm6_update_newer(const char *a, const char *b);                 /* mm6_update.c: A is a later version than B */
#define MM6_UPDATE_SIGNED "SHA256SUMS.txt"
#endif
