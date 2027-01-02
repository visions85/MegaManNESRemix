#pragma once
#include "cyc_protoman_atlas.h"
#include <stdbool.h>
#include <stdint.h>
typedef struct {
    int16_t x,y;
    uint8_t pose,right,flipped,behind,active,weapon,charge,form,native_palette;
    uint8_t palette[8];
    uint8_t who;   /* [BASS] MM6_CHAR_BASS: pose is a frame of his set (mm6_bass.c); else 0 (was padding: old states hold 0) */
} Mm6ProtoBody;
#define MM6_BODY_ASIDE 4   /* a bit of native_palette: his sprites are not in the sprite list (mm6_view_ride), he is drawn beside it */
#define MM6_BODY_RIDE 5                        /* who: on Wave Man's jet ski (mm6_jetski5.c): pose is mm6_ski5_picture's */
/* active: 0 native, 1 complete Proto pose, 2 native adapter with Proto head. */
bool mm6_proto_set(int enabled,int mode,int start);
void mm6_proto_register(void);
void mm6_proto_power(void);
void mm6_proto_end(void);
int mm6_proto_dispatch(void);
int mm6_proto_enabled(void);
int mm6_proto_beam_color(int proto,int index,int value);
/* his charged shots, MM9's: made with the frame, shown with its picture; hides: MM6's own in this slot is not drawn (shown: in the picture) */
void mm6_proto_shots_build(void);
void mm6_proto_shots_latch(void);
int mm6_proto_shots(void);
void mm6_proto_shots_draw(uint32_t *out,int width,int origin);
int mm6_proto_shot_hides(int slot,int shown);
int mm6_proto_item_colors(uint8_t c[4]);        /* an item's row in the colours of who plays; 0: it is right as it is */
int mm6_proto_beaming(void);                   /* the player's picture is the teleport's: MM6's own, for everybody; 2: it has landed */
int mm6_proto_selected(void);
int mm6_proto_mega_only(void);   /* a mode that is Mega Man's alone (MM9's) */
int mm6_proto_swapping(void);
int mm6_proto_json(char *out,int capacity);
void mm6_proto_body(Mm6ProtoBody *body);
void mm6_proto_animation(int animation);
void mm6_proto_clone_animation(int from,int to);
const CycProtoAtlas *mm6_proto_atlas(void);
void mm6_view_enable(int enabled);
void mm6_view_power(void);
void mm6_view_register(void);
void mm6_view_coop(int enabled);
void mm6_view_no_flicker(int enabled);
void mm6_view_overlay_words(int on);       /* mm6_words.c: Japanese letters are on the screen */
void mm6_view_overlay_title(int on);       /* mm6_title.c: the version in the corner of the title */
int mm6_title_version_paint(uint32_t *out, int width, int height);   /* NULL: is it there? */
void mm6_view_overlay_tall(int on);        /* mm6_tall.c: a room higher than the picture: its background is drawn here */
void mm6_view_wide(int enabled,const char *aspect);
uint8_t mm6_view_chr(int address);                         /* a pattern byte as this frame's picture started with it */
void mm6_view_chr_changed(int from,int count);   /* [MM7] */
uint64_t mm6_view_behind(const Mm6ProtoBody *body);        /* where the stage puts him behind the scenery: 8 x 8 cells from x-32, y-32 */
void mm6_view_draw_character(uint32_t *out,int width,int origin,const Mm6ProtoBody *body,uint64_t behind);
void mm6_view_draw_adapter_head(uint32_t *out,int width,int origin,const Mm6ProtoBody *body);
int mm6_view_adapter_head_mask(const Mm6ProtoBody *body,int x,int y);
int mm6_view_panel_painting(void);
void mm6_view_ride(const Mm6ProtoBody *body,int from,int to);   /* he is drawn so in place of the OAM's bytes from-to (his own sprites are hidden) */
const uint8_t *mm6_ski5_picture(int pose);                 /* mm6_jetski5.c: 64 x 64, his place (32, 40); 1-7 his own colours, 8 + v the ski's; NULL: no such pose */
int mm6_controls_hurt(void);
enum {MM6_REARM_OUT,MM6_REARM_IN,MM6_REARM_NONE};
void mm6_controls_rearm(int what);    /* a teleporter that reloads the stage takes his weapon along: OUT he leaves (mm6_coop_warp calls it), IN the load now is its other end (before he arrives), NONE a stage loads */
int mm6_controls_rearm_due(void);     /* (two players) nonzero: weapons are to go back on, each with mm6_controls_rearm_put while his state is in RAM */
void mm6_controls_rearm_put(int seat);
int mm6_controls_buster_fire(void);   /* the X buster fires through 38:856A: 1 = MM6's buster runs */
int mm6_controls_buster_held(void);   /* the X buster is on (held or just let go) */
int mm6_controls_buster_out(void);    /* ...or one of its shots is out */
int mm6_controls_buster_tiles(uint8_t out[2048]);   /* sprite CHR $1000-$17FF as the plain buster has it */
void mm6_controls_refresh(void);
int mm6_controls_restore_palette(void);
int mm6_controls_restore_graphics(void);
int mm6_controls_read_graphics(uint8_t out[2048]);
unsigned mm6_controls_prg(unsigned bank,unsigned address);
int mm6_controls_cart(void);   /* the cartridge is there (not yet while the game powers on: mm6_controls_prg gives 255) */
int mm6_controls_palette_colors(int seat,int id,uint8_t out[8]);
int mm6_proto_sound(uint8_t id);   /* [PM] MM9 sound for MM6 request id: 1 = played, skip MM6's */
