/* Where the nine games come from (mm6_files.c): the command line, the picks made in the launcher, folders. */
#ifndef MM6_FILES_H
#define MM6_FILES_H
#include <stdbool.h>
#include <stdio.h>
struct RecompLauncherCGameFiles;
/* CycHostExtras' hooks of the same names (cyc_host_extras.h) */
const char *mm6_files_find(void *ctx, const char *given);
bool mm6_files_ready(void *ctx, bool tell);
void mm6_files_load_setting(void *ctx, const char *key, const char *value);
void mm6_files_save_settings(void *ctx, FILE *f);
extern const struct RecompLauncherCGameFiles mm6_files_list;   /* the launcher's list of games (a build with the launcher) */
/* --mm1-rom ... --mm5-rom, --mm-rom-dir, --mm7-dir, --mm9-dir, --mm10-dir: 1 taken, 0 taken but not usable, -1 another option */
int mm6_files_option(const char *name, const char *value);
void mm6_files_power(void);        /* the game starts: ends the program if one of the games is not there */
#endif
