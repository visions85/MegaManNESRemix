/* MM1-MM5 music in their stages (mm6_music.h).
 *
 * MM6's sound requests all go through 3E:C8B2 (A = id, queued for the NMI's
 * driver call at 3E:C8C1, which maps banks $34/$35 and does JSR $8003 with a
 * queued id, then JSR $8000). MM2's driver (its bank $0C) has the same two
 * entries. While an MM2 stage is chosen, the hook at C8B2 turns MM6's stage,
 * boss, victory, weapon-get, boss-intro and game-over music into MM6's silent
 * track $1A and starts the MM2 track instead.
 *
 * The MM2 driver runs once per frame (frame_end) in an isolated call: its RAM
 * ($E0-$F5, $0500-$057F, which MM6 uses for other things) is swapped in from
 * a shadow copy, C8C1 is called with its two bank operands read as aliases of
 * MM2's sound bank, and the driver's APU writes are captured. They play on an
 * audio-only 2A03 voice (cyc_apu_voice.h) mixed into the output; MM6's own
 * APU then only plays MM6's sound effects, and the voice leaves a channel to
 * an MM6 effect while that effect holds it ($CF), as MM2's driver does for
 * its own effects. Driver shadow and voice are presentation state
 * (presentation savestate); the game's request stream is unchanged gameplay.
 *
 * MM3's driver (its banks $16 code / $17 data, the same $8000 tick / $8003
 * play entries) works the same way. Its RAM is $C0-$D8 and $0700-$077F; its
 * byte reader maps MM3 bank $18 into $A000 for data at $C000+ and back to $17
 * with immediate bank numbers, which are read as aliases during the call.
 *
 * MM4's driver (tools/crossover/mm4/MM4_MUSIC.md) is the same family as MM3's:
 * code bank $1E, data bank $1F, extra data bank $1D (read through the same
 * $A000 swap, immediates at bank offsets $52 #$1D / $5F #$1F), RAM $C0-$D8
 * and $0700-$077F, stop $F0. Its fade is $F6 with the rate in Y ($14, as
 * MM4's dispatcher at $FF90 sets it): call_driver passes Y = $14 for MM4.
 * Aliases $78 ($1E), $79 ($1F), $7A ($1D) map MM4's PRG as the crossover
 * loader copied it (MM6X_MM4_FIRST + b).
 *
 * MM5's driver (tools/crossover/mm5/MM5_MUSIC.md) is MM4 Rev 1's byte for
 * byte: code bank $18, data $19, extra $1A (immediates at bank offsets $52
 * #$1A / $5F #$19), same RAM. MM5 only ever stops with $F0, so its fade is
 * $F0 too. Aliases $7C ($18), $7D ($19), $7E ($1A), fixed for the whole run
 * like the other drivers' (MM6X_MM5_FIRST + b).
 *
 * MM1's driver (tools/crossover/mm1/MM1_MUSIC.md) is the MM2 driver's
 * ancestor: MM1 16 KB bank 4 (8 KB banks MM6X_MM1_FIRST + 8 / + 9, aliases
 * $E6 / $E7), the same RAM ($E0-$F5, $0500-$057F) and stop codes ($FE effects,
 * $FF music). Its entries are $9003 submit / $9000 tick, but C8C1's JSR $8003
 * / JSR $8000 are compiled (their operands cannot be overridden), so while it
 * runs the first 6 bytes of its bank (MM1 bank 4 $8000-$8005: Elec Man's
 * metatiles, which the driver never reads) read JMP $9000 / JMP $9003 (the
 * foreign code runs on the interpreter, which reads opcodes through the
 * overrides). Its tick skips the music streams while game RAM $41
 * bit 0 is set (MM1's pause flag; MM6 uses $41 for other things): call_driver
 * pokes $41 = 0 inside the isolated call (restored at its end). MM1 never
 * queues the $FD fade, so MM6's fade stops it ($FF). */
#include "mm6_adapt.h"
#include "mm6_char.h"
#include "mm6_proto.h"
#include "mm6_post.h"
#include "mm6_wget.h"
#include "mm6_sellook.h"
#include "mm6_music.h"
#include "mm6_crossover.h"
#include "mm6_crossover5.h"   /* [S5] mm6_crossover_mm5 */
#include "mm6_crossover9.h"   /* [MM10] mm6_c10_archives */
#include "mm6_music9.h"       /* [MM9] */
#include "mm6_music10.h"      /* [MM10] */
#include "mm6_music7.h"       /* [MM7] */
#include "mm6_wily5h.h"       /* [G3] mm6_wily5h_refight */
#include "mm6_megal.h"        /* its select page */
#include "cyc_apu_voice.h"
#include "cyc_mod.h"
#include "cyc_ring.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include "mm6_keep.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define R(a) cyc_mod_peek((uint16_t)(a))
#define RATE 48000u
#define FRAME_CYCLES 29781u
#define OP_LO 0x7C8C7u                                /* PRG offsets of C8C1's #$34 / #$35 */
#define OP_HI 0x7C8D1u
#define MAX_WRITES 256

enum { SHADOW_N = 0x19 + 0x80 };
/* by MM2 stage (current_stage, stage_music_table 0E:345): 8-13 = Wily 1-6; Wily 6 reads the
 * table's $FF terminator (stop: it starts in silence, TRACK_SILENT) */
#define TRACK_SILENT 0x100
static const uint16_t k_mm2_stage_track[14] = {0x03, 0x04, 0x01, 0x07, 0x06, 0x00, 0x05, 0x02,
                                               0x08, 0x08, 0x09, 0x09, 0x09, TRACK_SILENT};
/* MM4 $C85B: stage 0-7 (bright toad drill pharaoh ring dust dive skull) -> track */
static const uint8_t k_mm4_stage_track[8] = {0x00, 0x01, 0x03, 0x04, 0x02, 0x07, 0x05, 0x06};
/* MM5 F:$D4D2: stage 0-7 (gravity wave stone gyro star charge napalm crystal) -> track */
static const uint8_t k_mm5_stage_track[8] = {0x00, 0x02, 0x01, 0x05, 0x03, 0x06, 0x07, 0x04};
/* MM1 05:$9394: stage 0-5 (cut ice bomb fire elec guts) -> track */
static const uint8_t k_mm1_stage_track[6] = {0x05, 0x0F, 0x08, 0x07, 0x09, 0x0A};
#define GAMES 5                 /* drivers: 0 MM2, 1 MM3, 2 MM4, 3 MM5, 4 MM1 */
#define MM1_DRV 4
#define MM6_DRV GAMES            /* [JB] MM6's own driver run the same way: the jukebox only */

/* One foreign driver: aliases for its banks, its RAM, its stop command, and
 * immediate bank operands inside its own code that must read as aliases. */
typedef struct {
    uint8_t alias;              /* code bank alias; data bank = alias + 1 */
    uint32_t phys;              /* physical bank of the code bank; data = phys + 1 */
    uint8_t extra_alias;        /* a third bank (alias + 2) or 0 */
    uint32_t extra_phys;
    uint16_t zp_first, zp_n, ram_first, ram_n;
    uint8_t stop, fade;
    uint32_t op_off[2];         /* PRG offsets of immediate bank numbers in the driver */
    uint8_t op_val[2], op_alias[2];
    uint8_t y;                  /* Y on every driver call (MM4: the $F6 fade rate) */
} Driver;
#define MM3_BANK(b) (MM6X_MM3_FIRST + (b))
#define MM4_BANK(b) (MM6X_MM4_FIRST + (b))
#define MM5_BANK(b) (MM6X_MM5_FIRST + (b))
static const Driver k_drv[GAMES + 1] = {
    {0x72, MM6X_MM2_FIRST + 2u * 0x0Cu, 0, 0, 0xE0, 0x16, 0x0500, 0x80, 0xFF, 0xFD, {0, 0}, {0, 0}, {0, 0}, 0},
    {0x74, MM3_BANK(0x16), 0x76, MM3_BANK(0x18), 0xC0, 0x19, 0x0700, 0x80, 0xF0, 0xF1,
     {MM3_BANK(0x16) * 0x2000u + 0x52u, MM3_BANK(0x16) * 0x2000u + 0x5Fu}, {0x18, 0x17}, {0x76, 0x75}, 0},
    {0x78, MM4_BANK(0x1E), 0x7A, MM4_BANK(0x1D), 0xC0, 0x19, 0x0700, 0x80, 0xF0, 0xF6,
     {MM4_BANK(0x1E) * 0x2000u + 0x52u, MM4_BANK(0x1E) * 0x2000u + 0x5Fu}, {0x1D, 0x1F}, {0x7A, 0x79}, 0x14},
    {0x7C, MM5_BANK(0x18), 0x7E, MM5_BANK(0x1A), 0xC0, 0x19, 0x0700, 0x80, 0xF0, 0xF0,
     {MM5_BANK(0x18) * 0x2000u + 0x52u, MM5_BANK(0x18) * 0x2000u + 0x5Fu}, {0x1A, 0x19}, {0x7E, 0x7D}, 0},
    /* MM1: entries through s_tramp (below) */
    {0xE6, MM6X_MM1_FIRST + 8u, 0, 0, 0xE0, 0x16, 0x0500, 0x80, 0xFF, 0xFF, {0, 0}, {0, 0}, {0, 0}, 0},
    /* [JB] MM6: its banks as they are (alias 0x34: C8C1's operands stay) */
    {0x34, 0x34, 0, 0, 0xC0, 0x19, 0x0700, 0x80, 0xF0, 0xF6, {0, 0}, {0, 0}, {0, 0}, 0},
};
/* (the last is also fill_frame's: the same driver, in banks $34 / $35 / $36 as C8C1 and the driver name them) */
#define k_mm6_drv k_drv[MM6_DRV]
static const char *const k_drv_name[GAMES + 1] = {"MM2", "MM3", "MM4", "MM5", "MM1", "MM6"};

/* presentation state: one driver instance */
typedef struct {
    uint8_t shadow[SHADOW_N];   /* MM2 driver RAM */
    uint8_t track;              /* MM2 track playing ($FF none) */
    uint8_t queue[4], nq;       /* MM2 commands for the next tick */
    uint8_t paused;
    uint8_t game;               /* driver of the shadow: 0 MM2, 1 MM3, 2 MM4, 3 MM5, 4 MM1 */
} Nes;
static Nes S;                   /* the stage's / scene's music, and its game's own effects */
/* [FX] A second driver instance with its own voice, effects only (mm6_music_fx): a game's sound where S is not on that
 * game's driver (an MM2 weapon in an MM5 stage). hum / hum_t: a charging hum in another game's stage (hum_frame). */
static struct { Nes n; uint8_t tail, hum, song; uint16_t hum_t; } X;   /* song: MM6's last music request */
static CycApuVoice *s_fxvoice;
/* [JB] The jukebox (mm6_jukebox.c): a third instance with its own voice. While it is on, S and MM9's and MM10's songs stand
 * still where the title left them (mm6_music9_hold), and MM6's driver is paused. fade: frames left of fade_n. */
static struct { Nes n; uint8_t on; uint16_t fade, fade_n; } J;
static CycApuVoice *s_jvoice;
/* [HUM] The music's channel under a charging hum, on a voice of its own (fill_frame). prev: MM6's driver RAM a frame ago;
 * high: the frequency high byte each channel's voice has (the driver's $077C-$077F, which the hum uses then) */
static struct { uint8_t prev[SHADOW_N], high[4], on, tail; } G;
static CycApuVoice *s_fillvoice;
static uint8_t s_pre[SHADOW_N];                       /* S's driver RAM before its last tick, in this frame */
static int s_ticks, s_new_song;                       /* its ticks in this frame; MM1's or MM2's got a song or a stop */
/* MM1's entry trampoline: JMP $9000 / JMP $9003 over its bank's $8000-$8005 (compare =
 * the MM1 PRG's own bytes, read at enable; host policy like the aliases) */
static const uint8_t k_tramp[6] = {0x4C, 0x00, 0x90, 0x4C, 0x03, 0x90};
static uint8_t s_tramp_cmp[6];
#define TRAMP_OFF (MM6X_MM1_FIRST + 8u) * 0x2000u
static CycApuVoice *s_voice;
static int s_on, s_ready[GAMES + 1];
static CycApuWrite s_writes[MAX_WRITES];
static size_t s_nw;
static uint32_t s_base;

static void reset_state(void)
{
    memset(&S, 0, sizeof S);
    S.track = 0xFF;
    memset(&X, 0, sizeof X);
    X.n.track = 0xFF;
    memset(&J, 0, sizeof J);
    J.n.track = 0xFF;
    memset(&G, 0, sizeof G);
}
static uint8_t sample_read(void *ctx, uint16_t addr) { (void)ctx; (void)addr; return 0; }
static int ensure_voice(CycApuVoice **v)
{
    if (!*v) *v = cyc_apu_voice_new(RATE, sample_read, NULL);
    return *v != NULL;
}

/* ---- requests (3E:C8B2, A = id) -------------------------------------------- */
static void queue_on(Nes *n, uint8_t cmd)
{
    if (cmd == k_drv[n->game].stop) n->nq = 0;        /* (what waits is stopped by it: a track after it always fits) */
    if (n->nq < sizeof n->queue) n->queue[n->nq++] = cmd;
}
static void queue(uint8_t cmd) { queue_on(&S, cmd); }
/* [S3] k: the crossover stage. Stage music: MM3's frame_loop_stage_music_table (fixed $CD0C, read from the
 * ROM) by MM3 stage number (the Doc stages reuse their Robot Master's, Wily 1-6 $09-$0B); Break Man's arena
 * $0C (wily_gate_init 18:2402, its fight); Robot Master and Doc Robot fights $0C (checked by ear-profile against MM3 gameplay), the castle's bosses $0D. */
static int mm3_track_for(uint8_t id, int k)
{
    const uint8_t *m3 = mm6_crossover_mm3();
    int s = mm6x_mm3_stage(k);
    if (id <= 0x07) return mm6x_is_break3(k) ? 0x0C : m3 && s >= 0 && s < 0x12 ? m3[0x3CD0C + s] : 0x01 + (k - 8);
    switch (id) {
    case 0x0C: return mm6x_is_wily3(k) ? 0x0D : 0x0C;    /* boss fight: $0C Robot Masters, Docs, Break Man (init_boss_wait); $0D castle bosses (bank $12) */
    case 0x10: return 0x33;     /* boss intro: the tune of MM3's boss scroll + name reveal (stage_transition_entry 03:$A000) */
    case 0x13: return 0x38;     /* boss defeated: stage clear */
    case 0x14: return 0x0F;     /* game over: continue screen */
    case 0x16: return 0x35;     /* weapon get: MM3's "Get A Weapon" (labelled MUSIC_BOSS_INTRO in the disassembly; checked by audio) */
    default: return -1;
    }
}
static int mm2_track_for(uint8_t id, int stage)
{
    if (id <= 0x07) return k_mm2_stage_track[stage];
    switch (id) {
    case 0x0C: return 0x0B;     /* boss fight */
    case 0x10: return 0x0A;     /* boss intro: MM2's stage intro */
    case 0x13: return 0x15;     /* boss defeated: stage clear */
    case 0x14: return 0x0F;     /* game over */
    case 0x16: return 0x17;     /* weapon get */
    default: return -1;
    }
}
static int mm4_track_for(uint8_t id, int stage)
{
    const uint8_t *m4 = mm6_crossover_mm4();         /* [S4] the endgame (stage 8-15): MM4's $3E:$C85B[stage] */
    if (id <= 0x07 && stage >= 8) return m4 && stage < 16 ? m4[0x3Eu * 0x2000u + (0xC85Bu - 0xC000u) + (unsigned)stage] : -1;
    if (id <= 0x07) return k_mm4_stage_track[stage];
    switch (id) {
    case 0x0C: return 0x11;     /* boss fight (MM4 queues it from $FD9C) */
    case 0x10: return 0x0F;     /* boss intro: MM4's stage-select intro jingle */
    case 0x13: return 0x0C;     /* boss defeated: victory fanfare */
    case 0x14: return 0x0E;     /* game over */
    case 0x16: return 0x14;     /* weapon get */
    default: return -1;
    }
}
static int mm5_track_for(uint8_t id, int stage)
{
    const uint8_t *m5 = mm6_crossover_mm5();         /* [S5] the castle (stage 8-15): MM5's F:$D4D2[stage] */
    if (id <= 0x07 && stage >= 8) return m5 && stage < 16 ? m5[0x1Eu * 0x2000u + (0xD4D2u - 0xC000u) + (unsigned)stage] : -1;
    if (id <= 0x07) return k_mm5_stage_track[stage];
    switch (id) {
    case 0x0C: return 0x0A;     /* boss fight */
    case 0x10: return 0x0E;     /* boss intro: MM5's boss show */
    case 0x13: return 0x11;     /* boss defeated */
    case 0x14: return 0x12;     /* game over */
    case 0x16: return 0x14;     /* weapon get */
    default: return -1;
    }
}
static int mm1_track_for(uint8_t id, int stage)
{
    if (id <= 0x07 && stage >= 6) {                  /* [S1] Wily 1-4: MM1's stage music table 05:$9394[stage] */
        const uint8_t *p = mm6_crossover_mm1();
        return p && stage < 10 ? p[5u * 0x4000u + 0x1394u + (unsigned)stage] : -1;
    }
    if (stage < 0 || stage >= 6) return -1;
    if (id <= 0x07) return k_mm1_stage_track[stage];
    switch (id) {
    case 0x0C: return 0x0D;     /* boss fight: the Robot Master battle (05:$932F) */
    case 0x10: return 0x02;     /* boss intro: MM1's stage-select START tune (06:$B77A) */
    case 0x13: return 0x04;     /* boss defeated: victory (F:$C071) */
    case 0x14: return 0x03;     /* game over (F:$FAAD) */
    case 0x16: return 0x00;     /* weapon get: MM1 has none; its short tally jingle ($00) */
    default: return -1;
    }
}
/* [SEL] Stage select: each page plays its game's own stage-select theme (MM1 05:$B6DA $01, MM2 $0C,
 * MM3 $10, MM4 39:$8879[2] $10, MM5 17:$812C $0D); MM6's page and those in its frame (special stages, Endless) keep MM6's ($0F).
 * WILY'S MEGALOPOLIS has MM2's castle theme ($08, Wily 1-2; issue 22).
 * mm6_select's F100 hook names the page the screen opens on; MM6's $0F request that follows plays that
 * page's track. A page flip switches between them: to a foreign theme, MM6's driver gets its silent
 * track $1A; back to MM6, its $0F is pushed into MM6's sound queue ($B0,$D9 as 3E:C8B2 does). */
static const uint8_t k_sel_track[MM6_MEGAL_PAGE + 1] = {0, 0x01, 0x0C, 0x10, 0x10, 0x0D, [MM6_MEGAL_PAGE] = 0x08};
enum { SEL_MM9 = 9, SEL_MM10 = 10, SEL_MM7 = 14 };   /* mm6_select.c's PAGE_MM9, PAGE_MM10, PAGE_MM7 */
/* [MM10] [MM7] one of these songs at a time */
static void stop_10_7(void) { mm6_music10_stop(); mm6_music7_stop(); }
/* an MM9 song: theirs stop */
static void start9(int song) { stop_10_7(); mm6_music9_start(song); }
static int s_sel_open;          /* page named at F100, for the next $0F (0 none) */
static int sel_driver(int page) { return page == 1 ? MM1_DRV : page == MM6_MEGAL_PAGE ? 0 : page >= 2 && page <= 5 ? page - 2 : -1; }
static int sel_ready(int page) { int g = sel_driver(page); return g >= 0 && s_ready[g]; }
static void start_track(int game, uint8_t t)
{
    mm6_music9_stop();
    stop_10_7();
    if (game != S.game) { memset(S.shadow, 0, sizeof S.shadow); S.nq = 0; S.game = (uint8_t)game; }
    queue(k_drv[game].stop);
    queue(t);
    S.track = t;
    S.paused = 0;
}
static void mm6_push(uint8_t id)
{
    uint8_t i = (uint8_t)(R(0xD9) & 0x0F);
    cyc_mod_poke((uint16_t)(0xB0 + i), id);
    cyc_mod_poke(0xD9, (uint8_t)((i + 1) & 0x0F));
}
void mm6_music_select_open(int page) { s_sel_open = s_on ? page : 0; }
/* [MM10] [MM7] the page's select theme is one of theirs, and playing */
static int sel_wii(int page)
{
    return (page == SEL_MM9 && mm6_music9_song() == M9_STAGESELECT) || (page == SEL_MM10 && mm6_music10_song() == M10_STAGESELECT) || (page == SEL_MM7 && mm6_music7_song() == M7_select);
}
static int sel_wii_there(int page) { return (page == SEL_MM9 && mm6_music9_ready()) || (page == SEL_MM10 && mm6_music10_ready()) || (page == SEL_MM7 && mm6_music7_ready()); }
static void sel_wii_start(int page)
{
    if (S.track != 0xFF) queue(k_drv[S.game].stop);   /* (the CONTINUE screen's song of an NES game played on under them: issue 97) */
    S.track = 0xFF;
    S.paused = 0;
    if (page == SEL_MM9) { start9(M9_STAGESELECT); return; }
    mm6_music9_stop();
    stop_10_7();
    if (page == SEL_MM10) mm6_music10_start(M10_STAGESELECT); else mm6_music7_start(M7_select);
}
void mm6_music_select_page(int old_page, int page)
{
    if (!s_on || cyc_mod_isolated()) return;
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u select page %d -> %d\n", (unsigned)cyc_ring_frame, old_page, page);
    if (sel_wii_there(page)) {                        /* [MM9] [MM10] [MM7] their pages have their select themes */
        if (!sel_ready(old_page) && !sel_wii(old_page)) mm6_push(0x1A);
        sel_wii_start(page);
        return;
    }
    if (sel_wii(old_page)) {
        mm6_music9_stop();
        stop_10_7();
        if (!sel_ready(page)) { mm6_push(0x0F); return; }        /* (MM6's is silent: start_track below needs no more) */
        start_track(sel_driver(page), k_sel_track[page]);
        return;
    }
    int was = sel_ready(old_page), now = sel_ready(page);
    if (now) {
        if (!was) mm6_push(0x1A);                     /* MM6's select theme off */
        start_track(sel_driver(page), k_sel_track[page]);
    } else if (was) {
        if (S.track != 0xFF) queue(k_drv[S.game].stop);
        S.track = 0xFF;
        S.paused = 0;
        mm6_push(0x0F);                               /* MM6's select theme again */
    }
}
/* [MM9] k: an MM9 stage. The song (mm6_music9.h) for MM6's request, -1 none */
static int mm9_song_for(uint8_t id, int k)
{
    if (k < 0 || !mm6_music9_ready() || mm6x_game_of(k) != 9) return -1;
    static const uint8_t stage[MM6X_MM9_STAGES] = {M9_MAGMAMAN, M9_HORNETMAN, M9_GALAXYMAN, M9_TORNADOMAN, M9_JEWELMAN, M9_SPLASHWOMAN, M9_PLUGMAN, M9_CONCRETEMAN,
                                                     M9_WILY1, M9_WILY2, M9_WILY3, M9_WILY4, M9_SPECIAL};   /* MM9's own table (DOL file offset $26EF26) */
    if (id <= 0x07) return mm6x_is_end9(k) ? M9_ENDLESS : stage[mm6x_mm9_stage(k)];   /* [E9] (st0d's, the same table) */
    switch (id) {
    case 0x0C: return mm6x_mm9_stage(k) == 11 && R(0x57) == 18 ? M9_LASTBOSS : M9_BOSS;   /* (Wily 4's last room) */
    case 0x10: return M9_GAMESTART;
    case 0x13: return M9_STAGECLEAR;
    case 0x14: return M9_GAMEOVER;
    case 0x16: return M9_GETWEAPON;
    default: return -1;
    }
}
/* [MM10] k: an MM10 stage. Its song (mm6_music10.h) for MM6's request, -1 none */
static int mm10_song_for(uint8_t id, int k)
{
    if (k < 0 || !mm6_music10_ready() || !mm6x_is_mm10(k)) return -1;
    if (id <= 0x07) return mm6x_is_end10(k) ? M10_ENDLESS : mm6x_is_spec10(k) ? 237 + k - MM6X_SPEC10_FIRST : k == MM6X_WILY10_FIRST ? (R(0x684) || mm6_c10_archives() ? M10_WILY1_2 : M10_WILY1_1) : mm6x_is_wily10(k) ? M10_WILY2 + k - MM6X_WILY10_FIRST - 1 : M10_BLADEMAN + k - MM6X_MM10_FIRST;   /* (MM10's songs 216-223 are its stages' in select order; Wily 1 from a restart on: its second song, $80041678) */
    if (id == 0x0C && mm6x_is_wily10(k)) {               /* its castle: the rematches as the masters, Wily's machine and capsule their own */
        const int w = k - MM6X_WILY10_FIRST;
        return w == 4 ? M10_WILYCAPSULE : w < 3 ? M10_WILYBOSS : R(0x57) == 16 ? M10_WILYMACHINE : M10_BOSS;
    }
    switch (id) {
    case 0x0C: return M10_BOSS;
    case 0x10: return M10_GAMESTART;
    case 0x13: return M10_STAGECLEAR;
    case 0x14: return M10_GAMEOVER;
    case 0x16: return M10_GETWEAPON;
    default: return -1;
    }
}
/* [MM7] k: an MM7 stage. Its song (mm6_music7.h) for MM6's request, -1 none (Rockman 7 FC has no tune for a game over).
 * Shade Man's stage has a second song (fb_D5D, $4D4BC8): B held while it is chosen gives start_a, shade_intro and then shade_a */
static uint8_t s_shade2;
NES_MOD_CONSTRUCTOR(keep_shade2) { MM6_KEEP("music.shade-second", s_shade2); }
static int mm7_song_for(uint8_t id, int k)
{
    if (k < 0 || !mm6_music7_ready() || !mm6x_is_mm7(k)) return -1;
    if (id == 0x10) s_shade2 = k == MM6X_MM7_FIRST + 7 && R(0x40) & 0x40;
    if (s_shade2 && k == MM6X_MM7_FIRST + 7 && (id <= 0x07 || id == 0x10)) return id == 0x10 ? M7_start_a : R(0x57) ? M7_shade_a : M7_shade_intro;
    if (id <= 0x07) return k - MM6X_MM7_FIRST < MM6X_MM7_RMS ? M7_burst + k - MM6X_MM7_FIRST : M7_wily1 + k - MM6X_WILY7_FIRST;   /* (in the stages' order) */
    if (mm6x_is_wily7(k)) switch (id) {                  /* its castle: 0C in the room of a fight ($57), 0D Wily's capsule, 0E after it */
    case 0x0C: return k == MM6X_WILY7_FIRST && R(0x57) == 22 ? M7_forte : k == MM6X_WILY7_FIRST + 1 && R(0x57) < 12 ? M7_superforte : k == MM6X_WILY7_FIRST + 3 && R(0x57) < 12 ? M7_boss1 : M7_boss2;
    case 0x0D: return M7_boss3;
    case 0x0E: return M7_victory2;
    default: break;
    }
    switch (id) {
    case 0x0C: return M7_boss1;
    case 0x10: return M7_start;
    case 0x13: return M7_victory;
    case 0x16: return M7_weapon;
    default: return -1;
    }
}
/* [MM9] MM9's shop has its own song; what played before comes back after it */
static struct { int game, track; } s_before = {-1, 0};
NES_MOD_CONSTRUCTOR(keep_before) { MM6_KEEP("music.before-shop", s_before); }
void mm6_music_shop(int open)
{
    if (!s_on || !mm6_music9_ready() || cyc_mod_isolated()) return;
    if (open) {
        s_before.game = S.track != 0xFF ? S.game : mm6_music9_song() == M9_STAGESELECT ? -2 : mm6_music10_song() == M10_STAGESELECT ? -3 : -1;
        stop_10_7();
        s_before.track = S.track;
        if (s_before.game >= 0 && S.track == 0xFE)     /* (the cursor's sound, a scene's request, left no song's number: MM1's, MM3's to MM5's pages were silent afterwards) */
            s_before.track = k_sel_track[s_before.game == MM1_DRV ? 1 : s_before.game + 2];
        if (s_before.game >= 0) queue(k_drv[S.game].stop); else mm6_push(0x1A);
        S.track = 0xFF;
        if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM9 song %02X\n", (unsigned)cyc_ring_frame, M9_SHOP);
        if (mm6_char_bass() && mm6_music10_ready()) {            /* [BASS] his own; MM9's select song stops for it, else both play (F9 report 20270101-190815-fa05d5) */
            mm6_music9_stop();
            mm6_music10_start(M10_SHOP_BASS);
        }
        else start9(M9_SHOP);
    } else if (mm6_music9_song() == M9_SHOP || mm6_music10_song() == M10_SHOP_BASS) {
        mm6_music9_stop(); stop_10_7();
        if (s_before.game == -2) start9(M9_STAGESELECT);
        else if (s_before.game == -3) mm6_music10_start(M10_STAGESELECT);
        else if (s_before.game >= 0) start_track(s_before.game, (uint8_t)s_before.track); else mm6_push(0x0F);
    }
}
/* [CONT] The screen after a boss or a game over (SAVE / RETRY STAGE, 3F:F2B4) requests MM6's password
 * theme $15. Each time it shows, one of the six games' songs for that screen is picked at random: MM1's
 * continue screen (its game over tune $03, F:$FAAD), MM2's password $10, MM3's $0E, MM4's $0D, MM5's $13
 * or MM6's own $15, or MM9's $07 when its files are installed. Presentation only: the pick hashes the frame
 * number (deterministic per run, no game RAM). QA: MM6_CONT_MUSIC=1..6 or 9 forces that game. */
static const int8_t k_cont_drv[6] = {MM1_DRV, 0, 1, 2, 3, -1};
static const uint8_t k_cont_track[6] = {0x03, 0x10, 0x0E, 0x0D, 0x13, 0x15};
static int cont_pick(void) { return mm6_post_pick() - 1; }   /* [POST] the same pick draws the screen (mm6_post.c) */
/* [POST] SAVE AND QUIT (mm6_post.c): game g's game over tune for its game over screen (MM1 $03 F:$FAAD, MM2 $0F,
 * MM4 $0E, MM5 $12; MM3 has no jingle: its GAME OVER shows over its password theme $0E (TITLE_MM3.md, measured in
 * the MM3 port); MM6 its $14 through its own queue; MM9 $08). */
void mm6_music_game_over(int g)
{
    if (!s_on || cyc_mod_isolated()) return;
    static const uint8_t k_over[5] = {0x03, 0x0F, 0x0E, 0x0E, 0x12};
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u game over: game %d\n", (unsigned)cyc_ring_frame, g);
    if (g == 9 && mm6_music9_ready()) {
        if (S.track != 0xFF) queue(k_drv[S.game].stop);
        S.track = 0xFF; S.paused = 0;
        mm6_push(0x1A);
        start9(M9_GAMEOVER);
        return;
    }
    int d = g >= 1 && g <= 5 ? k_cont_drv[g - 1] : -1;
    if (d >= 0 && s_ready[d]) { mm6_push(0x1A); start_track(d, k_over[g - 1]); return; }
    mm6_music9_stop();                                /* MM6's own */
    stop_10_7();
    if (S.track != 0xFF) queue(k_drv[S.game].stop);
    S.track = 0xFF; S.paused = 0;
    mm6_push(0x14);
}
/* [MM9] [MM10] Stage sounds. In an MM9 or MM10 stage, while it is played (not its boss intro, the weapon-get or post-stage
 * screen), MM6's sounds for Mega Man and the stage are that game's own (names from its archive; each played where MM9 /
 * MM10 play it). MM6 ids by its sound table (3E's pointers; mm6-lsmmega audio/track_pointers.asm) and by where MM6 asks
 * for them: $27 is MM6's deflect ("enemy_immune"), $35 its hit on an enemy that survives or dies ("enemy_hit"), $26 Mega
 * Man's and a boss's death, $31 the bar's tick. MM6's menus, Rush, Beat, charge and its own weapons keep MM6's sounds. */
static const struct { uint8_t mm6, se9, se10; } k_wii_se[] = {
    {0x23, 0x21, 0x00},   /* shot: SE_BUSTER */
    {0x24, 0x25, 0x01},   /* landing: SE_LANDING */
    {0x25, 0x0F, 0x1B},   /* Mega Man hurt: SE_DAMAGE */
    {0x26, 0x0E, 0x1A},   /* death: SE_OUT */
    {0x27, 0x3E, 0x3E},   /* deflected: SE_REFLECT */
    {0x2F, 0x04, 0x32},   /* 1-up, tank: SE_GET_ITEM */
    {0x30, 0x05, 0x33},   /* boss door: SE_SHUTTER */
    {0x31, 0x06, 0x34},   /* a bar's tick, his own and a boss's: SE_GAGE, each (SE_ENERGY is the three rings of a weapon won: issue 96) */
    {0x35, 0x14, 0x20},   /* enemy hit: SE_HIT */
    {0x36, 0x13, 0x1F},   /* explosion: SE_EXPLOSION */
    {0x37, 0x11, 0x1D},   /* beam in: SE_APPEAR */
    {0x3A, 0x12, 0x1E},   /* beam out: SE_EXIT */
    {0x3C, 0x10, 0x1C},   /* into water: SE_IN_WATER */
};
/* [MM7] the same in an MM7 stage: Rockman 7 FC's. An enemy bursts without a sound of its own there: the shot's hit is all. */
static int stage_sound7(uint8_t id)
{
    static const struct { uint8_t mm6, se; } k_se7[] = {
        {0x23, SE7_buster}, {0x24, SE7_tyakuti}, {0x25, SE7_damage}, {0x26, SE7_thiun}, {0x27, SE7_atreflect}, {0x2F, SE7_oneup},
        {0x30, SE7_shatter}, {0x35, SE7_athit}, {0x37, SE7_teleportin}, {0x3A, SE7_teleportout}, {0x3C, SE7_waterin},
    };
    const int song = mm6_music7_song();
    if (!mm6_music7_ready() || song == M7_start || song == M7_weapon || song == M7_select) return 0;
    if (id == 0x36) return 1;
    if (id == 0x31) return mm6_music7_sfx(song == M7_boss1 ? SE7_gage : SE7_hprecover);
    for (unsigned i = 0; i < sizeof k_se7 / sizeof k_se7[0]; ++i) if (k_se7[i].mm6 == id) return mm6_music7_sfx(k_se7[i].se);
    return 0;
}
static int wii_stage_sound(uint8_t id, int k)
{
    const int g = k >= 0 ? mm6x_game_of(k) : 0;
    if ((g != 9 && g != 10 && g != 7) || mm6_wget_game() || mm6_post_running() || getenv("MM6_WII_SOUNDS_OFF")) return 0;
    if (g == 7) return stage_sound7(id);
    const int ready = g == 9 ? mm6_music9_ready() : mm6_music10_ready();
    const int song = g == 9 ? mm6_music9_song() : mm6_music10_song();
    if (!ready || song == (g == 9 ? M9_GAMESTART : M10_GAMESTART) || song == (g == 9 ? M9_GETWEAPON : M10_GETWEAPON)) return 0;   /* (its boss intro; a weapon get) */
    for (unsigned i = 0; i < sizeof k_wii_se / sizeof k_wii_se[0]; ++i) {
        if (k_wii_se[i].mm6 != id) continue;
        const int se = g == 9 ? k_wii_se[i].se9 : k_wii_se[i].se10;
        return g == 9 ? mm6_music9_sfx(se) : mm6_music10_sfx(se);
    }
    return 0;
}
/* [FX] An MM1-MM5 sound effect by its own game's id, wherever Mega Man is (tools/crossover/STAGE_SOUNDS.md). On the
 * music's driver when that is the game's (its effect takes channels from the music by its own rules, as there), else on
 * the effects-only instance. 0 = that game is not installed: the caller plays MM6's. */
static int drv_of(int game) { return game == 1 ? MM1_DRV : game >= 2 && game <= 5 ? game - 2 : -1; }
static int nes_blank_shadow(const Nes *n)
{
    for (unsigned i = 0; i < SHADOW_N; ++i) if (n->shadow[i]) return 0;
    return 1;
}
static int nes_blank(const Nes *n) { return !n->nq && nes_blank_shadow(n); }
/* channels the instance's effect holds, as a voice mask (bit 0 pulse 1, 1 pulse 2, 2 triangle, 3 noise) */
static uint8_t nes_sfx_channels(const Nes *n)
{
    return (uint8_t)(n->shadow[n->game == MM1_DRV || n->game == 0 ? 1 : 0x0F] & 0x0F);        /* $E1 / $CF: the same bits */
}
static int fx_data(const Driver *d, uint8_t id)          /* where effect id's data starts */
{
    const int g = (int)(d - k_drv), old = g == 0 || g == MM1_DRV;                              /* (old: MM1's and MM2's driver) */
    const uint16_t e = (uint16_t)((g == 0 ? 0x8A50 : g == MM1_DRV ? 0x9A60 : 0x8A43) + 2 * id);  /* pairs: lo, hi there; hi, lo in the others */
    const int x = cyc_mod_prg_bank_read(d->alias, e), y = cyc_mod_prg_bank_read(d->alias, (uint16_t)(e + 1));
    return old ? y << 8 | x : x << 8 | y;
}
/* is the driver, reading at `at`, in effect id's data (up to the next effect's)? */
static int fx_reads(const Driver *d, int at, uint8_t id) { return at > fx_data(d, id) && at <= fx_data(d, (uint8_t)(id + 1)); }
/* [HUM] Does the effect on this driver leave the music whole (lo / hi: where the driver reads it, $D0/$D1, MM1 and MM2 $F0/$F1)?
 * The hum of a charge does, a blocked shot's clink (issue 19) and an explosion (issue 30: Bomb Man's bombs go off five times
 * each; MM2's is its hit too, so its hits do as well). MM4's full charge is $27, which a killed enemy plays too:
 * only while one charges (hum_frame). */
static int spares_music(const Driver *d, uint8_t lo, uint8_t hi)
{
    static const uint8_t k_clink[GAMES + 1] = {0x2D, 0x19, 0x2B, 0x1E, 0x1D, 0x27}, k_hum[GAMES + 1] = {0, 0, 0x22, 0x22, 0, 0x29},
        k_blast[GAMES + 1] = {0x2B, 0x32, 0x28, 0x2C, 0x12, 0x36};
    const int at = lo | hi << 8, g = (int)(d - k_drv);
    const uint8_t ids[4] = {k_clink[g], k_hum[g], k_blast[g], g == 2 && X.hum == 4 ? 0x27 : 0};
    for (int i = 0; i < 4 && at; ++i) if (ids[i] && fx_reads(d, at, ids[i])) return 1;
    return 0;
}
static int nes_spares_music(const Nes *n) { return spares_music(&k_drv[n->game], n->shadow[0x10], n->shadow[0x11]); }
/* A blocked shot's clink on the music's own driver: the shot's sound is MM6's in the stages of the games without a charge, on
 * MM6's driver, and still sounds when the shot is blocked (triangle and noise). It took the triangle from the clink, and that is
 * most of it: a charged shot at a closed Blaster was all but silent (issue 111). The clink is heard over it. */
static uint8_t clink_channels(const Nes *n)
{
    static const uint8_t k_clink[GAMES] = {0x2D, 0x19, 0x2B, 0x1E, 0x1D};
    return n->game < GAMES && fx_reads(&k_drv[n->game], n->shadow[0x10] | n->shadow[0x11] << 8, k_clink[n->game]) ? nes_sfx_channels(n) : 0;
}
static int mm6_spares_music(void) { return spares_music(&k_mm6_drv, R(0xD0), R(0xD1)); }
static int nes_sfx_busy(const Nes *n)
{
    if (n->game == MM1_DRV || n->game == 0) return ((n->shadow[0] & 0xF0) | n->shadow[1]) != 0;   /* $E0 hi, $E1 */
    return (n->shadow[0x10] | n->shadow[0x11]) != 0;                                         /* $D0/$D1 */
}
/* [NOISE] A stage's machine that sounds as long as it runs: Guts Man's lifts (MM1 $23, endless), Gyro Man's lift (MM5 $31, its
 * stop $32). The driver refuses any effect of a lower priority meanwhile, in the games too: no shot, landing or pickup is heard
 * (issue 28). Those play on the effects-only instance, over the noise, as another game's weapons do; an equal or higher one (a
 * hit, Mega Man hurt) goes to the driver and ends the noise, as there. 1 = effect id of S's game would be refused for it. */
static int fx_priority(const Driver *d, uint8_t id)
{
    const int at = fx_data(d, id);
    return at >= 0xC000 ? cyc_mod_prg_bank_read(d->extra_alias, (uint16_t)(at - 0x2000))
                        : cyc_mod_prg_bank_read((uint8_t)(d->alias + (at >= 0xA000)), (uint16_t)at);
}
static int noise_refuses(uint8_t id)
{
    static const uint8_t k_noise[GAMES][2] = {{0, 0}, {0, 0}, {0, 0}, {0x31, 0x32}, {0x23, 0}};
    const Driver *d = &k_drv[S.game];
    if (S.game >= GAMES || id >= 0xF0) return 0;                                             /* (a command) */
    for (int i = 0; i < 2; ++i) {
        const uint8_t z = k_noise[S.game][i];
        if (!z || id == z) continue;
        int on = nes_sfx_busy(&S) && nes_sfx_channels(&S) && fx_reads(d, S.shadow[0x10] | S.shadow[0x11] << 8, z);
        for (unsigned q = 0; q < S.nq; ++q) on |= S.queue[q] == z;                             /* (asked for in this frame) */
        if (on && fx_priority(d, id) < fx_priority(d, z)) return 1;
    }
    return 0;
}
/* The pause menu: the music goes on, that machine does not (issue 37). Its noise is stopped and asked for again afterwards;
 * another song, or the song's end, forgets it. */
static uint8_t s_hushed;                              /* the effect to ask for again, 0 none */
NES_MOD_CONSTRUCTOR(keep_hushed) { MM6_KEEP("music.hushed", s_hushed); }
static void noise_frame(void)
{
    const int menu = mm6_crossover_menu();
    const uint8_t z = S.game == MM1_DRV ? 0x23 : S.game == 3 ? 0x31 : 0, stop = S.game == MM1_DRV ? 0xFE : 0xF1;
    if (S.track == 0xFF || !z) { s_hushed = 0; return; }
    if (menu && nes_sfx_busy(&S) && nes_sfx_channels(&S) && fx_reads(&k_drv[S.game], S.shadow[0x10] | S.shadow[0x11] << 8, z)) {
        s_hushed = z;
        if (S.nq < sizeof S.queue) { memmove(S.queue + 1, S.queue, S.nq); S.queue[0] = stop; ++S.nq; }
    } else if (!menu && s_hushed) {
        if (S.nq < sizeof S.queue) S.queue[S.nq++] = s_hushed;
        s_hushed = 0;
    }
}
int mm6_music_fx(int game, uint8_t id)
{
    const int g = drv_of(game);
    if (!s_on || g < 0 || !s_ready[g] || cyc_mod_isolated()) return 0;
    if ((g == 0 && id >= 0x43 && id < 0xFD) || (g == MM1_DRV && id >= 0x33 && id < 0xFD)) return 1;   /* (no such effect) */
    Nes *n = S.game == g && !S.paused && !noise_refuses(id) ? &S : &X.n;
    if (n == &X.n && n->game != g) { memset(n->shadow, 0, sizeof n->shadow); n->nq = 0; n->game = (uint8_t)g; }
    for (unsigned i = 0; i < n->nq; ++i) if (n->queue[i] == id) return 1;                    /* (already asked for this frame) */
    if (nes_blank(n)) n->queue[n->nq++] = k_drv[g].stop;
    if (n->nq < sizeof n->queue) n->queue[n->nq++] = id;
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM%d effect %02X%s\n", (unsigned)cyc_ring_frame, game, id, n == &S ? "" : " (fx)");
    return 1;
}
/* [FX] MM1-MM5 stage sounds: MM6's id for Mega Man, the stage and hits -> the stage's own game's, each where that game
 * plays it (ids from the games' own code: STAGE_SOUNDS.md). 0 = that game has none, MM6's stays; NONE = silent there. */
#define NONE 0xFF
static const struct { uint8_t mm6, se[5]; } k_nes_se[] = {
    /*       MM1   MM2   MM3   MM4   MM5 */
    {0x23, {0x14, 0x24, 0x15, 0x21, 0x1A}},   /* shot */
    {0x24, {0x19, 0x29, 0x13, 0x23, 0x1B}},   /* landing */
    {0x25, {0x16, 0x26, 0x16, 0x24, 0x1C}},   /* Mega Man hurt */
    {0x26, {0x12, 0x41, 0x17, 0x25, 0x1D}},   /* a boss's death, Mega Man's (MM1's own: $31, below) */
    {0x27, {0x1D, 0x2D, 0x19, 0x2B, 0x1E}},   /* deflected */
    {0x28, {0,    0,    0,    0x3D, 0x21}},   /* full charged shot (a half one: below) */
    {0x29, {0,    0,    0,    0x22, 0x22}},   /* charging */
    {0x2F, {0x32, 0x42, 0x14, 0x1F, 0x24}},   /* 1-up, tank */
    {0x30, {0x24, 0x34, 0x1D, 0x2C, 0x25}},   /* boss door */
    {0x31, {0x18, 0x28, 0x1C, 0x29, 0x26}},   /* bar tick */
    {0x35, {0x1B, 0x2B, 0x18, 0x26, 0x2A}},   /* enemy hit */
    {0x36, {0x12, 0x2B, 0x32, 0x28, 0x2C}},   /* explosion */
    {0x37, {0x20, 0x30, 0x34, 0x33, 0x2D}},   /* beam in */
    {0x3A, {0x20, 0x3A, 0x34, 0x41, 0x35}},   /* beam out */
    {0x3B, {0x13, 0x3C, 0x27, 0,    0x39}},   /* appearing block */
    {0x3C, {NONE, 0x3B, 0x1F, 0x1E, 0x3A}},   /* into water (MM1: no sound) */
};
static uint32_t s_big_frame = ~0u;                    /* the frame of the last charged shot: its $23 comes after its $28 */
/* A bar's tick in MM1 ($18), and MM2's ($28) for an energy item, is two tones, 8 frames, asked for every 8th frame (05:$947F, F:$F3B1;
 * 0E:$8315). MM6 asks at each unit, every 4: only the first tone was heard, over and over, then once both: two sounds for one
 * item (issue 30). MM2's boss bars and the other games ask every 4 frames, as MM6. 1 = not now. */
static uint32_t s_tick_frame = ~0u;
static int tick_waits(int game)
{
    const int who = R(0x8F) < 23 ? R(0x3A0 + R(0x8F)) : 0;                    /* the object that fills it */
    const int item = who == 0x38 || who == 0x39 || who == 0x49 || who == 0x4A;
    if (game != 1 && !(game == 2 && item)) return 0;
    if ((uint32_t)cyc_ring_frame - s_tick_frame < 8) return 1;
    s_tick_frame = (uint32_t)cyc_ring_frame;
    return 0;
}
/* 1 = played (or silent) as game's own */
int mm6_music_game_sound(int game, uint8_t id)
{
    if (drv_of(game) < 0 || !s_on || !s_ready[drv_of(game)] || cyc_mod_isolated() || getenv("MM6_NES_SOUNDS_OFF")) return 0;
    for (unsigned i = 0; i < sizeof k_nes_se / sizeof k_nes_se[0]; ++i) {
        if (k_nes_se[i].mm6 != id) continue;
        uint8_t se = k_nes_se[i].se[game - 1];
        if (id == 0x26 && game == 1 && (!R(0x8F) || (R(0x8F) == 0xFF && (R(0x4B4) == 1 || R(0x4CB) >= 0xF0)))) se = 0x31;   /* Mega Man's own: his object asks, or nobody's does, he fell out of the picture (a hit that killed him had the boss's, issue 129) */
        if (!se) return 0;
        if (id == 0x26 && game == 1 && se == 0x12) mm6_music_fx(1, 0xFE);   /* a boss: MM1 waits 32 frames before the burst (F:$CA2D), here it comes 2 after the hit, whose sound outranks it ($1B: E, $12: D) and shut it out (issue 129) */
        if (id == 0x31 && tick_waits(game)) return 1;
        return se == NONE ? 1 : mm6_music_fx(game, se);
    }
    return 0;
}
/* MM6 sound id asked for in the current stage: 1 = its game's own played */
int mm6_music_stage_sound(uint8_t id)
{
    const int k = mm6_crossover_current(), g = k >= 0 && k < MM6X_STAGES ? mm6x_game_of(k) : 0;
    if (g < 1 || g > 5 || mm6_wget_game() || mm6_post_running() || (X.song >= 0x0D && X.song <= 0x10)) return 0;   /* (MM6's title, select and boss intro) */
    return mm6_music_game_sound(g, id);
}
/* the buster's and the charge's sounds, by the stage's game and the weapon in hand: 1 = done, 0 = go on with the tables,
 * -1 = MM6's own */
static int buster_sound(uint8_t id, int g, int slot)
{
    if (g < 1 || g > 10 || g == 6 || (id != 0x23 && id != 0x28 && id != 0x29)) return 0;
    if (id == 0x23) {
        if (s_big_frame == cyc_ring_frame) return 1;                          /* (MM6 too plays only the $28 of a charged shot) */
        return R(0x699) && !mm6_controls_buster_held() ? -1 : 0;              /* an MM6 weapon keeps MM6's */
    }
    if (R(0x9B)) return -1;                                                   /* the Rush adaptors */
    if (id == 0x29) { X.hum = (uint8_t)g; X.hum_t = 0; return g >= 4 && g <= 5 ? 0 : -1; }
    s_big_frame = cyc_ring_frame;
    if (R(0x583 + (slot & 0x1F)) != 0x13 && (g == 4 || g == 5)) return mm6_music_fx(g, g == 4 ? 0x21 : 0x20);   /* half charged */
    return g == 4 || g == 5 ? 0 : -1;
}
/* A charge going on. MM4 repeats its full-charge sound $27 every 8 frames from 50 after the hum $22 (3C:$8090); where the
 * hum is MM6's (no charge in MM1-MM3; MM9, MM10), it loops until another MM6 sound takes its place, which the stage's own
 * sounds do not: stop it when the charge ends. */
static void hum_frame(void)
{
    if (!X.hum) return;
    if (!R(0x9E) || R(0x03E5) >= 0x80) {                         /* (MM6 leaves the charge as it is when he dies: the game it is from stops there) */
        Nes *n = S.game == drv_of(X.hum) && !S.paused ? &S : &X.n;
        if ((X.hum == 4 || X.hum == 5) && n->nq < sizeof n->queue) {   /* theirs (MM5's $22 loops): off, before what this frame asked for */
            memmove(n->queue + 1, n->queue, n->nq);
            n->queue[0] = 0xF1; ++n->nq;
        } else if (X.hum != 4 && X.hum != 5 && s_big_frame != cyc_ring_frame && R(0xCE) == 7) mm6_push(0xF1);
        X.hum = 0;
        return;
    }
    if (X.hum == 4 && X.hum_t >= 50 && !((X.hum_t - 50) & 7)) mm6_music_fx(4, 0x27);
    if (X.hum_t < 0xFFF0) ++X.hum_t; else X.hum_t = 50;
}
static int on_request(uint16_t addr)
{
    (void)addr;
    if (!s_on) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    uint8_t id = r.a;
    if (id >= 0x23 && id < 0xF0 && getenv("MM6_MUSIC_DEBUG") && getenv("MM6_MUSIC_DEBUG")[0] == '4')   /* QA: each MM6 effect and its caller */
        fprintf(stderr, "[music] frame %u effect %02X from %04X %04X %04X stage %d\n", (unsigned)cyc_ring_frame, id,
                (unsigned)((R(0x100 + ((r.s + 1) & 0xFF)) | R(0x100 + ((r.s + 2) & 0xFF)) << 8) - 2),
                (unsigned)((R(0x100 + ((r.s + 3) & 0xFF)) | R(0x100 + ((r.s + 4) & 0xFF)) << 8) - 2),
                (unsigned)((R(0x100 + ((r.s + 5) & 0xFF)) | R(0x100 + ((r.s + 6) & 0xFF)) << 8) - 2), mm6_crossover_current());
    if (id >= 0x23 && id < 0xF0 && (mm6_adapt_sound(id) || mm6_proto_sound(id))) return 1;   /* [PM] Proto Man's MM9 sounds */
    int k = mm6_crossover_current();
    if (id < 0x23) X.song = id;
    if (getenv("MM6_MUSIC_DEBUG") && (id < 0x23 || id >= 0xF0)) fprintf(stderr, "[music] frame %u request %02X stage %d\n", (unsigned)cyc_ring_frame, id, k);
    const Driver *d = &k_drv[S.game];
    if (id >= 0x23 && id < 0xF0 && mm6_sellook_mute(id)) return 1;   /* [SL] MM6's select sounds: the look's game's own play */
    if (id >= 0x23 && id < 0xF0 && !mm6_wget_game() && !mm6_post_running()) {   /* the stage's own game's sounds */
        const int b = buster_sound(id, k >= 0 && k < MM6X_STAGES ? mm6x_game_of(k) : 0, r.x);
        if (b > 0 || (!b && (wii_stage_sound(id, k) || mm6_music_stage_sound(id)))) return 1;   /* [MM9] [MM10] / [FX] MM1-MM5 */
    }
    if (id >= 0x23 && id < 0xF0) return mm6_wget_mute();   /* MM6 sound effect ([WGET] not under another game's look) */
    if (id == 0x16 && mm6_wget_game() && mm6_wget_game() != 6) {   /* [WGET] the look's game's weapon-get song */
        const int g = mm6_wget_game();
        static const uint8_t k_wget_track[4] = {0x17, 0x35, 0x14, 0x14};   /* MM2 $17, MM3 $35, MM4 $14, MM5 $14 */
        if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u weapon get: MM%d's song\n", (unsigned)cyc_ring_frame, g);
        if (g == 9 && mm6_music9_ready()) {
            if (S.track != 0xFF) queue(d->stop);
            S.track = 0xFF;
            S.paused = 0;
            start9(M9_GETWEAPON);
            r.a = 0x1A;
            cyc_mod_set_regs(&r);
            return 0;
        }
        if ((g == 7 && mm6_music7_ready()) || (g == 10 && mm6_music10_ready())) {
            if (S.track != 0xFF) queue(d->stop);
            S.track = 0xFF;
            S.paused = 0;
            mm6_music9_stop();
            stop_10_7();
            if (g == 7) mm6_music7_start(M7_weapon); else mm6_music10_start(M10_GETWEAPON);
            r.a = 0x1A;
            cyc_mod_set_regs(&r);
            return 0;
        }
        const int drv = g >= 2 && g <= 5 ? k_cont_drv[g - 1] : -1;
        if (drv >= 0 && s_ready[drv]) {
            start_track(drv, k_wget_track[g - 2]);
            r.a = 0x1A;
            cyc_mod_set_regs(&r);
            return 0;
        }
    }
    if (id == 0x16 && mm6_wget_game() == 6) {          /* [WGET] MM6's own look: its own song, whatever the stage's game */
        mm6_music9_stop();
        stop_10_7();
        if (S.track != 0xFF) queue(d->stop);
        S.track = 0xFF;
        S.paused = 0;
        return 0;
    }
    if (id < 0x23) {                                  /* [MM7] */
        const int song = id == 0x15 ? -1 : mm7_song_for(id, k);
        if (song >= 0) {
            if (S.track != 0xFF) queue(d->stop);
            S.track = 0xFF;
            S.paused = 0;
            mm6_music9_stop();
            stop_10_7();
            mm6_music7_start(song);
            r.a = 0x1A;
            cyc_mod_set_regs(&r);
            return 0;
        }
        mm6_music7_stop();
    }
    if (id < 0x23) {                                  /* [MM10] */
        int song = id == 0x15 ? -1 : mm10_song_for(id, k);
        if (song >= 0) {
            if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM10 song %d\n", (unsigned)cyc_ring_frame, song);
            if (S.track != 0xFF) queue(d->stop);
            S.track = 0xFF;
            S.paused = 0;
            mm6_music9_stop();
            mm6_music10_start(song);
            r.a = 0x1A;
            cyc_mod_set_regs(&r);
            return 0;
        }
        stop_10_7();
    }
    if (id < 0x23) {                                  /* [MM9] */
        int song = id == 0x15 ? -1 : mm9_song_for(id, k);
        if (song >= 0) {
            if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM9 song %02X\n", (unsigned)cyc_ring_frame, song);
            if (S.track != 0xFF) queue(d->stop);
            S.track = 0xFF;
            S.paused = 0;
            start9(song);
            r.a = 0x1A;
            cyc_mod_set_regs(&r);
            return 0;
        }
        mm6_music9_stop();
    }
    if (id == 0xF0 || id == 0xF2) { mm6_music9_stop(); stop_10_7(); }
    else if (id == 0xF3 || id == 0xF4) { mm6_music9_pause(id == 0xF3); mm6_music10_pause(id == 0xF3); mm6_music7_pause(id == 0xF3); }
    else if (id == 0xF6) { mm6_music9_fade(); mm6_music10_fade(); mm6_music7_fade(); }
    if (id == 0x0F && s_sel_open) {                   /* [SEL] the select opens on another game's page */
        int page = s_sel_open;
        s_sel_open = 0;
        if (sel_wii_there(page)) {                    /* [MM9] [MM10] [MM7] */
            sel_wii_start(page);
            r.a = 0x1A;
            cyc_mod_set_regs(&r);
            return 0;
        }
        if (sel_ready(page)) {
            start_track(sel_driver(page), k_sel_track[page]);
            if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u select page %d track %02X\n", (unsigned)cyc_ring_frame, page, k_sel_track[page]);
            r.a = 0x1A;
            cyc_mod_set_regs(&r);
            return 0;
        }
    }
    if (id == 0x15) {                                 /* [CONT] the SAVE / RETRY STAGE screen */
        int pick = cont_pick();
        if (pick == 8 && mm6_music9_ready()) {        /* [POST] MM9's save screen: its song $07 (SEQ_PASSWORD) */
            if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u continue screen: MM9 song %02X\n", (unsigned)cyc_ring_frame, M9_PASSWORD);
            if (S.track != 0xFF) queue(d->stop);
            S.track = 0xFF;
            S.paused = 0;
            start9(M9_PASSWORD);
            r.a = 0x1A;
            cyc_mod_set_regs(&r);
            return 0;
        }
        if (pick < 0 || pick > 5) pick = 5;
        int g = k_cont_drv[pick];
        if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u continue screen: game %d track %02X\n", (unsigned)cyc_ring_frame, pick + 1, k_cont_track[pick]);
        if (g >= 0 && s_ready[g]) {
            start_track(g, k_cont_track[pick]);
            r.a = 0x1A;
            cyc_mod_set_regs(&r);
        } else {                                      /* MM6's own: ours stops */
            if (S.track != 0xFF) queue(d->stop);
            S.track = 0xFF;
            S.paused = 0;
        }
        return 0;
    }
    if (id >= 0xF0) {                                 /* MM6 driver commands */
        if (id == 0xF0 || id == 0xF2) { if (S.track != 0xFF) queue(d->stop); S.track = 0xFF; S.paused = 0; }
        else if (id == 0xF3) S.paused = 1;
        else if (id == 0xF4) S.paused = 0;
        else if (id == 0xF6 && S.track != 0xFF) queue(d->fade);
        return 0;
    }
    int g = k >= 0 && k < MM6X_STAGES ? mm6x_game_of(k) : 0;   /* the Wily stages are MM2's */
    int game = g == 2 ? 0 : g == 3 ? 1 : g == 4 ? 2 : g == 5 ? 3 : g == 1 ? MM1_DRV : -1;
    int t = game < 0 || !s_ready[game] ? -1 : game == 0 ? mm2_track_for(id, mm6x_mm2_stage(k)) : game == 1 ? mm3_track_for(id, k) :
            game == 2 ? mm4_track_for(id, mm6x_mm4_stage(k)) : game == 3 ? mm5_track_for(id, mm6x_mm5_stage(k)) : mm1_track_for(id, mm6x_mm1_stage(k));   /* [S1] 0-9 */
    /* [G3] an MM5 Wily 3 refight (the Robot Master's stage loaded for it) plays Wily 3's track, not the Robot
     * Master's: MM5's pad transit stops the driver ($F1), then the arena's load requests F:$D4D2[$26 = $0E] = $09
     * (measured in the MM5 port: Star Man's pad, $09 on arrival, $0A 46 frames later) */
    if (id <= 0x07 && game == 3 && t >= 0 && mm6_wily5h_refight() >= 0) t = mm5_track_for(id, mm6x_mm5_stage(MM6X_WILY5X_FIRST + 2));
    if (getenv("MM6_MUSIC_DEBUG") && t >= 0) fprintf(stderr, "[music] frame %u %s track %02X\n", (unsigned)cyc_ring_frame, k_drv_name[game], t);
    if (t == TRACK_SILENT) {                          /* (Wily 6) ours stops, MM6 plays its silent track */
        if (S.track != 0xFF) queue(d->stop);
        S.track = 0xFF;
        S.paused = 0;
        r.a = 0x1A;
        cyc_mod_set_regs(&r);
        return 0;
    }
    if (t < 0) {                                      /* MM6 music: ours stops */
        if (S.track != 0xFF) queue(d->stop);
        S.track = 0xFF;
        return 0;
    }
    if (game != S.game) {                             /* other driver: drop the old one's state */
        memset(S.shadow, 0, sizeof S.shadow);
        S.nq = 0;
        S.game = (uint8_t)game;
        d = &k_drv[game];
    }
    queue(d->stop);
    queue((uint8_t)t);
    S.track = (uint8_t)t;
    S.paused = 0;
    r.a = 0x1A;                                       /* MM6 plays its silent track */
    cyc_mod_set_regs(&r);
    return 0;
}

/* An MM3 stage's own music request (MM3 submit_sound_ID_D9 from an entity):
 * Proto Man's whistle ($11) and the stage track after it. Skipped while that
 * track already plays, as MM3 does ($D9). */
void mm6_music_mm3(uint8_t track)
{
    int k = mm6_crossover_current();
    if (!s_on || !s_ready[1] || cyc_mod_isolated() || mm6x_game_of(k) != 3 || k < 8 || S.track == track) return;
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM3 track %02X\n", (unsigned)cyc_ring_frame, track);
    if (S.game != 1) { memset(S.shadow, 0, sizeof S.shadow); S.nq = 0; S.game = 1; }
    queue(k_drv[1].stop);
    queue(track);
    S.track = track;
    S.paused = 0;
}

/* [G3] An MM5 track for an MM5 stage started at once on MM5's driver (as mm6_music_mm3): the castle bosses'
 * $0A. MM6's own request byte $DC holds one id a frame, and the player's landing sound in the same frame
 * replaced the boss-fight request (Dark Man 4 fought in silence). Skipped while that track already plays. */
void mm6_music_mm5_track(uint8_t track)
{
    int k = mm6_crossover_current();
    if (!s_on || !s_ready[3] || cyc_mod_isolated() || mm6x_mm5_stage(k) < 0 || S.track == track) return;
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM5 track %02X (direct)\n", (unsigned)cyc_ring_frame, track);
    if (S.game != 3) { memset(S.shadow, 0, sizeof S.shadow); S.nq = 0; S.game = 3; }
    queue(k_drv[3].stop);
    queue(track);
    S.track = track;
    S.paused = 0;
}

/* [final] An MM4 track for an MM4 stage started at once on MM4's driver, as mm6_music_mm5_track: the MM4 castle
 * bosses' $11. The one-byte $DC request was lost the same way (Cockroach Twin fought to the stage track). */
void mm6_music_mm4_track(uint8_t track)
{
    int k = mm6_crossover_current();
    if (!s_on || !s_ready[2] || cyc_mod_isolated() || mm6x_game_of(k) != 4 || S.track == track) return;
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM4 track %02X (direct)\n", (unsigned)cyc_ring_frame, track);
    if (S.game != 2) { memset(S.shadow, 0, sizeof S.shadow); S.nq = 0; S.game = 2; }
    queue(k_drv[2].stop);
    queue(track);
    S.track = track;
    S.paused = 0;
}

/* An MM5 stage's own sound effect (or driver command, e.g. $F1 stop effects) on MM5's driver, as
 * MM5's queue_sound F:$EC5D: the driver plays it on the same voice as the MM5 track, taking
 * channels from the music by its own priorities ($CE / $CF), as in MM5. */
void mm6_music_mm5_sfx(uint8_t id)
{
    int k = mm6_crossover_current();
    if (!s_on || !s_ready[3] || cyc_mod_isolated()) return;
    if (mm6x_mm5_stage(k) < 0 || S.game != 3) { if (id >= 0x17 && id < 0x49) mm6_music_fx(5, id); return; }   /* [S5] castle too; [FX] an MM5 boss elsewhere */
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM5 sfx %02X\n", (unsigned)cyc_ring_frame, id);
    if (noise_refuses(id)) mm6_music_fx(5, id); else queue(id);
}

/* An MM1 stage's own sound effect ($11-$32, MM1_MUSIC.md) or driver command ($FE stop effects),
 * as MM1's queue_sound F:$C477: MM1's driver plays it on the voice of the MM1 track, taking
 * channels from the music by its own priorities ($E0 high nibble, $E1 mask), as in MM1. */
void mm6_music_mm1_sfx(uint8_t id)
{
    int k = mm6_crossover_current();
    if (!s_on || !s_ready[MM1_DRV] || cyc_mod_isolated()) return;
    if (!mm6x_is_mm1(k) || S.game != MM1_DRV) { if (id >= 0x11 && id < 0x33) mm6_music_fx(1, id); return; }   /* [S1] Wily too; [FX] an MM1 boss elsewhere */
    if (id >= 0x33 && id < 0xFD) return;              /* MM1's NMI drops these */
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM1 sfx %02X\n", (unsigned)cyc_ring_frame, id);
    if (noise_refuses(id)) mm6_music_fx(1, id); else queue(id);
}

/* An MM2 scene's own request (mm6_scene2.c, MM2's sound_queue_push): a track ($00-$1A) restarts
 * the MM2 voice with it; a sound effect or driver command ($FD fade) goes to the driver as is. */
void mm6_music_mm2(uint8_t id)
{
    if (!s_on || !s_ready[0] || cyc_mod_isolated()) return;
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM2 scene %02X\n", (unsigned)cyc_ring_frame, id);
    if (S.game != 0) { memset(S.shadow, 0, sizeof S.shadow); S.nq = 0; S.game = 0; }
    if (id <= 0x1A) {
        queue(k_drv[0].stop);
        S.track = id;
        S.paused = 0;
    }
    queue(id);
}

/* An MM3 scene's own request (mm6_scene3.c / mm6_ending3.c: MM3's play_sounds pops its queue into
 * the driver's play entry): every id goes to the driver as is (a track starts itself, $F0 silences).
 * The driver keeps ticking for the scene's effects ($FE: no MM3 stage track, ticks still run). */
void mm6_music_mm3_scene(uint8_t id)
{
    if (!s_on || !s_ready[1] || cyc_mod_isolated()) return;
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM3 scene %02X\n", (unsigned)cyc_ring_frame, id);
    if (S.game != 1) { memset(S.shadow, 0, sizeof S.shadow); S.nq = 0; S.game = 1; }
    S.track = 0xFE;
    S.paused = 0;
    queue(id);
}

/* [C4] An MM4 scene's own request (mm6_scene4.c / mm6_ending4.c: MM4's scheduler pops its queue into
 * the driver's play entry): every id goes to the driver as is (a track starts itself, $F0 silences). */
void mm6_music_mm4_scene(uint8_t id)
{
    if (!s_on || !s_ready[2] || cyc_mod_isolated()) return;
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM4 scene %02X\n", (unsigned)cyc_ring_frame, id);
    if (S.game != 2) { memset(S.shadow, 0, sizeof S.shadow); S.nq = 0; S.game = 2; }
    S.track = 0xFE;
    S.paused = 0;
    queue(id);
}

/* [C5] an MM5 track / sound / command from an MM5 scene (mm6_scene5.c / mm6_ending5.c: MM5's queue
 * as its NMI drains it), on the MM5 driver as mm6_music_mm4_scene does for MM4 */
void mm6_music_mm5_scene(uint8_t id)
{
    if (!s_on || !s_ready[3] || cyc_mod_isolated()) return;
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM5 scene %02X\n", (unsigned)cyc_ring_frame, id);
    if (S.game != 3) { memset(S.shadow, 0, sizeof S.shadow); S.nq = 0; S.game = 3; }
    S.track = 0xFE;
    S.paused = 0;
    queue(id);
}

/* [C1] an MM1 scene's own request (mm6_scene1.c / mm6_ending1.c: MM1's queue as its NMI drains it, ids
 * $33-$FC already dropped): a track, a sound effect or a driver command ($FE / $FF) to MM1's driver. */
void mm6_music_mm1_scene(uint8_t id)
{
    if (!s_on || !s_ready[MM1_DRV] || cyc_mod_isolated()) return;
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u MM1 scene %02X\n", (unsigned)cyc_ring_frame, id);
    if (S.game != MM1_DRV) { memset(S.shadow, 0, sizeof S.shadow); S.nq = 0; S.game = MM1_DRV; }
    S.track = 0xFE;
    S.paused = 0;
    queue(id);
}

/* ---- the driver tick (frame_end) ------------------------------------------- */
static void on_apu(uint16_t addr, uint8_t value, uint64_t cycle)
{
    if (s_nw >= MAX_WRITES || addr < 0x4000 || addr > 0x4017) return;
    uint32_t c = s_base + (uint32_t)cycle;
    if (s_nw && c < s_writes[s_nw - 1].cycle) c = s_writes[s_nw - 1].cycle;
    if (c >= FRAME_CYCLES) c = FRAME_CYCLES - 1;
    s_writes[s_nw].cycle = c; s_writes[s_nw].addr = addr; s_writes[s_nw].value = value;
    ++s_nw;
}
static int call_driver(Nes *n, const Driver *d, uint8_t cmd, int has_cmd)
{
    for (int i = 0; i < d->zp_n; ++i) cyc_mod_poke((uint16_t)(d->zp_first + i), n->shadow[i]);
    for (int i = 0; i < d->ram_n; ++i) cyc_mod_poke((uint16_t)(d->ram_first + i), n->shadow[d->zp_n + i]);
    cyc_mod_poke(0xB0, cmd);
    cyc_mod_poke(0xDB, 0);
    cyc_mod_poke(0xD9, has_cmd ? 1 : 0);
    if (d == &k_drv[MM1_DRV]) cyc_mod_poke(0x41, 0);  /* MM1's pause flag (its tick reads $41 bit 0) */
    if (n == &S) {                                    /* [HUM] */
        memcpy(s_pre, S.shadow, sizeof s_pre); ++s_ticks;
        if (has_cmd && (cmd == d->stop || cmd < (S.game == MM1_DRV ? 0x11 : 0x21))) s_new_song = 1;
    }
    CycModRegs r;
    cyc_mod_regs(&r);
    r.a = 0; r.x = 0; r.y = d->y;
    uint32_t before = s_nw ? s_writes[s_nw - 1].cycle : 0;
    s_base = before;
    if (!cyc_mod_call(0xC8C1, &r)) return 0;
    for (int i = 0; i < d->zp_n; ++i) n->shadow[i] = cyc_mod_peek((uint16_t)(d->zp_first + i));
    for (int i = 0; i < d->ram_n; ++i) n->shadow[d->zp_n + i] = cyc_mod_peek((uint16_t)(d->ram_first + i));
    return 1;
}
/* The music's channels that no effect holds (MM6's in $CF: bit 0 pulse 1, 1 pulse 2, 2 triangle, 3 noise, the voice's own
 * order). [HUM] A charging hum, a clink and an explosion take none. */
static uint8_t audible(void)
{
    uint8_t m = (uint8_t)(0x1F & ~mm6_music9_channels());                                    /* [MM9] an MM9 effect (Concrete Shot) too */
    if (!nes_spares_music(&X.n)) m &= (uint8_t)~nes_sfx_channels(&X.n);                      /* [FX] */
    if (!mm6_spares_music()) m &= (uint8_t)~(R(0xCF) & 0x0F);
    return m;
}
enum { STAGE_MUSIC, EFFECTS, JUKEBOX };             /* whose frame */
static void nes_music_frame(Nes *n, CycApuVoice **voice, int fx);
static void fill_frame(void);
/* QA: MM6_FX_TEST=G plays game G's effects one after the other, 100 frames each, and mutes the rest; =G:ID (hex) one */
static void fx_test(void)
{
    const char *e = getenv("MM6_FX_TEST");
    static const uint8_t first[6] = {0, 0x11, 0x21, 0x13, 0x16, 0x17};
    static unsigned t;
    if (!e || cyc_ring_frame < 600) return;
    const int g = atoi(e);
    if (strchr(e, ':')) { if (!t++) mm6_music_fx(g, (uint8_t)strtol(strchr(e, ':') + 1, NULL, 16)); return; }
    if (++t % 100 == 95) mm6_music_fx(g, g <= 2 ? 0xFE : 0xF1);   /* (some loop) */
    if (t % 100) return;
    if (g >= 1 && g <= 5 && first[g] + t / 100 < 0x4C) mm6_music_fx(g, (uint8_t)(first[g] + t / 100));
}
void mm6_music_frame(void)
{
    if (!s_on || cyc_mod_isolated()) return;
    fx_test();
    if (getenv("MM6_MUSIC7_WAV") && mm6_music7_wav(getenv("MM6_MUSIC7_WAV"))) exit(0);
    hum_frame();
    noise_frame();
    nes_music_frame(&X.n, &s_fxvoice, EFFECTS);       /* [FX] first: the music leaves it its channels */
    if (J.on) {                                       /* [JB] nothing silences it */
        if (J.fade && !--J.fade) mm6_music_juke_stop();
        nes_music_frame(&J.n, &s_jvoice, JUKEBOX);
        mm6_music9_frame(0x1F);
        mm6_music10_frame(0x1F);
        mm6_music7_frame();
        return;
    }
    s_ticks = s_new_song = 0;
    nes_music_frame(&S, &s_voice, STAGE_MUSIC);
    fill_frame();                                     /* [HUM] */
    mm6_music9_frame(audible());                      /* [MM9] */
    mm6_music10_frame(0x1F);                          /* [MM10] (its effects and MM6's leave its music alone: MM10 mutes nothing) */
    mm6_music7_frame();                               /* [MM7] (the same) */
}
/* The instance's tick(s) of this frame, its APU writes added to s_writes. */
static void drive(Nes *n, const Driver *d)
{
    const int own = d == &k_mm6_drv, mm1 = d == &k_drv[MM1_DRV];
    mm6_crossover_lend_overrides(1);
    int ok = own || (cyc_mod_set_prg_read_override(OP_LO, 0x34, d->alias) && cyc_mod_set_prg_read_override(OP_HI, 0x35, (uint8_t)(d->alias + 1)));
    for (int i = 0; i < 2 && ok; ++i) if (d->op_off[i]) ok = cyc_mod_set_prg_read_override(d->op_off[i], d->op_val[i], d->op_alias[i]);
    unsigned done = 0;
    if (mm1)
        for (unsigned i = 0; i < 6 && ok; ++i) ok = cyc_mod_set_prg_read_override(TRAMP_OFF + i, s_tramp_cmp[i], k_tramp[i]);
    if (ok && cyc_mod_isolate_begin()) {
        cyc_mod_set_apu_write_hook(on_apu);
        /* (each call is a tick of the music: driver commands and one track or effect a frame, the rest wait, as in MM6) */
        if (n->nq || n->paused) { while (done < n->nq && ok) { ok = call_driver(n, d, n->queue[done], 1); if (n->queue[done++] < 0xF0) break; } }
        else ok = call_driver(n, d, 0, 0);
        cyc_mod_isolate_end();
    } else ok = 0;
    if (!own) { cyc_mod_remove_prg_read_override(OP_LO); cyc_mod_remove_prg_read_override(OP_HI); }
    for (int i = 0; i < 2; ++i) if (d->op_off[i]) cyc_mod_remove_prg_read_override(d->op_off[i]);
    if (mm1) for (unsigned i = 0; i < 6; ++i) cyc_mod_remove_prg_read_override(TRAMP_OFF + i);
    mm6_crossover_lend_overrides(0);
    if (!ok) done = n->nq;
    n->nq = (uint8_t)(n->nq - done);
    memmove(n->queue, n->queue + done, n->nq);
    if (!ok) { static int warned; if (!warned++) fprintf(stderr, "[music] %s driver call failed (%u overrides)\n", own ? "MM6" : k_drv_name[n->game], cyc_mod_rom_read_override_count()); }
}
/* one frame of the driver: its queue, or a tick; what it writes to the APU is in s_writes */
static void nes_tick(Nes *n)
{
    const int fresh = n->track == 0xFF && n->nq && nes_blank_shadow(n);
    s_nw = 0;
    if (fresh) on_apu(0x4015, 0x0F, 0);               /* (the game's boot turns the channels on) */
    drive(n, &k_drv[n->game]);
}
static void nes_music_frame(Nes *n, CycApuVoice **voice, int fx)
{
    if (!s_on || !s_ready[n->game] || cyc_mod_isolated()) return;
    int active = n->track != 0xFF || n->nq || nes_sfx_busy(n);
    if (fx == EFFECTS) { if (active) X.tail = 8; else if (X.tail) { --X.tail; active = 1; } }   /* (its last note's end) */
    if (!active) return;
    if (!ensure_voice(voice)) return;
    nes_tick(n);
    cyc_apu_voice_run(*voice, s_writes, s_nw, FRAME_CYCLES, n->paused ? 0 : fx ? 0x1F : audible() | clink_channels(n));
    const char *dbg = getenv("MM6_MUSIC_DEBUG");
    if (dbg && dbg[0] == '2' && !fx) {                       /* QA: the voice's periods / volumes after this frame */
        static uint8_t reg[0x18];
        for (size_t i = 0; i < s_nw; ++i) reg[s_writes[i].addr - 0x4000] = s_writes[i].value;
        fprintf(stderr, "[apu] %u %d %d %d %d %d %d\n", (unsigned)cyc_ring_frame, reg[2] | (reg[3] & 7) << 8,
                reg[6] | (reg[7] & 7) << 8, reg[0xA] | (reg[0xB] & 7) << 8, reg[0] & 15, reg[4] & 15, reg[8]);
    }
}
/* [HUM] The games sound a charge (MM4-MM6) and a clink (all) on the music's own driver, which goes on with the notes of a
 * channel an effect holds but does not write them out: for a hum, a pulse is gone from the music as long as the button is held.
 * So the music's tick runs once more from the same driver RAM with the effect taken out, and what it writes to the held
 * channels plays on a third voice. It starts from the driver's RAM each frame, so it cannot drift; the game is not touched. */
#define ZP(a) ((a) - 0xC0)
#define CH(a, c) (0x19 + (a) - 0x0700 + 3 - (c))      /* a driver array's entry for the voice's channel c (it counts from noise) */
/* MM1's and MM2's driver: a channel's 31 bytes. The last 15 (vibrato, sweep, the frequency's high byte) are the effect's while it
 * holds the channel: the music's own are kept here meanwhile. */
#define SLOT(c, f) (0x16 + (c) * 0x1F + (f))
enum { MOD = 0x10, MOD_N = 15, MOD_INSTR = 0x14, MOD_SWEEP = 0x16, MOD_HIGH = 0x1C, MOD_LEVEL = 0x1E };
static struct { uint8_t mod[4][MOD_N], stale; } s_fill;                      /* stale: another song began meanwhile */
NES_MOD_CONSTRUCTOR(keep_fill) { MM6_KEEP("music.fill", s_fill); }
static void fill_mod_start(const Driver *d, const uint8_t *pre, int c)
{
    uint8_t *m = s_fill.mod[c];
    memcpy(m, pre + SLOT(c, MOD), MOD_N);
    if (pre[1] >> c & 1) {                            /* another effect had the channel: as the driver gives it back (MM2 0C:$81C4, $8516) */
        const uint16_t at = (uint16_t)((pre[0x16 + 0x7C] | pre[0x16 + 0x7D] << 8) + 4 * (pre[SLOT(c, 6)] & 0x1F));
        memset(m, 0, MOD_N);
        for (int i = 0; i < 4; ++i) m[MOD_INSTR - MOD + i] = cyc_mod_prg_bank_read((uint8_t)(d->alias + (at + i >= 0xA000)), (uint16_t)(at + i));
        if (m[MOD_SWEEP - MOD] & 0x80) m[MOD_LEVEL - MOD] = pre[SLOT(c, 0x0C)] & (c == 2 ? 0xFF : 0x0F);
    }
    m[MOD_HIGH - MOD] = 0xFF;                         /* (the driver writes it anew) */
}
/* the music's tick once more, without the effect that holds these channels; its writes are added to s_writes */
static void fill_tick(const Driver *d, const uint8_t *pre, int old, uint8_t held)
{
    Nes f;
    memset(&f, 0, sizeof f);
    f.game = S.game;
    memcpy(f.shadow, pre, sizeof f.shadow);
    if (old) {                                        /* its priority, channels, their work copy, its wait and its loop */
        f.shadow[0] &= 0x0F; f.shadow[1] = f.shadow[0x0F] = f.shadow[0x12] = f.shadow[0x13] = 0;
    } else for (int i = ZP(0xCE); i <= ZP(0xD8); ++i) f.shadow[i] = 0;
    for (int c = 0; c < 4; ++c) if (held >> c & 1) { if (old) memcpy(f.shadow + SLOT(c, MOD), s_fill.mod[c], MOD_N); else f.shadow[CH(0x077C, c)] = G.high[c]; }
    drive(&f, d);
    for (int c = 0; c < 4; ++c) if (held >> c & 1) { if (old) memcpy(s_fill.mod[c], f.shadow + SLOT(c, MOD), MOD_N); else G.high[c] = f.shadow[CH(0x077C, c)]; }
}
/* MM1's and MM2's driver starts a note's swell and vibrato anew after an effect, an accent after each clink: go on with the music's */
static void fill_hand_back(void)
{
    if (S.track == 0xFF || S.paused || !s_ticks || s_new_song || s_fill.stale || (S.game != 0 && S.game != MM1_DRV)) return;
    const uint8_t back = G.on & (uint8_t)~nes_sfx_channels(&S);
    s_nw = 0;
    fill_tick(&k_drv[S.game], s_pre, 1, G.on);
    for (int c = 0; c < 4; ++c)
        for (int i = 0; i < MOD_N && back >> c & 1; ++i) if (i != MOD_HIGH - MOD) S.shadow[SLOT(c, MOD) + i] = s_fill.mod[c][i];
}
static void fill_frame(void)
{
    uint8_t own[SHADOW_N], held = 0;
    for (int i = 0; i < SHADOW_N; ++i) own[i] = R(i < 0x19 ? 0xC0 + i : 0x0700 + i - 0x19);
    const Driver *d = NULL;
    const uint8_t *pre = NULL;
    int ticked = 0, paused = 0;
    if (S.track != 0xFF && nes_spares_music(&S)) { d = &k_drv[S.game]; pre = s_pre; ticked = s_ticks; paused = S.paused; held = nes_sfx_channels(&S); }
    else if (S.track == 0xFF && mm6_spares_music()) { d = &k_mm6_drv; pre = G.prev; ticked = memcmp(G.prev, own, sizeof own) != 0; paused = own[ZP(0xC0)] & 2; held = own[ZP(0xCF)] & 0x0F; }
    const int old = d == &k_drv[0] || d == &k_drv[MM1_DRV];
    if (d && !ticked && !G.on) held = 0;
    for (int c = 0; c < 4; ++c)                       /* (the music has no such part) */
        if (held >> c & 1 && ticked && !(old ? pre[SLOT(c, 0)] | pre[SLOT(c, 1)] : pre[CH(0x0750, c)] | pre[CH(0x0754, c)])) held &= (uint8_t)~(1 << c);
    if (held && ensure_voice(&s_fillvoice)) {
        const uint8_t fresh = !ticked ? 0 : old && s_fill.stale ? held : (uint8_t)(held & ~G.on);     /* channels it takes over now */
        if (ticked) s_fill.stale = old && s_new_song;
        s_nw = 0;
        size_t keep = 0;
        if (!G.on) {
            on_apu(0x4015, 0x0F, 0); on_apu(0x4001, 0x08, 0); on_apu(0x4005, 0x08, 0);
        }
        for (int c = 0; c < 4; ++c) {
            if (!(fresh >> c & 1)) continue;
            G.high[c] = 0xFF;                         /* (the driver writes it anew) */
            if (old) fill_mod_start(d, pre, c);
            on_apu((uint16_t)(0x4000 + 4 * c), c == 2 ? 0x80 : 0x30, 0);                      /* silent till the driver writes: in a rest it writes nothing */
            if (c == 2) { on_apu(0x400A, 0, 0); on_apu(0x400B, 0, 0); }
        }
        keep = s_nw;
        if (ticked && !paused) {
            fill_tick(d, pre, old, held);
            for (size_t i = keep; i < s_nw; ++i)
                if (s_writes[i].addr < 0x4010 && held >> ((s_writes[i].addr - 0x4000) >> 2) & 1) s_writes[keep++] = s_writes[i];
            s_nw = keep;
        }
        if (getenv("MM6_MUSIC_DEBUG") && !G.on) fprintf(stderr, "[music] frame %u the music keeps channels %X\n", (unsigned)cyc_ring_frame, held);
        G.on = held;                                  /* (a state from before issue 19 has 1: its notes start anew) */
        G.tail = 8;
        cyc_apu_voice_run(s_fillvoice, s_writes, s_nw, FRAME_CYCLES, paused ? 0 : held);
        if (getenv("MM6_MUSIC_DEBUG") && getenv("MM6_MUSIC_DEBUG")[0] == '2') {                /* QA: as [apu], with the channels held */
            static uint8_t reg[0x18];
            for (size_t i = 0; i < s_nw; ++i) reg[s_writes[i].addr - 0x4000] = s_writes[i].value;
            fprintf(stderr, "[fill] %u %X %d %d %d %d %d %d\n", (unsigned)cyc_ring_frame, held, reg[2] | (reg[3] & 7) << 8,
                    reg[6] | (reg[7] & 7) << 8, reg[0xA] | (reg[0xB] & 7) << 8, reg[0] & 15, reg[4] & 15, reg[8]);
        }
    } else {
        if (G.on) fill_hand_back();
        G.on = 0;
        if (G.tail && s_fillvoice) { --G.tail; cyc_apu_voice_run(s_fillvoice, NULL, 0, FRAME_CYCLES, 0); }
    }
    memcpy(G.prev, own, sizeof own);
}
static void mix(CycApuVoice *voice, int16_t *samples, size_t count, int gain)   /* gain: of 256 */
{
    if (!voice || !s_on) return;
    int16_t tmp[1024];
    while (count) {
        size_t n = count < 1024 ? count : 1024, got = cyc_apu_voice_read(voice, tmp, n);
        for (size_t i = 0; i < got; ++i) {
            int v = samples[i] + (gain == 256 ? tmp[i] : tmp[i] * gain / 256);
            samples[i] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
        }
        if (got < n) break;
        samples += n; count -= n;
    }
}
void mm6_music_mix(int16_t *samples, size_t count) { if (getenv("MM6_FX_TEST")) memset(samples, 0, count * sizeof *samples); if (!getenv("MM6_FX_TEST") || S.track == 0xFF) mix(s_voice, samples, count, 256); mix(s_fxvoice, samples, count, 256); mix(s_fillvoice, samples, count, 256); if (s_on && !getenv("MM6_FX_TEST")) { if (J.on) mix(s_jvoice, samples, count, J.fade ? 256 * J.fade / J.fade_n : 256); mm6_music9_mix(samples, count); mm6_music10_mix(samples, count); mm6_music7_mix(samples, count); } }

/* ---- presentation savestate --------------------------------------------------- */
static int ss_get(uint8_t *out, int cap)
{
    size_t vs = s_voice ? cyc_apu_voice_state_size() : 0, n = sizeof S + 1 + vs;
    if (cap < (int)n) return -1;
    memcpy(out, &S, sizeof S);
    out[sizeof S] = s_voice ? 1 : 0;
    if (s_voice && !cyc_apu_voice_state_get(s_voice, out + sizeof S + 1, vs)) return -1;
    return (int)n;
}
static int ss_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len < (int)sizeof S + 1) return 0;
    if (!in[sizeof S]) return len == (int)sizeof S + 1;
    return len == (int)(sizeof S + 1 + cyc_apu_voice_state_size());
}
static int ss_set(const uint8_t *in, int len)
{
    if (!ss_valid(in, len)) return 0;
    if (!len) { reset_state(); return 1; }
    memcpy(&S, in, sizeof S);
    if (S.game >= GAMES) { reset_state(); return 0; }
    if (in[sizeof S] && ensure_voice(&s_voice)) return cyc_apu_voice_state_set(s_voice, in + sizeof S + 1, (size_t)len - sizeof S - 1);
    return 1;
}

/* [FX] the effects-only instance: its own record (older states have none) */
static int fx_get(uint8_t *out, int cap)
{
    size_t vs = s_fxvoice ? cyc_apu_voice_state_size() : 0, n = sizeof X + 1 + vs;
    if (cap < (int)n) return -1;
    memcpy(out, &X, sizeof X);
    out[sizeof X] = s_fxvoice ? 1 : 0;
    if (s_fxvoice && !cyc_apu_voice_state_get(s_fxvoice, out + sizeof X + 1, vs)) return -1;
    return (int)n;
}
static int fx_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len < (int)sizeof X + 1) return 0;
    return len == (int)(sizeof X + 1 + (in[sizeof X] ? cyc_apu_voice_state_size() : 0));
}
static int fx_set(const uint8_t *in, int len)
{
    if (!fx_valid(in, len)) return 0;
    memset(&X, 0, sizeof X);
    X.n.track = 0xFF;
    if (!len) return 1;
    memcpy(&X, in, sizeof X);
    if (X.n.game >= GAMES || X.n.nq > sizeof X.n.queue) { memset(&X, 0, sizeof X); X.n.track = 0xFF; return 0; }
    if (in[sizeof X] && ensure_voice(&s_fxvoice)) return cyc_apu_voice_state_set(s_fxvoice, in + sizeof X + 1, (size_t)len - sizeof X - 1);
    return 1;
}

/* [HUM] the fill's: likewise */
static int fill_get(uint8_t *out, int cap)
{
    size_t vs = s_fillvoice ? cyc_apu_voice_state_size() : 0, n = sizeof G + 1 + vs;
    if (cap < (int)n) return -1;
    memcpy(out, &G, sizeof G);
    out[sizeof G] = s_fillvoice ? 1 : 0;
    if (s_fillvoice && !cyc_apu_voice_state_get(s_fillvoice, out + sizeof G + 1, vs)) return -1;
    return (int)n;
}
static int fill_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len < (int)sizeof G + 1) return 0;
    return len == (int)(sizeof G + 1 + (in[sizeof G] ? cyc_apu_voice_state_size() : 0));
}
static int fill_set(const uint8_t *in, int len)
{
    if (!fill_valid(in, len)) return 0;
    memset(&G, 0, sizeof G);
    if (!len) return 1;
    memcpy(&G, in, sizeof G);
    if (in[sizeof G] && ensure_voice(&s_fillvoice)) return cyc_apu_voice_state_set(s_fillvoice, in + sizeof G + 1, (size_t)len - sizeof G - 1);
    return 1;
}

/* ---- [JB] the jukebox (mm6_jukebox.c) ------------------------------------------- */
static int juke_drv(int game) { return game == 6 ? MM6_DRV : drv_of(game); }
int mm6_music_juke_ready(int game)
{
    const int d = juke_drv(game);
    return s_on && (game == 9 ? mm6_music9_ready() : game == 10 ? mm6_music10_ready() : game == 7 ? mm6_music7_ready() : d >= 0 && s_ready[d]);
}
void mm6_music_juke_open(void)
{
    if (J.on || cyc_mod_isolated()) return;
    memset(&J, 0, sizeof J);
    J.on = 1; J.n.track = 0xFF;
    if (s_jvoice) { cyc_apu_voice_free(s_jvoice); s_jvoice = NULL; }   /* (nothing of the last visit's is left in it) */
    mm6_music9_hold(1);
    mm6_music10_hold(1);
    mm6_music7_hold(1);
    mm6_push(0xF3);
}
void mm6_music_juke_close(void)
{
    if (!J.on || cyc_mod_isolated()) return;
    memset(&J, 0, sizeof J);
    J.n.track = 0xFF;
    mm6_music9_hold(0);
    mm6_music10_hold(0);
    mm6_music7_hold(0);
    mm6_push(0xF4);
}
void mm6_music_juke_stop(void)
{
    if (!J.on) return;
    J.fade = J.fade_n = 0;
    J.n.paused = 0;
    if (J.n.track != 0xFF) queue_on(&J.n, k_drv[J.n.game].stop);
    J.n.track = 0xFF;
    mm6_music9_stop();
    stop_10_7();
}
void mm6_music_juke_play(int game, uint8_t id)
{
    if (!J.on || !mm6_music_juke_ready(game)) return;
    mm6_music_juke_stop();
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[music] frame %u jukebox: game %d song %02X\n", (unsigned)cyc_ring_frame, game, id);
    if (game == 7 || game == 9 || game == 10) {
        if (game == 9) mm6_music9_start(id); else if (game == 10) mm6_music10_start(id); else mm6_music7_start(id);
        return;                                       /* (the driver before still gets its stop command) */
    }
    memset(J.n.shadow, 0, sizeof J.n.shadow);         /* each song from a clean driver: its length is always the same */
    J.n.nq = 0;
    J.n.game = (uint8_t)juke_drv(game);
    queue_on(&J.n, k_drv[J.n.game].stop);
    queue_on(&J.n, id);
    J.n.track = id;
}
void mm6_music_juke_pause(int on)
{
    if (!J.on) return;
    J.n.paused = J.n.track != 0xFF && on;
    mm6_music9_pause(on);
    mm6_music10_pause(on);
    mm6_music7_pause(on);
}
void mm6_music_juke_fade(int frames)
{
    if (!J.on || frames <= 0) return;
    if (J.n.track != 0xFF) J.fade = J.fade_n = (uint16_t)frames;
    mm6_music9_fade_frames(frames);
    mm6_music10_fade_frames(frames);
    mm6_music7_fade_frames(frames);
}
static int juke_get(uint8_t *out, int cap)
{
    if (!J.on) return 0;
    size_t vs = s_jvoice ? cyc_apu_voice_state_size() : 0, n = sizeof J + 1 + vs;
    if (cap < (int)n) return -1;
    memcpy(out, &J, sizeof J);
    out[sizeof J] = s_jvoice ? 1 : 0;
    if (s_jvoice && !cyc_apu_voice_state_get(s_jvoice, out + sizeof J + 1, vs)) return -1;
    return (int)n;
}
static int juke_valid(const uint8_t *in, int len)
{
    if (!len) return 1;
    if (!in || len < (int)sizeof J + 1) return 0;
    return len == (int)(sizeof J + 1 + (in[sizeof J] ? cyc_apu_voice_state_size() : 0));
}
static int juke_set(const uint8_t *in, int len)
{
    if (!juke_valid(in, len)) return 0;
    memset(&J, 0, sizeof J);
    J.n.track = 0xFF;
    if (!len) return 1;
    memcpy(&J, in, sizeof J);
    if (J.n.game > MM6_DRV || J.n.nq > sizeof J.n.queue || J.fade > J.fade_n) { memset(&J, 0, sizeof J); J.n.track = 0xFF; return 0; }
    if (in[sizeof J] && ensure_voice(&s_jvoice)) return cyc_apu_voice_state_set(s_jvoice, in + sizeof J + 1, (size_t)len - sizeof J - 1);
    if (s_jvoice) { cyc_apu_voice_free(s_jvoice); s_jvoice = NULL; }
    return 1;
}
/* QA (MM6_JUKE_SCAN, mm6_jukebox.c): a song's length in frames, up to its loop and of its loop (0: it ends). A channel has
 * looped when its place in the song (stream pointer, note length left, loop counters) is one it has been at before; the song,
 * when all have. Where the channels' loops differ (they come together again only after minutes), the longest one's is the
 * song's. Then the notes of the next loop are compared with those of this one: *same is how many of a hundred are (-1: not
 * compared). 0 = no loop and no end within max frames. */
typedef struct { uint64_t h; uint32_t at; } Seen;
enum { SEEN_BITS = 16, SEEN = 1 << SEEN_BITS };
static int seen_at(Seen *seen, uint64_t h, uint32_t t)  /* where h was before, -1: it is new */
{
    h |= 1;
    for (unsigned i = (unsigned)(h >> (64 - SEEN_BITS));; i = (i + 1) & (SEEN - 1)) {
        if (!seen[i].h) { seen[i].h = h; seen[i].at = t; return -1; }
        if (seen[i].h == h) return (int)seen[i].at;
    }
}
int mm6_music_juke_scan(int game, uint8_t id, unsigned max, unsigned *intro, unsigned *loop, int *same)
{
    *same = -1;
    if (game == 9) return mm6_music9_scan(id, max, intro, loop);
    if (game == 10) return mm6_music10_scan(id, max, intro, loop);
    if (game == 7) return mm6_music7_scan(id, intro, loop);
    enum { ALL = 4, HEARD = 40000 };
    static Seen seen[5][SEEN];
    static uint16_t note[HEARD][3];
    const int d = juke_drv(game), old = game <= 2;
    Nes n;
    if (d < 0 || !s_ready[d]) return 0;
    memset(seen, 0, sizeof seen);
    memset(&n, 0, sizeof n);
    n.game = (uint8_t)d; n.track = id;
    queue_on(&n, k_drv[d].stop);
    queue_on(&n, id);
    uint64_t last[5] = {0};
    unsigned changed = 0, at[5] = {0}, len[5] = {0}, end = max < HEARD ? max : HEARD;
    uint8_t reg[0x18] = {0};
    int found = 0;
    for (unsigned t = 0; t < end; ++t) {
        nes_tick(&n);
        for (size_t i = 0; i < s_nw; ++i) reg[s_writes[i].addr - 0x4000] = s_writes[i].value;
        for (int c = 0; c < 3; ++c) note[t][c] = (uint16_t)(reg[4 * c + 2] | (reg[4 * c + 3] & 7) << 8);
        if (n.nq || found) continue;
        const uint8_t *ram = n.shadow + k_drv[d].zp_n;    /* $0500 / $0700 */
        const uint64_t mul = 1099511628211u, first = 14695981039346656037u;
        uint64_t h[5] = {first, first, first, first, first};
        for (int c = 0; c < 4; ++c) {
            if (old) for (int i = 0; i < 6; ++i) h[c] = (h[c] ^ ram[c * 0x1F + i]) * mul;
            else for (int i = 0x50 + c; i < 0x7C; i += 4) if (i < 0x58 || (i >= 0x60 && i < 0x64) || i >= 0x6C) h[c] = (h[c] ^ ram[i]) * mul;
            h[ALL] = (h[ALL] ^ h[c]) * mul, h[ALL] ^= h[ALL] >> 29;
        }
        for (int c = 0; c < 5; ++c) {
            if (h[c] == last[c] || len[c]) continue;
            last[c] = h[c];
            if (c == ALL) changed = t;
            const int was = seen_at(seen[c], h[c], t);
            if (was >= 0) { at[c] = (unsigned)was; len[c] = t - (unsigned)was; }
        }
        if (len[ALL] || t - changed > 900) {
            found = 1;
            if (t + len[ALL] < end) end = t + len[ALL];
        }
    }
    *intro = changed; *loop = 0;
    if (found && !len[ALL]) return 1;                     /* (all four are over) */
    unsigned longest = 0, first = 0;
    for (int c = 0; c < 4; ++c) { if (len[c] > longest) longest = len[c]; if (at[c] > first) first = at[c]; }
    *intro = len[ALL] ? at[ALL] : first; *loop = len[ALL];
    if (longest && (!len[ALL] || len[ALL] > longest + longest / 2)) { *intro = first; *loop = longest; }
    if (getenv("MM6_MUSIC_DEBUG")) fprintf(stderr, "[juke-scan]   channels %u+%u %u+%u %u+%u %u+%u all %u+%u\n", at[0], len[0], at[1], len[1], at[2], len[2], at[3], len[3], at[ALL], len[ALL]);
    unsigned ok = 0, of = 0;
    for (unsigned t = *intro + 2; *loop && t + *loop + 1 < end; ++t)
        for (int c = 0; c < 3; ++c, ++of)                 /* (a frame early or late: the tempo's fraction; a step: vibrato) */
            for (int k = -1; k <= 1; ++k) if (abs(note[t][c] - note[t + *loop + (unsigned)k][c]) <= 4) { ++ok; break; }
    if (of) *same = (int)(100 * ok / of);
    return *loop != 0;
}

void mm6_music_enable(int mm2, int mm3)
{
    /* MM4 / MM5: when any of that game's stages (16-23 / 24-31) is installed
     * (mm6_crossover owns the PRG copies) */
    int mm4 = 0, mm5 = 0, mm1 = 0;
    for (int k = 16; k < 24; ++k) mm4 |= mm6_crossover_stage_ready(k);
    for (int k = 24; k < 32; ++k) mm5 |= mm6_crossover_stage_ready(k);
    for (int k = MM6X_MM5X_FIRST; k < MM6X_MM5X_FIRST + MM6X_MM5X_STAGES; ++k) mm5 |= mm6_crossover_stage_ready(k);   /* [S5] */
    for (int k = 32; k < 38; ++k) mm1 |= mm6_crossover_stage_ready(k);
    for (int k = MM6X_WILY1_FIRST; k < MM6X_WILY1_FIRST + MM6X_WILY1_STAGES; ++k) mm1 |= mm6_crossover_stage_ready(k);   /* [S1] */
    const uint8_t *m1 = mm6_crossover_mm1();
    if (!m1) mm1 = 0;
    else for (int i = 0; i < 6; ++i) s_tramp_cmp[i] = m1[4u * 0x4000u + (unsigned)i];
    for (int g = 0; g < GAMES; ++g) {
        const Driver *d = &k_drv[g];
        int want = g == 0 ? mm2 : g == 1 ? mm3 : g == 2 ? mm4 : g == 3 ? mm5 : mm1;
        s_ready[g] = want && cyc_mod_set_prg_alias(d->alias, d->phys) && cyc_mod_set_prg_alias((uint8_t)(d->alias + 1), d->phys + 1) &&
                     (!d->extra_alias || cyc_mod_set_prg_alias(d->extra_alias, d->extra_phys));
    }
    s_ready[MM6_DRV] = 1;
    s_on = mm6_music9_ready() || mm6_music10_ready() || mm6_music7_ready();
    for (int g = 0; g < GAMES; ++g) s_on |= s_ready[g];
    reset_state();
    mm6_music9_hold(0);
    mm6_music10_hold(0);
    mm6_music7_hold(0);
    mm6_music9_stop();
    stop_10_7();
    nes_mod_set_function_hook_enabled("mm6.music.request", s_on);
    nes_mod_set_function_hook_enabled("mm6.music.door-open", s_on);
    nes_mod_set_function_hook_enabled("mm6.music.door-closed", s_on);
}
/* 3E:D47D / D4B5: a boss door has opened / closed. The shutter sounds of MM1 ($24) and MM2 ($34) loop for three seconds, and
 * both games end them with $FE when the door stands still (MM1 7:$D0FC, MM2 0E at the end of either loop of columns). Without
 * it they went on into the fight (issue 21). The other games' are over by then. */
static int on_door_still(uint16_t addr)
{
    (void)addr;
    const int k = mm6_crossover_current(), g = k >= 0 && k < MM6X_STAGES ? mm6x_game_of(k) : 0;
    if (g == 1 || g == 2) mm6_music_fx(g, 0xFE);
    return 0;
}

void mm6_music_register(void)
{
    reset_state();
    nes_mod_register_function_entry_plugin("mm6.music.door-open", 0xD47D, on_door_still);
    nes_mod_register_function_entry_plugin("mm6.music.door-closed", 0xD4B5, on_door_still);
    nes_mod_register_function_entry_plugin("mm6.music.request", 0xC8B2, on_request);
    nes_mod_register_presentation_savestate_hook("mm6.music", ss_get, ss_set);
    nes_mod_register_savestate_validator("mm6.music", ss_valid);
    nes_mod_register_presentation_savestate_hook("mm6.musicfx", fx_get, fx_set);
    nes_mod_register_savestate_validator("mm6.musicfx", fx_valid);
    nes_mod_register_presentation_savestate_hook("mm6.musicfill", fill_get, fill_set);
    nes_mod_register_savestate_validator("mm6.musicfill", fill_valid);
    nes_mod_register_presentation_savestate_hook("mm6.musicjuke", juke_get, juke_set);
    nes_mod_register_savestate_validator("mm6.musicjuke", juke_valid);
    mm6_music9_register();
    mm6_music10_register();
    mm6_music7_register();
}
/* (in every save state: mm6_keep.h) */
NES_MOD_CONSTRUCTOR(keep_mm6_music)
{
    MM6_KEEP("music.select-page", s_sel_open);
    MM6_KEEP("music.big-shot", s_big_frame);
    MM6_KEEP("music.bar-tick", s_tick_frame);
}
