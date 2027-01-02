/* mm6_bug_post.c - sends a bug report to the remix's maker (user, 2026-12-30: "have the bug report command upload the report to my server").
 *
 * The engine does the rest (cyc_bug_upload.h): the box that asks, the ZIP without the player's name, the thread this runs on, and another try
 * at the next start. The server takes one ZIP of up to 64 MB and answers with the name it gave the report; it gives nothing back to anybody.
 *
 * On a computer the system's own curl does it, as for the update check (mm6_update.c). Android: GameActivity.post(), over Java.
 * The Switch: libcurl (mm6_switch.c). */
#include "mm6_bug_post.h"

#ifdef CYC_WITH_RECOMP_UI
#include "launcher_cover.h"
#ifdef __ANDROID__
#include "mm6_android.h"
#endif
#ifdef __SWITCH__
#include "mm6_switch.h"
#endif
#include <SDL.h>
#include <stdio.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#define PLACE "https://mmbugs.lunarprops.com/v1/report"

int mm6_bug_post(void *ctx, const char *zip, char *answer, size_t cap)
{
    (void)ctx;
    answer[0] = 0;
#ifdef __ANDROID__
    return mm6_android_post(PLACE, zip, answer, cap);
#elif defined(__SWITCH__)
    return mm6_switch_post(PLACE, zip, answer, cap);
#else
    char path[1400];                                    /* beside the ZIP: curl writes the answer into a file */
    if (snprintf(path, sizeof path, "%s.answer", zip) >= (int)sizeof path) return -1;
    const int status = launcher_cover_send_curl(PLACE, zip, "Content-Type: application/zip", path);
    SDL_RWops *f = SDL_RWFromFile(path, "rb");           /* (UTF-8 on every system) */
    if (f) {
        answer[SDL_RWread(f, answer, 1, cap - 1)] = 0;
        SDL_RWclose(f);
    }
#ifdef _WIN32
    wchar_t wide[1400];
    if (MultiByteToWideChar(CP_UTF8, 0, path, -1, wide, 1400)) DeleteFileW(wide);
#else
    remove(path);
#endif
    return status;
#endif
}
#else
int mm6_bug_post(void *ctx, const char *zip, char *answer, size_t cap) { (void)ctx; (void)zip; (void)answer; (void)cap; return -1; }
#endif
