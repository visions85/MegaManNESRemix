/* [WGET] MM3's weapon-get screen as a look of the remix's weapon-get screen (mm6_wget.c). Research:
 * tools/crossover/wget/WGET_MM3.md. Hosted by mm6_scene3.c (mm6_scene3_wget_*): one MM3 frame per MM6 frame on the
 * MM3 model (mm6_scene3_int.h), every asset read from the MM3 ROM at run time.
 *
 * MM3 (bank $18 $9410, the disassembly's "robot_master_intro"): OAM cleared, a frame; nametable $2000 from layout 7
 * of pseudo-stage $14 (fill_nametable_progressive, 4 rows a frame: the orange stripes top and bottom); PPU table
 * 03:#5 ("YOU GOT", row 12), a frame, 03:#(stage + 6) (the name on row 15; Needle / Shadow: "AND" row 18 and the
 * Rush part row 20); CHR $9D46, palette $9D16 (BG 1-3 black: the text hidden); slot 0 = Mega Man at X $80 Y $E8 with
 * anim $B0 (the teleport beam), a frame, fade_palette_in; the beam rises 4 px a frame to Y $74, lands, anim $1A (the
 * big pose); 60 frames; slides right to X $C0 (2 px a frame); 60 frames; BG palette 1 fades in from palette 0
 * ("YOU GOT", 4 steps of 4 frames), 30 frames; palette 2 (the name), then the flash (17 x 2 frames: SP0 / SP2
 * colours 1-3 from $9BB7 on even counts, $0630 / $0638 on odd, ending on the weapon's); palette 3 (the Rush lines),
 * 30 frames; 180 frames; then MM3's stage select.
 *
 * The remix's changes: the name is any weapon's (mm6_wget.c's full names) in MM3's font ($00 digits, $0A + letter,
 * $25 space, $26 '.', a '-' drawn into the unused BG tile $3F), at MM3's own column for its own weapons, else
 * centred as MM3 centres them (col 12 - len / 2); a second thing won (Rush Jet, an item ...) is "AND" / its name on
 * rows 18 / 20 at MM3's columns (record 03:#6); the flash colours are $9BB7's for MM3's eight, else built from the
 * weapon's two as $9BB7's are (SP0 = 30 L D, SP2 = darker(D) L D); Proto Man's colours replace $0630 / $0638 (the
 * big pose until the flash, and the flash's odd frames). Left out: the fade-out of the stage before (MM6 has already
 * faded out), MM3's ammo refill / reset_stage_state, and the stage select after: the screen is over after the 180
 * frames and MM6's demo follows on the backdrop (MM6's Mega Man where the big pose stood). The song ($35) is asked by
 * mm6_music.c (the look's song); the screen has no sound effects of its own. */
#include "mm6_words.h"
#include "mm6_lang.h"
#include "mm6_scene3_int.h"
#include "mm6_wget.h"
#include <string.h>

int mm6_scene3_wget_start(void);                          /* mm6_scene3.c */
void mm6_scene3_wget_frame(void);
int mm6_scene3_wget_over(void);
void mm6_scene3_wget_backdrop(uint8_t *chr, uint8_t *nt, uint8_t *pal);
void mm6_scene3_wget_stop(void);

enum {
    A_CHR = 0x9D46, A_PAL = 0x9D16, A_FLASH = 0x9BB7,     /* bank $18 */
    A_PPU_LO = 0xA56D, A_PPU_HI = 0xA580,                 /* bank $03: write_ppu_data_from_bank03's tables */
    T_GOT = 5, T_NAME = 6,                                /* 03:#5 "YOU GOT", 03:#6 + stage (#6: Needle + Rush Jet) */
    T_SPACE = 0x25, T_DOT = 0x26, T_DASH = 0x3F, FONT_A = 0x0A,
    POSE_X = 0xC0, POSE_Y = 0x74,
    W_NEEDLE = 9,                                         /* the crossover's number of MM3's first weapon (mm6_wget.c) */
};
static uint8_t b18(unsigned a) { return m3_b(0x18, a); }
static uint8_t b03(unsigned a) { return m3_b(0x03, a); }

#define s_w (*mm6_wget_current())                       /* the weapon (mm6_wget.c keeps it: savestates) */
static const char *wname(void) { return s_w.name; }
static const char *xname(void) { return s_w.extra_name; }
static int mm3_stage(void)                                /* MM3's stage 0-7 of one of its own weapons, else -1 */
{
    return s_w.weapon >= W_NEEDLE && s_w.weapon < W_NEEDLE + 8 ? s_w.weapon - W_NEEDLE : -1;
}

/* '-' (MM3's font has none): a bar in colour 1 with its colour 0 shadow on colour 3, as the letters are drawn */
void m3_wget_chr(uint8_t *bg)
{
    static const char *const k_dash[8] = {"33333333", "33333333", "33333333", "31111103", "33000003",
                                          "33333333", "33333333", "33333333"};
    uint8_t *t = bg + T_DASH * 16;
    for (int y = 0; y < 8; ++y) {
        uint8_t lo = 0, hi = 0;
        for (int x = 0; x < 8; ++x) {
            const int c = k_dash[y][x] - '0';
            lo = (uint8_t)(lo << 1 | (c & 1));
            hi = (uint8_t)(hi << 1 | (c >> 1));
        }
        t[y] = lo; t[y + 8] = hi;
    }
}
static uint8_t tile_of(char c)
{
    if (c >= 'A' && c <= 'Z') return (uint8_t)(FONT_A + c - 'A');
    if (c >= '0' && c <= '9') return (uint8_t)(c - '0');
    if (c == '.') return T_DOT;
    if (c == '-') return T_DASH;
    return T_SPACE;
}

/* record x of the PPU tables: its n-th entry's PPU address (0 none) */
static unsigned ppu_entry(unsigned x, int n)
{
    unsigned p = (unsigned)b03(A_PPU_LO + x) | (unsigned)b03(A_PPU_HI + x) << 8, i = 0;
    for (;; --n) {
        const uint8_t hi = b03(p + i);
        if (hi & 0x80) return 0;
        if (!n) return (unsigned)hi << 8 | b03(p + i + 1);
        i += 4u + b03(p + i + 2);
    }
}
/* write_ppu_data_from_bank03 for record x as is ($10 = 0: nametable $2000) */
static void ppu_table(unsigned x)
{
    unsigned p = (unsigned)b03(A_PPU_LO + x) | (unsigned)b03(A_PPU_HI + x) << 8, y = 0;
    for (;;) {
        const uint8_t hi = b03(p + y);
        W3(0x780 + y, hi);
        if (hi & 0x80) break;
        W3(0x781 + y, b03(p + y + 1));
        const uint8_t n = b03(p + y + 2);
        W3(0x782 + y, n);
        for (unsigned k = 0; k <= n; ++k) W3(0x783 + y + k, b03(p + y + 3 + k));
        y += 4u + n;
    }
    W3(0x19, 0xFF);
}
/* a line of text into the PPU queue at y; returns the next y */
static unsigned queue_text(unsigned y, unsigned addr, const char *s, const char *ja)
{
    const size_t n = strlen(s);
    if (!n || y + 3 + n >= 0x7F) return y;
    if (ja) mm6_words_watch_text((int)(addr & 0x3FF), s, T_SPACE, tile_of, ja, 0);
    W3(0x780 + y, addr >> 8); W3(0x781 + y, addr & 0xFF); W3(0x782 + y, n - 1);
    for (size_t k = 0; k < n; ++k) W3(0x783 + y + k, tile_of(s[k]));
    return y + 3 + (unsigned)n;
}
/* the record 03:#(stage + 6) for this weapon: its name on row 15, and "AND" / the second thing on rows 18 / 20 */
static void name_table(void)
{
    const char *nm = wname() ? wname() : "";
    const int st = mm3_stage(), len = s_w.ja && mm6_lang_cells(s_w.ja, 0) > (int)strlen(nm) ? mm6_lang_cells(s_w.ja, 0) : (int)strlen(nm);
    int col;
    if (st >= 0 && ppu_entry(T_NAME + st, 0)) col = (int)(ppu_entry(T_NAME + st, 0) & 0x1F);   /* MM3's own column */
    else col = 12 - len / 2;
    if (col > 22 - len) col = 22 - len;                   /* clear of the big pose (column 22 on row 15) */
    if (col < 1) col = 1;
    unsigned y = queue_text(0, 0x21E0u + (unsigned)col, nm, s_w.ja);
    if (xname() && *xname()) {
        const unsigned a_and = ppu_entry(T_NAME, 1), a_item = ppu_entry(T_NAME, 2);   /* Needle's: $224A, $2288 */
        y = queue_text(y, a_and ? a_and : 0x224A, "AND", mm6_tr("AND"));
        const int xj = s_w.extra_ja ? mm6_lang_cells(s_w.extra_ja, 0) : 0, xl = xj > (int)strlen(xname()) ? xj : (int)strlen(xname());
        int xc = a_item ? (int)(a_item & 0x1F) : 8;
        if (xc > 24 - xl) xc = 24 - xl;                   /* clear of the pose's feet (column 24 on row 20) */
        if (xc < 1) xc = 1;
        y = queue_text(y, ((a_item ? a_item : 0x2288u) & ~0x1Fu) + (unsigned)xc, xname(), s_w.extra_ja);
    }
    W3(0x780 + y, 0xFF);
    W3(0x19, 0xFF);
}

/* darker(D) of $9BB7's SP2 colour 1 (MM3: D - $10; $0C for $01, $00 for $00) */
static uint8_t darker(uint8_t d)
{
    if ((d & 0x0F) >= 0x0D) return 0x0F;
    if (d >= 0x10) return (uint8_t)(d - 0x10);
    return d == 0x01 ? 0x0C : d == 0x00 ? 0x00 : 0x0F;
}
/* the weapon's 8-byte block as $9BB7's: 0F 30 L D / 0F darker(D) L D */
static void flash_block(uint8_t out[8])
{
    const int st = mm3_stage();
    if (st >= 0) { for (int i = 0; i < 8; ++i) out[i] = b18(A_FLASH + (unsigned)st * 8 + (unsigned)i); return; }
    const uint8_t l = s_w.light, d = s_w.dark;
    const uint8_t b[8] = {0x0F, 0x30, l, d, 0x0F, darker(d), l, d};
    memcpy(out, b, 8);
}

/* fade_palette_to_black ($954A) for BG palette end index yy: $0600,y less $30 / $20 / $10 / 0 into $0604,y (4 frames a
 * step); palette 1 (yy 7) chains into the flash, the others wait 30 frames (locals l[1..4]) */
#define FADE_GROUP(yy) do {                                                                         \
        M.l[1] = (yy); M.l[2] = 0x30;                                                                \
        for (;;) {                                                                                   \
            for (int i_ = 0; i_ < 4; ++i_) {                                                         \
                const uint8_t c_ = R3(0x600 + M.l[1] - i_);                                          \
                W3(0x604 + M.l[1] - i_, c_ < M.l[2] ? 0x0F : c_ - M.l[2]);                           \
            }                                                                                        \
            W3(0x18, 0xFF);                                                                          \
            for (M.l[3] = 4; M.l[3]; --M.l[3]) M3_YIELD();                                           \
            if (M.l[2] < 0x10) break;                                                                \
            M.l[2] = (uint8_t)(M.l[2] - 0x10);                                                       \
        }                                                                                            \
        if (M.l[1] == 7) {                                /* boss_face_palette_flash */             \
            for (M.l[4] = 0x10; !(M.l[4] & 0x80); --M.l[4]) {                                        \
                if (!(M.l[4] & 1)) {                                                                 \
                    uint8_t b_[8];                                                                   \
                    flash_block(b_);                                                                 \
                    for (int i_ = 1; i_ < 4; ++i_) { W3(0x610 + i_, b_[i_]); W3(0x618 + i_, b_[4 + i_]); } \
                } else                                                                               \
                    for (int i_ = 1; i_ < 4; ++i_) { W3(0x610 + i_, R3(0x630 + i_)); W3(0x618 + i_, R3(0x638 + i_)); } \
                W3(0x18, R3(0x18) + 1);                                                              \
                for (M.l[3] = 2; M.l[3]; --M.l[3]) M3_YIELD();                                       \
            }                                                                                        \
        } else for (M.l[3] = 30; M.l[3]; --M.l[3]) M3_YIELD();                                       \
    } while (0)
#define WAIT(n) for (M.l[0] = (n); M.l[0]; --M.l[0]) M3_YIELD()

void m3_wget_step(void)
{
    switch (M.pc) {
    case 0:
        W3(0xEE, 0);
        W3(0x97, 4); m3_prepare_oam();
        m3_clear_entities();
        M3_YIELD();
        /* (MM3: submit_sound_ID_D9 $35 here: mm6_music.c plays the look's song; reset_stage_state: not needed) */
        W3(0x70, 0); W3(0xFC, 0); W3(0xFD, 0); W3(0xF9, 0);
        W3(0x22, 0x14);                                   /* the pseudo-stage's layout 7 */
        m3_metatile_ptr(7);
        do { W3(0x10, 0); m3_fill_nt(); M3_YIELD(); } while (R3(0x70));
        W3(0x22, mm3_stage() >= 0 ? mm3_stage() : 0);
        W3(0x10, 0);
        ppu_table(T_GOT);
        if (mm6_lang() != MM6_LANG_ENGLISH) mm6_words_watch_text((int)(ppu_entry(T_GOT, 0) & 0x3FF), "YOU GOT", T_SPACE, tile_of, NULL, 0);
        M3_YIELD();
        name_table();
        for (int y = 5; y >= 0; --y) W3(0xE8 + y, b18(A_CHR + (unsigned)y));
        W3(0x1B, 0xFF);
        for (int y = 0x1F; y >= 0; --y) W3(0x620 + y, b18(A_PAL + (unsigned)y));
        if (s_w.proto) {                                  /* Proto Man: his red and grey until the flash */
            const uint8_t p0[3] = {0x30, s_w.own_light, s_w.own_dark}, p2[3] = {0x06, s_w.own_light, s_w.own_dark};
            for (int i = 0; i < 3; ++i) { W3(0x631 + i, p0[i]); W3(0x639 + i, p2[i]); }
        }
        W3(0x300, 0x80); W3(0x580, 0x90); W3(0x380, 0); W3(0x3E0, 0);
        W3(0x360, 0x80); W3(0x3C0, 0xE8);
        m3_reset_anim(0, 0xB0);                           /* the teleport beam */
        W3(0x580, R3(0x580) & 0xBF);                      /* facing right */
        M3_YIELD();
        M3_FADE_IN();
        do {                                              /* the beam rises, lands, the big pose ($1A) */
            if (R3(0x3C0) != POSE_Y) { W3(0x3C0, R3(0x3C0) - 4); W3(0x5E0, 0); }
            if (R3(0x5A0) == 0x02) m3_reset_anim(0, 0x1A);
            W3(0x97, 4); M3_FRAME();
        } while (R3(0x5C0) != 0x1A);
        WAIT(0x3C);
        while (R3(0x360) != POSE_X) {                     /* the slide */
            W3(0x360, R3(0x360) + 2);
            W3(0x97, 4); M3_FRAME();
        }
        WAIT(0x3C);
        W3(0xEE, 0);
        FADE_GROUP(0x03);                                 /* "YOU GOT" */
        FADE_GROUP(0x07);                                 /* the name, then the flash */
        FADE_GROUP(0x0B);                                 /* "AND" / the second thing */
        WAIT(0xB4);
        M.fin = 1;
        for (;;) M3_YIELD();
    default:
        return;
    }
}
unsigned m3_wget_yields(void) { return __COUNTER__; }

/* ---- the look's interface (mm6_wget.h) ---------------------------------------------------------------------- */
int mm6_wget3_begin(const MM6Wget *w)
{
    (void)w;
    return mm6_scene3_wget_start();
}
int mm6_wget3_frame(void)
{
    mm6_scene3_wget_frame();
    return mm6_scene3_wget_over();
}
void mm6_wget3_backdrop(MM6WgetBackdrop *b)
{
    mm6_scene3_wget_backdrop(b->chr, b->nt, b->pal);      /* BG $0000 (PPUCTRL $88), $2000 (horizontal: page 0) */
    b->dx = POSE_X - 0xA0;                                /* MM6's Mega Man (x $A0 y $74) where the big pose stood */
    b->dy = POSE_Y - 0x74;
}
void mm6_wget3_end(void) { mm6_scene3_wget_stop(); }
