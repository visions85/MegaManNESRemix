/* mm6_update.c - is there a newer release? (issue 101; user, 2026-12-30: a line with a link; the game does not update itself)
 *
 * When the launcher shows its first page, a thread asks GitHub for the latest release of the remix, once a run. A game started without the
 * launcher asks nothing. Only the name of the release is read from the answer ("tag_name": "v0.99.7"), and only when it is all numbers;
 * the page the launcher opens is the address below, never one from the answer. No network, no answer, another answer: no line.
 *
 * On a computer the system's own curl does it (launcher_cover.h, which gets the PlayStation covers of other games that way): nothing to link
 * or to ship. Windows has it since 10 (2018), macOS always, most Linux systems too. Android: GameActivity.fetch(), over Java.
 *
 * config.ini [Game]: UpdateCheck = off (the box on the launcher's Settings page), UpdateSkip = the version the player skipped. */
#include "mm6_update.h"
#include <string.h>

#ifdef CYC_WITH_RECOMP_UI
#include "launcher_cover.h"
#include "recomp_launcher.h"
#ifdef __ANDROID__
#include "mm6_android.h"
#endif
#include <SDL.h>
#include <stdlib.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#define ASK "https://api.github.com/repos/visions85/MegaManNESRemix/releases/latest"
#define PAGE "https://github.com/visions85/MegaManNESRemix/releases/latest"
enum { IDLE, ASKING, DONE };
enum { PARTS = 4, VERSION_CAP = 24, ANSWER_CAP = 1 << 16 };   /* (the name stands near the start of the answer, before the notes) */
static SDL_atomic_t s_state;
static char s_latest[VERSION_CAP];                      /* the thread's, until s_state is DONE; "": nothing known */
static char s_skip[VERSION_CAP];
static int s_off;

/* "0.99.6": 1 to 4 numbers. 0: anything else ("development", "0.97.2-android"). */
static int numbers(const char *s, int v[PARTS])
{
    memset(v, 0, PARTS * sizeof *v);
    for (int i = 0; i < PARTS; ++i) {
        int digits = 0;
        for (; *s >= '0' && *s <= '9'; ++s) {
            if (++digits > 6) return 0;
            v[i] = v[i] * 10 + *s - '0';
        }
        if (!digits) return 0;
        if (!*s) return 1;
        if (*s++ != '.') return 0;
    }
    return 0;
}
/* A is newer than B, as numbers: 0.99.10 is newer than 0.99.9, and 0.99 is the same as 0.99.0. False when either is no version. */
static int newer_than(const char *a, const char *b)
{
    int x[PARTS], y[PARTS];
    if (!numbers(a, x) || !numbers(b, y)) return 0;
    for (int i = 0; i < PARTS; ++i) if (x[i] != y[i]) return x[i] > y[i];
    return 0;
}
/* The release's name out of GitHub's answer, without its "v". In the notes every quote has a backslash before it, so they cannot hold the key. */
static void read_answer(const char *text, char out[VERSION_CAP])
{
    static const char key[] = "\"tag_name\"";
    int v[PARTS];
    out[0] = 0;
    const char *p = strstr(text, key);
    if (!p) return;
    p += sizeof key - 1;
    p += strspn(p, " \t\r\n");
    if (*p++ != ':') return;
    p += strspn(p, " \t\r\n");
    if (*p++ != '"') return;
    if (*p == 'v') ++p;
    const size_t n = strcspn(p, "\"");
    if (p[n] != '"' || n >= VERSION_CAP) return;
    memcpy(out, p, n);
    out[n] = 0;
    if (!numbers(out, v)) out[0] = 0;
}

static int ask(char *text, size_t cap)
{
#ifdef __ANDROID__
    return mm6_android_fetch(ASK, text, cap);
#else
    /* curl writes a file: in the player's own temporary folder on Windows, else beside config.ini. */
    static const char name[] = "update-check.tmp";
    char path[1024];
#ifdef _WIN32
    char dir[MAX_PATH + 1];
    const DWORD len = GetTempPathA(sizeof dir, dir);
    if (!len || len >= sizeof dir) return 0;
    snprintf(path, sizeof path, "%smega-man-nes-remix-%s", dir, name);
#else
    char *base = SDL_GetBasePath();
    const int len = snprintf(path, sizeof path, "%s%s", base ? base : "./", name);
    SDL_free(base);
    if (len < 0 || len >= (int)sizeof path) return 0;
#endif
    if (launcher_cover_fetch_curl(NULL, ASK, path) != 0) return 0;
    FILE *f = fopen(path, "rb");
    const size_t n = f ? fread(text, 1, cap - 1, f) : 0;
    if (f) fclose(f);
    remove(path);
    text[n] = 0;
    return n > 0;
#endif
}
static int SDLCALL look(void *unused)
{
    (void)unused;
    char *text = malloc(ANSWER_CAP);
    if (text && ask(text, ANSWER_CAP)) read_answer(text, s_latest);
    free(text);
    SDL_AtomicSet(&s_state, DONE);
    return 0;
}

/* ---- the launcher --------------------------------------------------------- */
static const char *newer(void *ctx)
{
    (void)ctx;
    int own[PARTS];
    if (s_off) return NULL;
    if (SDL_AtomicGet(&s_state) == IDLE) {
        SDL_AtomicSet(&s_state, ASKING);
        SDL_Thread *t = numbers(CYC_BUILD_VERSION, own) ? SDL_CreateThread(look, "update check", NULL) : NULL;   /* (a build without a version has nothing to compare) */
        if (t) SDL_DetachThread(t);
        else SDL_AtomicSet(&s_state, DONE);
    }
    if (SDL_AtomicGet(&s_state) != DONE || !newer_than(s_latest, CYC_BUILD_VERSION)) return NULL;
    return s_skip[0] && !newer_than(s_latest, s_skip) ? NULL : s_latest;
}
static void skip(void *ctx, const char *version) { (void)ctx; snprintf(s_skip, sizeof s_skip, "%s", version); }
static int enabled(void *ctx) { (void)ctx; return !s_off; }
static void enable(void *ctx, int on) { (void)ctx; s_off = !on; }
const RecompLauncherCUpdateCheck mm6_update_check = {.newer = newer, .page_url = PAGE, .skip = skip, .enabled_get = enabled, .enabled_set = enable,
#if !defined(__ANDROID__) && !defined(__APPLE__)       /* (there the new one takes the old one's place) */
    .note = "The page says how to keep your saves.",
#endif
    };

/* ---- config.ini [Game] ---------------------------------------------------- */
void mm6_update_load_setting(const char *key, const char *value)
{
    int v[PARTS];
    if (!strcmp(key, "UpdateCheck")) s_off = !strcmp(value, "off") || !strcmp(value, "0");
    else if (!strcmp(key, "UpdateSkip") && strlen(value) < sizeof s_skip && numbers(value, v)) snprintf(s_skip, sizeof s_skip, "%s", value);
}
void mm6_update_save_settings(FILE *f)
{
    if (s_off) fprintf(f, "# the launcher does not look for a newer version\nUpdateCheck = off\n");
    if (s_skip[0] && newer_than(s_skip, CYC_BUILD_VERSION)) fprintf(f, "UpdateSkip = %s\n", s_skip);
}
#else
void mm6_update_load_setting(const char *key, const char *value) { (void)key; (void)value; }
void mm6_update_save_settings(FILE *f) { (void)f; }
#endif
