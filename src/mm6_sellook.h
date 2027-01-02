/* [SL] Each stage-select page in its own game's look (user, 2026-12-20): MM1-MM5's and MM9's own stage select
 * screens, drawn from the player's ROM / files, over MM6's select, which keeps running underneath (its cursor
 * $04/$05, page change, the Proto Man / shop icon, the shop, MM9's version menu: mm6_select.c). Research:
 * tools/crossover/select/SELECT_MM{1,2,3,4,5,9}.md; design: tools/crossover/select/SELECT_LOOK.md.
 *
 * The user's rules: the title row reads MEGA MAN n in that game's font; each game's own cursor and its own
 * effect when a stage is chosen; MM1's hexagon (the cursor skips the empty top / bottom middle); the centre is
 * the game's own picture while Mega Man is chosen, the Proto Man / shop icon in its frame when SELECT turns it.
 *
 * mm6_sellook.c is the host: it uploads a look's picture when its page is drawn, gives MM6 its graphics back when
 * another page (MM6's, the room's) is drawn, and at each frame's end puts the look's sprites (and the page arrows)
 * into OAM and its colours into MM6's palette buffer, so MM6's fades ($48) darken the look. A look is a set of
 * functions in mm6_sellookN.c. */
#ifndef MM6_SELLOOK_H
#define MM6_SELLOOK_H
#include <stdint.h>

/* what the page shows: from mm6_select.c */
typedef struct {
    int page;                   /* 1-5, 9, 10, MM6_MM7_PAGE */
    uint16_t present;           /* bit c: a boss in cell c (0-8, row-major; 4 the centre) */
    uint16_t beaten;            /* bit c: beaten (its cell is empty, as each game shows it) */
    int open;                   /* the centre leads somewhere (a castle, Break Man): all eight beaten */
    int cleared;                /* ...and that is cleared */
    int tier;                   /* MM3: mm6_wily3_tier (1 Doc Robots, 2 Break Man, 3 the castle); MM5: mm6_wily5_reached */
    const char *name[9];        /* the remix's names per cell, first line ("" none; the second line is the look's: MAN ...) */
} SelState;

/* the look's picture */
typedef struct {
    uint8_t chr[0x2000];        /* the whole pattern memory as the screen has it */
    uint8_t nt[0x400];          /* nametable $2000 with its attributes */
    uint8_t pal[32];            /* BG then sprite colours (colour 0 of each is the backdrop) */
    uint8_t ctrl;               /* PPUCTRL bits 3-4: $08 sprites at $1000 (BG $0000), $10 BG at $1000 */
    uint8_t arrow_tile, arrow_attr;   /* two sprite tiles for the page arrows (the host draws them), their palette */
    uint8_t arrow_fg, arrow_shadow;   /* the arrow's colour (1-3) and its shadow's down-right (0 none) */
    uint8_t arrow_y;            /* the line the arrows begin on, the title's (0: line 16) */
    uint8_t mark_tile, mark_attr;   /* six sprite tiles for the version menu's marks (MM2's: a trophy, or its outline), their palette: 1 light, 2 gold, 3 dark */
    uint8_t black;              /* a BG tile all colour 0 (the remix's boxes, the version menus) */
    uint8_t dirty;              /* the look changed nt: the host uploads it again */
    uint8_t font[128];          /* ASCII -> BG tile (0 = none): the remix's text in the game's letters */
    uint8_t blank;              /* the BG tile behind letters */
    uint16_t word[0x3C0]; uint8_t mark[0x3C0];   /* Japanese letters over blanks (mm6_words.c) */
    int icon_x, icon_y;         /* the 32x32 of the centre cell, where mm6_select_paint paints (pixels) */
} SelPic;

/* a look (mm6_sellookN.c). build: the picture for that state (0 = can't: the page keeps MM6's frame). sprites:
 * this frame's sprites (4 bytes each, Y as in OAM), at most 60, for cursor cell `cell` (-1 none: the cursor hidden);
 * `t` counts frames from the page's draw; it may change `pal` (a copy of the picture's, each frame). choose: the
 * effect after A / START on `cell`, frame t from 0: returns 1 while it goes on, 0 when MM6 may go on (its own fade
 * follows); it may change the picture (pic, then the host uploads what changed) and pal. */
typedef struct {
    int (*build)(SelPic *p, const SelState *s);
    int (*sprites)(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, uint8_t *pal);
    int (*choose)(SelPic *p, const SelState *s, int cell, uint32_t t, uint8_t *oam, int *n, uint8_t *pal);
    uint8_t move_sfx, choose_sfx;   /* the game's own sounds (0 = MM6's) */
    uint16_t empty;                 /* cells the cursor passes over (MM1's hexagon: 1 and 7): it goes on, or back */
} SelLook;
extern const SelLook mm6_sellook1, mm6_sellook2, mm6_sellook3, mm6_sellook4, mm6_sellook5, mm6_sellook7, mm6_sellook9, mm6_sellook10;   /* [MM10] page 10 */

/* what a look remembers from frame to frame (one look at a time; its build starts it): in every save state, but not L's */
typedef struct {
    int32_t last;                   /* the cell lit last */
    uint32_t moved, from;           /* since when; when its flash or glint started */
    uint8_t lit, pad[3];            /* the cursor's blink phase */
} SelKeep;
extern SelKeep mm6_selkeep;

void mm6_sellook9_files(void);       /* reads its files now (online both players must have the same: mm6_net.c) */
void mm6_sellook10_files(void);

int mm6_sellook7_wall(uint8_t (*dot)[256]);                       /* [MM7] its picture's wall and frames, in its palette 0; for mm6_intro7.c too */
void mm6_sellook7_text(uint8_t (*dot)[256], int x, int y, const char *s);

/* helpers for the looks */
void mm6_sellook_text(SelPic *p, int row, int col, const char *s);            /* letters from p->font, at col */
void mm6_sellook_text_centred(SelPic *p, int row, int centre, const char *s);  /* centred on column `centre` */
int mm6_sellook_title(SelPic *p, int row, int centre, int page);               /* MEGA MAN n (0: a missing glyph) */

/* the host side (mm6_select.c, mm6_host.c) */
int mm6_sellook_draw(int page, const SelState *s, const uint8_t *mm6_nt, const uint8_t *mm6_pal);   /* 1: the look drew the page */
int mm6_sellook_up(void);                       /* a look's picture is on screen */
int mm6_sellook_page(void);                     /* ...of this page (0: none) */
void mm6_sellook_snapshot(void);                /* the select is built: MM6's graphics, kept for when a look leaves */
int mm6_sellook_choose(uint8_t press);          /* A / START on a playable cell: 1 = the look's effect plays first */
int mm6_sellook_input(uint8_t *press);          /* each select frame first: 1 = the look owns this frame's input
                                                   (the effect plays: *press = 0; it ended: *press = the press back) */
int mm6_sellook_icon_spot(int *x, int *y);      /* where the centre cell is on the look (0: no look up) */
int mm6_sellook_level(void);                    /* the fade level 0-4 the look shows (for the painted centre) */
/* the centre painted over the look (its sprites and palettes are used up): px[y * 32 + x] = an NES colour, 0xFF none; 0: nothing to paint.
 * MM1's page: who plays, standing (mm6_select.c). MM9's: Proto Man's and the helmetless Mega Man's own faces (MM10's: mm6_sellook10_paint) */
int mm6_sellook9_face(uint8_t px[32 * 32]);
int mm6_sellook10_who(uint8_t px[32 * 32]);     /* the other pages': MM10's face of who plays */
uint8_t mm6_sellook_black(void);                /* the look's all-backdrop tile */
uint8_t mm6_sellook_font(char c);               /* the look's letter (0: none / no look) */
int mm6_sellook_mute(uint8_t id);               /* mm6_music.c: MM6's select sounds, not heard under a look */
void mm6_sellook_menu(int top, int bottom, int arrow_x, int arrow_y);   /* mm6_select.c's version menu over the look: no sprites on lines
                                                   top..bottom, its pointer at arrow_x, arrow_y (-1 none); top < 0: no menu */
void mm6_sellook_menu_mark(int i, int x, int y, int done);   /* version i's mark (0, 1) beside its line, 16x16 at (x, y), until the menu closes */
void mm6_sellook_frame_end(void);               /* mm6_host.c */
void mm6_sellook_ready(void);                   /* the select opens (3F:F100) */
void mm6_sellook_register(void);
void mm6_sellook_enable(int on);
#endif
