/* [MM7] The Mega Man 7 stages' music and sound effects (mm6_music7.h): Rockman 7 FC's own files.
 *
 * bgm/NAME.pttune is a tune of pxtone (Studio Pixel), all of them with sampled voices alone. What follows is the part of its
 * format and of its mixer that they use, after the library as published (MIT licence: rockman7fc/CREDITS.md):
 * - 16 bytes of version ("PTTUNE--20060115", or the later "PTTUNE--20060930"), u16 of the program, u16; then blocks: 8 bytes of
 *   name, i32 size, data. Numbers there are little-endian, "v": 7 bits a byte, the low ones first, bit 7: more follow.
 * - evenMAST: u16 3, u16 0, u32 n, then n of v kind, v clocks after the one before, v value: 7 clocks a beat, 8 beats a minute (a
 *   float's bits), 9 beats a measure, 10 where it goes on from after its end, 11 its end (none: the measure of the last event).
 * - evenUNIT: u16 unit, u16 kind, u16 2, u16 0, u32 n, then n of v clocks after the one before, v value. Kinds: 1 a note (value: its
 *   clocks), 2 key (256 a semitone), 3 pan, 4 velocity, 5 volume (128: whole), 6 clocks it takes to reach a new key, 12 voice, 13 group,
 *   14 tuning (a float's bits). At the same clock they count in the order 12 13 6 2 1 3 4 5 14.
 * - matePCM: u16 unit, u16 its key, u32 flags (1: it goes round, 2: a note's last 4 ms fade), u16 channels, u16 bits, u32 rate, float tuning,
 *   u32 size, the samples.
 * - pxtnUNIT, only in the older version: a unit, which plays the voice of its own number; its keys are the voice's own.
 *
 * se/NAME.wav: whole numbers of 8 or 16 bits. Its eight channels and who gets them: SE.Play $45BC90. Nothing silences the music.
 *
 * Each frame_end renders a frame into a ring, which the host's mixer empties. State: presentation only. */
#include "mm6_music7.h"
#include "mm6_rm7fc.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cyc_mod.h"
#include "cyc_ring.h"
#include "mod_savestate.h"

#define RATE 48000u
#define FRAME_CYCLES2 59561u                            /* two frames' CPU cycles */
#define CPU_HZ 1789773u
#define VOICE_RATE 44100                                /* pxtone's: all its samples are brought to it */
#define SMOOTH (RATE / 250u)                            /* the fade at a note's end */
#define RING 8192u                                      /* samples, a power of two */
#define BACKLOG 2400u                                   /* at most this much waits (50 ms) */
#define CUSHION 240u                                    /* silence (5 ms) ahead of the first: the host's frames are not all one length */
#define GAIN 0.33f                                      /* (its songs beside the NES's: MM7_SOUND.md) */
enum { UNITS = 16, CHANNELS = 8 };

/* ---- the files --------------------------------------------------------------- */
typedef struct { int32_t clock; uint8_t unit, kind; int32_t value; } Event;
typedef struct { int16_t *pcm; int n; uint16_t key; uint8_t round, smooth; double step; } Voice7;   /* step: samples of it one here is, at the key's pitch 1 */
typedef struct {
    Event *e; int ne;
    Voice7 v[UNITS]; int nv, nu;
    float rate;                                         /* samples a clock */
    uint32_t end, again;                                /* samples */
    int8_t state;                                       /* 0 not read yet, 1 there, -1 none */
} Tune;
typedef struct { float *s; int n; uint32_t rate; int8_t state; } Effect;
static const struct { const char *name; uint8_t loop; } k_song[] = {
#define X(name, loop) {#name, loop},
    M7_SONGS(X)
#undef X
};
static const struct { const char *file; int8_t chan; uint8_t force, hold; } k_se[] = {
#define X(name, file, chan, force, hold) {file, chan, force, hold},
    SE7_SOUNDS(X)
#undef X
};
static Tune s_tune[M7_NSONGS];
static double s_pitch[3072];                            /* by key / 16: 192 an octave, 1 at $6000 */
static Effect s_effect[SE7_COUNT];

static unsigned g16(const uint8_t *p) { return p[0] | (unsigned)p[1] << 8; }
static uint32_t g32(const uint8_t *p) { return g16(p) | (uint32_t)g16(p + 2) << 16; }
static float gf(uint32_t u) { float f; memcpy(&f, &u, sizeof f); return f; }
static uint32_t varint(const uint8_t **p, const uint8_t *end)
{
    uint32_t v = 0;
    for (int s = 0; *p < end && s < 35; s += 7) { const uint8_t b = *(*p)++; v |= (uint32_t)(b & 0x7F) << s; if (!(b & 0x80)) break; }
    return v;
}
static int rank(int kind) { static const uint8_t k[16] = {0, 50, 40, 60, 70, 80, 30, 0, 0, 0, 0, 255, 10, 20, 90, 100}; return k[kind & 15]; }
static int by_clock(const void *a, const void *b)
{
    const Event *x = a, *y = b;
    if (x->clock != y->clock) return x->clock < y->clock ? -1 : 1;
    const int d = rank(x->kind) - rank(y->kind);
    return d ? d : (int)x->unit - (int)y->unit;
}
static int add(Tune *t, int32_t clock, int unit, int kind, int32_t value)
{
    if (!(t->ne & 1023)) {
        Event *e = realloc(t->e, (size_t)(t->ne + 1024) * sizeof *e);
        if (!e) return 0;
        t->e = e;
    }
    t->e[t->ne++] = (Event){clock, (uint8_t)unit, (uint8_t)kind, value};
    return 1;
}
static double pitch(int32_t key) { return s_pitch[key < 0 ? 0 : key >> 4 > 3071 ? 3071 : key >> 4]; }
static int voice(Tune *t, const uint8_t *p, uint32_t size)
{
    if (size < 24 || t->nv >= UNITS) return 0;
    const int ch = (int)g16(p + 8), bits = (int)g16(p + 10), rate = (int)g32(p + 12);
    const uint32_t bytes = g32(p + 20);
    if (ch != 1 || (bits != 8 && bits != 16) || rate <= 0 || bytes > size - 24) return 0;
    Voice7 *v = &t->v[t->nv];
    const int64_t n = bytes / (unsigned)(bits / 8), m = (n * VOICE_RATE + rate - 1) / rate;
    if (!n || !(v->pcm = malloc((size_t)m * sizeof *v->pcm))) return 0;
    for (int64_t i = 0; i < m; ++i) {
        const int64_t j = i * rate / VOICE_RATE < n ? i * rate / VOICE_RATE : n - 1;
        v->pcm[i] = (int16_t)(bits == 8 ? (p[24 + j] - 128) * 256 : (int)(int16_t)g16(p + 24 + 2 * j));
    }
    v->n = (int)m; v->key = (uint16_t)g16(p + 2); v->round = p[4] & 1; v->smooth = p[4] >> 1 & 1; v->step = pitch(0x4500 - v->key + 0x6000) * gf(g32(p + 16)) * ((double)VOICE_RATE / RATE);
    ++t->nv;
    return 1;
}
static int read_tune(Tune *t, const uint8_t *d, size_t n)
{
    if (n < 20 || (memcmp(d, "PTTUNE--20060115", 16) && memcmp(d, "PTTUNE--20060930", 16))) return 0;
    const int old = !memcmp(d + 8, "20060115", 8);
    uint32_t bclock = 480, bnum = 4, again = 0, last = 0;
    float tempo = 120;
    int64_t top = 0;
    for (size_t p = 20; p + 12 <= n;) {
        const uint8_t *q = d + p + 12;
        const uint32_t size = g32(d + p + 8);
        if (!memcmp(d + p, "pxtoneND", 8)) break;
        if (size > n - p - 12) return 0;
        const uint8_t *end = q + size;
        if (!memcmp(d + p, "pxtnUNIT", 8)) { if (t->nu >= UNITS || !add(t, 0, t->nu, 12, t->nu)) return 0; ++t->nu; }
        else if (!memcmp(d + p, "num UNIT", 8)) { t->nu = size >= 4 ? (int)g16(q) : 0; if (t->nu > UNITS) return 0; }
        else if (!memcmp(d + p, "matePCM ", 8)) { if (!voice(t, q, size)) return 0; }
        else if (!memcmp(d + p, "evenMAST", 8) && size >= 8) {
            uint32_t at = 0;
            const uint8_t *r = q + 8;
            for (uint32_t i = g32(q + 4); i && r < end; --i) {
                const uint32_t kind = varint(&r, end), dc = varint(&r, end), v = varint(&r, end);
                at += dc;
                if (kind == 7) bclock = v; else if (kind == 8) tempo = gf(v); else if (kind == 9) bnum = v; else if (kind == 10) again = at; else if (kind == 11) last = at;
            }
        } else if (!memcmp(d + p, "evenUNIT", 8) && size >= 12) {
            const int unit = (int)g16(q), kind = (int)g16(q + 2);
            int64_t at = 0;
            const uint8_t *r = q + 12;
            if (unit >= UNITS || kind < 1 || kind > 14) return 0;
            for (uint32_t i = g32(q + 8); i && r < end; --i) {
                const uint32_t dc = varint(&r, end), v = varint(&r, end);
                at += dc;
                if (at > 0xFFFFFF || !add(t, (int32_t)at, unit, kind, (int32_t)v)) return 0;
                const int64_t e = at + (kind == 1 ? (int64_t)v : 0);
                if (e > top) top = e;
            }
        } else if (memcmp(d + p, "textNAME", 8) && memcmp(d + p, "textCOMM", 8) && memcmp(d + p, "assi", 4)) return 0;
        p += 12u + size;
    }
    if (!t->nu || !t->nv || !bclock || !bnum || !(tempo > 1)) return 0;
    if (old) {                                          /* keys that are the voice's own, and none: the first one's */
        if (t->nu > t->nv) return 0;
        for (int u = 0; u < t->nu; ++u) {
            int any = 0;
            for (int i = 0; i < t->ne; ++i) any |= t->e[i].unit == u && t->e[i].kind == 2;
            if (!any && !add(t, 0, u, 2, 0x6000)) return 0;
        }
        for (int i = 0; i < t->ne; ++i) {
            if (t->e[i].kind != 2 || t->e[i].unit >= t->nu) continue;
            const int k = t->e[i].value + t->v[t->e[i].unit].key - 0x4500;
            t->e[i].value = k < 0 ? 0 : k > 0xBFFF ? 0xBFFF : k;
        }
    }
    for (int i = 0; i < t->ne; ++i) if (t->e[i].unit >= t->nu || (t->e[i].kind == 12 && (t->e[i].value < 0 || t->e[i].value >= t->nv))) return 0;
    qsort(t->e, (size_t)t->ne, sizeof *t->e, by_clock);
    const uint32_t meas = bclock * bnum;
    const uint32_t len = last / meas ? last / meas : ((uint32_t)top + meas - 1) / meas;
    t->rate = (float)(60.0 * RATE / ((double)tempo * bclock));
    t->end = (uint32_t)((double)len * meas * t->rate);
    t->again = again / meas < len ? (uint32_t)((float)(again / meas * meas) * t->rate) : 0;
    return t->end > RATE / 10;
}
static Tune *tune(int song)
{
    if (song < 0 || song >= M7_NSONGS) return NULL;
    Tune *t = &s_tune[song];
    if (!t->state) {
        char name[40];
        size_t n = 0;
        if (!s_pitch[0]) for (int i = 0; i < 3072; ++i) s_pitch[i] = pow(2.0, (i - 1536) / 192.0);
        snprintf(name, sizeof name, "bgm/%s.pttune", k_song[song].name);
        uint8_t *d = mm6_rm7_file(name, &n);
        t->state = d && read_tune(t, d, n) ? 1 : -1;
        if (d && t->state < 0) fprintf(stderr, "[music7] %s is no tune this can play\n", name);
        free(d);
    }
    return t->state > 0 ? t : NULL;
}
static Effect *effect(int id)
{
    if (id < 0 || id >= SE7_COUNT) return NULL;
    Effect *e = &s_effect[id];
    if (e->state) return e->state > 0 ? e : NULL;
    char name[40];
    size_t n = 0;
    snprintf(name, sizeof name, "se/%s.wav", k_se[id].file);
    uint8_t *d = mm6_rm7_file(name, &n);
    int ch = 0, bits = 0;
    e->state = -1;
    for (size_t p = 12; d && p + 8 <= n && !memcmp(d, "RIFF", 4);) {
        const uint32_t size = g32(d + p + 4);
        const uint8_t *q = d + p + 8;
        if (!memcmp(d + p, "fmt ", 4) && size >= 16 && p + 24 <= n && g16(q) == 1) { ch = (int)g16(q + 2); e->rate = g32(q + 4); bits = (int)g16(q + 14); }
        if (!memcmp(d + p, "data", 4) && (ch == 1 || ch == 2) && (bits == 8 || bits == 16) && e->rate) {
            const uint32_t have = size < n - p - 8 ? size : (uint32_t)(n - p - 8), b = (uint32_t)(bits / 8);
            e->n = (int)(have / (b * (unsigned)ch));
            if (e->n > 1 && (e->s = malloc((size_t)e->n * sizeof *e->s))) {
                for (int i = 0; i < e->n; ++i) {
                    float v = 0;
                    for (int c = 0; c < ch; ++c) { const uint8_t *x = q + (size_t)(i * ch + c) * b; v += b == 1 ? (float)((x[0] - 128) * 256) : (float)(int16_t)g16(x); }
                    e->s[i] = v / (float)ch;
                }
                e->state = 1;
            }
            break;
        }
        if (size > n - p - 8) break;
        p += 8u + size + (size & 1);
    }
    free(d);
    if (e->state < 0) fprintf(stderr, "[music7] %s cannot be played\n", name);
    return e->state > 0 ? e : NULL;
}
int mm6_music7_ready(void)
{
    static int8_t s_there;
    if (!s_there) { s_there = -1; for (int i = 0; i < mm6_rm7_nfiles; ++i) if (!strncmp(mm6_rm7_files[i].name, "bgm/", 4)) s_there = 1; }
    return s_there > 0;
}

/* ---- a song ------------------------------------------------------------------ */
typedef struct {
    int32_t key, from, way;                             /* now, where it left, how far it goes */
    int32_t slide, slid;                                /* samples: the way takes, has taken */
    int32_t left, on;                                   /* samples a note has left */
    float vel, vol, pan, tuning;
    double pos;
    uint8_t voice;
} Unit;
typedef struct {
    Unit u[UNITS];
    int32_t next;                                       /* the first event to come */
    uint32_t at, cycles;                                /* samples */
    float fade, rate, dc;
    uint8_t song, paused, fading, pad;                  /* song: its number + 1 */
    struct { uint8_t id, on, hold, pad; float pos; } e[CHANNELS];
} Player;
static Player S = {.fade = 1.f}, H;                     /* H: the title's, while the jukebox is open */
static uint8_t s_held;
static int16_t s_ring[RING];
static uint32_t s_rd, s_wr;

static void units(Player *p)
{
    memset(p->u, 0, sizeof p->u);
    for (int i = 0; i < UNITS; ++i) { Unit *u = &p->u[i]; u->key = u->from = 0x6000; u->vel = u->vol = 104 / 128.f; u->pan = 1; u->tuning = 1; }
    p->next = 0;
}
static void event(const Tune *t, Unit *u, const Event *e, int32_t clock)
{
    switch (e->kind) {
    case 1:
        u->left = (int32_t)((float)(e->clock + e->value - clock) * t->rate);
        if (u->left <= 0) { u->left = 0; break; }       /* (the song goes on from its middle: this one is over) */
        u->key = u->from = u->from + u->way; u->way = 0;
        u->pos = 0;
        break;
    case 2: u->from = u->key; u->way = e->value - u->from; u->slid = 0; break;
    case 3: u->pan = (float)(e->value >= 64 ? 128 - e->value + 64 : e->value + 64) / 128.f; break;   /* (both sides are one here) */
    case 4: u->vel = (float)e->value / 128.f; break;
    case 5: u->vol = (float)e->value / 128.f; break;
    case 6: u->slide = (int32_t)((float)e->value * t->rate); break;
    case 12: u->voice = (uint8_t)e->value; u->left = 0; u->pos = 0; u->key = u->from = 0x6000; u->way = 0; break;
    case 14: u->tuning = gf((uint32_t)e->value); break;
    default: break;
    }
}
static float song_sample(Player *p)
{
    const Tune *t = tune(p->song - 1);
    float out = 0;
    if (!t) { p->song = 0; return 0; }
    const int32_t clock = (int32_t)((float)p->at / t->rate);
    while (p->next < t->ne && t->e[p->next].clock <= clock) { const Event *e = &t->e[p->next++]; event(t, &p->u[e->unit], e, clock); }
    for (int i = 0; i < t->nu; ++i) {
        Unit *u = &p->u[i];
        const Voice7 *v = &t->v[u->voice < t->nv ? u->voice : 0];
        if (u->left > 0 && u->pos >= 0 && (int)u->pos < v->n) {
            float s = (float)v->pcm[(int)u->pos] * u->vel * u->vol * u->pan;
            if (v->smooth && u->left < (int32_t)SMOOTH) s *= (float)u->left / (float)SMOOTH;
            out += s;
        }
        if (u->slide && u->way) {                       /* on its way to its key */
            if (++u->slid < u->slide) u->key = (int32_t)(u->from + (double)u->way * u->slid / u->slide);
            else { u->key = u->from = u->from + u->way; u->way = 0; }
        } else u->key = u->from + u->way;
        if (u->left > 0 && --u->left > 0) {
            u->pos += pitch(u->key) * v->step * u->tuning;
            if (u->pos >= v->n) { if (v->round) { u->pos -= v->n; if (u->pos >= v->n) u->pos = 0; } else u->left = 0; }
        }
    }
    if (++p->at >= t->end) {
        if (k_song[p->song - 1].loop) { p->at = t->again; units(p); }
        else if (p->song - 1 == M7_shade_intro) {       /* ($471142) */
            p->at = 0; units(p); p->song = M7_shade_a + 1;
            if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM7 song %s\n", (unsigned)cyc_ring_frame, k_song[M7_shade_a].name);
        }
        else p->song = 0;
    }
    return out;
}
static float sample(Player *p)
{
    float out = 0;
    if (p->song && !p->paused) out = song_sample(p) * p->fade;
    for (int c = 0; c < CHANNELS; ++c) {
        if (!p->e[c].on) continue;
        const Effect *e = effect(p->e[c].id);
        const int i = (int)p->e[c].pos;
        if (!e || i + 1 >= e->n) { if (e && p->e[c].hold) p->e[c].pos = 0; else p->e[c].on = 0; continue; }
        const float f = p->e[c].pos - (float)i;
        out += e->s[i] + (e->s[i + 1] - e->s[i]) * f;
        p->e[c].pos += (float)e->rate / (float)RATE;
    }
    return out;
}

/* ---- songs and effects ------------------------------------------------------- */
void mm6_music7_stop(void) { S.song = S.paused = S.fading = 0; S.fade = 1.f; S.rate = 0; }
void mm6_music7_start(int song)
{
    mm6_music7_stop();
    if (!tune(song)) return;
    units(&S);
    S.at = 0; S.song = (uint8_t)(song + 1);
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM7 song %s\n", (unsigned)cyc_ring_frame, k_song[song].name);
}
void mm6_music7_pause(int on) { S.paused = S.song && on; }
void mm6_music7_fade(void) { mm6_music7_fade_frames(60); }
void mm6_music7_fade_frames(int frames) { if (S.song && frames > 0) { S.fading = 1; S.rate = 1.f / (float)frames; } }
int mm6_music7_song(void) { return S.song ? S.song - 1 : -1; }
void mm6_music7_hold(int on)
{
    if (on == s_held) return;
    if (on) { H = S; memset(&S, 0, sizeof S); S.fade = 1.f; }
    else { S = H; memset(&H, 0, sizeof H); }
    s_held = (uint8_t)on;
}
int mm6_music7_scan(int song, unsigned *intro, unsigned *loop)
{
    const Tune *t = tune(song);
    const double frame = FRAME_CYCLES2 / 2.0 / CPU_HZ * RATE;
    if (!t) return 0;
    *intro = (unsigned)((k_song[song].loop ? t->again : t->end) / frame + 0.5);
    *loop = k_song[song].loop ? (unsigned)((t->end - t->again) / frame + 0.5) : 0;
    return 1;
}
int mm6_music7_sfx(int id)
{
    if (!effect(id)) return 0;
    if (cyc_mod_isolated()) return 1;
    int c = k_se[id].chan;
    if (k_se[id].hold) for (int i = 0; i < CHANNELS; ++i) if (S.e[i].on && S.e[i].id == id) { S.e[i].hold = k_se[id].hold; return 1; }
    if (c < 0) for (c = 2; c < CHANNELS && S.e[c].on; ++c) {}
    if (c >= CHANNELS || (S.e[c].on && !k_se[id].force)) return 1;
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM7 effect %s, channel %d\n", (unsigned)cyc_ring_frame, k_se[id].file, c);
    S.e[c].id = (uint8_t)id; S.e[c].on = 1; S.e[c].pos = 0; S.e[c].hold = k_se[id].hold;
    return 1;
}
int mm6_music7_sfx_on(int id) { for (int i = 0; i < CHANNELS; ++i) if (S.e[i].on && S.e[i].id == id) return 1; return 0; }
void mm6_music7_sfx_stop(int id) { for (int i = 0; i < CHANNELS; ++i) if (S.e[i].id == id) S.e[i].on = 0; }

/* ---- host -------------------------------------------------------------------- */
void mm6_music7_frame(void)
{
    int idle = !S.song || S.paused;
    for (int i = 0; i < CHANNELS; ++i) { idle &= !S.e[i].on; if (S.e[i].on && S.e[i].hold && !--S.e[i].hold) S.e[i].on = 0; }
    if (idle) return;
    if (S.fading && !S.paused && (S.fade -= S.rate) <= 0) mm6_music7_stop();
    if (s_rd == s_wr) for (uint32_t i = 0; i < CUSHION; ++i) s_ring[s_wr++ % RING] = 0;
    S.cycles += FRAME_CYCLES2 * (RATE / 6u);             /* (CPU_HZ is a multiple of 3) */
    uint32_t n = S.cycles / (CPU_HZ / 3u);
    S.cycles %= CPU_HZ / 3u;
    while (n--) {
        float v = sample(&S);
        v = (v > 32767.f ? 32767.f : v < -32767.f ? -32767.f : v) * GAIN;
        S.dc += (v - S.dc) * 0.0026f;                    /* 20 Hz */
        v -= S.dc;
        if (s_wr - s_rd < BACKLOG) s_ring[s_wr++ % RING] = (int16_t)v;
    }
}
void mm6_music7_mix(int16_t *out, size_t count)
{
    for (size_t i = 0; i < count && s_rd != s_wr; ++i) {
        const int v = out[i] + s_ring[s_rd++ % RING];
        out[i] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
    }
}
/* QA: MM6_MUSIC7_WAV=SONG:SECONDS:FILE */
int mm6_music7_wav(const char *spec)
{
    char name[32], file[512];
    int sec;
    if (!spec || sscanf(spec, "%31[^:]:%d:%511s", name, &sec, file) != 3 || sec < 1 || sec > 600) return 0;
    for (int s = 0; s < M7_NSONGS; ++s) {
        if (strcmp(k_song[s].name, name)) continue;
        FILE *f = fopen(file, "wb");
        const uint32_t n = (uint32_t)sec * RATE, bytes = n * 2, h[11] = {0x46464952, 36 + bytes, 0x45564157, 0x20746D66, 16, 0x00010001, RATE, RATE * 2, 0x00100002, 0x61746164, bytes};
        if (!f) return 0;
        fwrite(h, 1, sizeof h, f);
        mm6_music7_start(s);
        for (uint32_t i = 0; i < n; ++i) { const float v = sample(&S); const int16_t o = (int16_t)(v > 32767.f ? 32767.f : v < -32767.f ? -32767.f : v); fwrite(&o, 2, 1, f); }
        fclose(f);
        unsigned a = 0, b = 0;
        mm6_music7_scan(s, &a, &b);
        fprintf(stderr, "[music7] %s: %d s in %s; %u + %u frames\n", name, sec, file, a, b);
        mm6_music7_stop();
        return 1;
    }
    return 0;
}

/* ---- save states: empty while nothing plays; S, then H while the jukebox is open ---- */
static int ss_get(uint8_t *out, int cap)
{
    int idle = !S.song && !s_held;
    for (int i = 0; i < CHANNELS; ++i) idle &= !S.e[i].on;
    if (idle) return 0;
    if (cap < (int)sizeof S * (1 + s_held)) return -1;
    memcpy(out, &S, sizeof S);
    if (s_held) memcpy(out + sizeof S, &H, sizeof H);
    return (int)sizeof S * (1 + s_held);
}
static int ss_valid(const uint8_t *in, int len) { return !len || (in && (len == (int)sizeof S || len == 2 * (int)sizeof S)); }
static void check(Player *p)
{
    if (p->song > M7_NSONGS || (p->song && !tune(p->song - 1))) p->song = 0;
    if (p->next < 0) p->next = 0;
    for (int i = 0; i < CHANNELS; ++i) if (p->e[i].id >= SE7_COUNT || !(p->e[i].pos >= 0)) p->e[i].on = 0;
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    memset(&S, 0, sizeof S);
    memset(&H, 0, sizeof H);
    S.fade = 1.f;
    s_held = len > (int)sizeof S;
    s_rd = s_wr;
    if (len) memcpy(&S, in, sizeof S);
    if (s_held) memcpy(&H, in + sizeof S, sizeof H);
    check(&S); check(&H);
    return 1;
}
void mm6_music7_register(void)
{
    mm6_music7_stop();
    nes_mod_register_presentation_savestate_hook("mm6.music7", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.music7", ss_valid);
}
