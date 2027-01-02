/* Immutable character pixels replace only actor0's actual emitted OAM parts. */
#include "mm6_adapt.h"
#include "mm6_keep.h"
#include "mm6_jukebox.h"
#include "mm6_menu_wide.h"
#include "mm6_menu_theme.h"
#include "mm6_options.h"
#include "mm6_proto.h"
#include "mm6_bass.h"
#include "mm6_zero.h"
#include "mm6_turn.h"
#include "mm6_wpose.h"
#include "mm6_scene7.h"
#include "mm6_ending7.h"
#include "mm6_wpose7.h"
#include "mm6_char.h"
#include "cyc_ring.h"
#include "mm6_coop.h"
#include "mm6_enemies.h"
#include "mm6_sprites.h"
#include "mm6_tanks.h"
#include "mm6_shop.h"
#include "mm6_tall.h"
#include "mm6_world.h"
#include "mm6_wide.h"
#include "mm6_sides.h"
#include "mm6_wget.h"
#include "mm6_scene1.h"
#include "mm6_scene2.h"
#include "mm6_scene3.h"
#include "mm6_scene4.h"
#include "mm6_scene5.h"
#include "mm6_title2.h"
#include "mm6_ending2.h"
#include "mm6_hud.h"
#include "mm6_wheel.h"
#include "mm6_retry.h"
#include "mm6_menu.h"
#include "mm6_crossover.h"
#include "mm6_layer4.h"
#include "mm6_crossover9.h"
#include "mm6_intro9.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "cyc_video.h"
#include "mod_runtime.h"
#include "mm6_words.h"
#include "mod_function_hooks.h"
#include "mod_savestate.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
    char magic[4];uint8_t valid,owner,owners[64];Mm6ProtoBody body;
    uint8_t panels,native_scene;uint16_t camera;int32_t left[2];
    uint8_t tiles[2][30][33],palettes[2][30][33],present[2][30][33];
} ViewFrame;
static ViewFrame s_build,s_frame;
static int s_enabled,s_coop,s_no_flicker,s_wide,s_adapter_drawn,s_panel_drawing,s_capture_policy=-1;
static uint8_t s_put[64][5];        /* the sprite each place got from its owner, and 1 */
static uint64_t s_behind_build,s_behind;   /* the drawn character's: mm6_view_behind */
static uint8_t s_chr[0x2000];static int s_chr_ready,s_sent;
static int s_meters_first;           /* this pass draws the meters before the objects */
static int s_kept,s_kept_shown;     /* (for the audit: the console shows an older frame's sprites) */
static uint32_t s_bg[256*240];
int mm6x_ice10_paint(uint32_t *out,int width,int origin,int left,const uint32_t *bg);   /* mm6_crossover9.c: [MM10] Wily 2's ice box in its blue */
int mm6x_storm10_paint(uint32_t *out,int width,int origin,int left,uint8_t *opaque);   /* mm6_e10_commando.h: [MM10] Commando Man's sandstorm: over the stage, under the sprites */
static int s_iced;                                             /* ... is in this picture */
static uint8_t s_opaque[864*240],s_claimed[864*240],s_allowed[64][240];
static uint32_t s_panel[2][256*240];
static int s_origin;                                           /* this picture's native origin (the engine tells it a frame late); -1: ask the engine */
int mm6_view_panel_painting(void){return s_panel_drawing;}
static void panels_build(void){
    int left[2],lo,hi;
    if(!mm6_coop_view_rects(left) || cyc_mod_peek(0x51)>=16)return;
    s_build.panels=1;s_build.camera=(uint16_t)((cyc_mod_peek(0x57)<<8)|cyc_mod_peek(0x56));
    s_build.native_scene=(uint8_t)(mm6_coop_scene_drawn() || !mm6_world_bounds(&lo,&hi));
    for(int seat=0;seat<2;seat++){
        s_build.left[seat]=left[seat];if(s_build.native_scene)continue;
        for(int y=0;y<30;y++)for(int x=0;x<33;x++){
            int wx=(left[seat]&~7)+x*8;Mm6WorldTile tile;
            if(wx<lo || wx>=hi || !mm6_world_tile(wx,y*8,&tile))continue;
            s_build.tiles[seat][y][x]=tile.tile;s_build.palettes[seat][y][x]=tile.palette;s_build.present[seat][y][x]=1;
        }
    }
}
static int begin(uint16_t address) {
    (void)address;if(cyc_mod_isolated())return 0;
    memset(&s_build,0,sizeof s_build);memset(s_build.owners,255,sizeof s_build.owners);s_build.owner=255;memset(s_put,0,sizeof s_put);s_behind_build=0;s_kept=0;s_meters_first=!(cyc_mod_peek(0xF3)&1);
    mm6_coop_build();mm6_bass_build();mm6_proto_shots_build();mm6_adapt_build();
    panels_build();mm6_wheel_made((cyc_mod_peek(0x57)<<8)|cyc_mod_peek(0x56));
    if(mm6_proto_swapping()){mm6_proto_body(&s_build.body);s_build.valid=1;}
    return 0;
}
static int actor(uint16_t address) {
    (void)address;if(cyc_mod_isolated())return 0;
    CycModRegs r;cyc_mod_regs(&r);s_build.owner=r.x;
    if(!r.x){mm6_proto_body(&s_build.body);s_build.valid=1;}
    return 0;
}
static void put(int slot){
    s_build.owners[slot]=s_build.owner;s_put[slot][4]=1;
    for(int k=0;k<4;k++)s_put[slot][k]=cyc_mod_peek((uint16_t)(0x200+slot*4+k));
}
static int part(uint16_t address) {
    if(address==0xe387 && mm6_enemies_part_out())return 0;   /* its sprite is taken back: the place is the next one's */
    if(cyc_mod_isolated()){mm6_sprites_part();return 0;}
    CycModRegs r;cyc_mod_regs(&r);put(((r.x+252)&255)/4);
    return 0;
}
void mm6_view_ride(const Mm6ProtoBody *b,int from,int to){
    if(cyc_mod_isolated())return;
    const uint8_t owner=s_build.owner;s_build.body=*b;s_build.body.native_palette|=MM6_BODY_ASIDE;s_build.valid=1;s_build.owner=0;
    for(int at=from;at<to;at+=4)put(at/4);
    s_build.owner=owner;
}
static int aside(const Mm6ProtoBody *b){return b->who==MM6_BODY_RIDE || b->native_palette&MM6_BODY_ASIDE;}
/* a weapon-get demo moves the sprites after the pass (mm6_wget.c): they stay their owners' */
void mm6_view_part_moved(int slot){if(s_put[slot][4]){s_put[slot][0]=cyc_mod_peek((uint16_t)(0x200+slot*4));s_put[slot][3]=cyc_mod_peek((uint16_t)(0x203+slot*4));}}
/* The mod changes the OAM after MM6's pass as well: a place that has another sprite by now (a boss's flames, over an object's
 * that had no room) is not its owner's. */
static void taken(void){
    for(int i=0;i<64;i++){
        const int at=0x200+i*4;
        if(s_put[i][4] && s_build.owners[i]<=22 && cyc_mod_peek((uint16_t)at)<239 && (cyc_mod_peek((uint16_t)at)!=s_put[i][0] || cyc_mod_peek((uint16_t)(at+3))!=s_put[i][3]))s_build.owners[i]=255;
    }
}
/* The tiles this frame's picture starts with: after the NMI's uploads, before the game's next step, which already writes the
 * next frame's (a blinking item). 3E:C0A9: the NMI's end. A slow frame's NMI comes there too, in the middle of that step and
 * without new sprites: the last ones stay, and so do their tiles. */
static int tiles(uint16_t address){
    (void)address;if(cyc_mod_isolated() || (s_chr_ready && !s_sent))return 0;
    s_sent=0;for(int i=0;i<0x2000;i++)s_chr[i]=cyc_render_chr((uint16_t)i);
    s_chr_ready=1;return 0;
}
uint8_t mm6_view_chr(int address){return s_chr_ready?s_chr[address&0x1FFF]:cyc_render_chr((uint16_t)address);}
/* [MM7] tiles changed after that, for the sprites already on the screen (mm6_weapons.c on_frame) */
void mm6_view_chr_changed(int from,int count){if(s_chr_ready)for(int i=from;i<from+count && i<0x2000;i++)s_chr[i]=cyc_render_chr((uint16_t)i);}
uint64_t mm6_view_behind(const Mm6ProtoBody *b){
    uint64_t cells=0;
    for(int i=0;i<64;i++)if(mm6x_sprite_rule(0,b->x-32+(i&7)*8,b->y-32+(i>>3)*8)==MM6X_SPRITE_BEHIND)cells|=(uint64_t)1<<i;
    return cells;
}
/* The meters' sprites. MM6 writes them after the objects in every second frame (odd $F3): with no room left it leaves them out, or
 * goes on at the OAM's start, over an object's. So such a place is nobody's, and the pictures made from the list, which have
 * room, show the pieces that are missing as the frame before had them. (Not in savestates: whole again two frames later.) */
typedef struct {int count;uint8_t piece[32][4];} Meters;
static Meters s_meters,s_missing;
static void meters_latch(void){
    Meters now={0};const int room=cyc_mod_peek(0x2FC)==0xF0;   /* the last place still as 3F:E26D left it: all pieces had one */
    for(int i=0;i<64;i++){
        uint8_t o[4];for(int k=0;k<4;k++)o[k]=cyc_mod_peek((uint16_t)(0x200+i*4+k));
        if(o[0]>=239)continue;
        if(mm6_hud_edge(o,512)<0)continue;
        s_build.owners[i]=255;if(now.count<32)memcpy(now.piece[now.count++],o,4);
    }
    s_missing.count=0;
    if(!s_kept && (s_meters_first || room)){s_meters=now;return;}
    for(int i=0;i<s_meters.count;i++){
        int there=0;for(int k=0;k<now.count;k++)there|=now.piece[k][0]==s_meters.piece[i][0] && now.piece[k][3]==s_meters.piece[i][3];
        if(!there)memcpy(s_missing.piece[s_missing.count++],s_meters.piece[i],4);
    }
}
static int dma(uint16_t address) {(void)address;if(!cyc_mod_isolated()){s_sent=1;taken();meters_latch();s_frame=s_build;s_behind=s_behind_build;s_kept_shown=s_kept;mm6_bass_latch();mm6_proto_shots_latch();mm6_zero_plat_latch();mm6_adapt_latch();mm6_coop_latch();mm6_sprites_latch();mm6_hud_latch();mm6_wheel_latch();}return 0;}
static int hud(uint16_t address){(void)address;if(!cyc_mod_isolated())mm6_hud_capture();return 0;}
static int complete(uint16_t address){
    if(cyc_mod_isolated())return 0;
    int turn,below;if(mm6_sprites_capture() || (mm6_en9x_turning(&turn,&below)>=0 && turn)){mm6_proto_body(&s_build.body);s_build.valid=1;}
    if(s_build.valid)s_behind_build=mm6_view_behind(&s_build.body);
    /* MM6 writes a sprite before it knows that it is past the screen's side, and the next takes its place: the last one's stays
     * there, at the other side. It is its object's (which the list has where it is). */
    const int left=cyc_mod_peek(0x8C)/4;
    if(address==0xe27a && s_build.owner<=22 && s_build.owners[left]==255 && cyc_mod_peek((uint16_t)(0x200+left*4))<239)put(left);
    /* MM6 takes a first object that draws nothing for a full OAM (E269) and ends the pass: the last frame's sprites stay, all
     * of them, and so do their owners (else they were drawn again beside the list, as nobody's). */
    if(address==0xe283){
        int written=0;for(int i=0;i<64;i++)written|=s_build.owners[i]!=255;
        if(!written){
            memcpy(s_build.owners,s_frame.owners,sizeof s_build.owners);s_kept=1;
            const uint8_t *sent=cyc_render_oam();int tried=0;for(int k=0;k<4;k++)tried|=sent[k]!=cyc_mod_peek((uint16_t)(0x200+k));
            if(s_build.owner<=22 && tried)put(0);              /* (but for the first, where that object's was tried: see above) */
            if(!s_build.valid){s_build.body=s_frame.body;s_build.valid=s_frame.valid;s_behind_build=s_behind;}
        }
    }
    return 0;
}
static int animation(uint16_t address) {
    (void)address;if(cyc_mod_isolated())return 0;
    CycModRegs r;cyc_mod_regs(&r);if(!r.x)mm6_proto_animation(r.y);return 0;
}
/* [BASS] MM10's colours 2 and 3 are the weapon's light and dark (Mega Man's blues) */
static uint32_t bass_color(int index,const Mm6ProtoBody *b) {
    if(b->palette[1]==15 && b->palette[2]==15 && b->palette[3]==15)return 0xff000000u;
    if(b->weapon==0x38)return index==2?0xff7b00f7u:mm6_bass_color(index);   /* Treble Boost (weapon 17) */
    const int lit=index==1 && (b->palette[1]&63)!=15;   /* (a weapon that is charged lights up his outline first: Wild Coil, F9 report 082619) */
    return b->weapon && (lit || index==2 || index==3)?cyc_render_color_value(b->palette[index]):mm6_bass_color(index);
}
/* [MM9] an octopus' ink (mm6_gimmicks9x.h: ink) is on him: grey outline, all else black. His own art does not ask the palette for most colours. */
static int inked(const Mm6ProtoBody *b){return b->palette[1]==0 && b->palette[2]==15 && b->palette[3]==15;}
/* [MM9] wet concrete is on him (mm6_wpose.h): MM9's colour set 15 for every picture: outline, white of the eye, black in it, the rest one grey */
static uint32_t stone_color(int index,const Mm6ProtoBody *b) {
    int c=index==1?MM6_STONE_LINE:index==5?15:index==6?0x30:MM6_STONE;
    if(b->who==0 || b->who==MM6_BODY_ADAPT){
        const uint32_t v=b->who?mm6_adapt_color(index):mm6_proto_atlas()->colors[index-1];
        const unsigned red=(v>>16)&255,green=(v>>8)&255,blue=v&255;
        c=red<32 && green<32 && blue<32?MM6_STONE_LINE:red>224 && green>224 && blue>224?0x30:MM6_STONE;
    }
    return cyc_render_color_value((uint8_t)c);
}
/* [MM7] he is in ice, or on fire (mm6_b7_freeze.h): that is all there is of him, in its three colours: what is dark, light, and the rest of him */
static uint32_t seized_color(int index,const Mm6ProtoBody *b) {
    int c=index==1?1:index==6 || index==7?2:index<4?index:1;
    if(b->who==0 || b->who==MM6_BODY_ADAPT || b->who==MM6_CHAR_BASS || b->who==MM6_BODY_ZERO){
        const uint32_t v=b->who==MM6_BODY_ZERO?mm6_zero_color(index,NULL):b->who==0?mm6_proto_atlas()->colors[index-1]:b->who==MM6_CHAR_BASS?mm6_bass_color(index):mm6_adapt_color(index);
        const unsigned light=(3*((v>>16)&255)+6*((v>>8)&255)+(v&255))/10;
        c=light<40?1:light>160?2:3;
    }
    return cyc_render_color_value(b->palette[c]&63);
}
static uint32_t plain_color(int index,const Mm6ProtoBody *b) {
    if(b->who==MM6_BODY_TURN){Mm6ProtoBody as=*b;as.who=(uint8_t)mm6_turn_colors(b->pose,&index);return plain_color(index,&as);}
    if(b->palette[1]==MM6_STONE_LINE && b->palette[2]==MM6_STONE && b->palette[3]==MM6_STONE)return stone_color(index,b);
    if(b->palette[1]&b->palette[2]&b->palette[3]&MM6_SEIZED)return seized_color(index,b);
    if(b->who==MM6_BODY_ADAPT)return inked(b) || (b->palette[1]==15 && b->palette[2]==15 && b->palette[3]==15)?cyc_render_color_value(15):mm6_adapt_color(index);
    const int own=b->who==MM6_BODY_HAIR || b->who==MM6_BODY_POSE;   /* in MM6's colours, live */
    if(!own && inked(b))return cyc_render_color_value(index==1?0:15);
    if(b->who==MM6_BODY_ZERO)return mm6_zero_color(index,b);
    if(b->who==MM6_CHAR_BASS)return bass_color(index,b);
    if(own)return cyc_render_color_value(index==MM6_HAIR_BLUE?(b->palette[1]==15?b->palette[3]==15?15:0x11:b->palette[1]):index==6?0x30:index==7?b->palette[7]:b->palette[index<4?index:1]);   /* [HAIR] MM6's colours */
    const CycProtoAtlas *atlas=mm6_proto_atlas();uint32_t c=atlas->colors[index-1];
    unsigned red=(c>>16)&255,green=(c>>8)&255,blue=c&255;
    if(!(b->native_palette&1) && !b->weapon && b->charge>=0x24 && mm6_proto_selected()) {
        /* [PM] charged: his own colours, flashing light every other 2 frames (MM6's charge palette is
         * Mega Man's blue) */
        if((cyc_ring_frame&2) && red+green+blue>96)c=0xff000000u|((red+255)/2)<<16|((green+255)/2)<<8|((blue+255)/2);
    }
    else if((b->native_palette&1) || b->weapon || b->charge>=0x24) {
        if(!red && !green && !blue)c=cyc_render_color_value(b->palette[1]);
        else if(red==green && green==blue && red>32 && red<240)c=cyc_render_color_value(b->palette[2]);
        else if(red>64 && red>green+blue)c=cyc_render_color_value(b->palette[3]);
    }
    if(b->palette[1]==15 && b->palette[2]==15 && b->palette[3]==15)c=0xff000000u;
    return c;
}
static uint32_t color(int index,const Mm6ProtoBody *b) {                  /* the screen's fades dim him too */
    if(b->who==MM6_BODY_RIDE){
        if(index>8)return cyc_render_color(16+3*4+index-8);                /* the ski: the console's row, faded already */
        Mm6ProtoBody rider=*b;rider.who=(b->pose&0xE0)==0xA0?MM6_BODY_ZERO:b->pose&128?MM6_CHAR_BASS:0;return color(index,&rider);
    }
    if(b->who==MM6_BODY_POSE7){Mm6ProtoBody he=*b;he.who=(uint8_t)mm6_wpose7_who(b->pose);return color(index,&he);}
    const int shade=cyc_mod_peek(0x48);
    return shade?mm6_menu_shaded(plain_color(index,b),0,shade):plain_color(index,b);
}
static void body(uint32_t *out,int W,int origin,const Mm6ProtoBody *b,uint64_t behind) {
    const uint8_t *pixels;int w,h,stride,ox,top;
    if(b->who==MM6_BODY_ZERO){Mm6ZeroPic p;if(!mm6_zero_picture(b->pose,&p))return;pixels=p.px;w=stride=p.w;h=p.h;ox=-p.x;top=10+p.y;}   /* (his feet on MM6's floor) */
    else if(b->who==MM6_BODY_RIDE){pixels=mm6_ski5_picture(b->pose);if(!pixels)return;w=h=stride=64;ox=32;top=-40;}
    else if(b->who==MM6_BODY_TURN){pixels=mm6_turn_picture(b->pose);if(!pixels)return;w=h=stride=MM6_BASS_W;ox=MM6_BASS_OX;top=-1-MM6_BASS_OY;}   /* (from the object's place, as its own sprites) */
    else if(b->who==MM6_CHAR_BASS || b->who==MM6_BODY_HAIR || b->who==MM6_BODY_ADAPT || b->who==MM6_BODY_POSE || b->who==MM6_BODY_POSE7){pixels=b->who==MM6_BODY_POSE7?mm6_wpose7_picture(b->pose):b->who==MM6_BODY_POSE?mm6_wpose_picture(b->pose):b->who==MM6_BODY_ADAPT?mm6_adapt_picture(b->pose):b->who==MM6_CHAR_BASS?mm6_bass_picture(b->pose):mm6_hair_picture(b->pose);if(!pixels)return;w=h=stride=MM6_BASS_W;ox=MM6_BASS_OX;top=9-MM6_BASS_OY;}   /* (his feet on MM6's floor) */
    else{
        const CycProtoAtlas *atlas=mm6_proto_atlas();if(!atlas || b->pose>=CYC_PROTO_POSE_COUNT)return;
        const CycProtoPose *p=&atlas->poses[b->pose];pixels=p->pixels;w=p->width;h=p->height;stride=32;ox=p->origin_x;top=p->top_y;
    }
    for(int y=0;y<h;y++)for(int x=0;x<w;x++) {
        int index=pixels[y*stride+x];if(!index)continue;
        int dx=x-ox,dy=y+top;
        int px=b->x+(b->right?-dx-1:dx),py=b->y+(b->flipped?-dy:dy+1);
        if(origin+px<0 || origin+px>=W || py<0 || py>=240 || !(cyc_render_line_mask(py)&16) ||
            (!s_panel_drawing && origin+px<8 && !(cyc_render_line_mask(py)&4)))continue;
        int at=py*W+origin+px;if(s_claimed[at])continue;s_claimed[at]=1;
        const int cell=((px-b->x+32)>>3)|((py-b->y+32)>>3)*8,in=px>=b->x-32 && px<b->x+32 && py>=b->y-32 && py<b->y+32;
        if(!s_opaque[at] || !(b->behind || (in && (behind>>cell&1)) || (!cyc_mod_peek(0x58) && mm6x9_front(mm6_sprites_camera((cyc_mod_peek(0x57)<<8)|cyc_mod_peek(0x56))+px-4,py-4))))out[at]=color(index,b);
    }
    if(b->native_palette&MM6_BODY_SWIRL){                                 /* [WPOSE] Top Spin's lines, behind him */
        Mm6ProtoBody lines=*b;lines.who=MM6_BODY_POSE;lines.pose=MM6_WPOSE_SWIRL;lines.native_palette=0;
        if(!b->who && b->pose==CYC_PROTO_JUMP_GUARD)lines.y-=b->flipped?-8:8;   /* (moved for that picture: mm6_proto.c) */
        body(out,W,origin,&lines,behind);
    }
}
void mm6_view_dot(uint32_t *out,int W,int origin,int x,int y,uint32_t c){   /* [BASS] */
    if(origin+x<0 || origin+x>=W || y<0 || y>=240 || !(cyc_render_line_mask(y)&16))return;
    int at=y*W+origin+x;if(s_claimed[at])return;s_claimed[at]=1;out[at]=c;
}
void mm6_view_draw_character(uint32_t *out,int width,int origin,const Mm6ProtoBody *b,uint64_t behind){body(out,width,origin,b,b==&s_frame.body?s_behind:behind);}
int mm6_view_adapter_head_mask(const Mm6ProtoBody *b,int x,int y) {
    if(b->active!=2)return 0;
    int dx=x-b->x,dy=b->flipped?b->y-y:y-b->y-1;
    if(b->right)dx=-dx-1;
    return dx>=-8 && dx<=8 && dy>=-13 && dy<=-1;
}
void mm6_view_draw_adapter_head(uint32_t *out,int W,int origin,const Mm6ProtoBody *b) {
    const CycProtoAtlas *atlas=mm6_proto_atlas();if(!atlas || b->active!=2)return;
    const CycProtoPose *p=&atlas->poses[CYC_PROTO_IDLE0];
    /* The credited idle's helmet, visor and scarf share the native adapter's
     * body anchor. Its lower body is deliberately excluded. Wings, shoulder
     * armor, punches, exhaust and their animation remain native packets. */
    for(int y=8;y<20;y++)for(int x=0;x<p->width;x++) {
        int index=p->pixels[y*32+x];if(!index)continue;
        int dx=x-p->origin_x,dy=y+p->top_y;
        int px=origin+b->x+(b->right?-dx-1:dx),py=b->y+(b->flipped?-dy:dy+1);
        if(px<0 || px>=W || py<0 || py>=240 || !(cyc_render_line_mask(py)&16) ||
            (!s_panel_drawing && px<8 && !(cyc_render_line_mask(py)&4)))continue;
        int at=py*W+px;if(s_claimed[at])continue;s_claimed[at]=1;
        if(!b->behind || !s_opaque[at])out[at]=color(index,b);
    }
}
static int s_beam;                                             /* [COOP] a beam of the stage's start is drawn: whose, 1 Mega Man's, 2 Proto Man's */
static int s_away;                                             /* no player in the picture: it has no list of sprites */
/* slot -1: a meter's piece that is not in the OAM; -2: a screen's own (screen_pieces) */
static void sprite_at(uint32_t *out,int W,int origin,int slot,const uint8_t *o) {
    const int owner=slot==-2?256:slot<0?255:s_frame.owners[slot];
    if(slot>=0 && mm6_proto_shot_hides(owner,1))return;                   /* (MM9's is drawn) */
    int edge=owner==255?mm6_hud_edge(o,W):-1,left=edge<0?origin+o[3]:edge;   /* the meters: where METER POSITION has them */
    int adapter=owner==0 && s_frame.body.active==2;
    if(adapter && !s_adapter_drawn){mm6_view_draw_adapter_head(out,W,origin,&s_frame.body);s_adapter_drawn=1;}
    int top=o[0]+1,height=cyc_render_line_sprite16(top<240?top:239)?16:8;
    uint8_t hues[64];const int extra=height==8 && ((slot>=0 && mm6_sprites_own(owner,o,hues)) || ((owner==255 || (slot>=0 && (s_away || (owner>0 && owner<8)))) && mm6_sprites_item(owner,o,hues)));   /* (its own colours: mm6_sprites_extra) */
    for(int y=0;y<height;y++) {
            int py=top+y;if(py>=240 || (!s_no_flicker && slot>=0 && !s_allowed[slot][py]) || !(cyc_render_line_mask(py)&16))continue;
        int row=(o[2]&128)?height-y-1:y;
        uint16_t a=height==16?(uint16_t)((o[1]&1)*4096+((o[1]&254)+row/8)*16+row%8):
            (uint16_t)(cyc_render_line_sprite_table(py)+o[1]*16+row);
        const uint8_t *own=height==8?mm6_bass_shot_tile(owner,o[1]):NULL;
        if(own && !s_no_flicker && slot>=0 && (y==0 || y==7) && !s_allowed[slot][y?py-1:py+1<240?py+1:py])continue;   /* (its first and last line, which MM6's has empty, go with their neighbours: else a hidden shot leaves a dash) */
        int lo=own?own[row]:mm6_view_chr(a),hi=own?own[row+8]:mm6_view_chr(a+8);
        for(int x=0;x<8;x++) {
            int px=o[3]+x,at_x=left+x,bit=(o[2]&64)?x:7-x,v=extra?hues[y*8+x]:((lo>>bit)&1)|(((hi>>bit)&1)<<1);
            if(!v || at_x<0 || at_x>=W || (!s_panel_drawing && at_x<8 && !(cyc_render_line_mask(py)&4)))continue;
            if(adapter && mm6_view_adapter_head_mask(&s_frame.body,px,py))continue;
            int at=py*W+at_x;if(s_claimed[at])continue;s_claimed[at]=1;
            if(!(o[2]&32) || !s_opaque[at]){
                int palette=o[2]&3;
                if(extra){const int c=(v&63)-(int)cyc_mod_peek(0x48);out[at]=cyc_render_color_value(c<0?15:c&63);continue;}
                if(s_beam && owner==0 && !palette){out[at]=cyc_render_color_value((uint8_t)mm6_proto_beam_color(s_beam-1,v,cyc_render_palette(16+v)));continue;}
                if(s_coop && s_frame.valid && owner<8 && palette<2){
                    int c=owner==0 && !palette?mm6_proto_beam_color(mm6_proto_beaming() && mm6_proto_selected(),v,s_frame.body.palette[v]):s_frame.body.palette[palette*4+v];
                    c-=(int)cyc_mod_peek(0x48);
                    out[at]=cyc_render_color_value(c<0?15:c&63);
                }else out[at]=cyc_render_color(16+palette*4+v);
            }
        }
    }
}
static void sprite(uint32_t *out,int W,int origin,int slot,const uint8_t *oam){sprite_at(out,W,origin,slot,oam+slot*4);}
static void panel_scene(uint32_t *out,int seat){
    int left=s_frame.left[seat],phase=left&7;
    memset(s_opaque,0,256*240);memset(s_claimed,0,256*240);s_panel_drawing=1;
    const uint8_t *opaque=cyc_frame_bg_opaque();const int stars=s_frame.native_scene?0:mm6x4_layer_gemini();
    for(int y=0;y<240;y++)for(int x=0;x<256;x++){
        uint8_t tile,pal;
        if(stars && left<MM6X_GEMINI_SKY*256 && cyc_render_line_scroll_y(y)>=240 && mm6x_gemini_sky(stars,(left>>2)+x,y,&tile,&pal)){   /* (Gemini's sky: each half from where it is) */
            const int a=cyc_render_line_bg_table(y)+tile*16+(y&7),b=7-(((left>>2)+x)&7),v=(cyc_render_line_mask(y)&8)?((cyc_render_chr((uint16_t)a)>>b)&1)|(((cyc_render_chr((uint16_t)(a+8))>>b)&1)<<1):0;
            out[y*256+x]=cyc_render_color(v?pal*4+v:0);s_opaque[y*256+x]=(uint8_t)(v!=0);continue;
        }
        int at=y*256+x,value=0,sy=cyc_render_line_scroll_y(y)%240,cell=(phase+x)/8,bit=7-((phase+x)&7);
        if(s_frame.native_scene){out[at]=s_bg[at];s_opaque[at]=opaque[at];continue;}
        if(s_frame.present[seat][sy/8][cell] && (cyc_render_line_mask(y)&8)){
            const int tile=s_frame.tiles[seat][sy/8][cell];
            value=((mm6_world_byte(left+x,y,tile,sy&7)>>bit)&1)|(((mm6_world_byte(left+x,y,tile,8+(sy&7))>>bit)&1)<<1);
        }
        out[at]=mm6_world_color(left+x,value?s_frame.palettes[seat][sy/8][cell]*4+value:0);s_opaque[at]=(uint8_t)(value!=0);
    }
    s_iced=mm6x_ice10_paint(out,256,0,left,NULL);
    if(!s_frame.native_scene)mm6x_storm10_paint(out,256,s_frame.camera-left,left,s_opaque);
    int origin=s_frame.camera-left,replace=s_enabled && s_frame.valid && s_frame.body.active==1;
    if(replace && aside(&s_frame.body))body(out,256,origin,&s_frame.body,s_behind);
    /* sprites the mod put in beside MM6's objects (Mega Man on the jet ski, issue 74), in the console's order: see render_view */
    const uint8_t *oam=cyc_render_oam();uint8_t counts[240]={0},late[64]={0};int last=-1;memset(s_allowed,0,sizeof s_allowed);
    for(int slot=0;slot<64;slot++) {
        int top=oam[slot*4]+1,height=cyc_render_line_sprite16(top<240?top:239)?16:8;
        for(int y=top;y<top+height && y<240;y++)s_allowed[slot][y]=counts[y]++<8;
        if(s_frame.owners[slot]!=255 && top<240)last=slot;
    }
    for(int slot=0;slot<64;slot++)if(s_frame.owners[slot]==255 && oam[slot*4]<239 && mm6_hud_edge(oam+slot*4,512)<0 && !mm6_hud_native_part(oam+slot*4)){
        late[slot]=last>=0 && slot>last;if(!late[slot])sprite(out,256,origin,slot,oam);
    }
    const int turned=mm6_sprites_draw(out,256,origin,&s_frame.body,replace,s_opaque,s_claimed,!s_no_flicker,NULL,0);
    for(int slot=0;slot<64;slot++)if(late[slot])sprite(out,256,origin,slot,oam);
    if(turned)body(out,256,origin,&s_frame.body,s_behind);
    mm6_coop_draw(out,256,origin,s_opaque,s_claimed);mm6_hud_draw(out,256,240,seat);mm6_wheel_paint(out,256,origin,seat);s_panel_drawing=0;
}
static int s_paneled;                                          /* the picture is the two players' halves: each has its own wheel */
static int panels(uint32_t *out,int width,int height){
    int mode=mm6_coop_view_mode();if(!mode || !s_frame.panels || width<256 || height!=240)return 0;
    s_paneled=1;mm6_world_colors();
    if(mode==1){
        panel_scene(s_panel[0],0);panel_scene(s_panel[1],1);int half=width/2;
        for(int y=0;y<240;y++)for(int x=0;x<width;x++){
            int seat=x>=half,local=x-(seat?half:0),span=seat?width-half:half;
            out[y*width+x]=s_panel[seat][y*256+local*256/span];
        }
    }else{
        int seat=mode==3;panel_scene(s_panel[seat],seat);
        for(int y=0;y<240;y++)for(int x=0;x<width;x++)out[y*width+x]=s_panel[seat][y*256+x*256/width];
    }
    cyc_render_set_native_origin(0);return 1;
}
int mm6_skip_visible(void);                                  /* mm6_skip.c: the hold-A-to-skip icon */
void mm6_skip_draw(uint32_t *out,int width,int height,int origin);
int mm6_select_paint(uint32_t *out,int width,int origin);      /* mm6_select.c: [MM9] the portraits in their own colours; NULL: any on screen? */
int mm6_select_whole(void);                                    /* mm6_select.c: [MG] ... and they fill the sides too */
int mm6_scene9_paint(uint32_t *out,int width,int origin);      /* mm6_scene9.c: [MM9] the castle map and the ending; NULL: any on screen? */
int mm6_end9_paint(uint32_t *out,int width,int origin);        /* mm6_end9.c: [E9] Endless Attack's screen count; NULL: on screen? */
int mm6_wget_bass_paint(uint32_t *out,int width,int origin);  /* mm6_wget_bass.c: [BASS] his picture on a weapon-get screen; NULL: on screen? */
int mm6_megal_paint(uint32_t *out,int width,int origin);      /* mm6_megal.c: [MG] the card between a run's stages; NULL: on screen? */
int mm6_remix_paint(uint32_t *out,int width,int origin);      /* mm6_remix.c: [INTRO] the remix's intro; NULL: on screen? */
int mm6_scene9_plain(uint32_t *to);                            /* mm6_scene9.c: [WIDE] MM9's and MM10's scenes without their figures */
static int s_whole;                                            /* [WIDE] this picture has its sides already */
static int s_overlay;                                          /* bit 0 the skip icon, bit 1 the MM9 select page, bit 2 MM9's scenes, bit 3 Endless's count */
static int render_view(uint32_t *out,int W,int H,int native_x0,const uint32_t *native,void *ctx);
/* [WIDE] What is beside a screen of 256 px. painted: the remix drew it, not the PPU (-1: the PPU's, in the menu's own colours). */
static int view_scene(void){return mm6_scene1_active() || mm6_scene2_active() || mm6_scene3_active() || mm6_scene4_active() || mm6_scene5_active() || mm6_title2_active() || mm6_ending2_active();}
static void sides(uint32_t *out,int W,int origin,const uint32_t *native,int painted){
    static uint32_t plain[256*240];int kind=MM6_SIDES_PAGE;
    if(painted>0 && mm6_ending7_wide(out,W,origin))return;                  /* [MM7] its ending draws any width itself */
    if(painted>0 && mm6_scene9_plain(plain))kind=MM6_SIDES_SCENE;
    else if(painted)for(int y=0;y<240;y++)memcpy(plain+y*256,out+y*W+origin,256*sizeof *out);
    else{if(!cyc_render_background(plain)){if(!native)return;memcpy(plain,native,sizeof plain);}if(view_scene())kind=MM6_SIDES_SCENE;}
    mm6_sides_paint(out,W,origin,plain,kind,painted<=0,NULL);
    uint32_t white;                                                        /* [MM7] lightning over its castle: beside it too (the picture is lines 8 to 231) */
    if(painted>0 && mm6_scene7_lit(&white))for(int y=8;y<232;y++)for(int x=0;x<W;x++)if((x<origin || x>=origin+256) && out[y*W+x]==0xFF000000u)out[y*W+x]=white;
}
/* The compositor: the view's picture, then the skip icon on top (painting the native picture itself
 * when the view leaves this frame to it). */
static int render(uint32_t *out,int W,int H,int native_x0,const uint32_t *native,void *ctx) {
    /* the drawn character's colours: the PPU's, sent with the sprites (his body was taken before the game's last change). For the
     * picture only: the frame is in the savestates. */
    const Mm6ProtoBody taken=s_frame.body;
    if(!s_coop && !cyc_mod_peek(0x48))for(int i=0;i<8;i++)s_frame.body.palette[i]=(uint8_t)(cyc_render_palette(16+i)|(s_frame.body.palette[i]&MM6_SEIZED));
    s_whole=0;s_paneled=0;s_origin=-1;s_iced=0;int r=render_view(out,W,H,native_x0,native,ctx);
    s_frame.body=taken;
    int portraits=(s_overlay&2) && H==240 && mm6_select_paint(NULL,0,0);
    int scene=(s_overlay&4) && H==240 && mm6_scene9_paint(NULL,0,0);
    int count=(s_overlay&8) && H==240 && mm6_end9_paint(NULL,0,0);
    int menu=H==240 && mm6_bass_menu_paint(NULL,0,0),armor=H==240 && mm6_adapt_menu_paint(NULL,0,0);
    int wide=H==240 && W>256 && mm6_menu_wide_paint(NULL,0,0);        /* [WIDE] the pause menu over the whole picture */
    int juke=H==240 && W>256 && mm6_jukebox_wide_paint(NULL,0,0);     /* [WIDE] and the jukebox */
    int theme=H==240 && mm6_menu_theme_showing(),options=H==240 && mm6_options_paint(NULL,0,0);   /* [THEME] */
    int won=(s_overlay&16) && H==240 && mm6_wget_bass_paint(NULL,0,0);
    int intro=(s_overlay&32) && H==240 && mm6_remix_paint(NULL,0,0);
    int words=(s_overlay&512) && H==240 && !s_paneled && !scene && !intro && mm6_words_paint(NULL,0,0);   /* Japanese letters on the console's screens */
    int megal=(s_overlay&64) && H==240 && mm6_megal_paint(NULL,0,0);
    int wheel=H==240 && !s_paneled && mm6_wheel_paint(NULL,0,0,-1),marks=H==240 && !wide && mm6_menu_marks_paint(NULL,0,0),retry=H==240 && mm6_retry_paint(NULL,0);
    int ice=(s_overlay&2048) && H==240 && !s_iced && mm6x_ice10_paint(NULL,0,0,0,NULL);   /* before he is there */
    int version=(s_overlay&1024) && mm6_title_version_paint(NULL,W,H);
    const int beside=s_wide && W>256 && W<=864 && H==240 && !s_whole && !intro && !megal && !wide && !juke && !(portraits && mm6_select_whole());   /* a screen of 256 px */
    if((!mm6_skip_visible() && !portraits && !scene && !count && !won && !intro && !megal && !menu && !armor && !wide && !juke && !theme && !options && !beside && !wheel && !marks && !words && !retry && !version && !ice) || H!=240)return r;
    int origin;
    if(r)origin=cyc_render_native_origin(W);
    else{
        if(!native || W<256)return 0;
        for(int i=0;i<W*H;i++)out[i]=0xff000000u;
        for(int y=0;y<H;y++)memcpy(out+y*W+native_x0,native+y*256,256*sizeof *out);
        origin=native_x0;cyc_render_set_native_origin(origin);
    }
    if(ice && cyc_render_background(s_bg))mm6x_ice10_paint(out,W,origin,-1,s_bg);
    if(words && !megal)mm6_words_paint(out,W,origin);   /* (first: a page that is painted whole covers them) */
    if(portraits)mm6_select_paint(out,W,origin);
    if(scene)mm6_scene9_paint(out,W,origin);
    if(beside && !theme)sides(out,W,origin,native,scene);
    if(count)mm6_end9_paint(out,W,origin);
    if(won)mm6_wget_bass_paint(out,W,origin);
    if(intro)mm6_remix_paint(out,W,origin);
    if(megal)mm6_megal_paint(out,W,origin);
    if(wheel)mm6_wheel_paint(out,W,r && s_origin>=0?s_origin:origin,-1);
    if(menu)mm6_bass_menu_paint(out,W,origin);
    if(armor)mm6_adapt_menu_paint(out,W,origin);
    if(theme)mm6_menu_theme_paint(out,W,origin);
    if(beside && theme)sides(out,W,origin,native,-1);
    if(wide)mm6_menu_wide_paint(out,W,origin);
    if(marks)mm6_menu_marks_paint(out,W,origin);
    if(juke)mm6_jukebox_wide_paint(out,W,origin);
    if(options)mm6_options_paint(out,W,origin);
    if(retry)mm6_retry_paint(out,W);
    if(version)mm6_title_version_paint(out,W,H);
    mm6_skip_draw(out,W,H,origin);
    return 1;
}
/* The console's own picture, with its meters taken out of it and put where METER POSITION has them (mm6_hud_edge). [WIDE] with no
 * player on the screen (he is gone, or not back yet), only when the whole life meter (7 pieces) is there. In 4:3 whenever nothing
 * else is drawn here, maybe without the owners: there a meter is pieces one after the other, from y $48 up. 0: the picture stays. */
static int native_meters(uint32_t *out,int W,int H,int origin,const uint32_t *native){
    if(!native || (W>256?!s_wide:W<256 || !mm6_hud_remix(-1)) || W>864 || H!=240)return 0;
    const uint8_t *oam=cyc_render_oam();uint8_t meter[64]={0},counts[240]={0};int life=0;
    if(W==256)for(int slot=0;slot<64;slot++){
        const uint8_t *o=oam+slot*4;int n=0;
        if(o[0]==0x48)while(n<7 && slot+n<64 && s_frame.owners[slot+n]==255 && o[n*4]==0x48-8*n && o[n*4+3]==o[3] && mm6_hud_edge(o+n*4,W)>=0)n++;
        if(n>1){for(int k=0;k<n;k++)meter[slot+k]=1;life=7;}
    }else
    for(int slot=0;slot<64;slot++)if(s_frame.owners[slot]==255 && mm6_hud_edge(oam+slot*4,W)>=0){meter[slot]=1;life+=oam[slot*4+3]==0x18;}
    if(life!=7 || !cyc_render_background(s_bg))return 0;
    const uint8_t *opaque=cyc_frame_bg_opaque();
    for(int i=0;i<W*H;i++)out[i]=0xff000000u;
    memset(s_opaque,0,(size_t)W*H);memset(s_claimed,1,(size_t)W*H);memset(s_allowed,0,sizeof s_allowed);
    for(int y=0;y<H;y++){memcpy(out+y*W+origin,native+y*256,256*sizeof *out);memcpy(s_opaque+y*W+origin,opaque+y*256,256);}
    for(int slot=0;slot<64;slot++){
        int top=oam[slot*4]+1,height=cyc_render_line_sprite16(top<240?top:239)?16:8;
        for(int y=top;y<top+height && y<240;y++)s_allowed[slot][y]=counts[y]++<8;
        if(meter[slot])for(int y=top;y<top+8;y++)for(int x=oam[slot*4+3];x<oam[slot*4+3]+8;x++){   /* what is behind it */
            int at=y*W+origin+x;out[at]=s_bg[y*256+x];s_claimed[at]=0;
        }
    }
    if(W>256){mm6_sides_paint(out,W,origin,s_bg,MM6_SIDES_PAGE,1,NULL);s_whole=1;}
    for(int slot=0;slot<64;slot++)if(!meter[slot])sprite(out,W,origin,slot,oam);   /* (only where a meter was) */
    memset(s_claimed,0,(size_t)W*H);
    for(int slot=0;slot<64;slot++)if(meter[slot])sprite(out,W,origin,slot,oam);
    cyc_render_set_native_origin(origin);return 1;
}
/* [WIDE] READY: five sprites in a row ($99-$9D), in the middle of the console's picture. Where the view stands at a stage's edge that is
 * not the middle of this one. -> which slots they are (0: not the whole word), and the origin that puts it there. */
static uint64_t ready_word(const uint8_t *oam,int W,int *origin){
    for(int first=0;first<64;first++){
        const uint8_t *f=oam+first*4;uint64_t slots=(uint64_t)1<<first;int next=1;
        if(f[1]!=0x99 || f[0]>=0xEF || (f[2]&0xC0))continue;
        for(;next<5;next++){
            int slot=0;while(slot<64 && (oam[slot*4]!=f[0] || oam[slot*4+1]!=0x99+next || oam[slot*4+3]!=f[3]+next*8))slot++;
            if(slot==64)break;
            slots|=(uint64_t)1<<slot;
        }
        if(next==5){*origin=W/2-20-f[3];return slots;}
    }
    return 0;
}
/* A screen without a player whose figure has more than eight pieces in a line (MM9's and MM10's boss intros, MM9's weapon-get
 * screen): the console gets them in another order every frame, so that all are seen in turn. Here are both, the console's list
 * and the pieces from front to back, of the last two frames (what is written now is sent in the next): the picture has all of
 * them while the console's list is one of these. Nothing else knows of it, and it is in no savestate. */
static struct {uint8_t sent[256],piece[MM6_SCREEN_PIECES][4];int count;} s_screen[2];
void mm6_view_screen(const uint8_t *sent,const uint8_t (*piece)[4],int count){
    s_screen[1]=s_screen[0];
    for(int i=0;i<256;i++)s_screen[0].sent[i]=(i&3)==2?sent[i]&0xE3:sent[i];   /* (the PPU has no bits 2-4 there) */
    s_screen[0].count=count<MM6_SCREEN_PIECES?count:MM6_SCREEN_PIECES;
    memcpy(s_screen[0].piece,piece,(size_t)s_screen[0].count*4);
}
static int screen_pieces(uint32_t *out,int W,int H,int origin){
    int i=0;
    if(!s_no_flicker || W<256 || W>864 || H!=240)return 0;
    while(i<2 && (!s_screen[i].count || memcmp(s_screen[i].sent,cyc_render_oam(),256)))i++;
    if(i==2 || !cyc_render_background(s_bg))return 0;
    const uint8_t *opaque=cyc_frame_bg_opaque();
    for(int k=0;k<W*H;k++)out[k]=0xff000000u;
    memset(s_opaque,0,(size_t)W*H);memset(s_claimed,0,(size_t)W*H);
    for(int y=0;y<H;y++){memcpy(out+y*W+origin,s_bg+y*256,256*sizeof *out);memcpy(s_opaque+y*W+origin,opaque+y*256,256);}
    for(int k=0;k<s_screen[i].count;k++)sprite_at(out,W,origin,-2,s_screen[i].piece[k]);
    cyc_render_set_native_origin(origin);return 1;
}
/* [COOP] A stage's start: the console has one beam, the picture one for each player, in his colours. The same picture as without
 * it otherwise: every sprite once more, where it is, so that what is before the beam stays there. */
static int beams(uint32_t *out,int W,int H,int origin,const uint32_t *native){
    int distance;if(!s_coop || !native || W<256 || W>864 || H!=240 || !mm6_coop_beam(&distance) || !cyc_render_background(s_bg))return 0;
    if(!native_meters(out,W,H,origin,native)){
        for(int i=0;i<W*H;i++)out[i]=0xff000000u;
        for(int y=0;y<H;y++)memcpy(out+y*W+origin,native+y*256,256*sizeof *out);
        cyc_render_set_native_origin(origin);
    }
    const uint8_t *oam=cyc_render_oam(),*opaque=cyc_frame_bg_opaque();uint8_t counts[240]={0};
    memset(s_opaque,0,(size_t)W*H);memset(s_claimed,0,(size_t)W*H);memset(s_allowed,0,sizeof s_allowed);
    for(int y=0;y<H;y++)memcpy(s_opaque+y*W+origin,opaque+y*256,256);
    for(int slot=0;slot<64;slot++){
        int top=oam[slot*4]+1,height=cyc_render_line_sprite16(top<240?top:239)?16:8;
        for(int y=top;y<top+height && y<240;y++)s_allowed[slot][y]=counts[y]++<8;
    }
    s_beam=mm6_coop_character_for(0)+1;for(int slot=0;slot<64;slot++)sprite(out,W,origin,slot,oam);
    s_beam=mm6_coop_character_for(1)+1;for(int slot=0;slot<64;slot++)if(s_frame.owners[slot]==0)sprite(out,W,origin+distance,slot,oam);
    s_beam=0;return 1;
}
/* an item in the console's sprites that is not to look as the console shows it (mm6_sprites_item) */
static int items(void){
    const uint8_t *oam=cyc_render_oam();uint8_t hues[64];
    for(int slot=0;slot<64;slot++)if(mm6_sprites_item(s_frame.owners[slot],oam+slot*4,hues))return 1;
    return 0;
}
/* the same for shots, and for what is no object's sprite: the boss's bar, what a weapon draws itself, the letters of two tanks */
static int extras(void){
    const uint8_t *oam=cyc_render_oam();uint8_t hues[64];
    for(int slot=0;slot<64;slot++){const int o=s_frame.owners[slot];if((o==255 || (o>0 && o<8)) && oam[slot*4]<239 && mm6_sprites_item(o,oam+slot*4,hues))return 1;}
    return 0;
}
static int screws(void){                                       /* a screw's head is in other colours than the console's row has (mm6_shop.c) */
    const uint8_t *oam=cyc_render_oam();
    for(int i=0;i<256;i+=4)if(oam[i]<239 && mm6_shop_screw(oam[i+1],oam[i+2],0))return 1;
    return 0;
}
/* a weapon-get demo's last picture: his sprites are there, he is not (mm6_wget.c) */
static int held(void){
    if(!s_enabled || !s_frame.valid || s_frame.body.active!=1 || !mm6_wget_held())return 0;
    const uint8_t *oam=cyc_render_oam();
    for(int i=0;i<64;i++)if(s_frame.owners[i]==0 && oam[i*4]<239)return 1;
    return 0;
}
static int render_view(uint32_t *out,int W,int H,int native_x0,const uint32_t *native,void *ctx) {
    (void)ctx;
    if(mm6_menu_draw(out,W,H,native)){s_whole=mm6_coop_independent();return 1;}
    if(screen_pieces(out,W,H,native_x0) || beams(out,W,H,native_x0,native))return 1;
    /* no player: a stage all the same, before he comes in and after he is gone (its sprites are the console's then), or a screen */
    const int away=!held() && (cyc_mod_peek(0x3a0)!=4 || (cyc_mod_peek(0x3b7)&2) || mm6_wget_hidden());
    Mm6TallView tall;const int high=mm6_tall_view(&tall) && W>=256 && W<=864 && H==240,turning=!high && W>=256 && W<=864 && H==240 && mm6_world_turning();   /* [MM7] a room higher than the picture: its background is always drawn here */
    s_away=away && !mm6_coop_enabled() && mm6_world_here() && (high || items() || mm6_zero_plat_objects() || mm6x_storm10_paint(NULL,0,0,0,NULL));
    if(away && !s_away && (!s_wide || W<=256 || mm6_coop_enabled() || !mm6_world_here()))return native_meters(out,W,H,native_x0,native);
    if(mm6_coop_independent() && cyc_render_background(s_bg) && panels(out,W,H))return s_whole=1;
    int replace=!away && s_enabled && s_frame.valid && s_frame.body.active==1;
    int adapter=!away && s_enabled && s_frame.valid && s_frame.body.active==2;
    if((!replace && !adapter && !mm6_bass_objects() && !mm6_proto_shots() && !mm6_zero_plat_objects() && !mm6_adapt_objects() && !mm6_coop_has_frame() && !(s_no_flicker && mm6_sprites_ready()) && !mm6_sprites_owns() && !s_away && !extras() && !screws() && !s_wide && !high && !turning && !(s_overlay&(2048|4096))))return native_meters(out,W,H,native_x0,native);
    if(W<256 || W>864 || H!=240 || !cyc_render_background(s_bg))return 0;
    mm6_world_audit(s_bg);
    int origin=(W-256)/2,dx,dy;
    /* a won weapon's demo runs as a stage does, and is none; over another game's look its sprites are moved, in OAM only */
    const int demo=mm6_wget_demo_shift(&dx,&dy);
    memset(s_opaque,0,sizeof s_opaque);memset(s_claimed,0,(size_t)W*H);
    s_adapter_drawn=0;
    for(int i=0;i<W*H;i++)out[i]=0xff000000u;
    const uint8_t *opaque=cyc_frame_bg_opaque();
    for(int y=0;y<H;y++) {
        memcpy(out+y*W+origin,s_bg+y*256,256*sizeof *out);
        memcpy(s_opaque+y*W+origin,opaque+y*256,256);
    }
    if(high && !demo && mm6_world_tall(out,W,s_opaque,&origin))s_whole=W>256;
    else if(turning && !demo && mm6_world_turn(out,W,s_opaque,&origin))s_whole=W>256;
    else if(s_wide && W>256){
        if(demo || (mm6_wget_game()==6 && !mm6_world_here()) || !mm6_world_background(out,W,s_bg,s_opaque,&origin))mm6_sides_paint(out,W,origin,s_bg,view_scene()?MM6_SIDES_SCENE:MM6_SIDES_PAGE,1,s_opaque);
        s_whole=1;
    }
    s_iced=mm6x_ice10_paint(out,W,origin,-1,NULL);
    if(!demo)mm6x_storm10_paint(out,W,origin,-1,s_opaque);
    const uint8_t *oam=cyc_render_oam();uint8_t counts[240]={0};memset(s_allowed,0,sizeof s_allowed);
    int first=64;const int his=replace && s_frame.body.who==MM6_BODY_TURN?s_frame.body.form:0,last=replace && s_frame.body.who==MM6_BODY_TURN && !his;   /* whose sprites he is drawn for; behind all others */
    int middle=origin;const uint64_t ready=W>256 && cyc_mod_peek(0x3a0)==3?ready_word(oam,W,&middle):0;
    for(int slot=0;slot<64;slot++) {
        int top=oam[slot*4]+1,height=cyc_render_line_sprite16(top<240?top:239)?16:8;
        for(int y=top;y<top+height && y<240;y++)s_allowed[slot][y]=counts[y]++<8;
        if(s_frame.owners[slot]==his && slot<first)first=slot;
    }
    int turned=first<64 && last;
    for(int slot=0;slot<64;slot++)if(ready>>slot&1)sprite(out,W,middle,slot,oam);   /* first: before what stands at its new place */
    if(!away && !demo && (s_no_flicker || s_wide) && mm6_sprites_ready()){
        mm6_sprites_audit(s_frame.owners,oam,replace,s_kept_shown);
        uint8_t hud_lines[240]={0};int hud_parts=0;
        if(replace && aside(&s_frame.body))body(out,W,origin,&s_frame.body,s_behind);   /* (not in the list: his object's sprites are hidden) */
        int last=-1;                                          /* the objects' last place: what is after it is behind them */
        for(int slot=0;slot<64;slot++)if(s_frame.owners[slot]!=255 && oam[slot*4]<239)last=slot;
        uint8_t late[64]={0};
        for(int slot=0;slot<64;slot++)if(s_frame.owners[slot]==255){
            late[slot]=last>=0 && slot>last && oam[slot*4]<239 && mm6_hud_edge(oam+slot*4,512)<0;
            if(!late[slot] && !mm6_hud_native_part(oam+slot*4))sprite(out,W,origin,slot,oam);
            int top=oam[slot*4]+1,height=cyc_render_line_sprite16(top<240?top:239)?16:8;
            if(top<240){hud_parts++;for(int y=top;y<top+height && y<240;y++)hud_lines[y]++;}
        }
        for(int i=0;i<s_missing.count;i++){
            const uint8_t *o=s_missing.piece[i];
            if(!mm6_hud_native_part(o))sprite_at(out,W,origin,-1,o);
            hud_parts++;for(int y=o[0]+1;y<o[0]+9 && y<240;y++)hud_lines[y]++;
        }
        turned=mm6_sprites_draw(out,W,origin,&s_frame.body,replace,s_opaque,s_claimed,!s_no_flicker,hud_lines,hud_parts);
        for(int slot=0;slot<64;slot++)if(late[slot] && !mm6_hud_native_part(oam+slot*4))sprite(out,W,origin,slot,oam);
    }else for(int slot=0;slot<64;slot++) {
        if(ready>>slot&1)continue;
        if(replace && s_frame.owners[slot]==his){if(slot==first && !last)body(out,W,origin,&s_frame.body,s_behind);}
        else if(!mm6_hud_native_part(oam+slot*4))sprite(out,W,origin,slot,oam);
    }
    if(turned)body(out,W,origin,&s_frame.body,s_behind);
    if(!away && first==64 && mm6_proto_swapping())body(out,W,origin,&s_frame.body,s_behind);
    if(!away){mm6_bass_draw(out,W,origin);mm6_proto_shots_draw(out,W,origin);mm6_adapt_draw(out,W,origin);}
    if(!demo)mm6_zero_plat_draw(out,W,origin);               /* (behind them all, and when he is dead too) */
    mm6_coop_draw(out,W,origin,s_opaque,s_claimed);
    mm6_hud_draw(out,W,H,-1);
    if(W==256 && !replace && !adapter){
        int full=0;for(int y=0;y<H;y++)full|=counts[y]>8;
        if(!full)mm6_sprites_audit_picture(out,native,oam);
    }
    cyc_render_set_native_origin(origin);s_origin=origin;return 1;
}
void mm6_view_power(void) {
    s_meters.count=s_missing.count=0;s_chr_ready=0;memset(s_put,0,sizeof s_put);s_behind=s_behind_build=0;
    mm6_sprites_power();
    mm6_hud_power();
    memset(&s_build,0,sizeof s_build);memset(&s_frame,0,sizeof s_frame);
    memset(s_build.owners,255,sizeof s_build.owners);memset(s_frame.owners,255,sizeof s_frame.owners);
    s_build.owner=s_frame.owner=255;
    s_capture_policy=s_enabled || s_coop || s_no_flicker || s_wide;cyc_render_capture_background(s_capture_policy!=0);
}
/* [EN] the Endless overlay draws its teleporter behind the sprites: it needs the background alone too */
static void capture(int active){int want=active || (s_overlay&(8|256|2048|4096|8192));if(s_capture_policy!=want){cyc_render_capture_background(want);s_capture_policy=want;}}
static void refresh(void) {
    int active=s_enabled || s_coop || s_no_flicker || s_wide;mm6_sprites_active(active);s_chr_ready&=active;
    static const char *const ids[]={"begin","frame","actor","part0","part1","part2","part3","dma","tiles","animation","animation-update","complete","complete-full","hud"};
    for(int i=0;i<sizeof ids/sizeof *ids;i++){char id[48];snprintf(id,sizeof id,"mm6.view.%s",ids[i]);nes_mod_set_function_hook_enabled(id,active);}
    cyc_render_set_compositor(active || s_overlay?render:NULL,NULL);cyc_render_set_stock_compositing(active || s_overlay);
    capture(active);
}
/* mm6_skip.c: the skip icon shows (compositor needed even with every view feature off) */
static void overlay(int bit,int on){
    s_overlay=on?s_overlay|bit:s_overlay&~bit;int active=s_enabled || s_coop || s_no_flicker || s_wide;
    capture(active);
    cyc_render_set_compositor(active || s_overlay?render:NULL,NULL);cyc_render_set_stock_compositing(active || s_overlay);
}
void mm6_view_overlay(int on){overlay(1,on);}
void mm6_view_overlay_select(int on){overlay(2,on);}      /* mm6_select.c: the MM9 page is the select's page */
void mm6_view_overlay_scene9(int on){overlay(4,on);}      /* mm6_scene9.c: a scene is on */
void mm6_view_overlay_end9(int on){if(!!(s_overlay&8)!=!!on)overlay(8,on);}   /* mm6_end9.c: a run is on */
void mm6_view_overlay_wget(int on){if(!!(s_overlay&16)!=!!on)overlay(16,on);}   /* mm6_wget_bass.c */
void mm6_view_overlay_megal(int on){if(!!(s_overlay&64)!=!!on)overlay(64,on);}   /* mm6_megal.c */
void mm6_view_overlay_remix(int on){if(!!(s_overlay&32)!=!!on)overlay(32,on);}   /* mm6_remix.c */
int mm6_view_player_drawn(void){                               /* he is in the sprites that were made last (not in a blink's dark half) */
    for(int i=0;i<64;i++)if(s_build.owners[i]==0)return 1;
    return 0;
}
void mm6_view_overlay_tall(int on){if(!!(s_overlay&256)!=!!on)overlay(256,on);}   /* mm6_tall.c */
void mm6_view_overlay_words(int on){if(!!(s_overlay&512)!=!!on)overlay(512,on);}   /* mm6_words.c */
void mm6_view_overlay_title(int on){if(!!(s_overlay&1024)!=!!on)overlay(1024,on);}   /* mm6_title.c: the version in the corner */
void mm6_view_overlay_ice(void){if(!!(s_overlay&8192)!=mm6_hud_remix(-1))overlay(8192,mm6_hud_remix(-1));const int on=mm6x_ice10_paint(NULL,0,0,0,NULL);if(!!(s_overlay&2048)!=on)overlay(2048,on);const int storm=mm6x_storm10_paint(NULL,0,0,0,NULL);if(!!(s_overlay&4096)!=storm)overlay(4096,storm);}   /* mm6_host.c, each frame */
void mm6_view_overlay_wheel(int on){if(!!(s_overlay&128)!=!!on)overlay(128,on);}   /* mm6_wheel.c */
void mm6_view_enable(int enabled){s_enabled=enabled!=0;refresh();}
void mm6_view_coop(int enabled){s_coop=enabled!=0;refresh();}
void mm6_view_no_flicker(int enabled){s_no_flicker=enabled!=0;refresh();}
void mm6_view_wide(int enabled,const char *aspect){
    s_wide=enabled!=0;int mode=NES_VIDEO_FIT;
    mm6_wide_set(s_wide);
    if(aspect && !strcmp(aspect,"stock"))mode=NES_VIDEO_STOCK;
    else if(aspect && !strcmp(aspect,"16-9"))mode=NES_VIDEO_16_9;
    else if(aspect && !strcmp(aspect,"21-9"))mode=NES_VIDEO_21_9;
    else if(aspect && !strcmp(aspect,"32-9"))mode=NES_VIDEO_32_9;
    cyc_video_set_mode(s_wide?mode:NES_VIDEO_STOCK);
    refresh();
}
static int get(uint8_t *out,int cap) {
    if(cap<sizeof s_build+sizeof s_frame)return -1;
    memcpy(s_build.magic,"M6V3",4);memcpy(s_frame.magic,"M6V3",4);
    memcpy(out,&s_build,sizeof s_build);memcpy(out+sizeof s_build,&s_frame,sizeof s_frame);return sizeof s_build+sizeof s_frame;
}
static int valid(const uint8_t *in,int len) {
    if(!len)return !(s_enabled || s_coop || s_no_flicker || s_wide);if(!in || len!=sizeof s_build+sizeof s_frame)return 0;
    ViewFrame p[2];memcpy(p,in,sizeof p);
    for(int i=0;i<2;i++) {
        if(memcmp(p[i].magic,"M6V3",4) || p[i].valid>1 || p[i].panels>1 || p[i].native_scene>1 || (p[i].owner>22 && p[i].owner!=255))return 0;
        const Mm6ProtoBody *b=&p[i].body;
        if((b->who!=0 && b->who!=MM6_BODY_ZERO && b->who!=MM6_CHAR_BASS && b->who!=MM6_BODY_HAIR && b->who!=MM6_BODY_ADAPT && b->who!=MM6_BODY_RIDE && b->who!=MM6_BODY_POSE && b->who!=MM6_BODY_TURN && b->who!=MM6_BODY_POSE7) || b->pose>=(b->who==MM6_BODY_ZERO?mm6_zero_poses():b->who==MM6_BODY_POSE7?MM6_WPOSE7_COUNT:b->who==MM6_BODY_RIDE?256:b->who==MM6_BODY_ADAPT?MM6_ADAPT_POSES:b->who==MM6_BODY_POSE?MM6_WPOSE_COUNT:b->who==MM6_BODY_TURN?MM6_TURN_PICTURES:b->who?MM6_BASS_FRAMES:CYC_PROTO_POSE_COUNT) || b->active>2 || b->right>1 || b->flipped>1 || b->behind>1 || b->form>(b->who==MM6_BODY_TURN?0x15:2) || b->native_palette>(1|MM6_BODY_SWIRL|MM6_BODY_ASIDE) || (b->active==2 && !b->form))return 0;
        for(int j=0;j<64;j++)if(p[i].owners[j]>22 && p[i].owners[j]!=255)return 0;
        for(int s=0;s<2;s++)for(int y=0;y<30;y++)for(int x=0;x<33;x++)if(p[i].palettes[s][y][x]>3 || p[i].present[s][y][x]>1)return 0;
    }
    return 1;
}
static int set(const uint8_t *in,int len) {if(!valid(in,len))return 0;s_meters.count=s_missing.count=0;s_chr_ready=0;s_behind=s_behind_build=0;if(len){memcpy(&s_build,in,sizeof s_build);memcpy(&s_frame,in+sizeof s_build,sizeof s_frame);}else mm6_view_power();return 1;}
void mm6_view_register(void) {
    MM6_KEEP("mm6.view.put",s_put);   /* (a frame can end between the sprites' being put and sent) */
    mm6_sprites_register();
    mm6_hud_register();
    nes_mod_register_function_entry_plugin("mm6.view.begin",0xe1dd,begin);
    nes_mod_register_function_entry_plugin("mm6.view.frame",0xd1d4,begin);
    nes_mod_register_function_entry_plugin("mm6.view.actor",0xe263,actor);
    nes_mod_register_function_entry_plugin("mm6.view.part0",0xe349,part);
    nes_mod_register_function_entry_plugin("mm6.view.part1",0xe387,part);
    nes_mod_register_function_entry_plugin("mm6.view.part2",0xe3c6,part);
    nes_mod_register_function_entry_plugin("mm6.view.part3",0xe40e,part);
    nes_mod_register_function_entry_plugin("mm6.view.dma",0xc02e,dma);
    nes_mod_register_function_entry_plugin("mm6.view.tiles",0xc0a9,tiles);
    nes_mod_register_function_entry_plugin("mm6.view.animation",0xe522,animation);
    nes_mod_register_function_entry_plugin("mm6.view.animation-update",0xe55d,animation);
    nes_mod_register_function_entry_plugin("mm6.view.complete",0xe27a,complete);
    nes_mod_register_function_entry_plugin("mm6.view.complete-full",0xe283,complete);
    nes_mod_register_function_entry_plugin("mm6.view.hud",0xd1f2,hud);
    nes_mod_register_savestate_hook("mm6.view",get,set);nes_mod_register_savestate_validator("mm6.view",valid);
}
