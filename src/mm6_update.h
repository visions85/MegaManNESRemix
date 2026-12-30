/* Is there a newer release? The launcher's line about it (mm6_update.c). */
#ifndef MM6_UPDATE_H
#define MM6_UPDATE_H
#include <stdio.h>
struct RecompLauncherCUpdateCheck;
extern const struct RecompLauncherCUpdateCheck mm6_update_check;
void mm6_update_load_setting(const char *key, const char *value);   /* config.ini [Game] */
void mm6_update_save_settings(FILE *f);
#endif
