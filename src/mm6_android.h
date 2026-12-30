/* The Android app's side of the program (mm6_android.c). */
#ifndef MM6_ANDROID_H
#define MM6_ANDROID_H
#include <stdbool.h>
#include <stddef.h>
/* Moves a game the picker copied (a file, or a folder) to where the app keeps it: a file with a name: <app folder>/<place>/<name>; a folder
 * (name NULL): <app folder>/<place>, in place of what was there. out: where it is now. A path that is not the picker's copy stays as it is. */
bool mm6_android_keep(const char *path, const char *place, const char *name, char *out, size_t cap);
void mm6_android_clean(void);   /* deletes the picker's copy, if it was not kept */
/* What an https address answers, as text (its start, if CAP is too small). Waits for the network: not for the program's own thread. False: no answer. */
bool mm6_android_fetch(const char *url, char *out, size_t cap);
/* Posts a ZIP to an https address: the status with the start of the answer's text in OUT, 0 without an answer. Waits, as above. */
int mm6_android_post(const char *url, const char *zip, char *out, size_t cap);
#endif
