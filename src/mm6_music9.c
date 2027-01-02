/* MM9's music and sound effects. Data: the player's own MM9 (WiiWare, USA) sound archive, rockman9.brsar, read at run
 * time; nothing of it is in here but offsets of its format and the numbers of MM9's two sound tables.
 *
 * The archive (NW4R RSAR 1.4, big-endian): block INFO lists sounds, banks, files and groups (references are {u32
 * type, u32 offset} from INFO + 8); a file's place is its group's base + its offset there, its waves apart (an RWAR
 * with one RWAV each).
 * - A song is four sequences (RSEQ), one per NES channel: pulse 1, pulse 2, triangle, noise, sharing bank 0 (RBNK:
 *   program -> key range -> wave, ADSR, original key). The waves are short loops of a NES pulse / triangle and whole
 *   drum samples, so this is a sample player with a sequencer, not a 2A03.
 * - An effect (RWSD) is one wave.
 * The rules are NW4R's as documented by the public decompilation of its sound library (doldecomp/ogws): sequencer and
 * envelopes step every 3 ms, velocity / volume / volume 2 are squared, pitch is key - original key + bend + LFO.
 * MM9's songs use 18 of the sequence commands; only those are here, and any other ends its track.
 *
 * MM9's effect rule (DOL $800D5234, tables $80280440 effects, $802805C0 music): an effect names the NES channels it
 * takes and a priority (a smaller number wins). It is refused when a channel it wants is held by an effect with a
 * smaller number; else it stops the effects on its channels, and the music is silent there until it ends.
 *
 * Each frame_end renders one frame into a ring, which the host's mixer empties. State: presentation only. */
#ifndef M10
#define M10 0                                           /* [MM10] mm6_music10.c builds this file again with M10 1: MM10's archive */
#endif
#include "mm6_versions.h"
#include "mm6_music9.h"
#include "mm6_crossover.h"
#include "mm6_net.h"
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cyc_mod.h"
#include "cyc_ring.h"
#include "mod_savestate.h"

#define RATE 48000u
#define FRAME_CYCLES2 59561u                            /* two frames' CPU cycles */
#define CPU_HZ 1789773u
#define STEP 144u                                       /* samples in NW4R's 3 ms */
#if M10
/* [MM10] rockman10.brsar: the same format. A song is ONE sequence (its tracks are the NES channels); MM10's effects are single
 * waves like MM9's, in RWSD files of many; the bank has 71 waves. MM10's effect rule (DOL $80020354, table $802E77E0) takes
 * every effect on all four channels: a new one is refused while one with a smaller priority number plays (unless that one is
 * sound 58, SE_WEAPON_MENU), else it stops the others. Effects are mixed over the music: MM10 silences no music channel. */
#define FILE_NAME "rockman10.brsar"
#define FILE_SIZE 5846016u
#define FILE_FNV 0x70D30CFEu
#define TAG "[music10]"
#define GAME_N 10
#define SEQS 1
#define TRACKS 16
#define VOICES 16
#define MAX_WAVES 96
#else
#define FILE_NAME "rockman9.brsar"
#define FILE_SIZE 4004544u
#define FILE_FNV 0x693C85E2u
#define TAG "[music9]"
#define GAME_N 9
#define SEQS 4
#define TRACKS 8                                        /* per sequence: MM9's songs have up to 6 (Splash Woman's pulse 2) */
#define OLD_TRACKS 3                                    /* up to 0.98.2: ten songs lost instruments, and states are smaller */
#define VOICES 4                                        /* per sequence */
#define MAX_WAVES 72
#define M10_FIRST_SONG 0
#endif
#define RING 8192u                                      /* samples, a power of two */
#define BACKLOG 2400u                                   /* at most this much waits (50 ms) */
#define CUSHION 240u                                    /* silence (5 ms) ahead of the first: the host's frames are not all one length */
#define SE_VOICES 4                                     /* at most one effect per NES channel */
#if M10
#define SONG_VOL S.vol
#else
#define SONG_VOL (64.f / 127.f)                         /* (MM9's songs: all 64) */
#endif
#define GAIN 0.33f                                      /* MM9's full scale against MM6's mix (measured, MM9_STAGES.md) */

static uint8_t *D;                                      /* the archive */
typedef struct { const uint8_t *p; int16_t *pcm; uint32_t n, loop, rate; uint8_t be16; } Wave;   /* 8-bit samples at p ([MM10] or 16-bit big-endian), or decoded ones */
static Wave s_wave[MAX_WAVES];                          /* the music bank's */
static int s_waves;
static uint32_t s_info, s_bank;                         /* INFO + 8; the bank's instrument table */

static uint32_t u16(uint32_t o) { return (uint32_t)D[o] << 8 | D[o + 1]; }
static uint32_t u24(uint32_t o) { return (uint32_t)D[o] << 16 | u16(o + 1); }
static uint32_t u32(uint32_t o) { return u16(o) << 16 | u16(o + 2); }
static uint32_t ref(uint32_t o) { return s_info + u32(o + 4); }

/* ---- the archive ------------------------------------------------------------ */
/* file f: its data and its waves */
static void locate(uint32_t f, uint32_t *data, uint32_t *waves)
{
    uint32_t e = ref(ref(s_info + 24) + 4 + 8 * f), q = ref(ref(e + 20) + 4);
    uint32_t g = ref(ref(s_info + 32) + 4 + 8 * u32(q)), i = ref(ref(g + 32) + 4 + 8 * u32(q + 4));
    *data = u32(g + 16) + u32(i + 4);
    *waves = u32(g + 24) + u32(i + 12);
}
/* sound n's entry: file at + 4, volume at + 20, its own data at ref(+ 24) */
static uint32_t sound(uint32_t n) { return ref(ref(s_info) + 4 + 8 * n); }

static int16_t *adpcm(const uint8_t *d, const uint8_t *info, uint32_t n)
{
    int16_t *out = malloc(n * sizeof *out), c[16];
    int h1 = 0, h2 = 0;
    if (!out) return NULL;
    for (int i = 0; i < 16; ++i) c[i] = (int16_t)(info[2 * i] << 8 | info[2 * i + 1]);
    for (uint32_t i = 0; i < n; ++i) {
        const uint8_t *f = d + i / 14 * 8;
        uint32_t k = i % 14 + 2;
        int nib = k & 1 ? f[k / 2] & 15 : f[k / 2] >> 4, p = f[0] >> 4 & 7;
        if (nib > 7) nib -= 16;
        int v = (nib * (1 << (f[0] & 15)) * 2048 + 1024 + c[2 * p] * h1 + c[2 * p + 1] * h2) >> 11;
        v = v > 32767 ? 32767 : v < -32768 ? -32768 : v;
        h2 = h1; h1 = v; out[i] = (int16_t)v;
    }
    return out;
}
/* wave n of the RWAR at w: loop = samples from its end back to the loop's start, 0 none */
static int wave(uint32_t w, uint32_t n, Wave *o)
{
    uint32_t t = w + u32(w + 16) + 8, a = w + u32(w + 24) + u32(t + 4 + 12 * n + 4);
    uint32_t i = a + u32(a + 16) + 8, d = a + u32(a + 24) + 8, ls = u32(i + 8), le = u32(i + 12);
    if (D[i] == 2) { ls = ls / 16 * 14 + ls % 16 - 2; le = le / 16 * 14 + le % 16 - 2; }   /* ADPCM: nibble addresses */
    else if (D[i] > 1) return 0;                         /* (1: 16-bit; one of MM10's effects) */
    memset(o, 0, sizeof *o);
    o->rate = (uint32_t)D[i + 3] << 16 | u16(i + 4);
    o->n = le + 1;                                       /* the end is the last sample played */
    o->loop = D[i + 1] ? o->n - ls : 0;
    o->p = D + d;
    o->be16 = D[i] == 1;
    if (D[i] == 2) {                                     /* channel 0's info -> its coefficients */
        uint32_t c = i + u32(i + u32(i + 16));
        o->pcm = adpcm(D + d, D + i + u32(c + 4), o->n);
        return o->pcm != NULL;
    }
    return 1;
}
typedef struct { uint16_t wave; uint8_t a, d, s, r, key, vol; } Inst;
static int instrument(int prg, int key, Inst *o)
{
    uint32_t r = s_bank + 4 + 8 * (uint32_t)prg, a;
    if ((uint32_t)prg >= u32(s_bank)) return 0;
    for (int depth = 0; depth < 3; ++depth) {
        a = s_bank + u32(r + 4);
        switch (D[r + 1]) {
        case 1:
            o->wave = (uint16_t)u32(a);
            o->a = D[a + 4]; o->d = D[a + 5]; o->s = D[a + 6]; o->r = D[a + 7]; o->key = D[a + 12]; o->vol = D[a + 13];
            return o->wave < s_waves && o->a < 128 && o->d < 128 && o->s < 128 && o->r < 128;
        case 2: {                                        /* ranges: n, their last keys, the references */
            int n = D[a], i = 0;
            while (i < n && key > D[a + 1 + (uint32_t)i]) ++i;
            if (i == n) return 0;
            r = a + (((uint32_t)n + 4) & ~3u) + 8 * (uint32_t)i;
            break; }
        case 3:
            if (key < D[a] || key > D[a + 1]) return 0;
            r = a + 4 + 8 * (uint32_t)(key - D[a]);
            break;
        default: return 0;
        }
        key = 127;                                       /* (the next level is by velocity: one range in MM9's bank) */
    }
    return 0;
}
int mm6_music9_load(void)
{
    uint8_t *d = mm6_wii_file(GAME_N, FILE_SIZE, FILE_FNV, NULL);
    if (!d) { fprintf(stderr, TAG " Mega Man %d's " FILE_NAME " was not found, or is changed: its stages play Mega Man 6's music and sounds\n", GAME_N); return 0; }
    mm6_net_file(FILE_FNV);
    for (int i = 0; i < s_waves; ++i) free(s_wave[i].pcm);
    free(D);
    D = d;
    s_waves = 0;
    s_info = u32(24) + 8;                                /* block 1 */
    uint32_t data, waves, b = ref(ref(s_info + 8) + 4);  /* bank 0 */
    locate(u32(b + 4), &data, &waves);
    s_bank = data + u32(data + 16) + 8;
    uint32_t n = u32(waves + u32(waves + 16) + 8);
    for (uint32_t i = 0; i < n && i < MAX_WAVES; ++i, ++s_waves)
        if (!wave(waves, i, &s_wave[i])) { free(D); D = NULL; return 0; }
    return 1;
}
int mm6_music9_ready(void) { return D != NULL; }

/* ---- state -------------------------------------------------------------------- */
enum { E_OFF, E_ATTACK, E_DECAY, E_SUSTAIN, E_RELEASE };
typedef struct {
    uint64_t pos;                                        /* 32.32 samples */
    float env, gain, lfo;                                /* 0.1 dB; the gain the last step ended at; LFO phase */
    int32_t len;                                         /* ticks left, -1 none */
    uint16_t wave;
    uint8_t state, track, key, okey, a, d, s, r, vel, vol;
} Voice;
typedef struct {
    uint32_t pc, stack[3];
    int32_t wait;
    uint8_t open, depth, prg, notewait, vol, vol2, range, lfo;
    int8_t bend;
} Track;
typedef struct {
    uint32_t base, end;
    float frac;                                          /* of the tick begun */
    uint16_t tempo;
    uint8_t timebase, on;
    Track t[TRACKS];
    uint8_t id[TRACKS];                                  /* the sequence's numbers of them */
    Voice v[VOICES];
} Seq;
typedef struct { uint64_t pos; uint8_t id, on; } Effect;
typedef struct {
    Seq q[SEQS];
    Effect e[SE_VOICES];
    float fade;                                          /* 1 = full */
    float dc;                                            /* the mix's mean, taken off as the console's output does (narrow pulses are lopsided) */
    uint32_t cycles;                                     /* remainder of FRAME_CYCLES2 * RATE / (2 * CPU_HZ) */
    float out[STEP];                                     /* the 3 ms step being played */
    uint16_t step;                                       /* samples left of it */
    uint8_t song, paused, fading;                        /* song: id + 1 */
#if M10
    float vol;                                           /* [MM10] the song's own volume (80 / 127 in all; MM9's: 64, fixed) */
#endif
    float rate;                                          /* [T9] the fade's step (0: MM9's usual 3/1000 a 3 ms step) */
} Player;
static Player S, H;                                      /* [JB] H: S put aside while the jukebox plays (s_held) */
static uint8_t s_held;
static int16_t s_ring[RING];
static uint32_t s_rd, s_wr;

/* ---- NW4R's numbers ------------------------------------------------------------- */
/* (the attack table's entries for the values in MM9's bank; 127 is instant) */
static float attack_rate(int a)
{
    static const struct { uint8_t a; float f; } k[] = {{70, 0.9371009f}, {80, 0.9267436f}, {85, 0.9213864f}, {100, 0.9045204f}, {112, 0.8691861f}};
    if (a >= 127) return 0;
    for (unsigned i = 0; i < sizeof k / sizeof k[0]; ++i) if (a <= k[i].a) return k[i].f;
    return 0.85f;
}
static float release_rate(int r) { return r == 127 ? 65535.f : r == 126 ? 24.f : r < 50 ? (float)(2 * r + 1) / 640.f : 12.f / (float)(126 - r); }
/* sustain level, 0.1 dB: twice the value's level, at least -72.3 dB */
static float sustain_level(int s)
{
    if (s >= 127) return 0;
    float v = s > 2 ? 400.f * log10f((float)s / 127.f) : -723.f;
    return v < -723.f ? -723.f : v;
}
static float sq(int v) { float f = (float)v / 127.f; return f * f; }

/* ---- the sequencer ----------------------------------------------------------------- */
static void release_track(Seq *q, int t)
{
    for (int i = 0; i < VOICES; ++i) if (q->v[i].state && q->v[i].track == t) q->v[i].state = E_RELEASE;
}
static void close_track(Seq *q, int t) { release_track(q, t); q->t[t].open = 0; }
static void open_track(Seq *q, int t, int id, uint32_t pc)
{
    Track *k = &q->t[t];
    memset(k, 0, sizeof *k);
    k->open = 1; k->notewait = 1; k->vol = k->vol2 = 127; k->range = 2; k->pc = pc;
    q->id[t] = (uint8_t)id;
}
static void note_on(Seq *q, int t, int key, int vel, int32_t len)
{
    Inst in;
    Voice *v = NULL;
    if (!instrument(q->t[t].prg, key, &in)) return;
    for (int i = 0; i < VOICES && !v; ++i) if (!q->v[i].state) v = &q->v[i];
    for (int i = 0; i < VOICES && !v; ++i) if (q->v[i].state == E_RELEASE) v = &q->v[i];
    if (!v) v = &q->v[0];
    memset(v, 0, sizeof *v);
    v->env = -904.f; v->len = len > 0 ? len : -1; v->wave = in.wave; v->state = E_ATTACK; v->track = (uint8_t)t;
    v->key = (uint8_t)key; v->okey = in.key; v->a = in.a; v->d = in.d; v->s = in.s; v->r = in.r;
    v->vel = (uint8_t)vel; v->vol = in.vol;
    v->gain = in.a >= 127 ? 1.f : powf(10.f, -904.f / 200.f);
}
static int32_t varlen(Seq *q, Track *k)
{
    uint32_t r = 0, b;
    do { if (k->pc >= q->end) return 0; b = D[k->pc++]; r = r << 7 | (b & 127); } while (b & 128);
    return (int32_t)r;
}
/* one command of track t: 0 = the track is over */
static int command(Seq *q, int t)
{
    Track *k = &q->t[t];
    if (k->pc >= q->end || k->pc + 5 > FILE_SIZE) return 0;   /* (a phrase used again and again may be a file's last bytes) */
    uint8_t c = D[k->pc++];
    if (c < 0x80) {
        int vel = D[k->pc++] & 127;
        int32_t len = varlen(q, k);
        note_on(q, t, c, vel, len);
        if (k->notewait) k->wait = len;
        return 1;
    }
    switch (c) {
    case 0x80: k->wait = varlen(q, k); return 1;
    case 0x81: k->prg = (uint8_t)varlen(q, k); return 1;
    case 0x88: {
        int id = D[k->pc];
        uint32_t pc = q->base + u24(k->pc + 1);
        k->pc += 4;
        for (int i = 1; i < TRACKS; ++i) if (!q->t[i].open) { open_track(q, i, id, pc); break; }
        return 1; }
    case 0x89: k->pc = q->base + u24(k->pc); return 1;
    case 0x8A: {
        uint32_t pc = q->base + u24(k->pc);
        k->pc += 3;
        if (k->depth < 3) { k->stack[k->depth++] = k->pc; k->pc = pc; }
        return 1; }
    case 0xFD: if (k->depth) k->pc = k->stack[--k->depth]; return 1;
    case 0xFE: k->pc += 2; return 1;
    case 0xE1: q->tempo = (uint16_t)u16(k->pc); k->pc += 2; return 1;
    case 0xB0: q->timebase = D[k->pc++]; return 1;
    case 0xC0: ++k->pc; return 1;                        /* pan: 64 in all of them */
    case 0xC1: k->vol = D[k->pc++] & 127; return 1;
    case 0xC4: k->bend = (int8_t)D[k->pc++]; return 1;
    case 0xC5: k->range = D[k->pc++]; return 1;
    case 0xC7: k->notewait = D[k->pc++]; return 1;
    case 0xCA: k->lfo = D[k->pc++]; return 1;
    case 0xD5: k->vol2 = D[k->pc++] & 127; return 1;
    default: return 0;
    }
}
static void tick(Seq *q)
{
    int any = 0;
    /* in the order of their numbers, as they are opened: a track opened now runs in this tick too */
    for (int t = 0; t < TRACKS; ++t) {
        Track *k = &q->t[t];
        if (!k->open) continue;
        for (int i = 0; i < VOICES; ++i) {
            Voice *v = &q->v[i];
            if (!v->state || v->track != t || v->len <= 0) continue;
            if (!--v->len) v->state = E_RELEASE;
        }
        if (!(k->wait > 0 && --k->wait > 0))
            for (int n = 0; k->open && k->wait <= 0; ++n)
                if (n > 2000 || !command(q, t)) close_track(q, t);
        any |= k->open;
    }
    if (!any) q->on = 0;
}

/* ---- sound ---------------------------------------------------------------------------- */
static float lfo_value(const Voice *v, int depth) { return depth ? sinf(v->lfo * 6.2831853f) * (float)depth / 128.f : 0; }
static void envelope(Voice *v)
{
    if (v->state == E_ATTACK) {
        float f = attack_rate(v->a);
        for (int i = 0; i < 3 && v->state == E_ATTACK; ++i) { v->env *= f; if (v->env > -1.f / 32.f) { v->env = 0; v->state = E_DECAY; } }
        if (v->state == E_ATTACK) return;
    }
    if (v->state == E_DECAY) {
        float to = sustain_level(v->s);
        v->env -= release_rate(v->d) * 3.f;
        if (v->env <= to) { v->env = to; v->state = E_SUSTAIN; }
    } else if (v->state == E_RELEASE) v->env -= release_rate(v->r) * 3.f;
}
static int sample(const Wave *w, uint32_t i) { return w->pcm ? w->pcm[i] : w->be16 ? (int16_t)(w->p[2 * i] << 8 | w->p[2 * i + 1]) : (int8_t)w->p[i] * 256; }
/* n samples of a wave from *pos on, gain g0 to g1: 0 = it is over */
static int play(const Wave *w, uint64_t *pos, double ratio, float g0, float g1, float *out, uint32_t n)
{
    uint64_t inc = (uint64_t)(ratio * (double)w->rate / RATE * 4294967296.0), p = *pos, end = (uint64_t)w->n << 32, loop = (uint64_t)w->loop << 32;
    float g = g0, dg = (g1 - g0) / (float)n;
    for (uint32_t i = 0; i < n; ++i, g += dg, p += inc) {
        if (p >= end) { if (!loop) return 0; while (p >= end) p -= loop; }
        uint32_t a = (uint32_t)(p >> 32), b = a + 1 < w->n ? a + 1 : w->loop ? w->n - w->loop : a;
        float f = (float)(uint32_t)p / 4294967296.f;
        out[i] += g * ((float)sample(w, a) * (1.f - f) + (float)sample(w, b) * f);
    }
    *pos = p;
    return 1;
}
static void effect_wave(int id, Wave *w, float *vol);
static int noise(int id);

/* one 3 ms step or the rest of it: the sequencer and the envelopes move at its start */
static void render_seq(Seq *q, float gain, float *out)
{
    float per = (float)(q->tempo ? q->tempo : 1) * (float)q->timebase / 60000.f, rest = 3.f, next = q->frac / per;
    while (q->on && next < rest) {
        rest -= next;
        tick(q);
        per = (float)(q->tempo ? q->tempo : 1) * (float)q->timebase / 60000.f;
        next = 1.f / per;
    }
    q->frac = (next - rest) * per;
    for (int i = 0; i < VOICES; ++i) {
        Voice *v = &q->v[i];
        if (!v->state) continue;
        const Track *k = &q->t[v->track];
        float vol = sq(v->vel) * sq(k->vol) * sq(k->vol2) * (float)v->vol / 127.f * gain, g0 = v->gain;
        if (v->state == E_RELEASE && v->env <= -904.f && g0 <= 0) { v->state = E_OFF; continue; }
        double cent = (double)(v->key - v->okey) + (double)k->bend / 128.0 * k->range + (double)lfo_value(v, k->lfo);
        v->lfo += 6.25f * 3.f / 1000.f; if (v->lfo >= 1.f) v->lfo -= 1.f;
        envelope(v);
        v->gain = v->env <= -904.f ? 0 : powf(10.f, v->env / 200.f);
        if (!play(&s_wave[v->wave], &v->pos, pow(2.0, cent / 12.0), vol * g0, vol * v->gain, out, STEP)) v->state = E_OFF;
    }
}
static void render_step(uint8_t audible, float *out)
{
    memset(out, 0, STEP * sizeof *out);
    uint8_t held = mm6_music9_channels();
    float tmp[STEP];
    if (S.song && !S.paused) {
        for (int c = 0; c < SEQS; ++c) {
            if (!S.q[c].on) { int v = 0; for (int i = 0; i < VOICES; ++i) v |= S.q[c].v[i].state; if (!v) continue; }
            memset(tmp, 0, sizeof tmp);
            render_seq(&S.q[c], SONG_VOL * S.fade, tmp);
            if (M10 || (audible & ~held & 1 << c)) for (unsigned i = 0; i < STEP; ++i) out[i] += tmp[i];   /* ([MM10] nothing is silenced) */
        }
        if (S.fading && (S.fade -= S.rate > 0 ? S.rate : 3.f / 1000.f) <= 0) mm6_music9_stop();
    }
    for (int i = 0; i < SE_VOICES; ++i) {
        Wave w; float g;
        if (!S.e[i].on || (noise(S.e[i].id) && mm6_crossover_menu())) continue;   /* ([NOISE] the storm stands still in the pause menu, and so does its sound: issue 37's rule) */
        effect_wave(S.e[i].id, &w, &g);
        if (!M10) w.loop = 0;                            /* ([MM10] seven of its effects loop until they are stopped, $800205B8, or another plays) */
        if (!play(&w, &S.e[i].pos, 1.0, g, g, out, STEP)) S.e[i].on = 0;
    }
}

/* ---- songs ------------------------------------------------------------------------------ */
#if M10
static int song_sound(int song) { return song >= M10_FIRST_SONG && song <= M10_LAST_SONG ? song : -1; }   /* [MM10] its songs are sound numbers (mm6_music10.h) */
#else
/* MM9's table $802805C0: the first of the song's four sequences */
static int song_sound(int song) { return song >= 0 && song <= 0x20 ? 96 + 4 * song : -1; }
#endif
void mm6_music9_stop(void)
{
    if (S.song && getenv("MM6_MUSIC_DEBUG") && getenv("MM6_MUSIC_DEBUG")[0] == '3') fprintf(stderr, TAG " song %d off\n", mm6_music9_song());
    memset(S.q, 0, sizeof S.q); S.song = S.paused = S.fading = 0; S.fade = 1.f; S.rate = 0;
    for (int i = 0; i < SE_VOICES; ++i) if (noise(S.e[i].id)) S.e[i].on = 0;   /* ([NOISE] its stage is over: after SAVE AND QUIT the storm was heard up to the title) */
}
void mm6_music9_start(int song)
{
    int n = song_sound(song);
    mm6_music9_stop();
#if M10
    if (song <= M10_WILYCAPSULE)                         /* a stage begins, ends or meets its boss: no loop is left over (not in the scenes) */
        for (int i = 0; i < SE_VOICES; ++i) { Wave w; float g; if (S.e[i].on && (effect_wave(S.e[i].id, &w, &g), w.loop)) S.e[i].on = 0; }
#endif
    if (!D || n < 0) return;
    for (int c = 0; c < SEQS; ++c) {
        Seq *q = &S.q[c];
        uint32_t e = sound((uint32_t)(n + c)), data, waves, b;
        locate(u32(e + 4), &data, &waves);
        b = data + u32(data + 16);                       /* its DATA block */
        q->base = b + u32(b + 8); q->end = b + u32(b + 4);
        q->tempo = 120; q->timebase = 48; q->on = 1;
        open_track(q, 0, 0, q->base + u32(ref(e + 24)));
#if M10
        S.vol = (float)D[e + 20] / 127.f;
#endif
    }
    S.song = (uint8_t)(song + 1 - (M10 ? M10_FIRST_SONG : 0));
    if (getenv("MM6_MUSIC_DEBUG") && getenv("MM6_MUSIC_DEBUG")[0] == '3') fprintf(stderr, TAG " song %d on\n", song);   /* (QA: MM6_MUSIC_DEBUG=3) */
}
void mm6_music9_pause(int on) { S.paused = S.song && on; }
void mm6_music9_fade(void) { if (S.song) { S.fading = 1; S.rate = 0; } }
void mm6_music9_fade_frames(int frames) { if (S.song && frames > 0) { S.fading = 1; S.rate = 3.f * 60.f / (1000.f * (float)frames); } }   /* [T9] over that many 60 Hz frames */
int mm6_music9_song(void) { return S.song ? S.song - 1 + (M10 ? M10_FIRST_SONG : 0) : -1; }
int mm6_music9_song_over(void) { for (int c = 0; c < SEQS; ++c) if (S.song && S.q[c].on) return 0; return 1; }   /* [T10] it does not loop and has played (it stays the song), or there is none */

/* [JB] */
void mm6_music9_hold(int on)
{
    if (on == s_held) return;
    if (on) { H = S; memset(&S, 0, sizeof S); S.fade = 1.f; }
    else { S = H; memset(&H, 0, sizeof H); }
    s_held = (uint8_t)on;
}
/* the song's length without its sound, in 60 Hz frames: up to its loop, and of the loop (0: it ends). It has looped when
 * every track is at a place, with the same wait, where all were before. 0 = neither within max frames */
int mm6_music9_scan(int song, unsigned max, unsigned *intro, unsigned *loop)
{
    enum { BITS = 18, SIZE = 1 << BITS };
    static struct { uint64_t h; uint32_t at; } seen[SIZE];
    const double frame = FRAME_CYCLES2 / 2.0 / CPU_HZ * 1000.0 / 3.0;   /* 3 ms steps in one */
    uint64_t last = 0;
    if (!D || song_sound(song) < 0) return 0;
    mm6_music9_start(song);
    memset(seen, 0, sizeof seen);
    for (unsigned t = 0; t < (unsigned)(max * frame); ++t) {
        uint64_t h = 14695981039346656037u;
        int on = 0;
        for (int c = 0; c < SEQS; ++c) {
            Seq *q = &S.q[c];
            float per = (float)(q->tempo ? q->tempo : 1) * (float)q->timebase / 60000.f, rest = 3.f, next = q->frac / per;
            while (q->on && next < rest) {               /* (render_seq's clock) */
                rest -= next;
                tick(q);
                per = (float)(q->tempo ? q->tempo : 1) * (float)q->timebase / 60000.f;
                next = 1.f / per;
            }
            q->frac = (next - rest) * per;
            on |= q->on;
            for (int i = 0; i < TRACKS; ++i) {
                const Track *k = &q->t[i];
                const uint32_t v[5] = {k->open ? k->pc : 0, k->open ? (uint32_t)k->wait : 0, k->depth > 0 ? k->stack[0] : 0, k->depth > 1 ? k->stack[1] : 0, k->depth};
                for (int j = 0; j < 5; ++j) h = (h ^ v[j]) * 1099511628211u, h ^= h >> 29;
            }
        }
        if (!on) { *intro = (unsigned)(t / frame) + 1; *loop = 0; mm6_music9_stop(); return 1; }
        h |= 1;
        if (h == last) continue;
        last = h;
        for (unsigned i = (unsigned)(h >> (64 - BITS));; i = (i + 1) & (SIZE - 1)) {
            if (!seen[i].h) { seen[i].h = h; seen[i].at = t; break; }
            if (seen[i].h == h) { *intro = (unsigned)(seen[i].at / frame + 0.5); *loop = (unsigned)((t - seen[i].at) / frame + 0.5); mm6_music9_stop(); return 1; }
        }
    }
    mm6_music9_stop();
    return 0;
}

/* ---- effects ------------------------------------------------------------------------------ */
#if M10
typedef struct { uint8_t snd, chan, prio; } Se;          /* [MM10] its whole table $802E77E0: by effect id, its sound, channels ($F in all) and priority */
#define C 15
static const Se k_se[] = {
    /* 00 */ {0, C, 4}, {4, C, 6}, {5, C, 4}, {6, C, 3}, {7, C, 4}, {8, C, 4}, {9, C, 4}, {10, C, 4},
    /* 08 */ {11, C, 4}, {12, C, 5}, {13, C, 4}, {14, C, 5}, {15, C, 5}, {16, C, 5}, {17, C, 4}, {18, C, 4},
    /* 10 */ {19, C, 4}, {20, C, 4}, {21, C, 4}, {22, C, 4}, {23, C, 4}, {24, C, 4}, {25, C, 4}, {26, C, 4},
    /* 18 */ {27, C, 6}, {35, C, 2}, {36, C, 0}, {37, C, 2}, {38, C, 4}, {39, C, 0}, {40, C, 0}, {41, C, 2},
    /* 20 */ {42, C, 2}, {43, C, 4}, {44, C, 4}, {45, C, 2}, {46, C, 6}, {47, C, 2}, {48, C, 2}, {49, C, 2},
    /* 28 */ {50, C, 2}, {51, C, 4}, {52, C, 2}, {53, C, 2}, {54, C, 2}, {55, C, 4}, {56, C, 0}, {57, C, 0},
    /* 30 */ {58, C, 0}, {59, C, 0}, {60, C, 0}, {61, C, 0}, {62, C, 0}, {63, C, 2}, {64, C, 2}, {65, C, 0},
    /* 38 */ {66, C, 0}, {67, C, 2}, {68, C, 0}, {69, C, 0}, {70, C, 0}, {71, C, 4}, {72, C, 4}, {73, C, 4},
    /* 40 */ {74, C, 3}, {75, C, 4}, {76, C, 4}, {77, C, 4}, {78, C, 4}, {79, C, 4}, {80, C, 4}, {81, C, 4},
    /* 48 */ {82, C, 4}, {83, C, 5}, {84, C, 4}, {85, C, 4}, {86, C, 4}, {88, C, 4}, {87, C, 4}, {89, C, 4},
    /* 50 */ {90, C, 4}, {91, C, 4}, {92, C, 4}, {93, C, 4}, {94, C, 4}, {95, C, 4}, {96, C, 4}, {97, C, 3},
    /* 58 */ {98, C, 3}, {99, C, 4}, {100, C, 4}, {101, C, 4}, {102, C, 4}, {103, C, 3}, {104, C, 1}, {106, C, 4},
    /* 60 */ {107, C, 4}, {108, C, 4}, {109, C, 4}, {110, C, 4}, {111, C, 4}, {112, C, 5}, {113, C, 4}, {114, C, 4},
    /* 68 */ {115, C, 4}, {117, C, 3}, {118, C, 5}, {119, C, 2}, {120, C, 4}, {121, C, 4}, {122, C, 4}, {123, C, 3},
    /* 70 */ {124, C, 4}, {125, C, 2}, {126, C, 4}, {127, C, 4}, {128, C, 4}, {129, C, 4}, {130, C, 4}, {131, C, 4},
    /* 78 */ {132, C, 4}, {133, C, 4}, {134, C, 4}, {135, C, 4}, {136, C, 4}, {137, C, 4}, {138, C, 5}, {139, C, 4},
    /* 80 */ {140, C, 3}, {141, C, 4}, {142, C, 4}, {143, C, 4}, {144, C, 3}, {145, C, 3}, {146, C, 3}, {147, C, 4},
    /* 88 */ {148, C, 4}, {149, C, 4}, {150, C, 4}, {151, C, 4}, {152, C, 4}, {153, C, 4}, {154, C, 4}, {155, C, 3},
    /* 90 */ {156, C, 3}, {157, C, 2}, {158, C, 4}, {159, C, 4}, {160, C, 4}, {161, C, 4}, {162, C, 4}, {163, C, 2},
    /* 98 */ {164, C, 4}, {165, C, 4}, {166, C, 4}, {167, C, 4}, {168, C, 4}, {169, C, 4}, {170, C, 3}, {171, C, 4},
    /* A0 */ {172, C, 2}, {173, C, 2}, {174, C, 1}, {175, C, 4}, {176, C, 3}, {177, C, 4}, {178, C, 4}, {179, C, 2},
    /* A8 */ {180, C, 2}, {181, C, 4}, {182, C, 4}, {183, C, 2}, {184, C, 3}, {185, C, 4}, {186, C, 3}, {187, C, 3},
    /* B0 */ {188, C, 2}, {189, C, 4}, {190, C, 4}, {191, C, 3}, {192, C, 3}, {193, C, 4}, {194, C, 4}, {195, C, 1},
    /* B8 */ {196, C, 1}, {197, C, 2}, {198, C, 4}, {199, C, 4}, {200, C, 4}, {201, C, 4}, {202, C, 4}, {203, C, 1},
    /* C0 */ {204, C, 5}, {205, C, 7}, {206, C, 7}, {207, C, 7}, {208, C, 7}, {209, C, 7},
};
#undef C
#else
typedef struct { uint8_t snd, chan, prio; } Se;          /* MM9's whole table $80280440: by effect id, its sound, channels and priority */
static const Se k_se[] = {
    /* 00 */ {39, 2, 2}, {40, 3, 2}, {42, 6, 2}, {41, 2, 2}, {43, 2, 0}, {44, 10, 0}, {45, 3, 2}, {46, 3, 2},
    /* 08 */ {47, 1, 1}, {48, 10, 2}, {49, 2, 2}, {50, 1, 2}, {51, 3, 2}, {52, 3, 2}, {20, 3, 0}, {21, 10, 2},
    /* 10 */ {22, 8, 4}, {23, 10, 0}, {24, 3, 0}, {25, 10, 2}, {26, 10, 2}, {27, 8, 2}, {28, 4, 4}, {29, 2, 2},
    /* 18 */ {30, 8, 2}, {31, 8, 2}, {32, 10, 2}, {33, 10, 4}, {34, 8, 4}, {35, 2, 2}, {36, 4, 4}, {37, 4, 4},
    /* 20 */ {38, 8, 2}, {0, 2, 4}, {1, 2, 4}, {2, 2, 3}, {3, 8, 4}, {4, 2, 6}, {5, 10, 2}, {6, 10, 4},
    /* 28 */ {7, 4, 5}, {8, 12, 5}, {9, 3, 4}, {10, 8, 4}, {11, 10, 4}, {12, 8, 4}, {13, 4, 4}, {14, 2, 5},
    /* 30 */ {15, 2, 5}, {16, 2, 5}, {17, 10, 4}, {18, 10, 4}, {87, 14, 4}, {88, 11, 2}, {89, 10, 2}, {91, 8, 2},
    /* 38 */ {92, 4, 2}, {93, 4, 2}, {94, 8, 1}, {95, 10, 1}, {19, 8, 4}, {53, 2, 4}, {54, 4, 4}, {71, 14, 4},
    /* 40 */ {72, 6, 4}, {73, 10, 4}, {74, 8, 1}, {75, 8, 6}, {76, 8, 4}, {77, 8, 4}, {78, 8, 7}, {79, 2, 2},
    /* 48 */ {80, 2, 7}, {81, 8, 4}, {82, 8, 4}, {83, 8, 4}, {84, 8, 4}, {55, 10, 4}, {56, 10, 4}, {57, 4, 6},
    /* 50 */ {58, 12, 6}, {59, 3, 4}, {60, 8, 4}, {61, 10, 4}, {85, 3, 1}, {62, 8, 4}, {63, 4, 4}, {64, 14, 2},
    /* 58 */ {65, 8, 2}, {66, 8, 4}, {86, 8, 4}, {67, 10, 4}, {68, 10, 4}, {69, 8, 4}, {70, 10, 4},
};
#endif
static const Se *se_of(int id) { return id >= 0 && id < (int)(sizeof k_se / sizeof k_se[0]) ? &k_se[id] : NULL; }
static void effect_wave(int id, Wave *w, float *vol)
{
    uint32_t e = sound(se_of(id)->snd), data, waves;
    locate(u32(e + 4), &data, &waves);
    uint32_t o = data + u32(data + 16) + 8, s = o + u32(o + 4 + 8 * u32(ref(e + 24)) + 4), n = o + u32(o + u32(s + 20) + 8);
    wave(waves, u32(n), w);                              /* (8-bit, all of MM9's; [MM10] one 16-bit: no ADPCM, nothing to free) */
    *vol = (float)D[e + 20] / 127.f;
}
uint8_t mm6_music9_channels(void)
{
    uint8_t m = 0;
    for (int i = 0; i < SE_VOICES; ++i) if (S.e[i].on && S.e[i].id != SE9_BLUES_CHARGE && S.e[i].id != SE9_REFLECT) m |= se_of(S.e[i].id)->chan;   /* ([HUM] a held charge and a clink take none) */
    return M10 ? 0 : m;                                  /* ([MM10] its effects silence no music: MM6's either) */
}
/* [NOISE] [MM10] Commando Man's sandstorm sounds as long as it blows, and by MM10's rule no shot, landing or hit is heard meanwhile (on the
 * Wii neither). Here they play over it, as over Guts Man's lifts (issue 28; F9 report bef19e): an effect MM10 would refuse for the storm leaves it
 * on, and the storm leaves such a one on when it begins. What MM10 lets cut the storm still does. So with MM10's two other loops that hold back
 * shots (4): Pump Man's wave $A0 (2) and the sensor's beam in Wily 2, $A4 (3). The Archive's leaves, $75, are a 4: shots are heard, and end them. */
static int noise(int id) { return M10 && (id == 0xB7 || id == 0xB8 || id == 0xBF || id == 0xA0 || id == 0xA4); }   /* (SE10_STORM, its end, its loop; Pump Man's wave; the belt sensor's beam) */
static int over_noise(int a, int b) { return (noise(a) && se_of(b)->prio > se_of(a)->prio) || (noise(b) && se_of(a)->prio > se_of(b)->prio); }
int mm6_music9_sfx(int id)
{
    const Se *n = se_of(id);
    if (!D || !n) return 0;
    if (cyc_mod_isolated()) return 1;
    for (int i = 0; i < SE_VOICES; ++i) {
        const Se *o = S.e[i].on ? se_of(S.e[i].id) : NULL;
        if (o && o->chan & n->chan && o->prio < n->prio && !(M10 && o->snd == 58) && !over_noise(S.e[i].id, id)) return 1;   /* ([MM10] SE_WEAPON_MENU never holds) */
    }
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM%d effect %02X\n", (unsigned)cyc_ring_frame, GAME_N, id);
    int at = -1;
    for (int i = 0; i < SE_VOICES; ++i) {
        if (S.e[i].on && se_of(S.e[i].id)->chan & n->chan && !over_noise(S.e[i].id, id)) S.e[i].on = 0;
        if (!S.e[i].on && at < 0) at = i;
    }
    if (at < 0) return 1;
    S.e[at].id = (uint8_t)id; S.e[at].on = 1; S.e[at].pos = 0;
    return 1;
}

int mm6_music9_sfx_on(int id) { for (int i = 0; i < SE_VOICES; ++i) if (S.e[i].on && S.e[i].id == id) return 1; return 0; }
void mm6_music9_sfx_stop(int id)
{
    for (int i = 0; i < SE_VOICES; ++i) {
        if (S.e[i].id != id || !S.e[i].on) continue;
        S.e[i].on = 0;
        if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM%d effect %02X stopped\n", (unsigned)cyc_ring_frame, GAME_N, id);
    }
}

/* ---- host ------------------------------------------------------------------------------------ */
void mm6_music9_frame(uint8_t audible)
{
    if (!D) return;
    int idle = !S.song || S.paused;
    for (int i = 0; i < SE_VOICES; ++i) idle &= !S.e[i].on;
    if (idle && !S.step) return;
    if (s_rd == s_wr) for (uint32_t i = 0; i < CUSHION; ++i) s_ring[s_wr++ % RING] = 0;
    S.cycles += FRAME_CYCLES2 * (RATE / 6u);             /* (CPU_HZ is a multiple of 3) */
    uint32_t n = S.cycles / (CPU_HZ / 3u);
    S.cycles %= CPU_HZ / 3u;
    while (n--) {
        if (!S.step) { render_step(audible, S.out); S.step = STEP; }
        float v = S.out[STEP - S.step--] * GAIN;
        S.dc += (v - S.dc) * 0.0026f;                    /* 20 Hz */
        v -= S.dc;
        if (s_wr - s_rd < BACKLOG) s_ring[s_wr++ % RING] = (int16_t)(v > 32767.f ? 32767.f : v < -32768.f ? -32768.f : v);
    }
}
void mm6_music9_mix(int16_t *out, size_t count)
{
    for (size_t i = 0; i < count && s_rd != s_wr; ++i) {
        int v = out[i] + s_ring[s_rd++ % RING];
        out[i] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
    }
}
/* the record is empty while nothing plays; in it, all offsets are inside the one archive load() accepts. [JB] While the jukebox
 * holds the title's: S, then H */
static int ss_get(uint8_t *out, int cap)
{
    int idle = !S.song && !s_held;
    for (int i = 0; i < SE_VOICES; ++i) idle &= !S.e[i].on;
    if (idle) return 0;
    if (cap < (int)sizeof S * (1 + s_held)) return -1;
    memcpy(out, &S, sizeof S);
    if (s_held) memcpy(out + sizeof S, &H, sizeof H);
    return (int)sizeof S * (1 + s_held);
}
#if M10
static int old_state(const uint8_t *in, int len) { (void)in; (void)len; return 0; }
#else
/* a state from before OLD_TRACKS went: its song begins again, whole, and the rest is as it was. p NULL: is it one? */
typedef struct {
    uint8_t head[offsetof(Seq, t)];
    Track t[OLD_TRACKS];
    uint8_t id[OLD_TRACKS];
    Voice v[VOICES];
} OldSeq;
enum { OLD_REST = sizeof(OldSeq) * SEQS, REST = offsetof(Player, e), OLD_SIZE = OLD_REST + sizeof(Player) - REST };
static void old_player(const uint8_t *in, Player *to)
{
    Player p;
    memset(&p, 0, sizeof p);
    memcpy((uint8_t *)&p + REST, in + OLD_REST, sizeof p - REST);
    if (p.song > 0x21) p.song = 0;
    if (p.song) {
        const Player was = S;
        mm6_music9_start(p.song - 1);
        memcpy(p.q, S.q, sizeof p.q);
        S = was;
    }
    *to = p;
}
static int old_state(const uint8_t *in, int len)
{
    if (len != OLD_SIZE && len != 2 * OLD_SIZE) return 0;
    if (in) { old_player(in, &S); if (len > OLD_SIZE) old_player(in + OLD_SIZE, &H); }
    return 1;
}
#endif
static int ss_valid(const uint8_t *in, int len) { return !len || (in && (len == (int)sizeof S || len == 2 * (int)sizeof S || old_state(NULL, len))); }
static int player_ok(Player *p)
{
    if (p->step > STEP) p->step = 0;
    for (int c = 0; c < SEQS; ++c) {
        Seq *q = &p->q[c];
        int ok = q->base <= q->end && q->end <= FILE_SIZE;
        for (int i = 0; i < VOICES; ++i) ok &= q->v[i].wave < s_waves && q->v[i].track < TRACKS && q->v[i].a < 128 && q->v[i].r < 128;
        if (!ok) { memset(p, 0, sizeof *p); p->fade = 1.f; return 0; }
    }
    for (int i = 0; i < SE_VOICES; ++i) if (!se_of(p->e[i].id)) p->e[i].on = 0;
    return 1;
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    memset(&S, 0, sizeof S);
    memset(&H, 0, sizeof H);
    S.fade = 1.f;
    s_held = len > (int)sizeof S;                        /* (one old state is smaller, two are bigger) */
    s_rd = s_wr;
    if (!len || !D) return 1;
    if (!old_state(in, len)) {
        memcpy(&S, in, sizeof S);
        if (s_held) memcpy(&H, in + sizeof S, sizeof H);
    }
    return player_ok(&S) & (!s_held || player_ok(&H));
}
void mm6_music9_register(void)
{
    mm6_music9_stop();
    nes_mod_register_presentation_savestate_hook(M10 ? "mm6.music10" : "mm6.music9", ss_get, ss_set);
    nes_mod_register_savestate_validator(M10 ? "mm6.music10" : "mm6.music9", ss_valid);
}
