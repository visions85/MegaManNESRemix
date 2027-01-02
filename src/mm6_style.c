/* [STYLE] OPTIONS, PRESENTATION (user, 2027-01-02): whose screens the remix shows around the stages.
 *
 * STYLE REMIX is the remix as it always was: a random game's intro with its title, a random game's weapon-get, save and game over
 * screens. STYLE MEGA MAN N takes all five from that game. STYLE CUSTOM has a row for each: RANDOM, a game, and for the last three
 * MATCH STAGE, the game of the stage being played.
 *
 * A game without such a screen of its own has its neighbour's (stand_in): Mega Man 1 has no weapon-get screen, Rockman 7 FC's and Mega
 * Man 10's save and game over screens are not built. Mega Man 1 and 3 have no intro: their title comes at once.
 *
 * Online every part is random, as in REMIX: each computer has its own settings, and both must show the same.
 * Settings file: "presentation" (the style), "intro-screen", "title-screen", "weapon-get", "save-screen", "game-over-screen". A file
 * from before 0.99.22 has only "weapon-get": that was a choice of its own, so it becomes CUSTOM.
 * QA: MM6_STYLE=style[,intro,title,weapon get,save,game over]. */
#include "mm6_style.h"
#include "mm6_crossover.h"
#include "mm6_net.h"
#include "mm6_save.h"
#include <stdio.h>
#include <stdlib.h>

static int s_style, s_custom[MM6_PARTS];
static const char *const k_key[MM6_PARTS] = {"intro-screen", "title-screen", "weapon-get", "save-screen", "game-over-screen"};

static int is_game(int v) { return v >= 1 && v <= 10 && v != 8; }
static int valid(int part, int v)
{
    if (v == MM6_SHOW_RANDOM) return 1;
    if (part == MM6_PART_INTRO) return v == MM6_SHOW_REMIX || (is_game(v) && v != 1 && v != 3);
    if (part == MM6_PART_TITLE) return is_game(v);
    if (v == MM6_SHOW_STAGE) return 1;
    return is_game(v) && (part == MM6_PART_WGET ? v != 1 : v != 7 && v != 10);
}
/* whose screen stands in for one that game g does not have */
static int stand_in(int part, int g)
{
    if (part == MM6_PART_INTRO) return g == 1 || g == 3 ? MM6_SHOW_NONE : g;
    if (part == MM6_PART_WGET) return g == 1 ? 2 : g;
    if (part == MM6_PART_SAVE || part == MM6_PART_OVER) return g == 7 ? 6 : g == 10 ? 9 : g;
    return g;
}
int mm6_style(int set)
{
    if (set >= 0) s_style = set == MM6_STYLE_CUSTOM || is_game(set) ? set : MM6_STYLE_REMIX;
    return s_style;
}
int mm6_style_custom(int part, int set)
{
    if (set >= 0) s_custom[part] = valid(part, set) ? set : MM6_SHOW_RANDOM;
    return s_custom[part];
}
int mm6_style_shows(int part)
{
    if (mm6_net_begun() || s_style == MM6_STYLE_REMIX) return MM6_SHOW_RANDOM;
    return s_style == MM6_STYLE_CUSTOM ? s_custom[part] : stand_in(part, s_style);
}
int mm6_style_game(int part)
{
    const int v = mm6_style_shows(part);
    if (v != MM6_SHOW_STAGE) return v;
    const int k = mm6_crossover_current();
    return stand_in(part, k >= 0 && k < MM6X_STAGES ? mm6x_game_of(k) : 6);
}
void mm6_style_load(void)
{
    const char *e = getenv("MM6_STYLE");
    if (e && *e) {
        int v[1 + MM6_PARTS] = {0};
        (void)sscanf(e, "%d,%d,%d,%d,%d,%d", &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]);
        mm6_style(v[0] < 0 ? 0 : v[0]);
        for (int i = 0; i < MM6_PARTS; ++i) mm6_style_custom(i, v[1 + i] < 0 ? 0 : v[1 + i]);
        return;
    }
    for (int i = 0; i < MM6_PARTS; ++i) { const int v = mm6_save_setting(k_key[i]); mm6_style_custom(i, v < 0 ? 0 : v); }
    const int v = mm6_save_setting("presentation");              /* (the file says 1 + the style: 0 is "not there") */
    mm6_style(v > 0 ? v - 1 : s_custom[MM6_PART_WGET] ? MM6_STYLE_CUSTOM : MM6_STYLE_REMIX);
}
void mm6_style_write(void *file)
{
    FILE *const f = file;
    int any = s_style;
    for (int i = 0; i < MM6_PARTS; ++i) { any |= s_custom[i]; if (s_custom[i]) fprintf(f, "%s %d\n", k_key[i], s_custom[i]); }
    if (any) fprintf(f, "presentation %d\n", 1 + s_style);
}
