/* mm6_lang.c - two settings (user, 2026-12-31): LOCALIZATION, whose names and titles: MEGA MAN or ROCKMAN; and LANGUAGE, what the texts are
 * written in: English, Japanese, or Spanish as Latin America or as Spain writes it, with room for more. A further one is a number in the header,
 * its name in mm6_options.c and mm6_files.c, a list beside mm6_lang_ja.inc and, where its letters are not ASCII, their dots in mm6_lang_glyph.
 *
 * The remix's texts are written in English where they are drawn. mm6_tr() gives them in the language in use: a line of mm6_lang_ja.inc,
 * or the English one with the names changed (MEGA MAN is ROCKMAN, PROTO MAN is BLUES, BASS is FORTE ..; as Mega Man 10's Japanese texts
 * write them). A text without a line stays English, so a new one is never lost; tools/crossover/lang/check.py lists those.
 *
 * The two kinds of Spanish share one list, mm6_lang_es.inc, written so that both can read it; mm6_lang_es_es.inc has the lines Spain says in
 * another way (VOSOTROS ..) and is looked through first. Anybody can choose Spanish: an accented letter is one cell, from Mega Man 9's own
 * font_pal.bin (the same kind of file as font_jp.bin), its other letters are those of the screen it stands on.
 *
 * Rockman's names and Japanese need the player's own six Japanese NES games (user: "we will need japanese roms for all games"), beside the USA ones, which stay
 * the games that run: mm6_files.c finds them. The letters are not from there: Mega Man 9's font_jp.bin, in every region's files, has all
 * kana and some 130 kanji in 8 x 8 (one bit a dot, bit 0 left, from $20 on). In it が is か and a mark of its own.
 *
 * The letters lie in the console's own picture memory, which both computers of an online match must agree on: there it is English. */
#include "mm6_lang.h"
#include "mm6_net.h"
#include "mm6_versions.h"
#include "cyc_mod.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- the setting ------------------------------------------------------------ */
static int s_lang, s_rockman;
static char s_rom[6][1100];
static int forced(void)                     /* QA, with or without the games: MM6_LANG=1 Rockman in English, 2 in Japanese, 3 Mega Man in Japanese, 4 Latin America's Spanish, 5 Spain's, 6 Rockman in Spanish */
{
    static int v = -1;
    if (v < 0) { const char *e = getenv("MM6_LANG"); v = e ? atoi(e) : 0; if (v < 0 || v > 6) v = 0; }
    return v;
}
int mm6_lang_set_rom(const char *path)
{
    size_t n;
    Mm6RomFact is;
    free(mm6_rom_read(path, &n, &is));
    if (is.kind != MM6_ROM_OTHER || strcmp(is.label, "Japanese")) return 0;
    char *to = s_rom[is.game - 1];
    if (!to[0] || strcmp(path, to) < 0) snprintf(to, sizeof s_rom[0], "%s", path);    /* (two copies: always the same one) */
    return is.game;
}
void mm6_lang_forget_roms(void) { memset(s_rom, 0, sizeof s_rom); }
const char *mm6_lang_rom(int game) { return game >= 1 && game <= 6 && s_rom[game - 1][0] ? s_rom[game - 1] : NULL; }
unsigned mm6_lang_missing(void) { unsigned m = 0; for (int i = 0; i < 6; ++i) if (!s_rom[i][0]) m |= 1u << i; return m; }
static const uint8_t *font(void), *font_pal(void);
int mm6_lang_rockman_can(void) { return !mm6_lang_missing(); }
int mm6_lang_can(int v)
{
    if (v == MM6_LANG_ENGLISH) return 1;
    if (v == MM6_LANG_JAPANESE) return !mm6_lang_missing() && font();
    return v > 0 && v < MM6_LANGS && font_pal();
}
int mm6_lang_setting(int v)
{
    if (v >= 0 && v < MM6_LANGS && mm6_lang_can(v)) s_lang = v;
    return s_lang;
}
int mm6_lang_rockman_setting(int v)
{
    if (v == 0 || (v == 1 && mm6_lang_rockman_can())) s_rockman = v;
    return s_rockman;
}
void mm6_lang_restore(int lang, int rockman)
{
    if (lang >= 0) s_lang = lang < MM6_LANGS ? lang : MM6_LANG_ENGLISH;
    if (rockman >= 0) s_rockman = rockman == 1;
}
int mm6_lang(void)
{
    if (mm6_net_locked()) return MM6_LANG_ENGLISH;
    if (forced()) {
        static const uint8_t k[] = {0, MM6_LANG_ENGLISH, MM6_LANG_JAPANESE, MM6_LANG_JAPANESE, MM6_LANG_SPANISH_LA, MM6_LANG_SPANISH_ES, MM6_LANG_SPANISH_LA};
        const int l = k[forced()];
        return l == MM6_LANG_JAPANESE ? (font() ? l : MM6_LANG_ENGLISH) : mm6_lang_can(l) ? l : MM6_LANG_ENGLISH;
    }
    return mm6_lang_can(s_lang) ? s_lang : MM6_LANG_ENGLISH;       /* (a game was taken away since) */
}
int mm6_lang_spanish(void) { const int l = mm6_lang(); return l == MM6_LANG_SPANISH_LA || l == MM6_LANG_SPANISH_ES; }
int mm6_lang_rockman(void)
{
    if (mm6_net_locked()) return 0;
    if (forced()) return forced() <= 2 || forced() == 6;
    return s_rockman && mm6_lang_rockman_can();
}

/* ---- the texts --------------------------------------------------------------- */
enum { KEPT = 16, LONGEST = 240 };
static char *place(void) { static char k[KEPT][LONGEST]; static int at; at = (at + 1) % KEPT; return k[at]; }
static const struct { const char *en, *rock; } k_name[] = {     /* longer ones first; whole words only */
    {"PROTO MAN'S", "BLUES'"}, {"T.ITEM", "G.ITEM"}, {"T.RESCUE", "G.RESCUE"},
    {"THUNDER BOLT", "THUNDER STRIKE"}, {"T.BOLT", "T.STRIKE"}, {"SCORCH WHEEL", "BURNING WHEEL"}, {"S.WHEEL", "B.WHEEL"}, {"NOISE CRUSH", "CRASH NOISE"}, {"N.CRUSH", "C.NOISE"},   /* (Rockman 7) */
    {"CRASH BOMBER", "CRASH BOMB"}, {"BREAK MAN", "BREAKMAN"},                       /* (as issue 76 lists them, but TOP SPIN stays: so Rockman 3's own cartridge writes it) */
    {"MEGA BUSTER", "ROCK BUSTER"}, {"M.BUSTER", "R.BUSTER"}, {"B.BUSTER", "F.BUSTER"}, {"MEGA MAN", "ROCKMAN"}, {"MEGAMAN", "ROCKMAN"},
    {"PROTO MAN", "BLUES"}, {"PROTOMAN", "BLUES"}, {"BASS", "FORTE"}, {"TREBLE", "GOSPEL"},
    {"DR. LIGHT", "DR. RIGHT"}, {"DR.LIGHT", "DR.RIGHT"}, {"LIGHT'S", "RIGHT'S"},
};
static int word(char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'); }
static const char *renamed(const char *s)
{
    char *out = NULL;
    size_t n = 0;
    for (const char *p = s; *p;) {
        size_t skip = 0;
        if (p == s || !word(p[-1]))
            for (size_t i = 0; i < sizeof k_name / sizeof *k_name && !skip; ++i) {
                const size_t len = strlen(k_name[i].en);
                if (strncmp(p, k_name[i].en, len) || word(p[len])) continue;
                if (!out) { out = place(); n = (size_t)(p - s); if (n >= LONGEST) return s; memcpy(out, s, n); }
                n += (size_t)snprintf(out + n, LONGEST - n, "%s", k_name[i].rock);
                if (n >= LONGEST) return s;
                skip = len;
            }
        if (!skip && (p == s || !word(p[-1])) && p[0] == 'M' && p[1] == 'M' && p[2] >= '1' && p[2] <= '9') {      /* the games: MM3 is RM3 */
            if (!out) { out = place(); n = (size_t)(p - s); if (n >= LONGEST) return s; memcpy(out, s, n); }
            if (n + 2 >= LONGEST) return s;
            out[n++] = 'R'; out[n++] = 'M'; skip = 2;
        }
        if (skip) { p += skip; continue; }
        if (out) { if (n + 1 >= LONGEST) return s; out[n++] = *p; }
        ++p;
    }
    if (!out) return s;
    out[n] = 0;
    return out;
}
const char *mm6_names(const char *english) { return english && mm6_lang_rockman() ? renamed(english) : english; }
/* The list says ROCKMAN, as the Japanese games do; with MEGA MAN's names it is changed the other way */
static const char *own_names(const char *ja)
{
    static const struct { const char *rock, *mega; } k[] = {
        {"ロックマン", "メガマン"}, {"ロックバスター", "メガバスター"}, {"ブルース", "プロトマン"}, {"フォルテ", "ベース"}, {"ゴスペル", "トレブル"},
        {"サンダーストライク", "サンダーボルト"}, {"バーニングホイール", "スコーチホイール"}, {"クラッシュノイズ", "ノイズクラッシュ"}, {"RM", "MM"},
        {"クラッシュボム", "クラッシュボマー"}, {"タップ", "トップ"}, {"Tストライク", "サンダーボルト"}, {"Bホイール", "Sホイール"}, {"Gアイテム", "Tアイテム"}, {"Gレスキュー", "Tレスキュー"},   /* (8 letters at most: the pause menu) */
    };
    if (mm6_lang_rockman()) return ja;
    char *out = NULL;
    size_t n = 0;
    for (const char *p = ja; *p;) {
        size_t i = 0;
        while (i < sizeof k / sizeof *k && strncmp(p, k[i].rock, strlen(k[i].rock))) ++i;
        const int hit = i < sizeof k / sizeof *k;
        if (hit && !out) { out = place(); n = (size_t)(p - ja); if (n >= LONGEST) return ja; memcpy(out, ja, n); }
        const char *const from = hit ? k[i].mega : p;
        const size_t len = hit ? strlen(from) : 1;
        if (out) { if (n + len >= LONGEST) return ja; memcpy(out + n, from, len); n += len; }
        p += hit ? strlen(k[i].rock) : 1;
    }
    if (!out) return ja;
    out[n] = 0;
    return out;
}

typedef struct { const char *en, *to; } Line;
static const Line k_ja[] = {
#include "mm6_lang_ja.inc"
}, k_es[] = {
#include "mm6_lang_es.inc"
}, k_es_es[] = {
#include "mm6_lang_es_es.inc"
};
static const char *look(const Line *l, size_t n, const char *s)
{
    for (; n--; ++l) if (l->en[0] == s[0] && !strcmp(l->en, s)) return l->to;
    return NULL;
}
#define LOOK(list, s) look(list, sizeof list / sizeof *list, s)
static const char *told(const char *s)                       /* s in the language in use, with the names LOCALIZATION wants; NULL: no line for it */
{
    const int lang = mm6_lang();
    const char *t = NULL;
    if (lang == MM6_LANG_JAPANESE) return (t = LOOK(k_ja, s)) != NULL ? own_names(t) : NULL;
    if (lang == MM6_LANG_SPANISH_ES) t = LOOK(k_es_es, s);
    if (!t && lang != MM6_LANG_ENGLISH) t = LOOK(k_es, s);
    return t ? mm6_names(t) : NULL;
}
const char *mm6_lang_line(const char *key)                 /* NULL: there is none, or the line is its own key (mm6_lang_es_es.inc: Spain has no need of it) */
{
    const char *const t = told(key);
    return t && strcmp(t, mm6_names(key)) ? t : NULL;
}
const char *mm6_tr(const char *english)
{
    if (!english) return english;
    if (mm6_lang() != MM6_LANG_ENGLISH && english[0]) {
        const char *ja = told(english);
        if (ja) return ja;
        /* a number or the game before a name, a number behind it: " 3 MM2 WILY 4" */
        size_t a = 0, b = strlen(english);
        for (;;) {
            size_t w = a;
            while (english[w] == ' ') ++w;
            const size_t from = w;
            while (english[w] >= '0' && english[w] <= '9') ++w;
            if (w == from && !strncmp(english + w, "MM", 2)) { w += 2; const size_t d = w; while (english[w] >= '0' && english[w] <= '9') ++w; if (w == d) break; }
            if (w == from || english[w] != ' ') break;
            a = w + 1;
        }
        while (b > a && english[b - 1] >= '0' && english[b - 1] <= '9') --b;
        if (b == strlen(english) || b <= a || english[b - 1] != ' ') b = strlen(english) + 1;
        char name[LONGEST];
        const size_t n = b - 1 - a;                                /* (without the blank before the number, or the end) */
        if (n && n < sizeof name && (a || b <= strlen(english))) {
            memcpy(name, english + a, n); name[n] = 0;
            ja = told(name);
            if (ja) { char *out = place(); snprintf(name, sizeof name, "%.*s", (int)a, english); snprintf(out, LONGEST, "%s%s%s", mm6_names(name), ja, b <= strlen(english) ? english + b - mm6_lang_spanish() : "")   /* (Japanese has no blank before it) */; return out; }
        }
    }
    return mm6_names(english);
}
const char *mm6_tr_in(const char *where, const char *english)
{
    if (mm6_lang() != MM6_LANG_ENGLISH && english) {
        char key[LONGEST];
        snprintf(key, sizeof key, "%s: %s", where, english);
        const char *ja = told(key);
        if (ja) return ja;
    }
    return mm6_tr(english);
}
int mm6_told(const char *english)
{
    const int lang = mm6_lang();
    if (lang == MM6_LANG_ENGLISH || !english) return 0;
    const char *t = mm6_tr(english);
    return lang == MM6_LANG_JAPANESE ? t[0] & 0x80 : strcmp(t, mm6_names(english)) != 0;
}
const char *mm6_robot(const char *name)
{
    static const struct { const char *end, *ja; } k_end[] = {{" MAN", "マン"}, {" WOMAN", "ウーマン"}, {"", ""}};
    if (mm6_lang() != MM6_LANG_JAPANESE) return mm6_names(name);
    for (int i = 0; i < 3; ++i) {
        char whole[40];
        snprintf(whole, sizeof whole, "%s%s", name, k_end[i].end);
        const char *ja = told(whole);
        const size_t n = ja ? strlen(ja) : 0, end = strlen(k_end[i].ja);
        if (!ja || n < end || strcmp(ja + n - end, k_end[i].ja)) continue;
        char *out = place();
        snprintf(out, LONGEST, "%.*s", (int)(n - end), ja);
        return out;
    }
    return name;
}

/* ---- the letters --------------------------------------------------------------- */
enum { FONT_SIZE = 3560, FONT_PAL_SIZE = 1000, GLYPHS = 441, HIRAGANA = 0xC9, KATAKANA = 0x100, KANJI = 0x137, G_VOICED = 0xC3, G_HALF = 0xC4 };
static const char k_hiragana[] = "あぁいぃうぅえぇおぉかきくけこさしすせそたちつってとなにぬねのはひふへほまみむめもやゃゆゅよょらりるれろわをん";
static const char k_katakana[] = "アァイィウゥエェオォカキクケコサシスセソタチツッテトナニヌネノハヒフヘホマミムメモヤャユュヨョラリルレロワヲン";
static const char k_kanji[] = "悪許年度重野望阻止世界平和見突如各地研究所設計今回人征服出一緒何言真間事作寄付力必救電話動気連行考無実明拾来破片番号少情報分使用処過工業決改遅回路再生写我々"
                              "前役目終当然毎日中千万仲要通立任始負正直崩本助好別死物良帰方不集欲次残念足張缶武器全復他思大丈夫入男子戻";
static const struct { uint16_t letter, glyph; } k_other[] = {{0x30FC, 0xC2}, {0x3001, 0xC5}, {0x3002, 0xC6}, {0x30FB, 0x5E}, {0x2026, 0xB6}, {0x300C, 0xBF}, {0x300D, 0xC0},
                                                             {0x309B, G_VOICED}, {0x309C, G_HALF}, {0xFF01, 0x3F}, {0xFF1F, 0x53}, {0x00D7, 0xBE}, {0x301C, 0xB7}};
static const uint8_t *font(void)
{
    static uint8_t *f;
    if (!f) f = mm6_wii_file(9, FONT_SIZE, 0xF7B769CBu, NULL);
    return f;
}
static const uint8_t *font_pal(void)        /* Mega Man 9's letters for Europe, in every region's files */
{
    static uint8_t *f;
    if (!f) f = mm6_wii_file(9, FONT_PAL_SIZE, 0x9B7FC5E0u, NULL);
    return f;
}
static int pal_glyph(int c)                 /* its number for a letter, -1 not there */
{
    if (c >= 'a' && c <= 'z') c -= 'a' - 'A';
    if (c >= 0xE0 && c <= 0xFE) c -= 0x20;                                   /* (it has no small letters) */
    return c >= '0' && c <= '9' ? 1 + c - '0' : c >= 'A' && c <= 'Z' ? 11 + c - 'A' : c >= '!' && c <= '/' ? 37 + c - '!' : c >= ':' && c <= '?' ? 52 + c - ':' :
           c >= 0xC0 && c <= 0xD6 ? 89 + c - 0xC0 : c >= 0xD8 && c <= 0xDF ? 112 + c - 0xD8 : -1;
}
static int utf8(const char **s)
{
    const uint8_t *p = (const uint8_t *)*s;
    if (!*p) return 0;
    if (*p < 0x80) { ++*s; return *p; }
    if ((*p & 0xE0) == 0xC0 && (p[1] & 0xC0) == 0x80) { *s += 2; return (*p & 0x1F) << 6 | (p[1] & 0x3F); }
    if ((*p & 0xF0) == 0xE0 && (p[1] & 0xC0) == 0x80 && (p[2] & 0xC0) == 0x80) { *s += 3; return (*p & 0x0F) << 12 | (p[1] & 0x3F) << 6 | (p[2] & 0x3F); }
    ++*s;
    return '?';
}
int mm6_lang_next(const char **s, int *mark)
{
    int c = utf8(s);
    *mark = MM6_MARK_NONE;
    const int kata = c >= 0x30A1 && c <= 0x30F6, h = kata ? c - 0x60 : c;
    if (h < 0x3041 || h > 0x3096) return c;
    int plain = h;
    if (h == 0x3094) { plain = 0x3046; *mark = MM6_MARK_VOICED; }                                   /* ヴ */
    else if (h >= 0x304B && h <= 0x3062) { if (!(h & 1)) { plain = h - 1; *mark = MM6_MARK_VOICED; } }        /* か .. ぢ */
    else if (h == 0x3065 || h == 0x3067 || h == 0x3069) { plain = h - 1; *mark = MM6_MARK_VOICED; }          /* づ で ど */
    else if (h >= 0x306F && h <= 0x307D) { const int k = (h - 0x306F) % 3; plain = h - k; *mark = k; }        /* は .. ぽ */
    return kata ? plain + 0x60 : plain;
}
int mm6_lang_cells(const char *s, int inline_marks)
{
    int n = 0, mark;
    while (mm6_lang_next(&s, &mark)) n += 1 + (inline_marks && mark);
    return n;
}
const char *mm6_lang_pad(const char *s, int cells)
{
    char *out = place();
    snprintf(out, LONGEST, "%s%*s", s, cells > mm6_lang_cells(s, 0) ? cells - mm6_lang_cells(s, 0) : 0, "");
    return out;
}
static void glyph_of(const uint8_t *f, int i, uint8_t g[8])
{
    f += 0x20 + 8 * i;
    for (int y = 0; y < 8; ++y) { g[y] = 0; for (int x = 0; x < 8; ++x) if (f[y] >> x & 1) g[y] |= (uint8_t)(0x80 >> x); }
}
static void glyph(int i, uint8_t g[8]) { glyph_of(font(), i, g); }
int mm6_lang_code(int code, uint8_t g[8]) { if (code < 0 || code >= GLYPHS || !font()) return 0; glyph(code, g); return 1; }
int mm6_lang_ascii(int c, uint8_t g[8])
{
    if (c <= ' ' || c > 127 || !mm6_lang_spanish() || pal_glyph(c) < 0) return 0;
    glyph_of(font_pal(), pal_glyph(c), g);
    return 1;
}
int mm6_lang_pal(int c) { return pal_glyph(c); }
int mm6_lang_pal_glyph(int i, uint8_t g[8]) { if (i < 0 || i >= (FONT_PAL_SIZE - 0x20) / 8 || !font_pal()) return 0; glyph_of(font_pal(), i, g); return 1; }
int mm6_lang_glyph(int letter, uint8_t g[8])
{
    static const struct { const char *all; int first; } k_part[] = {{k_hiragana, HIRAGANA}, {k_katakana, KATAKANA}, {k_kanji, KANJI}};
    static const struct { uint16_t letter; uint8_t g[8]; } k_own[] = {      /* (signs the games' own letters often lack) */
        {0xFF0F, {0x02, 0x06, 0x0C, 0x0C, 0x18, 0x30, 0x30, 0x60}}, {0xFF1A, {0, 0x18, 0x18, 0, 0x18, 0x18, 0, 0}}, {0xFF0D, {0, 0, 0, 0x3C, 0x3C, 0, 0, 0}}};
    if (letter >= 0xF080 && letter < 0xF100) letter -= 0xF000;            /* (mm6_words_read) */
    if (letter < 0x80) return 0;
    if (letter > 0xFF00 && letter < 0xFF5F && mm6_lang_ascii(letter - 0xFEE0, g)) return 1;
    if (letter == 0xA1 || letter == 0xBF) {             /* (the font's own are thinner than its letters) */
        static const uint8_t k[2][8] = {{0x18, 0x18, 0, 0x18, 0x18, 0x3C, 0x3C, 0x18}, {0x18, 0x18, 0, 0x18, 0x30, 0x66, 0x66, 0x3C}};
        memcpy(g, k[letter == 0xBF], 8);
        return 1;
    }
    if (letter < 0x100 && letter != 0xD7) {
        if (pal_glyph(letter) < 0 || !font_pal()) return 0;
        glyph_of(font_pal(), pal_glyph(letter), g);
        return 1;
    }
    if (!font()) return 0;
    for (size_t i = 0; i < sizeof k_own / sizeof *k_own; ++i) if (k_own[i].letter == letter) { memcpy(g, k_own[i].g, 8); return 1; }
    for (size_t i = 0; i < sizeof k_other / sizeof *k_other; ++i) if (k_other[i].letter == letter) { glyph(k_other[i].glyph, g); return 1; }
    for (int p = 0; p < 3; ++p) {
        int i = k_part[p].first, c;
        for (const char *s = k_part[p].all; (c = utf8(&s)) != 0; ++i) if (c == letter && i < GLYPHS) { glyph(i, g); return 1; }
    }
    return 0;
}
int mm6_lang_wide(int c, int there) { return there || c <= ' ' || c > 126 || !mm6_lang_spanish() ? c : c + 0xFEE0; }
void mm6_lang_mark(int mark, int above, uint8_t g[8])
{
    uint8_t m[8] = {0};
    if (font() && mark) glyph(mark == MM6_MARK_HALF ? G_HALF : G_VOICED, m);                         /* three lines high, at the top left */
    if (!above) { memcpy(g, m, 8); return; }
    memset(g, 0, 8);
    for (int y = 0; y < 3; ++y) g[y + 5] = (uint8_t)(m[y] >> 4);                                     /* over the kana's right half */
}
int mm6_lang_dots(const char **s, uint8_t g[8], uint8_t mark[8])
{
    int m;
    const int c = mm6_lang_next(s, &m);
    if (!mm6_lang_ascii(c, g) && !mm6_lang_glyph(c, g)) memset(g, 0, 8);
    mm6_lang_mark(m, 1, mark);
    return c;
}
int mm6_lang_letter(const char *s, int cell)
{
    int c, mark;
    while ((c = mm6_lang_next(&s, &mark)) != 0 && cell-- > 0) {}
    return c;
}
