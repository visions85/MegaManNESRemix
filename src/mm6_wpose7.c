/* [WPOSE7] The poses of Mega Man 7's weapons, from Rockman 7 FC (F9 report 18ff65): the Slash Claw's stroke, and both arms up and then out to the
 * sides for the Wild Coil, the Junk Shield and the Scorch Wheel. Its other four weapons shoot.
 *
 * rm7fc.exe $48D72A draws him: a clock of the pose ([500], set where the weapon is fired, 1 less each frame) picks the cell of image/rockman.bmp, 32 x 32 px
 * each: claw (4940FC: 20 frames) row 20, arms row 18 (the same dots as 16 and 32 in other colours; 24 frames, the coil 18). On the ground he stands still and keeps
 * his side as long as it runs ($48EF36, $48F53E); so here too, and there is no picture of him walking like that.
 *
 * Only Mega Man has pictures there. The others' are put together from their own, as the Super Adapter's Proto Man: his body in their colours, their head where
 * his is, from the picture of them that looks the same way: standing, shooting on a ladder (from the side), climbing (from behind). Without his
 * helmet the body is his. Bass: torso and thighs dark grey, hands and boots white with an orange rim, the belt orange. */
#include "mm6_wpose7.h"
#include "mm6_bass.h"
#include "mm6_char.h"
#include "mm6_coop.h"
#include "mm6_crossover.h"
#include "mm6_enemies_ai.h"
#include "mm6_rm7fc.h"
#include "mm6_wpose.h"
#include "mod_runtime.h"
#include <string.h>

enum { N = MM6_BASS_W, CELL = 32, COLS = 12, CLAW_ROW = 20, ARMS_ROW = 18, LIGHT = 0x28, WHITE = 0x30, SKIN = 0x37 };
enum { MEGA, PROTO, BASS, HAIR };
enum { FRONT, SIDE, REAR };
/* px further down than there, on the ground, in the air, on a ladder: where the character's own pictures are (Mega Man's: each has one there that is the same dot for
 * dot; without his helmet and as Bass he is MM9's and MM10's, a dot higher, mm6_wpose.c; Proto Man's by his feet and face) */
static const int8_t k_down[4][3] = {{0, 5, 5}, {0, 6, -1}, {-1, 5, 4}, {-1, 5, 4}};
typedef struct { uint8_t y, n; uint8_t x[17][2]; } Head;   /* the rows of a picture that are the head, from y on: from, to */
/* each pose: the sheet's column; how the head looks; where it is, px from where it is in MM9's Mega Man (frame 0; from the side 14); the row from which on it
 * is behind the body; a dot of the trousers */
static const struct { uint8_t col, look; int8_t dx, dy; uint8_t under, tx, ty; } k_pose[MM6_WPOSE7_N] = {
    {0, FRONT, 2, 1, 99, 36, 32}, {1, FRONT, -1, 1, 99, 34, 32}, {2, SIDE, -3, 0, 25, 34, 31}, {3, SIDE, -4, 1, 26, 33, 32},          /* the claw: on the ground */
    {4, FRONT, -1, -5, 99, 32, 25}, {5, FRONT, -2, -5, 99, 31, 25}, {6, SIDE, -2, -6, 19, 31, 25}, {7, SIDE, -5, -5, 20, 30, 26},     /* in the air */
    {8, FRONT, 0, -4, 99, 32, 26}, {9, FRONT, 0, -4, 99, 32, 26}, {10, SIDE, -2, -5, 20, 32, 26}, {11, SIDE, -2, -5, 20, 32, 26},     /* on a ladder */
    {1, FRONT, 0, 1, 99, 34, 32}, {2, FRONT, 0, 1, 99, 34, 32}, {3, FRONT, -3, 1, 99, 33, 32},                                       /* the arms */
    {7, FRONT, 0, -5, 99, 33, 25}, {8, FRONT, -1, -5, 99, 33, 25}, {9, REAR, 1, -4, 99, 33, 26}, {10, REAR, 0, -4, 99, 32, 26}};
/* Mega Man's own head, what goes */
static const Head k_mega[2] = {{14, 13, {{26, 38}, {26, 38}, {26, 38}, {26, 38}, {26, 38}, {26, 38}, {26, 38}, {26, 38}, {26, 38}, {26, 38}, {27, 34}, {28, 34}, {29, 33}}},
    {15, 12, {{26, 34}, {26, 34}, {26, 36}, {26, 36}, {26, 36}, {26, 36}, {26, 36}, {26, 34}, {26, 34}, {27, 33}, {28, 32}, {28, 31}}}};
#define ALL {0, 63}
static const struct { uint8_t frame; int8_t dx, dy; Head h; } k_head[3][3] = {
    {{CYC_PROTO_IDLE0, 0, -2, {16, 12, {{26, 37}, {26, 37}, {26, 37}, {26, 37}, {26, 37}, {26, 37}, {26, 37}, {26, 37}, {27, 38}, {27, 37}, {29, 32}, {29, 32}}}},
     {CYC_PROTO_LADDER_FIRE1, 3, 5, {11, 10, {{25, 30}, {24, 31}, {23, 32}, {22, 33}, {22, 33}, {23, 33}, {23, 32}, {22, 31}, {22, 30}, {23, 29}}}}},   /* (from behind his helmet is Mega Man's, in red) */
    {{0, 0, 0, {12, 15, {ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, {26, 42}, {26, 42}, {26, 42}, {27, 42}, {28, 38}, {29, 37}}}},
     {14, 0, 0, {12, 14, {ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, {26, 43}, {26, 42}, {27, 39}, {28, 33}, {29, 32}}}},
     {22, 2, 0, {14, 13, {{22, 37}, {22, 37}, {22, 37}, {22, 37}, {22, 37}, {22, 37}, {22, 37}, {22, 37}, {22, 37}, {22, 37}, {22, 37}, {23, 37}, {26, 36}}}}},
    {{0, 0, 0, {14, 13, {ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, {26, 38}, {26, 38}, {27, 34}, {28, 34}, {29, 33}}}},
     {14, 0, 0, {15, 11, {{26, 34}, {26, 35}, {25, 36}, {25, 36}, {25, 37}, {26, 37}, {26, 36}, {26, 35}, {27, 34}, {28, 33}, {29, 32}}}},
     {28, 1, 2, {14, 11, {ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL, ALL}}}}};

static int cell(const uint8_t *sheet, int w, int pose, int x, int y)   /* dot x, y of the pose, turned to the left: 0 clear, 1 line, 2 light, 3 dark, 6 white, 7 skin */
{
    const int u = MM6_BASS_OX + 15 - x, v = y - MM6_BASS_OY + 29;
    if (u < 0 || u >= CELL || v < 0 || v >= CELL) return 0;
    const int c = sheet[((pose < MM6_WPOSE7_ARMS ? CLAW_ROW : ARMS_ROW) * CELL + v) * w + k_pose[pose].col * CELL + u];
    return c == 255 ? 0 : (c & 15) >= 13 ? 1 : c == LIGHT ? 2 : (c & 0x3F) == WHITE || (c & 0x3F) == 0x20 ? 6 : (c & 0x3F) == SKIN ? 7 : 3;
}
static int own_dot(int who, int frame, int x, int y)         /* of a picture of theirs, laid out as Bass's */
{
    if (x < 0 || x >= N || y < 0 || y >= N) return 0;
    if (who != PROTO) { const uint8_t *p = who == BASS ? mm6_bass_picture(frame) : mm6_hair_picture(frame); return p ? p[y * N + x] : 0; }
    const CycProtoAtlas *a = mm6_proto_atlas();
    if (!a) return 0;
    const CycProtoPose *p = &a->poses[frame];
    const int u = x - MM6_BASS_OX + p->origin_x, v = y - MM6_BASS_OY + 8 - p->top_y;
    return u < 0 || u >= p->width || v < 0 || v >= p->height ? 0 : p->pixels[v * 32 + u];
}
static int build(int who, int pose, uint8_t *out)
{
    static uint8_t body[N][N], gone[N][N], belt[N][N], to[N][N];   /* (scratch) */
    int w, h;
    const uint8_t *sheet = mm6_rm7_sheet("rockman", &w, &h);
    if (!sheet || w < COLS * CELL || h < (CLAW_ROW + 1) * CELL) return 0;
    const int look = k_pose[pose].look, dx = k_pose[pose].dx, dy = k_pose[pose].dy, under = k_pose[pose].under, arms_up = pose == 8 || pose == 9 || pose == 13 || pose == 15;
    for (int y = 0; y < N; ++y) for (int x = 0; x < N; ++x) body[y][x] = (uint8_t)cell(sheet, w, pose, x, y);
    memset(gone, 0, sizeof gone); memset(belt, 0, sizeof belt); memset(to, 0, sizeof to);
    if (who != MEGA && look != REAR) {                       /* his head goes; beside an arm that is up no more than its own dots */
        const Head *m = &k_mega[look];
        for (int r = 0; r < m->n; ++r) {
            const int y = m->y + r, x1 = look == SIDE && pose < 8 ? 38 : m->x[r][1];
            for (int x = m->x[r][0]; x <= x1; ++x) {
                const uint8_t *had = arms_up ? mm6_wpose_picture(0) : NULL;
                if (had && !had[y * N + x]) continue;
                if (y + dy < under) gone[y + dy][x + dx] = 1;
            }
        }
    } else if (who == BASS || who == HAIR)
        for (int y = 12; y < 22; ++y) for (int x = pose == 17 ? 28 : 26; x < (pose == 17 ? 39 : 37); ++x) gone[y][x] = 1;
    if (who == BASS) {                                       /* the trousers: all that is dark and joined to that dot */
        belt[k_pose[pose].ty][k_pose[pose].tx] = 1;
        for (int more = 1; more;) {
            more = 0;
            for (int y = 1; y < N - 1; ++y) for (int x = 1; x < N - 1; ++x)
                if (body[y][x] == 3 && !belt[y][x] && (belt[y - 1][x] || belt[y + 1][x] || belt[y][x - 1] || belt[y][x + 1])) belt[y][x] = (uint8_t)(more = 1);
        }
    }
    for (int y = 1; y < N - 1; ++y) for (int x = 1; x < N - 1; ++x) {
        int c = body[y][x];
        if (!c || gone[y][x]) continue;
        if (who == PROTO && c > 3) c -= 2;                   /* (his white 4, his skin 5) */
        if (who == BASS && c == 2) c = 3;
        else if (who == BASS && c == 3) {
            const int rim = belt[y][x] ? body[y - 1][x] == 2 : (body[y + 1][x] == 2 && !gone[y + 1][x]) || (body[y - 1][x] == 2 && !gone[y - 1][x]) ||
                (body[y][x + 1] == 2 && !gone[y][x + 1]) || (body[y][x - 1] == 2 && !gone[y][x - 1]);
            c = rim ? 2 : belt[y][x] ? 3 : 6;
        }
        to[y][x] = (uint8_t)c;
    }
    if (who != MEGA) {
        const int ix = who - PROTO, frame = k_head[ix][look].frame, hx = dx + k_head[ix][look].dx, hy = dy + k_head[ix][look].dy;
        const Head *m = &k_head[ix][look].h;
        for (int r = 0; r < m->n; ++r) for (int x = m->x[r][0]; x <= m->x[r][1]; ++x) {
            const int c = own_dot(who, frame, x, m->y + r), X = x + hx, Y = m->y + r + hy;
            if (c && X >= 0 && X < N && Y >= 0 && Y < N && (Y < under || !to[Y][X])) to[Y][X] = (uint8_t)c;
        }
        if (who == PROTO && look != REAR && (pose < 8 || pose >= MM6_WPOSE7_ARMS))   /* his scarf, behind him (on a ladder he has none) */
            for (int y = 24; y < 28; ++y) for (int x = 38; x < 48; ++x) {
                const int c = own_dot(PROTO, CYC_PROTO_IDLE0, x, y), X = x + dx - (look == SIDE ? 4 : 0), Y = y + dy - (look == SIDE ? 1 : 2);
                if (c > 4 && !to[Y][X]) to[Y][X] = (uint8_t)c;
            }
    }
    const int down = k_down[who][pose < MM6_WPOSE7_ARMS ? pose / 4 : pose < MM6_WPOSE7_ARMS + 3 ? 0 : pose < MM6_WPOSE7_ARMS + 5 ? 1 : 2];
    memset(out, 0, N * N);
    for (int y = 1; y < N - 1; ++y) if (y + down >= 0 && y + down < N) memcpy(out + (y + down) * N, to[y], N);
    return 1;
}
const uint8_t *mm6_wpose7_picture(int pose)
{
    static uint8_t pic[4][MM6_WPOSE7_N][N * N];             /* made of the player's files at the first use (no state) */
    static int8_t had[4][MM6_WPOSE7_N];
    const int who = pose / MM6_WPOSE7_N, n = pose % MM6_WPOSE7_N;
    if (pose < 0 || who > HAIR) return NULL;
    if (!had[who][n] || who == HAIR) had[who][n] = build(who, n, pic[who][n]) ? 1 : -1;   /* (his hair may be blue the next time) */
    return had[who][n] > 0 ? pic[who][n] : NULL;
}
int mm6_wpose7_who(int pose)
{
    static const uint8_t k[4] = {MM6_BODY_POSE, 0, MM6_CHAR_BASS, MM6_BODY_HAIR};
    return k[pose / MM6_WPOSE7_N & 3];
}
int mm6_wpose7_body(Mm6ProtoBody *b)
{
    const int type = mm6_wpose_now(), kind = R(0x94), t = R(0x97);
    if (type < MM6_WPOSE_CLAW || kind == 3) return 0;
    if (R(0x9B) || mm6_proto_beaming() || mm6_controls_hurt() || mm6_wpose_stone() || R(0x03A0) != 4 || R(0x03E5) >= 28) return 0;
    const int ladder = kind == 4 || kind == 5, air = kind == 7, all = mm6_wpose_frames();
    int pose;
    if (type == MM6_WPOSE_CLAW) pose = (t >= 16 ? 0 : t >= 12 ? 1 : t >= 8 ? 2 : 3) + (air ? 4 : ladder ? 8 : 0);
    else if (air || ladder) pose = MM6_WPOSE7_ARMS + 3 + (ladder ? 2 : 0) + (t <= all / 2);
    else pose = MM6_WPOSE7_ARMS + (t > all * 2 / 3 ? 0 : t > all / 3 ? 1 : 2);
    const int who = !mm6_coop_enabled() && mm6_bass_selected() ? BASS : mm6_proto_selected() ? PROTO : mm6_hair_on() ? HAIR : MEGA;
    pose += who * MM6_WPOSE7_N;
    if (!mm6_wpose7_picture(pose)) return 0;
    memset(b, 0, sizeof *b);
    b->who = MM6_BODY_POSE7; b->active = 1; b->pose = (uint8_t)pose;
    b->x = (uint8_t)(R(0x0486) - R(0xF7)); b->y = (uint8_t)(R(0x04CB) - R(0xF9));
    b->right = (R(0x03B7) & 0x40) != 0; b->flipped = (R(0x03B7) & 0x80) != 0 || mm6x_player_upside(); b->behind = (R(0x03B7) & 0x20) != 0;
    b->weapon = R(0x0699);
    for (int i = 0; i < 8; ++i) b->palette[i] = R(0x0370 + i);
    return 1;
}
