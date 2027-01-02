/* Immutable full native sprite packets, independent of physical OAM capacity. */
#include "mm6_sprites.h"
#include "mm6_turn.h"
#include "mm6_wide.h"
#include "mm6_crossover.h"
#include "mm6_crossover9.h"
#include "mm6_enemies.h"
#include "mm6_enemies9x.h"
#include "mm6_water.h"
#include "mm6_bass.h"
#include "mm6_proto.h"
#include "mm6_coop.h"
#include "mm6_hud.h"
#include "mm6_weapons.h"
#include "mm6_tanks.h"
#include "mm6_shop.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "mod_savestate.h"
#include "cyc_ring.h"
#include <stdio.h>
#include <stdlib.h>
#include "mm6_edge.h"
#include <string.h>
#define R(a) cyc_mod_peek((uint16_t)(a))
#define P(a,v) cyc_mod_poke((uint16_t)(a),(uint8_t)(v))
enum { PART_CAP=4096 };
/* pixels: the tile as it was at the pass. The NMI that sends the sprites sends new tiles and colours with them, so a live part takes
 * the tile as that NMI left it (mm6_view_chr) and the colour from the PPU, as the console does; the copy is for tiles only this
 * list has (own). colors[0] (never drawn): LIVE, or as an older savestate has it. */
enum { LIVE=64,SAID=15,OWN=0,ITEM=14,FACE=13 };                 /* (SAID: as LIVE, of a tile only this list has; OWN: colors[1..3] are the picture's; a pixel over 63 is its own colour + 64;
                                                                 * ITEM: OWN's colours on LIVE's tile; FACE: OWN, with another picture than the console's) */
typedef struct {int16_t x;uint8_t y,owner,attr,colors[4],pixels[64],tile;} Part;
_Static_assert(sizeof(Part)==74,"the savestates' layout");
typedef struct {char magic[4];uint16_t count;uint8_t valid,world;uint16_t camera;Part parts[PART_CAP];} Frame;
static Frame B,F;
static int s_active,s_capture,s_owner,s_failed,s_body,s_world_x;
void mm6_sprites_power(void){memset(&B,0,sizeof B);memset(&F,0,sizeof F);s_capture=0;}
void mm6_sprites_active(int active){s_active=active!=0;}
/* EXTRA COLOURS: enemies in all their own colours, more than the console's four rows hold: in every stage of MM9 and MM10 (user, 2026-12-28;
 * first in WILY'S MEGALOPOLIS only). The other games' stages have rows enough. MM6_EXTRA_COLORS=0: nowhere (QA). */
int mm6_sprites_extra(void){
    static int off=-1;if(off<0){const char *e=getenv("MM6_EXTRA_COLORS");off=e && *e=='0';}
    return !off && mm6x_is_x9(mm6_crossover_current());
}
/* Items are in the colours of who plays, and the 1-UP has his face (mm6_proto_item_colors, mm6_bass_life_face): tanks, weapon energy and
 * the 1-UP's helmet have the player's row, the 1-UP's face (tile $97) the next one. */
static void item(Part *p){
    const int type=R(0x3A0+p->owner),row=p->attr&3;
    if(!p->owner || (R(0x583+p->owner)>>4)!=7 || (type!=0x1D && type!=0x37 && type!=0x49 && type!=0x4A))return;
    const uint8_t *face=type==0x37 && (p->tile==0x98 || p->tile==0x97)?mm6_bass_life_face():NULL;
    if(!face){if(!row && mm6_proto_item_colors(p->colors))p->colors[0]=ITEM;return;}
    uint8_t c[8]={0};for(int i=0;i<8;i++)c[i]=R(0x370+i)&63;
    mm6_proto_item_colors(c);const uint8_t hue[8]={0,c[1],c[2],c[3],c[5],c[5],c[6],c[7]};
    for(int y=0;y<8;y++)for(int x=0;x<8;x++){
        const int v=face[((p->tile==0x97)*8+((p->attr&128)?7-y:y))*16+((p->attr&64)?8:0)+x]&7;p->pixels[y*8+x]=v?(uint8_t)(64|hue[v]):0;
    }
    p->colors[0]=FACE;
}
/* A shot of MM9's and MM10's with colours that are not the weapon's (mm6_weapons_hues) */
static void shot(Part *p){
    const uint8_t *hue=(p->attr&3)?NULL:mm6_weapons_hues(p->tile);if(!hue)return;
    for(int y=0;y<8;y++)for(int x=0;x<8;x++){const int h=hue[((p->attr&128)?7-y:y)*8+((p->attr&64)?7-x:x)];if(h)p->pixels[y*8+x]=(uint8_t)(64|h);}
    p->colors[0]=OWN;
}
/* A screw is in the colours of who plays too, and its head in the next row's (MM10; reported 2027-01-02) */
static int screw(Part *p,int known){
    const uint8_t *px=mm6_shop_screw(p->tile,p->attr,known);if(!px)return 0;
    uint8_t c[8]={0};for(int i=0;i<8;i++)c[i]=R(0x370+i)&63;
    mm6_proto_item_colors(c);
    for(int i=0;i<64;i++)p->pixels[i]=(uint8_t)(px[i]?64|c[px[i]]:0);
    p->colors[0]=FACE;return 1;
}
void mm6_sprites_part(void){
    if(!s_capture || !cyc_mod_isolated())return;
    CycModRegs r;cyc_mod_regs(&r);int offset=(r.x+252)&255,top=R(0x200+offset)+1;
    if(top<240){
        if(B.count==PART_CAP)s_failed=1;
        else{
            Part *p=&B.parts[B.count++];p->x=(int16_t)(R(0x203+offset)+(B.world?s_world_x-128:0));p->y=(uint8_t)top;p->owner=(uint8_t)s_owner;p->attr=R(0x202+offset);
            if(!R(0x58) && mm6x9_front(B.world?p->x:B.camera+p->x,top))p->attr|=32;   /* [MM9] */
            const int rule=mm6x_sprite_rule(s_owner,p->x-(B.world?B.camera:0),top);
            if(rule==MM6X_SPRITE_HIDDEN || mm6_proto_shot_hides(s_owner,0)){B.count--;goto drawn;}
            if(rule==MM6X_SPRITE_BEHIND)p->attr|=32;
            int tile=R(0x201+offset),table=cyc_render_line_sprite_table(top);
            uint8_t hue[4],each[64];const int extra=mm6_sprites_extra()?mm6_en9x_own(mm6_enemies_stage_now(),s_owner,p->attr,tile,hue,each):0;
            p->attr=(uint8_t)((p->attr&~3)|mm6_en9x_vrow(mm6_enemies_stage_now(),p->attr,tile));   /* [MM9] */
            for(int i=0;i<4;i++)p->colors[i]=R(0x370+(p->attr&3)*4+i)&63;
            const uint8_t *own=mm6_en9x_vtile(mm6_enemies_stage_now(),&p->attr,tile);   /* [MM9] */
            if(!own)own=mm6_water_tile(s_owner,tile);
            if(!own)own=mm6_bass_shot_tile(s_owner,tile);   /* [BASS] */
            if(!own)own=mm6_enemies_tile(s_owner,tile,(int8_t)(R(0x203+offset)-(uint8_t)(R(0x486+s_owner)-R(0xF7))),(int8_t)(R(0x200+offset)-R(0x4CB+s_owner)));
            p->tile=(uint8_t)tile;p->colors[0]=own?SAID:LIVE;
            if(extra && own){p->colors[0]=OWN;for(int i=1;i<4;i++)p->colors[i]=hue[i];}
            for(int y=0;y<8;y++){
                int row=(p->attr&128)?7-y:y,address=table+tile*16+row;
                int low=own?own[row]:cyc_render_chr((uint16_t)address),high=own?own[row+8]:cyc_render_chr((uint16_t)(address+8));
                for(int x=0;x<8;x++){int bit=(p->attr&64)?x:7-x;p->pixels[y*8+x]=extra==2 && own?each[row*8+7-bit]:(uint8_t)(((low>>bit)&1)|(((high>>bit)&1)<<1));}
            }
            if(!own && p->colors[0]==LIVE)item(p);
            if(!own && p->colors[0]==LIVE && s_owner && s_owner<8)shot(p);
            if(!s_owner)s_body=1;
        }
    }
drawn:
    /* Reuse the scratch OAM page as a ring. Only the pure capture call skips
     * the emitter's full-page return; original animation and hardware stay intact. */
    if(!r.x && !s_failed){r.p&=(uint8_t)~2;cyc_mod_set_regs(&r);}
}
/* What the mod adds to an item (mm6_shop.c's screws and balloon, the letter of a W- or M-tank) is in the console's OAM, over the item. For
 * an item beside the console's 256 px it is here, first as there. */
static void beside(int slot,const Mm6Aside *a,const uint8_t *t){
    if(a->y<0 || a->y+1>=240)return;
    if(B.count==PART_CAP){s_failed=1;return;}
    Part *p=&B.parts[B.count++];p->x=(int16_t)a->x;p->y=(uint8_t)(a->y+1);p->owner=(uint8_t)slot;p->attr=a->attr;p->tile=a->tile;
    for(int i=0;i<4;i++)p->colors[i]=R(0x370+(a->attr&3)*4+i)&63;
    if(!t && screw(p,1))return;
    p->colors[0]=!t?LIVE:mm6_proto_item_colors(p->colors)?OWN:SAID;
    const int table=cyc_render_line_sprite_table(p->y);
    for(int i=0;i<64;i++){
        const int y=(a->attr&128)?7-i/8:i/8,bit=(a->attr&64)?i&7:7-(i&7),at=table+a->tile*16+y;
        p->pixels[i]=(uint8_t)(((t?t[y]:cyc_render_chr((uint16_t)at))>>bit&1)|((t?t[y+8]:cyc_render_chr((uint16_t)(at+8)))>>bit&1)<<1);
    }
}
int mm6_sprites_capture(void){
    memset(&B,0,sizeof B);
    if(!s_active || cyc_mod_isolated() || R(0x3A0)!=4 || (R(0x3B7)&2))return 0;
    B.world=(uint8_t)mm6_wide_drawn();B.camera=(uint16_t)((R(0x57)<<8)|R(0x56));
    s_failed=0;
    for(int slot=8;B.world && slot<=21;slot++){
        Mm6Aside a[4];uint8_t t[16];
        for(int i=0,n=mm6_shop_aside(slot,a);i<n;i++)beside(slot,a+i,NULL);
        if(mm6_tanks_aside(slot,a,t))beside(slot,a,t);
    }
    if(!cyc_mod_isolate_begin())return 0;
    s_capture=1;s_body=0;cyc_mod_allow_isolated_hooks(true);int ok=1;
    for(int order=22;order>=0 && ok && !s_failed;order--){
        int slot=R(0x7D9+order);if(slot>22){s_failed=1;break;}
        int past=-1,past_y=0;if(B.world && (R(0x3B7+slot)&3)==1)past=mm6_edge_sprite_at(slot,&past_y);   /* (a boss's part past the console's edge) */
        if(!R(0x3A0+slot) || ((R(0x3B7+slot)&3) && past<0) || R(0x4B4+slot))continue;
        s_world_x=(R(0x46F+slot)<<8)|R(0x486+slot);
        if(past>=0){s_world_x=past;P(0x3B7+slot,R(0x3B7+slot)&~1);P(0x46F+slot,past>>8);P(0x486+slot,past);P(0x4CB+slot,past_y);}
        int relative=B.world?128:(R(0x486+slot)-R(0xF7))&255;if(relative<4)continue;
        if(B.world)P(0xF7,s_world_x-128);
        if(!slot && mm6x_player_upside())P(0x3B7,R(0x3B7)|128);
        /* An object's new anim starts at pair -2 (mm6_enemies.c): MM6's pass steps it to 0 just before it draws the object. With a
         * full OAM that pass ends before the last objects: they are drawn here all the same, so with their first picture. */
        if(R(0x510+slot)==0xFE)P(0x510+slot,0);
        CycModRegs r;cyc_mod_regs(&r);r.y=R(0x458+slot);ok=cyc_mod_call(0xCBC0,&r);
        for(int i=0;i<256;i+=4)P(0x200+i,240);
        P(0x8C,0);P(0x00,relative);r.x=(uint8_t)slot;s_owner=slot;
        if(ok)ok=cyc_mod_call(0xE2A9,&r);
    }
    s_capture=0;cyc_mod_allow_isolated_hooks(false);cyc_mod_isolate_end();
    B.valid=(uint8_t)(ok && !s_failed);return B.valid && s_body;
}
void mm6_sprites_latch(void){F=B;}
int mm6_sprites_ready(void){return s_active && F.valid;}
/* The camera the picture on the screen was made with: the NMI sends the scroll and these sprites together, and the game has
 * gone on since (now: its camera by the time the picture is drawn, a step further while it moves). */
int mm6_sprites_camera(int now){int d=F.camera-now;return mm6_sprites_ready() && d>=-16 && d<=16?F.camera:now;}
/* the part's 64 pixels and its colour v as the console would show them now; second: two players' colours do not fit the PPU's palette */
static const uint8_t *pixels(const Part *p,uint8_t now[64]){
    if(p->colors[0]!=LIVE && p->colors[0]!=ITEM)return p->pixels;
    const int table=cyc_render_line_sprite_table(p->y);
    for(int y=0;y<8;y++){
        const int a=table+p->tile*16+((p->attr&128)?7-y:y),low=mm6_view_chr(a),high=mm6_view_chr(a+8);
        for(int x=0;x<8;x++){const int bit=(p->attr&64)?x:7-x;now[y*8+x]=(uint8_t)(((low>>bit)&1)|(((high>>bit)&1)<<1));}
    }
    return now;
}
static int mine(const Part *p){return p->colors[0]==OWN || p->colors[0]==ITEM || p->colors[0]==FACE;}
static uint32_t color(const Part *p,int v){
    if(mine(p)){const int c=(v>3?v&63:(int)p->colors[v])-(int)R(0x48);return cyc_render_color_value(c<0?15:c&63);}
    if(!mm6_coop_enabled() || p->owner>=8 || (p->attr&3)>1)return cyc_render_color(16+(p->attr&3)*4+v);
    const int own=p->owner==0 && !(p->attr&3)?mm6_proto_beam_color(mm6_proto_beaming() && mm6_proto_selected(),v,p->colors[v]):p->colors[v];
    const int c=own-(int)R(0x48);return cyc_render_color_value(c<0?15:c&63);
}
/* EXTRA COLOURS in the console's own picture (4:3, its flicker on): its sprites, and only the colours are the list's. px: the lines and
 * columns of the sprite o (its 4 bytes) of the object owner, each pixel its colour + 64, 0 nothing; 0: the row's colours will do. */
int mm6_sprites_owns(void){
    if(!mm6_sprites_ready())return 0;
    for(int i=0;i<F.count;i++)if(mine(&F.parts[i]))return 1;
    return 0;
}
int mm6_sprites_own(int owner,const uint8_t *o,uint8_t px[64]){
    if(!owner || owner>22 || !mm6_sprites_ready())return 0;
    const int top=o[0]+1,table=top<240?cyc_render_line_sprite_table(top)+o[1]*16:0;if(top>=240)return 0;
    for(int i=0;i<F.count;i++){
        const Part *p=&F.parts[i];
        if(!mine(p) || p->owner!=owner || p->y!=top || ((p->attr^o[2])&0xC3) || ((p->x-(F.world?F.camera:0)-o[3])&255))continue;
        int same=1;uint8_t now[64];const uint8_t *shown=pixels(p,now);
        for(int y=0;y<8 && same;y++){
            const int a=table+((o[2]&128)?7-y:y),low=mm6_view_chr(a),high=mm6_view_chr(a+8);
            for(int x=0;x<8;x++){
                const int bit=(o[2]&64)?x:7-x,v=((low>>bit)&1)|(((high>>bit)&1)<<1),is=shown[y*8+x];
                if(p->colors[0]!=FACE && is<4 && is!=v){same=0;break;}               /* (over 3: more colours than the console's tile has, and pixels it has not) */
                px[y*8+x]=(uint8_t)(is>3?is:is?64|p->colors[is]:0);
            }
        }
        if(same)return 1;
    }
    return 0;
}
/* The same for an item while there is no list (he is not in the stage yet, or gone), and for the letter of a W- or M-tank, which is no
 * object's sprite (owner 255, mm6_tanks.c; with both on the screen the M's is right here only): the console's sprite o alone. */
int mm6_sprites_item(int owner,const uint8_t *o,uint8_t px[64]){
    uint8_t bar[2];
    if(owner==255 && o[3]==0x28 && mm6_hud_edge(o,512)>=0 && mm6_en9x_bar(bar)){     /* a piece of the boss's bar (MM6 3E:CFCA) */
        const int table=cyc_render_line_sprite_table(o[0]+1)+o[1]*16;const uint8_t hue[4]={0,64|0x0F,(uint8_t)(64|bar[0]),(uint8_t)(64|bar[1])};
        for(int i=0;i<64;i++){const int y=(o[2]&128)?7-i/8:i/8,bit=(o[2]&64)?i&7:7-(i&7);px[i]=hue[(mm6_view_chr(table+y)>>bit&1)|(mm6_view_chr(table+y+8)>>bit&1)<<1];}
        return 1;
    }
    const uint8_t *hue=(owner==255 || (owner>0 && owner<8)) && o[0]<239 && !(o[2]&3)?mm6_weapons_hues(o[1]):NULL;
    if(hue){                                                                          /* a shot's, drawn without an object (wpn_oam), or while there is no list */
        const int table=cyc_render_line_sprite_table(o[0]+1)+o[1]*16;
        for(int i=0;i<64;i++){
            const int y=(o[2]&128)?7-i/8:i/8,x=(o[2]&64)?7-(i&7):i&7,v=(mm6_view_chr(table+y)>>(7-x)&1)|(mm6_view_chr(table+y+8)>>(7-x)&1)<<1;
            px[i]=(uint8_t)(!v?0:hue[y*8+x]?64|hue[y*8+x]:64|(R(0x370+v)&63));
        }
        return 1;
    }
    const int letter=owner==255 && o[1]==0x9E && !(o[2]&3) && mm6_tanks_on_screen();
    if(owner==255 && o[0]<239){
        Part p={.tile=o[1],.attr=o[2]};
        if(screw(&p,0)){memcpy(px,p.pixels,64);return 1;}
    }
    if(o[0]>=239 || (!letter && (owner<1 || owner>22)))return 0;
    Part p={.y=(uint8_t)(o[0]+1),.owner=(uint8_t)owner,.attr=o[2],.tile=o[1]};
    for(int i=1;i<4;i++)p.colors[i]=R(0x370+(p.attr&3)*4+i)&63;
    const uint8_t *other=letter?mm6_tanks_letter(o[3],o[0]):NULL;
    p.colors[0]=LIVE;if(!letter)item(&p);else if(mm6_proto_item_colors(p.colors))p.colors[0]=ITEM;
    if(!mine(&p) && !other)return 0;
    if(!mine(&p) && !R(0x48))for(int i=1;i<4;i++)p.colors[i]=cyc_render_palette(16+i)&63;
    uint8_t now[64];const uint8_t *shown=pixels(&p,now);
    if(other){for(int i=0;i<64;i++)now[i]=(uint8_t)((other[i>>3]>>(7-(i&7))&1)|(other[8+(i>>3)]>>(7-(i&7))&1)<<1);shown=now;}
    for(int i=0;i<64;i++)px[i]=(uint8_t)(shown[i]>3?shown[i]:shown[i]?64|p.colors[shown[i]]:0);
    return 1;
}
int mm6_sprites_draw(uint32_t *out,int width,int origin,const Mm6ProtoBody *body,int replace,const uint8_t *opaque,uint8_t *claimed,int limited,const uint8_t *hud_lines,int hud_parts){
    const int his=body->who==MM6_BODY_TURN?body->form:0;   /* the object whose sprites he is drawn for */
    const int last=replace && body->who==MM6_BODY_TURN && !his;   /* (two players on rope platforms: he is behind the sprites, the caller draws him) */
    if(!mm6_sprites_ready())return 0;int drawn=0,emitted=hud_parts;uint16_t lines[240]={0};
    if(hud_lines)for(int y=0;y<240;y++)lines[y]=hud_lines[y];
    for(int i=0;i<F.count;i++){
        const Part *p=&F.parts[i];
        int left=origin+p->x-(F.world?F.camera:0);if(left>=width || left+8<=0)continue;
        if(limited && emitted++>=64)break;
        uint8_t allowed[8]={0};int visible=0;
        for(int y=0;y<8 && p->y+y<240;y++){allowed[y]=(uint8_t)(!limited || lines[p->y+y]++<8);visible|=allowed[y];}
        if(!visible || (p->owner>7 && left>=origin+256 && F.world && mm6_edge_walled()))continue;
        if(replace && p->owner==his){if(!drawn && !last)mm6_view_draw_character(out,width,origin,body,0);drawn=1;continue;}
        if(!p->owner && body->active==2 && !drawn){mm6_view_draw_adapter_head(out,width,origin,body);drawn=1;}
        uint8_t now[64];const uint8_t *shown=pixels(p,now);
        int past_y;const int past=F.world && p->owner && left>=origin+256 && mm6_edge_sprite_at(p->owner,&past_y)>=0;
        for(int y=0;y<8;y++)for(int x=0;x<8;x++){
            int v=shown[y*8+x],px=left+x,py=p->y+y;if(!allowed[y])continue;
            if(!v || px<0 || px>=width || py>=240 || !(cyc_render_line_mask(py)&16) || (!mm6_view_panel_painting() && !(F.world && width>256) && px<8 && !(cyc_render_line_mask(py)&4)))continue;
            if(!p->owner && mm6_view_adapter_head_mask(body,px-origin,py))continue;
            int at=py*width+px;if(claimed[at])continue;claimed[at]=1;
            if(!(p->attr&32) || !opaque[at])out[at]=past?mm6_edge_light(color(p,v)):color(p,v);
        }
    }
    return last && drawn;
}
/* --sprite-audit: this list is made by a pass of its own, so whatever changes the console's sprites after MM6's pass (tiles, colours,
 * hidden or added ones) can miss it. Each sprite of an object that the console shows is looked for here, as it shows it. Rows: a frame
 * (object = its sprites), or one sprite that differs: absent (not in the list), picture, colour, behind (priority), extra (the
 * list's alone, with room left in the OAM), twice (the list's and also drawn from the OAM), or the finished picture (same / pixels). */
static FILE *s_audit;static int s_full;
int mm6_sprites_audit_file(const char *path){
    if(s_audit)fclose(s_audit);s_audit=fopen(path,"w");
    if(s_audit)fputs("frame,stage,kind,object,type,tile,x,y\n",s_audit);return s_audit!=NULL;
}
static void differs(const char *kind,int owner,int tile,int x,int y){
    fprintf(s_audit,"%u,%d,%s,%d,%02X,%02X,%d,%d\n",cyc_ring_frame,mm6_crossover_current(),kind,owner,R(0x3A0+owner),tile&255,x,y);
}
void mm6_sprites_audit(const uint8_t *owners,const uint8_t *oam,int replace,int kept){
    if(!s_audit || !mm6_sprites_ready())return;
    static uint8_t found[PART_CAP];memset(found,0,sizeof found);int shown=0,room=0;
    for(int slot=0;slot<64;slot++){
        const uint8_t *o=oam+slot*4;int top=o[0]+1,owner=owners[slot],best=0,at=-1;
        if(top>=240){room+=owner>22;continue;}
        if(owner==255 && mm6_hud_edge(o,512)<0){       /* drawn beside the list: one of the list's sprites as well? */
            for(int i=0;i<F.count;i++){const Part *p=&F.parts[i];if(p->y==top && p->tile==o[1] && !((p->x-(F.world?F.camera:0)-o[3])&255)){differs("twice",p->owner,o[1],o[3],top);break;}}
        }
        if(owner>22 || (replace && !owner) || kept)continue;
        uint8_t picture[64];shown++;
        for(int y=0;y<8;y++){
            int a=cyc_render_line_sprite_table(top)+o[1]*16+((o[2]&128)?7-y:y),low=mm6_view_chr(a),high=mm6_view_chr(a+8);
            for(int x=0;x<8;x++){int bit=(o[2]&64)?x:7-x;picture[y*8+x]=(uint8_t)(((low>>bit)&1)|(((high>>bit)&1)<<1));}
        }
        for(int i=0;i<F.count && best<4;i++){
            const Part *p=&F.parts[i];if(found[i] || p->owner!=owner || p->y!=top || ((p->x-(F.world?F.camera:0)-o[3])&(F.world?255:-1)))continue;
            int same=1;uint8_t now[64];
            if(!memcmp(pixels(p,now),picture,64)){
                same=3;
                for(int k=0;k<64;k++)if(picture[k] && color(p,picture[k])!=cyc_render_color(16+(o[2]&3)*4+picture[k]))same=2;
                if(same==3 && (!((p->attr^o[2])&32) || p->x-(F.world?F.camera:0)!=o[3]))same=4;   /* (a wrapped one: in front of or behind another place) */
            }
            if(same>best){best=same;at=i;}
        }
        if(at>=0)found[at]=1;
        static const char *const kinds[]={"absent","picture","colour","behind"};
        if(best<4)differs(kinds[best],owner,o[1],o[3],top);
    }
    for(int i=0;i<F.count && room && !kept;i++){
        const Part *p=&F.parts[i];int x=p->x-(F.world?F.camera:0),empty=1;
        uint8_t now[64];const uint8_t *shows=pixels(p,now);for(int k=0;k<64;k++)empty&=!shows[k];
        if(!found[i] && !empty && x>=16 && x<232 && (p->owner || !replace))differs("extra",p->owner,0,x,p->y);
    }
    s_full=!room || kept;fprintf(s_audit,"%u,%d,frame,%d,,,,\n",cyc_ring_frame,mm6_crossover_current(),shown);
}
/* the 4:3 picture against the console's own, when that has all its sprites: object = pixels that differ, x,y the first. Not
 * under the meters: the console draws them over an object and under it by turns, this picture over it. Nor where the mod wrote a
 * tile (a boss's next pose) while the console drew the old one's sprites. */
void mm6_sprites_audit_picture(const uint32_t *out,const uint32_t *native,const uint8_t *oam){
    if(!s_audit || !mm6_sprites_ready() || s_full)return;
    static uint8_t meters[256*240];memset(meters,0,sizeof meters);
    for(int i=0;i<64;i++)if(mm6_hud_edge(oam+i*4,512)>=0)for(int y=1;y<9;y++){memset(meters+(oam[i*4]+y)*256+oam[i*4+3],1,8);memset(meters+(oam[i*4]+y)*256+mm6_hud_edge(oam+i*4,256),1,8);}
    for(int i=0;i<64;i++){
        const int top=oam[i*4]+1;if(top>=240)continue;
        const int a=cyc_render_line_sprite_table(top)+oam[i*4+1]*16;int changed=0;for(int b=0;b<16;b++)changed|=mm6_view_chr(a+b)!=cyc_render_chr((uint16_t)(a+b));
        if(changed)for(int y=0;y<8 && top+y<240;y++)for(int x=oam[i*4+3];x<oam[i*4+3]+8 && x<256;x++)meters[(top+y)*256+x]=1;
    }
    int n=0,first=0;for(int i=0;i<256*240;i++)if(((out[i]^native[i])&0xffffff) && !meters[i]){if(!n)first=i;n++;}
    fprintf(s_audit,"%u,%d,%s,%d,,,%d,%d\n",cyc_ring_frame,mm6_crossover_current(),n?"pixels":"same",n,first&255,first>>8);
}
static int get(uint8_t *out,int cap){
    if(cap<sizeof B+sizeof F)return -1;memcpy(B.magic,"M6S2",4);memcpy(F.magic,"M6S2",4);
    memcpy(out,&B,sizeof B);memcpy(out+sizeof B,&F,sizeof F);return sizeof B+sizeof F;
}
static int valid(const uint8_t *in,int len){
    if(!len)return !s_active;if(!in || len!=sizeof B+sizeof F)return 0;
    static Frame frames[2];memcpy(frames,in,sizeof frames);
    for(int i=0;i<2;i++){
        const Frame *f=&frames[i];if(memcmp(f->magic,"M6S2",4) || f->count>PART_CAP || f->valid>1 || f->world>1)return 0;
        for(int j=0;j<f->count;j++){const Part *p=&f->parts[j];if(p->owner>22 || p->y>=240)return 0;if(p->colors[0]>LIVE)return 0;for(int k=1;k<4;k++)if(p->colors[k]>63)return 0;for(int k=0;k<64;k++)if(p->pixels[k]>3 && ((p->colors[0]!=OWN && p->colors[0]!=FACE) || p->pixels[k]<64 || p->pixels[k]>127))return 0;}
    }
    return 1;
}
static int set(const uint8_t *in,int len){if(!valid(in,len))return 0;if(len){memcpy(&B,in,sizeof B);memcpy(&F,in+sizeof B,sizeof F);}else mm6_sprites_power();return 1;}
void mm6_sprites_register(void){nes_mod_register_savestate_hook("mm6.sprites",get,set);nes_mod_register_savestate_validator("mm6.sprites",valid);}
